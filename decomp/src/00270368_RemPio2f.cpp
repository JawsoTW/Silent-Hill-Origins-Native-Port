// 0x270368 RemPio2f(x f12, y) (C library, fdlibm __ieee754_rem_pio2f): x - n * pi/2 as y[0] + y[1], returns n.
// |x| <= pi/4: y = {x, 0}, 0. Up to 3pi/4: one step of pi/2 (pio2_1 + pio2_1t, or pio2_2 + pio2_2t when x is close
// to pi/2), +-1. Up to 2^7 * pi/2: n = (int)(|x| * 2/pi + 0.5) and up to three Cody-Waite steps (pio2_1 / 2 / 3 with
// their tails), stopping early when n < 32 and the top of |x| is not npio2_hw[n - 1] (0x6AC808) or when the
// exponent drop allows; negative x negates y and n. Inf / NaN: y = {x - x, x - x}, 0. Larger: |x| split into three
// 8-bit-scaled floats on the stack, trailing zeros dropped, and 0x271968 (__kernel_rem_pio2f, prec 2, ipio2 at
// 0x6AC4F0) does the rest.
// PS2RECOMP-QUIRK: float adds / subtracts / multiplies and cvt.w.s / cvt.s.w (PS2 rules), f0-f6 as in the game.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x270368, RemPio2f, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // tx[3] at +0
    const uint32_t y = arg(ctx, 0);
    const uint32_t hx = std::bit_cast<uint32_t>(ctx->f[12]), ix = hx & 0x7FFFFFFFu;
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sd into its frame) and epilogue loads: callees can see them
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x20, 17}, {0x40, 31}, {0x30, 18}, {0x10, 16}};
    for (const auto &r : kSaved)
    {
        uint64_t v;
        std::memcpy(&v, &ctx->r[r.n], 8);
        g.st64(stackFrame.at(r.offset), v);
    }
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
        {
            const uint64_t v = g.ld64(stackFrame.at(r.offset));
            std::memcpy(&ctx->r[r.n], &v, 8);
        }
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &x = ctx->f[12];
    constexpr uint32_t kPio2_1 = 0x3FC90F80u, kPio2_1t = 0x37354443u, kPio2_2 = 0x37354400u, kPio2_2t = 0x2E85A308u;
    constexpr uint32_t kPio2_3 = 0x2E85A300u, kPio2_3t = 0x248D3132u, kInvPio2 = 0x3F22F984u;
    setReg(ctx, 16, ix);
    setReg(ctx, 17, y);
    setReg(ctx, 18, hx);
    const bool negative = static_cast<int32_t>(hx) < 0;

    if (ix <= 0x3F490FD8u)
    {
        stf(y, x);
        g.st32(y + 4u, 0);
        return finish(0);
    }
    if (ix <= 0x4016CBE3u)
    {
        const bool closeToPio2 = (ix & 0xFFFFFFF0u) == 0x3FC90FD0u;
        f0 = fbits(kPio2_1);
        if (static_cast<int32_t>(hx) > 0)
        {
            x = sub_s(x, f0);
            if (!closeToPio2)
            {
                f2 = fbits(kPio2_1t);
                f1 = sub_s(x, f2);
            }
            else
            {
                f0 = fbits(kPio2_2);
                f2 = fbits(kPio2_2t);
                x = sub_s(x, f0);
                f1 = sub_s(x, f2);
            }
            f0 = sub_s(x, f1);
            stf(y, f1);
            f0 = sub_s(f0, f2);
            stf(y + 4u, f0);
            return finish(1);
        }
        x = add_s(x, f0);
        if (!closeToPio2)
        {
            f2 = fbits(kPio2_1t);
            f1 = add_s(x, f2);
        }
        else
        {
            f0 = fbits(kPio2_2);
            f2 = fbits(kPio2_2t);
            x = add_s(x, f0);
            f1 = add_s(x, f2);
        }
        f0 = sub_s(x, f1);
        stf(y, f1);
        f0 = add_s(f0, f2);
        stf(y + 4u, f0);
        return finish(0xFFFFFFFFu);
    }

    uint32_t n;
    if (ix <= 0x43490F80u)
    {
        call(rdram, ctx, runtime, 0x26C488u, {}); // fabsf(x)
        f1 = fbits(kInvPio2);
        f5 = f0; // t
        f2 = 0.5f;
        f1 = mul_s(f5, f1);
        f0 = fbits(kPio2_1);
        f3 = fbits(kPio2_1t);
        f1 = add_s(f1, f2);
        const int32_t in = cvtws(f1);
        f2 = std::bit_cast<float>(in);
        n = static_cast<uint32_t>(in);
        f6 = cvtsw(in); // fn
        f0 = mul_s(f6, f0);
        f3 = mul_s(f6, f3); // w
        f4 = sub_s(f5, f0); // r
        f0 = sub_s(f4, f3);
        bool done = false;
        if (in < 32 && (ix & 0xFFFFFF00u) != g.ld32(0x6AC808u + (n - 1u) * 4u))
        {
            stf(y, f0);
            f1 = ldf(y);
            done = true;
        }
        if (!done)
        {
            const uint32_t j = ix >> 23;
            stf(y, f0);
            if (static_cast<int32_t>(j - ((g.ld32(y) >> 23) & 0xFFu)) < 9)
                f1 = ldf(y);
            else
            {
                f0 = fbits(kPio2_2);
                f5 = f4;
                f1 = fbits(kPio2_2t);
                f3 = mul_s(f6, f0);
                f1 = mul_s(f6, f1);
                f4 = sub_s(f4, f3);
                f0 = sub_s(f5, f4);
                f0 = sub_s(f0, f3);
                f3 = sub_s(f1, f0);
                f2 = sub_s(f4, f3);
                stf(y, f2);
                if (static_cast<int32_t>(j - ((g.ld32(y) >> 23) & 0xFFu)) < 25)
                    f1 = ldf(y);
                else
                {
                    f0 = fbits(kPio2_3);
                    f5 = f4;
                    f2 = fbits(kPio2_3t);
                    f3 = mul_s(f6, f0);
                    f2 = mul_s(f6, f2);
                    f4 = sub_s(f4, f3);
                    f0 = sub_s(f5, f4);
                    f0 = sub_s(f0, f3);
                    f3 = sub_s(f2, f0);
                    f1 = sub_s(f4, f3);
                    stf(y, f1);
                    f1 = ldf(y);
                }
            }
        }
        f0 = sub_s(f4, f1);
        f0 = sub_s(f0, f3);
        stf(y + 4u, f0);
        if (!negative)
            return finish(n);
        f1 = neg_s(f1);
        f0 = neg_s(f0);
        stf(y, f1);
        stf(y + 4u, f0);
        return finish(0u - n);
    }
    if (ix > 0x7F7FFFFFu)
    {
        f0 = sub_s(x, x);
        stf(y, f0);
        stf(y + 4u, f0);
        return finish(0);
    }

    // large: three 8-bit-scaled pieces of |x| scaled down by 2^e0
    const uint32_t e0 = (ix >> 23) - 0x86u;
    const uint32_t scaled = ix - (e0 << 23);
    setReg(ctx, 16, scaled);
    const uint32_t tx = stackFrame.at(0);
    x = std::bit_cast<float>(scaled);
    f2 = 256.0f;
    for (uint32_t i = 0; i < 2u; ++i)
    {
        f0 = cvtsw(cvtws(x));
        f1 = sub_s(x, f0);
        stf(tx + i * 4u, f0);
        x = mul_s(f1, f2);
    }
    f1 = 0.0f;
    stf(tx + 8u, x);
    uint32_t nx = 3;
    if (eq_s(x, f1))
    {
        nx = 2;
        while (eq_s(ldf(tx + (nx - 1u) * 4u), f1))
            --nx;
    }
    n = call(rdram, ctx, runtime, 0x271968u, {tx, y, e0, nx, 2, 0x6AC4F0u});
    if (!negative)
        return finish(n);
    f1 = neg_s(ldf(y));
    f0 = neg_s(ldf(y + 4u));
    stf(y, f1);
    stf(y + 4u, f0);
    return finish(0u - n);
}
