// dbcman 0x0F20 SocketsInit(): marks all 16 sockets free.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0F20, SocketsInit)
{
    for (int32_t i = COUNT - 1; i >= 0; --i)
        st32(c, sockAt(c, i) + sock::state, 0);
    ret(c, static_cast<uint32_t>(-0x30)); // left in v0 by the loop's offset counter
}
