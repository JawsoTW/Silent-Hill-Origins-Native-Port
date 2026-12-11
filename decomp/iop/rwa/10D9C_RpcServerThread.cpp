// rwa 0x10D9C RpcServerThread(): the RPC server thread body. While g_rpcRun is set it waits for a command
// (SemaphoreWait on g_rpcWaitSema) and runs the oldest one in the ring with RpcCommand, whose result becomes the new
// g_rpcRun. Returns the address of g_rpcWaitSema (left over in v0).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t RpcCommand = 0x10768;
static constexpr uint32_t g_cmdHead = 0x21EC4, g_commands = 0x256E0, g_rpcWaitSema = 0x26F14, g_rpcRun = 0x26F1C;

IOP_DECOMP(rwa, 0x10D9C, RpcServerThread)
{
    frame(c, 0x18);
    st32(c, mod(c, g_rpcRun), 1);
    while (ld32(c, mod(c, g_rpcRun)) != 0)
    {
        SemaphoreWait(c, mod(c, g_rpcWaitSema));
        if (ld32(c, mod(c, g_rpcRun)) != 0)
        {
            const int32_t slot = static_cast<int32_t>(ld32(c, mod(c, g_cmdHead))) % 128;
            st32(c, mod(c, g_rpcRun), call(c, mod(c, RpcCommand), mod(c, g_commands) + slot * 48));
            st32(c, mod(c, g_cmdHead), ld32(c, mod(c, g_cmdHead)) + 1);
        }
    }
    ret(c, mod(c, g_rpcWaitSema));
}
