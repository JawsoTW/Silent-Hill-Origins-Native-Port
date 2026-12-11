// 0x126A28 CallOnPart310IfSet_126A28(obj, on): when on is set: part = GetPart40_13C330 (0x13C330)(obj, on), then
// CallOnMain3_10F1F0 (0x10F1F0)(obj + 0x310, obj->+0xEC0, part); returns what that returns (v0 is left as it was when
// on is 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126A28, CallOnPart310IfSet_126A28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        call(rdram, ctx, runtime, 0x13C330u);
        const uint64_t part = reg64(ctx, 2);
        setReg(ctx, 5, g.ld32(obj + 0xEC0));
        setReg(ctx, 4, obj + 0x310);
        setReg64(ctx, 6, part);
        call(rdram, ctx, runtime, 0x10F1F0u);
    }
    retVoid(ctx);
}
