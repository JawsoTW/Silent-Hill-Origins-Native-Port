// libsd 0x3A94 sceSdGetSwitch(entry): reads a per-voice switch register pair (low | high << 16).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3A94, sceSdGetSwitch)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t reg = ParamReg(c, entry) + ((entry & 1) << 10);
    const uint32_t low = ld16(c, reg);
    ret(c, low | (ld16(c, reg + 2) << 16));
}
