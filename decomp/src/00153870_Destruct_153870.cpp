// 0x153870 Destruct_153870(obj, flags): vtables 0x6926B8 (+0x3C) / 0x6926D8 (+0x34), unregisters +0x38 from +0x58
// (ReleaseRef 0x1FEC30; func_1FEB08 0x1FEB08 on +0x58, +0x60, +0x8C, +0x94), clears 0x3385F4 when +0x44 is set,
// deletes +0x84 and +0x80 (OperatorDelete 0x2022E0), calls Register3_153A00 (0x153A00)(obj), deletes the refs
// (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153870, Destruct_153870, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    g.st32(obj + 0x3C, 0x6926B8u);
    g.st32(obj + 0x34, 0x6926D8u);
    setReg(ctx, 2, 0x6926B8u);
    setReg(ctx, 3, 0x6926D8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x58});
    for (uint32_t off : {0x58u, 0x60u, 0x8Cu, 0x94u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    if (g.ld32(obj + 0x44) != 0)
        g.st32(0x3385F4u, 0);
    if (const uint32_t block = g.ld32(obj + 0x84); block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0x84, 0);
    }
    if (const uint32_t block = g.ld32(obj + 0x80); block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0x80, 0);
    }
    call(rdram, ctx, runtime, 0x153A00u, {obj});
    for (uint32_t off : {0x94u, 0x8Cu, 0x60u, 0x58u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
