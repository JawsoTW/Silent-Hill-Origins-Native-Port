// 0x3010C0 MpegAvgLuma (motion): averages 16-pixel luma rows into the destination halfwords ((old + new + 1) >> 1); the +8 rows,
// then (sources 0x80 on) the +0xC rows
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x3010C0, MpegAvgLuma, ps2x_decomp::Leaf | ps2x_decomp::Void)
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
    const uint32_t shift = mtsab(ctx, mo.offset);
    auto pass = [&] {
        do
        {
            const Quad row = qfsrv(lq(g, next), lq(g, src), shift);
            const Quad lo = paddh(lq(g, out), pextlb(row)), hi = paddh(lq(g, out + 0x10), pextub(row));
            const Quad one = halves(1);
            sq(g, out, psrlh(paddh(lo, one), 1));
            sq(g, out + 0x10, psrlh(paddh(hi, one), 1));
            --rows;
            src += stride;
            out += stride * 2;
            next += stride;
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
