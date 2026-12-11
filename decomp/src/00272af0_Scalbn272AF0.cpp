// 0x272AF0 Scalbn272AF0(x, n): newlib's scalbn for doubles (x in a0 as its 64 bits): x * 2^n by moving the
// exponent, with denormal x first scaled by 2^54 (0x1F76C8 = the soft-float multiply), +/-0 and Inf / NaN given
// back (NaN / Inf as x + x through 0x1F7608), overflow as copysign(huge, x) * huge and underflow as
// copysign(tiny, x) * tiny (0x272E58 = copysign; huge / tiny at 0x6ACB98 / 0x6ACB90), and results that end up
// denormal built with 2^-54 more and multiplied by 2^-54.
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
uint64_t softCall(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t fn, uint64_t a, uint64_t b)
{
    ps2x_decomp::setReg64(ctx, 4, a);
    ps2x_decomp::setReg64(ctx, 5, b);
    ps2x_decomp::call(rdram, ctx, runtime, fn, {});
    return ps2x_decomp::reg64(ctx, 2);
}
} // namespace

PS2X_DECOMP(0x272AF0, Scalbn272AF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint64_t x = reg64(ctx, 4);
    const int32_t n = static_cast<int32_t>(arg(ctx, 1));
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    const uint32_t mul = 0x1F76C8u, add = 0x1F7608u, copysign = 0x272E58u;
    const uint64_t tiny = g.ld64(0x6ACB90u), huge = g.ld64(0x6ACB98u);
    uint32_t hx = static_cast<uint32_t>(x >> 32);
    const uint32_t lx = static_cast<uint32_t>(x);
    int32_t k = static_cast<int32_t>((hx & 0x7FF00000u) >> 20);
    if (k == 0)
    {
        if (((hx & 0x7FFFFFFFu) | lx) == 0)
        {
            setReg64(ctx, 2, x); // +/-0
            return retVoid(ctx);
        }
        x = softCall(rdram, ctx, runtime, mul, x, 0x4350000000000000ull); // * 2^54
        hx = static_cast<uint32_t>(x >> 32);
        k = static_cast<int32_t>((hx & 0x7FF00000u) >> 20) - 54;
        if (n < -50000)
        {
            softCall(rdram, ctx, runtime, mul, x, tiny); // underflow
            return retVoid(ctx);
        }
    }
    if (k == 0x7FF)
    {
        softCall(rdram, ctx, runtime, add, x, x); // NaN or Inf
        return retVoid(ctx);
    }
    k += n;
    if (k > 0x7FE)
    {
        softCall(rdram, ctx, runtime, mul, softCall(rdram, ctx, runtime, copysign, huge, x), huge); // overflow
        return retVoid(ctx);
    }
    if (k > 0)
    {
        setReg64(ctx, 2, (x & 0xFFFFFFFFull) | static_cast<uint64_t>((hx & 0x800FFFFFu) | (static_cast<uint32_t>(k) << 20)) << 32);
        return retVoid(ctx);
    }
    if (k <= -54)
    {
        if (n > 50000)
            softCall(rdram, ctx, runtime, mul, softCall(rdram, ctx, runtime, copysign, huge, x), huge); // overflow
        else
            softCall(rdram, ctx, runtime, mul, softCall(rdram, ctx, runtime, copysign, tiny, x), tiny); // underflow
        return retVoid(ctx);
    }
    k += 54; // denormal result
    const uint64_t scaled = (x & 0xFFFFFFFFull) | static_cast<uint64_t>((hx & 0x800FFFFFu) | (static_cast<uint32_t>(k) << 20)) << 32;
    softCall(rdram, ctx, runtime, mul, scaled, 0x3C90000000000000ull); // * 2^-54
    retVoid(ctx);
}
