// dbcman 0x1C28 RpcSetEeLinkAddr(): RPC 0x80001304: data = {result, EE address}; result = SetEeLinkAddr(address). Returns data.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1C28, RpcSetEeLinkAddr)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x0, call(c, mod(c, fn::SetEeLinkAddr), ld32(c, data + 0x4)));
    ret(c, data);
}
