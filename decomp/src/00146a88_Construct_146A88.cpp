// 0x146A88 Construct_146A88(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x),
// +0x4C, +0x50, +0x54 = 0, vtables +0x3C = 0x690EC8, +0x44 = 0x690F30, +0x34 = 0x690EE8, +0x4C = func_200F70
// (0x200F70)(x, obj + 0x38) and when that is set +0x50 = its +4, +0x54 = that + 0x10 and func_255168 (0x255168)(it,
// the callback 0x146C98, obj); *0x3384C8 = obj when it is 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146A88, Construct_146A88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x54, 0);
    g.st32(o + 0x3C, 0x690EC8u);
    g.st32(o + 0x44, 0x690F30u);
    g.st32(o + 0x34, 0x690EE8u);
    const uint32_t r = call(rdram, ctx, runtime, 0x200F70u, {x, o + 0x38, 0x690EE8u});
    g.st32(o + 0x4C, r);
    if (r != 0)
    {
        const uint32_t v = g.ld32(r + 4);
        g.st32(o + 0x50, v);
        g.st32(o + 0x54, v + 0x10);
        call(rdram, ctx, runtime, 0x255168u, {r, 0x146C98u, o});
    }
    if (g.ld32(0x3384C8u) == 0)
        g.st32(0x3384C8u, o);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
