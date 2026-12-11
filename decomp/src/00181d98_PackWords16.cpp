// 0x181D98 PackWords16(out, a, b, c, d, e, f, g): out[0] = f << 15 | g; out[1] = b << 28 | c << 26 | d << 15 |
// e << 14; out[2..3] = a (64-bit). Returns a's low word (sign-extended).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181D98, PackWords16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5);
    const uint32_t w1 = (arg(ctx, 5) << 14) | (arg(ctx, 4) << 15) | (arg(ctx, 3) << 26) | (arg(ctx, 2) << 28);
    g.st32(out, (arg(ctx, 6) << 15) | arg(ctx, 7));
    g.st32(out + 0xC, static_cast<uint32_t>(a >> 32));
    g.st32(out + 4, w1);
    g.st32(out + 8, static_cast<uint32_t>(a));
    ret(ctx, static_cast<uint32_t>(a));
}
