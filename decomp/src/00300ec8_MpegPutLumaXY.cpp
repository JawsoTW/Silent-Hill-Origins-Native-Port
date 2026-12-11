// 0x300EC8 MpegPutLumaXY (motion): luma with a half-pixel step right and down: each pixel the rounded average of four (+2, >>2);
// the +8 rows (none when 0), then (sources 0x80 on) the +0xC rows, carrying on from the last row read
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x300EC8, MpegPutLumaXY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    const Quad two = halves(2);
    // a source row plus itself one pixel on, as two halves of eight halfwords
    auto pairSum = [&](Quad &lo, Quad &hi) {
        const Quad a = lq(g, src), b = lq(g, next);
        const uint32_t shift = mtsab(ctx, mo.offset);
        const Quad row = qfsrv(b, a, shift), after = qfsrv(a, b, shift);
        lo = pextlb(row);
        hi = pextub(row);
        mtsab(ctx, 1);
        const Quad right = qfsrv(after, row, 1);
        lo = paddh(lo, pextlb(right));
        hi = paddh(hi, pextub(right));
    };
    Quad lo, hi; // the row above
    pairSum(lo, hi);
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            Quad rowLo, rowHi;
            pairSum(rowLo, rowHi);
            --rows;
            const Quad sumLo = paddh(lo, rowLo), sumHi = paddh(hi, rowHi);
            lo = rowLo;
            hi = rowHi;
            sq(g, out, psrlh(paddh(sumLo, two), 2));
            sq(g, out + 0x10, psrlh(paddh(sumHi, two), 2));
            out += stride * 2;
        } while (rows > 0);
    };
    if (rows != 0)
        pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
