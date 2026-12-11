// sdrdrv 0x0284 SdrUnload(): unloading the module (start with a negative argc). Releases the export table
// (returns 2, "stay", when that fails), removes libsd's DMA and SPU2 interrupt handlers, stops the callback
// thread, removes the RPC server and stops its thread. Returns 1.
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0284, SdrUnload)
{
    const uint32_t intrState = frame(c, 0x20) + 0x10;
    saveRa(c, 0x1C);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t released = call(c, mod(c, stub::ReleaseLibraryEntries), mod(c, g_exports));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (released != 0)
    {
        ret(c, 2);
        return;
    }
    call(c, mod(c, stub::sceSdSetTransIntrHandler), 0, 0, 0);
    call(c, mod(c, stub::sceSdSetTransIntrHandler), 1, 0, 0);
    call(c, mod(c, stub::sceSdSetSpu2IntrHandler), 0, 0);
    if (static_cast<int32_t>(ld32(c, mod(c, g_callbackThread))) > 0)
    {
        call(c, mod(c, stub::TerminateThread), ld32(c, mod(c, g_callbackThread)));
        call(c, mod(c, stub::DeleteThread), ld32(c, mod(c, g_callbackThread)));
        st32(c, mod(c, g_callbackThread), 0);
    }
    if (static_cast<int32_t>(ld32(c, mod(c, g_mainThread))) > 0)
    {
        call(c, mod(c, stub::sceSifRemoveRpc), mod(c, g_rpcServer), mod(c, g_rpcQueue));
        call(c, mod(c, stub::sceSifRemoveRpcQueue), mod(c, g_rpcQueue));
        call(c, mod(c, stub::TerminateThread), ld32(c, mod(c, g_mainThread)));
        call(c, mod(c, stub::DeleteThread), ld32(c, mod(c, g_mainThread)));
        st32(c, mod(c, g_mainThread), 0);
    }
    call(c, mod(c, stub::Kprintf), mod(c, s_unloaded));
    ret(c, 1);
}
