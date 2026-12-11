// sdrdrv 0x04E0 SdrMainThread(): the RPC server thread. Registers server 0x80000701 (SdrRpcDispatch, 0x40-byte
// buffer g_rpcBuffer) on its own queue, clears the 16 user command functions and serves calls forever
// (sceSifRpcLoop does not return). Returns 0.
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x04E0, SdrMainThread)
{
    frame(c, 0x28);
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t self = call(c, mod(c, stub::GetThreadId));
    call(c, mod(c, stub::sceSifSetRpcQueue), mod(c, g_rpcQueue), self);
    call(c, mod(c, stub::sceSifRegisterRpc), mod(c, g_rpcServer), 0x80000701u, mod(c, fn_SdrRpcDispatch),
         mod(c, g_rpcBuffer), 0, 0, mod(c, g_rpcQueue));
    for (uint32_t i = 0; i < 16; ++i)
        st32(c, mod(c, g_userCommands) + 4 * i, 0);
    call(c, mod(c, stub::sceSifRpcLoop), mod(c, g_rpcQueue));
    ret(c, 0);
}
