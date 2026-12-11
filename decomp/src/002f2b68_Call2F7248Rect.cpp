// 0x2F2B68 Call2F7248Rect (a, src): builds {w = src->+0x28, h = src->+0x2C (16-bit), (src->+0x30 << 10) / w, 1} at the bottom
// of its 0x20-byte frame and returns 0x2F7248(a, that, w, h, w, 1) (signed divide; by 0: the game's break 7)
#include "decomp_d.h"

PS2X_DECOMP(0x2F2B68, Call2F7248Rect, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), src = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    const uint32_t sp = frame.at(0);
    const uint32_t v = g.ld32(src + 0x30) << 10;
    const uint32_t w = g.ld16(src + 0x28), h = g.ld16(src + 0x2C);
    const uint32_t q = divLo(ctx, v, w);
    g.st32(sp, w);
    g.st32(sp + 4, h);
    if (w == 0)
        divZeroBreak(rdram, ctx, runtime);
    g.st32(sp + 0xC, 1);
    g.st32(sp + 8, q);
    jal(rdram, ctx, runtime, 0x2F7248u, {a, sp, w, h, w, 1u});
    retVoid(ctx);
}
