// 0x271968 KernelRemPio2f(x, y, e0, nx, prec, ipio2) (C library, fdlibm __kernel_rem_pio2f): the large-argument
// part of RemPio2f. x[0..nx-1] are 8-bit pieces of the argument scaled down by 2^e0; ipio2 is the 2/pi integer table
// (0x6AC4F0). jk = init_jk[prec] (0x6AC9F8: 4, 7, 9, 0), jv = (e0 - 3) / 8 (at least 0), q0 = e0 - 8 (jv + 1).
// f[] gets the table entries as floats, q[i] the products; then the "recompute" step splits q[jz] into 8-bit iq[]
// words, scales by 2^q0 (0x272CF8 scalbnf), takes n = z mod 8 (0x26C4A8 floorf), works out ih from the top word
// (or 0.5 when q0 < 0), complements iq[] when ih > 0 (n + 1, z = 1 - z and the 2^q0 carry when ih is 2), takes more
// terms when z is 0 and the low words are 0, drops zero words, scales q[] back, sums with PIo2 (0x6ACA08) into fq[]
// and folds fq[] into y by prec (0: one float, 1 / 2: two, 3: three after two compensated passes; others: none).
// ih != 0 negates y. Returns n & 7.
// The scratch arrays live in the game's stack frame (iq at +0, f at +0x50, fq at +0xA0, q at +0xF0), so reads past
// what was written (fq[1] when jz is 0 at prec 3, iq[-1] when jz is 0, iq[jk - k] below the frame when looking for
// more terms at prec 3) see the same memory the game sees; z is kept in f20 for the same reason.
// PS2RECOMP-QUIRK: float adds / subtracts / multiplies, cvt.w.s / cvt.s.w (PS2 rules), f0 at exit as in the game.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x271968, KernelRemPio2f, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x210);
    constexpr uint32_t kInitJk = 0x6AC9F8u, kPIo2 = 0x6ACA08u;
    constexpr uint32_t kScalbnf = 0x272CF8u, kFloorf = 0x26C4A8u;
    const uint32_t x = arg(ctx, 0), y = arg(ctx, 1);
    const int32_t e0 = static_cast<int32_t>(arg(ctx, 2)), nx = static_cast<int32_t>(arg(ctx, 3));
    const int32_t prec = static_cast<int32_t>(reg(ctx, 8));
    const uint32_t ipio2 = reg(ctx, 9);
    float &f0 = ctx->f[0];
    const float twon8 = 1.0f / 256.0f, two8 = 256.0f;

    // the stack arrays
    const uint32_t iqBase = stackFrame.at(0), fBase = stackFrame.at(0x50), fqBase = stackFrame.at(0xA0),
                   qBase = stackFrame.at(0xF0);
    auto element = [](uint32_t base, int32_t i) { return base + static_cast<uint32_t>(i) * 4u; };
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto iq = [&](int32_t i) { return static_cast<int32_t>(g.ld32(element(iqBase, i))); };
    auto setIq = [&](int32_t i, int32_t v) { g.st32(element(iqBase, i), static_cast<uint32_t>(v)); };
    auto fArr = [&](int32_t i) { return ldf(element(fBase, i)); };
    auto q = [&](int32_t i) { return ldf(element(qBase, i)); };
    auto fq = [&](int32_t i) { return ldf(element(fqBase, i)); };
    auto xAt = [&](int32_t j) { return ldf(element(x, j)); };
    auto scalbnf = [&](float value, int32_t exponent) {
        ctx->f[12] = value;
        call(rdram, ctx, runtime, kScalbnf, {static_cast<uint32_t>(exponent)});
        return f0;
    };
    // q[i] = sum over j of x[j] * f[jx + i - j]
    const int32_t jx = nx - 1;
    auto product = [&](int32_t i) {
        float fw = 0.0f;
        for (int32_t j = 0; j <= jx; ++j)
        {
            f0 = mul_s(xAt(j), fArr(jx + i - j));
            fw = add_s(fw, f0);
        }
        stf(element(qBase, i), fw);
    };

    const int32_t jk = static_cast<int32_t>(g.ld32(kInitJk + static_cast<uint32_t>(prec) * 4u));
    const int32_t jp = jk;
    int32_t jv = (e0 - 3 > -1 ? e0 - 3 : e0 + 4) >> 3;
    if (jv < 0)
        jv = 0;
    int32_t q0 = e0 - 8 * (jv + 1);
    // the game keeps these in its frame
    g.st32(stackFrame.at(0x140), x);
    g.st32(stackFrame.at(0x144), static_cast<uint32_t>(prec));
    g.st32(stackFrame.at(0x148), ipio2);
    g.st32(stackFrame.at(0x150), prec < 3 ? 1u : 0u);
    g.st32(stackFrame.at(0x154), jk < 0 ? 1u : 0u);

    // f[0 .. jx + jk] from ipio2[jv - jx ..], 0 before the table
    for (int32_t i = 0, j = jv - jx; i <= jx + jk; ++i, ++j)
    {
        if (j < 0)
            g.st32(element(fBase, i), 0);
        else
        {
            f0 = cvtsw(static_cast<int32_t>(g.ld32(element(ipio2, j))));
            stf(element(fBase, i), f0);
        }
    }
    if (jk >= 0)
        for (int32_t i = 0; i <= jk; ++i)
            product(i);

    int32_t jz = jk, n, ih;
    // z lives in f20 like in the game (saved at +0x200, put back at the end): scalbnf saves f20 in its own frame,
    // right below the iq words this function can read past
    stf(stackFrame.at(0x200), ctx->f[20]);
    float &z = ctx->f[20];
    for (;;) // recompute
    {
        z = q(jz);
        for (int32_t i = 0, j = jz; j > 0; ++i, --j)
        {
            f0 = mul_s(z, twon8);
            const float fw = cvtsw(cvtws(f0));
            f0 = sub_s(z, mul_s(fw, two8));
            z = add_s(q(j - 1), fw);
            setIq(i, cvtws(f0));
        }
        z = scalbnf(z, q0);
        ih = 0;
        g.st32(stackFrame.at(0x14C), 0);
        ctx->f[12] = mul_s(z, 0.125f);
        call(rdram, ctx, runtime, kFloorf, {});
        f0 = mul_s(f0, 8.0f);
        z = sub_s(z, f0);
        n = cvtws(z);
        f0 = cvtsw(n);
        z = sub_s(z, f0);
        if (q0 > 0)
        {
            const uint32_t shift = static_cast<uint32_t>(8 - q0) & 31u;
            int32_t top = iq(jz - 1);
            const int32_t i = top >> shift;
            n += i;
            top -= static_cast<int32_t>(static_cast<uint32_t>(i) << shift);
            ih = top >> (static_cast<uint32_t>(7 - q0) & 31u);
            setIq(jz - 1, top);
        }
        else if (q0 == 0)
            ih = iq(jz - 1) >> 8;
        else if (le_s(0.5f, z))
            ih = 2;
        g.st32(stackFrame.at(0x14C), static_cast<uint32_t>(ih));

        if (ih > 0) // q > 0.5
        {
            n += 1;
            bool carry = false;
            for (int32_t i = 0; i < jz; ++i)
            {
                const int32_t j = iq(i);
                if (!carry)
                {
                    if (j != 0)
                    {
                        carry = true;
                        setIq(i, 0x100 - j);
                    }
                }
                else
                    setIq(i, 0xFF - j);
            }
            if (q0 == 1)
                setIq(jz - 1, iq(jz - 1) & 0x7F);
            else if (q0 == 2)
                setIq(jz - 1, iq(jz - 1) & 0x3F);
            if (ih == 2)
            {
                ctx->f[12] = 1.0f;
                z = sub_s(1.0f, z);
                if (carry)
                    z = sub_s(z, scalbnf(1.0f, q0));
            }
        }

        f0 = 0.0f;
        if (!eq_s(z, 0.0f))
            break;
        int32_t j = 0;
        for (int32_t i = jz - 1; i >= jk; --i)
            j |= iq(i);
        if (j != 0)
            break;
        // need more terms
        int32_t k = 1;
        while (iq(jk - k) == 0)
            ++k;
        for (int32_t i = jz + 1; i <= jz + k; ++i)
        {
            f0 = cvtsw(static_cast<int32_t>(g.ld32(element(ipio2, jv + i))));
            stf(element(fBase, jx + i), f0);
            product(i);
        }
        jz += k;
    }

    // chop off zero terms
    if (eq_s(z, 0.0f))
    {
        jz -= 1;
        q0 -= 8;
        while (iq(jz) == 0)
        {
            jz -= 1;
            q0 -= 8;
        }
    }
    else
    {
        z = scalbnf(z, -q0);
        if (le_s(two8, z))
        {
            f0 = mul_s(z, twon8);
            const float fw = cvtsw(cvtws(f0));
            f0 = sub_s(z, mul_s(fw, two8));
            setIq(jz, cvtws(f0));
            jz += 1;
            q0 += 8;
            const int32_t high = cvtws(fw);
            f0 = std::bit_cast<float>(high);
            setIq(jz, high);
        }
        else
        {
            const int32_t low = cvtws(z);
            f0 = std::bit_cast<float>(low);
            setIq(jz, low);
        }
    }
    const uint32_t result = static_cast<uint32_t>(n) & 7u;

    // q[jz .. 0] = iq * 2^q0, 2^(q0 - 8), ...
    float fw = scalbnf(1.0f, q0);
    for (int32_t i = jz; i >= 0; --i)
    {
        f0 = cvtsw(iq(i));
        f0 = mul_s(fw, f0);
        stf(element(qBase, i), f0);
        fw = mul_s(fw, twon8);
    }
    // fq[jz - i] = sum over k of PIo2[k] * q[i + k]
    for (int32_t i = jz; i >= 0; --i)
    {
        fw = 0.0f;
        if (jk >= 0)
            for (int32_t k = 0;;)
            {
                f0 = mul_s(ldf(kPIo2 + static_cast<uint32_t>(k) * 4u), q(i + k));
                fw = add_s(fw, f0);
                ++k;
                if (jp < k || jz - i < k)
                    break;
            }
        stf(element(fqBase, jz - i), fw);
    }

    // fold fq into y
    if (prec == 0)
    {
        fw = 0.0f;
        for (int32_t i = jz; i >= 0; --i)
        {
            f0 = fq(i);
            fw = add_s(fw, f0);
        }
        stf(y, fw);
        if (ih != 0)
        {
            f0 = neg_s(fw);
            stf(y, f0);
        }
    }
    else if (prec == 1 || prec == 2)
    {
        fw = 0.0f;
        const float first = fq(0);
        for (int32_t i = jz; i >= 0; --i)
        {
            f0 = fq(i);
            fw = add_s(fw, f0);
        }
        stf(y, fw);
        if (ih != 0)
        {
            f0 = neg_s(fw);
            stf(y, f0);
        }
        fw = sub_s(first, fw);
        for (int32_t i = 1; i <= jz; ++i)
        {
            f0 = fq(i);
            fw = add_s(fw, f0);
        }
        stf(y + 4u, fw);
        if (ih != 0)
        {
            f0 = neg_s(fw);
            stf(y + 4u, f0);
        }
    }
    else if (prec == 3)
    {
        auto fold = [&](int32_t i) {
            const float low = fq(i - 1);
            float high = fq(i);
            const float sum = add_s(low, high);
            f0 = sub_s(low, sum);
            high = add_s(high, f0);
            stf(element(fqBase, i), high);
            stf(element(fqBase, i - 1), sum);
        };
        for (int32_t i = jz; i > 0; --i)
            fold(i);
        for (int32_t i = jz; i > 1; --i)
            fold(i);
        fw = 0.0f;
        const float first = fq(0), second = fq(1);
        for (int32_t i = jz; i >= 2; --i)
        {
            f0 = fq(i);
            fw = add_s(fw, f0);
        }
        if (ih == 0)
        {
            stf(y + 8u, fw);
            stf(y, first);
            stf(y + 4u, second);
        }
        else
        {
            f0 = neg_s(first);
            stf(y, f0);
            stf(y + 4u, neg_s(second));
            stf(y + 8u, neg_s(fw));
        }
    }
    z = ldf(stackFrame.at(0x200));
    return ret(ctx, result);
}
