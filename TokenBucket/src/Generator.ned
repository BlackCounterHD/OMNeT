package tokenbucket;

simple Generator
{
    parameters:
        volatile double sendInterval @unit(s) = default(exponential(0.1s));
        volatile int packetSize @unit(b) = default(8000b); // 1000 bytes = 8000 bi?i
        @display("i=block/source");
    gates:
        output out;
}