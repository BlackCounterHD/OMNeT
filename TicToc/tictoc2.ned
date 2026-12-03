

simple Tic2
{
    parameters:
        @display("i=block/routing");
        double delayTime @unit(s) = default(exponential(5s));
    gates:
        input in;
        output out;
}

simple Toc2
{
    parameters:
        @display("i=block/process");
    gates:
        input in;
        output out;
}

network TicToc2
{
    @display("bgb=146,177");
    submodules:
        tic: Tic2 {
            parameters:
                @display("i=,green;p=39,91");
        }
        toc: Toc2 {
            parameters:
                @display("i=,blue;p=116,31");
        }
    connections:
        tic.out --> {  delay = 100ms; } --> toc.in;
        tic.in <-- {  delay = 100ms; } <-- toc.out;
}
