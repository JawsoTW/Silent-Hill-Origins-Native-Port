// 0x3094E0 BeginBoxPair (pair, a, boxB, boxC): when a's box (min +4, max +0x10) and boxB (min +0, max +0xC) touch on all three axes (edges
// included): pair+0 = a, +0x35 = a's +0x1C byte when its +0x1E half is 0 (else 0xFF), +0x36 = 0, boxB and boxC copied to +4
// and +0x1C, +0x3C = pair+0x34, +0x40 = bits for each side of a outside boxC (1/4/0x10 max x/y/z, 2/8/0x20 min), and
// +0x144 = pair+0x44 (returned); else +0x144 = pair+0x3C (returned)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x3094E0, BeginBoxPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3);
    // each test loads boxB's value into f0, which the game leaves there
    static const uint32_t aOff[6] = {0x10, 0x14, 0x18, 4, 8, 0xC}, bOff[6] = {0, 4, 8, 0xC, 0x10, 0x14};
    bool touch = true;
    for (int i = 0; i < 6 && touch; i++)
    {
        const float av = g.ldf(a + aOff[i]);
        ctx->f[0] = g.ldf(b + bOff[i]);
        touch = i < 3 ? le_s(av, ctx->f[0]) : le_s(ctx->f[0], av);
    }
    if (!touch)
    {
        g.st32(pair + 0x144, pair + 0x3C);
        ret(ctx, pair + 0x3C);
        return;
    }
    g.st16(pair + 0x36, 0);
    g.st8(pair + 0x35, 0xFF);
    g.st32(pair, a);
    if (g.ld16(a + 0x1E) == 0)
        g.st8(pair + 0x35, g.ld8(a + 0x1C));
    {
        const uint64_t b0 = g.ldu64(b), b1 = g.ldu64(b + 8), b2 = g.ldu64(b + 0x10);
        g.stu64(pair + 4, b0);
        g.stu64(pair + 0xC, b1);
        g.stu64(pair + 0x14, b2);
        const uint64_t c0 = g.ldu64(c), c1 = g.ldu64(c + 8), c2 = g.ldu64(c + 0x10);
        g.stu64(pair + 0x1C, c0);
        g.stu64(pair + 0x24, c1);
        g.stu64(pair + 0x2C, c2);
    }
    g.st32(pair + 0x3C, pair + 0x34);
    uint32_t bits = lt_s(g.ldf(a + 0x10), g.ldf(c + 0xC)) ? 1 : 0;
    if (lt_s(g.ldf(a + 0x14), g.ldf(c + 0x10)))
        bits |= 4;
    if (lt_s(g.ldf(a + 0x18), g.ldf(c + 0x14)))
        bits |= 0x10;
    if (lt_s(g.ldf(c), g.ldf(a + 4)))
        bits |= 2;
    if (lt_s(g.ldf(c + 4), g.ldf(a + 8)))
        bits |= 8;
    ctx->f[0] = g.ldf(c + 8);
    if (lt_s(ctx->f[0], g.ldf(a + 0xC)))
        bits |= 0x20;
    g.st32(pair + 0x40, bits);
    g.st32(pair + 0x144, pair + 0x44);
    ret(ctx, pair + 0x44);
}
