// 0x29FB18 BigintFromDecimal29FB18(reent, s, nd0, nd, y9) (C library dtoa s2b; y9 in t0): allocates a big integer
// with room for (nd + 8) / 9 words (0x29F9D0 Balloc(reent, k) with the smallest k where 1 << k reaches that), sets
// it to y9 (one word), then multiplies in the remaining digits (0x29FA48 multadd(b, 10, digit)): those of s after
// the first 9 up to nd0, then, past the decimal point (one byte skipped), up to nd digits in all. Returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29FB18, BigintFromDecimal29FB18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame
    uint32_t s = arg(ctx, 1);
    const int32_t nd0 = static_cast<int32_t>(arg(ctx, 2)), nd = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t y9 = arg(ctx, 4);
    const int32_t words = (nd + 8) / 9;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(words));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>((nd + 8) % 9));
    int32_t k = 0, y = 1;
    while (y < words)
    {
        y <<= 1;
        ++k;
    }
    setReg(ctx, 7, static_cast<uint32_t>(y));
    setReg(ctx, 5, static_cast<uint32_t>(k));
    uint32_t b = call(rdram, ctx, runtime, 0x29F9D0u, {});
    g.st32(b + 0x14u, y9);
    g.st32(b + 0x10u, 1);
    const auto digit = [&](uint32_t at) {
        return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(at))) - 0x30);
    };
    int32_t i = 9;
    if (!(nd0 < 10))
    {
        s += 9;
        do
        {
            const uint32_t d = digit(s);
            ++i;
            ++s;
            b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10u, d});
        } while (i < nd0);
        ++s;
    }
    else
        s += 10;
    if (i < nd)
    {
        for (int32_t left = nd - i; left != 0; --left)
        {
            const uint32_t d = digit(s);
            ++s;
            b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10u, d});
        }
    }
    setReg(ctx, 4, b);
    return ret(ctx, b);
}
