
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
    @display("bgb=380,306");
    submodules:
        tic[6]: Tic3;
    connections:
        // Folosim ++ deoarece nu am declarat dimensiunea vectorului in si out,
        // le incrementam separat.
        tic[0].out++ --> {  delay = 100ms; } --> tic[1].in++; //tic[0].out[0] -> tic[1].in[0]
        tic[0].in++ <-- {  delay = 100ms; } <-- tic[1].out++; //tic[0].in[0] <- tic[1].out[0]

        tic[1].out++ --> {  delay = 100ms; } --> tic[2].in++; //tic[1].out[1] -> tic[2].in[0]
        tic[1].in++ <-- {  delay = 100ms; } <-- tic[2].out++; //tic[1].in[1] <- tic[2].out[0]

        tic[1].out++ --> {  delay = 100ms; } --> tic[4].in++; //tic[1].out[2] -> tic[4].in[0]
        tic[1].in++ <-- {  delay = 100ms; } <-- tic[4].out++; //tic[1].in[2] <- tic[4].out[0]

        tic[3].out++ --> {  delay = 100ms; } --> tic[4].in++;
        tic[3].in++ <-- {  delay = 100ms; } <-- tic[4].out++;

        tic[4].out++ --> {  delay = 100ms; } --> tic[5].in++;
        tic[4].in++ <-- {  delay = 100ms; } <-- tic[5].out++;
}
