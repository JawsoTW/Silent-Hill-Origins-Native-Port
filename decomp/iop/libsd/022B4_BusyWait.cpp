// libsd 0x22B4 BusyWait(): a fixed delay: 120 rounds of multiplying a volatile local by 13. v0 is left 0.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x22B4, BusyWait)
{
    const uint32_t local = frame(c, 0x8); // {int i; int x;}
    st32(c, local + 4, 0xD);
    st32(c, local, 0);
    while (static_cast<int32_t>(ld32(c, local)) < 0x78)
    {
        st32(c, local + 4, ld32(c, local + 4) * 13);
        st32(c, local, ld32(c, local) + 1);
    }
    c.v0 = 0;
}
