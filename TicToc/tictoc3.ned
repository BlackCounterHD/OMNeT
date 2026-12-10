
simple Tic3
{
    parameters:
        @display("i=block/routing");
    gates:
        input in[];
        output out[];
}

network TicToc3
{
    @display("bgb=314,239");
    types:
        channel Channel extends ned.DelayChannel
        {
            delay = 100ms;
        }
    submodules:
        tic[6]: Tic3;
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
}
