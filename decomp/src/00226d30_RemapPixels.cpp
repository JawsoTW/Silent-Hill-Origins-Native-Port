// 0x226D30 RemapPixels(dst, src, count): copies count 4-byte pixels from src to dst, passing the first three bytes
// of each through the 256-byte table at engine globals + 0xC (plus the offset at 0x6B3E90) and copying the fourth
// (alpha) as is. A count whose low 32 bits are 0 but is not 0 runs 2^32 times, as the game's loop does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226D30, RemapPixels, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t tableBase = g.ld32(0x6B3E90u);
    const uint32_t table = tableBase + 0x730FD4u;
    if (reg64(ctx, 6) == 0)
        return ret(ctx, tableBase);
    uint32_t left = arg(ctx, 2);
    uint32_t alpha;
    do
    {
        g.st8(dst + 0, g.ld8(table + g.ld8(src + 0)));
        g.st8(dst + 1, g.ld8(table + g.ld8(src + 1)));
        g.st8(dst + 2, g.ld8(table + g.ld8(src + 2)));
        alpha = g.ld8(src + 3);
        g.st8(dst + 3, static_cast<uint8_t>(alpha));
        src += 4;
        dst += 4;
    } while (--left != 0);
    ret(ctx, alpha);
}
