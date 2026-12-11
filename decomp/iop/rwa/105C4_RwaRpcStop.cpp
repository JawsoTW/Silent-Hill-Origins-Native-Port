// rwa 0x105C4 RwaRpcStop(): takes the SIF command handler away and stops the RPC server thread: clears g_rpcRun,
// wakes the server (in kernel mode 2), waits for it when its semaphore can't be taken at once, then terminates it and
// deletes both semaphores. v0 is DeleteSema's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ThreadTerminate = 0x1AA1C, g_rpcRun = 0x26F1C;
static constexpr uint32_t g_rpcSema = 0x26F10, g_rpcWaitSema = 0x26F14, g_rpcThread = 0x26F20;

IOP_DECOMP(rwa, 0x105C4, RwaRpcStop)
{
    frame(c, 0x18);
    call(c, mod(c, stub::sceSifRemoveCmdHandler), 0);
    st32(c, mod(c, g_rpcRun), 0);
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_rpcWaitSema)));
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, mod(c, g_rpcWaitSema)))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_rpcWaitSema)));
    call(c, mod(c, ThreadTerminate), mod(c, g_rpcThread));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcWaitSema)));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_rpcSema)));
}
