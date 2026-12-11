// dbcman 0x054C CreateSocket(): (RPC 0x80001301) opens a socket for the EE (info = the wish list, buf0/buf1 = its EE buffers). If
// a matching device is already there it is linked at once and the EE's link table is sent. Returns the socket
// number, or -21 when all 16 are open.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x054C, CreateSocket)
{
    frame(c, 0x18);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketAlloc), c.a[0], c.a[1], c.a[2], c.a[3]));
    if (s < 0)
        return ret(c, static_cast<uint32_t>(-21));
    if (static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), s)) >= 0)
    {
        st32(c, eeLink(c, s), 1);
        call(c, mod(c, fn::SendLinkTable));
    }
    ret(c, s);
}
