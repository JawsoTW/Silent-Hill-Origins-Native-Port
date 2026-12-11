// 0x267228 BuildHierarchyMatrices(clump, hierarchy): fills the global matrix array (the word at 0x67E6E0+0xC) for
// a hierarchy. With no plugin data (clump + the word at 0x67E6E0+4) every one of the hierarchy's count (its word
// +0) matrices becomes the identity (flags +0xC |= 0x20003). Else, with the data's frame count +4, local matrices +8
// and the source matrices from 0x282F10(hierarchy):
//  flag 2 (+0): out[i] = (source[i] * frame(entry i)) * base, base = the clump frame's matrix copied by 0x24B9F0 and
//               each entry's frame matrix from 0x226528(the word at +0x10 + 0xC + i*0x10);
//  flag 0x4000: out[i] = source[i] * local[i];
//  else:        out[i] = (source[i] * local[i]) * base.
// The products are VU0 macro code (vmulax / vmadday / vmaddz / vmaddw with vf0.w), done here the same way, leaving
// vf1-vf16, ACC and the MAC flags as the original does. Returns the matrix array.
// 0x130-byte frame: base +0 (flag 2) / +0x80 (else), the first product +0x40, ra +0xC0, s5..s0 +0xD0..+0x120.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"

namespace
{
// one VU0 4x4 product as the game writes it: rows a..a+3 times rows b..b+3 into rows out..out+3
void vu0MulMatrix(R5900Context *ctx, int out, int a, int b)
{
    __m128 *const vf = ctx->vu0_vf;
    const auto splat = [&](int r, int lane) {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    for (int i = 0; i < 4; ++i)
    {
        ctx->vu0_acc = PS2_VMUL(vf[b], splat(a + i, 0));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        ctx->vu0_acc = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[b + 1], splat(a + i, 1)));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        if (i < 3)
        {
            vf[out + i] = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[b + 2], splat(a + i, 2)));
            PS2_VU0_SET_MAC(ctx, vf[out + i], 0xFu);
        }
        else
        {
            ctx->vu0_acc = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[b + 2], splat(a + i, 2)));
            PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
            vf[out + 3] = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[b + 3], splat(0, 3)));
            PS2_VU0_SET_MAC(ctx, vf[out + 3], 0xFu);
        }
    }
}
} // namespace

PS2X_DECOMP(0x267228, BuildHierarchyMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto lq = [&](int r, uint32_t a) { // lqc2 (the address's low 4 bits dropped)
        a &= ~0xFu;
        ctx->vu0_vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(a + 12u)), static_cast<int>(g.ld32(a + 8u)),
                                                        static_cast<int>(g.ld32(a + 4u)), static_cast<int>(g.ld32(a))));
    };
    const auto sq = [&](int r, uint32_t a) { // sqc2
        a &= ~0xFu;
        uint32_t w[4];
        std::memcpy(w, &ctx->vu0_vf[r], 16);
        for (uint32_t k = 0; k < 4; ++k)
            g.st32(a + k * 4u, w[k]);
    };
    const auto lqMatrix = [&](int r, uint32_t a) {
        for (int k = 0; k < 4; ++k)
            lq(r + k, a + static_cast<uint32_t>(k) * 0x10u);
    };
    const auto sqMatrix = [&](int r, uint32_t a) {
        for (int k = 0; k < 4; ++k)
            sq(r + k, a + static_cast<uint32_t>(k) * 0x10u);
    };
    const uint64_t clump64 = reg64(ctx, 4), hier64 = reg64(ctx, 5);
    const uint32_t clump = static_cast<uint32_t>(clump64);
    Frame f(ctx, 0x130);
    const uint32_t sp = f.at(0);
    uint64_t s[12]; // s0-s5
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(0x120u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x128u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0xC0u), ra);
    const auto finish = [&](uint64_t out) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, out);
        retVoid(ctx);
    };
    const uint32_t globals = 0x67E6E0u;
    setReg(ctx, 3, globals);
    setReg64(ctx, 4, hier64);
    const uint32_t dataAt = clump + g.ld32(globals + 4u);
    setReg(ctx, 2, dataAt);
    const uint32_t data = g.ld32(dataAt);
    const uint64_t out64 = sx(g.ld32(globals + 0xCu));
    const uint32_t out = static_cast<uint32_t>(out64);
    if (data == 0)
    {
        // no data: identity matrices
        const uint32_t count = g.ld32(static_cast<uint32_t>(hier64));
        setReg(ctx, 4, count);
        setReg(ctx, 6, 0);
        if (count != 0)
        {
            setReg(ctx, 7, 0x20003u);
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[1] = 1.0f;
            ctx->f[0] = 0.0f;
            uint32_t m = out, k = 0;
            do
            {
                g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
                g.stf(m + 0x28u, 1.0f);
                g.stf(m + 0x14u, 1.0f);
                g.stf(m, 1.0f);
                for (const uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
                    g.stf(m + o, 0.0f);
                ++k;
                m += 0x40u;
            } while (k < count);
            setReg(ctx, 6, k);
            setReg(ctx, 3, m);
        }
        return finish(out64);
    }
    int32_t frames = static_cast<int32_t>(g.ld32(data + 4u));
    const uint32_t local = g.ld32(data + 8u);
    call(rdram, ctx, runtime, 0x282F10u);
    const uint32_t source = reg(ctx, 2);
    const uint32_t kind = g.ld32(data);
    setReg(ctx, 3, kind);
    if (kind & 2u)
    {
        // flag 2: (source * entry frame) * base (the local matrices are not used)
        setReg(ctx, 2, kind & 0x4000u);
        const uint32_t entries = g.ld32(data + 0x10u);
        g.st32(sp + 0xCu, 0);
        g.st32(sp + 0x4Cu, 0);
        setReg(ctx, 4, g.ld32(clump + 4u));
        call(rdram, ctx, runtime, 0x226528u);
        setReg(ctx, 5, reg(ctx, 2));
        setReg(ctx, 4, sp);
        call(rdram, ctx, runtime, 0x24B9F0u);
        if (frames > 0)
        {
            uint32_t entry = entries + 0xCu, m = out, src = source;
            do
            {
                setReg(ctx, 4, g.ld32(entry));
                call(rdram, ctx, runtime, 0x226528u);
                lqMatrix(1, src);
                lqMatrix(5, reg(ctx, 2));
                vu0MulMatrix(ctx, 9, 1, 5);
                sqMatrix(9, sp + 0x40u);
                lqMatrix(1, sp + 0x40u);
                lqMatrix(5, sp);
                vu0MulMatrix(ctx, 9, 1, 5);
                sqMatrix(9, m);
                m += 0x40u;
                src += 0x40u;
                entry += 0x10u;
            } while (--frames != 0);
        }
        return finish(out64);
    }
    const int64_t span = static_cast<int64_t>(frames) * 0x40;
    const auto setMult = [&](uint64_t base) {
        ctx->lo = sx(static_cast<uint32_t>(span));
        ctx->hi = sx(static_cast<uint32_t>(static_cast<uint64_t>(span) >> 32));
        setReg(ctx, 1, static_cast<uint32_t>(base) + static_cast<uint32_t>(span));
    };
    if (kind & 0x4000u)
    {
        // source * local
        setReg(ctx, 2, 0x40);
        uint32_t a1 = source, a0 = local, m = out;
        setMult(out);
        const uint32_t end = reg(ctx, 1);
        do
        {
            lqMatrix(1, a1);
            lqMatrix(5, a0);
            vu0MulMatrix(ctx, 9, 1, 5);
            sqMatrix(9, m);
            m += 0x40u;
            a1 += 0x40u;
            a0 += 0x40u;
        } while (end != m);
        setReg(ctx, 3, m);
        setReg(ctx, 5, a1);
        setReg(ctx, 4, a0);
        return finish(out64);
    }
    // (source * local) * base
    g.st32(sp + 0x8Cu, 0);
    setReg(ctx, 4, g.ld32(clump + 4u));
    call(rdram, ctx, runtime, 0x226528u);
    setReg(ctx, 5, reg(ctx, 2));
    setReg(ctx, 4, sp + 0x80u);
    call(rdram, ctx, runtime, 0x24B9F0u);
    setReg(ctx, 3, 0x40);
    uint32_t a1 = source, a0 = local, m = out;
    setMult(out);
    const uint32_t end = reg(ctx, 1);
    lqMatrix(13, sp + 0x80u);
    do
    {
        lqMatrix(1, a1);
        lqMatrix(5, a0);
        vu0MulMatrix(ctx, 9, 1, 5);
        vu0MulMatrix(ctx, 1, 9, 13);
        sqMatrix(1, m);
        m += 0x40u;
        a1 += 0x40u;
        a0 += 0x40u;
    } while (end != m);
    setReg(ctx, 5, a1);
    setReg(ctx, 4, a0);
    finish(out64);
}
