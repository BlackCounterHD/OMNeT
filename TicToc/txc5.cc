#include <cstring>
#include <omnetpp.h>
#include "tictoc3_m.h"

using namespace omnetpp;

class Tic5 : public cSimpleModule{
  private:
    cMessage *eventHold = nullptr;
    cMessage *eventGenerate = nullptr;
    cQueue queue;
    // FIECARE MODUL ARE PROPIUL QUEUE !!!!
    long numSent;     //messages sent
    long numReceived;     //messages received
    cHistogram hopCountStats; //Acesta pregateste graficul
    cOutVector hopCountVector; //Acestea inregistreaza valorile

  public:
    virtual ~Tic5();
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void refreshDisplay() const override; // folosim virtual ca sa ne asiguram ca nu folosim functia pe care o override uim din cSimpleModule
    virtual void finish() override;
    void forwardMessage(tictocmsg3 *msg);
    tictocmsg3 *generateMessage();
};

Define_Module(Tic5);

Tic5::~Tic5()
{
    cancelAndDelete(eventHold);
    cancelAndDelete(eventGenerate);
    while(queue.isEmpty()!=true){
        delete queue.pop();
    }
}

tictocmsg3 *Tic5::generateMessage(){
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
void Tic5::initialize(){
    numSent = 0;
    numReceived = 0;
    WATCH(numSent);
    WATCH(numReceived);
    hopCountStats.setName("hopCountStats");
    hopCountVector.setName("HopCount");
    eventHold = new cMessage("hold");
    eventGenerate = new cMessage("generate");
    simtime_t delay = par("delayTimeGenerate");
    scheduleAt(simTime() + delay, eventGenerate);
    //Toate Modulele isi incep generarea de mesaj.

}

void Tic5::handleMessage(cMessage *msg){

    if(msg==eventGenerate){
            EV << "Waited for " <<par("delayTimeGenerate") <<" seconds, Generating message...\n";
            queue.insert(generateMessage());
            if(!eventHold->isScheduled()){  //Daca se face deja forward la un mesaj in else trebuie sa asteptam sa se elibereze eventHold!!!
                simtime_t delay = par("delayTime");
                scheduleAt(simTime() + delay, eventHold);
            }
            simtime_t delay = par("delayTimeGenerate");
            scheduleAt(simTime() + delay, eventGenerate);
    }
    else if(msg==eventHold){
            EV << "Waited for " <<par("delayTime") <<" seconds, Sending message...\n";
            tictocmsg3 *fmsg = check_and_cast<tictocmsg3 *>(queue.pop());
            forwardMessage(fmsg);
            numSent++;
            if(queue.isEmpty()!=true){
                simtime_t delay = par("delayTime");
                scheduleAt(simTime() + delay, eventHold);
            }
            //Daca 3 mesaje sunt generate si ele trec toate intr un modul
            //o sa ajunga toate pe ramura de else unde doar unul v a intra
            // in eventhold si restul doar v or fi adaugate in queue - ul modulului
            // deci in if - ul cu msg == eventhold verificam daca mai avem mesaje care
            // nu au trecut printr - un eventHold
    }
    else{
        tictocmsg3 *message = check_and_cast<tictocmsg3 *>(msg);
        if(getIndex() == message->getDestination()){
            EV << "Message " << message << " arrived after " << message->getHopCount() << " hops.\n";
            hopCountVector.record(message->getHopCount());
            hopCountStats.collect(message->getHopCount());
            numReceived++;
            delete msg;
        }
        else{
            queue.insert(message);
            if(!eventHold->isScheduled()){  //Daca se face deja forward la un mesaj in msg==eventGenerate trebuie sa asteptam sa se elibereze eventHold!!!
                simtime_t delay = par("delayTime");
                scheduleAt(simTime() + delay, eventHold);
            }
        }
    }

}

void Tic5::forwardMessage(tictocmsg3 *msg){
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

void Tic5::refreshDisplay() const{

    char msg[40];
    snprintf(msg,sizeof(msg),"R:%ld|S:%ld",numReceived,numSent);
    getDisplayString().setTagArg("t", 0, msg);
}

void Tic5::finish()
{
    // This function is called by OMNeT++ at the end of the simulation.
    EV << "Sent:     " << numSent << endl;
    EV << "Received: " << numReceived << endl;
    EV << "Hop count, min:    " << hopCountStats.getMin() << endl;
    EV << "Hop count, max:    " << hopCountStats.getMax() << endl;
    EV << "Hop count, mean:   " << hopCountStats.getMean() << endl;
    EV << "Hop count, stddev: " << hopCountStats.getStddev() << endl;

    recordScalar("#sent", numSent);
    recordScalar("#received", numReceived);

    hopCountStats.recordAs("hop count");
}







