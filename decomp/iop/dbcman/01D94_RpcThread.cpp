// dbcman 0x1D94 RpcThread(): thread 1: starts SIF if nobody has yet, then serves RPC 0x80001300 (RpcDispatch, 0x90-byte buffer) forever.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1D94, RpcThread)
{
    frame(c, 0x28);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, s_sifNotInit));
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t qd = mod(c, g_rpcQueue);
    call(c, mod(c, stub::sceSifSetRpcQueue), qd, call(c, mod(c, stub::GetThreadId)));
    call(c, mod(c, stub::sceSifRegisterRpc), mod(c, g_rpcServer), 0x80001300u, mod(c, fn::RpcDispatch), mod(c, g_rpcBuffer),
         0, 0, qd);
    call(c, mod(c, stub::sceSifRpcLoop), qd);
}
