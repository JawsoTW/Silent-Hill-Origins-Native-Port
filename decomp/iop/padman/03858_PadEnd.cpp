// padman 0x3858 PadEnd(): padEnd: when running, closes every open pad (waiting for each), stops the main thread (exit bit, then
// waits for its "stopped" bit 8), deletes the vblank threads, unhooks the timer or the vblank handlers (retrying
// until they let go) and deletes the DMA semaphore. 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x3858, PadEnd)
{
    frame(c, 0x20);
    if (ld32(c, mod(c, g_inited)) == 0)
        return ret(c, 1);
    for (uint32_t port = 0; port < 2; ++port)
        for (uint32_t slot = 0; slot < 4; ++slot)
            if ((ld32(c, mod(c, g_openMask) + port * 4) >> slot) & 1)
                call(c, mod(c, fn::PadPortClose), port, slot, 1);
    const uint32_t v = mod(c, g_vblank);
    call(c, mod(c, stub::SetEventFlag), ld32(c, v + 4), 0x1000);
    st32(c, v + 0, 1);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, v + 4), 8, 0x11, 0);
    call(c, mod(c, fn::VblankDelete), v);
    if (static_cast<int32_t>(ld32(c, v + 0x38)) > 0) // g_timerRate: running from a timer
    {
        while (call(c, mod(c, stub::ReleaseIntrHandler), ld32(c, v + 0x1C)) != 0)
            ;
        call(c, mod(c, stub::FreeHardTimer), ld32(c, v + 0x18));
    }
    else
    {
        while (call(c, mod(c, stub::ReleaseVblankHandler), 0, mod(c, fn::VblankEnd)) != 0)
            ;
        while (call(c, mod(c, stub::ReleaseVblankHandler), 1, mod(c, fn::VblankStart)) != 0)
            ;
    }
    const uint32_t sema = mod(c, g_dmaSema);
    if (static_cast<int32_t>(ld32(c, sema)) >= 0)
    {
        call(c, mod(c, stub::DeleteSema), ld32(c, sema));
        st32(c, sema, static_cast<uint32_t>(-1));
    }
    st32(c, mod(c, g_inited), 0);
    st32(c, mod(c, g_useSifCmd), 0);
    ret(c, 1);
}
