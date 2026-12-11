// dbcman 0x1A14 RpcEndDevice(): RPC 0x80001316: data = {socket, result}; result = EndDevice(socket). Returns data (the reply).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1A14, RpcEndDevice)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::EndDevice), ld32(c, data + 0x0)));
    ret(c, data);
}
