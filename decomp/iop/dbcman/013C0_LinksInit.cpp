// dbcman 0x13C0 LinksInit(): empties the link table (socket and dep -1 in all 16 entries).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x13C0, LinksInit)
{
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        st16(c, linkSock(c, i), 0xFFFF);
        st16(c, linkDep(c, i), 0xFFFF);
    }
    ret(c, COUNT * 4); // left in v0 by the loop's offset
}
