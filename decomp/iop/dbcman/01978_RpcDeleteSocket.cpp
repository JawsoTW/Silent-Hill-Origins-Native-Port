// dbcman 0x1978 RpcDeleteSocket(): RPC 0x80001302: data = {socket, result}; result = DeleteSocket(socket). Returns data (the reply).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1978, RpcDeleteSocket)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::DeleteSocket), ld32(c, data + 0x0)));
    ret(c, data);
}
