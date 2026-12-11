// 0x3285F0 CopyWords3285F0 (dst, src, bytes): copies bytes / 4 words one at a time, front to back; returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3285F0, CopyWords3285F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t words = arg(ctx, 2) >> 2;
    for (uint32_t i = 0; i < words; ++i, dst += 4, src += 4)
        g.st32(dst, g.ld32(src));
    ret(ctx, 0);
}
