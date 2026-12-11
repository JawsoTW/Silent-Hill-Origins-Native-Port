// padman 0x5498 TdSetRecvSize(): stores the reply size of port, slot and returns it (0 for a port above 1).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5498, TdSetRecvSize)
{
    const uint32_t port = arg(c, 0), n = arg(c, 2);
    if (port >= 2)
        return ret(c, 0);
    st32(c, tdAt(c, port, arg(c, 1)) + td::recvSize, n);
    ret(c, n);
}
