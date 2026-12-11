// 0x320110 hi0bits (x): newlib mprec's __hi0bits: the number of leading zero bits of x (32 for 0). As in the game the tests are
// on the 64-bit register (the first one sees x's upper half too, the shifts make 32-bit values)
#include "decomp_d.h"

PS2X_DECOMP(0x320110, hi0bits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    uint64_t x = reg64(ctx, 4);
    auto shiftLeft = [](uint64_t v, int n) { return sext(static_cast<uint32_t>(v) << n); }; // sll
    uint32_t zeros = 0;
    if ((x & 0xFFFFFFFFFFFF0000ull) == 0)
    {
        zeros = 16;
        x = shiftLeft(x, 16);
    }
    if ((x & 0xFFFFFFFFFF000000ull) == 0)
    {
        zeros += 8;
        x = shiftLeft(x, 8);
    }
    if ((x & 0xFFFFFFFFF0000000ull) == 0)
    {
        zeros += 4;
        x = shiftLeft(x, 4);
    }
    if ((x & 0xFFFFFFFFC0000000ull) == 0)
    {
        zeros += 2;
        x = shiftLeft(x, 2);
    }
    if (static_cast<int64_t>(x) >= 0)
    {
        ++zeros;
        if ((x & 0x40000000u) == 0)
        {
            ret(ctx, 32);
            return;
        }
    }
    ret(ctx, zeros);
}
