// 0x281910 RandomMT(): the next 32-bit number of a Mersenne Twister (MT19937) with its state at 0x705990 (624 words),
// the words left at gp[-0x77CC] and the next word at gp[-0x7068]. When no words are left the state is regenerated,
// after seeding it the old way (mt[0] = 4357, mt[i] = mt[i - 1] * 69069) when it was never seeded (left < -1).
// Returns the tempered word. (The game unrolls the regeneration loops by four and three.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281910, RandomMT, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame (s0 / s1 saved)
    constexpr uint32_t kState = 0x705990u, kN = 624u, kM = 397u;
    constexpr uint32_t kUpper = 0x80000000u, kLower = 0x7FFFFFFFu, kMatrix = 0x9908B0DFu;
    const uint32_t gp = reg(ctx, 28);
    auto mt = [&](uint32_t i) { return kState + i * 4u; };
    auto temper = [](uint32_t y) {
        y ^= y >> 11;
        y ^= (y << 7) & 0x9D2C5680u;
        y ^= (y << 15) & 0xEFC60000u;
        return y ^ (y >> 18);
    };
    auto twist = [&](uint32_t to, uint32_t current, uint32_t next, uint32_t far) {
        const uint32_t y = (current & kUpper) | (next & kLower);
        g.st32(mt(to), g.ld32(mt(far)) ^ (y >> 1) ^ ((next & 1u) ? kMatrix : 0u));
    };

    const int32_t left = static_cast<int32_t>(g.ld32(gp - 0x77CCu)) - 1;
    g.st32(gp - 0x77CCu, static_cast<uint32_t>(left));
    if (left >= 0)
    {
        const uint32_t next = g.ld32(gp - 0x7068u);
        const uint32_t y = g.ld32(next);
        g.st32(gp - 0x7068u, next + 4u);
        return ret(ctx, temper(y));
    }

    if (left < -1)
    {
        g.st32(gp - 0x77CCu, 0);
        uint32_t seed = 4357u;
        g.st32(mt(0), seed);
        for (uint32_t i = 1; i < kN; ++i)
        {
            seed *= 69069u;
            g.st32(mt(i), seed);
        }
    }
    uint32_t i = 0;
    for (; i < kN - kM; ++i)
        twist(i, g.ld32(mt(i)), g.ld32(mt(i + 1)), i + kM);
    g.st32(gp - 0x77CCu, kN - 1u);
    g.st32(gp - 0x7068u, mt(1));
    for (; i < kN - 1; ++i)
        twist(i, g.ld32(mt(i)), g.ld32(mt(i + 1)), i + kM - kN);
    twist(kN - 1, g.ld32(mt(kN - 1)), g.ld32(mt(0)), kM - 1);
    return ret(ctx, temper(g.ld32(mt(0))));
}
