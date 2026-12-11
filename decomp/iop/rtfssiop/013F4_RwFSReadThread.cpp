// rtfssiop 0x13F4 RwFSReadThread(): the thread that reads the disc into the files' rings. Forever: under g_eeSema,
// finishes the last read and picks the next one; with nothing to do it clears event bit 1 and sleeps until it is
// set again, otherwise it reads.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSReadRequestCompleted = 0x1498, RwFSGetNextReadCommand = 0x1594, RwFSReadFile = 0x1B5C;

IOP_DECOMP(rtfssiop, 0x13F4, RwFSReadThread)
{
    const uint32_t fr = frame(c, 0x30);
    const uint32_t bits = fr + 0x1C, command = fr + 0x20; // u32 bits; ReadCommand command
    uint32_t haveRead = 0;
    for (;;)
    {
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
        if (haveRead != 0)
            call(c, mod(c, RwFSReadRequestCompleted), command);
        haveRead = call(c, mod(c, RwFSGetNextReadCommand), command);
        if (haveRead == 0)
            call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_workEvent)), ~1u);
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
        if (haveRead == 0)
            call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_workEvent)), 1, 0, bits);
        else
            call(c, mod(c, RwFSReadFile), command);
    }
}
