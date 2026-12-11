// 0x311478 InitSpan (unused, unused, unused, s): s->+0x50 = &s->+0x10, +8 = 1.0, the halfword +0x54 = 0, +0 = +4 = +0xC = 0;
// returns s, f0 = 1.0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x311478, InitSpan, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 3);
    ctx->f[0] = fbits(0x3F800000u);
    g.st32(s + 0x50, s + 0x10);
    g.stf(s + 8, ctx->f[0]);
    g.st16(s + 0x54, 0);
    g.st32(s + 0, 0);
    g.st32(s + 4, 0);
    g.st32(s + 0xC, 0);
    ret(ctx, s);
}
