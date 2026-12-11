// 0x157FD8 NearAnyMarker(obj, p): 1 while the word at 0x338614 is set; else 1 when obj->+8 is set and
// 0x158A70(obj->+8, p) returns non-zero (all 64 bits); else 1 if p is within 0.6 (squared distance below 0.36) of
// the point +0x40 of any of the 4 markers at obj + 0x710 (0x50 bytes each) that are on (+4), else 0 (f0 = the last
// squared distance)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x157FD8, NearAnyMarker, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t pWhole = reg64(ctx, 5);
    if (g.ld32(0x338614u) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t other = g.ld32(obj + 8);
    if (other != 0)
    {
        setReg(ctx, 4, other);
        setReg64(ctx, 5, pWhole);
        call(rdram, ctx, runtime, 0x158A70u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 1);
            return;
        }
    }
    const float limit = asFloat(0x3EB851ECu);
    uint32_t m = obj + 0x710;
    for (int i = 0; i < 4; ++i, m += 0x50)
    {
        if (g.ld32(m + 4) == 0)
            continue;
        const float dx = FPU_SUB_S(g.ldf(p + 0), g.ldf(m + 0x40));
        const float dy = FPU_SUB_S(g.ldf(p + 4), g.ldf(m + 0x44));
        const float dz = FPU_SUB_S(g.ldf(p + 8), g.ldf(m + 0x48));
        const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
        ctx->f[0] = d2;
        if (setCC(ctx, FPU_C_LT_S(d2, limit)))
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
