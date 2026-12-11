// 0x18CD18 DestroyInventory_18CD18(inv, flags): the inventory's destructor: back to its base vtable (0x6994B0 at
// +4), its message ids cleared (func_1FEB08) and released from its ref list (ReleaseRef) as below, +0x7C..+0x9B
// cleared, its eight lists (+0xB0, +0x9C, +0x5C .. +0xC: count, head, tail, type; nodes next +4 / prev +8) given
// their list types and emptied (each node unlinked and freed), then the base destructor Dtor_6A35D0(inv, flags).
// Returns what that leaves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18CD18, DestroyInventory_18CD18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inv = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const auto clear = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FEB08u, {id}); };
    const auto release = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FEC30u, {inv, id}); }; // ReleaseRef
    const auto empty = [&](uint32_t list, uint32_t type) {
        g.st32(list + 0xC, type);
        while (const uint32_t node = g.ld32(list + 4))
        {
            const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
            g.st32(prev == 0 ? list + 4 : prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            g.st32(after == 0 ? list + 8 : after + 8, before);
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
            g.st32(list, g.ld32(list) - 1);
        }
    };

    g.st32(inv + 4, 0x6994B0u);
    clear(0x6CBD80u);
    clear(0x6CBD88u);
    release(0x6CBD90u);
    clear(0x6CBD90u);
    release(0x6BF880u);
    release(0x6BF888u);
    release(0x6F86D0u);
    release(0x6F86C8u);
    release(0x6B4700u);
    release(0x6B46F8u);
    clear(0x6B46F8u);
    clear(0x6B4700u);
    release(0x6B4720u);
    release(0x6B4728u);
    clear(0x6B4720u);
    clear(0x6B4728u);
    call(rdram, ctx, runtime, 0x3124F4u, {inv + 0x7C, 0, 0x20}); // memset
    empty(inv + 0xB0, 0x6994D0u);
    empty(inv + 0x9C, 0x6994E8u);
    for (uint32_t list = inv + 0x5C; list >= inv + 0xC; list -= 0x10)
        empty(list, 0x699500u);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF188u, {inv, flags})), retVoid(ctx)); // Dtor_6A35D0
}
