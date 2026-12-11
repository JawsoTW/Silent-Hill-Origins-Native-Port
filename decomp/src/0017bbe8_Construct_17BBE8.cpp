// 0x17BBE8 Construct_17BBE8(obj): base constructor ConstructWithVtables_171AD8 (0x171AD8), vtables 0x696FD8 (+0x34)
// / 0x696FB8 (+0x3C), clears the refs +0xF8 / +0x100 / +0x108 (ClearRef 0x1FEF98) and the fields, +0x11C = 1, then
// fills the free list at +0x120 {head +0, count +4, capacity +0x10 = 4, +0x14 = 4} with +0x130 nodes of 0x14 bytes
// (Alloc 0x2023C0 with 2; next +0xC, prev +0x10, pushed at the head), +0x138 = 1, +0x14C = 0, and registers the name
// 0x6BF8B0 on the list +0x38 (Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17BBE8, Construct_17BBE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t pool = obj + 0x120;
    call(rdram, ctx, runtime, 0x171AD8u);
    g.st32(obj + 0x34, 0x696FD8u);
    g.st32(obj + 0x3C, 0x696FB8u);
    setReg(ctx, 2, 0x696FB8u);
    setReg(ctx, 3, 0x696FD8u);
    for (uint32_t off : {0xF8u, 0x100u, 0x108u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    g.st32(obj + 0x110, 0);
    g.st32(obj + 0x114, 0);
    g.st32(pool, 0);
    g.st32(pool + 4, 0);
    g.st32(obj + 0x11C, 1);
    for (uint32_t off : {0x128u, 0x12Cu, 0x168u, 0x16Cu, 0xF0u, 0xF4u, 0x118u, 0x160u, 0x164u})
        g.st32(obj + off, 0);
    g.st32(pool + 0x14, 4);
    g.st32(pool + 0x10, 4);
    // the game's order of loads and stores is kept (a node may overlap the pool)
    uint32_t made = 0;
    bool more;
    do
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x14, 2});
        const uint32_t oldHead = g.ld32(pool);
        g.st32(node + 0xC, 0);
        g.st32(node + 0x10, 0);
        if (oldHead != 0)
            g.st32(oldHead + 0x10, node);
        const uint32_t head = g.ld32(pool);
        ++made;
        g.st32(node + 0x10, 0);
        g.st32(node + 0xC, head);
        g.st32(pool, node);
        const uint32_t count = g.ld32(pool + 4) + 1;
        more = made < g.ld32(pool + 0x10);
        g.st32(pool + 4, count);
    } while (more);
    g.st32(obj + 0x14C, 0);
    g.st32(obj + 0x138, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF8B0u, 0, 0x8000u});
    ret(ctx, obj);
}
