// libsd 0x40A0 sceSdGetCoreAttr(entry): reads a core attribute of core entry & 1. entry & 0xE: 2 effects on
// (ATTR bit 7), 4 IRQ on (bit 6), 6 mute (bit 14), 8 noise clock (bits 8-13), 0xA the S/PDIF mode last set;
// anything else 0.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x40A0, sceSdGetCoreAttr)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t attr = ld16(c, SPU2_ATTR + ((entry & 1) << 10));
    uint32_t value;
    switch (entry & 0xE)
    {
    case 2: value = (attr >> 7) & 1; break;
    case 4: value = (attr >> 6) & 1; break;
    case 6: value = (attr >> 14) & 1; break;
    case 8: value = (attr >> 8) & 0x3F; break;
    case 0xA: value = ld32(c, mod(c, g_spdifMode)); break;
    default: value = 0; break;
    }
    ret(c, value & 0xFFFF);
}
