// 0x2AE1B8 SetValueAndInverse2C (ref, value f12): ref = {model, index}; in the model's part (model->+0x10) the 0x30-byte entry
// `index` of the table at +0x20 gets value at +0x2C, and the same entry of the table at +0x28 gets 1 / sqrt(value)
// (rsqrt.s). Returns ref, f0 = the inverse
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2AE1B8, SetValueAndInverse2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    const float value = farg(ctx, 0);
    const uint32_t part = g.ld32(g.ld32(ref) + 0x10);
    const uint32_t entry = g.ld32(ref + 4) * 0x30u;
    g.stf(entry + g.ld32(part + 0x20) + 0x2C, value);
    const float inverse = rsqrt_s(fbits(0x3F800000u), value);
    ctx->f[0] = inverse;
    g.stf(entry + g.ld32(part + 0x28) + 0x2C, inverse);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
