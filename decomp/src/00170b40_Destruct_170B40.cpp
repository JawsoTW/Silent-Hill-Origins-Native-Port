// 0x170B40 Destruct_170B40(obj, flags): vtables 0x695328 (+0x3C) / 0x695348 (+0x34), deletes the mode object +0xD0
// (its virtual destructor: vtable +4, this-adjust +8, function +0xC, called with 3), unregisters the listener +0x38
// from +0xEC (if set), 0x6BF880, 0x6BF888, its refs +0xD4 / +0xDC and 0x6F8880 (ReleaseRef 0x1FEC30, func_1FEB08
// 0x1FEB08), deletes the refs (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj,
// flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170B40, Destruct_170B40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t listener = obj + 0x38;
    g.st32(obj + 0x3C, 0x695328u);
    g.st32(obj + 0x34, 0x695348u);
    setReg(ctx, 2, 0x695328u);
    setReg(ctx, 3, 0x695348u);
    if (const uint32_t mode = g.ld32(obj + 0xD0); mode != 0)
    {
        const uint32_t vtable = g.ld32(mode + 4);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 8));
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, g.ld32(vtable + 0xC));
        setReg(ctx, 4, mode + adjust);
        setReg(ctx, 5, 3);
        setReg(ctx, 6, mode);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xC));
        g.st32(obj + 0xD0, 0);
    }
    if (const uint32_t from = g.ld32(obj + 0xEC); from != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {listener, from});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6BF888u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, obj + 0xD4});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD4});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, obj + 0xDC});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xDC});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xDC, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD4, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
