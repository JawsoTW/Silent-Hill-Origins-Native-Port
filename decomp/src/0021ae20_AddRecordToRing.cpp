// 0x21AE20 AddRecordToRing(ring, source, value): a new record from 0x21B348() gets source's first 12 bytes (the
// first 8 copied unaligned) and value at +0xC, and goes into the circular list ring {+4 last, +8 count} (link at
// record+0x10) after the last record, becoming the last. Returns 0, or -1 when no record could be had.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AE20, AddRecordToRing, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = arg(ctx, 0), source = arg(ctx, 1), value = arg(ctx, 2);
    const uint32_t record = call(rdram, ctx, runtime, 0x21B348u, {});
    if (record == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint64_t head = g.ldu64(source);
    const uint32_t third = g.ld32(source + 0x8u);
    g.stu64(record, head);
    g.st32(record + 0x8u, third);
    g.st32(record + 0xCu, value);
    const uint32_t last = g.ld32(ring + 0x4u);
    if (last == 0)
    {
        g.st32(record + 0x10u, record); // the only record links to itself
        g.st32(ring + 0x8u, 1);
        g.st32(ring + 0x4u, record);
    }
    else
    {
        g.st32(record + 0x10u, g.ld32(last + 0x10u));
        g.st32(g.ld32(ring + 0x4u) + 0x10u, record);
        g.st32(ring + 0x4u, record);
        g.st32(ring + 0x8u, g.ld32(ring + 0x8u) + 1u);
    }
    ret(ctx, 0);
}
