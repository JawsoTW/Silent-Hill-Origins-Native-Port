// 0x114D30 BothCall70_114D30(obj, x, f): when both obj->+0xE0 and obj->+0xE4 are set: method 0x70 of each (vtable at
// +0x34) with (x, f, the object)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x114D30, BothCall70_114D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const float f = ctx->f[12];
    const uint32_t a = g.ld32(obj + 0xE0);
    if (a == 0 || g.ld32(obj + 0xE4) == 0)
    {
        if (a != 0)
            setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(a + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
    const uint32_t method = g.ld32(vtable + 0x74);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {a + delta, x, a});
    const uint32_t b = g.ld32(obj + 0xE4);
    ctx->f[12] = f;
    const uint32_t vtable2 = g.ld32(b + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x70));
    const uint32_t method2 = g.ld32(vtable2 + 0x74);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {b + delta2, x, b});
    retVoid(ctx);
}
