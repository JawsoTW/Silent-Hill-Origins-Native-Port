// 0x111B70 BuildLookAxes(unused, m, dir, up): forward m->+0x20 = dir made unit length (Vec3Normalize
// (0x24EA20)); right m->+0 = up x forward (up = the default at 0x68A8C0 when none), normalised; then m->+0x10 =
// forward x right; ClearFlags20003 (0x24B650)(m); returns what that returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x111B70, BuildLookAxes, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mWhole = reg64(ctx, 5), upWhole = reg64(ctx, 7);
    const uint32_t m = arg(ctx, 1);
    const uint32_t fwd = m + 0x20, up2 = m + 0x10;
    setReg64(ctx, 4, static_cast<uint64_t>(sext(fwd)));
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x24EA20u);
    const uint32_t up = upWhole != 0 ? static_cast<uint32_t>(upWhole) : 0x68A8C0u;
    // right = up x forward, read and written in the game's order
    const float rx = FPU_SUB_S(FPU_MUL_S(g.ldf(up + 4), g.ldf(fwd + 8)), FPU_MUL_S(g.ldf(up + 8), g.ldf(fwd + 4)));
    g.stf(m + 0, rx);
    const float fx = g.ldf(fwd + 0);
    const float ry = FPU_SUB_S(FPU_MUL_S(g.ldf(up + 8), fx), FPU_MUL_S(g.ldf(up + 0), g.ldf(fwd + 8)));
    g.stf(m + 4, ry);
    const float a = FPU_MUL_S(g.ldf(up + 0), g.ldf(fwd + 4));
    const float rz = FPU_SUB_S(a, FPU_MUL_S(g.ldf(up + 4), fx));
    g.stf(m + 8, rz);
    setReg64(ctx, 7, upWhole != 0 ? upWhole : 0x68A8C0u);
    setReg64(ctx, 4, mWhole);
    setReg64(ctx, 5, mWhole);
    call(rdram, ctx, runtime, 0x24EA20u);
    // second axis = forward x right
    {
        const float fy = g.ldf(fwd + 4), r2 = g.ldf(m + 8), fz = g.ldf(fwd + 8), r1 = g.ldf(m + 4), r0 = g.ldf(m + 0);
        const float fx2 = g.ldf(fwd + 0);
        g.stf(up2 + 0, FPU_SUB_S(FPU_MUL_S(fy, r2), FPU_MUL_S(fz, r1)));
        g.stf(up2 + 4, FPU_SUB_S(FPU_MUL_S(g.ldf(fwd + 8), r0), FPU_MUL_S(fx2, r2)));
    }
    {
        const float fy = g.ldf(fwd + 4), fx = g.ldf(fwd + 0), r1 = g.ldf(m + 4), r0 = g.ldf(m + 0);
        g.stf(up2 + 8, FPU_SUB_S(FPU_MUL_S(fx, r1), FPU_MUL_S(fy, r0)));
    }
    setReg64(ctx, 4, mWhole);
    call(rdram, ctx, runtime, 0x24B650u);
    retVoid(ctx);
}
