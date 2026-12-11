// 0x16BA58 Destruct_16BA58(obj, flags): vtables 0x694800 (+0x3C) / 0x694820 (+0x34), unregisters +0x38 from its ref
// +0x44 (ReleaseRef 0x1FEC30, func_1FEB08 0x1FEB08 on +0x44 and +0x4C), deletes +0x54 (OperatorDelete 0x2022E0),
// clears +0x70, unregisters from 0x6F8880 / 0x6F8898 where it is listed (ListHasItem 0x1FF338), deletes the refs
// (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16BA58, Destruct_16BA58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    const uint32_t listener = obj + 0x38, first = obj + 0x44, second = obj + 0x4C;
    g.st32(obj + 0x3C, 0x694800u);
    g.st32(obj + 0x34, 0x694820u);
    setReg(ctx, 2, 0x694820u);
    setReg(ctx, 3, 0x694800u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    if (const uint32_t block = g.ld32(obj + 0x54); block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0x54, 0);
    }
    g.st32(obj + 0x70, 0);
    for (const uint32_t id : {0x6F8880u, 0x6F8898u})
    {
        const uint32_t listed = call(rdram, ctx, runtime, 0x1FF338u, {listener, id});
        setReg(ctx, 4, listener);
        setReg(ctx, 5, id);
        if (listed != 0)
            call(rdram, ctx, runtime, 0x1FEC30u, {listener, id});
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
