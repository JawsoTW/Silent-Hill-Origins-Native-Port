// 0x1299E8 GetFlatDirection_1299E8(out, obj): the (x, z) pair at (+0x2AA8)->+0x3C as the vector (x, 0, z), made
// unit length (sqrt of func_1190B0 (0x1190B0), left as is when 0), is written to out. Returns out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1299E8, GetFlatDirection_1299E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t dir = frame.at(0);
    const uint32_t pair = g.ld32(obj + 0x2AA8) + 0x3C;
    const uint32_t x = g.ld32(pair), z = g.ld32(pair + 4);
    // the game copies the pair through the stack twice (struct copies); the words it leaves behind
    for (const uint32_t at : {0x20u, 0x10u, 0x30u})
    {
        g.st32(frame.at(at), x);
        g.st32(frame.at(at) + 4, z);
    }
    g.st32(dir + 0, x);
    g.st32(dir + 4, 0);
    g.st32(dir + 8, z);
    setReg64(ctx, 2, static_cast<uint64_t>(z) << 32 | x); // v0 / a2: left by the copies
    setReg64(ctx, 6, z);
    setReg64(ctx, 7, 0xFFFFFFFFull); // a3: the low-word mask
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
    ctx->f[0] = 0.0f;
    ctx->f[3] = ctx->f[1];
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
    {
        ctx->f[0] = 1.0f;
        ctx->f[3] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
    }
    ctx->f[0] = FPU_MUL_S(g.ldf(dir + 0), ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(g.ldf(dir + 4), ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(g.ldf(dir + 8), ctx->f[3]);
    g.stf(dir + 0, ctx->f[0]);
    g.stf(dir + 4, ctx->f[1]);
    g.stf(dir + 8, ctx->f[2]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(out + i, g.ld32(dir + i));
    // t1 / t2: left by the 64-bit copy
    setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(dir + 4)) << 32 | g.ld32(dir));
    setReg(ctx, 10, g.ld32(dir + 8));
    ret(ctx, out);
}
