// 0x221638 JpegIdct4x4_221638(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_4x4 (jidctred.c):
// a 4x4 output from the 8x8 dequantized coefficients (shorts) times the component's multiplier table (ints, at
// compptr +0x50). Pass 1 handles the columns 0-3 and 5-7 (column 4 is not needed) into a 4x8 int workspace on the
// stack (a column with no AC terms besides row 4 gives its DC << 2 four times); pass 2 the four rows, each into four
// output bytes through the range-limit table (cinfo +0x144, + 0x80; index & 0x3FF). Constants (CONST_BITS 13):
// 15137 (FIX_1_847759065), -6270 (-FIX_0_765366865); the odd part -1730, 11893, -17799, 8697 (tmp0) and -4176, -4926,
// 7373, 20995 (tmp2). The game's compiler multiplies some terms through 0x1F9390 __muldi3 and the rest with
// shift-and-add sequences (pass 2 also with mult and the hi:lo pair); the registers they leave are kept here.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x221638, JpegIdct4x4_221638, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x150);
    static const uint32_t kSave[9] = {0x140, 0x130, 0x120, 0x110, 0x100, 0xF0, 0xE0, 0xD0, 0xC0}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0xB0), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    auto set = [&](int n, uint64_t v) { setReg64(ctx, n, v); };
    auto mult = [&](uint32_t x, uint32_t y) { // mult: the 64-bit product in hi:lo, its low word sign-extended
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return p;
    };
    auto low = [](int64_t p) { return sext(static_cast<uint32_t>(p)); }; // what mult leaves in its rd
    auto s16 = [](uint32_t v) { return sext(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v)))); };
    auto descale = [](uint64_t v, int shift) { // (x << (32 - shift)) >> 32: bits shift .. shift + 31, signed
        return sext(static_cast<uint32_t>((v << (32 - shift)) >> 32));
    };
    auto muldi3 = [&](uint64_t a, int32_t b) { // a0 * a1 through the game's __muldi3
        set(4, a);
        set(5, sext(static_cast<uint32_t>(b)));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return reg64(ctx, 2);
    };

    set(21, sp);
    uint64_t coef = reg64(ctx, 6);
    set(23, coef);
    g.st32(sp + 0x80u, reg(ctx, 7));
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    uint32_t quant = g.ld32(reg(ctx, 5) + 0x50u);
    set(30, sext(quant));
    g.st32(sp + 0x98u, rangeLimit);
    g.st32(sp + 0x84u, reg(ctx, 8));
    g.st32(sp + 0x9Cu, 8u);

    // pass 1: the columns
    uint32_t ws = sp;
    for (;;)
    {
        const uint32_t ctr = g.ld32(sp + 0x9Cu);
        set(3, sext(ctr));
        set(2, 4);
        if (ctr != 4u) // column 4 is not needed
        {
            const uint32_t in = static_cast<uint32_t>(coef);
            const uint32_t in1 = g.ld16(in + 0x10u);
            g.st16(sp + 0xA0u, static_cast<uint16_t>(in1));
            const uint32_t in6 = g.ld16(in + 0x60u), in2 = g.ld16(in + 0x20u), in3 = g.ld16(in + 0x30u),
                           in5 = g.ld16(in + 0x50u), in7 = g.ld16(in + 0x70u);
            set(4, in6);
            set(3, in2);
            set(22, in3);
            set(19, in5);
            set(18, in7);
            set(2, s16(in2));
            if (in1 == 0 && in2 == 0 && in3 == 0 && in5 == 0 && in6 == 0 && in7 == 0)
            {
                // no AC terms that matter: the DC alone
                set(3, sext(g.ld32(quant)));
                const uint32_t dc = static_cast<uint32_t>(mult(s16(g.ld16(in)), g.ld32(quant))) << 2;
                set(2, sext(dc));
                g.st32(ws + 0x60u, dc);
                g.st32(ws + 0x00u, dc);
                g.st32(ws + 0x20u, dc);
                g.st32(ws + 0x40u, dc);
            }
            else
            {
                // even part
                set(7, sext(g.ld32(quant + 0xC0u)));
                const uint64_t z2 = low(mult(s16(in2), g.ld32(quant + 0x40u)));
                set(2, z2);
                set(3, sext(g.ld32(quant)));
                const uint64_t z3 = low(mult(s16(in6), g.ld32(quant + 0xC0u)));
                const uint64_t z0 = low(mult(s16(g.ld16(in)), g.ld32(quant)));
                set(6, z0);
                set(17, z2);
                set(16, z2 * 15137u);
                set(20, z0 << 14);
                uint64_t tmp2 = z2 * 15137u + muldi3(z3, -0x187E); // z3 * -6270
                uint64_t tmp0 = z0 << 14;

                // odd part
                const uint32_t in1Copy = g.ld16(sp + 0xA0u);
                set(7, in1Copy);
                set(14, sext(g.ld32(quant + 0xA0u)));
                set(6, sext(g.ld32(quant + 0xE0u)));
                set(13, sext(g.ld32(quant + 0x60u)));
                set(15, sext(g.ld32(quant + 0x20u)));
                const uint64_t z7 = low(mult(s16(in7), g.ld32(quant + 0xE0u)));
                const uint64_t z5 = low(mult(s16(in5), g.ld32(quant + 0xA0u)));
                const uint64_t z3o = low(mult(s16(in3), g.ld32(quant + 0x60u)));
                const uint64_t z1 = low(mult(s16(in1Copy), g.ld32(quant + 0x20u)));
                set(12, z1);
                set(16, tmp2);
                const uint64_t tmp12 = tmp0 - tmp2, tmp10 = tmp0 + tmp2;
                set(2, tmp12);
                set(22, z7);
                set(20, tmp10);
                set(17, z5);
                set(19, z3o);
                set(3, z3o);
                st<uint64_t>(rdram, sp + 0x88u, tmp10);
                set(18, z1);
                st<uint64_t>(rdram, sp + 0x90u, tmp12);
                const uint64_t r1 = muldi3(z7, -0x6C2); // z7 * -1730
                set(6, z5 * 991u);
                set(3, z5 * 11893u);
                set(16, r1 + z5 * 11893u);
                const uint64_t r2 = muldi3(z3o, -0x4587); // z3 * -17799
                set(16, r1 + z5 * 11893u + r2);
                set(3, z1 * 8697u);
                tmp0 = r1 + z5 * 11893u + r2 + z1 * 8697u;
                set(20, tmp0);
                const uint64_t r3 = muldi3(z7, -0x1050); // z7 * -4176
                set(16, r3);
                const uint64_t r4 = muldi3(z5, -0x133E); // z5 * -4926
                tmp2 = r3 + r4 + z3o * 7373u + z1 * 20995u;
                set(16, tmp2);
                set(4, z1 * 20995u);
                set(7, tmp12);
                const uint64_t out0 = descale(tmp10 + tmp2 + 0x800u, 12), out3 = descale(tmp10 - tmp2 + 0x800u, 12);
                const uint64_t out1 = descale(tmp12 + tmp0 + 0x800u, 12), out2 = descale(tmp12 - tmp0 + 0x800u, 12);
                set(2, out0);
                set(3, out3);
                set(5, out1);
                set(6, out2);
                g.st32(ws + 0x00u, static_cast<uint32_t>(out0));
                g.st32(ws + 0x60u, static_cast<uint32_t>(out3));
                g.st32(ws + 0x20u, static_cast<uint32_t>(out1));
                g.st32(ws + 0x40u, static_cast<uint32_t>(out2));
            }
            set(3, sext(g.ld32(sp + 0x9Cu)));
        }
        coef = sext(static_cast<uint32_t>(coef) + 2u);
        set(23, coef);
        quant += 4u;
        set(30, sext(quant));
        ws += 4u;
        set(21, ws);
        const uint32_t next = ctr - 1u;
        set(3, sext(next));
        g.st32(sp + 0x9Cu, next);
        if (static_cast<int32_t>(next) <= 0)
            break;
    }

    // pass 2: the four rows
    set(4, 3);
    uint32_t rowPtr = g.ld32(sp + 0x80u);
    set(30, sext(rowPtr));
    g.st32(sp + 0x9Cu, 3u);
    ws = sp;
    set(21, ws);
    for (;;)
    {
        const uint32_t out = g.ld32(rowPtr) + g.ld32(sp + 0x84u);
        set(2, sext(g.ld32(rowPtr)));
        set(6, sext(g.ld32(sp + 0x84u)));
        set(23, sext(out));
        const uint32_t w1 = g.ld32(ws + 4u), w2 = g.ld32(ws + 8u), w3 = g.ld32(ws + 0xCu), w5 = g.ld32(ws + 0x14u),
                       w6 = g.ld32(ws + 0x18u), w7 = g.ld32(ws + 0x1Cu);
        set(3, 0x3B21);
        set(4, sext(w2));
        set(5, sext(w6));
        set(2, sext(static_cast<uint32_t>(-0x187E)));
        if (w1 == 0 && w2 == 0 && w3 == 0 && w5 == 0 && w6 == 0 && w7 == 0)
        {
            set(7, sext(rangeLimit));
            ws += 0x20u;
            set(21, ws);
            const uint32_t i = (static_cast<uint32_t>(descale(sext(g.ld32(ws - 0x20u)) + 0x10u, 5)) & 0x3FFu) +
                               g.ld32(sp + 0x98u);
            set(2, sext(i));
            const uint8_t v = g.ld8(i);
            set(3, v);
            g.st8(out + 3u, v);
            g.st8(out + 0u, v);
            g.st8(out + 1u, v);
            g.st8(out + 2u, v);
        }
        else
        {
            // even part, through the hi:lo pairs
            const uint64_t e2 = static_cast<uint64_t>(mult(w2, 0x3B21u)); // w2 * 15137
            set(22, sext(w7));
            set(17, sext(w5));
            set(6, e2 & 0xFFFFFFFFull);
            const uint64_t e6 = static_cast<uint64_t>(mult(w6, static_cast<uint32_t>(-0x187E))); // w6 * -6270
            set(3, e2);
            set(5, sext(static_cast<uint32_t>(-0x6C2)));
            set(4, e6 & 0xFFFFFFFFull);
            set(2, e6);
            const uint64_t tmp2 = e2 + e6;
            set(16, tmp2);
            const uint64_t base = sext(g.ld32(ws)) << 14;
            const uint64_t tmp12 = base - tmp2, tmp10 = base + tmp2;
            set(6, tmp12);
            set(20, tmp10);
            st<uint64_t>(rdram, sp + 0x90u, tmp12);
            st<uint64_t>(rdram, sp + 0x88u, tmp10);
            const uint64_t z7 = sext(w7), z5 = sext(w5), z3 = sext(w3), z1 = sext(w1);
            const uint64_t r1 = muldi3(z7, -0x6C2); // w7 * -1730
            set(6, z5 * 991u);
            set(19, z3);
            set(18, z1);
            ws += 0x20u;
            set(21, ws);
            set(3, z5 * 11893u);
            set(16, r1 + z5 * 11893u);
            const uint64_t r2 = muldi3(z3, -0x4587); // w3 * -17799
            set(16, r1 + z5 * 11893u + r2);
            set(3, z1 * 8697u);
            const uint64_t tmp0 = r1 + z5 * 11893u + r2 + z1 * 8697u;
            set(20, tmp0);
            const uint64_t r3 = muldi3(z7, -0x1050); // w7 * -4176
            set(16, r3);
            const uint64_t r4 = muldi3(z5, -0x133E); // w5 * -4926
            const uint64_t tmp2o = r3 + r4 + z3 * 7373u + z1 * 20995u;
            set(16, tmp2o);
            const uint32_t table = g.ld32(sp + 0x98u);
            set(7, sext(table));
            auto pick = [&](uint64_t v) { return (static_cast<uint32_t>(descale(v + 0x40000u, 19)) & 0x3FFu) + table; };
            const uint32_t i0 = pick(tmp10 + tmp2o), i3 = pick(tmp10 - tmp2o);
            const uint32_t i1 = pick(tmp12 + tmp0), i2 = pick(tmp12 - tmp0);
            g.st8(out + 0u, g.ld8(i0));
            const uint8_t b3 = g.ld8(i3);
            g.st8(out + 3u, b3);
            set(4, b3);
            const uint8_t b1 = g.ld8(i1);
            g.st8(out + 1u, b1);
            set(2, b1);
            const uint8_t b2 = g.ld8(i2);
            g.st8(out + 2u, b2);
            set(3, b2);
            set(6, sext(i1));
            set(5, sext(i2));
        }
        const uint32_t next = g.ld32(sp + 0x9Cu) - 1u;
        rowPtr += 4u;
        set(30, sext(rowPtr));
        set(3, sext(next));
        g.st32(sp + 0x9Cu, next);
        if (static_cast<int32_t>(next) < 0)
            break;
    }
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0xB0)));
    ctx->pc = reg(ctx, 31);
}
