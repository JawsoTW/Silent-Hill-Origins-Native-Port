// 0x3013D8 MpegAvgLumaX (motion): MpegPutLumaX's rows averaged into the destination: the low eight pixels round up ((old + new +
// 1) >> 1), the high eight round up only above 0 (as the game does it)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x3013D8, MpegAvgLumaX, ps2x_decomp::Leaf | ps2x_decomp::Void)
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
    auto pass = [&] {
        do
        {
            const Quad a = lq(g, src), b = lq(g, next);
            const uint32_t shift = mtsab(ctx, mo.offset);
            const Quad row = qfsrv(b, a, shift), after = qfsrv(a, b, shift);
            Quad lo = pextlb(row);
            --rows;
            Quad hi = pextub(row);
            mtsab(ctx, 1);
            const Quad right = qfsrv(after, row, 1);
            lo = psrlh(paddh(paddh(lo, pextlb(right)), one), 1);
            hi = psrlh(paddh(paddh(hi, pextub(right)), one), 1);
            lo = paddh(lo, lq(g, out));
            hi = paddh(hi, lq(g, out + 0x10));
            sq(g, out, psrlh(paddh(lo, one), 1));
            sq(g, out + 0x10, psrlh(paddh(hi, positiveBits(hi)), 1));
            src += stride;
            next += stride;
            out += stride * 2;
        } while (rows > 0);
    };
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
