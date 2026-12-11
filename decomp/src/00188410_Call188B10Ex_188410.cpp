// 0x188410 Call188B10Ex_188410(): 0x188B10(*0x338AC0, value); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188410, Call188B10Ex_188410, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t valueWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg64(ctx, 5, valueWhole);
    call(rdram, ctx, runtime, 0x188B10u, {g.ld32(0x338AC0u)});
    retVoid(ctx);
}
