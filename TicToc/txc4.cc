#include <cstring>
#include <omnetpp.h>
#include "tictoc3_m.h"

using namespace omnetpp;

class Tic4 : public cSimpleModule{
  private:
    cMessage *eventHold = nullptr;
    cMessage *eventGenerate = nullptr;
    cQueue queue;
  public:
    virtual ~Tic4();
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void forwardMessage(tictocmsg3 *msg);
    tictocmsg3 *generateMessage();
};

Define_Module(Tic4);

Tic4::~Tic4()
{
    cancelAndDelete(eventHold);
}

tictocmsg3 *Tic4::generateMessage(){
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
//1. Fiecare modul genereaza mesaj cu eventGenerate;
//2. Dupa asteapta ca sa trimita mesaj;
void Tic4::initialize(){
    eventHold = new cMessage("hold");
    eventGenerate = new cMessage("generate");
    simtime_t delay = par("delayTimeGenerate");
    scheduleAt(simTime() + delay, eventGenerate);

}

void Tic4::handleMessage(cMessage *msg){

    if(msg==eventGenerate){
            EV << "Waited for " <<par("delayTimeGenerate") <<" seconds, Generating message...\n";
            queue.insert(generateMessage());
            simtime_t delay = par("delayTime");
            scheduleAt(simTime() + delay, eventHold);
    }
    else if(msg==eventHold){

    }
    else{
        tictocmsg3 *message = check_and_cast<tictocmsg3 *>(msg);
        if(getIndex() == message->getDestination()){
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
            scheduleAt(simTime() + delay, eventHold);
    }

}

void Tic4::forwardMessage(tictocmsg3 *msg){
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
