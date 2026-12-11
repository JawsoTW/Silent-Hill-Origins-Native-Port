// dbcman 0x16E0 SocketOfDep(): the socket linked to dep n (from the link table), or -1.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x16E0, SocketOfDep)
{
    const uint32_t n = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
        if (static_cast<uint32_t>(static_cast<int32_t>(lds16(c, linkDep(c, i)))) == n)
            return ret(c, static_cast<int32_t>(lds16(c, linkSock(c, i))));
    ret(c, static_cast<uint32_t>(-1));
}
