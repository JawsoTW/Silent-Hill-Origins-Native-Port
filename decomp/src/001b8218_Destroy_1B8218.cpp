// 0x1B8218 Destroy_1B8218(obj, free): vtable 0x69CC48 at +0x258; the list at +0x270 {count, head, tail, vtable}
// gets its vtable 0x69CD58 and every node (+4 next, +8 prev) is unlinked from the head and deleted (0x2022E0)
// (the list's destructor, inlined); then the base destructor Destroy_1AEEA0(obj, free).
#include "ps2x_decomp.h"

namespace
{
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B8218, Destroy_1B8218, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t objReg = reg64(ctx, 4), freeReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), list = obj + 0x270u;
    g.st32(obj + 0x258u, 0x69CC48u);
    g.st32(list + 0xCu, 0x69CD58u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, freeReg);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
