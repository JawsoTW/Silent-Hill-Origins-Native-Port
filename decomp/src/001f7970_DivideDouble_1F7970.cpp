// 0x1F7970 DivideDouble(a, b): libgcc soft-float __divdf3 (fp-bit _fpdiv_parts). Both doubles (64-bit a0 / a1) are
// unpacked (UnpackDouble_1F7328) into {+0 class, +4 sign, +8 exponent, +0x10 fraction} on the stack. A NaN (class
// 0 / 1) is returned as is (a first); infinity or zero over the same class is the NaN at 0x701A08, else itself
// with the signs xored; x / infinity is zero, x / zero infinity. Otherwise the fractions are divided bit by bit
// (from bit 60) and rounded to even on the low byte. Returns PackDouble_1F71F8's double.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7970, DivideDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 4));
    st<uint64_t>(rdram, frame.at(0x48), reg64(ctx, 5));
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    const uint32_t a = frame.at(0), b = frame.at(0x20);

    call(rdram, ctx, runtime, 0x1F7328u, {frame.at(0x40), a}); // UnpackDouble
    call(rdram, ctx, runtime, 0x1F7328u, {frame.at(0x48), b});
    const auto pack = [&](uint32_t p) {
        setReg(ctx, 5, a);
        call(rdram, ctx, runtime, 0x1F71F8u, {p}); // PackDouble (its double stays in v0)
        retVoid(ctx);
    };

    const uint32_t classA = g.ld32(a);
    if (classA < 2u)
        return pack(a);
    const uint32_t classB = g.ld32(b);
    setReg(ctx, 6, classB);
    if (classB < 2u)
        return pack(b);
    g.st32(a + 4u, g.ld32(a + 4u) ^ g.ld32(b + 4u));
    if (classA == 4u || classA == 2u) // infinity or zero
        return pack(classA != classB ? a : 0x701A08u);
    if (classB == 4u)
    {
        g.st64(a + 0x10u, 0u);
        g.st32(a + 8u, 0u);
        return pack(a);
    }
    if (classB == 2u)
    {
        g.st32(a, 4u);
        return pack(a);
    }

    g.st32(a + 8u, g.ld32(a + 8u) - g.ld32(b + 8u));
    uint64_t numerator = g.ld64(a + 0x10u);
    const uint64_t denominator = g.ld64(b + 0x10u);
    bool below = numerator < denominator;
    if (below)
    {
        g.st32(a + 8u, g.ld32(a + 8u) - 1u);
        numerator <<= 1;
        below = numerator < denominator;
    }
    uint64_t quotient = 0;
    for (uint64_t bit = 1ull << 60; bit != 0; numerator <<= 1)
    {
        below = numerator < denominator;
        if (!below)
        {
            quotient |= bit;
            numerator -= denominator;
        }
        bit >>= 1;
    }
    if ((quotient & 0xFFu) == 0x80u)
    {
        if ((quotient & 0x100u) != 0)
            quotient += 0x80u;
        else if (numerator != 0)
            quotient += 0x80u;
    }
    g.st64(a + 0x10u, quotient);
    setReg(ctx, 6, below ? 1u : 0u);
    pack(a);
}
