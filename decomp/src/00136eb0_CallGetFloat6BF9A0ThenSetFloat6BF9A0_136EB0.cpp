// 0x136EB0 CallGetFloat6BF9A0ThenSetFloat6BF9A0_136EB0(f12): GetFloat6BF9A0 (0x17E428)(7), then f12 = (call 1's float
// result + f12), then SetFloat6BF9A0 (0x17E440)(7); returns what the last call returns
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x136EB0, CallGetFloat6BF9A0ThenSetFloat6BF9A0_136EB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const float t1 = farg(ctx, 0);
    call(rdram, ctx, runtime, 0x17E428u, {7});
    const float fres1 = ctx->f[0];
    const float t2 = FPU_ADD_S(fres1, t1);
    ctx->f[12] = t2;
    call(rdram, ctx, runtime, 0x17E440u, {7});
    retVoid(ctx);
}
