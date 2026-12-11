// 0x300E10 MpegPutChromaX (motion): chroma with a half-pixel step right (the rounded average of a pixel and the next one)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x300E10, MpegPutChromaX, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const Quad one = halves(1), zero;
    auto pass = [&] {
        do
        {
            const Quad pair = ldPair(g, src, next);
            const Quad row = qfsrv(pair, pair, mtsab(ctx, mo.offset));
            const Quad here = pextlb(row);
            --rows;
            src += stride;
            next += stride;
            mtsab(ctx, 1);
            const Quad right = pextlb(qfsrv(zero, row, 1));
            sq(g, out, psrlh(paddh(paddh(here, right), one), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    for (bool firstHalf = true;; firstHalf = false)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        pass();
        for (bool firstPart = true;; firstPart = false)
        {
            src += 0x140;
            next += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            if (!firstPart || rows == 0)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        if (!firstHalf)
            break;
    }
    retVoid(ctx);
}
