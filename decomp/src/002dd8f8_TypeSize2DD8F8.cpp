// 0x2DD8F8 TypeSize2DD8F8 (type): the byte size of a type, picked by its 16-byte id at type +4 (0x2DF450 answers 0 for the same id): 0x6AF100
// 1, 0x6AF0F0 0x1C, 0x6AF110 1, 0x6AF180 0x600, 0x6AF120 0xE, 0x6AF150 / 0x6AF160 0x480, 0x6AF170 0, anything else 0x180.
// The two array ids 0x6AF130 / 0x6AF190 give 0x40 when the element count byte +0xD is 1; else the size of a one-element
// copy (this function again) divided by (0x2DD478(copy) / 0x2DD478(type))
#include "decomp_d.h"

PS2X_DECOMP(0x2DD8F8, TypeSize2DD8F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    auto is = [&](uint32_t id) {
        jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(type + 4), id});
        return reg64(ctx, 2) == 0;
    };
    static const uint32_t simple[][2] = {{0x6AF100u, 1}, {0x6AF0F0u, 0x1C}, {0x6AF110u, 1}, {0x6AF180u, 0x600}, {0x6AF120u, 0xE}};
    for (const auto &s : simple)
        if (is(s[0]))
        {
            ret(ctx, s[1]);
            return;
        }
    if (is(0x6AF130u) || is(0x6AF190u))
    {
        if (g.ld8(type + 0xD) == 1)
        {
            ret(ctx, 0x40);
            return;
        }
        const uint32_t one = frame.at(0);
        for (uint32_t k = 0; k < 0x18; ++k)
            g.st8(one + k, g.ld8(type + k));
        g.st32(one + 0x18, g.ld32(type + 0x18));
        g.st8(one + 0xD, 1);
        const uint32_t size = jal(rdram, ctx, runtime, 0x2DD8F8u, {one});
        const uint32_t a = jal(rdram, ctx, runtime, 0x2DD478u, {one});
        const uint32_t b = jal(rdram, ctx, runtime, 0x2DD478u, {type});
        const uint32_t ratio = a / b; // b == 0 traps (break 7) in the game
        ret(ctx, ratio != 0 ? size / ratio : 0xFFFFFFFFu); // divu by 0 leaves lo = -1
        return;
    }
    if (is(0x6AF150u) || is(0x6AF160u))
    {
        ret(ctx, 0x480);
        return;
    }
    ret(ctx, is(0x6AF170u) ? 0 : 0x180);
}
