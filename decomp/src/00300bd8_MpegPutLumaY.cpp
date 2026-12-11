// 0x300BD8 MpegPutLumaY (motion): luma with a half-pixel step down: each row the rounded average of a source row and the one
// below it; the +8 rows (none when 0), then (sources 0x80 on) the +0xC rows, carrying on from the last row read
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x300BD8, MpegPutLumaY, ps2x_decomp::Leaf | ps2x_decomp::Void)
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
    const Quad one = halves(1);
    const Quad a = lq(g, src), b = lq(g, next);
    const uint32_t shift = mtsab(ctx, mo.offset);
    const Quad first = qfsrv(b, a, shift);
    Quad lo = pextlb(first), hi = pextub(first); // the row above
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            const Quad row = qfsrv(lq(g, next), lq(g, src), shift);
            const Quad rowLo = pextlb(row), rowHi = pextub(row);
            --rows;
            const Quad sumLo = paddh(lo, rowLo), sumHi = paddh(hi, rowHi);
            lo = rowLo;
            hi = rowHi;
            sq(g, out, psrlh(paddh(sumLo, one), 1));
            sq(g, out + 0x10, psrlh(paddh(sumHi, one), 1));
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
