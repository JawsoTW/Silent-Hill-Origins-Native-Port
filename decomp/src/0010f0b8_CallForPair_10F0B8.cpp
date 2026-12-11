// 0x10F0B8 CallForPair_10F0B8(obj, x, n): for n under 0x22: CallOnMain3_10F1F0 (0x10F1F0)(obj + 0x44,
// obj->+0x4C[n / 2], x) and returns what that returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F0B8, CallForPair_10F0B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 6);
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg64(ctx, 2, 0);
    if (n < 0x22u)
    {
        const uint32_t pair = static_cast<uint32_t>(n) / 2;
        setReg(ctx, 4, obj + 0x44);
        setReg64(ctx, 6, reg64(ctx, 5));
        setReg(ctx, 5, g.ld32(obj + 0x4C + pair * 4));
        call(rdram, ctx, runtime, 0x10F1F0u);
    }
    retVoid(ctx);
}
