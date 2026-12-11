// libsd 0x1100 EffectAreaEnd(core): the last byte address of the core's reverb work area: its end-address register
// (0xBF90033C + 0x400 per core, read directly) << 17 | 0x1FFFF.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1100, EffectAreaEnd)
{
    const uint32_t core = arg(c, 0);
    ret(c, static_cast<uint32_t>(ld16(c, 0xBF90033Cu + (core << 10))) << 17 | 0x1FFFF);
}
