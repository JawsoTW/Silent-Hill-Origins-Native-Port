// dbcman 0x1940 RpcCreateSocket(): RPC 0x80001301: data = {wish list (0x24 bytes), result, buf0, buf1}; result = CreateSocket.
// Returns data (the reply).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1940, RpcCreateSocket)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x24, call(c, mod(c, fn::CreateSocket), data, ld32(c, data + 0x28), ld32(c, data + 0x2C)));
    ret(c, data);
}
