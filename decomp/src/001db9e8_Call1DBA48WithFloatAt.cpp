// 0x1DB9E8 Call1DBA48WithFloatAt(obj, pv): when pv is non-null (whole register), 0x1DBA48(obj, pv) with f12 = the
// float at pv. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DB9E8, Call1DBA48WithFloatAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), pv = reg64(ctx, 5);
    if (pv != 0)
    {
        ctx->f[12] = g.ldf(static_cast<uint32_t>(pv));
        call(rdram, ctx, runtime, 0x1DBA48u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
