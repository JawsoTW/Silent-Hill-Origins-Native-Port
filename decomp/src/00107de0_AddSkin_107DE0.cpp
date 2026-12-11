// 0x107DE0 AddSkin_107DE0(obj, part): for a part with a model m = func_282DD0 (0x282DD0)(part) whose base
// b = func_2506A0 (0x2506A0)(m), a frame part->+0x18 with a skin s = func_282E70 (0x282E70)(frame) and its info
// i = func_21B3A8 (0x21B3A8)(frame): a zeroed 20 byte entry e from func_2023C0 (0x2023C0)(20, 2) goes on the front of
// the
// list +8 = {next, part, m, joints, count = i->+0x2C} and gets count zeroed 16 byte joints from func_202490
// (0x202490):
// each joint k = {b + n * 64, t + n * 64, ?, i->+0x30[k].f} for n = i->+0x30[k].index and t = func_282F10
// (0x282F10)(s)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107DE0, AddSkin_107DE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), part = arg(ctx, 1);
    const uint32_t model = call(rdram, ctx, runtime, 0x282DD0u, {part});
    if (model == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t base = call(rdram, ctx, runtime, 0x2506A0u, {model});
    const uint32_t frame = g.ld32(part + 0x18);
    if (frame == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t skin = call(rdram, ctx, runtime, 0x282E70u, {frame});
    if (skin == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t info = call(rdram, ctx, runtime, 0x21B3A8u, {frame});
    if (info == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t e = call(rdram, ctx, runtime, 0x2023C0u, {0x14, 2});
    if (e == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x3124F4u, {e, 0, 0x14});
    const uint32_t next = g.ld32(obj + 8);
    g.st32(obj + 8, e);
    g.st32(e + 0, next);
    g.st32(e + 4, part);
    g.st32(e + 8, model);
    const uint32_t count = g.ld32(info + 0x2C);
    g.st32(e + 0x10, count);
    const uint32_t joints = call(rdram, ctx, runtime, 0x202490u, {count << 4, 2});
    g.st32(e + 0xC, joints);
    call(rdram, ctx, runtime, 0x3124F4u, {joints, 0, g.ld32(e + 0x10) << 4});
    const uint32_t target = call(rdram, ctx, runtime, 0x282F10u, {skin});
    setReg(ctx, 7, 0);
    if (static_cast<int32_t>(g.ld32(e + 0x10)) <= 0)
    {
        ret(ctx, g.ld32(e + 0x10));
        return;
    }
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(e + 0x10)); ++k)
    {
        const uint32_t src = g.ld32(info + 0x30) + k * 8;
        ctx->f[0] = g.ldf(src + 4);
        g.stf(g.ld32(e + 0xC) + k * 16 + 0xC, ctx->f[0]);
        const uint32_t at = g.ld32(src) << 6;
        g.st32(g.ld32(e + 0xC) + k * 16 + 4, target + at);
        g.st32(g.ld32(e + 0xC) + k * 16 + 0, base + at);
    }
    ret(ctx, 0);
}
