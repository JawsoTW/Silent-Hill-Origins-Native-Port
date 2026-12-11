// sio2man 0x0634 _start(argc, argv): module entry. Registers the sio2man library, reads "thpri=N" (thread
// priority 9..123, default 0x10) from the arguments, sets up the hardware, event flag, thread, interrupt, DMA
// channels and the transfer lock, and starts the thread. Returns 0 (stay resident) or 1 (failed / already loaded,
// or a bad priority, which it prints).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0634, start)
{
    const uint32_t argc = arg(c, 0), argv = arg(c, 1);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0)
        return ret(c, 1);
    if (ld32(c, mod(c, g_loaded)) != 0)
        return ret(c, 1);
    st32(c, mod(c, g_loaded), 1);
    st32(c, mod(c, g_threadPriority), 0x10);
    for (int32_t i = 1; i < static_cast<int32_t>(argc); ++i)
    {
        const uint32_t argp = argv + i * 4;
        if (call(c, mod(c, stub::strncmp), mod(c, s_thpri), ld32(c, argp), 6) != 0)
            continue;
        int32_t priority = -1;
        const uint32_t number = ld32(c, argp) + 6;
        if (call(c, mod(c, stub::look_ctype_table), static_cast<int32_t>(lds8(c, number))) & 4) // a digit
            priority = static_cast<int32_t>(call(c, mod(c, stub::strtol), number, 0, 10));
        if (static_cast<uint32_t>(priority - 9) >= 0x73)
        {
            call(c, mod(c, stub::printf), mod(c, s_invalidPriority), priority);
            return ret(c, 1);
        }
        st32(c, mod(c, g_threadPriority), priority);
    }
    for (uint32_t hook = g_mtapChangeSlot; hook <= g_mtapUpdateSlots; hook += 4)
        st32(c, mod(c, hook), 0);
    call(c, mod(c, fn::Sio2CtrlInit));
    st32(c, mod(c, g_eventFlag), call(c, mod(c, fn::Sio2CreateEventFlag)));
    st32(c, mod(c, g_threadId), call(c, mod(c, fn::Sio2CreateThread)));
    const uint32_t state = f + 0x20;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::RegisterIntrHandler), IOP_IRQ_SIO2, 1, mod(c, fn::Sio2IntrHandler), mod(c, g_intrData));
    call(c, mod(c, stub::EnableIntr), IOP_IRQ_SIO2);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, stub::sceSetDMAPriority), IOP_DMAC_SIO2in, 3);
    call(c, mod(c, stub::sceSetDMAPriority), IOP_DMAC_SIO2out, 3);
    call(c, mod(c, stub::sceEnableDMAChannel), IOP_DMAC_SIO2in);
    call(c, mod(c, stub::sceEnableDMAChannel), IOP_DMAC_SIO2out);
    const uint32_t sema = f + 0x10; // iop_sema_t: attr 0, option (left unset), initial 1, max 0x40
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0x8, 1);
    st32(c, sema + 0xC, 0x40);
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), sema));
    call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_threadId)), 0);
    ret(c, 0);
}
