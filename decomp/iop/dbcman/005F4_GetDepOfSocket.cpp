// dbcman 0x05F4 GetDepOfSocket(): (RPC 0x80001303) the dep linked to socket s, or -12.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x05F4, GetDepOfSocket)
{
    frame(c, 0x18);
    const int32_t d = static_cast<int32_t>(call(c, mod(c, fn::DepOfSocket), arg(c, 0)));
    ret(c, d < 0 ? static_cast<uint32_t>(-12) : static_cast<uint32_t>(d));
}
