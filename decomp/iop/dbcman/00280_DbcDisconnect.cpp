// dbcman 0x0280 DbcDisconnect(): library entry: the device of dep depNo went away. Its socket (if any) is marked unlinked for the
// EE, and the dep goes back to registered. Returns 1, or -12 when the dep was not attached.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0280, DbcDisconnect)
{
    frame(c, 0x18);
    const uint32_t depNo = arg(c, 0);
    call(c, mod(c, fn::DebugPrint), mod(c, s_disconnect), depNo);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), depNo));
    if (s >= 0)
    {
        st32(c, eeLink(c, s), 0);
        call(c, mod(c, fn::SendLinkTable));
    }
    ret(c, call(c, mod(c, fn::DepDetach), depNo) == 1 ? 1 : static_cast<uint32_t>(-12));
}
