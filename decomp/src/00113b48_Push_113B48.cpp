// 0x113B48 Push_113B48(obj, x): x goes into the next slot of obj + 0xD8 (count at +0xC); when the count is
// then above 0 and obj->+8 is negative, +8 = 0 and the first slot's virtual method at vtable (+0x34) +0x58 is called
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113B48, Push_113B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj + (g.ld32(obj + 0xC) << 2));
    g.st32(obj + 0xD8 + (g.ld32(obj + 0xC) << 2), arg(ctx, 1));
    const int32_t n = static_cast<int32_t>(g.ld32(obj + 0xC) + 1);
    g.st32(obj + 0xC, static_cast<uint32_t>(n));
    if (n > 0)
    {
        setReg(ctx, 2, g.ld32(obj + 8));
        if (static_cast<int32_t>(g.ld32(obj + 8)) < 0)
        {
            const uint32_t first = g.ld32(obj + 0xD8);
            g.st32(obj + 8, 0);
            setReg(ctx, 5, first);
            const uint32_t vtable = g.ld32(first + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
            const uint32_t method = g.ld32(vtable + 0x5C);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {first + delta});
        }
    }
    retVoid(ctx);
}
