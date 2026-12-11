// dbcman 0x1340 PrintLinkTable(): prints the used entries of the link table (not called by anything in the module). The row label says
// "dep_num:%d socket_num:%d" but is given the socket first, then the dep.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1340, PrintLinkTable)
{
    frame(c, 0x18);
    call(c, mod(c, stub::printf), mod(c, s_linkTableHead));
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const int32_t s = lds16(c, linkSock(c, i));
        if (s < 0)
            continue;
        call(c, mod(c, stub::printf), mod(c, s_linkTableRow), i, s, static_cast<int32_t>(lds16(c, linkDep(c, i))));
    }
    call(c, mod(c, stub::printf), mod(c, s_linkTableEnd));
}
