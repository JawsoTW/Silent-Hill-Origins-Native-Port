// 0x181760 RingBufferSpans(start*, len*, wrapStart*, wrapLen*, ring, pos): splits the part of a ring buffer
// (base ring+0x44, size +0x48, read start +0x4C) that is free behind pos into at most two spans. Within 0x400 of the
// start nothing is free: both spans are the base with length 0. Otherwise the free length, (pos + size - start -
// 0x400) mod size rounded down to 0x400s, starts at base + start and, if it runs past the end, wraps to the base.
// A size of 0 hits the game's "break 7" before the division. Leaves lo / hi from the div and v0 as the game does.
#include "ps2x_decomp.h"
#include "decomp_d.h"

PS2X_DECOMP(0x181760, RingBufferSpans, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t startOut = arg(ctx, 0), lenOut = arg(ctx, 1), wrapOut = arg(ctx, 2), wrapLenOut = arg(ctx, 3);
    const uint32_t ring = arg(ctx, 4), pos = arg(ctx, 5);
    const uint32_t size = g.ld32(ring + 0x48u), start = g.ld32(ring + 0x4Cu);
    if (size == 0)
        divZeroBreak(rdram, ctx, runtime);
    divLo(ctx, pos + size - start - 0x400u, size);
    const int32_t rem = static_cast<int32_t>(ctx->hi);
    if (pos - start < 0x400u) // nothing free
    {
        g.st32(startOut, g.ld32(ring + 0x44u));
        g.st32(lenOut, 0u);
        g.st32(wrapOut, g.ld32(ring + 0x44u));
        g.st32(wrapLenOut, 0u);
        return ret(ctx, g.ld32(ring + 0x44u));
    }
    const uint32_t free = static_cast<uint32_t>((rem < 0 ? rem + 0x3FF : rem) >> 10) << 10;
    const uint32_t first = g.ld32(ring + 0x44u) + start;
    if (!(static_cast<int32_t>(size - start) < static_cast<int32_t>(free))) // one span
    {
        g.st32(startOut, first);
        g.st32(lenOut, free);
        g.st32(wrapOut, 0u);
        g.st32(wrapLenOut, 0u);
        return ret(ctx, first);
    }
    g.st32(startOut, first);
    g.st32(lenOut, g.ld32(ring + 0x48u) - g.ld32(ring + 0x4Cu));
    g.st32(wrapOut, g.ld32(ring + 0x44u));
    const uint32_t rest = free - (g.ld32(ring + 0x48u) - g.ld32(ring + 0x4Cu));
    g.st32(wrapLenOut, rest);
    ret(ctx, rest);
}
