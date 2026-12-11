// dbcman 0x1AAC RpcSendData(): RPC 0x80001318: data = {socket, a, then buffers at +8, +0xC, +0x10, +0x90}, result at +0x110 =
// SendData(socket, a, data+8, data+0x10, data+0xC, data+0x90). Returns data.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1AAC, RpcSendData)
{
    frame(c, 0x20);
    const uint32_t data = arg(c, 1);
    st32(c, data + 0x110, call(c, mod(c, fn::SendData), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0x10,
                               data + 0xC, data + 0x90));
    ret(c, data);
}
