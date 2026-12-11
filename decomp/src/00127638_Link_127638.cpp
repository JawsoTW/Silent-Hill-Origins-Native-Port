// 0x127638 Link_127638(obj): when func_197160 (0x197160)(func_1A0860 (0x1A0860)(obj + 0x320), 0x68C570) is
// set: +0xBC8 = func_127190 (0x127190)(obj) with 2.0f; when that is set, func_19FF28 (0x19FF28)(obj + 0x320, obj +
// 0xD7C, 1), func_108980 (0x108980)(0x6B4238, obj), func_108950 (0x108950)(0x6B4238, it), and method 0xF0 of its
// vtable at +0x34 with the result of method 0x110 of obj's, returning 1; else func_19FF28(obj + 0x320, obj + 0xD84,
// 1) and 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x127638, Link_127638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t r = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    if (call(rdram, ctx, runtime, 0x197160u, {r, 0x68C570u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = 2.0f;
    const uint32_t other = call(rdram, ctx, runtime, 0x127190u, {obj});
    g.st32(obj + 0xBC8, other);
    if (other == 0)
    {
        call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD84, 1});
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD7C, 1});
    call(rdram, ctx, runtime, 0x108980u, {0x6B4238u, obj});
    call(rdram, ctx, runtime, 0x108950u, {0x6B4238u, g.ld32(obj + 0xBC8)});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x110));
    const uint32_t method = g.ld32(vtable + 0x114);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t v = reg(ctx, 2);
    const uint32_t item = g.ld32(obj + 0xBC8);
    const uint32_t vtable2 = g.ld32(item + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xF0));
    const uint32_t method2 = g.ld32(vtable2 + 0xF4);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {item + delta2, v, item});
    ret(ctx, 1);
}
