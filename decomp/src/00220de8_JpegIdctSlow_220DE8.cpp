// 0x220DE8 JpegIdctSlow_220DE8(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_islow
// (jidctint.c), the accurate integer 8x8 inverse DCT, with 64-bit INT32 arithmetic as the game was built. Pass 1
// dequantizes each column (coefficient * multiplier, the multipliers at compptr +0x50, the pointer kept on the stack)
// into an 8x8 int workspace (a column with only a DC term fills its column with DC << 2), DESCALE by 11; pass 2 does
// the rows into eight output bytes each through the range-limit table (cinfo +0x144, + 0x80; index & 0x3FF), DESCALE
// by 18 (a row with only a DC term gives eight copies of (DC + 16) >> 5). Constants (CONST_BITS 13): 4433, 6270,
// -15137 for the even part; 9633, 2446, 16819, 25172, 12299, -7373, -20995, -16069, -3196 for the odd part. The
// game's compiler multiplies the negative ones through 0x1F9390 __muldi3 (which uses only a0/a1 and leaves
// v0/v1/a0-a2), the rest with shift-and-add sequences. The coefficient pointer (t9) is kept on the stack across the
// calls as a whole 128-bit register.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x220DE8, JpegIdctSlow_220DE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x210);
    static const uint32_t kSave[9] = {0x200, 0x1F0, 0x1E0, 0x1D0, 0x1C0, 0x1B0, 0x1A0, 0x190, 0x180}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x170), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    auto set = [&](int n, uint64_t v) { setReg64(ctx, n, v); };
    auto low = [](int64_t p) { return sext(static_cast<uint32_t>(p)); };
    auto mult = [&](uint32_t x, uint32_t y) { // mult rd: the product in hi:lo, its low word sign-extended in rd
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return low(p);
    };
    auto s16 = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v))); };
    auto descale = [](uint64_t v, int shift) { // (x << (32 - shift)) >> 32: bits shift .. shift + 31, signed
        return sext(static_cast<uint32_t>((v << (32 - shift)) >> 32));
    };
    auto muldi3 = [&](uint64_t a, int32_t b) {
        set(4, a);
        set(5, sext(static_cast<uint32_t>(b)));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return reg64(ctx, 2);
    };
    auto ld64 = [&](uint32_t o) { return ld<uint64_t>(rdram, sp + o); };
    auto st64 = [&](uint32_t o, uint64_t v) { st<uint64_t>(rdram, sp + o, v); };

    set(25, reg64(ctx, 6)); // t9: the coefficients
    set(23, sp);
    g.st32(sp + 0x100u, reg(ctx, 7));
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    g.st32(sp + 0x138u, g.ld32(reg(ctx, 5) + 0x50u));
    g.st32(sp + 0x13Cu, rangeLimit);
    g.st32(sp + 0x104u, reg(ctx, 8));
    g.st32(sp + 0x140u, 8u);

    // pass 1: the columns
    uint32_t ws = sp;
    for (;;)
    {
        const uint32_t in = reg(ctx, 25);
        uint32_t c[8];
        for (int k = 0; k < 8; ++k)
            c[k] = g.ld16(in + 0x10u * k);
        g.st16(sp + 0x150u, static_cast<uint16_t>(c[1]));
        const uint32_t quant = g.ld32(sp + 0x138u);
        g.st32(sp + 0x138u, quant + 4u);
        if ((c[1] | c[2] | c[3] | c[4] | c[5] | c[6] | c[7]) == 0)
        {
            // only the DC term
            set(22, c[3]);
            set(17, c[4]);
            set(18, c[5]);
            set(16, c[7]);
            set(5, sext(quant));
            set(3, sext(g.ld32(quant)));
            set(4, sext(quant + 4u));
            set(25, sext(in + 2u));
            const uint32_t dc = static_cast<uint32_t>(mult(s16(c[0]), g.ld32(quant))) << 2;
            set(2, sext(dc));
            for (uint32_t r = 0; r < 8; ++r)
                g.st32(ws + 0x20u * r, dc);
        }
        else
        {
            uint32_t q[8];
            for (int k = 0; k < 8; ++k)
                q[k] = g.ld32(quant + 0x20u * k);
            std::memcpy(&rdram[sp + 0x160u], &ctx->r[25], 16);
            // even part
            const uint64_t z2 = mult(s16(c[2]), q[2]), z3 = mult(s16(c[6]), q[6]);
            const uint64_t z1 = (z2 + z3) * 4433u;
            set(30, z1);
            const uint64_t tmp2 = z1 + muldi3(z3, -0x3B21); // z3 * -15137
            const uint64_t tmp3 = z1 + z2 * 6270u;
            const uint64_t d4 = mult(s16(c[4]), q[4]), d0 = mult(s16(c[0]), q[0]);
            const uint64_t tmp0 = (d0 + d4) << 13, tmp1 = (d0 - d4) << 13;
            const uint64_t tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3, tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
            st64(0x108u, tmp10);
            st64(0x110u, tmp11);
            st64(0x118u, tmp12);
            st64(0x120u, tmp13);
            // odd part
            const uint64_t o3 = mult(s16(c[3]), q[3]), o7 = mult(s16(c[7]), q[7]), o5 = mult(s16(c[5]), q[5]),
                           o1 = mult(s16(c[1]), q[1]);
            set(11, o3);
            set(12, d4);
            set(13, o1);
            set(14, sext(q[5]));
            set(15, sext(q[1]));
            set(16, o7);
            const uint64_t z4 = o5 + o1;
            st64(0x128u, z4);
            const uint64_t z5 = (o7 + o3 + z4) * 9633u;
            st64(0x130u, z5);
            const uint64_t t0 = o7 * 2446u, t1 = o5 * 16819u, t2 = o3 * 25172u, t3 = o1 * 12299u;
            set(25, sext(in + 2u));
            std::memcpy(&rdram[sp + 0x160u], &ctx->r[25], 16);
            const uint64_t r1 = muldi3(o7 + o1, -0x1CCD); // z1 * -7373
            set(30, r1);
            const uint64_t r2 = muldi3(o5 + o3, -0x5203); // z2 * -20995
            set(20, r2);
            const uint64_t r3 = muldi3(o7 + o3, -0x3EC5) + z5; // z3 * -16069 + z5
            set(21, r3);
            set(6, z5);
            const uint64_t r4 = muldi3(z4, -0xC7C) + z5; // z4 * -3196 + z5
            st64(0x128u, r4);
            const uint64_t f2 = t2 + r2 + r3, f0 = t0 + r1 + r3, f3 = t3 + r1 + r4, f1 = t1 + r2 + r4;
            const uint64_t out[8] = {descale(tmp10 + f3 + 0x400u, 11), descale(tmp11 + f2 + 0x400u, 11),
                                     descale(tmp12 + f1 + 0x400u, 11), descale(tmp13 + f0 + 0x400u, 11),
                                     descale(tmp13 - f0 + 0x400u, 11), descale(tmp12 - f1 + 0x400u, 11),
                                     descale(tmp11 - f2 + 0x400u, 11), descale(tmp10 - f3 + 0x400u, 11)};
            for (uint32_t r = 0; r < 8; ++r)
                g.st32(ws + 0x20u * r, static_cast<uint32_t>(out[r]));
            set(3, out[1]);
            set(4, out[2]);
            set(5, out[3]);
            set(9, out[4]);
            set(8, out[5]);
            set(7, out[6]);
            set(6, out[7]);
            set(10, tmp13);
            set(17, f1);
            set(18, f2);
            set(19, f3);
            set(22, f0);
        }
        ws += 4u;
        set(23, ws);
        const uint32_t next = g.ld32(sp + 0x140u) - 1u;
        set(2, sext(next));
        g.st32(sp + 0x140u, next);
        if (static_cast<int32_t>(next) <= 0)
            break;
    }

    // pass 2: the rows
    g.st32(sp + 0x140u, 0u);
    ws = sp;
    for (uint32_t row = 0;;)
    {
        const uint32_t out = g.ld32(g.ld32(sp + 0x100u) + 4u * row) + g.ld32(sp + 0x104u);
        set(16, sext(out));
        uint64_t w[8];
        for (int k = 0; k < 8; ++k)
            w[k] = sext(g.ld32(ws + 4u * k));
        if ((w[1] | w[2] | w[3] | w[4] | w[5] | w[6] | w[7]) == 0)
        {
            const uint32_t table = g.ld32(sp + 0x13Cu);
            const uint8_t v = g.ld8((static_cast<uint32_t>(descale(w[0] + 0x10u, 5)) & 0x3FFu) + table);
            static const uint32_t kOrder[8] = {7, 0, 1, 2, 3, 4, 5, 6};
            for (uint32_t k : kOrder)
                g.st8(out + k, v);
            set(3, v);
            set(4, 0);
            set(5, sext(g.ld32(sp + 0x100u)));
            set(10, sext(table));
        }
        else
        {
            set(20, w[2]);
            // even part
            const uint64_t z1 = (w[2] + w[6]) * 4433u;
            set(30, z1);
            const uint64_t tmp2 = z1 + muldi3(w[6], -0x3B21); // w6 * -15137
            const uint64_t tmp3 = z1 + w[2] * 6270u;
            const uint64_t tmp0 = (w[0] + w[4]) << 13, tmp1 = (w[0] - w[4]) << 13;
            const uint64_t tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3, tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
            st64(0x118u, tmp12);
            st64(0x120u, tmp13);
            st64(0x108u, tmp10);
            st64(0x110u, tmp11);
            // odd part
            const uint64_t z4 = w[5] + w[1];
            st64(0x128u, z4);
            const uint64_t z5 = (w[7] + w[3] + z4) * 9633u;
            st64(0x130u, z5);
            set(7, w[3] * 203u);
            set(8, w[1] * 12300u);
            set(9, w[7] * 1224u);
            const uint64_t t0 = w[7] * 2446u, t1 = w[5] * 16819u, t2 = w[3] * 25172u, t3 = w[1] * 12299u;
            const uint64_t r1 = muldi3(w[7] + w[1], -0x1CCD); // z1 * -7373
            set(30, r1);
            const uint64_t r2 = muldi3(w[5] + w[3], -0x5203); // z2 * -20995
            set(20, r2);
            const uint64_t r3 = muldi3(w[7] + w[3], -0x3EC5) + z5; // z3 * -16069 + z5
            set(21, r3);
            const uint64_t r4 = muldi3(z4, -0xC7C) + z5; // z4 * -3196 + z5
            st64(0x128u, r4);
            const uint64_t f2 = t2 + r2 + r3, f0 = t0 + r1 + r3, f3 = t3 + r1 + r4, f1 = t1 + r2 + r4;
            const uint32_t table = g.ld32(sp + 0x13Cu);
            auto at = [&](uint64_t v) { return table + (static_cast<uint32_t>(descale(v + 0x20000u, 18)) & 0x3FFu); };
            g.st8(out + 0u, g.ld8(at(tmp10 + f3)));
            g.st8(out + 7u, g.ld8(at(tmp10 - f3)));
            g.st8(out + 1u, g.ld8(at(tmp11 + f2)));
            g.st8(out + 6u, g.ld8(at(tmp11 - f2)));
            g.st8(out + 2u, g.ld8(at(tmp12 + f1)));
            g.st8(out + 5u, g.ld8(at(tmp12 - f1)));
            g.st8(out + 3u, g.ld8(at(tmp13 + f0)));
            const uint32_t i4 = at(tmp13 - f0);
            const uint8_t b4 = g.ld8(i4);
            g.st8(out + 4u, b4);
            set(3, b4);
            set(4, sext(i4));
            set(5, sext(table));
            set(10, 0x20000);
            set(17, f1);
            set(18, f2);
            set(19, f3);
            set(22, f0);
        }
        ws += 0x20u;
        set(23, ws);
        row = g.ld32(sp + 0x140u) + 1u;
        set(6, sext(row));
        set(2, static_cast<int32_t>(row) < 8 ? 1 : 0);
        g.st32(sp + 0x140u, row);
        if (static_cast<int32_t>(row) >= 8)
            break;
    }
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x170)));
    ctx->pc = reg(ctx, 31);
}
