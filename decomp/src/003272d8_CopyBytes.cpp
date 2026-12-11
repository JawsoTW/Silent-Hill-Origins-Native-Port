// 0x3272D8 CopyBytes (dst, src, n): copies n bytes one at a time, front to back; returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3272D8, CopyBytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t n = arg(ctx, 2);
    for (uint32_t i = 0; i < n; ++i)
        g.st8(dst++, g.ld8(src++));
    ret(ctx, 0);
}
