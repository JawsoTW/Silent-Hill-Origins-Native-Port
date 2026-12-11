// libsd 0x3B30 sceSdGetAddr(entry): reads a sound RAM address register pair (high << 17 | low << 1); register 0x1D
// has the high half only (the low bits read as 0x1FFFF). For registers 0x21 and 0x22 (moving addresses) the pair is
// read again, and the second reading used when the high half changed in between.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3B30, sceSdGetAddr)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t reg = ParamReg(c, entry) + ((entry & 1) << 10) + (entry & 0x3E) * 6;
    uint32_t high = ld16(c, reg) << 17, low = 0x1FFFF;
    const uint32_t which = entry & 0xFF00;
    if (which != 0x1D00)
    {
        low = ld16(c, reg + 2) << 1;
        if (which == 0x2100 || which == 0x2200)
        {
            const uint32_t high2 = ld16(c, reg) << 17;
            const uint32_t low2 = ld16(c, reg + 2) << 1;
            if (high != high2 || low == low2)
            {
                high = high2;
                low = low2;
            }
        }
    }
    ret(c, high | low);
}
