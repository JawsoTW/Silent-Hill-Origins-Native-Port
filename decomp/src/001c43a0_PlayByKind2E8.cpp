// 0x1C43A0 PlayByKind2E8(obj): by the kind at obj+0x2E8: 0 -> 0x17F6D0(obj, float obj+0x2D0), 1 ->
// 0x17F6F8(obj, float obj+0x2D0); any other kind returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C43A0, PlayByKind2E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kind = g.ld32(obj + 0x2E8u);
    if (kind != 0 && kind != 1)
    {
        ret(ctx, 1);
        return;
    }
    ctx->f[12] = g.ldf(obj + 0x2D0u);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, kind == 0 ? 0x17F6D0u : 0x17F6F8u);
    retVoid(ctx);
}
