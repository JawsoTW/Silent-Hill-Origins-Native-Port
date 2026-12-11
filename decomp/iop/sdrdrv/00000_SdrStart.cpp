// sdrdrv 0x0000 SdrStart(argc, argv): loading the module. Registers the export table (returns 1, "don't stay",
// when that fails), reads the "thpri=MAIN[,CALLBACK]" argument (each 9 to 0x7B, else 0x18 with a message; a
// callback priority numerically below the main one is raised to it) and starts the RPC server thread. Returns 2
// (stay resident, removable), or 1 when CreateThread failed.
#include "sdrdrv.h"
using namespace sdrdrv;

// strtol(text, 0, 10) as a thread priority: an invalid one is reported and replaced by 0x18
static uint32_t ReadPriority(Ctx &c, uint32_t text)
{
    uint32_t priority = call(c, mod(c, stub::strtol), text, 0, 10);
    if (!validPriority(priority))
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badPriority), priority);
        priority = 0x18;
    }
    return priority;
}

static bool IsDigit(Ctx &c, uint32_t at)
{
    return (call(c, mod(c, stub::look_ctype_table), static_cast<int32_t>(lds8(c, at))) & 4) != 0;
}

IOP_DECOMP(sdrdrv, 0x0000, SdrStart)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    const uint32_t argv = arg(c, 1);
    const uint32_t f = frame(c, 0x48);
    saveRa(c, 0x40);
    const uint32_t intrState = f + 0x28;

    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t registered = call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (registered != 0)
    {
        ret(c, 1);
        return;
    }

    call(c, mod(c, stub::Kprintf), mod(c, s_version));
    st32(c, mod(c, g_mainPriority), 0x18);
    st32(c, mod(c, g_callbackPriority), 0x18);
    st32(c, mod(c, g_mainThread), 0);
    st32(c, mod(c, g_callbackThread), 0);

    for (int32_t i = 1; i < argc; ++i)
    {
        const uint32_t argument = ld32(c, argv + 4u * i);
        if (call(c, mod(c, stub::strncmp), mod(c, s_thpri), argument, 6) != 0)
            continue;
        uint32_t p = ld32(c, argv + 4u * i) + 6;
        if (IsDigit(c, p))
            st32(c, mod(c, g_mainPriority), ReadPriority(c, p));
        while (IsDigit(c, p))
            ++p;
        if (lds8(c, p) == ',' && IsDigit(c, p + 1))
            st32(c, mod(c, g_callbackPriority), ReadPriority(c, p + 1));
        if (static_cast<int32_t>(ld32(c, mod(c, g_callbackPriority))) <
            static_cast<int32_t>(ld32(c, mod(c, g_mainPriority))))
        {
            call(c, mod(c, stub::Kprintf), mod(c, s_error));
            call(c, mod(c, stub::Kprintf), mod(c, s_cbHigher));
            st32(c, mod(c, g_callbackPriority), ld32(c, mod(c, g_mainPriority)));
        }
        call(c, mod(c, stub::Kprintf), mod(c, s_priorities), ld32(c, mod(c, g_mainPriority)),
             ld32(c, mod(c, g_callbackPriority)));
    }

    const uint32_t t = f + 0x10; // iop_thread_t
    st32(c, t + thread::attr, TH_C);
    st32(c, t + thread::entry, mod(c, fn_SdrMainThread));
    st32(c, t + thread::stackSize, 0x800);
    st32(c, t + thread::option, 0);
    st32(c, t + thread::priority, ld32(c, mod(c, g_mainPriority)));
    st32(c, mod(c, g_mainThread), call(c, mod(c, stub::CreateThread), t));
    if (static_cast<int32_t>(ld32(c, mod(c, g_mainThread))) <= 0)
    {
        ret(c, 1);
        return;
    }
    call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_mainThread)), 0);
    call(c, mod(c, stub::Kprintf), mod(c, s_exitMain));
    ret(c, 2);
}
