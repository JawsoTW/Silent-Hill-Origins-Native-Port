// 0x1EC4E8 Run1EA090IfBelow4(i, obj): when the first word (int) of entry i (table at obj+8) is below 4, returns
// 0x1EA090(obj, i, 0); otherwise 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC4E8, Run1EA090IfBelow4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t i64 = reg64(ctx, 4), obj64 = reg64(ctx, 5);
    const uint32_t i = static_cast<uint32_t>(i64), obj = static_cast<uint32_t>(obj64);
    const uint32_t entry = g.ld32((i << 2) + g.ld32(obj + 8u));
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, i64);
    setReg64(ctx, 6, obj64);
    if (static_cast<int32_t>(g.ld32(entry)) >= 4)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1EA090u);
    retVoid(ctx);
}
