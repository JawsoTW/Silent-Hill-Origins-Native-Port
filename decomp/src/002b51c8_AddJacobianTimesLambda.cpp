// 0x2B51C8 AddJacobianTimesLambda (out, J, lambda, k): adds the four Jacobian rows of entry k times the four lambdas to entry k's two vectors:
// out[k] (32 bytes) +0..+8 += sum_r J[k] (rows of 0x40 bytes) +r*0x40 +0..+8 * lambda[r], and likewise +0x10..+0x18 (f0 is left
// as the last product)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B51C8, AddJacobianTimesLambda, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t k = arg(ctx, 3) * 32;
    const uint32_t out = arg(ctx, 0) + k, J = arg(ctx, 1) + k, lambda = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    for (uint32_t half = 0; half < 0x20; half += 0x10)
        for (uint32_t c = 0; c < 12; c += 4)
        {
            float sum = ld(out + half + c);
            for (uint32_t r = 0; r < 4; ++r)
            {
                ctx->f[0] = mul_s(ld(J + r * 0x40 + half + c), ld(lambda + r * 4));
                sum = add_s(sum, ctx->f[0]);
            }
            st(out + half + c, sum);
        }
    setReg(ctx, 2, out + 0x10); // v0 is left as the second vector's address
    retVoid(ctx);
}
