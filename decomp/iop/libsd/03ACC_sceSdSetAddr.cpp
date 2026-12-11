// libsd 0x3ACC sceSdSetAddr(entry, address): writes a sound RAM address register pair (voice registers 0xC bytes
// apart): address >> 17 to the high one, and (address >> 1) & ~7 to the low one, except for register 0x1D, which
// has the high half only. v0 is left as the last value written, or 0x1D00.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3ACC, sceSdSetAddr)
{
    const uint32_t entry = arg(c, 0), address = arg(c, 1);
    const uint32_t reg = ParamReg(c, entry) + ((entry & 1) << 10) + (entry & 0x3E) * 6;
    st16(c, reg, address >> 17);
    if ((entry & 0xFF00) == 0x1D00)
    {
        c.v0 = 0x1D00;
        return;
    }
    c.v0 = (address >> 1) & 0xFFF8;
    st16(c, reg + 2, c.v0);
}
