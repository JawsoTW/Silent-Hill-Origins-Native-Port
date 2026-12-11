// 0x1E3EC8 CopyFloatsC8To01(dst, src): dst[0] = float src+0xC, dst[1] = float src+8 (bits copied as they are; f0 is
// left holding the first one).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3EC8, CopyFloatsC8To01, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t a = g.ld32(src + 0xCu);
    g.st32(dst, a);
    const uint32_t b = g.ld32(src + 8u);
    g.st32(dst + 4u, b);
    ctx->f[0] = asFloat(a);
    ctx->f[1] = asFloat(b);
    retVoid(ctx);
}
