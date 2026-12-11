// 0x220310 JpegIdctFloat_220310(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_float
// (jidctflt.c), the 8x8 inverse DCT in floats. Pass 1 dequantizes each column (coefficient as a float * the
// component's float multiplier, at compptr +0x50) into an 8x8 float workspace on the stack (a column with only a DC
// term fills its column with that value); pass 2 does the rows without that shortcut, each output byte being
// range_limit[(__fixsfdi(x) + 4) >> 3 & 0x3FF] (0x329230 __fixsfdi, the table at cinfo +0x144, + 0x80). Constants
// 1.414213562, 1.847759065, -2.613125930, 1.082392200.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x220310, JpegIdctFloat_220310, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1C0);
    static const uint32_t kSave[6] = {0x160, 0x150, 0x140, 0x130, 0x120, 0x110}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x100), reg64(ctx, 31));
    for (int i = 0; i < 9; ++i) // f20-f28
        g.stf(frame.at(0x170u + 8u * i), ctx->f[20 + i]);
    const uint32_t sp = frame.at(0);
    auto set = [&](int n, uint64_t v) { setReg64(ctx, n, v); };
    auto s16 = [](uint32_t v) { return static_cast<int32_t>(static_cast<int16_t>(v)); };
    const float kSqrt2 = fbits(0x3FB504F3u), k1847 = fbits(0x3FEC835Eu), kM2613 = fbits(0xC0273D75u),
                k1082 = fbits(0x3F8A8BD4u);
    float* f = ctx->f;
    f[16] = kSqrt2;
    const uint64_t outBuf = reg64(ctx, 7);
    set(16, outBuf);
    set(21, reg64(ctx, 8));
    set(8, reg64(ctx, 6));
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    set(18, sext(rangeLimit));
    uint32_t quant = g.ld32(reg(ctx, 5) + 0x50u);

    // pass 1: the columns
    uint32_t ws = sp;
    for (int32_t ctr = 8; ctr > 0; --ctr)
    {
        const uint32_t in = reg(ctx, 8);
        uint32_t c[8];
        for (int k = 0; k < 8; ++k)
            c[k] = g.ld16(in + 0x10u * k);
        set(4, c[1]);
        set(9, c[2]);
        set(5, c[3]);
        set(11, c[4]);
        set(6, c[5]);
        set(7, c[7]);
        if ((c[1] | c[2] | c[3] | c[4] | c[5] | c[6] | c[7]) == 0)
        {
            // only the DC term
            f[1] = g.ldf(quant);
            f[0] = mul_s(cvtsw(s16(c[0])), f[1]);
            for (uint32_t r = 0; r < 8; ++r)
                g.stf(ws + 0x20u * r, f[0]);
            set(2, sext(static_cast<uint32_t>(s16(c[0]))));
            set(3, 0);
        }
        else
        {
            auto dq = [&](int k) { return mul_s(cvtsw(s16(c[k])), g.ldf(quant + 0x20u * k)); };
            // even part
            const float e0 = dq(0), e1 = dq(2), e2 = dq(4), e3 = dq(6);
            const float tmp10 = add_s(e0, e2), tmp11 = sub_s(e0, e2), tmp13 = add_s(e1, e3);
            const float tmp12 = sub_s(mul_s(sub_s(e1, e3), kSqrt2), tmp13);
            const float t0 = add_s(tmp10, tmp13), t3 = sub_s(tmp10, tmp13), t1 = add_s(tmp11, tmp12),
                        t2 = sub_s(tmp11, tmp12);
            // odd part
            const float o4 = dq(1), o5 = dq(3), o6 = dq(5), o7 = dq(7);
            const float z13 = add_s(o6, o5), z10 = sub_s(o6, o5), z11 = add_s(o4, o7), z12 = sub_s(o4, o7);
            const float t7 = add_s(z11, z13);
            const float z5 = mul_s(add_s(z10, z12), k1847);
            const float oddTmp10 = sub_s(mul_s(z12, k1082), z5), oddTmp12 = add_s(mul_s(z10, kM2613), z5);
            const float t6 = sub_s(oddTmp12, t7);
            const float oddTmp11 = mul_s(sub_s(z11, z13), kSqrt2);
            const float t5 = sub_s(oddTmp11, t6), t4 = add_s(oddTmp10, t5);
            const float out[8] = {add_s(t0, t7), add_s(t1, t6), add_s(t2, t5), sub_s(t3, t4),
                                  add_s(t3, t4), sub_s(t2, t5), sub_s(t1, t6), sub_s(t0, t7)};
            for (uint32_t r = 0; r < 8; ++r)
                g.stf(ws + 0x20u * r, out[r]);
            f[0] = out[4];
            f[1] = out[2];
            f[2] = out[5];
            f[3] = out[0];
            f[4] = out[3];
            f[5] = out[1];
            f[6] = oddTmp10;
            f[7] = z11;
            f[8] = cvtsw(s16(c[5]));
            f[9] = cvtsw(s16(c[7]));
            f[10] = oddTmp12;
            f[11] = oddTmp11;
            f[12] = z13;
            f[13] = z10;
            f[14] = tmp13;
            f[15] = z12;
            f[20] = t0;
            f[21] = t7;
            f[22] = t6;
            f[23] = t5;
            f[24] = t1;
            f[25] = t2;
            f[26] = t4;
            f[27] = t3;
            set(2, sext(static_cast<uint32_t>(s16(c[4]))));
            set(3, sext(static_cast<uint32_t>(s16(c[0]))));
            for (int k : {1, 3, 5, 7})
                set(4 + (k - 1) / 2, sext(static_cast<uint32_t>(s16(c[k]))));
        }
        set(8, sext(in + 2u));
        quant += 4u;
        set(10, sext(quant));
        set(20, static_cast<uint32_t>(ctr - 1));
        ws += 4u;
        set(17, ws);
    }

    // pass 2: the rows
    f[28] = kSqrt2;
    uint64_t rowPtr = outBuf;
    ws = sp;
    for (int32_t ctr = 6; ctr >= -1; --ctr)
    {
        set(20, sext(static_cast<uint32_t>(ctr)));
        float w[8];
        for (int k = 0; k < 8; ++k)
            w[k] = g.ldf(ws + 4u * k);
        // even part
        const float tmp10 = add_s(w[0], w[4]), tmp11 = sub_s(w[0], w[4]), tmp13 = add_s(w[2], w[6]);
        const float diff = mul_s(sub_s(w[2], w[6]), f[28]);
        const float tmp12 = sub_s(diff, tmp13);
        const float t0 = add_s(tmp10, tmp13), t3 = sub_s(tmp10, tmp13), t1 = add_s(tmp11, tmp12),
                    t2 = sub_s(tmp11, tmp12);
        // odd part
        const float z13 = add_s(w[5], w[3]), z10 = sub_s(w[5], w[3]), z11 = add_s(w[1], w[7]), z12 = sub_s(w[1], w[7]);
        const float t7 = add_s(z11, z13);
        const float z5 = mul_s(add_s(z10, z12), k1847);
        const float mz10 = mul_s(z10, kM2613), mz12 = mul_s(z12, k1082);
        const float oddTmp12 = add_s(mz10, z5), oddTmp10 = sub_s(mz12, z5);
        const float t6 = sub_s(oddTmp12, t7);
        const float zd = sub_s(z11, z13);
        const float oddTmp11 = mul_s(zd, f[28]);
        const float t5 = sub_s(oddTmp11, t6), t4 = add_s(oddTmp10, t5);
        const uint32_t out = g.ld32(static_cast<uint32_t>(rowPtr)) + reg(ctx, 21);
        set(16, sext(out));
        rowPtr = sext(static_cast<uint32_t>(rowPtr) + 4u);
        set(19, rowPtr);
        ws += 0x20u;
        set(17, ws);
        f[0] = mz10;
        f[1] = zd;
        f[2] = diff;
        f[3] = mz12;
        f[4] = w[5];
        f[5] = z5;
        f[6] = oddTmp10;
        f[7] = z11;
        f[8] = w[4];
        f[9] = w[0];
        f[10] = oddTmp12;
        f[11] = oddTmp11;
        f[13] = z10;
        f[14] = tmp13;
        f[15] = z12;
        f[20] = t0;
        f[21] = t7;
        f[22] = t6;
        f[23] = t5;
        f[24] = t1;
        f[25] = t2;
        f[26] = t4;
        f[27] = t3;
        // each byte is stored just before the next value is converted
        const struct { float v; uint32_t at; } bytes[8] = {
            {add_s(t0, t7), 0}, {sub_s(t0, t7), 7}, {add_s(t1, t6), 1}, {sub_s(t1, t6), 6},
            {add_s(t2, t5), 2}, {sub_s(t2, t5), 5}, {add_s(t3, t4), 4}, {sub_s(t3, t4), 3}};
        for (const auto& b : bytes)
        {
            f[12] = b.v;
            call(rdram, ctx, runtime, 0x329230u, {});
            const uint32_t i = rangeLimit + (static_cast<uint32_t>((reg64(ctx, 2) + 4u) >> 3) & 0x3FFu);
            set(2, sext(i));
            const uint8_t v = g.ld8(i);
            set(3, v);
            g.st8(out + b.at, v);
        }
    }
    for (int i = 0; i < 6; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x100)));
    for (int i = 0; i < 9; ++i)
        ctx->f[20 + i] = g.ldf(frame.at(0x170u + 8u * i));
    ctx->pc = reg(ctx, 31);
}
