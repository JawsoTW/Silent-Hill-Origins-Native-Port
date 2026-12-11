// dbcman 0x1BCC RpcSendData3(): RPC 0x8000131C (thread 2 server): like RpcSendData2 (result at +0x208C) when the EE sent at most 0x2090 bytes;
// otherwise only prints "buffer over". Returns data.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1BCC, RpcSendData3)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1), size = arg(c, 2);
    if (size <= 0x2090)
        st32(c, data + 0x208C, call(c, mod(c, fn::SendData2), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0xC));
    else
        call(c, mod(c, stub::Kprintf), mod(c, s_send3Over), size, 0x2090);
    ret(c, data);
}
