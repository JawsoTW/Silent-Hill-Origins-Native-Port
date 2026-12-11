// 0x24BA90 MatrixScale24BA90(matrix, v, mode): mode 0 makes the matrix a pure scale by v (diagonal v, flags +0xC
// |= 3), mode 1 scales its rows (row i *= v[i]), mode 2 its columns (every row, the position too, *= v). Every mode
// then clears flag bits 0, 1 and 17 and returns the matrix. Any other mode reports error 0x80000003 (0x24A120 /
// 0x24A068) and returns 0 after clearing those bits in the word at address 0xC, as the game does.
// v is read again before every product, as the game does (v may lie inside the matrix).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x24BA90, MatrixScale24BA90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    uint32_t m = arg(ctx, 0);
    const uint32_t v = arg(ctx, 1);
    const uint32_t mode = arg(ctx, 2);

    if (mode == 0)
    {
        g.stf(m + 0x30u, 0.0f);
        g.stf(m, 1.0f);
        g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        for (uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(m + o, 0.0f);
        g.stf(m, g.ldf(v));
        ctx->f[0] = g.ldf(v + 4u);
        g.stf(m + 0x14u, ctx->f[0]);
        ctx->f[1] = g.ldf(v + 8u);
        g.stf(m + 0x28u, ctx->f[1]);
    }
    else if (mode == 1 || mode == 2)
    {
        const uint32_t rows = mode == 1 ? 3u : 4u;
        for (uint32_t r = 0; r < rows; ++r)
            for (uint32_t c = 0; c < 3; ++c)
            {
                const uint32_t at = m + 0x10u * r + 4u * c;
                const float x = g.ldf(at);
                ctx->f[0] = g.ldf(v + 4u * (mode == 1 ? r : c));
                g.stf(at, mul_s(x, ctx->f[0]));
            }
    }
    else
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AB7A0u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        m = 0;
    }
    const uint32_t flags = g.ld32(m + 0xCu) & 0xFFFDFFFCu;
    g.st32(m + 0xCu, flags);
    setReg(ctx, 3, 0xFFFDFFFCu);
    setReg(ctx, 4, flags);
    setReg(ctx, 7, m);
    return ret(ctx, m);
}
