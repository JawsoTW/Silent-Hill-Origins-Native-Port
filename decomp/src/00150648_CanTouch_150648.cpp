// 0x150648 CanTouch_150648(trigger, other): 1 when other (an actor; virtual calls through other->+4, each entry a
// this-offset halfword and a function) is active (+0x110/+0x114) and solid (+0x38/+0x3C), of a kind the trigger takes
// (other->+0: with trigger->+0x44 0: 1 or 4; 1: 2 or 4; else 1, 2 or 4), is not ruled out by the check +0x50/+0x54 (unless
// the trigger has flag +0x48 bit 0), is not in the trigger's ignore list (+0xD0 words at +0x50) and its shape (+0x20/+0x24 into a
// stack buffer) overlaps the trigger's (ShapesOverlap 0x150790). Else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150648, CanTouch_150648, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t trigger = arg(ctx, 0), other = arg(ctx, 1);
    const uint64_t other64 = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t shape = frame.at(0);
    // other's virtual function at slot `entry`: this = other + the halfword at +entry, the function at +entry + 4
    const auto virtualCall = [&](uint32_t entry, bool withShape) {
        const uint32_t vtable = g.ld32(other + 4);
        const uint32_t self = other + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + entry))));
        const uint32_t fn = g.ld32(vtable + entry + 4);
        setReg(ctx, 3, vtable);
        if (withShape)
            call(rdram, ctx, runtime, fn, {self, shape});
        else
            call(rdram, ctx, runtime, fn, {self});
        return reg64(ctx, 2);
    };
    if (other64 == 0)
        return ret(ctx, 0u);
    if (virtualCall(0x110, false) == 0)
        return ret(ctx, 0u);
    if (virtualCall(0x38, false) == 0)
        return ret(ctx, 0u);
    const uint32_t mode = g.ld32(trigger + 0x44);
    const int32_t kind = static_cast<int32_t>(g.ld32(other));
    setReg(ctx, 3, static_cast<uint32_t>(kind));
    bool takes;
    if (mode == 0)
        takes = kind == 1 || kind == 4;
    else if (mode == 1)
        takes = kind == 2 || kind == 4;
    else
        takes = (kind > 0 && kind < 3) || kind == 4;
    if (!takes)
        return ret(ctx, 0u);
    // the check +0x50/+0x54 rules other out, unless the trigger has flag +0x48 bit 0
    if (virtualCall(0x50, false) != 0 && (g.ld32(trigger + 0x48) & 1u) == 0)
        return ret(ctx, 0u);
    const uint32_t count = g.ld32(trigger + 0xD0);
    setReg(ctx, 4, 0);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(trigger + 0x50 + i * 4))) == static_cast<int64_t>(other64))
            return ret(ctx, 0u);
    }
    virtualCall(0x20, true);
    call(rdram, ctx, runtime, 0x150790u, {trigger, shape});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
