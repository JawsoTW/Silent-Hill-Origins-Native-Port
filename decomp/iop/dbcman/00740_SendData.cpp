// dbcman 0x0740 SendData(): (RPC 0x80001318) SendData(s, a, b, c, d, e): passes the five values on to dep function 4 of the
// device linked to socket s and returns its result; -22 when the socket is not open, -23 when it is not linked.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0740, SendData)
{
    frame(c, 0x30);
    const uint32_t s = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3), a4 = arg(c, 4), a5 = arg(c, 5);
    if (call(c, mod(c, fn::SocketValid), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-23));
    call(c, mod(c, fn::DepSendData), d, a1, a2, a3, a4, a5);
}
