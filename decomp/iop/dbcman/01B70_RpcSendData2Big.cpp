// dbcman 0x1B70 RpcSendData2Big(): RPC 0x8000131E/0x8000131F (thread 3 servers): like RpcSendData2 (result at +0x8C) when the EE sent at most 0x90 bytes;
// otherwise only prints "buffer over". Returns data.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1B70, RpcSendData2Big)
{
    frame(c, 0x18);
    const uint32_t data = arg(c, 1), size = arg(c, 2);
    if (size <= 0x90)
        st32(c, data + 0x8C, call(c, mod(c, fn::SendData2), ld32(c, data + 0x0), ld32(c, data + 0x4), data + 0x8, data + 0xC));
    else
        call(c, mod(c, stub::Kprintf), mod(c, s_send2Over), size, 0x90);
    ret(c, data);
}
