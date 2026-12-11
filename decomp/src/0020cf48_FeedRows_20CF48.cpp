// 0x20CF48 FeedRows(cinfo, a1, a2, a3, input t0, &inRow t1, rowsAvail t2): passes rows on through the buffer record
// (+0x1B0: {+8 array, +0xC row pointers, +0x10 rows per strip, +0x14 strip start, +0x18 rows in strip}). At a strip's
// start its rows are fetched (the memory manager +4's +0x1C callback(cinfo, array, start, rows, 0)). As many rows as
// fit (what is left of the strip, of the input, and of the image height +0x74) go to the +0x1CC stage's +4
// callback(cinfo, rowPointers + filled * 4, input + inRow * 4, n); the input row and the strip fill move on, and a
// full strip starts the next one. Returns the new fill, or the new strip start when the strip was full.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20CF48, FeedRows, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 4), inRowAt = arg(ctx, 5), rowsAvail = arg(ctx, 6);
    const Frame frame(ctx, 0x70);

    const uint32_t rec = g.ld32(cinfo + 0x1B0u);
    if (g.ld32(rec + 0x18u) == 0)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(mem + 0x1Cu);
        setReg(ctx, 3, mem);
        setReg(ctx, 8, 0);
        g.st32(rec + 0xCu, call(rdram, ctx, runtime, fn, {cinfo, g.ld32(rec + 8u), g.ld32(rec + 0x14u),
                                                          g.ld32(rec + 0x10u)}));
    }
    const uint32_t filled = g.ld32(rec + 0x18u);
    const uint32_t inRow = g.ld32(inRowAt);
    uint32_t n = g.ld32(rec + 0x10u) - filled;
    uint32_t limit = rowsAvail - inRow;
    if (limit < n)
        n = limit;
    const uint32_t height = g.ld32(cinfo + 0x74u);
    limit = height - g.ld32(rec + 0x14u);
    if (limit < n)
        n = limit;
    const uint32_t stage = g.ld32(cinfo + 0x1CCu);
    const uint32_t fn = g.ld32(stage + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 8, height);
    setReg(ctx, 9, filled * 4u);
    setReg(ctx, 10, limit);
    call(rdram, ctx, runtime, fn, {cinfo, g.ld32(rec + 0xCu) + filled * 4u, input + inRow * 4u, n});
    g.st32(inRowAt, g.ld32(inRowAt) + n);
    const uint32_t now = g.ld32(rec + 0x18u) + n;
    g.st32(rec + 0x18u, now);
    const uint32_t strip = g.ld32(rec + 0x10u);
    if (now < strip)
        return ret(ctx, now);
    g.st32(rec + 0x18u, 0);
    const uint32_t start = g.ld32(rec + 0x14u) + strip;
    g.st32(rec + 0x14u, start);
    ret(ctx, start);
}
