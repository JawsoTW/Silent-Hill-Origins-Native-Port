// rwa 0x10328 int RwaRpcOpen(a0, a1, priority): brings rwa's EE link and sound device up. Sets up SIF commands
// (buffer g_cmdBuffer, 0x80 entries; command 0 is handled by RpcCmdHandler 0x10CAC), prints "IOP RwaRPCOpen", keeps
// a0/a1, raises this thread to priority 0x32 (the old one kept in g_oldPriority), makes the server's two semaphores
// (g_rpcWaitSema count 0, g_rpcSema count 1) and starts the server thread (RpcServerThread 0x10D9C, stack 0x800),
// takes a 32 KB work buffer and runs sceSdInit, then opens the DMA channels, streams and copy jobs. Returns 1, or
// 0 when a step failed (what was set up so far is taken down again).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC, MemFree = 0x5B74, ChannelsOpen = 0xCA64, ChannelsClose = 0xCD14;
static constexpr uint32_t StreamsInit = 0xD6A4, Nop_D79C = 0xD79C, CopyJobsInit = 0xF7B0, RwaRpcStop = 0x105C4;
static constexpr uint32_t RwaRpcCloseAll = 0x1067C, RpcCmdHandler = 0x10CAC, RpcServerThread = 0x10D9C;
static constexpr uint32_t SemaphoreCreate = 0x1A8B0, ThreadCreate = 0x1A96C, ThreadStart = 0x1A9DC,
                          ThreadTerminate = 0x1AA1C;
static constexpr uint32_t g_cmdBuffer = 0x26F30, s_rpcOpen = 0x1E780, g_rpcArg0 = 0x21EB4, g_rpcArg1 = 0x21EBC;
static constexpr uint32_t g_oldPriority = 0x1E77C, g_rpcA = 0x21EC4, g_rpcB = 0x21EC8, g_rpcBuffer = 0x21EC0;
static constexpr uint32_t g_rpcSema = 0x26F10, g_rpcWaitSema = 0x26F14, g_rpcThread = 0x26F20, g_rpcOpen = 0x21EB0;

IOP_DECOMP(rwa, 0x10328, RwaRpcOpen)
{
    const uint32_t a0 = arg(c, 0), a1 = arg(c, 1), priority = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    auto deleteSemas = [&] {
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcSema)));
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcWaitSema)));
    };
    call(c, mod(c, stub::sceSifInitCmd));
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSifSetCmdBuffer), mod(c, g_cmdBuffer), 0x80);
    call(c, mod(c, stub::sceSifAddCmdHandler), 0, mod(c, RpcCmdHandler), 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, stub::Kprintf), mod(c, s_rpcOpen)); // "IOP RwaRPCOpen"
    st32(c, mod(c, g_rpcArg0), a0);
    st32(c, mod(c, g_rpcArg1), a1);
    st32(c, mod(c, g_oldPriority),
         call(c, mod(c, stub::ChangeThreadPriority), call(c, mod(c, stub::GetThreadId)), 0x32));
    st32(c, mod(c, g_rpcA), 0);
    st32(c, mod(c, g_rpcB), 0);
    if (call(c, mod(c, SemaphoreCreate), mod(c, g_rpcWaitSema), 0, 0x80) == 0)
        return ret(c, 0);
    if (call(c, mod(c, SemaphoreCreate), mod(c, g_rpcSema), 1, 0x80) == 0)
    {
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcWaitSema)));
        return ret(c, 0);
    }
    if (call(c, mod(c, ThreadCreate), mod(c, g_rpcThread), mod(c, RpcServerThread), priority, 0x800) == 0)
    {
        deleteSemas();
        return ret(c, 0);
    }
    if (call(c, mod(c, ThreadStart), mod(c, g_rpcThread), 0) == 0)
    {
        call(c, mod(c, ThreadTerminate), mod(c, g_rpcThread));
        deleteSemas();
        return ret(c, 0);
    }
    st32(c, mod(c, g_rpcBuffer), call(c, mod(c, MemAlloc), 0x8000, 0x4080B));
    if (ld32(c, mod(c, g_rpcBuffer)) == 0)
    {
        call(c, mod(c, RwaRpcStop));
        deleteSemas();
        return ret(c, 0);
    }
    if (static_cast<int32_t>(call(c, mod(c, stub::sceSdInit), 0)) == -301)
    {
        call(c, mod(c, MemFree), ld32(c, mod(c, g_rpcBuffer)));
        call(c, mod(c, RwaRpcStop));
        deleteSemas();
        return ret(c, 0);
    }
    if (call(c, mod(c, ChannelsOpen)) != 0)
    {
        call(c, mod(c, StreamsInit));
        if (call(c, mod(c, CopyJobsInit)) != 0)
        {
            st32(c, mod(c, g_rpcOpen), 1);
            return ret(c, 1);
        }
        call(c, mod(c, Nop_D79C));
        call(c, mod(c, ChannelsClose));
    }
    call(c, mod(c, RwaRpcCloseAll));
    ret(c, 0);
}
