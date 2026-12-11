// 0x23B248 MatrixMultiplyKeepW23B248(out, a, b) (a VU0 matrix product, out = a * b, like 0x24B670 without the flags
// word): a's rows in vf1-vf4, b's in vf5-vf8, out's first row in vf13 (lqc2, the address's low 4 bits dropped). Rows
// 0-2 of out (vf9-vf11, xyz) are b0 * a.x + b1 * a.y + b2 * a.z through ACC; the position row (vf12) adds b3 *
// vf0.w. Row 0 keeps out's own w (vmove.w from vf13); the other w lanes keep what vf10-vf12 held. The four rows go
// back to out (sqc2). Nothing is returned (v0 is left alone).
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x23B248, MatrixMultiplyKeepW23B248, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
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
    for (int i = 0; i < 4; ++i)
        lq(5 + i, b + 0x10u * i);
    lq(13, out);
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
        if (i == 1) // vmove.w vf9, vf13 (no flags)
            vf[9] = _mm_blendv_ps(vf[9], vf[13], _mm_castsi128_ps(_mm_set_epi32(-1, 0, 0, 0)));
    }
    for (int i = 0; i < 4; ++i)
    {
        uint32_t w[4];
        std::memcpy(w, &vf[9 + i], 16);
        for (int k = 0; k < 4; ++k)
            g.st32(((out + 0x10u * i) & ~0xFu) + 4u * k, w[k]);
    }
    ctx->pc = reg(ctx, 31);
}
