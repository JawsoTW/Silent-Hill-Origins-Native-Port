// 0x326F60 CopyWords(dst, src, bytes): copies bytes / 4 words from src to dst, in order; returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x326F60, CopyWords, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t words = arg(ctx, 2) >> 2;
    for (uint32_t i = 0; i < words; ++i, dst += 4, src += 4)
        g.st32(dst, g.ld32(src));
    ret(ctx, 0);
}
