// libsd 0x0110 SetEffectRegisterPair(core, reg, value): writes a sound RAM address register pair of the core
// (reg is a halfword index from the core's registers): value * 4 split into the high halfword, then the low.
// v0 is left holding the high halfword.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x0110, SetEffectRegisterPair)
{
    const uint32_t core = arg(c, 0), reg = arg(c, 1), value = arg(c, 2) << 2;
    const uint32_t at = ((core << 9) + reg) * 2 + spu2(c);
    st16(c, at, value >> 16);
    st16(c, at + 2, value);
    c.v0 = value >> 16;
}
