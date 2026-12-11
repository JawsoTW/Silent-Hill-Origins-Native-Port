// 0x2B86D0 TransformInertiaByTranspose (out, inertia, rot): out = rot^T * inertia * rot for 3x3 matrices in rows of 0x10 (each sum k0 + k1 then + k2). rot is
// re-read for every entry after the first, after the store before it, like the game; f0 is left as rot[0][2] and v0 as out
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B86D0, TransformInertiaByTranspose, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), I = arg(ctx, 1), R = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const auto r = [&](int i, int j) { return ld(R + i * 0x10 + j * 4); };
    float rot[3][3], in[3][3], t[3][3];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
        {
            rot[i][j] = r(i, j);
            in[i][j] = ld(I + i * 0x10 + j * 4);
        }
    // t = rot^T * inertia
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            t[i][j] = add_s(add_s(mul_s(rot[0][i], in[0][j]), mul_s(rot[1][i], in[1][j])), mul_s(rot[2][i], in[2][j]));
    // out = t * rot, rot re-read after the first entry
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
        {
            const bool first = i == 0 && j == 0;
            const float r0 = first ? rot[0][0] : r(0, j), r1 = first ? rot[1][0] : r(1, j), r2 = first ? rot[2][0] : r(2, j);
            st(out + i * 0x10 + j * 4, add_s(add_s(mul_s(t[i][0], r0), mul_s(t[i][1], r1)), mul_s(t[i][2], r2)));
        }
    ctx->f[0] = r(0, 2);
    ret(ctx, out);
}
