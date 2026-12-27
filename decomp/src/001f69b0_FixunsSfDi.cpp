// 0x1F69B0 FixunsSfDi(a): libgcc's __fixunssfdi (soft float): a float to an unsigned 64-bit integer through double
// (0x1F8150 __extendsfdf2): negative gives 0; the high word is (unsigned)(a * 2^-32), the double of that word << 32
// (0x1F6AA8 __floatdidf, halved and doubled when the top bit is set) is taken off a, and the rest is added (or, when
// negative, its negation taken off). Helpers: 0x1F7BF0 compare with 0, 0x1F76C8 __muldf3, 0x1F7D90 to unsigned int,
// 0x1F7608 __adddf3, 0x1F7660 __subdf3 (all values as 64-bit registers).
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x1F69B0, FixunsSfDi, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    constexpr uint64_t k2PowMinus32 = 0x3DF0000000000000ull; // as a double
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1, bool setA1)
    {
        setReg64(ctx, 4, a0);
        if (setA1)
            setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    const uint64_t a = callWith(0x1F8150u, reg64(ctx, 4), 0, false);
    // (the compare results are sign-extended words: bltz / bgez on their low 32 bits, as PS2Recomp does, is the same)
    if (static_cast<int32_t>(callWith(0x1F7BF0u, a, 0, true)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t scaled = callWith(0x1F76C8u, a, k2PowMinus32, true);
    uint64_t v = callWith(0x1F7D90u, scaled, 0, false) << 32;
    uint64_t asDouble;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) the game's bltz on the 64-bit v; PS2Recomp tests only its low 32 bits (always 0 here), so the
    // halving path never runs. The real EE tests all 64 bits: for a >= 2^63 it halves, converts and doubles instead.
    if (br64(v) >= 0)
        asDouble = callWith(0x1F6AA8u, v, 0, false);
    else
    {
        const uint64_t half = callWith(0x1F6AA8u, (v >> 1) | (v & 1u), 0, false);
        asDouble = callWith(0x1F7608u, half, half, true);
    }
    const uint64_t rest = callWith(0x1F7660u, a, asDouble, true);
    if (static_cast<int32_t>(callWith(0x1F7BF0u, rest, 0, true)) >= 0)
        v += static_cast<uint32_t>(callWith(0x1F7D90u, rest, 0, false));
    else
    {
        const uint64_t negated = callWith(0x1F7660u, 0, rest, true);
        v -= static_cast<uint32_t>(callWith(0x1F7D90u, negated, 0, false));
    }
    setReg64(ctx, 2, v);
    retVoid(ctx);
}
