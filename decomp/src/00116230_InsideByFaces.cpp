// 0x116230 InsideByFaces(obj, p): casts a ray from p + (0, 0, 1000) to p against the obj->+0x204 faces
// at obj->+0x208 (0x3C bytes each: plane normal +0 and distance +0xC, a second axis at +0x10 with its range +0x1C ..
// +0x20): counts the faces the ray meets past its start (t > 0) whose hit point lies in that range along the axis;
// returns the count & 1 (f0 = the last value the loop left there)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x116230, InsideByFaces, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float px = g.ldf(p + 0), py = g.ldf(p + 4), pz = g.ldf(p + 8);
    const float sz = FPU_ADD_S(pz, 1000.0f);
    const float dz = FPU_SUB_S(pz, sz), dx = FPU_SUB_S(px, px), dy = FPU_SUB_S(py, py);
    float f0 = dz;
    uint32_t face = g.ld32(obj + 0x208);
    uint32_t hits = 0;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x204)); ++i, face += 0x3C)
    {
        const float nx = g.ldf(face + 0), ny = g.ldf(face + 4), nz = g.ldf(face + 8);
        const float along = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, dx), FPU_MUL_S(ny, dy)), FPU_MUL_S(nz, dz));
        const float at = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, g.ldf(p + 0)), FPU_MUL_S(ny, g.ldf(p + 4))),
                                             FPU_MUL_S(nz, g.ldf(p + 8))),
                                   g.ldf(face + 0xC));
        f0 = at;
        const float t = FPU_DIV_S(at, FPU_NEG_S(along));
        if (!setCC(ctx, FPU_C_LT_S(0.0f, t)))
            continue;
        const float qx = FPU_ADD_S(g.ldf(p + 0), FPU_MUL_S(dx, t));
        const float qy = FPU_ADD_S(g.ldf(p + 4), FPU_MUL_S(dy, t));
        const float qz = FPU_ADD_S(g.ldf(p + 8), FPU_MUL_S(dz, t));
        f0 = FPU_MUL_S(g.ldf(face + 0x18), qz);
        const float s = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(face + 0x10), qx), FPU_MUL_S(g.ldf(face + 0x14), qy)), f0);
        if (!setCC(ctx, FPU_C_LE_S(g.ldf(face + 0x1C), s)))
            continue;
        f0 = g.ldf(face + 0x20);
        if (setCC(ctx, FPU_C_LE_S(s, f0)))
            ++hits;
    }
    ctx->f[0] = f0;
    ret(ctx, hits & 1u);
}
