// 0x1882E8 Call1883B8Ex_1882E8(obj): obj->+0x30 = 0x698A30, then 0x1883B8(a0 as it came, a1 as it came, 1), then
// returns obj (64-bit)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1882E8, Call1883B8Ex_1882E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj + 0x30, 0x698A30u);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1883B8u);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
