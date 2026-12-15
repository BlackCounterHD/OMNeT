
simple Tic7
{
    parameters:
        @signal[arrival](type="long");
        @statistic[hopCount](title="hop count"; source="arrival"; record=vector,stats; interpolationmode=none);
        @display("i=block/routing");
        double delayTime @unit(s) = default(exponential(5s));
    gates:
        input in[];
        output out[];
      //inout gate[];  // declare two way connections
}

network TicToc7
{	
    parameters:
        int numCentralNodes = default(2);
    types:
        channel Channel extends ned.DelayChannel {
            delay = 100ms;
        }
    submodules:
        tic[numCentralNodes+4]: Tic7;
    connections:
        // Cele 2 noduri din stânga -> primul nod central (tic[2])
        tic[0].out++ --> Channel --> tic[2].in++;
        tic[0].in++ <-- Channel <-- tic[2].out++;
        tic[1].out++ --> Channel --> tic[2].in++;
        tic[1].in++ <-- Channel <-- tic[2].out++;

        // Nodurile centrale legate în lanț
        for i=2..numCentralNodes {
            tic[i].out++ --> Channel --> tic[i+1].in++;
            tic[i].in++ <-- Channel <-- tic[i+1].out++;
        }

        // Cele 2 noduri din dreapta -> ultimul nod central (tic[numCentralNodes+1])
        tic[numCentralNodes+2].out++ --> Channel --> tic[numCentralNodes+1].in++;
        tic[numCentralNodes+2].in++ <-- Channel <-- tic[numCentralNodes+1].out++;
        tic[numCentralNodes+3].out++ --> Channel --> tic[numCentralNodes+1].in++;
        tic[numCentralNodes+3].in++ <-- Channel <-- tic[numCentralNodes+1].out++;
}