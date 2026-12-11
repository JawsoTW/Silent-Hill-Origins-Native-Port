// dbcman 0x08D0 SetEeLinkAddr(): (RPC 0x80001304) the EE says where its link table is; it is sent at once. Returns 1.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x08D0, SetEeLinkAddr)
{
    frame(c, 0x18);
    st32(c, mod(c, g_eeLinkAddr), arg(c, 0));
    call(c, mod(c, fn::SendLinkTable));
    ret(c, 1);
}
