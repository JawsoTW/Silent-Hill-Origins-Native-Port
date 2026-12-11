// 0x300888 MpegClampBlocks (pixels, values): six 8x8 blocks of halfwords clamped to 0..255 (the 0x00FF halfwords kept in the code at
// 0x300930) and packed to bytes (the loop runs on through those data words, harmless as code, to the jr at 0x300940)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x300888, MpegClampBlocks, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    uint32_t out = arg(ctx, 0), values = arg(ctx, 1);
    const Quad max = lq(g, 0x300930u), zero;
    for (int left = 0x18; left != 0; left -= 4)
    {
        Quad v[8];
        for (int i = 0; i < 8; ++i)
            v[i] = pmaxh(pminh(lq(g, values + i * 0x10), max), zero);
        values += 0x80;
        for (int i = 0; i < 4; ++i)
            sq(g, out + i * 0x10, ppacb(v[2 * i + 1], v[2 * i]));
        out += 0x40;
    }
    retVoid(ctx);
}
