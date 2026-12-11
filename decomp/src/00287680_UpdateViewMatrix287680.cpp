// 0x287680 UpdateViewMatrix287680(): once (until the flag at 0x7063B0+0x6F0 is set) builds a 2D view matrix in the
// view block at 0x7063B0: 0x24B670(matrix, the camera at +0x590 picked by +0x610, +0x550), a scale by (k, k, 1) with
// k = 1, or +0x6F8 when the mode at [+0x724]+0x14 is not 2, a scale by (-m, m, 1) with m the smaller of the sizes at
// +0x614 / +0x618, and a move by (w * k / 2, -h * k / 2, 0) (0x24BA90 / 0x24BCD0); the matrix is kept at +0x630 and
// 0x24B9F0(+0x670, matrix) runs. Every call then refreshes the matrix at 0x706A60 from the one at 0x7069E0 and
// 0x226528([[0x706AD4] + 4]) (0x24B670). Returns 0x706A60.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x287680, UpdateViewMatrix287680, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    g.stf(frame.at(0xA8), ctx->f[21]);
    g.stf(frame.at(0xA0), ctx->f[20]);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    const uint32_t view = 0x7063B0u;
    if (g.ld32(view + 0x6F0u) == 0)
    {
        float k = 1.0f;
        if (g.ld32(g.ld32(view + 0x724u) + 0x14u) != 2)
            k = g.ldf(view + 0x6F8u);
        ctx->f[21] = k;
        ctx->f[20] = 1.0f;
        const uint32_t matrix = frame.at(0x20), scale = frame.at(0), move = frame.at(0x10), size = frame.at(0x60);
        call(rdram, ctx, runtime, 0x24B670u, {matrix, g.ld32(view + 0x590u + 4u * g.ld32(view + 0x610u)), view + 0x550u});
        g.st64(size, g.ldu64(view + 0x614u));
        g.stf(scale, k);
        g.stf(scale + 4u, k);
        g.stf(scale + 8u, 1.0f);
        call(rdram, ctx, runtime, 0x24BA90u, {matrix, scale, 2u});
        const float m = min_s(g.ldf(size + 4u), g.ldf(size));
        g.stf(scale + 8u, 1.0f);
        g.stf(scale + 4u, m);
        g.stf(scale, neg_s(m));
        ctx->f[0] = m;
        ctx->f[1] = neg_s(m);
        ctx->f[2] = g.ldf(size);
        call(rdram, ctx, runtime, 0x24BA90u, {matrix, scale, 2u});
        const float half = mul_s(k, 0.5f);
        g.st32(move + 8u, 0);
        const float y = neg_s(mul_s(g.ldf(size + 4u), half)), x = mul_s(g.ldf(size), half);
        g.stf(move, x);
        g.stf(move + 4u, y);
        ctx->f[0] = x;
        ctx->f[1] = y;
        ctx->f[2] = half;
        call(rdram, ctx, runtime, 0x24BCD0u, {matrix, move, 2u});
        // the four quadwords go through a3, t0, a2 and v0, which the next call still sees
        std::memcpy(&ctx->r[7], mem(rdram, matrix), 16);
        std::memcpy(&ctx->r[8], mem(rdram, matrix + 0x10u), 16);
        std::memcpy(&ctx->r[6], mem(rdram, matrix + 0x20u), 16);
        std::memcpy(&ctx->r[2], mem(rdram, matrix + 0x30u), 16);
        std::memcpy(mem(rdram, view + 0x630u), mem(rdram, matrix), 0x40);
        setReg(ctx, 3, view + 0x630u);
        call(rdram, ctx, runtime, 0x24B9F0u, {view + 0x670u, matrix});
        g.st32(view + 0x6F0u, 1);
    }
    const uint32_t matrix = 0x706A60u, base = matrix - 0x80u;
    const uint32_t scene = g.ld32(matrix + 0x74u);
    const uint32_t local = call(rdram, ctx, runtime, 0x226528u, {g.ld32(scene + 4u)});
    call(rdram, ctx, runtime, 0x24B670u, {matrix, base, local});
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    return ret(ctx, matrix);
}
