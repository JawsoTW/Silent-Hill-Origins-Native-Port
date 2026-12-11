// dbcman 0x05A4 DeleteSocket(): (RPC 0x80001302) closes socket s (unlinking it) and sends the EE's link table. Returns 1, or -22
// when the socket was not open.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x05A4, DeleteSocket)
{
    frame(c, 0x18);
    const uint32_t s = arg(c, 0);
    if (call(c, mod(c, fn::SocketFree), s) != 1)
        return ret(c, static_cast<uint32_t>(-22));
    st32(c, eeLink(c, s), 0);
    call(c, mod(c, fn::SendLinkTable));
    ret(c, 1);
}
