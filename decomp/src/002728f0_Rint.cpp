// 0x2728F0 Rint(x) (newlib rint, double in a0, soft-float): fdlibm's s_rint.c on the bit pattern. Rounding is
// done as the game does it, w = TWO52[sign] + x, w - TWO52[sign], with the soft-float add (0x1F7608) and
// subtract (0x1F7660); TWO52 = {2^52, -2^52} at 0x6ACB60. x = inf / nan gives x + x. Returns the double in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2728F0, Rint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    uint32_t high = static_cast<uint32_t>(x >> 32);
    uint32_t low = static_cast<uint32_t>(x);
    const uint32_t sign = high >> 31;
    const int32_t exponent = ((static_cast<int32_t>(high) >> 20) & 0x7FF) - 0x3FF;
    const uint64_t two52 = g.ld64(0x6ACB60u + sign * 8u);

    auto add = [&](uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, 0x1F7608u);
        return reg64(ctx, 2);
    };
    auto subtract = [&](uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, 0x1F7660u);
        return reg64(ctx, 2);
    };
    auto done = [&](uint64_t value) {
        setReg64(ctx, 2, value);
        ctx->pc = reg(ctx, 31);
    };
    auto words = [](uint32_t hi, uint32_t lo) { return (static_cast<uint64_t>(hi) << 32) | lo; };

    if (exponent < 20)
    {
        if (exponent < 0)
        {
            if (((high & 0x7FFFFFFFu) | low) == 0)
                return done(x); // +-0
            // keep a sticky bit of the fraction so that halfway cases round right; only the high word changes
            uint32_t sticky = low | (high & 0x000FFFFFu);
            high &= 0xFFFE0000u;
            high |= ((sticky | (0u - sticky)) >> 12) & 0x80000u;
            const uint64_t t = subtract(add(two52, words(high, low)), two52);
            const uint32_t tHigh = static_cast<uint32_t>(t >> 32);
            return done(words((tHigh & 0x7FFFFFFFu) | (sign << 31), static_cast<uint32_t>(t)));
        }
        uint32_t mask = 0x000FFFFFu >> exponent;
        if (((high & mask) | low) == 0)
            return done(x); // already integral
        mask >>= 1;
        if (((high & mask) | low) != 0)
        {
            if (exponent == 19)
                low = 0x40000000u;
            else
                high = (high & ~mask) | (0x20000u >> exponent);
        }
    }
    else if (exponent > 51)
    {
        if (exponent == 0x400)
            return done(add(x, x)); // inf or nan
        return done(x);             // already integral
    }
    else
    {
        uint32_t mask = 0xFFFFFFFFu >> (exponent - 20);
        if ((low & mask) == 0)
            return done(x); // already integral
        mask >>= 1;
        if ((low & mask) != 0)
            low = (low & ~mask) | (0x40000000u >> (exponent - 20));
    }
    return done(subtract(add(two52, words(high, low)), two52));
}
