// 0x31F3B8 __ieee754_log10 (x as a 64-bit double in a0) (newlib e_log10.c, soft-float calls: __muldf3 0x1F76C8, __adddf3 0x1F7608,
// __floatsidf 0x1F7C40, __ieee754_log 0x31EDA0): +-0 gives -inf (the double at 0x6B2340), a negative x gives 0 (the bits,
// not newlib's NaN), subnormals are scaled by 2^54, inf / NaN give x + x; else k = exponent, i = k < 0, x gets exponent
// 0x3FF - i and the result is k' * log10_2lo + ivln10 * log(x) + k' * log10_2hi, k' = k + i
#include "decomp_d.h"

PS2X_DECOMP(0x31F3B8, __ieee754_log10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t x = reg64(ctx, 4);
    int32_t hx = static_cast<int32_t>(x >> 32);
    const int32_t lx = static_cast<int32_t>(x);
    int32_t k = 0;
    auto mul = [&](uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, 0x1F76C8u);
        return reg64(ctx, 2);
    };
    auto add = [&](uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, 0x1F7608u);
        return reg64(ctx, 2);
    };
    if (hx < 0x00100000)
    {
        if (((hx & 0x7FFFFFFF) | lx) == 0)
        {
            setReg64(ctx, 2, g.ld64(0x6B2340u)); // -inf
            retVoid(ctx);
            return;
        }
        if (hx < 0)
        {
            ret(ctx, 0);
            return;
        }
        k = -54;
        x = mul(x, 0x4350000000000000ull); // two54
        hx = static_cast<int32_t>(x >> 32);
    }
    if (hx > 0x7FEFFFFF)
    {
        add(x, x);
        retVoid(ctx);
        return;
    }
    k += (hx >> 20) - 1023;
    const uint32_t i = static_cast<uint32_t>(k) >> 31;
    hx = (hx & 0x000FFFFF) | static_cast<int32_t>((0x3FFu - i) << 20);
    setReg(ctx, 4, static_cast<uint32_t>(k) + i);
    jal(rdram, ctx, runtime, 0x1F7C40u);
    const uint64_t y = reg64(ctx, 2);
    x = (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(hx)) << 32);
    setReg64(ctx, 4, x);
    jal(rdram, ctx, runtime, 0x31EDA0u);
    const uint64_t logx = reg64(ctx, 2);
    const uint64_t low = mul(y, 0x3D59FEF311F12B36ull);           // log10_2lo
    const uint64_t z = add(low, mul(logx, 0x3FDBCB7B1526E50Eull)); // ivln10
    add(z, mul(y, 0x3FD34413509F6000ull));                         // log10_2hi
    retVoid(ctx);
}
