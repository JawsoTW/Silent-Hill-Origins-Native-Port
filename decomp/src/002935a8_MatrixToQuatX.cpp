// 0x2935A8 MatrixToQuatX(quat, matrix): the matrix -> quaternion case where the x term is biggest (RwMatrix: right
// +0x00, up +0x10, at +0x20): s = sqrt(rx - (uy + az) + 1); x = s / 2; with t = 0.5 / s: w = (uz - ay) t,
// y = (ry + ux) t, z = (rz + ax) t. Returns quat (f0 = z).
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2935A8, MatrixToQuatX, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), m = arg(ctx, 1);
    const float s = sqrt_s(add_s(sub_s(g.ldf(m + 0x00u), add_s(g.ldf(m + 0x14u), g.ldf(m + 0x28u))), 1.0f));
    const float t = div_s(0.5f, s);
    g.stf(q + 0x0u, mul_s(s, 0.5f));
    g.stf(q + 0xCu, mul_s(sub_s(g.ldf(m + 0x18u), g.ldf(m + 0x24u)), t));
    g.stf(q + 0x4u, mul_s(add_s(g.ldf(m + 0x04u), g.ldf(m + 0x10u)), t));
    const float z = mul_s(add_s(g.ldf(m + 0x08u), g.ldf(m + 0x20u)), t);
    g.stf(q + 0x8u, z);
    ctx->f[0] = z;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
