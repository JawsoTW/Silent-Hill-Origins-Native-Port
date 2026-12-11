// 0x2314C0 GetEngineInfo2314C0(what, out): a switch over what 1-5 (jump table at 0x6AAA20) that stores one value at
// out and returns 1: 1 = the word at gp-0x714C, only when the mode record's (*(gp-0x7BD8)) depth (+8) isn't 32 and the
// word at gp-0x7150 is set (else returns 0); 2 = the low byte of the doubleword at gp-0x7B70 with bits 32-39 of it
// moved to bits 24-31; 3 = the word at gp-0x7BA0; 4 = 0 when the word at 0x6B4180 is set, else the float at
// gp-0x6EEC (also left in f0); 5 = the word at gp-0x7B50. Anything else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2314C0, GetEngineInfo2314C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), out = arg(ctx, 1);
    switch (arg(ctx, 0))
    {
    case 1:
        if (g.ld32(g.ld32(gp - 0x7BD8u) + 8u) == 0x20u || g.ld32(gp - 0x7150u) == 0)
            return ret(ctx, 0);
        g.st32(out, g.ld32(gp - 0x714Cu));
        return ret(ctx, 1);
    case 2:
    {
        const uint64_t word = g.ld64(gp - 0x7B70u);
        const uint64_t high = static_cast<uint64_t>(static_cast<int64_t>(word) >> 8) & 0xFF000000ull;
        g.st32(out, static_cast<uint32_t>((word & 0xFFu) | high));
        return ret(ctx, 1);
    }
    case 3:
        g.st32(out, g.ld32(gp - 0x7BA0u));
        return ret(ctx, 1);
    case 4:
        ctx->f[0] = g.ldf(gp - 0x6EECu);
        if (g.ld32(0x6B4180u) != 0)
            g.st32(out, 0);
        else
            g.stf(out, ctx->f[0]);
        return ret(ctx, 1);
    case 5:
        g.st32(out, g.ld32(gp - 0x7B50u));
        return ret(ctx, 1);
    default:
        return ret(ctx, 0);
    }
}
