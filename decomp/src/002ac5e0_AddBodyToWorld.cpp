// 0x2AC5E0 AddBodyToWorld (world, body, id, flags): files body under id, or under the first free id when id is -1 (first clear bit of the
// world+0x58 used words, world+4 of them, below world+0x44; returns 0 when none): marks it used, clears its +0x5C/+0x64/
// +0x60 bits, sets body+0x20 id / +0x24 world and world+0x50[id] = body, asks the body's bounds function (body type +0x18)
// into a stack box and files a returned grid object (0x2B7160) with world+0x68 bit set (cleared when none), then 0x2AD0B8
// (flags & 1), 0x2AD128 (flags & 2), clears the +0x60 bit again and calls 0x2AD350 when flags & 4. Returns world
#include "decomp_d.h"

PS2X_DECOMP(0x2AC5E0, AddBodyToWorld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t world = arg(ctx, 0), body = arg(ctx, 1), flags = arg(ctx, 3);
    uint64_t id = reg64(ctx, 6);
    if (id == ~0ull)
    {
        const uint32_t words = g.ld32(world + 4);
        uint32_t i = 0;
        while (i < words && g.ld32(g.ld32(world + 0x58) + i * 4) == 0xFFFFFFFFu)
            ++i;
        if (i == words)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t used = g.ld32(g.ld32(world + 0x58) + i * 4);
        const uint32_t limit = g.ld32(world + 0x44);
        id = i * 32;
        if (used & 1)
            for (uint32_t bit = 1;;)
            {
                bit <<= 1;
                ++id;
                if ((used & bit) == 0)
                    break;
            }
        if (!(static_cast<uint32_t>(id) < limit))
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t n = static_cast<uint32_t>(id), word = n >> 5, wordOff = word * 4;
    const uint32_t bit = 1u << (n & 31), clear = ~bit;
    const uint32_t usedAt = g.ld32(world + 0x58) + wordOff;
    const uint32_t used = g.ld32(usedAt);
    const uint32_t restAt = g.ld32(world + 0x5C) + wordOff;
    g.st32(usedAt, used | bit);
    const uint32_t type = g.ld32(body);
    const uint32_t rest = g.ld32(restAt);
    const uint32_t kindAt = g.ld32(world + 0x64) + wordOff, wakeAt = g.ld32(world + 0x60) + wordOff;
    g.st32(restAt, rest & clear);
    const uint32_t bounds = g.ld32(type + 0x18);
    const uint32_t kind = g.ld32(kindAt);
    const uint32_t bodyAt = n * 4 + g.ld32(world + 0x50);
    g.st16(body + 0x20, n);
    g.st32(kindAt, kind & clear);
    g.st32(body + 0x24, world);
    const uint32_t wake = g.ld32(wakeAt);
    g.st32(bodyAt, body);
    g.st32(wakeAt, wake & clear);
    const uint32_t object = jal(rdram, ctx, runtime, bounds, {body, frame.at(0), bodyAt, wakeAt, kindAt}); // a2/a3/t0 still hold the addresses
    if (object != 0)
    {
        jal(rdram, ctx, runtime, 0x2B7160u, {g.ld32(world), n & 0xFFFF, object});
        const uint32_t gridAt = g.ld32(world + 0x68) + wordOff;
        g.st32(gridAt, g.ld32(gridAt) | bit);
    }
    else
    {
        const uint32_t gridAt = g.ld32(world + 0x68) + wordOff;
        g.st32(gridAt, g.ld32(gridAt) & clear);
    }
    jal(rdram, ctx, runtime, 0x2AD0B8u, {world, body, flags & 1});
    jal(rdram, ctx, runtime, 0x2AD128u, {world, body, flags & 2});
    const uint32_t wakeAt2 = g.ld32(world + 0x60) + word * 4;
    g.st32(wakeAt2, g.ld32(wakeAt2) & ~(1u << (n & 31)));
    if (flags & 4)
        jal(rdram, ctx, runtime, 0x2AD350u, {world, body, 4}); // a2 still holds flags & 4
    ret(ctx, world);
}
