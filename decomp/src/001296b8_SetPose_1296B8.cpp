// 0x1296B8 SetPose_1296B8(obj, pos, dir): builds the matrix (side = dir x up normalised (func_24EA20
// (0x24EA20)), up = side x dir, dir, pos), finishes it with func_24B650 (0x24B650) and hands it to the body's method
// +0x74/+0x38 (obj + 0x40, &m, obj + 0x40); dir's x/z go to (+0x2AA8)->+0x3C, dir to +0x2C00 (+0x2BFC = 0), pos to
// +0x2A80, then func_1ACD10 (0x1ACD10)(+0x2730, +0x2740, pos) and +0x2C68 = 1. Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1296B8, SetPose_1296B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1), dir = arg(ctx, 2);
    const Frame frame(ctx, 0xC0);
    const uint32_t m = frame.at(0), up = frame.at(0x40), flat = frame.at(0x50), flat2 = frame.at(0x60);
    g.stf(up + 4, 1.0f);
    g.st32(up + 0, 0);
    g.st32(up + 8, 0);
    ctx->f[4] = g.ldf(dir + 4);
    ctx->f[2] = g.ldf(dir + 8);
    ctx->f[1] = 1.0f;
    ctx->f[0] = g.ldf(dir + 0);
    const float upZ = g.ldf(up + 8);
    ctx->f[3] = g.ldf(up + 0);
    ctx->f[6] = FPU_MUL_S(ctx->f[2], ctx->f[1]);
    ctx->f[1] = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    ctx->f[5] = FPU_MUL_S(ctx->f[4], upZ);
    ctx->f[4] = FPU_MUL_S(ctx->f[4], ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[3]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], upZ);
    ctx->f[5] = FPU_SUB_S(ctx->f[5], ctx->f[6]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
    g.stf(m + 0, ctx->f[5]);
    g.stf(m + 8, ctx->f[1]);
    g.stf(m + 4, ctx->f[2]);
    call(rdram, ctx, runtime, 0x24EA20u, {m, m});
    ctx->f[4] = g.ldf(m + 4);
    ctx->f[1] = g.ldf(dir + 4);
    ctx->f[2] = g.ldf(m + 8);
    ctx->f[7] = g.ldf(dir + 8);
    ctx->f[0] = g.ldf(m + 0);
    ctx->f[6] = FPU_MUL_S(ctx->f[2], ctx->f[1]);
    ctx->f[3] = g.ldf(dir + 0);
    ctx->f[5] = FPU_MUL_S(ctx->f[4], ctx->f[7]);
    ctx->f[1] = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    ctx->f[4] = FPU_MUL_S(ctx->f[4], ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[3]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[7]);
    ctx->f[5] = FPU_SUB_S(ctx->f[5], ctx->f[6]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
    g.stf(m + 0x10, ctx->f[5]);
    g.stf(m + 0x18, ctx->f[1]);
    g.stf(m + 0x14, ctx->f[2]);
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        g.st32(m + 0x20 + i, g.ld32(dir + i));
        g.st32(m + 0x30 + i, g.ld32(pos + i));
    }
    // a2 / a3: left by the 64-bit copy
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    setReg(ctx, 7, g.ld32(pos + 8));
    call(rdram, ctx, runtime, 0x24B650u, {m});
    const uint32_t body = obj + 0x40;
    setReg(ctx, 6, body); // a2: the body, passed on
    const uint32_t vtable = g.ld32(body + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {body + delta, m});
    ctx->f[0] = g.ldf(m + 0x20);
    ctx->f[1] = g.ldf(m + 0x28);
    g.stf(flat + 0, ctx->f[0]);
    g.stf(flat + 4, ctx->f[1]);
    const uint32_t pair = g.ld32(obj + 0x2AA8) + 0x3C;
    for (uint32_t i = 0; i < 8; i += 4)
    {
        g.st32(flat2 + i, g.ld32(flat + i));
        g.st32(pair + i, g.ld32(flat2 + i));
    }
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2C00 + i, g.ld32(m + 0x20 + i));
    g.stf(obj + 0x2BFC, upZ);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2A80 + i, g.ld32(pos + i));
    // t1: left by the 64-bit copy (func_1ACD10 reads it as an argument register)
    setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    call(rdram, ctx, runtime, 0x1ACD10u, {obj + 0x2730, obj + 0x2740, pos});
    g.st32(obj + 0x2C68, 1);
    ret(ctx, 1);
}
