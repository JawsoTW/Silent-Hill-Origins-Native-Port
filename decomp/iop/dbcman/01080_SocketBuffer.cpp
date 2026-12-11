// dbcman 0x1080 SocketBuffer(): EE buffer `which` (0 or 1) of open socket i, or 0 (after a compiled-out debug print) when the socket
// is not open.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1080, SocketBuffer)
{
    frame(c, 0x18);
    const uint32_t s = sockAt(c, arg(c, 0));
    if (static_cast<int32_t>(ld32(c, s + sock::state)) > 0)
        return ret(c, ld32(c, s + sock::buf0 + arg(c, 1) * 4));
    call(c, mod(c, fn::DebugPrint2), mod(c, s_noBuffer));
    ret(c, 0);
}
