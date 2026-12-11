// mc2_d 0x1D40 DepConnect(): (port): tells dbcman the port's card is there (DbcConnect with {port, 0, 0}). 1, or
// dbcman's negative result.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1D40, DepConnect)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), i = port - 2;
    const uint32_t l = mod(c, g_links) + i * 0x18;
    st32(c, l + 0x0, port);
    st32(c, l + 0x4, 0);
    st8(c, l + 0x8, 0);
    const uint32_t r = call(c, mod(c, stub::DbcConnect), ld32(c, mod(c, g_depIds) + (i << 2)), l);
    if (static_cast<int32_t>(r) >= 0)
        ret(c, 1);
}
