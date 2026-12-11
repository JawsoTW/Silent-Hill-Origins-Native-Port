// 0x1DBAE8 Call1DBB50WithFloatAt(obj, pv): when pv and obj are both non-null (whole registers), 0x1DBB50(obj, pv) with
// f12 = the float at pv. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DBAE8, Call1DBB50WithFloatAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0 && obj != 0)
    {
        setReg64(ctx, 2, obj);
        ctx->f[12] = g.ldf(static_cast<uint32_t>(pv));
        call(rdram, ctx, runtime, 0x1DBB50u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
