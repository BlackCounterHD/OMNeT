#include <cstring>
#include <omnetpp.h>
#include "tictoc3_m.h"
using namespace omnetpp;

class Tic7 : public cSimpleModule{
  private:
    simsignal_t arrivalSignal;
    cMessage *event = nullptr;
    tictocmsg3 *ttmsg3 = nullptr;
  public:
    virtual ~Tic7();
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void forwardMessage(tictocmsg3 *msg);
    tictocmsg3 *generateMessage();
};

Define_Module(Tic7);

Tic7::~Tic7()
{
    cancelAndDelete(event);
    delete ttmsg3;
}

tictocmsg3 *Tic7::generateMessage(){
    int src = getIndex();
    int n = getVectorSize();
    int dest = intuniform(0,n-2);
    if(dest >= src){
        dest++;
    }
    char msg[30];
    snprintf(msg,sizeof(msg),"Sender: %d, Destination: %d",src,dest);
    tictocmsg3 *message = new tictocmsg3(msg);
    message->setSource(src);
    message->setDestination(dest);
    return message;
}

void Tic7::initialize(){
    event = new cMessage("hold");
    arrivalSignal = registerSignal("arrival");
    if(getIndex()==0){
        ttmsg3 = generateMessage();
        simtime_t delay = par("delayTime");
        scheduleAt(simTime() + delay, event);
        //forwardMessage(msg); scheduleAt asteapta (pune in queue event)
        // delayTime secunde pana sa trimita
        // mesajul event (acel timer), daca lasam forwardMessage s ar fi apelat el in
        // acel timp de 3 secunde
    }
}

void Tic7::handleMessage(cMessage *msg){
    if(msg->isSelfMessage()){
            EV << "Waited for " <<par("delayTime") <<" seconds, forwarding message...\n";
            forwardMessage(ttmsg3);
            ttmsg3 = nullptr;
    }
    else{
        tictocmsg3 *message = check_and_cast<tictocmsg3 *>(msg);
        if(getIndex() == message->getDestination()){
            emit(arrivalSignal, message->getHopCount());
            EV << "Message " << message << " arrived after " << message->getHopCount() << " hops.\n";
            delete msg;
            EV << "Generating another message: ";
            ttmsg3 = generateMessage();
            EV << ttmsg3 << endl;
        }
        else{
            ttmsg3 = message;
        }
            simtime_t delay = par("delayTime");
            scheduleAt(simTime() + delay, event);
    }

}

void Tic7::forwardMessage(tictocmsg3 *msg){
    // In this example, we just pick a random gate to send it on.
    // We draw a random number between 0 and the size of gate `out[]'.
    msg -> setHopCount(msg->getHopCount()+1);
    int n = gateSize("out");
    int k = intuniform(0, n-1);
    if(n>1){
        if(msg->getArrivalGate()!=nullptr){
            //EV << "Gates: " << msg->getArrivalGate()->getIndex() << "\n";

            // getArrivalGate() returneaza poarta pe care vine msj ul
            // ( returneaza null daca e scheduleAt )
            // daca trimitem mesajul pe accelasi nr de poarta pe care a intrat
            // se face repetitie
            while(k==msg->getArrivalGate()->getIndex()){
                k = intuniform(0, n-1);
            }
        }
    }
    EV << "Forwarding message " << msg << " on port out[" << k << "]\n";
    send(msg, "out", k);
}
