// 0x19C418 Destruct_19C418(obj, flags): vtables 0x69A230 (+0x3C) / 0x69A250 (+0x34), unregisters the listener +0x38
// from 0x6F8880 and its refs +0x40 / +0x48 (ReleaseRef 0x1FEC30, func_1FEB08 0x1FEB08), frees +0x50 (func_2DA708
// (0x2DA708)(it, 0, 0)) and +0x54 (the engine function at 0x7310D4), deletes the refs (DeletingDtor_1FEFB0 0x1FEFB0
// with 2), the listener (Dtor_6A35D0 0x1FF188 with 0) and the part at +4 (func_1FC470 (0x1FC470) with 0), and with
// flags bit 0 the obj itself (OperatorDelete 0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C418, Destruct_19C418, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t listener = obj + 0x38, first = obj + 0x40, second = obj + 0x48;
    g.st32(obj + 0x3C, 0x69A230u);
    g.st32(obj + 0x34, 0x69A250u);
    setReg(ctx, 2, 0x69A230u);
    setReg(ctx, 3, 0x69A250u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x2DA708u, {g.ld32(obj + 0x50), 0, 0});
    setReg(ctx, 3, 0x730000u);
    const uint32_t release = g.ld32(0x7310D4u);
    setReg(ctx, 2, release);
    setReg(ctx, 4, g.ld32(obj + 0x54));
    call(rdram, ctx, runtime, release);
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {listener, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
