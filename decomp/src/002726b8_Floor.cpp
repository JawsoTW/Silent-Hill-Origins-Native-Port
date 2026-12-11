// 0x2726B8 Floor(x) (newlib floor, double in a0, soft-float): fdlibm's s_floor.c on the bit pattern. "huge + x > 0"
// (the inexact raise) is done as the game does it, with the soft-float add (0x1F7608, huge = 1e300 at 0x6ACB48) and
// compare (0x1F7BF0); x = inf / nan gives x + x (0x1F7608). Returns the double in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2726B8, Floor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    int32_t high = static_cast<int32_t>(x >> 32);
    uint32_t low = static_cast<uint32_t>(x);
    const int32_t exponent = ((high >> 20) & 0x7FF) - 0x3FF;
    // huge + x > 0 with the game's soft-float helpers (a0 = x, a1 = huge, then a0 = sum, a1 = 0)
    auto inexact = [&] {
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, g.ld64(0x6ACB48u));
        call(rdram, ctx, runtime, 0x1F7608u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg64(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x1F7BF0u);
        return static_cast<int64_t>(reg64(ctx, 2)) > 0;
    };
    auto result = [&] {
        setReg64(ctx, 2, (static_cast<uint64_t>(static_cast<uint32_t>(high)) << 32) | low);
        ctx->pc = reg(ctx, 31);
    };
    auto unchanged = [&] {
        setReg64(ctx, 2, x);
        ctx->pc = reg(ctx, 31);
    };
    if (exponent < 20)
    {
        if (exponent < 0)
        {
            if (inexact())
            {
                if (high >= 0)
                    high = 0, low = 0;
                else if (((static_cast<uint32_t>(high) & 0x7FFFFFFFu) | low) != 0)
                    high = static_cast<int32_t>(0xBFF00000u), low = 0;
            }
            return result();
        }
        const uint32_t mask = 0x000FFFFFu >> exponent;
        if (((static_cast<uint32_t>(high) & mask) | low) == 0)
            return unchanged();
        if (inexact())
        {
            if (high < 0)
                high += 0x00100000 >> exponent;
            high &= static_cast<int32_t>(~mask);
            low = 0;
        }
        return result();
    }
    if (exponent > 51)
    {
        if (exponent == 0x400) // inf or nan
        {
            setReg64(ctx, 4, x);
            setReg64(ctx, 5, x);
            call(rdram, ctx, runtime, 0x1F7608u);
            ctx->pc = reg(ctx, 31);
            return;
        }
        return unchanged();
    }
    const uint32_t mask = 0xFFFFFFFFu >> (exponent - 20);
    if ((low & mask) == 0)
        return unchanged();
    if (inexact())
    {
        if (high < 0)
        {
            if (exponent == 20)
                high += 1;
            else
            {
                const uint32_t sum = low + (1u << (52 - exponent));
                if (sum < low)
                    high += 1;
                low = sum;
            }
        }
        low &= ~mask;
    }
    return result();
}
