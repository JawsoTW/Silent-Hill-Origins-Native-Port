// dbcman 0x01BC DbcConnect(): library entry: the driver says a device is now there for dep depNo (info = {port, slot, ?, name[16]}).
// The dep is attached and linked to a waiting socket that wants it, if there is one; then the EE's link table is
// sent again. Returns 1, or -99 ("PANIC") when the dep was not registered or already attached.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x01BC, DbcConnect)
{
    frame(c, 0x20);
    const uint32_t depNo = arg(c, 0), info = arg(c, 1);
    call(c, mod(c, fn::DebugPrint), mod(c, s_connect), depNo);
    const uint32_t r = call(c, mod(c, fn::DepAttach), depNo, info);
    if (r != 1)
    {
        call(c, mod(c, fn::DebugPrint), mod(c, s_panic));
        return ret(c, static_cast<uint32_t>(-99));
    }
    const int32_t s = static_cast<int32_t>(call(c, mod(c, fn::SocketOfDep), depNo));
    if (s < 0)
    {
        call(c, mod(c, fn::DebugPrint), mod(c, s_connectNoLink));
        return ret(c, 1);
    }
    call(c, mod(c, fn::DebugPrint), mod(c, s_connectLink));
    st32(c, eeLink(c, s), r);
    call(c, mod(c, fn::SendLinkTable));
    ret(c, 1);
}
