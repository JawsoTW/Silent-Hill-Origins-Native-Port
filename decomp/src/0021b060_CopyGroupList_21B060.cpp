// 0x21B060 CopyGroupList(list): copies a list of groups into a new list header (0x2023C0(8, 2): {+0 first, +4
// count}). Each group {+0, +4 ring of items, +8 item count, +0xC next, +0x14} is copied into a new group
// (Alloc5_5C02C0_21B2D8) whose items (CallHook7310E0_5C02BC_21B348, 0x10 bytes each copied, linked in a ring by
// +0x10) are new copies too; the new group goes at the front of the new list. A group whose allocation fails is
// left out, and so is a group when one of its items can't be made (the game drops it unlinked). Returns the list.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B060, CopyGroupList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{16, 0x60}, {17, 0x50}, {21, 0x10}, {18, 0x40}, {19, 0x30}, {20, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t copy = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    g.st32(copy + 4u, 0u);
    g.st32(copy, 0u);
    for (uint32_t group = g.ld32(list); group != 0; group = g.ld32(group + 0xCu))
    {
        uint32_t made = call(rdram, ctx, runtime, 0x21B2D8u, {}); // Alloc5_5C02C0_21B2D8
        if (made != 0)
        {
            g.st32(made + 8u, g.ld32(group + 8u));
            g.st32(made, g.ld32(group));
            g.st32(made + 0x14u, g.ld32(group + 0x14u));
            uint32_t item = g.ld32(group + 4u), prev = 0;
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(group + 8u)); ++i, item = g.ld32(item + 0x10u))
            {
                const uint32_t to = call(rdram, ctx, runtime, 0x21B348u, {}); // CallHook7310E0_5C02BC_21B348
                if (to == 0)
                {
                    made = 0;
                    break;
                }
                uint8_t head[8]; // the game's ldl / ldr pair
                for (uint32_t b = 0; b < 8; ++b)
                    head[b] = g.ld8(item + b);
                const uint32_t third = g.ld32(item + 8u);
                for (uint32_t b = 0; b < 8; ++b)
                    g.st8(to + b, head[b]);
                g.st32(to + 8u, third);
                g.st32(to + 0xCu, g.ld32(item + 0xCu));
                if (prev == 0)
                {
                    g.st32(made + 4u, to);
                    g.st32(to + 0x10u, to);
                }
                else
                {
                    g.st32(to + 0x10u, g.ld32(prev + 0x10u));
                    g.st32(prev + 0x10u, to);
                }
                prev = to;
            }
        }
        if (made != 0)
        {
            g.st32(made + 0xCu, g.ld32(copy));
            g.st32(copy, made);
            g.st32(copy + 4u, g.ld32(copy + 4u) + 1u);
        }
    }
    ret(ctx, copy);
}
