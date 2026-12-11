// 0x270880 KernelCos(x, y) (newlib __kernel_cos, doubles in a0 / a1, soft-float): fdlibm's k_cos.c, cos(x + y) for
// |x| <= pi/4 with y the tail of x. Done as the game does it with the soft-float helpers: multiply 0x1F76C8, add
// 0x1F7608, subtract 0x1F7660, double -> int 0x1F7CF8. The polynomial constants C6 .. C1 are at 0x6AC8E8.
// Returns the double in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x270880, KernelCos, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull;
    constexpr uint64_t kQuarterPlus = 0x3FD2000000000000ull; // 0.28125
    constexpr uint32_t kConstants = 0x6AC8E8u;              // C6, C5, C4, C3, C2, C1
    const int32_t ix = static_cast<int32_t>(static_cast<uint32_t>(x >> 32) & 0x7FFFFFFFu);

    auto op = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto mul = [&](uint64_t a, uint64_t b) { return op(0x1F76C8u, a, b); };
    auto add = [&](uint64_t a, uint64_t b) { return op(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return op(0x1F7660u, a, b); };
    auto done = [&](uint64_t value) {
        setReg64(ctx, 2, value);
        ctx->pc = reg(ctx, 31);
    };

    if (ix < 0x3E400000)
    {
        setReg64(ctx, 4, x); // (int)x == 0: tiny x, cos = 1
        if (call(rdram, ctx, runtime, 0x1F7CF8u) == 0)
            return done(kOne);
    }
    const uint64_t z = mul(x, x);
    // r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))))
    uint64_t t = mul(z, g.ld64(kConstants));
    for (uint32_t i = 1; i < 6; ++i)
    {
        t = add(t, g.ld64(kConstants + 8u * i));
        t = mul(z, t);
    }
    const uint64_t r = t;

    if (ix < 0x3FD33333) // |x| < 0.3: 1 - (z / 2 - (z * r - x * y))
    {
        const uint64_t halfZ = mul(z, kHalf);
        const uint64_t zr = mul(z, r);
        return done(sub(kOne, sub(halfZ, sub(zr, mul(x, y)))));
    }
    const uint64_t qx = ix > 0x3FE90000 ? kQuarterPlus : static_cast<uint64_t>(static_cast<uint32_t>(ix - 0x00200000)) << 32;
    const uint64_t hz = sub(mul(z, kHalf), qx);
    const uint64_t a = sub(kOne, qx);
    const uint64_t zr = mul(z, r);
    return done(sub(a, sub(hz, sub(zr, mul(x, y)))));
}
