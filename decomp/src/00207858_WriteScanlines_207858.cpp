// 0x207858 WriteScanlines(cinfo, lines, count): the JPEG compressor's write_scanlines. Outside state 0xCD it is a
// bad-state error (code 0x14, the state) through the error manager (+0, its first callback). With all rows written
// (next row +0x8C not below the height +0x74) it warns (code 0x7B, the error manager's +4 callback with -1) and
// returns 0. Otherwise the progress monitor (+8) gets the row and the height (64-bit, at +8 / +0x10) and its
// callback runs, then the main controller (+0x1A8)'s +4 callback(cinfo, lines, &done, count) writes them; the next
// row moves on by what was done. Returns that.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207858, WriteScanlines, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), lines = arg(ctx, 1), count = arg(ctx, 2);
    const Frame frame(ctx, 0x50);

    if (g.ld32(cinfo + 0x14u) != 0xCDu)
    {
        g.st32(g.ld32(cinfo) + 0x14u, 0x14u);
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x14u));
        const uint32_t err = g.ld32(cinfo);
        setReg(ctx, 3, err);
        setReg(ctx, 5, g.ld32(cinfo));
        call(rdram, ctx, runtime, g.ld32(err), {cinfo});
    }
    const uint32_t row = g.ld32(cinfo + 0x8Cu);
    if (!(row < g.ld32(cinfo + 0x74u)))
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x7Bu);
        const uint32_t fn = g.ld32(g.ld32(cinfo) + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 6, err);
        call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu});
        return ret(ctx, 0);
    }
    const uint32_t progress = g.ld32(cinfo + 8u);
    if (progress != 0)
    {
        g.st64(progress + 8u, row);
        g.st64(g.ld32(cinfo + 8u) + 0x10u, g.ld32(cinfo + 0x74u));
        const uint32_t monitor = g.ld32(cinfo + 8u);
        setReg(ctx, 3, monitor);
        setReg(ctx, 5, g.ld32(cinfo + 8u));
        call(rdram, ctx, runtime, g.ld32(monitor), {cinfo});
    }
    const uint32_t done = frame.at(0);
    g.st32(done, 0);
    const uint32_t main = g.ld32(cinfo + 0x1A8u);
    setReg(ctx, 3, main);
    call(rdram, ctx, runtime, g.ld32(main + 4u), {cinfo, lines, done, count});
    const uint32_t written = g.ld32(done);
    g.st32(cinfo + 0x8Cu, g.ld32(cinfo + 0x8Cu) + written);
    ret(ctx, written);
}
