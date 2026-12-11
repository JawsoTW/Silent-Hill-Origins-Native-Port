// dbcman 0x1A48 RpcGetStatus(): RPC 0x80001317: data = {socket, result}; result = GetStatus(socket). Returns data (the reply).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1A48, RpcGetStatus)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::GetStatus), ld32(c, data + 0x0)));
    ret(c, data);
}
