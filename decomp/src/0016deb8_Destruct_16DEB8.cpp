// 0x16DEB8 Destruct_16DEB8(obj, flags): puts back the vtables 0x694E08 (+0x3C) and 0x694DC0 (+0x34), frees the block
// +0x54 (OperatorDelete (0x2022E0), clearing it) and lets go of +0x58 (func_1AE140 (0x1AE140)(it, 1)) where set,
// releases the links +0x44 and +0x4C (ReleaseRef (0x1FEC30)(obj + 0x38, +0x44), func_1FEB08 (0x1FEB08) on both),
// leaves 0x6F8898, destroys the links (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2), +0x4C first) and ends in Destroy_13C210
// (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16DEB8, Destruct_16DEB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x44, second = obj + 0x4C;
    g.st32(obj + 0x3C, 0x694E08u);
    g.st32(obj + 0x34, 0x694DC0u);
    if (const uint32_t block = g.ld32(obj + 0x54); block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0x54, 0);
    }
    if (const uint32_t other = g.ld32(obj + 0x58); other != 0)
        call(rdram, ctx, runtime, 0x1AE140u, {other, 1});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
