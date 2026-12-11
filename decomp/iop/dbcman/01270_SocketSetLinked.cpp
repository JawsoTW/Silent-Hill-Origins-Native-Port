// dbcman 0x1270 SocketSetLinked(): marks open socket i linked (state 1 -> 2). Returns 1, or 0 when it was not just open.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1270, SocketSetLinked)
{
    const uint32_t s = sockAt(c, arg(c, 0));
    if (ld32(c, s + sock::state) != 1)
        return ret(c, 0);
    st32(c, s + sock::state, 2);
    ret(c, 1);
}
