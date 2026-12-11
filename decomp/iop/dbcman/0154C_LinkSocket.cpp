// dbcman 0x154C LinkSocket(): links just-opened socket sockNo (wish = its wish list) to the first attached, unlinked dep that
// matches, in the first free link entry. Returns 1, or 0 when the table is full, no dep matches, or the dep could not
// be marked linked.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x154C, LinkSocket)
{
    frame(c, 0x20);
    const uint32_t sockNo = arg(c, 0), wish = arg(c, 1);
    int32_t free = -1;
    for (uint32_t i = 0; i < COUNT; ++i)
        if (lds16(c, linkSock(c, i)) < 0)
        {
            free = static_cast<int32_t>(i);
            break;
        }
    if (free == -1)
        return ret(c, 0);
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepFindFree), wish));
    if (d < 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::DepSetLinked), d) != 1)
        return ret(c, 0);
    st16(c, linkDep(c, free), d);
    st16(c, linkSock(c, free), sockNo);
    ret(c, 1);
}
