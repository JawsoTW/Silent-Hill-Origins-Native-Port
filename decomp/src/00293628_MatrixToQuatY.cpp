// 0x293628 MatrixToQuatY(quat, matrix): the matrix -> quaternion case where the y term is biggest:
// s = sqrt(uy - (az + rx) + 1); y = s / 2; with t = 0.5 / s: w = (ax - rz) t, z = (uz + ay) t, x = (ry + ux) t.
// Returns quat (f0 = x).
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x293628, MatrixToQuatY, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), m = arg(ctx, 1);
    const float s = sqrt_s(add_s(sub_s(g.ldf(m + 0x14u), add_s(g.ldf(m + 0x28u), g.ldf(m + 0x00u))), 1.0f));
    const float t = div_s(0.5f, s);
    g.stf(q + 0x4u, mul_s(s, 0.5f));
    g.stf(q + 0xCu, mul_s(sub_s(g.ldf(m + 0x20u), g.ldf(m + 0x08u)), t));
    g.stf(q + 0x8u, mul_s(add_s(g.ldf(m + 0x18u), g.ldf(m + 0x24u)), t));
    const float x = mul_s(add_s(g.ldf(m + 0x10u), g.ldf(m + 0x04u)), t);
    g.stf(q + 0x0u, x);
    ctx->f[0] = x;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
