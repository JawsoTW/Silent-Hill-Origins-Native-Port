// 0x221BD8 JpegIdct2x2_221BD8(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_2x2 (jidctred.c):
// a 2x2 output from the 8x8 dequantized coefficients (shorts) times the component's multiplier table (ints, at
// compptr +0x50). Pass 1 handles the columns 0, 1, 3, 5, 7 into a 2x8 int workspace on the stack (a column with no
// odd terms gives its DC << 2 twice); pass 2 the two rows, each into two output bytes through the range-limit table
// (cinfo +0x144, + 0x80; index & 0x3FF). The fixed-point constants: -5906 (FIX_0_720959822), 6967 (0.850430095),
// -10426 (1.272758580), 29692 (3.624509785); CONST_BITS 13, PASS1_BITS 2. Pass 1 multiplies through 0x1F9390
// __muldi3 for two of the terms and with shift-and-add sequences for the other two, as the game's compiler did.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x221BD8, JpegIdct2x2_221BD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xF0);
    static const uint32_t kSave[9] = {0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    uint32_t quant = g.ld32(reg(ctx, 5) + 0x50u);
    uint64_t coef = reg64(ctx, 6);
    g.st32(sp + 0x40u, reg(ctx, 7));
    g.st32(sp + 0x44u, reg(ctx, 8));
    setReg(ctx, 30, rangeLimit);
    setReg(ctx, 2, rangeLimit - 0x80u);
    auto set = [&](int n, uint64_t v) { setReg64(ctx, n, v); };
    auto mult = [&](uint32_t x, uint32_t y) { // mult: the 64-bit product in hi:lo, its low word sign-extended
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return p;
    };
    auto s16 = [](uint32_t v) { return sext(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v)))); };
    auto descale = [](uint64_t v, int shift) { // (x << (32 - shift)) >> 32: bits shift .. shift + 31, signed
        return sext(static_cast<uint32_t>((v << (32 - shift)) >> 32));
    };

    // pass 1: the columns
    uint32_t ws = sp;
    set(17, ws);
    set(19, quant);
    set(16 + 2, coef);
    for (int32_t ctr = 8; ctr > 0; --ctr)
    {
        set(22, static_cast<uint32_t>(ctr));
        const uint32_t in = static_cast<uint32_t>(coef);
        if (ctr == 6 || ctr == 4 || ctr == 2) // columns 2, 4, 6 are not needed
        {
            set(2, ctr == 6 ? 4u : 2u);
        }
        else
        {
            const uint32_t in1 = g.ld16(in + 0x10u), in3 = g.ld16(in + 0x30u), in5 = g.ld16(in + 0x50u),
                           in7 = g.ld16(in + 0x70u);
            set(2, s16(in1));
            set(23, in1);
            set(21, in3);
            set(16, in5);
            set(4, in7);
            if (in1 == 0 && in3 == 0 && in5 == 0 && in7 == 0)
            {
                // no odd terms: the DC alone
                set(3, sext(g.ld32(quant)));
                const uint32_t dc = static_cast<uint32_t>(mult(s16(g.ld16(in)), g.ld32(quant))) << 2;
                set(2, sext(dc));
                g.st32(ws + 0x20u, dc);
                g.st32(ws + 0x00u, dc);
            }
            else
            {
                set(6, sext(g.ld32(quant)));
                const uint64_t z0 = sext(static_cast<uint32_t>(mult(s16(g.ld16(in)), g.ld32(quant))));
                const uint64_t z7 = sext(static_cast<uint32_t>(mult(s16(in7), g.ld32(quant + 0xE0u))));
                set(3, sext(g.ld32(quant + 0xE0u)));
                const uint64_t tmp10 = z0 << 15;
                set(7, z0);
                set(20, tmp10);
                set(2, z0);
                set(4, z7);
                set(5, sext(static_cast<uint32_t>(-0x1712)));
                call(rdram, ctx, runtime, 0x1F9390u, {});
                uint64_t tmp0 = reg64(ctx, 2); // z7 * -5906
                set(3, sext(g.ld32(quant + 0xA0u)));
                const uint64_t z5 = sext(static_cast<uint32_t>(mult(s16(in5), g.ld32(quant + 0xA0u))));
                set(7, sext(g.ld32(quant + 0x60u)));
                const uint64_t z3 = sext(static_cast<uint32_t>(mult(s16(in3), g.ld32(quant + 0x60u))));
                set(7, z5);
                set(6, (z5 * 27u) << 7);
                set(3, z5 * 6967u);
                tmp0 += z5 * 6967u;
                set(16, tmp0);
                set(4, z3);
                set(5, sext(static_cast<uint32_t>(-0x28BA)));
                call(rdram, ctx, runtime, 0x1F9390u, {});
                tmp0 += reg64(ctx, 2); // z3 * -10426
                set(4, sext(g.ld32(quant + 0x20u)));
                const uint64_t z1 = sext(static_cast<uint32_t>(mult(s16(in1), g.ld32(quant + 0x20u))));
                set(7, z1);
                set(2, z1 * 29692u);
                tmp0 += z1 * 29692u;
                set(16, tmp0);
                const uint64_t out0 = descale(tmp10 + tmp0 + 0x1000u, 13);
                const uint64_t out1 = descale(tmp10 - tmp0 + 0x1000u, 13);
                set(2, out0);
                set(3, out1);
                g.st32(ws + 0x00u, static_cast<uint32_t>(out0));
                g.st32(ws + 0x20u, static_cast<uint32_t>(out1));
            }
        }
        coef = sext(static_cast<uint32_t>(coef) + 2u);
        set(18, coef);
        quant += 4u;
        set(19, quant);
        ws += 4u;
        set(17, ws);
    }
    set(22, 0);

    // pass 2: the two rows
    uint32_t rowPtr = g.ld32(sp + 0x40u);
    ws = sp;
    set(12, rowPtr);
    set(17, ws);
    set(19, sext(static_cast<uint32_t>(-0x1712)));
    set(18, 0x1B37);
    set(15, sext(static_cast<uint32_t>(-0x28BA)));
    set(14, 0x73FC);
    set(13, 0x80000);
    for (int32_t row = 1; row >= 0; --row)
    {
        set(22, sext(static_cast<uint32_t>(row)));
        const uint32_t out = g.ld32(rowPtr) + g.ld32(sp + 0x44u);
        set(3, sext(g.ld32(sp + 0x44u)));
        set(11, out);
        const uint32_t w1 = g.ld32(ws + 4u), w3 = g.ld32(ws + 0xCu), w5 = g.ld32(ws + 0x14u), w7 = g.ld32(ws + 0x1Cu);
        set(9, sext(w1));
        set(6, sext(w3));
        set(4, sext(w5));
        set(2, sext(w7));
        const int64_t p7 = mult(w7, 0xFFFFE8EEu); // * -5906 (done before the zero test)
        if (w1 == 0 && w3 == 0 && w5 == 0 && w7 == 0)
        {
            const uint64_t i = (static_cast<uint32_t>(descale(sext(g.ld32(ws)) + 0x10u, 5)) & 0x3FFu) + rangeLimit;
            set(2, sext(static_cast<uint32_t>(i)));
            const uint8_t v = g.ld8(static_cast<uint32_t>(i));
            set(3, v);
            g.st8(out + 1u, v);
            g.st8(out + 0u, v);
        }
        else
        {
            set(5, static_cast<uint32_t>(p7) & 0xFFFFFFFFull);
            const int64_t p5 = mult(w5, 0x1B37u);
            set(10, static_cast<uint64_t>(p5));
            const int64_t p3 = mult(w3, 0xFFFFD746u); // * -10426
            const uint64_t tmp10 = sext(g.ld32(ws)) << 15;
            set(20, tmp10);
            set(8, static_cast<uint64_t>(p3));
            const int64_t p1 = mult(w1, 0x73FCu);
            set(9, static_cast<uint64_t>(p1));
            const uint64_t tmp0 = static_cast<uint64_t>(p7) + static_cast<uint64_t>(p5) + static_cast<uint64_t>(p3) +
                                  static_cast<uint64_t>(p1);
            set(16, tmp0);
            set(3, static_cast<uint64_t>(p7) + static_cast<uint64_t>(p5) + static_cast<uint64_t>(p3));
            const uint32_t i0 = (static_cast<uint32_t>(descale(tmp10 + tmp0 + 0x80000u, 20)) & 0x3FFu) + rangeLimit;
            const uint32_t i1 = (static_cast<uint32_t>(descale(tmp10 - tmp0 + 0x80000u, 20)) & 0x3FFu) + rangeLimit;
            set(4, sext(i1));
            const uint8_t v0 = g.ld8(i0);
            set(3, v0);
            g.st8(out + 0u, v0);
            const uint8_t v1 = g.ld8(i1);
            set(2, v1);
            g.st8(out + 1u, v1);
        }
        ws += 0x20u;
        set(17, ws);
        rowPtr += 4u;
        set(12, rowPtr);
    }
    set(22, sext(0xFFFFFFFFu));
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x50)));
    ctx->pc = reg(ctx, 31);
}
