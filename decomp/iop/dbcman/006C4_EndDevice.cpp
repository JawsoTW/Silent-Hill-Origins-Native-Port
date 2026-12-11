// dbcman 0x06C4 EndDevice(): (RPC 0x80001316) calls dep function 1 of the device linked to socket s. Returns 1, -22 when the socket is
// not open, or -23 when it is not linked.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x06C4, EndDevice)
{
    frame(c, 0x18);
    const uint32_t s = arg(c, 0);
    if (call(c, mod(c, fn::SocketValid), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-23));
    call(c, mod(c, fn::DepEnd), d);
    ret(c, 1);
}
