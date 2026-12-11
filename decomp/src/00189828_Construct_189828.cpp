// 0x189828 Construct_189828(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x698C88 and +0x34 = 0x698CA8, +0x44, +0x48, +0x4C, +0x50 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189828, Construct_189828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x698C88u);
    g.st32(o + 0x34, 0x698CA8u);
    g.st32(o + 0x44, 0);
    g.st32(o + 0x48, 0);
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
