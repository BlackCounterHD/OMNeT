#include <cstring>
#include <omnetpp.h>

using namespace omnetpp;

class Tic3 : public cSimpleModule{

  public:
    virtual ~Tic3();
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void forwardMessage(cMessage *msg);
};

Define_Module(Tic3);

Tic3::~Tic3()
{

}

void Tic3::forwardMessage(cMessage *msg){
    // In this example, we just pick a random gate to send it on.
    // We draw a random number between 0 and the size of gate `out[]'.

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

void Tic3::handleMessage(cMessage *msg){
    if(getIndex()==3){
        delete msg;
        EV << "Message arrived at module 3!!!\n";
    }
    else{
    forwardMessage(msg);
    }

}

void Tic3::initialize(){
    if(getIndex()==0){
        cMessage *msg = new cMessage("message");
        forwardMessage(msg);
    }
}
