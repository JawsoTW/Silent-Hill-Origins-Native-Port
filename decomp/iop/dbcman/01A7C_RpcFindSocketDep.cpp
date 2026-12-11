// dbcman 0x1A7C RpcFindSocketDep(): RPC 0x8000131D: data = {?, result, wish list}; result = FindSocketDep(wish list). Returns data.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1A7C, RpcFindSocketDep)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x4, call(c, mod(c, fn::FindSocketDep), data + 0x8));
    ret(c, data);
}
