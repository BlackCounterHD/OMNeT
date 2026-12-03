#include <cstring>
#include <omnetpp.h>

using namespace omnetpp;

class Tic2 : public cSimpleModule
{
  private:
    cMessage *event = nullptr;

  public:
    virtual ~Tic2();

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

Define_Module(Tic2);

Tic2::~Tic2()
{
    cancelAndDelete(event);
}

void Tic2::initialize()
{
    event = new cMessage("event");

    EV << "Sending initial message\n";
    cMessage *msg = new cMessage("message");
    send(msg, "out");

    simtime_t delay = par("delayTime");
    scheduleAt(simTime() + delay, event);
}

void Tic2::handleMessage(cMessage *msg)
{
    if (msg->isSelfMessage()) {
        EV << "Message didn't arrive! Resending it...\n";
        cMessage *newMsg = new cMessage("message");
        send(newMsg, "out");

        simtime_t delay = par("delayTime");
        scheduleAt(simTime() + delay, event);
    }
    else {
        EV << "Message arrived!\n";
        cancelEvent(event); // Doar anulăm timer-ul, NU îl ștergem!
        delete msg;         // Ștergem confirmarea primită de la Toc2

        EV << "Sending different message!\n";
        cMessage *newMsg = new cMessage("newMessage");
        send(newMsg, "out");

        simtime_t delay = par("delayTime");
        scheduleAt(simTime() + delay, event);
    }
}

class Toc2 : public cSimpleModule{

    protected:
        virtual void handleMessage(cMessage *msg) override;

};

Define_Module(Toc2);

void Toc2::handleMessage(cMessage *msg)
{
    if (uniform(0, 1) < 0.1) {
        EV << "\"Losing\" message.\n";
        bubble("message lost");  // making animation more informative...
        delete msg;
    }
    else{
        EV << "Sending back message!";
        send(msg,"out");
    }
}
