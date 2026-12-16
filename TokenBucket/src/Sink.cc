#include <omnetpp.h>
#include "IPPacket_m.h"

using namespace omnetpp;

class Sink : public cSimpleModule
{
  private:
    simsignal_t delaySignal;
    long receivedConformed = 0;
    long receivedExcess = 0;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

Define_Module(Sink);

void Sink::initialize()
{
    delaySignal = registerSignal("endToEndDelay");
    WATCH(receivedConformed);
    WATCH(receivedExcess);
}

void Sink::handleMessage(cMessage *msg)
{
    IPPacket *pkt = check_and_cast<IPPacket *>(msg);

    simtime_t delay = simTime() - pkt->getCreationTime();
    emit(delaySignal, delay);

    if (pkt->getInExcess()) {
        receivedExcess++;
        EV << "Sink received EXCESS packet " << pkt->getName() << " (delay=" << delay << "s)\n";
    }
    else {
        receivedConformed++;
        EV << "Sink received CONFORMING packet " << pkt->getName() << " (delay=" << delay << "s)\n";
    }

    delete pkt;
}
