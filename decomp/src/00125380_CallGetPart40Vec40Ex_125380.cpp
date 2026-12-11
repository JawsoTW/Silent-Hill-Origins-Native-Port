// 0x125380 CallGetPart40Vec40Ex_125380(obj): GetPart40Vec40 (0x13C308)(a0 as it came, a1 as it came), then obj->+4
// (float) = (obj->+4 (float) + 1.0f), then f0 (returned) = (obj->+4 (float) + 1.0f); v0 stays what that call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x125380, CallGetPart40Vec40Ex_125380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C308u);
    const float t1 = g.ldf(obj + 4);
    const float t2 = FPU_ADD_S(t1, 1.0f);
    g.stf(obj + 4, t2);
    ctx->f[0] = t2;
    retVoid(ctx);
}
