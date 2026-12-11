// 0x1A26C0 Facing_1A26C0(obj, slot, from, dir, to): 1 when the unit vector from `from` to `to` (left as it is when its
// length is not above 0) dotted with dir reaches slot's threshold (obj + slot*0x1C + 0x12D0), otherwise 0. f0 keeps
// the dot product.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A26C0, Facing_1A26C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), slot = arg(ctx, 1), from = arg(ctx, 2), dir = arg(ctx, 3), to = arg(ctx, 4);
    float x = FPU_SUB_S(g.ldf(to), g.ldf(from));
    float y = FPU_SUB_S(g.ldf(to + 4u), g.ldf(from + 4u));
    float z = FPU_SUB_S(g.ldf(to + 8u), g.ldf(from + 8u));
    const float len = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
    if (FPU_C_OLT_S(0.0f, len))
    {
        const float inv = FPU_DIV_S(1.0f, len);
        x = FPU_MUL_S(x, inv);
        z = FPU_MUL_S(z, inv);
        y = FPU_MUL_S(y, inv);
    }
    const float dot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(dir), x), FPU_MUL_S(g.ldf(dir + 4u), y)), FPU_MUL_S(g.ldf(dir + 8u), z));
    ctx->f[0] = dot;
    const uint32_t row = static_cast<uint32_t>(static_cast<int32_t>(slot) * 0x1C);
    const uint32_t hit = FPU_C_OLE_S(g.ldf(row + obj + 0x12D0u), dot) ? 1u : 0u;
    setReg(ctx, 3, hit);
    ret(ctx, hit);
}
