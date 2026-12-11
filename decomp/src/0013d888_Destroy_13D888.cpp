// 0x13D888 Destroy_13D888(obj, flags): a destructor: vtables +0x3C = 0x68FB90, +0x48 = 0x68FA70, +0x84 =
// 0x68FA30, +0x34 = 0x68FBB0, the object at +0xD8 destroyed and freed (func_1081F0 (0x1081F0)(it, 3)) when set and
// +0xD8 = 0, then the base destructor func_13B858 (0x13B858)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D888, Destroy_13D888, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t d8 = g.ld32(o + 0xD8);
    g.st32(o + 0x3C, 0x68FB90u);
    g.st32(o + 0x84, 0x68FA30u);
    g.st32(o + 0x34, 0x68FBB0u);
    g.st32(o + 0x48, 0x68FA70u);
    setReg(ctx, 6, 0x68FBB0u);
    setReg(ctx, 7, d8);
    if (d8 != 0)
    {
        call(rdram, ctx, runtime, 0x1081F0u, {d8, 3});
        g.st32(o + 0xD8, 0);
    }
    call(rdram, ctx, runtime, 0x13B858u, {o, flags});
    retVoid(ctx);
}
