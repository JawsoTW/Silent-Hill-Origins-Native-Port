// dbcman 0x07D0 SendData2(): (RPC 0x80001319 and the big-buffer servers) SendData2(s, a, b, c): passes the three values on to dep function 5 of the device linked to
// socket s and returns its result; -22 when the socket is not open, -23 when it is not linked.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x07D0, SendData2)
{
    frame(c, 0x28);
    const uint32_t s = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    if (call(c, mod(c, fn::SocketValid), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-23));
    call(c, mod(c, fn::DepSendData2), d, a1, a2, a3);
}
