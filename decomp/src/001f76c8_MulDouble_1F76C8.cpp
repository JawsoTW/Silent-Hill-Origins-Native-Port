// 0x1F76C8 MulDouble(a, b): libgcc fp-bit __muldf3, software double multiply. Both doubles are unpacked
// (0x1F7328) into {class, sign, exponent, fraction}; a NaN, infinity or zero operand decides the result (infinity
// times zero gives the NaN at 0x701A08), with the sign the XOR of both. Otherwise the 64 x 64-bit fractions are
// multiplied as four 32 x 32 products (__muldi3 0x1F9390) into a 128-bit high:low, normalised so the high word
// has its implicit bit at bit 60 (shifting right copies the high's low bit into the low word only when set, as
// libgcc does), rounded to even on the guard bits, and packed (0x1F71F8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F76C8, MulDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    g.st64(frame.at(0x60), reg64(ctx, 4));
    g.st64(frame.at(0x68), reg64(ctx, 5));
    const int saves[8][2] = {{23, 0xE0}, {16, 0x70}, {22, 0xD0}, {21, 0xC0}, {20, 0xB0}, {19, 0xA0}, {18, 0x90}, {17, 0x80}};
    for (const auto &sv : saves)
        st<uint64_t>(rdram, frame.at(static_cast<uint32_t>(sv[1])), reg64(ctx, sv[0]));
    st<uint64_t>(rdram, frame.at(0xF0), reg64(ctx, 31));

    const uint32_t a = frame.at(0), b = frame.at(0x20), tmp = frame.at(0x40);
    setReg(ctx, 4, frame.at(0x60));
    setReg(ctx, 5, a);
    call(rdram, ctx, runtime, 0x1F7328u, {}); // unpack a
    setReg(ctx, 4, frame.at(0x68));
    setReg(ctx, 5, b);
    call(rdram, ctx, runtime, 0x1F7328u, {}); // unpack b

    const auto pack = [&](uint32_t fp) {
        setReg(ctx, 4, fp);
        call(rdram, ctx, runtime, 0x1F71F8u, {});
        retVoid(ctx);
    };
    // the result takes the operand's struct with sign = a.sign != b.sign
    const auto signedResult = [&](uint32_t fp) {
        g.st32(fp + 4u, (g.ld32(a + 4u) ^ g.ld32(b + 4u)) != 0 ? 1u : 0u);
        pack(fp);
    };
    enum { kQNaN = 0, kSNaN = 1, kZero = 2, kNumber = 3, kInfinity = 4 };
    const uint32_t classA = g.ld32(a), classB = g.ld32(b);
    if (classA < 2u)
        return signedResult(a);
    if (classB < 2u)
        return signedResult(b);
    if (classA == kInfinity)
    {
        if (classB == kZero)
            return pack(0x701A08u); // inf * 0: NaN
        return signedResult(a);
    }
    if (classB == kInfinity)
    {
        if (classA == kZero)
            return pack(0x701A08u);
        return signedResult(b);
    }
    if (classA == kZero)
        return signedResult(a);
    if (classB == kZero)
        return signedResult(b);

    const uint64_t fracA = g.ld64(a + 0x10u), fracB = g.ld64(b + 0x10u);
    const uint64_t aLo = fracA & 0xFFFFFFFFu, aHi = fracA >> 32, bLo = fracB & 0xFFFFFFFFu, bHi = fracB >> 32;
    const auto mul = [&](uint64_t x, uint64_t y) {
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, y);
        call(rdram, ctx, runtime, 0x1F9390u, {}); // __muldi3
        return reg64(ctx, 2);
    };
    const uint64_t ppLL = mul(bLo, aLo);
    const uint64_t psHL = mul(bHi, aLo);
    const uint64_t psLH = mul(bLo, aHi);
    const uint64_t ppHH = mul(bHi, aHi);

    const uint64_t mid = psHL + psLH;
    uint64_t low = ppLL + (mid << 32);
    uint64_t high = ((static_cast<uint64_t>(mid < psHL) << 32) | (low < ppLL ? 1u : 0u)) + ((mid >> 32) + ppHH);
    const uint32_t expB = g.ld32(b + 8u);
    int32_t exp = static_cast<int32_t>(g.ld32(a + 8u) + expB + 4u);
    const uint32_t signB = g.ld32(b + 4u);
    g.st32(tmp + 4u, (g.ld32(a + 4u) ^ signB) != 0 ? 1u : 0u);
    g.st32(tmp + 8u, static_cast<uint32_t>(exp));
    setReg(ctx, 7, expB); // a3, a2 as the game leaves them unless a loop below runs
    setReg(ctx, 6, signB);

    const uint64_t implicit2Max = ~0ull >> 3, implicit1Max = ~0ull >> 4;
    if (high > implicit2Max)
    {
        setReg64(ctx, 6, 0x8000000000000000ull);
        do
        {
            ++exp;
            if (high & 1u)
                low = (low >> 1) | 0x8000000000000000ull;
            high >>= 1;
        } while (high > implicit2Max);
        g.st32(tmp + 8u, static_cast<uint32_t>(exp));
    }
    if (high <= implicit1Max)
    {
        exp = static_cast<int32_t>(g.ld32(tmp + 8u));
        setReg64(ctx, 8, 0x8000000000000000ull);
        setReg(ctx, 7, 1u);
        setReg64(ctx, 6, implicit1Max);
        do
        {
            high <<= 1;
            --exp;
            if (low & 0x8000000000000000ull)
                high |= 1u;
            low <<= 1;
        } while (high <= implicit1Max);
        g.st32(tmp + 8u, static_cast<uint32_t>(exp));
    }
    setReg(ctx, 5, static_cast<uint32_t>(exp));

    // round to even on the 8 guard bits
    if ((high & 0xFFu) == 0x80u)
    {
        if (high & 0x100u)
            high += 0x80u;
        else if (low != 0)
            high += 0x80u;
    }
    g.st64(tmp + 0x10u, high);
    g.st32(tmp, kNumber);
    pack(tmp);
}
