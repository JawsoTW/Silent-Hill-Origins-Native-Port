// 0x13F878 Construct_13F878(obj): a constructor: the base constructor func_100000 (0x100000)(obj), then
// its vtables +0x3C = 0x690460, +0x48 = 0x690340, +0x84 = 0x690480, +0x34 = 0x6904C0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F878, Construct_13F878, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x100000u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690460u);
    g.st32(o + 0x48, 0x690340u);
    g.st32(o + 0x84, 0x690480u);
    g.st32(o + 0x34, 0x6904C0u);
    setReg(ctx, 4, 0x690340u);
    setReg(ctx, 5, 0x690480u);
    setReg(ctx, 6, 0x6904C0u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
