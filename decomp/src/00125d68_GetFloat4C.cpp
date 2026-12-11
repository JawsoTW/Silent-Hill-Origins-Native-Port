// 0x125D68 GetFloat4C(obj): obj+0xC00 -> +0x54 -> +0x10 -> +0 -> the float at +0x4C (in f0); 0.0 when +0xC00 is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125D68, GetFloat4C, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0xC00);
    if (p == 0)
        return fret(ctx, 0.0f);
    const uint32_t q = g.ld32(g.ld32(g.ld32(p + 0x54) + 0x10));
    fret(ctx, g.ldf(q + 0x4C));
}
