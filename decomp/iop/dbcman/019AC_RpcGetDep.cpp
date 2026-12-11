// dbcman 0x19AC RpcGetDep(): RPC 0x80001303: data = {socket, result}; result = GetDepOfSocket(socket). Returns data (the reply).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x19AC, RpcGetDep)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::GetDepOfSocket), ld32(c, data + 0x0)));
    ret(c, data);
}
