// libsd 0x225C SpuDelayClear(core): clears bits 24-27 of the core's SSBUS delay register (0xBF801014, core 1 at
// 0xBF801414). v0 is left holding the value written.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x225C, SpuDelayClear)
{
    const uint32_t reg = 0xBF801014u + (arg(c, 0) << 10);
    c.v0 = ld32(c, reg) & 0xF0FFFFFFu;
    st32(c, reg, c.v0);
}
