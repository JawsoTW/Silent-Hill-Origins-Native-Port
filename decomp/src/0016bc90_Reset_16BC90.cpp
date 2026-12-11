// 0x16BC90 Reset_16BC90(): func_17B250 (0x17B250)(the object at 0x33870C, 1), func_10D908 (0x10D908)(the
// object at 0x3382F0, 0, 1, 1), func_1B0930 (0x1B0930)(the object at 0x339168, 0, 0, 1, 1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16BC90, Reset_16BC90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x17B250u, {g.ld32(0x33870Cu), 1});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
    setReg(ctx, 8, 1);
    call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0, 0, 1});
    retVoid(ctx);
}
