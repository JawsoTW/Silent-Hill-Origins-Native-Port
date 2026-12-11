// 0x13F768 Construct_13F768(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), then
// its vtables +0x3C = 0x690698, +0x48 = 0x690578, +0x84 = 0x6906B8, +0x34 = 0x6906F8; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F768, Construct_13F768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690698u);
    g.st32(o + 0x48, 0x690578u);
    g.st32(o + 0x84, 0x6906B8u);
    g.st32(o + 0x34, 0x6906F8u);
    setReg(ctx, 4, 0x690578u);
    setReg(ctx, 5, 0x6906B8u);
    setReg(ctx, 6, 0x6906F8u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
