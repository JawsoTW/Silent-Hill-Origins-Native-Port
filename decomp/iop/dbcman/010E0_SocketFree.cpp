// dbcman 0x10E0 SocketFree(): closes socket i, unlinking it first when linked. Returns 1, or -1 when it was not open.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x10E0, SocketFree)
{
    frame(c, 0x18);
    const uint32_t i = arg(c, 0);
    const uint32_t s = sockAt(c, i);
    const int32_t state = static_cast<int32_t>(ld32(c, s + sock::state));
    if (state <= 0)
        return ret(c, static_cast<uint32_t>(-1));
    if (state >= 2)
        call(c, mod(c, fn::UnlinkSocket), i);
    st32(c, s + sock::state, 0);
    ret(c, 1);
}
