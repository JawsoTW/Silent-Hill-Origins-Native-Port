// mc2_d 0x31B0 FindPort(): (id, port, slot): the port whose dep has this dbcman id: *port = 2 or 3, *slot = 0, 1. 0 when
// neither has it.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x31B0, FindPort)
{
    for (uint32_t i = 0; i < 2; ++i)
        if (arg(c, 0) == ld32(c, mod(c, g_depIds) + i * 4))
        {
            st32(c, arg(c, 1), i + 2);
            st32(c, arg(c, 2), 0);
            return ret(c, 1);
        }
    ret(c, 0);
}
