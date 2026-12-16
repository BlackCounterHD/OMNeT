package tokenbucket;

simple TokenBucket
{
    parameters:
        double R @unit(bps) = default(80000bps);   // Rata sustenabilă R (bits/sec)
        double B @unit(b) = default(32000b);      // Burstiness B (capacitatea găleții în biți)
        int bufferCapacity = default(20);         // Capacitatea maximă a buffer-ului (marimea queue)
        double discardThreshold = default(0.8);   // Prag "aproape plin" (80%) peste care excesul e aruncat
        // sub 80%(0-15) intră în coadă atât pachetele conforme, cât și cele marcate în exces.
        // 80>=x<100(16-19) pachetele conforme încă sunt acceptate, dar cele marcate inExcess sunt aruncate
        // 100%(20) se aruncă orice pachet nou până când se eliberează un loc.

        @signal[conformedPkt](type="long"); //pachete care respecta rata R si burstiness B
        @signal[excessPkt](type="long"); //pachete in exces
        @signal[droppedPkt](type="long"); //pachete dropate
        @signal[bucketTokens](type="double"); //evolutia jetoanelor in galeata (cum se goleste / cum se umple )
        @signal[queueLength](type="long"); //Marimea coada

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