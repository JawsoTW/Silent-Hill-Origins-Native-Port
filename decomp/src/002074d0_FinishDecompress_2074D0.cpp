// 0x2074D0 FinishDecompress(cinfo): libjpeg's jpeg_finish_decompress. In the scanning states (0xCD / 0xCE) without
// buffered-image mode (+0x40) it warns of too little data (code 0x43, error manager +0's first callback) when not
// every row was read (+0x8C below +0x74), ends the output pass (master +0x1A4's +4 callback) and goes to 0xD2; in
// 0xCF it goes to 0xD2; any state but 0xD2 is a bad-state error (code 0x14, the state). Then input is consumed (the
// input controller +0x1B4's first callback; 0 = suspended: returns 0) until the end of the image (+0x14 of it), the
// source is ended (+0x18's +0x18 callback) and the object reset (JpegAbort). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2074D0, FinishDecompress, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x20);

    const uint32_t state = g.ld32(cinfo + 0x14u);
    if (state - 0xCDu < 2u && g.ld32(cinfo + 0x40u) == 0)
    {
        if (g.ld32(cinfo + 0x8Cu) < g.ld32(cinfo + 0x74u))
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x43u);
            const uint32_t fn = g.ld32(g.ld32(cinfo));
            setReg(ctx, 3, fn);
            setReg(ctx, 5, err);
            call(rdram, ctx, runtime, fn, {cinfo});
        }
        const uint32_t master = g.ld32(cinfo + 0x1A4u);
        const uint32_t fn = g.ld32(master + 4u);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {cinfo});
        g.st32(cinfo + 0x14u, 0xD2u);
    }
    else
    {
        const uint32_t now = g.ld32(cinfo + 0x14u);
        if (now == 0xCFu)
            g.st32(cinfo + 0x14u, 0xD2u);
        else if (now != 0xD2u)
        {
            g.st32(g.ld32(cinfo) + 0x14u, 0x14u);
            g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x14u));
            const uint32_t err = g.ld32(cinfo);
            setReg(ctx, 3, err);
            setReg(ctx, 5, g.ld32(cinfo));
            call(rdram, ctx, runtime, g.ld32(err), {cinfo});
        }
    }
    for (;;)
    {
        const uint32_t input = g.ld32(cinfo + 0x1B4u);
        setReg(ctx, 3, input);
        if (g.ld32(input + 0x14u) != 0)
            break;
        if (call(rdram, ctx, runtime, g.ld32(input), {cinfo}) == 0)
            return ret(ctx, 0);
    }
    const uint32_t source = g.ld32(cinfo + 0x18u);
    setReg(ctx, 3, source);
    call(rdram, ctx, runtime, g.ld32(source + 0x18u), {cinfo});
    call(rdram, ctx, runtime, 0x21C068u, {cinfo}); // JpegAbort
    ret(ctx, 1);
}
