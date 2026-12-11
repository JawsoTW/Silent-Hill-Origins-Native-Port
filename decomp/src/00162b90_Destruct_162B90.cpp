// 0x162B90 Destruct_162B90(obj, flags): puts back the vtables 0x693BA8 (+0x3C) and 0x693BC8 (+0x34), leaves the list
// 0x6F8880 and releases the links +0x1D2C and +0x1D34 from obj's list +0x38 (ReleaseRef (0x1FEC30), func_1FEB08
// (0x1FEB08)), clears the global 0x338660 if it points at obj, destroys the links (DeletingDtor_1FEFB0 (0x1FEFB0)(ref,
// 2), +0x1D34 first) and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162B90, Destruct_162B90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x1D2C, second = obj + 0x1D34;
    g.st32(obj + 0x3C, 0x693BA8u);
    g.st32(obj + 0x34, 0x693BC8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    if (sext(g.ld32(0x338660u)) == objWhole)
        g.st32(0x338660u, 0);
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
