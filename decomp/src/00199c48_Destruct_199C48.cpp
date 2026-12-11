// 0x199C48 Destruct_199C48(obj, flags): vtables 0x699DC0 (+0x3C) / 0x699DE0 (+0x34); unregisters 0x6F8880, 0x6F8898,
// 0x6F8910, +0x68, +0x60 and +0x74 from the list +0x38 (ReleaseRef 0x1FEC30; the refs cleared with func_1FEB08
// 0x1FEB08), deletes the refs +0x74 / +0x68 / +0x60 / +0x50 (DeletingDtor_1FEFB0 0x1FEFB0 with 2), destroys the list
// (Dtor_6A35D0 0x1FF188 with 0) and +4 (func_1FC470 0x1FC470 with 0), and frees obj (OperatorDelete 0x2022E0) when
// flags bit 0 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199C48, Destruct_199C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t list = obj + 0x38;
    g.st32(obj + 0x3C, 0x699DC0u);
    g.st32(obj + 0x34, 0x699DE0u);
    setReg(ctx, 2, 0x699DC0u);
    setReg(ctx, 3, 0x699DE0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8910u});
    for (uint32_t off : {0x68u, 0x60u, 0x74u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (uint32_t off : {0x74u, 0x68u, 0x60u, 0x50u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {list, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
