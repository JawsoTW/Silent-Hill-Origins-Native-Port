// padman 0x35B0 PadInit(): padInit: (after a PadEnd when already running) resets the state, registers the built-in drivers,
// clears the exchanges and open masks, creates the main event flag, the SIO2 thread (high priority) and the main thread (low) and
// the DMA semaphore, and hooks the main thread to vblank, or to a hardware timer at `rate` (0x4123..0x1046B) when
// rate > 0. 1 when done, 0 when something could not be created.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x35B0, PadInit)
{
    const uint32_t f = frame(c, 0x70);
    saveRa(c, 0x68); // next to the buffers given to CreateSema and CpuSuspendIntr
    const uint32_t mode = arg(c, 0), rate = arg(c, 1);
    const uint32_t g = mod(c, g_inited), v = mod(c, g_vblank);
    if (ld32(c, g) == 1)
        call(c, mod(c, fn::PadEnd));
    st32(c, g + 0x04, 0);
    st32(c, mod(c, g_debug), 1);
    st32(c, v + 0x08, 0);
    st32(c, mod(c, g_mainBusy), 1);
    st32(c, v + 0x00, 0);
    st32(c, mod(c, g_useSifCmd), 0);
    st32(c, g + 0x18, rate); // g_timerRate
    st32(c, mod(c, g_dmaSema), static_cast<uint32_t>(-1));
    st32(c, g + 0x08, mode);
    call(c, mod(c, fn::DriversInit));
    static const uint16_t builtIn[] = {0x64C4, 0x6620, 0x6AA0, 0x6D64, 0x6770, 0x6C10, 0x6ED0, 0x6948, 0x7060, 0x73C0};
    for (uint32_t d : builtIn)
        call(c, mod(c, d)); // DriverAdd*
    call(c, mod(c, fn::TdsInit));
    st32(c, mod(c, g_openMask), 0);
    st32(c, mod(c, g_openMask) + 4, 0);

    const uint32_t efParam = f + 0x10;
    st32(c, efParam + 0x0, 2);
    st32(c, efParam + 0x8, 0);
    st32(c, mod(c, g_mainEvent), call(c, mod(c, stub::CreateEventFlag), efParam));
    if (ld32(c, mod(c, g_mainEvent)) == 0)
        return ret(c, 0);
    const uint32_t th = f + 0x20; // {attr, option, entry, stack size, priority}
    st32(c, th + 0x00, 0x2000000);
    st32(c, th + 0x08, mod(c, fn::TransferThread));
    st32(c, th + 0x04, 0);
    st32(c, th + 0x0C, 0x800);
    st32(c, th + 0x10, ld32(c, mod(c, g_threadPrio)));
    uint32_t id = call(c, mod(c, stub::CreateThread), th);
    st32(c, v + 0x14, id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    st32(c, th + 0x00, 0x2000000);
    st32(c, th + 0x08, mod(c, fn::MainThread));
    st32(c, th + 0x04, 1);
    st32(c, th + 0x0C, 0x1000);
    st32(c, th + 0x10, ld32(c, mod(c, g_threadPrio) + 4));
    id = call(c, mod(c, stub::CreateThread), th);
    st32(c, v + 0x10, id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    const uint32_t sema = f + 0x38; // {attr, option, initial, max}
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0x8, 0);
    st32(c, sema + 0xC, 0x10);
    const int32_t s = static_cast<int32_t>(call(c, mod(c, stub::CreateSema), sema));
    st32(c, mod(c, g_dmaSema), static_cast<uint32_t>(s));
    if (s < 0)
        return ret(c, 0);
    const uint32_t intrState = f + 0x48;
    if (static_cast<int32_t>(rate) > 0)
    {
        if (rate - 0x4123 > 0xC348)
            return ret(c, 0);
        // timer ticks for `rate`: rate * 15734 / 1000000
        const int32_t ticks = static_cast<int32_t>(rate * 15734u) / 1000000;
        st32(c, g + 0x18, static_cast<uint32_t>(ticks));
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        call(c, mod(c, fn::TimerStart), 0x15A, ld32(c, g + 0x18));
    }
    else
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        call(c, mod(c, stub::RegisterVblankHandler), 0, 0x10, mod(c, fn::VblankEnd), v);
        call(c, mod(c, stub::RegisterVblankHandler), 1, 0x10, mod(c, fn::VblankStart), v);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    st32(c, v + 0x08, 1);
    st32(c, g, 1);
    ret(c, 1);
}
