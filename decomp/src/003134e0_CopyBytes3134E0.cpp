// 0x3134E0 CopyBytes3134E0 (dst, src, n): copies n bytes forwards, one at a time; v0 = the last byte (left as it was for n = 0)
#include "decomp_d.h"

PS2X_DECOMP(0x3134E0, CopyBytes3134E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    if (reg64(ctx, 6) == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t left = arg(ctx, 2) - 1, b = 0;
    do
    {
        b = g.ld8(src++);
        g.st8(dst++, static_cast<uint8_t>(b));
    } while (left-- != 0);
    ret(ctx, b);
}
