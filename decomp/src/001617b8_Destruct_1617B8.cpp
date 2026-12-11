// 0x1617B8 Destruct_1617B8(obj, flags): puts back the vtables 0x693660 (+0x3C) and 0x693680 (+0x34), releases the
// links +0x48 and +0x50 from the list +0x38 (ReleaseRef (0x1FEC30), func_1FEB08 (0x1FEB08)), rebuilds the list at the
// word 0x338650 (next at +0x6C) without obj (the others end up in reverse order), destroys the links
// (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2), +0x50 first) and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1617B8, Destruct_1617B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x48, second = obj + 0x50, kHead = 0x338650u;
    g.st32(obj + 0x3C, 0x693660u);
    g.st32(obj + 0x34, 0x693680u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    uint32_t node = g.ld32(kHead);
    g.st32(kHead, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0x6C);
        if (sext(node) != objWhole)
        {
            g.st32(node + 0x6C, g.ld32(kHead));
            g.st32(kHead, node);
        }
        node = next;
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
