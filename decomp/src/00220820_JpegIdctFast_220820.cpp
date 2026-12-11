// 0x220820 JpegIdctFast_220820(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_ifast
// (jidctfst.c), the fast integer 8x8 inverse DCT. Pass 1 dequantizes each column (coefficient * multiplier, the
// multipliers at compptr +0x50) into an 8x8 int workspace on the stack (a column with only a DC term fills its column
// with that value); pass 2 does the rows into eight output bytes each through the range-limit table (cinfo +0x144,
// + 0x80; index (x >> 5) & 0x3FF). MULTIPLY(v, c) is the full 64-bit product >> 8 with the constants 362
// (FIX_1_414213562), 473 (FIX_1_847759065), -669 (-FIX_2_613125930), 277 (FIX_1_082392200); everything else is
// 32-bit. A leaf: the registers the game leaves are set from the last column / row that reached them.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x220820, JpegIdctFast_220820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1B0);
    static const uint32_t kSave[9] = {0x1A0, 0x190, 0x180, 0x170, 0x160, 0x150, 0x140, 0x130, 0x120}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    const uint32_t sp = frame.at(0);
    auto set = [&](int n, uint32_t v) { setReg64(ctx, n, sext(v)); };
    auto multiply = [&](uint32_t v, int32_t c) { // the 64-bit product in hi:lo
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(v)) * c;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint64_t>(p);
    };
    auto descale8 = [](uint64_t p) { return static_cast<uint32_t>(p >> 8); };
    auto s16 = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v))); };

    uint32_t coef = reg(ctx, 6);
    g.st32(sp + 0x100u, reg(ctx, 7));
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    uint32_t quant = g.ld32(reg(ctx, 5) + 0x50u);
    g.st32(sp + 0x10Cu, rangeLimit);
    g.st32(sp + 0x104u, reg(ctx, 8));
    g.st32(sp + 0x110u, 8u);

    // pass 1: the columns
    uint32_t ws = sp;
    for (;;)
    {
        uint32_t in[8];
        for (int k = 0; k < 8; ++k)
            in[k] = g.ld16(coef + 0x10u * k);
        set(8, in[1]);
        set(4, in[2]);
        set(9, in[3]);
        set(6, in[4]);
        set(10, in[5]);
        set(3, in[6]);
        set(11, in[7]);
        if ((in[1] | in[2] | in[3] | in[4] | in[5] | in[6] | in[7]) == 0)
        {
            // only the DC term
            const uint32_t q0 = g.ld32(quant);
            multiply(s16(in[0]), static_cast<int32_t>(q0));
            const uint32_t dc = static_cast<uint32_t>(ctx->lo);
            set(2, dc);
            set(3, q0);
            for (uint32_t r = 0; r < 8; ++r)
                g.st32(ws + 0x20u * r, dc);
        }
        else
        {
            uint32_t q[8];
            for (int k = 0; k < 8; ++k)
                q[k] = g.ld32(quant + 0x20u * k);
            auto dq = [&](int k) { return s16(in[k]) * q[k]; };
            // even part
            const uint32_t tmp0 = dq(0), tmp1 = dq(2), tmp2 = dq(4), tmp3 = dq(6);
            const uint32_t tmp10 = tmp0 + tmp2, tmp11 = tmp0 - tmp2, tmp13 = tmp1 + tmp3;
            const uint32_t tmp12 = descale8(multiply(tmp1 - tmp3, 362)) - tmp13;
            const uint32_t e0 = tmp10 + tmp13, e3 = tmp10 - tmp13, e1 = tmp11 + tmp12, e2 = tmp11 - tmp12;
            // odd part
            const uint32_t o4 = dq(1), o5 = dq(3), o6 = dq(5), o7 = dq(7);
            const uint32_t z13 = o6 + o5, z10 = o6 - o5, z11 = o4 + o7, z12 = o4 - o7;
            const uint32_t t7 = z11 + z13;
            const uint32_t z5 = descale8(multiply(z10 + z12, 473));
            const uint32_t t12 = descale8(multiply(z10, -669)) + z5;
            const uint32_t t10 = descale8(multiply(z12, 277)) - z5;
            const uint32_t t6 = t12 - t7;
            const uint32_t t11 = descale8(multiply(z11 - z13, 362)); // the last product left in hi:lo
            const uint32_t t5 = t11 - t6, t4 = t10 + t5;
            const uint32_t out[8] = {e0 + t7, e1 + t6, e2 + t5, e3 - t4, e3 + t4, e2 - t5, e1 - t6, e0 - t7};
            for (uint32_t r = 0; r < 8; ++r)
                g.st32(ws + 0x20u * r, out[r]);
            set(2, out[0]);
            set(4, out[2]);
            set(5, out[7]);
            set(6, out[4]);
            set(7, out[6]);
            set(8, out[5]);
            set(9, out[3]);
            set(10, z5);
            set(11, t11);
            set(12, t12);
            set(13, e0);
            set(14, z10);
            set(15, t6);
            set(24, t4);
            set(25, t5);
            set(17, t7);
            set(18, e3);
            set(19, e1);
            set(20, e2);
            set(23, tmp13);
            set(30, z13);
        }
        coef += 2u;
        set(21, coef);
        quant += 4u;
        set(22, quant);
        ws += 4u;
        set(16, ws);
        const uint32_t next = g.ld32(sp + 0x110u) - 1u;
        set(3, next);
        g.st32(sp + 0x110u, next);
        if (static_cast<int32_t>(next) <= 0)
            break;
    }

    // pass 2: the rows
    set(4, 7);
    uint32_t rowPtr = g.ld32(sp + 0x100u);
    g.st32(sp + 0x110u, 7u);
    ws = sp;
    set(16, ws);
    set(22, 0x16A);
    for (;;)
    {
        set(21, rowPtr);
        const uint32_t out = g.ld32(rowPtr) + g.ld32(sp + 0x104u);
        set(6, out);
        uint32_t w[8];
        for (int k = 0; k < 8; ++k)
            w[k] = g.ld32(ws + 4u * k);
        const uint32_t tmp13 = w[2] + w[6];
        set(8, w[2] - w[6]);
        set(23, tmp13);
        if ((w[1] | w[2] | w[3] | w[4] | w[5] | w[6] | w[7]) == 0)
        {
            const uint32_t i = g.ld32(sp + 0x10Cu) + ((static_cast<int32_t>(w[0]) >> 5) & 0x3FFu);
            const uint8_t v = g.ld8(i);
            static const uint32_t kOrder[8] = {7, 0, 1, 2, 3, 4, 5, 6};
            for (uint32_t k : kOrder)
                g.st8(out + k, v);
            set(7, w[1]);
            set(5, w[3]);
            set(11, w[4]);
            set(9, w[5]);
            set(4, w[7]);
            set(2, i);
            set(3, v);
        }
        else
        {
            // even part
            const uint32_t tmp10 = w[0] + w[4], tmp11 = w[0] - w[4];
            const uint64_t p12 = multiply(w[2] - w[6], 362);
            const uint32_t tmp12 = descale8(p12) - tmp13;
            const uint32_t e0 = tmp10 + tmp13, e3 = tmp10 - tmp13, e1 = tmp11 + tmp12, e2 = tmp11 - tmp12;
            // odd part
            const uint32_t z13 = w[5] + w[3], z10 = w[5] - w[3], z11 = w[1] + w[7], z12 = w[1] - w[7];
            g.st32(sp + 0x108u, z12);
            const uint32_t t7 = z11 + z13;
            const uint64_t p5 = multiply(z10 + z12, 473);
            const uint32_t z5 = descale8(p5);
            const uint32_t t12 = descale8(multiply(z10, -669)) + z5;
            const uint32_t t6 = t12 - t7;
            const uint32_t t11 = descale8(multiply(z11 - z13, 362));
            const uint32_t t5 = t11 - t6;
            const uint32_t t10 = descale8(multiply(g.ld32(sp + 0x108u), 277)) - z5; // the last product in hi:lo
            const uint32_t t4 = t10 + t5;
            const uint32_t table = g.ld32(sp + 0x10Cu);
            auto at = [&](uint32_t x) { return table + ((static_cast<int32_t>(x) >> 5) & 0x3FFu); };
            g.st8(out + 0u, g.ld8(at(e0 + t7)));
            g.st8(out + 7u, g.ld8(at(e0 - t7)));
            g.st8(out + 1u, g.ld8(at(e1 + t6)));
            g.st8(out + 6u, g.ld8(at(e1 - t6)));
            g.st8(out + 2u, g.ld8(at(e2 + t5)));
            g.st8(out + 5u, g.ld8(at(e2 - t5)));
            const uint8_t b4 = g.ld8(at(e3 + t4));
            g.st8(out + 4u, b4);
            const uint32_t i3 = at(e3 - t4);
            g.st8(out + 3u, g.ld8(i3));
            set(3, i3);
            set(4, b4);
            set(5, table);
            set(7, z12);
            set(8, descale8(p12));
            setReg64(ctx, 9, p5);
            set(10, z5);
            set(11, t11);
            set(12, t12);
            set(13, e0);
            set(14, z10);
            set(15, t6);
            set(24, t4);
            set(25, t5);
            set(17, t7);
            set(18, e3);
            set(19, e1);
            set(20, e2);
            set(30, z13);
        }
        ws += 0x20u;
        set(16, ws);
        rowPtr += 4u;
        set(21, rowPtr);
        const uint32_t next = g.ld32(sp + 0x110u) - 1u;
        set(2, next);
        g.st32(sp + 0x110u, next);
        if (static_cast<int32_t>(next) < 0)
            break;
    }
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    ctx->pc = reg(ctx, 31);
}
