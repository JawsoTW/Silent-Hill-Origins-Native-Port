// dbcman 0x0A1C DepFree(): frees dep i, unlinking it from its socket first when linked. Returns 1, or -1 when it was free.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0A1C, DepFree)
{
    frame(c, 0x18);
    const uint32_t i = arg(c, 0);
    const uint32_t d = depAt(c, i);
    const int32_t state = static_cast<int32_t>(ld32(c, d + dep::state));
    if (state <= 0)
        return ret(c, static_cast<uint32_t>(-1));
    if (state >= 3)
        call(c, mod(c, fn::UnlinkDep), i);
    st32(c, d + dep::state, 0);
    ret(c, 1);
}
