// 0x1ADB30 OpenWindow_1ADB30(owner, item1, value1, item2, value2, item3, value3, item4, value4 on the stack): when
// 0x204530(0x69B880) allows it, allocates a 0xCC-byte window (0x2023C0(0xCC, 2)), names it 0x216EA0(0x69B870)
// into +8 and links it in front of the window list at 0x6F8610 (count +0, first +4, last +8; prev +4, next +0),
// sets 0x3390DC = -1, clears its fields and its 0x1C-byte header at +0x30 and 0x70 bytes of entries at +0x4C, sets
// +0x10 = 1 (and +0x1C = 0) unless it is 2, runs 0x1AE2A0(window), stores the owner at +0x30 and lays it out with
// 0x1AD5A0(window). Each non-null item is added as a 0x1C-byte entry (+0x4C item, +0x54 value, count +0xBC), with
// 0x1AD5A0 after each. Returns the window, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ADB30, OpenWindow_1ADB30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t items[4] = {arg(ctx, 1), arg(ctx, 3), arg(ctx, 5), arg(ctx, 7)};
    const uint32_t values[3] = {arg(ctx, 2), arg(ctx, 4), arg(ctx, 6)};
    Frame f(ctx, 0xB0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t offs[9] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7, fp
        for (uint32_t k = 0; k < 9; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        for (uint32_t k = 0; k < 3; ++k)
            g.st32(f.at(k * 4u), values[k]);
    }
    if (call(rdram, ctx, runtime, 0x204530u, {0x69B880u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t win = call(rdram, ctx, runtime, 0x2023C0u, {0xCCu, 2});
    g.st32(win, 0);
    g.st32(win + 4u, 0);
    const uint32_t name = call(rdram, ctx, runtime, 0x216EA0u, {0x69B870u});
    g.st32(win + 4u, 0);
    g.st32(win + 8u, name);
    const uint32_t list = 0x6F8610u;
    const uint32_t first = g.ld32(list + 4u);
    g.st32(win, first);
    if (first != 0)
        g.st32(first + 4u, win);
    const uint32_t last = g.ld32(list + 8u);
    g.st32(list + 4u, win);
    if (last == 0)
        g.st32(list + 8u, win);
    const uint32_t count = g.ld32(list) + 1u;
    g.st32(0x3390DCu, 0xFFFFFFFFu);
    g.st32(list, count);
    g.st32(win + 0xCu, 0);
    g.st32(win + 0x18u, 0);
    g.st32(win + 0x28u, 0);
    g.st32(win + 0x1Cu, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {win + 0x30u, 0, 0x1Cu});
    call(rdram, ctx, runtime, 0x3124F4u, {win + 0x4Cu, 0, 0x70u});
    g.st32(win + 0xBCu, 0);
    g.st32(win + 0xC4u, 0);
    if (g.ld32(win + 0x10u) != 2u)
    {
        g.st32(win + 0x10u, 1);
        g.st32(win + 0x1Cu, 0);
    }
    call(rdram, ctx, runtime, 0x1AE2A0u, {win});
    g.st32(win + 0x30u, owner);
    g.st32(win + 0xC0u, 0);
    g.st32(win + 0x14u, 0);
    g.st32(win + 0xC8u, 0);
    call(rdram, ctx, runtime, 0x1AD5A0u, {win});
    for (uint32_t k = 0; k < 4; ++k)
    {
        if (items[k] == 0)
            continue;
        const uint32_t value = k < 3 ? g.ld32(f.at(k * 4u)) : g.ld32(f.at(0xB0u)); // the 9th argument: caller's stack
        const uint32_t n = g.ld32(win + 0xBCu);
        g.st32(win + 0x4Cu + n * 0x1Cu, items[k]);
        g.st32(win + 0x54u + g.ld32(win + 0xBCu) * 0x1Cu, value);
        g.st32(win + 0xBCu, g.ld32(win + 0xBCu) + 1u);
        if (k < 3)
            call(rdram, ctx, runtime, 0x1AD5A0u, {win, 0x1Cu});
        else
            call(rdram, ctx, runtime, 0x1AD5A0u, {win, value, 0x1Cu});
    }
    ret(ctx, win);
}
