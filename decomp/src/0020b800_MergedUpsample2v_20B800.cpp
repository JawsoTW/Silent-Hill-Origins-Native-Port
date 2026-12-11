// 0x20B800 MergedUpsample2v(cinfo, input, &inRowGroup, inRowGroups, output t0, &outRow t1, outRowsAvail t2):
// libjpeg's merged_2v_upsample (upsampler +0x1C4: {+0xC upmethod, +0x20 spare row, +0x24 spare full, +0x28 row
// width, +0x2C rows to go}). A full spare row is copied out (Call1D7F70ForPairs = jcopy_sample_rows) as the one row
// of this call. Otherwise up to two rows (no more than the rows to go and the room) are made by upmethod(cinfo,
// input, inRowGroup, rows) into the output, the second into the spare row when there is room for only one (then
// marked full). The output row and the rows to go move on; the input row group only when no spare row is left full.
// Returns the new row group, or the spare-full flag.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20B800, MergedUpsample2v, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 1), inRowGroupAt = arg(ctx, 2);
    const uint32_t output = arg(ctx, 4), outRowAt = arg(ctx, 5), outRowsAvail = arg(ctx, 6);
    const Frame frame(ctx, 0x60);
    const uint32_t rows = frame.at(0);

    const uint32_t up = g.ld32(cinfo + 0x1C4u);
    uint32_t count;
    if (g.ld32(up + 0x24u) != 0)
    {
        count = 1;
        setReg(ctx, 8, 1);
        setReg(ctx, 9, g.ld32(up + 0x28u));
        call(rdram, ctx, runtime, 0x2121D0u, {up + 0x20u, 0u, output + g.ld32(outRowAt) * 4u, 0u}); // Call1D7F70ForPairs
        g.st32(up + 0x24u, 0);
    }
    else
    {
        const uint32_t toGo = g.ld32(up + 0x2Cu), outRow = g.ld32(outRowAt);
        count = 1u < toGo ? 2u : toGo;
        const uint32_t room = outRowsAvail - outRow;
        if (room < count)
            count = room;
        const uint32_t at = outRow * 4u + output;
        g.st32(rows, g.ld32(at));
        if (count >= 2)
            g.st32(rows + 4u, g.ld32(at + 4u));
        else
        {
            g.st32(rows + 4u, g.ld32(up + 0x20u));
            g.st32(up + 0x24u, 1);
        }
        const uint32_t fn = g.ld32(up + 0xCu);
        setReg(ctx, 2, fn);
        setReg(ctx, 3, g.ld32(at));
        setReg(ctx, 9, 1);
        setReg(ctx, 10, room);
        setReg(ctx, 11, input);
        call(rdram, ctx, runtime, fn, {cinfo, input, g.ld32(inRowGroupAt), rows});
    }
    g.st32(outRowAt, g.ld32(outRowAt) + count);
    g.st32(up + 0x2Cu, g.ld32(up + 0x2Cu) - count);
    const uint32_t spareFull = g.ld32(up + 0x24u);
    if (spareFull != 0)
        return ret(ctx, spareFull);
    const uint32_t group = g.ld32(inRowGroupAt) + 1u;
    g.st32(inRowGroupAt, group);
    ret(ctx, group);
}
