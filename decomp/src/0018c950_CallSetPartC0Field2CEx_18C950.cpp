// 0x18C950 CallSetPartC0Field2CEx_18C950(): SetPartC0Field2C (0x190300)(*0x338B2C, value); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18C950, CallSetPartC0Field2CEx_18C950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t valueWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg64(ctx, 5, valueWhole);
    call(rdram, ctx, runtime, 0x190300u, {g.ld32(0x338B2Cu)});
    retVoid(ctx);
}
