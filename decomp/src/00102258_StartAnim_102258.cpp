// 0x102258 StartAnim_102258(obj): func_275570 (0x275570)(obj->+0x180->+0x28, (obj->+0xD8 + obj->+0x1A0 *
// 0x60)->+0x24), func_276498 (0x276498)(obj->+0x180->+0x28) with 0.0f, func_276460 (0x276460)(obj->+0x180->+0x28,
// obj->+0xEC->+0x20); when +0x2A4 is set also func_1D7F70 (0x1D7F70)(a + q->+0x34 * a->+0x24 + 0x4C, q + 0x4C,
// q->+0x24 * q->+0x2C, a, a->+0x24) for a = obj->+0x180->+0x28 and q = obj->+0xF0->+0x20; +0x1D0 = 0 and +0x198 =
// obj->+0x180->+0x28; returns obj->+0x180
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102258, StartAnim_102258, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0x1A0) * 0x60 + g.ld32(obj + 0xD8);
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0x180) + 0x28), g.ld32(entry + 0x24)});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0x180) + 0x28)});
    const bool copy = g.ld32(obj + 0x2A4) != 0;
    call(rdram, ctx, runtime, 0x276460u, {g.ld32(g.ld32(obj + 0x180) + 0x28), g.ld32(g.ld32(obj + 0xEC) + 0x20)});
    if (copy)
    {
        const uint32_t a = g.ld32(g.ld32(obj + 0x180) + 0x28);
        const uint32_t q = g.ld32(g.ld32(obj + 0xF0) + 0x20);
        const uint32_t stride = g.ld32(a + 0x24);
        setReg(ctx, 3, g.ld32(q + 0x24));
        call(rdram, ctx, runtime, 0x1D7F70u,
             {a + g.ld32(q + 0x34) * stride + 0x4C, q + 0x4C, g.ld32(q + 0x24) * g.ld32(q + 0x2C), a, stride});
    }
    g.st32(obj + 0x1D0, 0);
    const uint32_t p = g.ld32(obj + 0x180);
    g.st32(obj + 0x198, g.ld32(p + 0x28));
    setReg(ctx, 3, g.ld32(p + 0x28));
    ret(ctx, p);
}
