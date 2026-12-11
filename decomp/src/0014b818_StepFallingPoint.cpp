// 0x14B818 StepFallingPoint(obj, p): p = {+4 index, +8 dt, +0xC an array of 16-byte velocities}: the
// velocity at the index loses 9.8 * dt in y, then obj->+4's position at +0x80 moves by velocity * dt and the index
// goes up by one; returns obj (the whole register; f0 = the new y)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x14B818, StepFallingPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t body = g.ld32(obj + 4);
    const float dt = g.ldf(p + 8);
    const uint32_t vel = g.ld32(p + 0xC) + (g.ld32(p + 4) << 4);
    const float fall = FPU_MUL_S(dt, asFloat(0x411CCCCDu));
    g.stf(vel + 4, FPU_SUB_S(g.ldf(vel + 4), fall));
    const float dt2 = g.ldf(p + 8);
    const uint32_t v = g.ld32(p + 0xC) + (g.ld32(p + 4) << 4);
    const float sx = FPU_MUL_S(g.ldf(v + 0), dt2);
    const float sy = FPU_MUL_S(g.ldf(v + 4), dt2);
    const float sz = FPU_MUL_S(g.ldf(v + 8), dt2);
    const float x = FPU_ADD_S(g.ldf(body + 0x80), sx);
    const float y = FPU_ADD_S(g.ldf(body + 0x84), sy);
    const float z = FPU_ADD_S(g.ldf(body + 0x88), sz);
    g.stf(body + 0x80, x);
    g.stf(body + 0x84, y);
    g.stf(body + 0x88, z);
    g.st32(p + 4, g.ld32(p + 4) + 1);
    ctx->f[0] = y;
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
