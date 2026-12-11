// rwa 0x10CAC RpcCmdHandler(void *packet): the SIF command handler (interrupt side). Copies the EE's 0x30-byte
// command into the next slot of the command ring (g_commands, 128 slots, filled at g_cmdTail, served from
// g_cmdHead) and wakes the RPC server thread. A full ring drops the command. v0 untouched.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_cmdHead = 0x21EC4, g_cmdTail = 0x21EC8, g_commands = 0x256E0, g_rpcWaitSema = 0x26F14;

IOP_DECOMP(rwa, 0x10CAC, RpcCmdHandler)
{
    const uint32_t packet = arg(c, 0);
    frame(c, 0x18);
    if (static_cast<int32_t>(ld32(c, mod(c, g_cmdTail))) >= static_cast<int32_t>(ld32(c, mod(c, g_cmdHead)) + 0x80))
        return;
    const int32_t slot = static_cast<int32_t>(ld32(c, mod(c, g_cmdTail))) % 128;
    st32(c, mod(c, g_cmdTail), ld32(c, mod(c, g_cmdTail)) + 1);
    call(c, mod(c, stub::memcpy), mod(c, g_commands) + slot * 48, packet, 0x30);
    call(c, mod(c, stub::iSignalSema), ld32(c, mod(c, g_rpcWaitSema)));
}
