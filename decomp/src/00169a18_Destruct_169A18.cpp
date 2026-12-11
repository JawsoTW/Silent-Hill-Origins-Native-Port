// 0x169A18 Destruct_169A18(obj, flags): vtables 0x694338 (+0x3C) / 0x694358 (+0x34); unregisters 0x6F8880, the sound
// ref 0x6B46C8, 0x6F8880 again, +0xEC and +0xF4 from the list +0x38 (ReleaseRef 0x1FEC30), clearing 0x6B46C8, +0x44,
// +0x4C, +0xEC, +0xF4 (func_1FEB08 0x1FEB08); deletes the refs (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with
// Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169A18, Destruct_169A18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    const uint32_t list = obj + 0x38;
    setReg(ctx, 2, 0x694338u);
    setReg(ctx, 3, 0x694358u);
    g.st32(obj + 0x3C, 0x694338u);
    g.st32(obj + 0x34, 0x694358u);
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6B46C8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46C8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    for (uint32_t off : {0xECu, 0xF4u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (uint32_t off : {0xF4u, 0xECu, 0x4Cu, 0x44u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
