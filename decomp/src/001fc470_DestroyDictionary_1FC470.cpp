// 0x1FC470 DestroyDictionary(obj, flags): destructor. obj +0x30 gets the base vtable 0x6A32D0, Release1FE170AndNext_
// 204CC0(obj) runs and the name (+0xC) is freed. Every item in the list at +0x10 ({+0 count, +4 first, +8 last},
// nodes {+0 item, +4 next, +8 prev}) loses one reference (item +0x54), the list's nodes are unlinked and freed one by
// one, the list gets its vtable 0x68F7A8 (+0x1C) and is emptied again the same way. With flags bit 0 the object
// itself is freed. Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC470, DestroyDictionary, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    g.st32(obj + 0x30u, 0x6A32D0u);
    call(rdram, ctx, runtime, 0x204CC0u, {obj});                // Release1FE170AndNext_204CC0
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xCu)}); // OperatorDelete
    const uint32_t list = obj + 0x10u;
    for (uint32_t node = g.ld32(obj + 0x14u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        g.st32(item + 0x54u, g.ld32(item + 0x54u) - 1u);
    }

    uint32_t v0 = 0;
    const auto empty = [&] {
        while ((v0 = g.ld32(list + 4u)) != 0)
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
    empty();
    g.st32(list + 0xCu, 0x68F7A8u);
    v0 = 0x68F7A8u;
    if (g.ld32(list + 4u) != 0)
        empty();
    if ((flags & 1u) != 0)
        v0 = call(rdram, ctx, runtime, 0x2022E0u, {obj}); // OperatorDelete
    ret(ctx, v0);
}
