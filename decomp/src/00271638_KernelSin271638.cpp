// 0x271638 KernelSin271638(x, y, iy) (C library, __kernel_sin on soft doubles): x and y are doubles in whole
// registers, the arithmetic is the soft-float library (0x1F76C8 multiply, 0x1F7608 add, 0x1F7660 subtract,
// 0x1F7CF8 to int). |x| < 2^-27 returns x when it truncates to 0. Else with z = x*x, v = z*x and
// r = S2 + z*(S3 + z*(S4 + z*(S5 + z*S6))) (constants at 0x6AC9C0..0x6AC9E0):
// iy == 0: x + v*(S1 + z*r) (S1 at 0x6AC9E8); else x - ((z*(y/2 - v*r) - y) - v*S1') (S1' at 0x6AC9F0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x271638, KernelSin271638, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    const uint32_t iy = arg(ctx, 2);
    const auto op = [&](uint32_t fn, uint64_t a, uint64_t b) { // a soft-double library call on whole registers
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const auto mul = [&](uint64_t a, uint64_t b) { return op(0x1F76C8u, a, b); };
    const auto add = [&](uint64_t a, uint64_t b) { return op(0x1F7608u, a, b); };
    const auto sub = [&](uint64_t a, uint64_t b) { return op(0x1F7660u, a, b); };
    const auto k = [&](uint32_t at) { return g.ld64(at); };
    const int32_t hx = static_cast<int32_t>(static_cast<int64_t>(x) >> 32) & 0x7FFFFFFF;
    if (!(0x3E3FFFFF < hx))
    {
        setReg64(ctx, 4, x);
        call(rdram, ctx, runtime, 0x1F7CF8u);
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 2, x);
            return retVoid(ctx);
        }
    }
    const uint64_t z = mul(x, x);
    const uint64_t v = mul(z, x);
    uint64_t r = add(mul(z, k(0x6AC9C0u)), k(0x6AC9C8u));
    r = add(mul(z, r), k(0x6AC9D0u));
    r = add(mul(z, r), k(0x6AC9D8u));
    r = add(mul(z, r), k(0x6AC9E0u));
    uint64_t result;
    if (iy == 0)
    {
        const uint64_t t = add(mul(z, r), k(0x6AC9E8u));
        result = add(x, mul(v, t));
    }
    else
    {
        const uint64_t half = mul(y, 0x3FE0000000000000ull);
        const uint64_t inner = sub(half, mul(v, r));
        const uint64_t outer = sub(mul(z, inner), y);
        result = sub(x, sub(outer, mul(v, k(0x6AC9F0u))));
    }
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
