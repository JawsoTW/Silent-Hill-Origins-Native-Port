// 0x120E10 MakeShadow_120E10(obj, x): when +0xE84 is set and there is no shadow yet (+0xC9C): +0xC00 = s =
// func_146F80 (0x146F80)(func_2023C0 (0x2023C0)(100, 2), x) with s->+0x5C = obj->+0x40 + 0x10 and s->+0x50 = obj +
// 0x44; the 64 bytes at obj->+0x40 + 0x10 are copied to +0xC10, which s->+0x54->+0x10->+8 then points at;
// func_2ABC18 (0x2ABC18)(s->+0x54, 0) twice; the 12 bytes at q + 0x30 (or at address 0x30 when q->+0x5C->+0x40 has
// bit 2, as the game has it) go to +0xEF0 and q->+0x4C to +0xEFC, for q = s->+0x54->+0x10->+0; returns q
#include "ps2x_decomp.h"

PS2X_DECOMP(0x120E10, MakeShadow_120E10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    setReg(ctx, 2, g.ld32(obj + 0xE84));
    if (g.ld32(obj + 0xE84) == 0)
    {
        retVoid(ctx);
        return;
    }
    if (g.ld32(obj + 0xC9C) != 0)
    {
        ret(ctx, g.ld32(obj + 0xC9C));
        return;
    }
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x64, 2});
    const uint32_t shadow = call(rdram, ctx, runtime, 0x146F80u, {mem, x});
    g.st32(obj + 0xC00, shadow);
    g.st32(shadow + 0x5C, g.ld32(obj + 0x40) + 0x10);
    g.st32(g.ld32(obj + 0xC00) + 0x50, obj + 0x44);
    const uint32_t from = g.ld32(obj + 0x40) + 0x10;
    g.stu64(obj + 0xC10 + 0x0, g.ldu64(from + 0x0));
    g.stu64(obj + 0xC10 + 0x8, g.ldu64(from + 0x8));
    g.stu64(obj + 0xC10 + 0x10, g.ldu64(from + 0x10));
    g.stu64(obj + 0xC10 + 0x18, g.ldu64(from + 0x18));
    g.stu64(obj + 0xC10 + 0x20, g.ldu64(from + 0x20));
    g.stu64(obj + 0xC10 + 0x28, g.ldu64(from + 0x28));
    g.stu64(obj + 0xC10 + 0x30, g.ldu64(from + 0x30));
    g.stu64(obj + 0xC10 + 0x38, g.ldu64(from + 0x38));
    g.st32(g.ld32(g.ld32(g.ld32(obj + 0xC00) + 0x54) + 0x10) + 8, obj + 0xC10);
    setReg(ctx, 6, obj + 0xC10);
    setReg64(ctx, 7, g.ldu64(from + 0x30)); // a3 and t0 still hold the last two words copied
    setReg64(ctx, 8, g.ldu64(from + 0x38));
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0xC00) + 0x54), 0});
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0xC00) + 0x54), 0});
    const uint32_t q = g.ld32(g.ld32(g.ld32(g.ld32(obj + 0xC00) + 0x54) + 0x10));
    const uint32_t src = (g.ld32(g.ld32(q + 0x5C) + 0x40) & 2) != 0 ? 0x30u : q + 0x30;
    g.stu64(obj + 0xEF0, g.ldu64(src));
    g.st32(obj + 0xEF8, g.ld32(src + 8));
    const uint32_t q2 = g.ld32(g.ld32(g.ld32(g.ld32(obj + 0xC00) + 0x54) + 0x10));
    ctx->f[0] = g.ldf(q2 + 0x4C);
    g.stf(obj + 0xEFC, ctx->f[0]);
    ret(ctx, q2);
}
