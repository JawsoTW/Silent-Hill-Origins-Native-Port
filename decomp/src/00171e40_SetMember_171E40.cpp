// 0x171E40 SetMember_171E40(obj, x, on): looks for x in obj's array (+0x8, count at +0x28); when on and x is missing, obj's
// virtual method at vtable +0x4 slot 0x18 (int16 delta at +0x18, method at +0x1C) adds it; when off and x is
// there, the method at slot 0x20 (delta +0x20, method +0x24) removes it. Both get (obj + delta, x, on, obj, found).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171E40, SetMember_171E40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5), on = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    bool found = false;
    uint32_t i = 0;
    uint64_t v0 = sext(g.ld32(obj + 0x28));
    if (v0 != 0)
    {
        v0 = sext(g.ld32(obj + 8));
        found = v0 == x;
        while (!found)
        {
            ++i;
            const bool more = i < sext(g.ld32(obj + 0x28));
            v0 = sext(i << 2);
            if (!more)
                break;
            v0 = sext(obj + (i << 2));
            found = sext(g.ld32(obj + 8 + (i << 2))) == x;
        }
    }
    setReg64(ctx, 7, objWhole);
    setReg(ctx, 8, found ? 1u : 0u);
    setReg64(ctx, 2, v0);
    setReg(ctx, 4, i);
    if (found == (on != 0))
        return retVoid(ctx);
    const uint32_t slot = found ? 0x20u : 0x18u;
    const uint32_t vtable = g.ld32(obj + 4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
    const uint32_t method = g.ld32(vtable + slot + 4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
