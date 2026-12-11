// dbcman 0x1E2C RpcThread2(): thread 2: serves RPC 0x8000131C (RpcSendData3, 0x2090-byte buffer) forever.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1E2C, RpcThread2)
{
    frame(c, 0x28);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, s_sifNotInit));
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t qd = mod(c, g_rpcQueue2);
    call(c, mod(c, stub::sceSifSetRpcQueue), qd, call(c, mod(c, stub::GetThreadId)));
    call(c, mod(c, stub::sceSifRegisterRpc), mod(c, g_rpcServer2), 0x8000131Cu, mod(c, fn::RpcSendData3),
         mod(c, g_rpcBuffer2), 0, 0, qd);
    call(c, mod(c, stub::sceSifRpcLoop), qd);
}
