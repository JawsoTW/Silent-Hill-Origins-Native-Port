// 0x300798 MpegAddBlocks (pixels, residual, prediction): six 8x8 blocks: each halfword of the prediction plus the residual,
// clamped to 0..255 (the 0x00FF halfwords kept in the code at 0x300930), packed to bytes
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x300798, MpegAddBlocks, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    uint32_t out = arg(ctx, 0), residual = arg(ctx, 1), prediction = arg(ctx, 2);
    const Quad max = lq(g, 0x300930u), zero;
    for (int left = 0x18; left != 0; left -= 4)
    {
        Quad v[8];
        for (int i = 0; i < 8; ++i)
            v[i] = pmaxh(pminh(paddh(lq(g, prediction + i * 0x10), lq(g, residual + i * 0x10)), max), zero);
        for (int i = 0; i < 4; ++i)
            sq(g, out + i * 0x10, ppacb(v[2 * i + 1], v[2 * i]));
        residual += 0x80;
        out += 0x40;
        prediction += 0x80;
    }
    retVoid(ctx);
}
