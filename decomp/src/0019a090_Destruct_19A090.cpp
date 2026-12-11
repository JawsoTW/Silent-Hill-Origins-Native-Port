// 0x19A090 Destruct_19A090(obj, flags): sets the vtables obj+0x3C = 0x699EF0 and obj+0x34 = 0x699F10, clears the
// static refs 0x6F8110 / 0x6F8118 / 0x6F8120 / 0x6F8128 (func_1FEB08 (0x1FEB08)), releases each of the refs
// obj+0x48 / +0x50 / +0x58 / +0x60 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and clears it, destroys them from
// the last (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)), then Dtor_6A35D0 (0x1FF188)(obj+0x38, 0), func_1FC470
// (0x1FC470)(obj+4, 0) and, for flags bit 0, OperatorDelete (0x2022E0)(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19A090, Destruct_19A090, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t holder = obj + 0x38;
    g.st32(obj + 0x3C, 0x699EF0u);
    g.st32(obj + 0x34, 0x699F10u);
    for (uint32_t ref : {0x6F8110u, 0x6F8118u, 0x6F8120u, 0x6F8128u})
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    for (uint32_t off : {0x48u, 0x50u, 0x58u, 0x60u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (uint32_t off : {0x60u, 0x58u, 0x50u, 0x48u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {holder, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
