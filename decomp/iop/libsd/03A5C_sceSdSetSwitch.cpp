// libsd 0x3A5C sceSdSetSwitch(entry, value): writes a 24-bit per-voice switch of core entry & 1 (key on/off, ...):
// a register pair, low 16 bits then bits 16-23. v0 is left as the high register's address.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3A5C, sceSdSetSwitch)
{
    const uint32_t entry = arg(c, 0), value = arg(c, 1);
    const uint32_t reg = ParamReg(c, entry) + ((entry & 1) << 10);
    st16(c, reg, value);
    st16(c, reg + 2, (value >> 16) & 0xFF);
    c.v0 = reg + 2;
}
