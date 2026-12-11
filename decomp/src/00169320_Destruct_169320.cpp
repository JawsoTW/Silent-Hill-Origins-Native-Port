// 0x169320 Destruct_169320(obj, flags): vtables 0x6941F0 (+0x3C) / 0x694210 (+0x34); unregisters from the list at
// +0x38 (ReleaseRef 0x1FEC30) the object +0x44 (when set), the sound ref 0x6B46C8, 0x6F8880, +0xF8 and +0x100,
// clearing 0x6B46C8, +0x48, +0x50, +0xF8, +0x100 (func_1FEB08 0x1FEB08); deletes the refs (DeletingDtor_1FEFB0
// 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169320, Destruct_169320, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t list = obj + 0x38;
    setReg(ctx, 2, 0x6941F0u);
    setReg(ctx, 3, 0x694210u);
    g.st32(obj + 0x3C, 0x6941F0u);
    const uint32_t owner = g.ld32(obj + 0x44);
    g.st32(obj + 0x34, 0x694210u);
    setReg(ctx, 4, owner);
    if (owner != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {list, owner});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6B46C8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46C8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x50});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x100});
    for (uint32_t off : {0x100u, 0xF8u, 0x50u, 0x48u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
