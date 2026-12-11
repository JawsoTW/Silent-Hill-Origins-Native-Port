// libsd 0x29A8 AutoDmaOff(unused, coreHalfwords): leaves the core's DMA mode (ATTR bits 4-5 cleared) and switches
// auto-DMA off (ADMAS = 0); coreHalfwords is the core's register offset in halfwords (core << 9). v0 is left as
// ADMAS read back.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x29A8, AutoDmaOff)
{
    const uint32_t offset = arg(c, 1) << 1;
    st16(c, SPU2_ATTR + offset, ld16(c, SPU2_ATTR + offset) & 0xFFCF);
    st16(c, SPU2_ADMAS + offset, 0);
    c.v0 = ld16(c, SPU2_ADMAS + offset);
    st32(c, frame(c, 0x8), c.v0); // a volatile local
}
