// dbcman 0x12B0 SocketSetUnlinked(): marks linked socket i open again (state 2 -> 1). Returns 1, or 0 when it was not linked.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x12B0, SocketSetUnlinked)
{
    const uint32_t s = sockAt(c, arg(c, 0));
    if (static_cast<int32_t>(ld32(c, s + sock::state)) < 2)
        return ret(c, 0);
    st32(c, s + sock::state, 1);
    ret(c, 1);
}
