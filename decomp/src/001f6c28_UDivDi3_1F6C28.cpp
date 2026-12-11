// 0x1F6C28 UDivDi3(n, d): libgcc __udivdi3, n / d for unsigned 64-bit values, done with 32-bit pieces as
// __udivmoddi4 does when the CPU has no 64-by-32 divide: the divisor is normalized (count_leading_zeros through
// __clz_tab at 0x6A2BA0) and each 32-bit quotient digit comes from __udiv_qrnnd_c (two 16-bit steps of divu, mult
// and at most two corrections). A zero divisor divides 1 by 0 on purpose, as libgcc does, to raise the trap.
// lo / hi are left as the last divu / mult / multu leaves them.
#include "ps2x_decomp.h"
#include "decomp_d.h"

PS2X_DECOMP(0x1F6C28, UDivDi3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t n = reg64(ctx, 4), d = reg64(ctx, 5);
    uint32_t n1 = static_cast<uint32_t>(n >> 32), n0 = static_cast<uint32_t>(n);
    uint32_t d1 = static_cast<uint32_t>(d >> 32), d0 = static_cast<uint32_t>(d);

    const auto mult = [&](uint32_t a, uint32_t b) { // mult: signed 32 x 32 into lo / hi
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto clz = [&](uint32_t x) { // count_leading_zeros
        const uint32_t a = x < 0x10000u ? (x < 0x100u ? 0u : 8u) : (x < 0x1000000u ? 16u : 24u);
        return 32u - (g.ld8(0x6A2BA0u + (x >> a)) + a);
    };
    // __udiv_qrnnd_c: (hi:lo) / dv for a normalized dv with hi < dv; the remainder goes to rem
    const auto udivQrnnd = [&](uint32_t hi, uint32_t lo, uint32_t dv, uint32_t &rem) {
        const uint32_t dvHi = dv >> 16, dvLo = dv & 0xFFFFu;
        uint32_t q1 = divuLo(ctx, hi, dvHi);
        if (dvHi == 0)
            divZeroBreak(rdram, ctx, runtime);
        uint32_t r1 = static_cast<uint32_t>(ctx->hi);
        uint32_t m = mult(q1, dvLo);
        r1 = r1 << 16 | lo >> 16;
        if (r1 < m)
        {
            --q1;
            r1 += dv;
            if (r1 >= dv && r1 < m) // no carry out of the add, still short
            {
                --q1;
                r1 += dv;
            }
        }
        r1 -= m;
        if (dvHi == 0)
            divZeroBreak(rdram, ctx, runtime);
        uint32_t q0 = divuLo(ctx, r1, dvHi);
        uint32_t r0 = static_cast<uint32_t>(ctx->hi);
        m = mult(q0, dvLo);
        r0 = r0 << 16 | (lo & 0xFFFFu);
        if (r0 < m)
        {
            --q0;
            r0 += dv;
            if (r0 >= dv && r0 < m)
            {
                --q0;
                r0 += dv;
            }
        }
        rem = r0 - m;
        return q1 << 16 | q0;
    };

    uint32_t q0, q1 = 0, rem;
    if (d1 == 0)
    {
        if (n1 < d0) // one quotient digit
        {
            const uint32_t bm = clz(d0);
            if (bm != 0)
            {
                d0 <<= bm;
                n1 = n1 << bm | n0 >> (32u - bm);
                n0 <<= bm;
            }
            q0 = udivQrnnd(n1, n0, d0, rem);
        }
        else
        {
            if (d0 == 0)
            {
                divZeroBreak(rdram, ctx, runtime);
                // PS2RECOMP-QUIRK: divu by 0 leaves lo all ones and the break does not stop, so d0 = 0xFFFFFFFF
                d0 = divuLo(ctx, 1u, d1); // 1 / 0, on purpose (d1 is 0 too)
            }
            const uint32_t bm = clz(d0);
            if (bm == 0)
            {
                n1 -= d0;
                q1 = 1;
            }
            else
            {
                const uint32_t b = 32u - bm;
                d0 <<= bm;
                const uint32_t n2 = n1 >> b;
                n1 = n1 << bm | n0 >> b;
                n0 <<= bm;
                q1 = udivQrnnd(n2, n1, d0, n1);
            }
            q0 = udivQrnnd(n1, n0, d0, rem);
        }
    }
    else if (n1 < d1)
        q0 = 0;
    else
    {
        const uint32_t bm = clz(d1);
        if (bm == 0)
            q0 = (d1 < n1 || !(n0 < d0)) ? 1u : 0u;
        else
        {
            const uint32_t b = 32u - bm;
            d1 = d1 << bm | d0 >> b;
            d0 <<= bm;
            const uint32_t n2 = n1 >> b;
            n1 = n1 << bm | n0 >> b;
            n0 <<= bm;
            q0 = udivQrnnd(n2, n1, d1, n1);
            const uint64_t m = static_cast<uint64_t>(q0) * d0; // umul_ppmm (multu)
            const uint32_t m1 = static_cast<uint32_t>(m >> 32), m0 = static_cast<uint32_t>(m);
            ctx->lo = sext(m0);
            ctx->hi = sext(m1);
            if (n1 < m1 || (m1 == n1 && n0 < m0))
                --q0;
        }
    }
    setReg64(ctx, 2, static_cast<uint64_t>(q1) << 32 | q0);
    retVoid(ctx);
}
