// 0x1746E0 Destruct_1746E0(obj, flags): vtables 0x695E70 (+0x3C) / 0x695E90 (+0x34), frees the blocks +0x64..+0x70
// that are set (OperatorDelete 0x2022E0, then cleared), unregisters +0x44 from the list +0x38 (ReleaseRef 0x1FEC30),
// clears the refs +0x44..+0x5C (func_1FEB08 0x1FEB08), SetChildOff_15C (0x1B28E0)(0x339168, 0x10), deletes the refs
// (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1746E0, Destruct_1746E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    setReg(ctx, 2, 0x695E70u);
    setReg(ctx, 3, 0x695E90u);
    g.st32(obj + 0x3C, 0x695E70u);
    g.st32(obj + 0x34, 0x695E90u);
    for (uint32_t off : {0x64u, 0x68u, 0x6Cu, 0x70u})
    {
        const uint32_t block = g.ld32(obj + off);
        setReg(ctx, 4, block);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {block});
            g.st32(obj + off, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    for (uint32_t off : {0x44u, 0x4Cu, 0x54u, 0x5Cu})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x10});
    for (uint32_t off : {0x5Cu, 0x54u, 0x4Cu, 0x44u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
