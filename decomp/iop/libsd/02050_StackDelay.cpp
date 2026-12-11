// libsd 0x2050 StackDelay(): a short delay: writes 0 to a stack word (a volatile local) four times. v0 untouched.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x2050, StackDelay)
{
    const uint32_t local = frame(c, 0x8);
    for (int i = 0; i < 4; ++i)
        st32(c, local, 0);
}
