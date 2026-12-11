// 0x169DE0 Destruct_169DE0(obj, flags): puts back the vtables 0x694490 (+0x3C) and 0x694448 (+0x34), releases the
// links +0x44, +0x4C and +0x54 (ReleaseRef (0x1FEC30)(obj + 0x38, link) for +0x44 and +0x54, func_1FEB08 (0x1FEB08)
// for all three), destroys them from the back (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) and ends in Destroy_13C210
// (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169DE0, Destruct_169DE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x70);
    const uint32_t links = obj + 0x38, a = obj + 0x44, b = obj + 0x4C, c = obj + 0x54;
    g.st32(obj + 0x3C, 0x694490u);
    g.st32(obj + 0x34, 0x694448u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, a});
    call(rdram, ctx, runtime, 0x1FEB08u, {a});
    call(rdram, ctx, runtime, 0x1FEB08u, {b});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, c});
    call(rdram, ctx, runtime, 0x1FEB08u, {c});
    for (const uint32_t ref : {c, b, a})
        call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
