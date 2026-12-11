// dbcman 0x1C5C RpcGetModVersion(): RPC 0x80001363: data = {result}; result = the module version. Returns data.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1C5C, RpcGetModVersion)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x0, call(c, mod(c, fn::GetModVersion)));
    ret(c, data);
}
