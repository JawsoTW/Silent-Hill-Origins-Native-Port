// dbcman 0x1B34 RpcSetWorkData(): RPC 0x8000131A: data = {socket, a, buffers at +8 and +0xC}, result at +0x8C = SetWorkData(socket, a, data+8,
// data+0xC). Returns data.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1B34, RpcSetWorkData)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x8C, call(c, mod(c, fn::SetWorkData), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0xC));
    ret(c, data);
}
