// rtfssiop 0x3C4 RwFSMainRPCThread(): makes the three semaphores (g_ioSema, g_eeSema, g_tkSema; g_eeSema is taken at
// once and given back by RwFSIOPInitialise) and the work event flag, starts the read thread (priority 0x7B) and the
// EE transfer thread (0x7A), then serves the "RTF" RPC (id 0x525446, RwFSHandleRPC) until the loop ends. Returns 1
// when either thread could not be made, else 0.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSHandleRPC = 0x6B8;
static constexpr uint32_t RwFSReadThread = 0x13F4;
static constexpr uint32_t RwFSEETransferThread = 0xEF0;

IOP_DECOMP(rtfssiop, 0x3C4, RwFSMainRPCThread)
{
    const uint32_t fp = frame(c, 0xC0);
    const uint32_t server = fp + 0x34; // SifRpcServerData_t
    const uint32_t queue = fp + 0x78;  // SifRpcDataQueue_t
    const uint32_t thread = fp + 0x90; // iop_thread_t
    const uint32_t event = fp + 0xA4;  // iop_event_t
    const uint32_t sema = fp + 0xB0;   // iop_sema_t
    call(c, mod(c, stub::sceSifInitRpc), 0);

    st32(c, sema + 0x0, 1);  // attr
    st32(c, sema + 0x8, 1);  // initial count
    st32(c, sema + 0xC, 1);  // max count
    const uint32_t semas[3] = {g_ioSema, g_eeSema, g_tkSema};
    const uint32_t options[3] = {0x22222222, 0x33333333, 0x44444444};
    for (int i = 0; i < 3; ++i)
    {
        st32(c, sema + 0x4, options[i]);
        st32(c, mod(c, semas[i]), call(c, mod(c, stub::CreateSema), sema));
    }
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));

    st32(c, event + 0x0, 2); // attr: multiple waiters
    st32(c, event + 0x4, 0x55555555);
    st32(c, event + 0x8, 0); // initial bits
    st32(c, mod(c, g_workEvent), call(c, mod(c, stub::CreateEventFlag), event));

    st32(c, thread + 0x00, 0x02000000);
    st32(c, thread + 0x0C, 0x1000);
    st32(c, thread + 0x04, 0x66666666);
    st32(c, thread + 0x08, mod(c, RwFSReadThread));
    st32(c, thread + 0x10, 0x7B);
    st32(c, mod(c, g_readThread), call(c, mod(c, stub::CreateThread), thread));
    st32(c, thread + 0x04, 0x77777777);
    st32(c, thread + 0x08, mod(c, RwFSEETransferThread));
    st32(c, thread + 0x10, 0x7A);
    const int32_t eeThread = static_cast<int32_t>(call(c, mod(c, stub::CreateThread), thread));
    st32(c, mod(c, g_eeThread), eeThread);
    if (static_cast<int32_t>(ld32(c, mod(c, g_readThread))) <= 0 || eeThread <= 0)
    {
        ret(c, 1);
        return;
    }
    call(c, mod(c, stub::StartThread), eeThread, 0);
    call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_readThread)), 0);

    call(c, mod(c, stub::sceSifSetRpcQueue), queue, call(c, mod(c, stub::GetThreadId)));
    call(c, mod(c, stub::sceSifRegisterRpc), server, 0x525446, mod(c, RwFSHandleRPC), mod(c, g_rpcBuffer), 0, 0, queue);
    call(c, mod(c, stub::sceSifRpcLoop), queue);
    ret(c, 0);
}
