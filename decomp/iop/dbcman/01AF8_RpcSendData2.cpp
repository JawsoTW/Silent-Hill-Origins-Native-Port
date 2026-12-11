// dbcman 0x1AF8 RpcSendData2(): RPC 0x80001319: data = {socket, a, buffers at +8 and +0xC}, result at +0x8C = SendData2(socket, a, data+8,
// data+0xC). Returns data.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1AF8, RpcSendData2)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x8C, call(c, mod(c, fn::SendData2), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0xC));
    ret(c, data);
}
