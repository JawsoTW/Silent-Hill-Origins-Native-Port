// 0x328AE0 __divdi3 (a, b as 64-bit registers): libgcc's signed 64-bit divide (both made positive, the unsigned long divide in
// 32-bit halves with divu and the __clz_tab table at 0x6B..., the sign put back); the 64-bit quotient in v0, rounded toward zero (the most
// negative number over -1 stays itself); a 0 divisor reaches the divide-by-zero trap (break 7), then
// the value libgcc's code goes on to compute
#include "decomp_d.h"

PS2X_DECOMP(0x328AE0, __divdi3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const int64_t a = static_cast<int64_t>(reg64(ctx, 4)), b = static_cast<int64_t>(reg64(ctx, 5));
    const uint64_t ua = a < 0 ? 0 - static_cast<uint64_t>(a) : static_cast<uint64_t>(a);
    const uint64_t ub = b < 0 ? 0 - static_cast<uint64_t>(b) : static_cast<uint64_t>(b);
    // a 0 divisor: libgcc divides 1 by 0 on purpose (break 7 first; then divu by 0 gives 0xFFFFFFFF, as PS2Recomp has it) and
    // goes on dividing by 0xFFFFFFFF: one high quotient word, then __udiv_qrnnd_c of (high + 1, low)
    // PS2RECOMP-QUIRK: on the PS2 the break traps; PS2Recomp's handleBreak returns and the game keeps going with this value.
    const auto byZero = [&](uint64_t n, uint32_t &rem) -> uint64_t {
        runtime->handleBreak(rdram, ctx);
        const uint32_t d = 0xFFFFFFFFu, dh = d >> 16, dl = d & 0xFFFF;
        const uint32_t n1 = static_cast<uint32_t>(n >> 32) - d, n0 = static_cast<uint32_t>(n);
        uint32_t q1 = n1 / dh, r1 = n1 % dh;
        uint32_t m = q1 * dl;
        r1 = r1 << 16 | n0 >> 16;
        if (r1 < m)
        {
            q1--, r1 += d;
            if (r1 >= d && r1 < m)
                q1--, r1 += d;
        }
        r1 -= m;
        uint32_t q0 = r1 / dh, r0 = r1 % dh;
        m = q0 * dl;
        r0 = r0 << 16 | (n0 & 0xFFFF);
        if (r0 < m)
        {
            q0--, r0 += d;
            if (r0 >= d && r0 < m)
                q0--, r0 += d;
        }
        r0 -= m;
        rem = r0;
        return 1ull << 32 | (q1 << 16 | q0);
    };
    uint32_t rem;
    uint64_t q = ub != 0 ? ua / ub : byZero(ua, rem);
    if ((a < 0) != (b < 0))
        q = 0 - q;
    ps2x_decomp::setReg64(ctx, 2, q);
    retVoid(ctx);
}
