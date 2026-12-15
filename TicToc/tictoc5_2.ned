
simple Tic5_2
{
    parameters:
        @display("i=block/routing");
        double delayTime @unit(s) = default(5s); //volatile este comutatorul care obligă OMNeT++ să tragă din nou la sorți de fiecare dată când apelezi par(...)
        //volatile double delayTime @unit(s) = default(exponential(5s)); // fara exponential volatile n are sens
        //ca sa se aplice trebuie  sa o facem exponential si pe cea din omnetpp.ini ca fara n are prioritate
        volatile double delayTimeGenerate @unit(s) = default(exponential(10s)); // exponential este formula matematica care trage un numar la sorti.
        @signal[arrival](type="long");
        @statistic[hopCount](title="hop count"; source="arrival"; record=vector,stats,mean,max; interpolationmode=none);
        //The source key specifies the signal we want our statistic to attach to.
        // The record key can be used to tell what should be done with the received data.
        //In our case we specify that each value must be saved in a vector file (vector) and also we need to calculate
        // min,max,mean,count etc. (stats), stats is just a shorthand for min, max, mean, sum, count, etc
    gates:
        input in[];
        output out[];
      //inout gate[];  // declare two way connections
}

network TicToc5_2
{
    parameters:
        @display("bgb=486,349");
        @figure[description](type=text; pos=5,20; font=,,bold; text="Random routing example - displaying last hop count");
        @figure[lasthopcount](type=text; pos=5,35; text="last hopCount: N/A");
    types:
        channel Channel extends ned.DelayChannel
        {
            delay = 100ms;
        }
    submodules:
        tic[6]: Tic5_2;
    connections:
        // Folosim ++ deoarece nu am declarat dimensiunea vectorului in si out,
        // le incrementam separat.
        tic[0].out++ --> Channel --> tic[1].in++; //tic[0].out[0] -> tic[1].in[0]
        tic[0].in++ <-- Channel <-- tic[1].out++; //tic[0].in[0] <- tic[1].out[0]

        tic[1].out++ --> Channel --> tic[2].in++; //tic[1].out[1] -> tic[2].in[0]
        tic[1].in++ <-- Channel <-- tic[2].out++; //tic[1].in[1] <- tic[2].out[0]

        tic[1].out++ --> Channel --> tic[4].in++; //tic[1].out[2] -> tic[4].in[0]
        tic[1].in++ <-- Channel <-- tic[4].out++; //tic[1].in[2] <- tic[4].out[0]

        tic[3].out++ --> Channel --> tic[4].in++;
        tic[3].in++ <-- Channel <-- tic[4].out++;

        tic[4].out++ --> Channel --> tic[5].in++;
        tic[4].in++ <-- Channel <-- tic[5].out++;

        //tic[0].gate++ <--> Channel <--> tic[1].gate++;
        //tic[1].gate++ <--> Channel <--> tic[2].gate++;
        //tic[1].gate++ <--> Channel <--> tic[4].gate++;
        //tic[3].gate++ <--> Channel <--> tic[4].gate++;
        //tic[4].gate++ <--> Channel <--> tic[5].gate++;
}
