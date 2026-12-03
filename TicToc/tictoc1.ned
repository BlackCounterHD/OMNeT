
simple Txc1
{	parameters:
    	@display("i=block/routing"); //added default icon
    	bool sendInitMSG = default(false);
    	int limit = default(0);
    	double delayTime @unit(s) = default(exponential(5s));
    gates:
        input in;
        output out;

}

simple Tic extends Txc1
{
	parameters:
            sendInitMSG = true;
            //limit=8;
            @display("p=36,125");
            @display("i=,green");  //first arg to change icon
}

simple Toc extends Txc1
{
    parameters:
            sendInitMSG = false;
            limit=0;
            @display("p=36,32");
            @display("i=,red");  //first arg to change icon
}

network TicToc1
{	
    submodules:
        tic: Tic;
        toc: Toc;
    connections:
        tic.out --> {  delay = 100ms; } --> toc.in;
        tic.in <-- {  delay = 100ms; } <-- toc.out;

}
