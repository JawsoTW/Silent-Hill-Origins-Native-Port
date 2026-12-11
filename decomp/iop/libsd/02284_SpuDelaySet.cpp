// libsd 0x2284 SpuDelaySet(core): sets bits 24-27 of the core's SSBUS delay register (0xBF801014, core 1 at
// 0xBF801414) to 2. v0 is left holding the value written.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x2284, SpuDelaySet)
{
    const uint32_t reg = 0xBF801014u + (arg(c, 0) << 10);
    c.v0 = (ld32(c, reg) & 0xF0FFFFFFu) | 0x02000000u;
    st32(c, reg, c.v0);
}
