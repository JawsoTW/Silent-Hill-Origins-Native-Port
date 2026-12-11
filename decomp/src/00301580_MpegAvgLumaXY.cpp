// 0x301580 MpegAvgLumaXY (motion): MpegPutLumaXY's rows averaged into the destination ((old + new + 1) >> 1); the four-pixel
// average rounds with +2 on the first row only: the loop sets that register to 1 for the averaging and keeps it (as the
// game does it, +1 from the second row on)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x301580, MpegAvgLumaXY, ps2x_decomp::Leaf | ps2x_decomp::Void)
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
    Quad round = halves(2);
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
            Quad newLo = paddh(lo, rowLo), newHi = paddh(hi, rowHi);
            lo = rowLo;
            hi = rowHi;
            newLo = psrlh(paddh(newLo, round), 2);
            newHi = psrlh(paddh(newHi, round), 2);
            newLo = paddh(newLo, lq(g, out));
            newHi = paddh(newHi, lq(g, out + 0x10));
            round = halves(1);
            sq(g, out, psrlh(paddh(newLo, round), 1));
            sq(g, out + 0x10, psrlh(paddh(newHi, round), 1));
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
