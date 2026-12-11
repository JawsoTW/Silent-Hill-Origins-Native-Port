// 0x147960 Construct_147960(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), vtables
// +0x3C = 0x6912A0, +0x48 = 0x691180, +0x84 = 0x691140, +0x34 = 0x6912C0; +0xD8 = +0xDC = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147960, Construct_147960, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6912A0u);
    g.st32(o + 0x48, 0x691180u);
    g.st32(o + 0x84, 0x691140u);
    g.st32(o + 0x34, 0x6912C0u);
    g.st32(o + 0xD8, 0);
    g.st32(o + 0xDC, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
