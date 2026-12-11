// 0x119620 SetTarget_119620(obj, src, size): for a kind (+0x1E4) of 0 or 1 with size 12, or kind 2 with size 16,
// the 12 bytes at src are copied to +0xD4 and passed along +0xD4 -> +0xE0 -> +0xEC -> +0x1C0 (kind 2 also sets the
// float +0x230 = src->+0xC); then when +0x280 is set, +0x284 = 0 and +0x288 = 1; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119620, SetTarget_119620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1), size = arg(ctx, 2);
    const int32_t kind = static_cast<int32_t>(g.ld32(obj + 0x1E4));
    const auto copy12 = [&](uint32_t to, uint32_t from)
    {
        g.stu64(to, g.ldu64(from)); // ldl/ldr + sdl/sdr: 8 bytes at any alignment
        g.st32(to + 8, g.ld32(from + 8));
    };
    const bool take = (kind == 0 || kind == 1) ? size == 12 : (kind == 2 && size == 16);
    if (take)
    {
        copy12(obj + 0xD4, src);
        copy12(obj + 0xE0, obj + 0xD4);
        copy12(obj + 0xEC, obj + 0xE0);
        copy12(obj + 0x1C0, obj + 0xEC);
        if (kind == 2)
        {
            ctx->f[0] = g.ldf(src + 0xC);
            g.stf(obj + 0x230, ctx->f[0]);
        }
    }
    if (g.ld32(obj + 0x280) != 0)
    {
        g.st32(obj + 0x284, 0);
        g.st32(obj + 0x288, 1);
    }
    ret(ctx, 1);
}
