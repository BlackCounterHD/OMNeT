package tokenbucket;

simple TokenBucket
{
    parameters:
        double R @unit(bps) = default(80000bps);   // Rata sustenabilă R (bits/sec)
        double B @unit(b) = default(32000b);      // Burstiness B (capacitatea găleții în biți)
        int bufferCapacity = default(20);         // Capacitatea maximă a buffer-ului (nr. pachete)
        double discardThreshold = default(0.8);   // Prag "aproape plin" (80%) peste care excesul e aruncat

        @signal[conformedPkt](type="long");
        @signal[excessPkt](type="long");
        @signal[droppedPkt](type="long");
        @signal[bucketTokens](type="double");
        @signal[queueLength](type="long");

        @statistic[conformedCount](title="Conforming packets"; source="conformedPkt"; record=count,vector);
        @statistic[excessCount](title="Excess marked packets"; source="excessPkt"; record=count,vector);
        @statistic[droppedCount](title="Dropped excess packets"; source="droppedPkt"; record=count,vector);
        @statistic[tokensLevel](title="Tokens in bucket (bits)"; source="bucketTokens"; record=vector,stats);
        @statistic[bufferOccupancy](title="Buffer length (packets)"; source="queueLength"; record=vector,stats);

        @display("i=block/bucket");
    gates:
        input in;
        output out;
}