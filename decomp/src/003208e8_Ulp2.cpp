// 0x3208E8 Ulp2(x): the math library's own copy of ulp() (see 0x2A03F8 Ulp): one unit in the last place of the
// double x (64-bit a0), returned in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3208E8, Ulp2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t hi = static_cast<uint32_t>(reg64(ctx, 4) >> 32);
    const int32_t l = static_cast<int32_t>((hi & 0x7FF00000u) + 0xFCC00000u); // exponent - 52
    uint64_t d;
    if (l > 0)
        d = static_cast<uint64_t>(static_cast<uint32_t>(l)) << 32;
    else
    {
        int32_t k = -l >> 20;
        if (k < 20)
            d = static_cast<uint64_t>(0x80000u >> k) << 32;
        else
        {
            k -= 20;
            d = k < 31 ? 1u << (31 - k) : 1u;
        }
    }
    setReg64(ctx, 2, d);
    retVoid(ctx);
}
