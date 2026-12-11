// 0x2EA170 SetFixedVectorFrom (obj, unused, v): as SetFixedVector (0x2E9DD8) with v in a2, returning obj in both cases
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2EA170, SetFixedVectorFrom, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    if (g.ld32(obj + 0xF40) != 9)
    {
        ctx->f[0] = g.ldf(v + 0xC);
        ctx->f[12] = mul_s(ctx->f[0], fbits(0x4B800000u));
        const uint32_t r = jal(rdram, ctx, runtime, 0x1F8088u);
        setReg(ctx, 8, g.ld32(v + 8));
        ctx->f[12] = fbits(r & 0x1FFFFFFu);
        jal(rdram, ctx, runtime, 0x2EDD38u, {obj + 0x2C0, obj + 0xF00, g.ld32(v), g.ld32(v + 4)});
    }
    ret(ctx, obj);
}
