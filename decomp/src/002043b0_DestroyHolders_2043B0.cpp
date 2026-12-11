// 0x2043B0 DestroyHolders(): for each holder in the global list at 0x702CF8 ({+0 count, +4 first, +8 last}, nodes
// {+0 holder, +4 next, +8 prev}): its use count (+0x1C) drops, its object (+0x20) loses a count
// (DecCountChain20_2049A0), and the holder is torn down (0x203758, its +4 block freed, its list at +0xC gets the
// vtable 0x696A48 and is emptied node by node) and freed. Then the global list is emptied the same way. Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2043B0, DestroyHolders, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);

    // unlinks and frees the first node of a {count, first, last} list until it is empty
    const auto empty = [&](uint32_t list) {
        while (g.ld32(list + 4u) != 0)
        {
            const uint32_t node = g.ld32(list + 4u);
            const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
            if (prev == 0)
                g.st32(list + 4u, next);
            else
                g.st32(prev + 4u, next);
            const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
            if (next2 == 0)
                g.st32(list + 8u, prev2);
            else
                g.st32(next2 + 8u, prev2);
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
            g.st32(list, g.ld32(list) - 1u);
        }
    };

    const uint32_t holders = 0x702CF8u;
    for (uint32_t node = g.ld32(holders + 4u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t h = g.ld32(node);
        g.st32(h + 0x1Cu, g.ld32(h + 0x1Cu) - 1u);
        const uint32_t object = g.ld32(h + 0x20u);
        if (object != 0)
            call(rdram, ctx, runtime, 0x2049A0u, {object}); // DecCountChain20_2049A0
        const uint32_t holder = g.ld32(node);
        if (holder == 0)
            continue;
        call(rdram, ctx, runtime, 0x203758u, {holder});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(holder + 4u)}); // OperatorDelete
        g.st32(holder + 0x18u, 0x696A48u);
        empty(holder + 0xCu);
        call(rdram, ctx, runtime, 0x2022E0u, {holder});
    }
    empty(holders);
    ret(ctx, 0u);
}
