// dbcman 0x1EC4 RpcThread3(): threads 3 and 4 (i = 0, 1): serve RPC 0x8000131E + i (RpcSendData2Big, 0x90-byte buffers) forever.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1EC4, RpcThread3)
{
    const uint32_t i = arg(c, 0);
    frame(c, 0x30);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, s_sifNotInit));
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t tid = call(c, mod(c, stub::GetThreadId));
    const uint32_t qd = mod(c, g_rpcQueue3) + i * 0x18;
    call(c, mod(c, stub::sceSifSetRpcQueue), qd, tid);
    call(c, mod(c, stub::sceSifRegisterRpc), mod(c, g_rpcServer3) + i * 0x44, 0x8000131Eu + i, mod(c, fn::RpcSendData2Big),
         mod(c, g_rpcBuffer3) + i * 0x90, 0, 0, qd);
    call(c, mod(c, stub::sceSifRpcLoop), qd);
}
