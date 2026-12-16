#include <algorithm>
#include <omnetpp.h>
#include "IPPacket_m.h"

using namespace omnetpp;

class TokenBucket : public cSimpleModule
{
  private:
    double R;
    double B;
    int bufferCapacity; //queue size
    double discardThreshold; //discard at (0.8) precent

    double tokens;
    simtime_t lastUpdate;

    cQueue queue;
    cMessage *txEvent = nullptr;

    simsignal_t conformedSignal;
    simsignal_t excessSignal;
    simsignal_t droppedSignal;
    simsignal_t tokensSignal;
    simsignal_t queueLenSignal;

  public:
    virtual ~TokenBucket();

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void updateTokens();
    void startNextTransmission();
};

Define_Module(TokenBucket);

TokenBucket::~TokenBucket()
{
    cancelAndDelete(txEvent);
    while (!queue.isEmpty()) {
        delete queue.pop();
    }
}

void TokenBucket::initialize()
{
    R = par("R");
    B = par("B");
    bufferCapacity = par("bufferCapacity");
    discardThreshold = par("discardThreshold");

    tokens = B; // Găleata pornește plină la capacitatea de burst B
    lastUpdate = simTime();

    txEvent = new cMessage("txComplete"); //mesja de timer
    queue.setName("packetBuffer");

    conformedSignal = registerSignal("conformedPkt");
    excessSignal = registerSignal("excessPkt");
    droppedSignal = registerSignal("droppedPkt");
    tokensSignal = registerSignal("bucketTokens");
    queueLenSignal = registerSignal("queueLength");

    WATCH(tokens);
    emit(tokensSignal, tokens);
    emit(queueLenSignal, 0L);
}

void TokenBucket::updateTokens()
{
    simtime_t now = simTime();
    double elapsed = (now - lastUpdate).dbl(); //.dbl()converts simulation time in seconds to double
    if (elapsed > 0) {
        tokens = std::min(B, tokens + elapsed * R);
        lastUpdate = now;
    }
}

void TokenBucket::startNextTransmission()
{
    if (!queue.isEmpty() && !txEvent->isScheduled()) {
        IPPacket *headPkt = check_and_cast<IPPacket *>(queue.front());
        simtime_t txDuration = (double)headPkt->getBitLength() / R;
        //timpul necesar pentru a transmite bitii pachetului la rata R
        scheduleAt(simTime() + txDuration, txEvent);
    }
}

void TokenBucket::handleMessage(cMessage *msg)
{
    if (msg == txEvent) {
        // S-a terminat transmisia pachetului din capul buffer-ului la rata R
        IPPacket *pkt = check_and_cast<IPPacket *>(queue.pop());
        emit(queueLenSignal, (long)queue.getLength());
        send(pkt, "out");

        // Dacă mai sunt pachete în buffer, începem transmisia următorului
        startNextTransmission();
        return;
    }

    // A sosit un nou IPPacket de la Generator
    IPPacket *pkt = check_and_cast<IPPacket *>(msg);
    updateTokens();

    double pktBits = (double)pkt->getBitLength();

    // 1. Verificăm conformitatea cu rata R și burstiness B
    if (tokens >= pktBits) {
        tokens -= pktBits;
        pkt->setInExcess(false);
        emit(conformedSignal, 1L);
        EV << "Packet " << pkt->getName() << " CONFORMS. Tokens left: " << tokens << " bits\n";
    }
    else {
        pkt->setInExcess(true);
        emit(excessSignal, 1L);
        EV << "Packet " << pkt->getName() << " marked IN EXCESS. Tokens: " << tokens << " bits\n";
    }
    emit(tokensSignal, tokens);

    // 2. Verificăm starea buffer-ului (aruncăm excesul dacă buffer-ul e plin sau aproape plin)
    int discardLimit = (int)(discardThreshold * bufferCapacity);
    if ((pkt->getInExcess() && queue.getLength() >= discardLimit) || queue.getLength() >= bufferCapacity) {
        EV << "Buffer nearly full (" << queue.getLength() << "/" << bufferCapacity << "), DROPPING packet " << pkt->getName() << "\n";
        emit(droppedSignal, 1L);
        delete pkt;
        return;
    }

    // 3. Altfel, pachetul intră în buffer (marcat corespunzător) și pornim transmisia dacă linia e liberă
    queue.insert(pkt);
    emit(queueLenSignal, (long)queue.getLength());
    startNextTransmission();
}
