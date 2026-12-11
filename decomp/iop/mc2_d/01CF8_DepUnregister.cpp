// mc2_d 0x1CF8 DepUnregister(): (port): unregisters the port's dep from dbcman and forgets its id (-1).
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1CF8, DepUnregister)
{
    frame(c, 0x18);
    const uint32_t id = mod(c, g_depIds) + ((arg(c, 0) - 2) << 2);
    call(c, mod(c, stub::DbcUnregisterDep), ld32(c, id));
    st32(c, id, 0xFFFFFFFF);
}
