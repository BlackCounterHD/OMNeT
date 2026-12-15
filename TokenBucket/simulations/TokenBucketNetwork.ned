package tokenbucket.simulations;

import tokenbucket.Generator;
import tokenbucket.TokenBucket;
import tokenbucket.Sink;

network TokenBucketNetwork
{
    @display("bgb=520,286");
    submodules:
        generator: Generator {
            @display("p=80,120");
        }
        tokenBucket: TokenBucket {
            @display("p=260,120");
        }
        sink: Sink {
            @display("p=440,120");
        }
    connections:
        generator.out --> tokenBucket.in;
        tokenBucket.out --> sink.in;
}
