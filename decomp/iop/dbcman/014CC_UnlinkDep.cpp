// dbcman 0x14CC UnlinkDep(): removes the link entry of dep depNo and marks its socket open again. Returns 1, or 0 when the dep
// was not linked.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x14CC, UnlinkDep)
{
    frame(c, 0x20);
    const uint32_t depNo = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        if (static_cast<uint32_t>(static_cast<int32_t>(lds16(c, linkDep(c, i)))) != depNo)
            continue;
        call(c, mod(c, fn::SocketSetUnlinked), static_cast<int32_t>(lds16(c, linkSock(c, i))));
        st16(c, linkDep(c, i), 0xFFFF);
        st16(c, linkSock(c, i), 0xFFFF);
        return ret(c, 1);
    }
    ret(c, 0);
}
