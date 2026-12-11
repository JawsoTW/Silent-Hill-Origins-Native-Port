// 0x18BCE0 Construct_18BCE0(obj): a constructor: the base constructor func_191F50 (0x191F50)(obj), vtables +0x74
// = 0x698F78, +0x7C = 0x698F58, +0x30 = 0x698FC0, and +0x120 = 50, +0x124 = 150, +0x128 = 250; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18BCE0, Construct_18BCE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x191F50u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x74, 0x698F78u);
    g.st32(o + 0x7C, 0x698F58u);
    g.st32(o + 0x30, 0x698FC0u);
    g.st32(o + 0x120, 50);
    g.st32(o + 0x124, 150);
    g.st32(o + 0x128, 250);
    setReg(ctx, 4, 0x698FC0u);
    setReg(ctx, 5, 50);
    setReg(ctx, 6, 150);
    setReg(ctx, 7, 250);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
