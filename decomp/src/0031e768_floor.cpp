// 0x31E768 floor (x as a 64-bit double in a0) (newlib s_floor.c, soft-float: __adddf3 0x1F7608, __gtdf2 0x1F7BF0, huge = the double at
// 0x6B22A8): the fraction bits of x are cleared (rounding toward minus infinity, so a negative x with a fraction goes one
// down) when huge + x > 0 (the inexact flag test); |x| < 1 gives +-0 or -1; integers, inf and NaN come back as they are
// (NaN / inf as x + x)
#include "decomp_d.h"

PS2X_DECOMP(0x31E768, floor, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    int32_t i0 = static_cast<int32_t>(x >> 32);
    uint32_t i1 = static_cast<uint32_t>(x);
    const int32_t j0 = ((i0 >> 20) & 0x7FF) - 0x3FF;
    auto hugePlusXPositive = [&]() {
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, g.ld64(0x6B22A8u));
        jal(rdram, ctx, runtime, 0x1F7608u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg64(ctx, 5, 0);
        jal(rdram, ctx, runtime, 0x1F7BF0u);
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        return static_cast<int32_t>(reg(ctx, 2)) > 0;
    };
    if (j0 < 20)
    {
        if (j0 < 0)
        {
            if (hugePlusXPositive())
            {
                if (i0 >= 0)
                {
                    i0 = 0;
                    i1 = 0;
                }
                else if (((i0 & 0x7FFFFFFF) | static_cast<int32_t>(i1)) != 0)
                {
                    i0 = static_cast<int32_t>(0xBFF00000u); // -1.0
                    i1 = 0;
                }
            }
        }
        else
        {
            const uint32_t i = 0x000FFFFFu >> j0;
            if (((static_cast<uint32_t>(i0) & i) | i1) == 0)
            {
                setReg64(ctx, 2, x); // already an integer
                retVoid(ctx);
                return;
            }
            if (hugePlusXPositive())
            {
                if (i0 < 0)
                    i0 += 0x00100000 >> j0;
                i0 = static_cast<int32_t>(static_cast<uint32_t>(i0) & ~i);
                i1 = 0;
            }
        }
    }
    else if (j0 > 51)
    {
        if (j0 == 0x400) // inf or NaN
        {
            setReg64(ctx, 4, x);
            setReg64(ctx, 5, x);
            jal(rdram, ctx, runtime, 0x1F7608u);
            retVoid(ctx);
            return;
        }
        setReg64(ctx, 2, x);
        retVoid(ctx);
        return;
    }
    else
    {
        const uint32_t i = 0xFFFFFFFFu >> (j0 - 20);
        if ((i1 & i) == 0)
        {
            setReg64(ctx, 2, x);
            retVoid(ctx);
            return;
        }
        if (hugePlusXPositive())
        {
            if (i0 < 0)
            {
                if (j0 == 20)
                    i0 += 1;
                else
                {
                    const uint32_t j = i1 + (1u << (52 - j0));
                    if (j < i1)
                        i0 += 1; // got a carry
                    i1 = j;
                }
            }
            i1 &= ~i;
        }
    }
    setReg64(ctx, 2, (static_cast<uint64_t>(static_cast<uint32_t>(i0)) << 32) | i1);
    retVoid(ctx);
}
