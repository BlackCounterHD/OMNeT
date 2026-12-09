#include <cstring>
#include <omnetpp.h>

using namespace omnetpp;

class Tic2 : public cSimpleModule
{
  private:
    cMessage *event = nullptr;
    cMessage *tictocmsg = nullptr;
    int seq = 0;

  public:
    virtual ~Tic2();

  protected:
    cMessage *generateNewMessage();
    void sendCopyOf(cMessage *msg);
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

Define_Module(Tic2);

Tic2::~Tic2()
{
    cancelAndDelete(event);
    delete tictocmsg;
}

cMessage *Tic2::generateNewMessage(){
    char msg[30];
    snprintf(msg,sizeof(msg),"newMessage(%d)",++seq);
    cMessage *newMsg = new cMessage(msg);
    return newMsg;
}

void Tic2::sendCopyOf(cMessage *msg){
    cMessage *copy = (cMessage*)msg->dup();
    send(copy,"out");
}

void Tic2::initialize()
{
    event = new cMessage("event");

    EV << "Sending initial message\n";
    tictocmsg = generateNewMessage();
    sendCopyOf(tictocmsg);

    simtime_t delay = par("delayTime");
    scheduleAt(simTime() + delay, event);
}

void Tic2::handleMessage(cMessage *msg)
{
    if (msg->isSelfMessage()) {
        EV << "Message didn't arrive! Resending it...\n";
        sendCopyOf(tictocmsg);

        simtime_t delay = par("delayTime");
        scheduleAt(simTime() + delay, event);
    }
    else {
        EV << "Message arrived!\n";
        cancelEvent(event); // Doar anulăm timer-ul, NU îl ștergem!
        delete msg;         // Ștergem confirmarea primită de la Toc2
        delete tictocmsg; //delete sterge obectul din memorie nu si tictocmsg


        EV << "Sending different message!\n";
        tictocmsg = generateNewMessage();
        sendCopyOf(tictocmsg);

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
        EV << "Sending back message!\n";
        send(msg,"out");
    }
}
