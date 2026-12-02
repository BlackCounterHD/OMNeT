#include <cstring>
#include <omnetpp.h>

using namespace omnetpp;

/**
 * Derive the Txc1 class from cSimpleModule. In the Tictoc1 network,
 * both the `tic' and `toc' modules are Txc1 objects, created by OMNeT++
 * at the beginning of the simulation.
 */
class Txc1 : public cSimpleModule
{
  private:
    int counter;
    cMessage *event=nullptr;
    //it s a good practice to have separate messages for timers like schedule
    cMessage *tictocmsg=nullptr;
  public:
      virtual ~Txc1();
  protected:
    // The following redefined virtual function holds the algorithm.
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

// The module class needs to be registered with OMNeT++
Define_Module(Txc1);

Txc1::~Txc1()
{
    cancelAndDelete(event);
    //put the mouse on it and see what it does
    delete tictocmsg;
    //for freeing the memory
}
//the distructor prevents the memory leak's and the undisposed object errors


void Txc1::initialize(){

        // Initialize is called at the beginning of the simulation.
        // To bootstrap the tic-toc-tic-toc process, one of the modules needs
        // to send the first message. Let this be `tic'.

        // Am I Tic or Toc?
        event = new cMessage("event");
        counter=par("limit");
        if (strcmp("tic", getName()) == 0) {
            // create and send first message on gate "out".
            tictocmsg = new cMessage("tictocMsg");
            //counter=par("limit");
            // The WATCH() statement below will let you examine the variable under
            // Qtenv. After doing a few steps in the simulation, click either
            // `tic' or `toc', and you'll find its `counter' variable and its
            // current value displayed in the inspector panel (bottom left).
            WATCH(counter);
            if(par("sendInitMSG").boolValue() == true){
                EV << "Waiting before sending initial message\n";
                scheduleAt(simTime()+1.0, event);
                //send(msg, "out");
            }
        }
        /*
        if(strcmp("toc", getName()) == 0){
            counter=0;
        }*/
}

void Txc1::handleMessage(cMessage *msg)
{
    // The handleMessage() method is called whenever a message arrives
    // at the module. Here, we just send it to the other module, through
    // gate `out'. Because both `tic' and `toc' does the same, the message
    // will bounce between the two.


    if(msg->isSelfMessage()){
        EV << "Waiting time over, sending out message!\n";
        send(tictocmsg, "out");
        tictocmsg=nullptr;
        //if we stop the simulation and the packet is not null beetween messages
        //it is an error
        // we don t need to make this change for event because event
        //doesn t live it s module to go to another module
    }
    else if(strcmp("tic", getName()) == 0){
        counter--;
        if(counter==0){
           EV << getName() << " counter reached 0\n";
           //In OMNeT++, an event-based simulation stops naturally when there
           //are no more messages (events) scheduled in the network.
           delete msg;
        }
        else{
            EV << "Received message " << msg->getName() << ", waiting 1 sec...\n";
            tictocmsg=msg;
            scheduleAt(simTime()+1.0, event);
        }
    }
    else{
      EV << "Received message " << msg->getName() << ", waiting 1 sec...\n";
      tictocmsg=msg;
      scheduleAt(simTime()+1.0, event);
    }


}
