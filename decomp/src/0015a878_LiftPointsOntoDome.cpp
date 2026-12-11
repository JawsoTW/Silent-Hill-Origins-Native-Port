// 0x15A878 LiftPointsOntoDome(obj): for each of the obj->+0x280 points at obj->+0x35C (0x38 bytes each):
// x and z = the point's x and z / obj->+0x290, s = x*x + z*z held at 1, y = -sqrt(1 - s) (through 0x26D4B8 when the
// quick square root is not a number); then (x, y, z) * obj->+0x368 goes to the point's +0xC; returns the count when
// there are none, else 0 (f0 = the last scaled z)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x15A878, LiftPointsOntoDome, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(g.ld32(obj + 0x280));
    uint32_t e = g.ld32(obj + 0x35C);
    if (n <= 0)
    {
        ret(ctx, static_cast<uint32_t>(n));
        return;
    }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x280)); e += 0x38)
    {
        const float scale = g.ldf(obj + 0x290);
        float x = FPU_DIV_S(g.ldf(e + 0), scale);
        float z = FPU_DIV_S(g.ldf(e + 8), scale);
        float s = FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(z, z));
        if (!setCC(ctx, FPU_C_LT_S(1.0f, s)))
        {
        }
        else
            s = 1.0f;
        ctx->f[12] = FPU_SUB_S(1.0f, s);
        ctx->f[0] = FPU_SQRT_S(ctx->f[12]);
        if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[0])))
            call(rdram, ctx, runtime, 0x26D4B8u);
        float y = FPU_NEG_S(ctx->f[0]);
        ++i;
        const float k = g.ldf(obj + 0x368);
        x = FPU_MUL_S(x, k);
        z = FPU_MUL_S(z, k);
        y = FPU_MUL_S(y, k);
        g.stf(e + 0xC, x);
        g.stf(e + 0x10, y);
        g.stf(e + 0x14, z);
        ctx->f[0] = z;
    }
    ret(ctx, 0);
}
