
simple Tic4
{
    parameters:
        @display("i=block/routing");
        double delayTime @unit(s) = default(5s); //volatile este comutatorul care obligă OMNeT++ să tragă din nou la sorți de fiecare dată când apelezi par(...)
        //volatile double delayTime @unit(s) = default(exponential(5s)); // fara exponential volatile n are sens
        //ca sa se aplice trebuie  sa o facem exponential si pe cea din omnetpp.ini ca fara n are prioritate
        double delayTimeGenerate @unit(s) = default(exponential(10s)); // exponential este formula matematica care trage un numar la sor?i.
    gates:
        input in[];
        output out[];
      //inout gate[];  // declare two way connections
}

network TicToc4
{
    @display("bgb=314,239");
    types:
        channel Channel extends ned.DelayChannel
        {
            delay = 100ms;
        }
    submodules:
        tic[6]: Tic4;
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