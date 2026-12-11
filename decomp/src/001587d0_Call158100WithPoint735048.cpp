// 0x1587D0 Call158100WithPoint735048(obj, f12): p = obj->+0xC; none: returns 0x730000 (the upper half of
// 0x735048, as the code leaves it); else 0x158100(p, f12 = the float at 0x735058, f13 = the float at 0x73505C,
// f14 = f12 as it came); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1587D0, Call158100WithPoint735048, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj + 0xC);
    if (p == 0)
    {
        ret(ctx, 0x730000u);
        return;
    }
    ctx->f[14] = farg(ctx, 0);
    ctx->f[13] = g.ldf(0x73505Cu);
    ctx->f[12] = g.ldf(0x735058u);
    call(rdram, ctx, runtime, 0x158100u, {p});
    retVoid(ctx);
}
