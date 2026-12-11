// 0x181618 GetRingSpace(ring, outAddr, outSize, outAddr2, outSize2): the free space of a packet buffer. Before it is
// started (ring->+0 == 0): the inline buffer (ring + 4 + used +0x2C, 0x28 - used) and {+0x30, +0x3C}. Else from the
// ring {base +0x30, write offset +0x34, read offset +0x38, end +0x3C}: one piece {base + write, end - read, 0, 0} or,
// when it wraps, two: {base + write, end - write} and {base, the rest}. Returns the last value it read or wrote.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181618, GetRingSpace, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0), o1 = arg(ctx, 1), o2 = arg(ctx, 2), o3 = arg(ctx, 3), o4 = arg(ctx, 4);
    if (g.ld32(r) == 0)
    {
        g.st32(o1, r + g.ld32(r + 0x2C) + 4);
        g.st32(o2, 0x28u - g.ld32(r + 0x2C));
        const uint32_t base = g.ld32(r + 0x30);
        g.st32(o3, base);
        g.st32(o4, g.ld32(r + 0x3C));
        return ret(ctx, base);
    }
    const uint32_t end = g.ld32(r + 0x3C), rd = g.ld32(r + 0x38), wr = g.ld32(r + 0x34);
    const uint32_t room = end - rd;
    const uint32_t base = g.ld32(r + 0x30);
    if (!(static_cast<int32_t>(end - wr) < static_cast<int32_t>(room)))
    {
        g.st32(o1, base + wr);
        g.st32(o2, room);
        g.st32(o3, 0);
        g.st32(o4, 0);
        return ret(ctx, base + wr);
    }
    g.st32(o1, base + wr);
    g.st32(o2, g.ld32(r + 0x3C) - g.ld32(r + 0x34));
    g.st32(o3, g.ld32(r + 0x30));
    const uint32_t rest = room - (g.ld32(r + 0x3C) - g.ld32(r + 0x34));
    g.st32(o4, rest);
    ret(ctx, rest);
}
