// 0x24B670 MatrixMultiply24B670(out, a, b) (RenderWare's VU0 matrix product, out = a * b): a's rows in vf1-vf4,
// b's in vf5-vf8 (lqc2, the address's low 4 bits dropped). Each of out's first three rows (vf9-vf11, xyz only) is
// b0 * a.x + b1 * a.y + b2 * a.z, through ACC (vmulax / vmadday / vmaddz); the position row (vf12) adds b3 * vf0.w.
// The w lanes of vf9-vf12 and ACC keep what they held, and go to memory with the rows (sqc2); then out's flags word
// (+0xC) becomes a's flags & b's flags. Returns out.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x24B670, MatrixMultiply24B670, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    const uint64_t out64 = reg64(ctx, 4);
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    auto lq = [&](int r, uint32_t at)
    {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane)
    {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    const __m128 xyz = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
    auto toAcc = [&](__m128 v) { ctx->vu0_acc = _mm_blendv_ps(ctx->vu0_acc, v, xyz); PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xEu); };
    auto toReg = [&](int r, __m128 v) { vf[r] = _mm_blendv_ps(vf[r], v, xyz); PS2_VU0_SET_MAC(ctx, vf[r], 0xEu); };

    for (int i = 0; i < 4; ++i)
        lq(1 + i, a + 0x10u * i);
    const uint32_t flagsA = g.ld32(a + 0xCu);
    for (int i = 0; i < 4; ++i)
        lq(5 + i, b + 0x10u * i);
    const uint32_t flagsB = g.ld32(b + 0xCu);

    for (int i = 0; i < 4; ++i)
    {
        toAcc(PS2_VMUL(vf[5], splat(1 + i, 0)));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[6], splat(1 + i, 1))));
        if (i < 3)
            toReg(9 + i, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[7], splat(1 + i, 2))));
        else
        {
            toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[7], splat(4, 2))));
            toReg(12, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[8], splat(0, 3))));
        }
    }
    for (int i = 0; i < 4; ++i)
    {
        uint32_t w[4];
        std::memcpy(w, &vf[9 + i], 16);
        for (int k = 0; k < 4; ++k)
            g.st32(((out + 0x10u * i) & ~0xFu) + 4u * k, w[k]);
    }
    g.st32(out + 0xCu, flagsA & flagsB);
    setReg64(ctx, 4, flagsA);
    setReg64(ctx, 3, static_cast<uint64_t>(flagsA & flagsB));
    setReg64(ctx, 2, out64);
    ctx->pc = reg(ctx, 31);
}
