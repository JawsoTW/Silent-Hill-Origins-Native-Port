// sio2d 0x0E7C Sio2dInit() (export 4, also the EE's "refresh"): when already running, prints "Refresh request" and
// stops first. Clears the driver slots, sets up the two transfers, numbers the 16 devices (port, slot; no driver,
// not attached), makes the two locks and starts the thread (priority 0x2E, 1.5 KB stack). Returns 1, or 0 when the
// thread could not be made.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0E7C, Sio2dInit)
{
    const uint32_t f = frame(c, 0x50);
    saveRa(c, 0x4C); // inside the 64 bytes the kit compares after the semaphore/thread parameters
    if (ld32(c, mod(c, g_running)) == 1)
    {
        call(c, mod(c, stub::printf), mod(c, s_refresh));
        call(c, mod(c, fn::Sio2dStop));
    }
    call(c, mod(c, fn::Sio2dDriversInit));
    call(c, mod(c, fn::Sio2dInitTransfers));
    for (int32_t port = 0; port < 4; ++port)
        for (int32_t slot = 0; slot < 4; ++slot)
        {
            const uint32_t d = device(c, port, slot);
            st32(c, d + dev::port, port);
            st32(c, d + dev::slot, slot);
            st32(c, d + dev::driver, 0);
            st32(c, d + dev::attached, 0);
        }
    const uint32_t sema = f + 0x20; // iop_sema_t: attr 0, option (left unset), initial 1, max 0x40
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0x8, 1);
    st32(c, sema + 0xC, 0x40);
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), sema));
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0x8, 1);
    st32(c, sema + 0xC, 0x40);
    st32(c, mod(c, g_secrSema), call(c, mod(c, stub::CreateSema), sema));
    const uint32_t thread = f + 0x30; // iop_thread_t: attr, option (left unset), entry, stack size, priority
    st32(c, thread + 0x0, 0x02000000); // TH_C
    st32(c, thread + 0x8, mod(c, fn::Sio2dThread));
    st32(c, thread + 0x10, 0x2E);
    st32(c, thread + 0xC, 0x600);
    st32(c, mod(c, g_threadId), call(c, mod(c, stub::CreateThread), thread));
    if (ld32(c, mod(c, g_threadId)) == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_threadId)), 0);
    st32(c, mod(c, g_running), 1);
    ret(c, 1);
}
