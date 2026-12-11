// rwa 0x59F4 MulTo64(uint32_t a, uint32_t b, uint32_t *hi, uint32_t *lo): the 64-bit product a * b by shift and
// add, keeping 31-bit halves (the R3000 has no add-with-carry): b and the running sum are each held as
// high * 2^31 + low.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x59F4, MulTo64)
{
    uint32_t a = arg(c, 0), b = arg(c, 1);
    uint32_t sumLow = 0, sumHigh = 0, bHigh = 0;
    // one bit of a: b moves its top bit into bHigh, then is added in when the bit is set
    auto step = [&]() {
        bHigh <<= 1;
        if (b & 0x80000000u)
        {
            bHigh |= 1;
            b &= 0x7FFFFFFFu;
        }
        if (a & 1)
        {
            sumLow += b;
            sumHigh += bHigh;
            if (sumLow & 0x80000000u)
            {
                sumLow &= 0x7FFFFFFFu;
                sumHigh += 1;
            }
        }
    };
    while (a & ~1u)
    {
        step();
        a >>= 1;
        b <<= 1;
    }
    step();
    sumLow |= sumHigh << 31;
    st32(c, arg(c, 2), sumHigh >> 1);
    st32(c, arg(c, 3), sumLow);
}
