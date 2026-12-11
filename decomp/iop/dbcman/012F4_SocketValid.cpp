// dbcman 0x12F4 SocketValid(): 1 when i is a socket number (0-15) and that socket is open, else 0.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x12F4, SocketValid)
{
    const uint32_t i = arg(c, 0);
    if (i >= COUNT)
        return ret(c, 0);
    ret(c, static_cast<int32_t>(ld32(c, sockAt(c, i) + sock::state)) > 0 ? 1 : 0);
}
