// 0x112FB8 GetBlendedPose(obj, out): the matrix to draw obj with: with a pose override (obj->+0x1A8)->+0 its
// +0x40 + 0x10, or without blending (obj->+0x2C clear) that of the current part obj->+0xD8[obj->+8]; else out is
// built from the part's matrix and the one at obj->+0x50 blended by obj->+0x28: row 3 and the forward row 2 (then
// normalised, Vec3Normalize (0x24EA20)) and the up row 1 are blended, row 0 = row 1 x row 2 (normalised) and row 1 =
// row 2 x row 0; returns out
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x112FB8, GetBlendedPose, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint64_t outWhole = reg64(ctx, 5);
    const uint32_t pose = g.ld32(obj + 0x1A8);
    const uint32_t over = pose != 0 ? g.ld32(pose) : 0;
    if (over != 0)
    {
        ret(ctx, g.ld32(over + 0x40) + 0x10);
        return;
    }
    const uint32_t part = g.ld32(g.ld32(obj + 0xD8 + g.ld32(obj + 8) * 4) + 0x40);
    if (g.ld32(obj + 0x2C) == 0)
    {
        ret(ctx, part + 0x10);
        return;
    }
    // dst = a + (b - a) * blend, worked through dst in memory as the game does
    auto blendRow = [&](uint32_t dst, uint32_t a, uint32_t b) {
        const float t = g.ldf(obj + 0x28);
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(dst + c, FPU_SUB_S(g.ldf(b + c), g.ldf(a + c)));
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(dst + c, FPU_MUL_S(g.ldf(dst + c), t));
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(dst + c, FPU_ADD_S(g.ldf(dst + c), g.ldf(a + c)));
    };
    // dst = p x q, each part stored before the next is worked out
    auto cross = [&](uint32_t dst, uint32_t p, uint32_t q) {
        g.stf(dst + 0, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 8)), FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 4))));
        g.stf(dst + 4, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 0)), FPU_MUL_S(g.ldf(p + 0), g.ldf(q + 8))));
        ctx->f[0] = FPU_SUB_S(FPU_MUL_S(g.ldf(p + 0), g.ldf(q + 4)), FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 0)));
        g.stf(dst + 8, ctx->f[0]);
    };
    blendRow(out + 0x30, obj + 0x70, part + 0x40);
    blendRow(out + 0x20, obj + 0x60, part + 0x30);
    call(rdram, ctx, runtime, 0x24EA20u, {out + 0x20, out + 0x20});
    blendRow(out + 0x10, obj + 0x50, part + 0x20);
    cross(out + 0x00, out + 0x10, out + 0x20);
    setReg64(ctx, 4, outWhole);
    setReg64(ctx, 5, outWhole);
    call(rdram, ctx, runtime, 0x24EA20u);
    cross(out + 0x10, out + 0x20, out + 0x00);
    setReg64(ctx, 2, outWhole);
    retVoid(ctx);
}
