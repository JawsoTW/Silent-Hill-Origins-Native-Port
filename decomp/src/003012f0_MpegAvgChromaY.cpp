// 0x3012F0 MpegAvgChromaY (motion): MpegPutChromaY's rows averaged into the destination, rounding up only above 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x3012F0, MpegAvgChromaY, ps2x_decomp::Leaf | ps2x_decomp::Void)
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
    const Quad one = halves(1);
    const uint32_t shift = mtsab(ctx, mo.offset);
    uint32_t flags = 1; // bit 0: the second half is still to do; bit 15: in a half's first part
    Quad above;
    auto readRow = [&] {
        const Quad pair = ldPair(g, src, next);
        return pextlb(qfsrv(pair, pair, shift));
    };
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            const Quad row = readRow();
            --rows;
            const Quad sum = paddh(row, above);
            above = row;
            const Quad v = paddh(psrlh(paddh(sum, one), 1), lq(g, out));
            sq(g, out, psrlh(paddh(v, positiveBits(v)), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    for (;;)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        above = readRow();
        flags |= 0x8000;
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
