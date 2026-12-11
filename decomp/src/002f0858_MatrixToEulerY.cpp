// 0x2F0858 MatrixToEulerY (out, matrix): out[0] = 0x26CE80 (atan2) of -m[4] and m[0] (the rotation about the view axis); then on a stack
// copy of the 4x4 matrix: 0x24BCD0 (copy, 0x6AFFB8, 2), the rotation by -out[0] * [gp-0x7CD4] through 0x24B8C8 (with the axis
// copied from 0x6AFFE8), 0x24BCD0 (0x6AFFC8, 2); out[1..5] = m'[0], m'[5], m'[1], m'[12], m'[13]. Returns out
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2F0858, MatrixToEulerY, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t sp = frame.at(0);
    const uint32_t out = arg(ctx, 0), src = arg(ctx, 1) & ~15u;
    const uint32_t m = sp, axis = sp + 0x40;
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.st64(m + i, g.ld64(src + i));
    g.st64(axis, g.ld64(0x6AFFE8u));
    g.st32(axis + 8, g.ld32(0x6AFFF0u));
    ctx->f[12] = neg_s(fbits(g.ld32(m + 0x10)));
    ctx->f[13] = fbits(g.ld32(m));
    jal(rdram, ctx, runtime, 0x26CE80u); // atan2f
    uint32_t angle;
    std::memcpy(&angle, &ctx->f[0], 4);
    g.st32(out, angle);
    jal(rdram, ctx, runtime, 0x24BCD0u, {m, 0x6AFFB8u, 2});
    ctx->f[0] = fbits(g.ld32(reg(ctx, 28) - 0x7CD4));
    ctx->f[12] = mul_s(neg_s(fbits(g.ld32(out))), ctx->f[0]);
    jal(rdram, ctx, runtime, 0x24B8C8u, {m, axis, 2});
    jal(rdram, ctx, runtime, 0x24BCD0u, {m, 0x6AFFC8u, 2});
    const uint32_t picks[5][2] = {{4, 0}, {0xC, 4}, {8, 0x14}, {0x10, 0x30}, {0x14, 0x34}};
    for (const auto &p : picks)
        g.st32(out + p[0], g.ld32(m + p[1]));
    ctx->f[4] = fbits(g.ld32(m));
    ctx->f[0] = fbits(g.ld32(m + 4));
    ctx->f[1] = fbits(g.ld32(m + 0x14));
    ctx->f[2] = fbits(g.ld32(m + 0x30));
    ctx->f[3] = fbits(g.ld32(m + 0x34));
    ret(ctx, out);
}
