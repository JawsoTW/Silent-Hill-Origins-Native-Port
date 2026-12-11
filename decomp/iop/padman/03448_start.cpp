// padman 0x3448 start(): the module entry: resets the state, reads the thread priorities from the arguments (printing them when
// not the default and debugging), registers the "padman" library (and keeps it over a reboot) and initialises the
// SIF (0x7B80). 0 (stay resident) when all that worked, else 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x3448, start)
{
    frame(c, 0x20);
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    const uint32_t g = mod(c, g_inited);
    st32(c, mod(c, g_vblankBusy), 0);
    st32(c, g + 0x00, 0);
    st32(c, g + 0x1C, 0);   // g_dmaId
    st32(c, g + 0x18, 0);   // g_timerRate
    st32(c, g + 0x0C, 0x14); // g_threadPrio[0]
    st32(c, g + 0x10, 0x2E); // g_threadPrio[1]
    if (argc >= 2)
        call(c, mod(c, fn::ParseArgs), arg(c, 0), arg(c, 1));
    if ((ld32(c, g + 0x0C) != 0x14 || ld32(c, g + 0x10) != 0x2E) && ld32(c, mod(c, g_debug)) != 0)
        call(c, mod(c, stub::Kprintf), mod(c, 0x081A4), ld32(c, g + 0x0C), ld32(c, g + 0x10)); // "padman: thread priority: high=%d, low=%d\n"
    const uint32_t lib = mod(c, 0x07C50);
    if (call(c, mod(c, stub::RegisterLibraryEntries), lib) != 0)
    {
        if (ld32(c, mod(c, g_debug)) != 0)
            call(c, mod(c, stub::Kprintf), mod(c, 0x081D0)); // "padman: RegisterLibraryEntries Faild\n"
        return ret(c, 1);
    }
    if (call(c, mod(c, stub::SetRebootTimeLibraryHandlingMode), lib, 2) != 0)
        return ret(c, 1);
    if (call(c, mod(c, fn::SifInit), ld32(c, g + 0x10)) != 0)
        return ret(c, 0);
    if (ld32(c, mod(c, g_debug)) != 0)
        call(c, mod(c, stub::Kprintf), mod(c, 0x081F8)); // "padman: sif_init Faild\n"
    ret(c, 1);
}
