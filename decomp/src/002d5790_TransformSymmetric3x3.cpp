// 0x2D5790 TransformSymmetric3x3(out, a, m): out = m^T * a^T * m for 3x3 matrices, a packed (rows of 3 floats,
// stride 0xC), m in a matrix (rows stride 0x10), out packed. The product t = a * m is kept on the stack transposed
// (column j of t at +j*0x10). Each element is (x0*y0 + x1*y1) + x2*y2. Then the off-diagonal pairs of out are
// replaced by their average ((out[i][j] + out[j][i]) * 0.5), which makes out symmetric. m is read again from memory
// for every element after the first, as the game does (out may be m). f0 = 0.5 afterwards.
// 0x30-byte frame: t^T +0..+0x28 (no calls, no ra).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D5790, TransformSymmetric3x3, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), m = reg(ctx, 6);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    const auto dot = [](float x0, float y0, float x1, float y1, float x2, float y2) {
        return add_s(add_s(mul_s(x0, y0), mul_s(x1, y1)), mul_s(x2, y2));
    };
    const auto M = [&](uint32_t r, uint32_t c) { return g.ldf(m + r * 0x10u + c * 4u); };
    // m is all read before anything is stored
    float mm[3][3];
    for (uint32_t r = 0; r < 3; ++r)
        for (uint32_t c = 0; c < 3; ++c)
            mm[r][c] = M(r, c);
    float t[3][3]; // t[i][j] = (a * m)[i][j]
    for (uint32_t i = 0; i < 3; ++i)
    {
        const float a0 = g.ldf(a + i * 0xCu), a1 = g.ldf(a + i * 0xCu + 4u), a2 = g.ldf(a + i * 0xCu + 8u);
        for (uint32_t j = 0; j < 3; ++j)
            t[i][j] = dot(a0, mm[0][j], a1, mm[1][j], a2, mm[2][j]);
    }
    for (uint32_t j = 0; j < 3; ++j)
        for (uint32_t i = 0; i < 3; ++i)
            g.stf(sp + j * 0x10u + i * 4u, t[i][j]);
    float o[3][3];
    for (uint32_t j = 0; j < 3; ++j)
        for (uint32_t c = 0; c < 3; ++c)
        {
            const bool first = j == 0 && c == 0;
            o[j][c] = dot(t[0][j], first ? mm[0][0] : M(0, c), t[1][j], first ? mm[1][0] : M(1, c), t[2][j],
                          first ? mm[2][0] : M(2, c));
            g.stf(out + j * 0xCu + c * 4u, o[j][c]);
        }
    const float half = fbits(0x3F000000u);
    const float o01 = mul_s(add_s(o[0][1], o[1][0]), half);
    const float o02 = mul_s(add_s(o[0][2], o[2][0]), half);
    const float o12 = mul_s(add_s(o[1][2], o[2][1]), half);
    g.stf(out + 4u, o01);
    g.stf(out + 8u, o02);
    g.stf(out + 0x14u, o12);
    g.stf(out + 0xCu, o01);
    g.stf(out + 0x18u, o02);
    g.stf(out + 0x1Cu, o12);
    ctx->f[0] = half;
    retVoid(ctx);
}
