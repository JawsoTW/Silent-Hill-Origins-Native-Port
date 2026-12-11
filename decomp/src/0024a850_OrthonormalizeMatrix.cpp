// 0x24A850 OrthonormalizeMatrix(out, m): out = m (4 rows of 3 floats, 16 bytes apart) with the 3x3 part made
// orthonormal: each row normalized (as 0x24EA20 Vec3Normalize: rows of length 0 or less are multiplied by their
// length), then the pair of rows that is most nearly perpendicular is kept (a row whose length was not above 0 is
// rebuilt instead) and the third row rebuilt as their cross product, the second of the pair as the cross product
// of that and the first; both normalized. out+0xC gets bits 0-1 set and bit 17 cleared. Returns out; f0 = the
// second rebuilt row's x.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include <cstring>

PS2X_DECOMP(0x24A850, OrthonormalizeMatrix, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    float r[4][3];
    for (uint32_t i = 0; i < 4; ++i)
        for (uint32_t k = 0; k < 3; ++k)
            r[i][k] = g.ldf(m + i * 0x10 + k * 4);
    auto normalize = [](float *v, float len) // len = sqrt of the squared length
    {
        const float s = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
        for (int k = 0; k < 3; ++k)
            v[k] = mul_s(v[k], s);
        return s;
    };
    auto len = [](const float *v)
    { return sqrt_s(add_s(add_s(mul_s(v[0], v[0]), mul_s(v[1], v[1])), mul_s(v[2], v[2]))); };
    auto dotAbs = [](const float *a, const float *b)
    {
        const float d = add_s(add_s(mul_s(a[0], b[0]), mul_s(a[1], b[1])), mul_s(a[2], b[2]));
        return le_s(0.0f, d) ? d : neg_s(d);
    };
    float inv[3];
    for (int i = 0; i < 3; ++i)
        inv[i] = normalize(r[i], len(r[i]));
    // (a, b, c): c = a x b, then b = c x a
    int a, b, c;
    if (!lt_s(0.0f, inv[0]))
        a = 1, b = 2, c = 0;
    else if (!lt_s(0.0f, inv[1]))
        a = 2, b = 0, c = 1;
    else if (!lt_s(0.0f, inv[2]))
        a = 0, b = 1, c = 2;
    else
    {
        const float d12 = dotAbs(r[1], r[2]), d20 = dotAbs(r[2], r[0]), d01 = dotAbs(r[0], r[1]);
        if (lt_s(d12, d20))
        {
            if (lt_s(d12, d01))
                a = 1, b = 2, c = 0;
            else
                a = 0, b = 1, c = 2;
        }
        else if (lt_s(d20, d01))
            a = 2, b = 0, c = 1;
        else
            a = 0, b = 1, c = 2;
    }
    float *A = r[a], *B = r[b], *C = r[c];
    C[0] = sub_s(mul_s(A[1], B[2]), mul_s(A[2], B[1]));
    C[1] = sub_s(mul_s(A[2], B[0]), mul_s(A[0], B[2]));
    C[2] = sub_s(mul_s(A[0], B[1]), mul_s(A[1], B[0]));
    normalize(C, len(C));
    B[0] = sub_s(mul_s(C[1], A[2]), mul_s(C[2], A[1]));
    B[1] = sub_s(mul_s(C[2], A[0]), mul_s(C[0], A[2]));
    B[2] = sub_s(mul_s(C[0], A[1]), mul_s(C[1], A[0]));
    normalize(B, len(B));
    for (uint32_t i = 0; i < 4; ++i)
    {
        uint64_t xy;
        std::memcpy(&xy, r[i], 8);
        uint32_t z;
        std::memcpy(&z, &r[i][2], 4);
        g.stu64(out + i * 0x10, xy);
        g.st32(out + i * 0x10 + 8, z);
    }
    g.st32(out + 0xC, (g.ld32(out + 0xC) | 3u) & 0xFFFDFFFFu);
    ctx->f[0] = B[0];
    ret(ctx, out);
}
