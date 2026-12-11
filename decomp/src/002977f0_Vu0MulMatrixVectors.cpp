// 0x2977F0 Vu0MulMatrixVectors(out, matrix, in) (VU0): out[i] = matrix * in[i] for 4 vectors (a 4x4 product,
// sceVu0MulMatrix style). The matrix columns go to vf4-vf7 and each vector to vf8 (lqc2, the address's low 4 bits
// dropped). Each result is col0 * x + col1 * y + col2 * z + col3 * w through ACC (vmulax / vmadday / vmaddaz /
// vmaddw, all four lanes) into vf9, then stored (sqc2). a0 / a2 end 0x40 further on, a3 at 0.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the recompiled
// code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2977F0, Vu0MulMatrixVectors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    auto lq = [&](int r, uint32_t at) {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane) {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    uint32_t out = reg(ctx, 4), in = reg(ctx, 6);
    const uint32_t matrix = reg(ctx, 5);
    for (int i = 0; i < 4; ++i)
        lq(4 + i, matrix + 0x10u * i);
    for (int left = 4; left != 0; --left)
    {
        lq(8, in);
        ctx->vu0_acc = PS2_VMUL(vf[4], splat(8, 0));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        ctx->vu0_acc = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[5], splat(8, 1)));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        ctx->vu0_acc = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[6], splat(8, 2)));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        vf[9] = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[7], splat(8, 3)));
        PS2_VU0_SET_MAC(ctx, vf[9], 0xFu);
        uint32_t lanes[4];
        std::memcpy(lanes, &vf[9], 16);
        const uint32_t to = out & ~0xFu;
        for (int k = 0; k < 4; ++k)
            g.st32(to + 4u * k, lanes[k]);
        in += 0x10u;
        out += 0x10u;
    }
    setReg64(ctx, 7, 0);
    setReg64(ctx, 6, sext(in));
    setReg64(ctx, 4, sext(out));
    ctx->pc = reg(ctx, 31);
}
