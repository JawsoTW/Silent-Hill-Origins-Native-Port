// 0x171D18 CallIfSet_171D18(obj, x, on): when on is set, calls obj's virtual method at vtable (+4) +0x18 with
// (x, on)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171D18, CallIfSet_171D18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 7, obj);
    if (reg64(ctx, 6) != 0)
    {
        const uint32_t o = static_cast<uint32_t>(obj);
        const uint32_t vtable = g.ld32(o + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x18));
        const uint32_t method = g.ld32(vtable + 0x1C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, o + delta);
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
