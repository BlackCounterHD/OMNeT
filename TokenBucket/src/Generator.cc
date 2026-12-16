#include <omnetpp.h>
#include "IPPacket_m.h"

using namespace omnetpp;

class Generator : public cSimpleModule
{
  private:
    cMessage *sendEvent = nullptr;
    long packetSeq = 0; //Counting the packets

  public:
    virtual ~Generator();

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

Define_Module(Generator);

Generator::~Generator()
{
    cancelAndDelete(sendEvent);
}

void Generator::initialize()
{
    sendEvent = new cMessage("sendTimer");
    scheduleAt(simTime() + par("sendInterval"), sendEvent);
}

void Generator::handleMessage(cMessage *msg)
{
    if (msg == sendEvent) {
        char pktName[32];
        snprintf(pktName, sizeof(pktName), "IPPacket-%ld", ++packetSeq);

        IPPacket *pkt = new IPPacket(pktName);
        int bits = par("packetSize");
        pkt->setBitLength(bits);
        pkt->setInExcess(false);

        send(pkt, "out");
        scheduleAt(simTime() + par("sendInterval"), sendEvent);
    }
}
