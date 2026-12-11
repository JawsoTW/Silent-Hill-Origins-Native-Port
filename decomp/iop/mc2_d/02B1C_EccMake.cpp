// mc2_d 0x2B1C EccMake(): (data, size, on): when on is nonzero, writes the ECC of each 128 bytes after the data: 3 bytes
// (column parity, then the line parity as two 7-bit halves).
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2B1C, EccMake)
{
    uint32_t p = arg(c, 0);
    int32_t size = static_cast<int32_t>(arg(c, 1));
    if (arg(c, 2) == 0 || size <= 0)
        return;
    uint32_t out = p + size;
    do
    {
        uint32_t col = 0, lineA = 0, lineB = 0;
        for (uint32_t i = 0; i < 0x80; ++i)
        {
            const uint32_t v = ld8(c, mod(c, g_eccTable) + ld8(c, p++));
            col ^= v;
            if (v & 0x80)
            {
                lineA ^= ~i;
                lineB ^= i;
            }
        }
        st8(c, out++, ~col & 0x77);
        st8(c, out++, ~lineA & 0x7F);
        const uint32_t last = ~lineB & 0x7F;
        st8(c, out++, last);
        ret(c, last);
        size -= 0x80;
    } while (size > 0);
}
