// 0x150580 Overlaps_150580(obj, other): 0 unless other is set, of kind 1 (other->+0), obj->+0x44 is 0, other's
// virtual method at vtable +0x4 slot 0x50 (int16 delta at +0x50, method at +0x54) says yes, and other is not in obj's
// ignore list (+0x50, count +0xD0). Then other's shape goes to the stack (method slot 0x20 / +0x24, (other + delta,
// &shape)) and the result is ShapesOverlap (0x150790)(obj, &shape) != 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150580, Overlaps_150580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), otherWhole = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), other = static_cast<uint32_t>(otherWhole);
    const Frame frame(ctx, 0x40);
    if (otherWhole == 0 || g.ld32(other) != 1 || g.ld32(obj + 0x44) != 0)
        return ret(ctx, 0);
    {
        const uint32_t vtable = g.ld32(other + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x50));
        const uint32_t method = g.ld32(vtable + 0x54);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        setReg(ctx, 4, other + delta);
        call(rdram, ctx, runtime, method);
    }
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(obj + 0xD0);
    setReg(ctx, 4, 0);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (sext(g.ld32(obj + 0x50 + 4 * i)) == otherWhole)
            return ret(ctx, 0);
    }
    const uint32_t vtable = g.ld32(other + 4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x20));
    const uint32_t method = g.ld32(vtable + 0x24);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 5, frame.at(0));
    setReg(ctx, 4, other + delta);
    call(rdram, ctx, runtime, method);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, frame.at(0));
    call(rdram, ctx, runtime, 0x150790u);
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
