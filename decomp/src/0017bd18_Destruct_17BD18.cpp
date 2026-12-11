// 0x17BD18 Destruct_17BD18(obj, flags): the destructor of the object HandleMessage_17C210 serves. Sets the vtables
// (+0x3C = 0x696FB8, +0x34 = 0x696FD8), clears +0xF0 / +0xF4 / +0x160 / +0x164, moves every used node (list
// obj+0x128) back to the free list obj+0x120 and resets the counts, drops the named object obj+0x16C (FindByName
// 0x204530, DecCountChain20 0x2049A0), releases the refs 0x6BF8B0 / +0xF8 / +0x100 held by obj+0x38 (ReleaseRef
// 0x1FEC30) and resets +0xF8 / +0x100 / +0x108 (0x1FEB08), then unlinks and frees every node of both lists (count,
// head; nodes link next +0xC / prev +0x10), frees any left, destroys the three refs (DeletingDtor_1FEFB0 (x, 2)) and
// ends in SetVtables_171B18 (0x171B18)(obj, flags), whose answer it returns.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17BD18, Destruct_17BD18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t freeList = obj + 0x120, usedList = obj + 0x128;

    g.st32(obj + 0x3C, 0x696FB8u);
    g.st32(obj + 0x34, 0x696FD8u);
    g.st32(obj + 0xF0, 0);
    g.st32(obj + 0xF4, 0);
    g.st32(obj + 0x160, 0);
    g.st32(obj + 0x164, 0);
    // every used node goes back on the front of the free list
    for (uint32_t node = g.ld32(usedList); node != 0;)
    {
        const uint32_t next = g.ld32(node + 0xC);
        const uint32_t head = g.ld32(freeList);
        if (head != 0)
            g.st32(head + 0x10, node);
        g.st32(node + 0x10, 0);
        g.st32(node + 0xC, g.ld32(freeList));
        g.st32(freeList, node);
        g.st32(freeList + 4, g.ld32(freeList + 4) + 1);
        node = next;
    }
    const uint32_t capacity = g.ld32(obj + 0x130);
    g.st32(usedList, 0);
    g.st32(obj + 0x134, capacity);
    g.st32(usedList + 4, 0);

    setReg(ctx, 6, freeList); // a2 still holds the free list
    const uint32_t named = call(rdram, ctx, runtime, 0x204530u, {g.ld32(obj + 0x16C)});
    if (named != 0)
        call(rdram, ctx, runtime, 0x2049A0u, {named});
    const uint32_t holder = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6BF8B0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x108});

    // unlinks and frees the first node of a list {head, count} until it is empty
    const auto empty = [&](uint32_t list) {
        for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(list))
        {
            const uint32_t prev = g.ld32(node + 0x10);
            if (prev != 0)
                g.st32(prev + 0xC, g.ld32(node + 0xC));
            const uint32_t next = g.ld32(node + 0xC);
            if (next != 0)
                g.st32(next + 0x10, g.ld32(node + 0x10));
            if (g.ld32(list) == node)
                g.st32(list, g.ld32(node + 0xC));
            g.st32(list + 4, g.ld32(list + 4) - 1);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
        }
    };
    empty(freeList);
    empty(usedList);
    // frees whatever is still chained from a head
    const auto freeChain = [&](uint32_t node) {
        while (node != 0)
        {
            const uint32_t next = g.ld32(node + 0xC);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            node = next;
        }
    };
    const uint32_t usedLeft = g.ld32(usedList);
    g.st32(obj + 0x130, 0);
    g.st32(obj + 0x134, 0);
    freeChain(usedLeft);
    freeChain(g.ld32(freeList));
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x108, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x100, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xF8, 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x171B18u, {obj, flags})), retVoid(ctx));
}
