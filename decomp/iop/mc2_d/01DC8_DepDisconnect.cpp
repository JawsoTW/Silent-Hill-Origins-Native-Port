// mc2_d 0x1DC8 DepDisconnect(): (port): tells dbcman the port's card is gone.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1DC8, DepDisconnect)
{
    frame(c, 0x18);
    call(c, mod(c, stub::DbcDisconnect), ld32(c, mod(c, g_depIds) + ((arg(c, 0) - 2) << 2)));
}
