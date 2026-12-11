// 0x203F88 FindOrAddHolder(key, create): the holder for key in the global holder list (0x702CE0: {+0 count, +4
// first, +8 last, +0xC vtable 0x696A30}, nodes {+0 holder, +4 next, +8 prev}; set up once, flag 0x702CF0, with
// atexit(0x2047D0)). Not found and create set: a new 0x28-byte holder (0x2023C0(0x28, 2): +8 key, an empty list at
// +0xC with vtable 0x696A48, the rest 0) goes at the front of the list (node 0x202160(0xC)). Returns the holder or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203F88, FindOrAddHolder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), create = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t list = 0x702CE0u, ready = 0x702CF0u;
    const auto setUp = [&] {
        if (g.ld32(ready) != 0)
            return;
        g.st32(list + 8u, 0u);
        g.st32(list + 0xCu, 0x696A30u);
        g.st32(ready, 1u);
        g.st32(list, 0u);
        g.st32(list + 4u, 0u);
        call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u, 1u}); // atexit
    };

    setUp();
    for (uint32_t node = g.ld32(list + 4u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t holder = g.ld32(node);
        if (g.ld32(holder + 8u) == key)
            return ret(ctx, holder);
    }
    if (create == 0)
        return ret(ctx, 0u);

    const uint32_t holder = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
    g.st32(holder + 8u, key);
    g.st32(holder, 0u);
    g.st32(holder + 4u, 0u);
    g.st32(holder + 0x18u, 0x696A48u);
    g.st32(holder + 0xCu, 0u);
    g.st32(holder + 0x14u, 0u);
    g.st32(holder + 0x10u, 0u);
    g.st32(holder + 0x1Cu, 0u);
    g.st32(holder + 0x20u, 0u);
    g.st32(holder + 0x24u, 0u);
    setUp();
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t first = g.ld32(list + 4u);
    g.st32(node, holder);
    g.st32(node + 8u, 0u);
    g.st32(node + 4u, first);
    if (first != 0)
        g.st32(first + 8u, node);
    if (g.ld32(list + 8u) == 0)
        g.st32(list + 8u, node);
    g.st32(list + 4u, node);
    g.st32(list, g.ld32(list) + 1u);
    ret(ctx, holder);
}
