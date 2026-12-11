// 0x101F38 SetAnim_101F38(obj, anim, y): +0x1AC = -1, +0x1A8 = anim, flips the buffer index +0xE0 (the
// old buffer obj->+0x188[old] goes to +0x194, the new one to +0x190, and to +0x19C when +0x1D4 is 0), func_275570
// (0x275570)(obj->+0xF0->+0x20, (obj->+0xD8 + anim * 0x60)->+0x24), func_276498 (0x276498)(obj->+0xF0->+0x20) with
// 0.0f, then +0x1E4 = y, +0x19C = obj->+0xF0->+0x20, +0x1CC, +0x1D4, +0x2A4 = 1; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101F38, SetAnim_101F38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), anim = arg(ctx, 1), y = arg(ctx, 2);
    g.st32(obj + 0x1AC, 0xFFFFFFFFu);
    g.st32(obj + 0x1A8, anim);
    const uint32_t old = g.ld32(obj + 0xE0);
    const uint32_t now = old ^ 1;
    const uint32_t oldBuffer = g.ld32(obj + 0x188 + old * 4);
    g.st32(obj + 0xE0, now);
    g.st32(obj + 0x194, oldBuffer);
    const uint32_t buffer = g.ld32(obj + 0x188 + now * 4);
    g.st32(obj + 0x190, buffer);
    if (g.ld32(obj + 0x1D4) == 0)
        g.st32(obj + 0x19C, buffer);
    const uint32_t entry = anim * 0x60 + g.ld32(obj + 0xD8);
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xF0) + 0x20), g.ld32(entry + 0x24), y, oldBuffer});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    g.st32(obj + 0x1E4, y);
    g.st32(obj + 0x1CC, 1);
    g.st32(obj + 0x19C, g.ld32(g.ld32(obj + 0xF0) + 0x20));
    g.st32(obj + 0x1D4, 1);
    g.st32(obj + 0x2A4, 1);
    setReg(ctx, 3, 1);
    ret(ctx, 1);
}
