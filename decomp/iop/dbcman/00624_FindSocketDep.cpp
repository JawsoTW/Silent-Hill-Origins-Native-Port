// dbcman 0x0624 FindSocketDep(): (RPC 0x8000131D) which socket uses the device on a port and slot: the wish list is set to "match
// port and slot" (flags = 2) and the first attached dep that matches is looked up. Returns its socket number, -12 when
// no device is there, or -22 when no socket is linked to it.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0624, FindSocketDep)
{
    frame(c, 0x18);
    const uint32_t wish = arg(c, 0);
    st32(c, wish, 2);
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepFind), wish));
    if (d < 0)
        return ret(c, static_cast<uint32_t>(-12));
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), d));
    ret(c, s < 0 ? static_cast<uint32_t>(-22) : static_cast<uint32_t>(s));
}
