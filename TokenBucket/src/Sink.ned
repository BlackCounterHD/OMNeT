package tokenbucket; // Verifica sa coincida cu src/package.ned

simple Sink
{
    parameters:
        @signal[endToEndDelay](type="simtime_t");
        @statistic[delay](title="End-to-end packet delay"; source="endToEndDelay"; record=vector,stats,histogram);
        @display("i=block/sink");
    gates:
        input in;
}