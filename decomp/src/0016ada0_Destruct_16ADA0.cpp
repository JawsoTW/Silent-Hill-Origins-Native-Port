// 0x16ADA0 Destruct_16ADA0(obj, flags): vtables 0x6946B8 (+0x3C) / 0x694670 (+0x34); unregisters +0x44, +0x4C and
// +0x6C from the list +0x38 (ReleaseRef 0x1FEC30), clears the refs +0x44..+0x6C (func_1FEB08 0x1FEB08), deletes them
// (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16ADA0, Destruct_16ADA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    const uint32_t list = obj + 0x38;
    setReg(ctx, 2, 0x6946B8u);
    setReg(ctx, 3, 0x694670u);
    g.st32(obj + 0x3C, 0x6946B8u);
    g.st32(obj + 0x34, 0x694670u);
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x4C});
    for (uint32_t off : {0x4Cu, 0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x6C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x6C});
    for (uint32_t off : {0x6Cu, 0x64u, 0x5Cu, 0x54u, 0x4Cu, 0x44u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
