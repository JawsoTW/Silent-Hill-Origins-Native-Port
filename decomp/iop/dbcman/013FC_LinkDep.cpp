// dbcman 0x13FC LinkDep(): links just-attached dep depNo (ids = its {id1, id2}, where = its {port, slot, ...}) to the first open
// socket that wants it, in the first free link entry. Returns 1, or 0 when the table is full, no socket wants it, or
// the socket could not be marked linked.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x13FC, LinkDep)
{
    frame(c, 0x20);
    const uint32_t depNo = arg(c, 0), ids = arg(c, 1), where = arg(c, 2);
    int32_t free = -1;
    for (uint32_t i = 0; i < COUNT; ++i)
        if (lds16(c, linkSock(c, i)) < 0)
        {
            free = static_cast<int32_t>(i);
            break;
        }
    if (free == -1)
        return ret(c, 0);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketFindFree), ids, where));
    if (s < 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::SocketSetLinked), s) != 1)
        return ret(c, 0);
    st16(c, linkDep(c, free), depNo);
    st16(c, linkSock(c, free), s);
    ret(c, 1);
}
