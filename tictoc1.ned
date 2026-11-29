
simple Txc1
{	parameters:
    	@display("i=block/routing"); //added default icon
    gates:
        input in;
        output out;

}

network Tictoc1
{
    submodules:
        tic: Txc1 {
            @display("p=36,125");
            @display("i=,green");  //first arg to change icon
        }
        toc: Txc1 {
            @display("p=36,32");
            @display("i=,red");
        }
    connections:
        tic.out --> {  delay = 100ms; } --> toc.in;
        tic.in <-- {  delay = 100ms; } <-- toc.out;

}
