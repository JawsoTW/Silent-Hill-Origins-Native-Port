// 0x23B320 TransformPoints23B320(out, in, count, matrix) (VU0: transforms count 3-float points at in into out, 12 bytes each,
// by the matrix (rows in vf1-vf4, lqc2), with its position row). Each point goes into vf5 with w 0 (three
// lwu words through a GPR, qmtc2); the result vf6.xyz = row0 * x + row1 * y + row2 * z + row3 * vf0.w keeps
// vf6's own w. The next point is loaded before each result is stored, so one more point is read than written
// (count <= 0 still reads the first). Returns out.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x23B320, TransformPoints23B320, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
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
    // three words into a GPR pair as the game builds it ({x | y << 32, z}), then into vf
    auto load3 = [&](int r, int gpr, uint32_t at)
    {
        const uint64_t q[2] = {static_cast<uint64_t>(g.ld32(at)) | (static_cast<uint64_t>(g.ld32(at + 4u)) << 32), g.ld32(at + 8u)};
        std::memcpy(&ctx->r[gpr], q, 16);
        std::memcpy(&vf[r], q, 16);
    };
    auto transform = [&](int dst, int src) // ACC / dst.xyz from the matrix rows and src's x, y, z
    {
        toAcc(PS2_VMUL(vf[1], splat(src, 0)));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[2], splat(src, 1))));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[3], splat(src, 2))));
        toReg(dst, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[4], splat(0, 3))));
    };
    auto store3 = [&](int gpr, int r, uint32_t at) // qmfc2, then the three low words out
    {
        uint32_t w[4];
        std::memcpy(&ctx->r[gpr], &vf[r], 16);
        std::memcpy(w, &vf[r], 16);
        g.st32(at, w[0]);
        setReg64(ctx, 2, w[1]);
        g.st32(at + 4u, w[1]);
        const uint64_t hi[2] = {static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32), static_cast<uint64_t>(w[2]) | (static_cast<uint64_t>(w[3]) << 32)};
        std::memcpy(&ctx->r[3], hi, 16);
        g.st32(at + 8u, w[2]);
    };
    const uint64_t out64 = reg64(ctx, 4);
    uint32_t out = reg(ctx, 4), in = reg(ctx, 5);
    int64_t count = static_cast<int64_t>(reg64(ctx, 6));
    const uint32_t matrix = reg(ctx, 7);
    setReg64(ctx, 8, out64);
    for (int i = 0; i < 4; ++i)
        lq(1 + i, matrix + 0x10u * i);
    load3(5, 12, in);
    setReg64(ctx, 13, g.ld32(in));
    in += 12u;
    setReg(ctx, 5, in);
    while (count > 0)
    {
        transform(6, 5);
        load3(5, 12, in);
        setReg64(ctx, 13, g.ld32(in));
        --count;
        setReg64(ctx, 6, sext(static_cast<uint32_t>(count)));
        in += 12u;
        setReg(ctx, 5, in);
        store3(25, 6, out);
        out += 12u;
        setReg(ctx, 4, out);
    }
    setReg64(ctx, 2, out64);
    ctx->pc = reg(ctx, 31);
}
