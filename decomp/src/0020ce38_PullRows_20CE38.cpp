// 0x20CE38 PullRows(cinfo, a1, a2, a3, &outRow t1): the decompressing side of FeedRows. At a strip's start its rows
// are fetched (the memory manager +4's +0x1C callback(cinfo, array, start, rows, 1)). The +0x1C4 stage's +4
// callback(cinfo, a1, a2, a3, rowPointers, &fill, rows per strip) fills rows; the rows it added go on to the +0x1CC
// stage's +4 callback(cinfo, rowPointers + oldFill * 4, 0, n) and the output row moves on by them. A full strip
// starts the next one. Returns 1 while the strip is not full, else the new strip start.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20CE38, PullRows, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), a1 = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    const uint32_t outRowAt = arg(ctx, 5);
    const Frame frame(ctx, 0x70);

    const uint32_t rec = g.ld32(cinfo + 0x1B0u);
    if (g.ld32(rec + 0x18u) == 0)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        setReg(ctx, 3, mem);
        setReg(ctx, 8, 1);
        g.st32(rec + 0xCu, call(rdram, ctx, runtime, g.ld32(mem + 0x1Cu), {cinfo, g.ld32(rec + 8u),
                                                                           g.ld32(rec + 0x14u), g.ld32(rec + 0x10u)}));
    }
    const uint32_t fillStage = g.ld32(cinfo + 0x1C4u);
    const uint32_t fn = g.ld32(fillStage + 4u);
    setReg(ctx, 2, fillStage);
    setReg(ctx, 3, fn);
    setReg(ctx, 8, g.ld32(rec + 0xCu));
    setReg(ctx, 10, g.ld32(rec + 0x10u));
    const uint32_t before = g.ld32(rec + 0x18u);
    setReg(ctx, 9, rec + 0x18u);
    call(rdram, ctx, runtime, fn, {cinfo, a1, a2, a3});
    const uint32_t after = g.ld32(rec + 0x18u);
    if (before < after)
    {
        const uint32_t n = after - before;
        const uint32_t stage = g.ld32(cinfo + 0x1CCu);
        const uint32_t fn2 = g.ld32(stage + 4u);
        setReg(ctx, 3, g.ld32(rec + 0xCu));
        setReg(ctx, 8, fn2);
        call(rdram, ctx, runtime, fn2, {cinfo, g.ld32(rec + 0xCu) + before * 4u, 0u, n});
        g.st32(outRowAt, g.ld32(outRowAt) + n);
    }
    const uint32_t strip = g.ld32(rec + 0x10u);
    if (g.ld32(rec + 0x18u) < strip)
        return ret(ctx, 1);
    const uint32_t start = g.ld32(rec + 0x14u) + strip;
    g.st32(rec + 0x18u, 0);
    g.st32(rec + 0x14u, start);
    ret(ctx, start);
}
