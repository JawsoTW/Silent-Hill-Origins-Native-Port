// rwa 0x1067C RwaRpcClose(): takes everything RwaRpcOpen set up down again: frees the work buffer (if any), closes
// the DMA channels, removes the SIF command handler and stops the RPC server (RwaRpcStop, written out again), and
// marks rwa closed. v0 is DeleteSema's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, ChannelsClose = 0xCD14, Nop_D79C = 0xD79C, ThreadTerminate = 0x1AA1C;
static constexpr uint32_t g_rpcBuffer = 0x21EC0, g_rpcRun = 0x26F1C, g_rpcOpen = 0x21EB0;
static constexpr uint32_t g_rpcSema = 0x26F10, g_rpcWaitSema = 0x26F14, g_rpcThread = 0x26F20;

IOP_DECOMP(rwa, 0x1067C, RwaRpcClose)
{
    frame(c, 0x18);
    if (ld32(c, mod(c, g_rpcBuffer)) != 0)
        call(c, mod(c, MemFree), ld32(c, mod(c, g_rpcBuffer)));
    call(c, mod(c, ChannelsClose));
    call(c, mod(c, Nop_D79C));
    call(c, mod(c, stub::sceSifRemoveCmdHandler), 0);
    st32(c, mod(c, g_rpcRun), 0);
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_rpcWaitSema)));
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, mod(c, g_rpcWaitSema)))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_kernelMode)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_rpcWaitSema)));
    call(c, mod(c, ThreadTerminate), mod(c, g_rpcThread));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcWaitSema)));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcSema)));
    st32(c, mod(c, g_rpcOpen), 0);
}
