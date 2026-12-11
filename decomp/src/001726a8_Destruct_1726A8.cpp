// 0x1726A8 Destruct_1726A8(obj, flags): vtables 0x695970 (+0x3C) / 0x695990 (+0x34); clears the ref +0x5C, unregisters
// +0x8C from the list +0x38 (ReleaseRef 0x1FEC30) and clears it and the five refs +0x64..+0x84 (func_1FEB08
// 0x1FEB08), frees the five arrays +0x94..+0xA4 that are set (OperatorDeleteArray 0x202350, then cleared),
// SetChildOff_15C (0x1B28E0)(0x339168, 0xF), deletes +0x8C (DeletingDtor_1FEFB0 0x1FEFB0 with 2), the ref array
// +0x64..+0x84 (last to first, with 0) and +0x5C (with 2), and ends with Destruct_176088 (0x176088)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1726A8, Destruct_1726A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    setReg(ctx, 2, 0x695970u);
    setReg(ctx, 3, 0x695990u);
    g.st32(obj + 0x3C, 0x695970u);
    g.st32(obj + 0x34, 0x695990u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x5C});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x8C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x8C});
    for (uint32_t k = 0; k < 5; ++k)
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x64 + k * 8});
    for (uint32_t k = 0; k < 5; ++k)
    {
        const uint32_t slot = obj + 0x94 + k * 4, block = g.ld32(slot);
        setReg(ctx, 4, block);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {block});
            g.st32(slot, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0xF});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x8C, 2});
    const uint32_t first = obj + 0x64, end = obj + 0x8C;
    setReg(ctx, 4, obj + 0x5C);
    if (first != 0 && first != end)
    {
        for (uint32_t ref = end - 8;; ref -= 8)
        {
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 0});
            if (ref == first)
                break;
        }
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x5C, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
