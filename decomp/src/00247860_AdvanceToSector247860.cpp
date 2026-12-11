// 0x247860 AdvanceToSector(position): reader state at 0x5C1180 (+0 open, +0xC/+0x10 queue end/index, +0x14 queue
// of 12-byte entries, +0x18 current position (-1 = none), +0x1C bytes left, +0x34 start). Rounds position up to a
// 2048-byte sector; when it lies in [start, limit) (limit = the next queued entry's +4 word, or current + left
// when the queue is empty) it flushes (0x247440), makes it the current position, takes the skipped bytes off
// the bytes left and returns 1. Returns 0 otherwise.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x247860, AdvanceToSector247860, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t state = 0x5C1180u;
    const uint32_t current = g.ld32(state + 0x18u);
    if (current == 0xFFFFFFFFu)
        return ret(ctx, 0);
    const uint32_t rounded = arg(ctx, 0) + 0x7FFu;
    if (g.ld32(state) == 0)
        return ret(ctx, 0);
    const int32_t position = static_cast<int32_t>(rounded & ~0x7FFu);
    const uint32_t index = g.ld32(state + 0x10u);
    uint32_t limit;
    if (index == g.ld32(state + 0xCu))
        limit = current + g.ld32(state + 0x1Cu);
    else {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(index)) * 12; // mult: sets lo/hi
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        limit = g.ld32(static_cast<uint32_t>(product) + g.ld32(state + 0x14u) + 4u);
    }
    if (position < static_cast<int32_t>(g.ld32(state + 0x34u)))
        return ret(ctx, 0);
    if (!(position < static_cast<int32_t>(limit)))
        return ret(ctx, 0);
    setReg(ctx, 3, limit);
    call(rdram, ctx, runtime, 0x247440u, {rounded, index, state, current, 0x5C0000u});
    const uint32_t skipped = static_cast<uint32_t>(position) - g.ld32(state + 0x18u);
    const uint32_t left = g.ld32(state + 0x1Cu);
    g.st32(state + 0x18u, static_cast<uint32_t>(position));
    g.st32(state + 0x1Cu, left - skipped);
    return ret(ctx, 1);
}
