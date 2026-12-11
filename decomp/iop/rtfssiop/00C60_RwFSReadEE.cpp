// rtfssiop 0x0C60 RwFSReadEE(handle, sectors, eeAddress): the EE's read request. If the file has no read or seek
// waiting, queues this read and wakes the EE transfer thread (event bit 2) and returns 1; otherwise returns 0.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x0C60, RwFSReadEE)
{
    const uint32_t f = fileFromHandle(c, arg(c, 0));
    const uint32_t sectors = arg(c, 1), eeAddress = arg(c, 2);
    frame(c, 0x28);
    uint32_t queued = 0;
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
    if (ld32(c, f + file::readPending) == 0 && ld32(c, f + file::seekPending) == 0)
    {
        st32(c, f + file::readSectors, sectors);
        st32(c, f + file::readDest, eeAddress);
        st32(c, f + file::readPending, 1);
        call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 2);
        queued = 1;
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
    ret(c, queued);
}
