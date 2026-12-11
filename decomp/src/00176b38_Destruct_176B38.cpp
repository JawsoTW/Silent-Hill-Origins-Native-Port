// 0x176B38 Destruct_176B38(obj, flags): resets the tables (+0x34 = 0x6969E8, +0x3C = 0x6969C8, +0x48 = 0x6969B0),
// drops the refs 0x6B42D8, 0x6B42D0, 0x6B42E0, 0x6B42E8, 0x6BEED8 from the ref list +0x38 (ReleaseRef (0x1FEC30), then
// func_1FEB08 (0x1FEB08)(ref)), removes the clump +0x60 from world +0x58 (WorldRemoveClump25E668 (0x25E668)), releases
// +0x58 and +0x5C (ReleasePlugin561C (0x252D90)), drops the ref 0x6F8880 and frees the block +0x110 when it is set
// (FreeBlockAndData (0x24A4C8), clearing +0x110), deletes +0x4C, +0x50, +0x98, +0x9C, +0x54 (OperatorDelete
// (0x2022E0)), destroys +0x80 when +0x84 is set (Dtor_218780 (0x218780)(+0x80, 3)), SetFlag339D90 (0x1D81A0)(2, 0),
// empties the linked list at +0xA4 (count, head, tail; vtable +0xB0 = 0x696A30) deleting each node, then the
// members (Destroy_10F158 (0x10F158)(+0x44, 0)) and the base (Destroy_13C210 (0x13C210)(obj, flags)), returning its
// answer.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x176B38, Destruct_176B38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x34, 0x6969E8u);
    g.st32(obj + 0x3C, 0x6969C8u);
    g.st32(obj + 0x48, 0x6969B0u);
    const uint32_t refs = obj + 0x38;
    for (uint32_t ref : {0x6B42D8u, 0x6B42D0u, 0x6B42E0u, 0x6B42E8u, 0x6BEED8u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {refs, ref});
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    }
    const uint32_t clump = g.ld32(obj + 0x60);
    if (clump != 0)
        call(rdram, ctx, runtime, 0x25E668u, {g.ld32(obj + 0x58), clump});
    call(rdram, ctx, runtime, 0x252D90u, {g.ld32(obj + 0x58)});
    const uint32_t second = g.ld32(obj + 0x5C);
    if (second != 0)
        call(rdram, ctx, runtime, 0x252D90u, {second});
    if (g.ld32(obj + 0x110) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {refs, 0x6F8880u});
        const uint32_t block = g.ld32(obj + 0x110);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x24A4C8u, {block});
            g.st32(obj + 0x110, 0);
        }
    }
    for (uint32_t off : {0x4Cu, 0x50u, 0x98u, 0x9Cu, 0x54u})
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + off)});
    if (g.ld32(obj + 0x84) != 0)
    {
        const uint32_t owned = g.ld32(obj + 0x80);
        if (owned != 0)
            call(rdram, ctx, runtime, 0x218780u, {owned, 3});
    }
    call(rdram, ctx, runtime, 0x1D81A0u, {2, 0});

    // the node list: +0 count, +4 head, +8 tail; each node has next at +4 and prev at +8
    const uint32_t list = obj + 0xA4;
    g.st32(list + 0xC, 0x696A30u);
    uint32_t node;
    while ((node = g.ld32(list + 4)) != 0)
    {
        const uint32_t prev = g.ld32(node + 8);
        const uint32_t next = g.ld32(node + 4);
        g.st32(prev == 0 ? list + 4 : prev + 4, next);
        const uint32_t next2 = g.ld32(node + 4);
        const uint32_t prev2 = g.ld32(node + 8);
        g.st32(next2 == 0 ? list + 8 : next2 + 8, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x44, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, flags})), retVoid(ctx));
}
