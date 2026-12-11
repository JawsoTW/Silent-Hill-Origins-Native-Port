// 0x300FC0 MpegPutChromaXY (motion): chroma with a half-pixel step right and down (the average of four, +2 >> 2); the row
// pointers step in turn (src after reading, next before); the second part runs when the low 16 bits of its count are
// not 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x300FC0, MpegPutChromaXY, ps2x_decomp::Leaf | ps2x_decomp::Void)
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
    const Quad two = halves(2), zero;
    uint32_t flags = 1; // bit 0: the second half is still to do; bit 15: in a half's first part
    Quad above;
    // a source row plus itself one pixel on (eight halfwords); src steps on after the loads
    auto rowSum = [&] {
        const Quad pair = ldPair(g, src, next);
        const Quad row = qfsrv(pair, pair, mtsab(ctx, mo.offset));
        const Quad here = pextlb(row);
        src += stride;
        mtsab(ctx, 1);
        return paddh(here, pextlb(qfsrv(zero, row, 1)));
    };
    auto pass = [&] {
        do
        {
            next += stride;
            const Quad row = rowSum();
            --rows;
            const Quad sum = paddh(row, above);
            above = row;
            sq(g, out, psrlh(paddh(sum, two), 2));
            out += stride * 2;
        } while (rows > 0);
    };
    for (;;)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        flags |= 0x8000;
        above = rowSum();
        if (rows != 0)
            pass();
        for (;;)
        {
            src += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            next += 0x140;
            const bool more = (flags & 0x8000) != 0 && (rows & 0xFFFF) != 0;
            flags &= 0x7FFF;
            if (!more)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        const bool again = (flags & 1) != 0;
        flags &= 0xFFFE;
        if (!again)
            break;
    }
    retVoid(ctx);
}
