// 0x178438 GrowBoundsByBox(box, bounds): widens the six plane distances bounds[0..5] to cover both corners
// box->+0x6C and box->+0x60 (against the six axis directions at 0x696900, copied to the stack each time) and adds
// the box's volume to bounds[6]; returns box (f0 = the box's z difference)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x178438, GrowBoundsByBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t boxWhole = reg64(ctx, 4);
    const uint32_t box = arg(ctx, 0), bounds = arg(ctx, 1);
    auto widen = [&](uint32_t corner) {
        float dirs[18];
        for (uint32_t i = 0; i < 18; ++i)
            dirs[i] = g.ldf(0x696900u + i * 4);
        for (uint32_t i = 0; i < 6; ++i)
        {
            const float* d = dirs + i * 3;
            const float v = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(corner + 0), d[0]), FPU_MUL_S(g.ldf(corner + 4), d[1])),
                                                FPU_MUL_S(g.ldf(corner + 8), d[2])));
            if (setCC(ctx, FPU_C_LT_S(g.ldf(bounds + i * 4), v)))
                g.stf(bounds + i * 4, v);
        }
    };
    widen(box + 0x6C);
    widen(box + 0x60);
    const uint32_t c = box + 0x60;
    const float dx = FPU_SUB_S(g.ldf(c + 0), g.ldf(c + 0xC));
    const float dy = FPU_SUB_S(g.ldf(c + 4), g.ldf(c + 0x10));
    const float dz = FPU_SUB_S(g.ldf(c + 8), g.ldf(c + 0x14));
    g.stf(bounds + 0x18, FPU_ADD_S(g.ldf(bounds + 0x18), FPU_MUL_S(FPU_MUL_S(dx, dy), dz)));
    ctx->f[0] = dz;
    setReg64(ctx, 2, boxWhole);
    retVoid(ctx);
}
