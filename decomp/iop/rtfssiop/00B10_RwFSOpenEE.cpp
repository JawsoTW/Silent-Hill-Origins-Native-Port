// rtfssiop 0x0B10 RwFSOpenEE(path, device, result): the EE's open request. Takes the first free file slot, resets
// it, and opens path. On success fills result with { handle, size in bytes, size in sectors } and wakes the read
// thread; on failure (no free slot, or the open failed) result->handle is -1. Returns SignalSema's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSFlushRingBuffer = 0x2460, RwFSOpenFile = 0x1744;

IOP_DECOMP(rtfssiop, 0x0B10, RwFSOpenEE)
{
    const uint32_t path = arg(c, 0), device = arg(c, 1), result = arg(c, 2);
    frame(c, 0x28);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));

    const uint32_t files = ld32(c, mod(c, g_files));
    const uint32_t count = ld32(c, mod(c, g_maxFiles));
    uint32_t f = 0, index = 0;
    for (; index < count; index++)
    {
        if (ld32(c, files + index * 0x90 + file::inUse) == 0)
        {
            f = files + index * 0x90;
            break;
        }
    }

    if (f != 0)
    {
        st32(c, f + file::readPending, 0);
        st32(c, f + file::seekPending, 0);
        st32(c, f + file::eeAck, 0);
        st32(c, f + file::async, 0);
        st32(c, f + file::device, device);
        st32(c, f + 0x0C, 1);
        st32(c, f + 0x10, 1);
        call(c, mod(c, RwFSFlushRingBuffer), f + file::ring);
        if (call(c, mod(c, RwFSOpenFile), path, f) != 0)
        {
            st32(c, f + file::self, f);
            st32(c, f + file::handle, index + 1);
            call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 1);
            ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema))));
            st32(c, result + 0, index + 1);
            st32(c, result + 4, ld32(c, f + file::bytes));
            st32(c, result + 8, ld32(c, f + file::sectors));
            return;
        }
    }
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema))));
    st32(c, result, static_cast<uint32_t>(-1));
}
