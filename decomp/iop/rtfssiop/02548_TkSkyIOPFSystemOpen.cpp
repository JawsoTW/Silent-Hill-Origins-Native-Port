// rtfssiop 0x2548 TkSkyIOPFSystemOpen(name, mode, callback, cbData, File *reuse): opens a file for IOP-side code.
// Without a callback it opens now (RwFSOpenFile) on a new TkSky entry, or on reuse when given (keeping its device
// and handle), and returns the handle, 0 on failure. With a callback it strips a "hfs:"/"dvd:"/"hdd:" prefix (which
// picks the device), takes an entry and queues an async open (RtFsAsyncFopen), returning 0.
// Quirks kept: no free entry on the sync path returns with g_tkSema still held; on the async path it marks the
// entry async before checking it, so with no free entry it writes 1 to address 4.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t TkSkyIOPFSystemGetFileHandle = 0x24C0;
static constexpr uint32_t RwFSOpenFile = 0x1744;
static constexpr uint32_t RtFsAsyncFopen = 0x35FC;

IOP_DECOMP(rtfssiop, 0x2548, TkSkyIOPFSystemOpen)
{
    uint32_t name = arg(c, 0);
    const uint32_t mode = arg(c, 1);
    const uint32_t callback = arg(c, 2);
    const uint32_t cbData = arg(c, 3);
    const uint32_t reuse = arg(c, 4);
    const uint32_t handleOut = frame(c, 0x38) + 0x34;

    const uint32_t deviceType = ld32(c, mod(c, g_deviceType));
    uint32_t device = deviceType != 0 ? deviceType : 2;

    if (callback != 0)
    {
        static const uint32_t prefixes[3] = {s_hfs, s_dvd, s_hdd};
        for (int i = 0; i < 3; ++i)
        {
            if (call(c, mod(c, stub::strstr), name, mod(c, prefixes[i])) != 0)
            {
                device = i + 1;
                name += 4;
                break;
            }
        }
        const uint32_t f = call(c, mod(c, TkSkyIOPFSystemGetFileHandle), device, handleOut);
        st32(c, f + file::async, 1);
        if (f != 0)
            call(c, mod(c, RtFsAsyncFopen), name, mode, callback, cbData, device, f);
        ret(c, 0);
        return;
    }

    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_tkSema)));
    uint32_t f = reuse;
    uint32_t handle;
    if (f == 0)
    {
        f = call(c, mod(c, TkSkyIOPFSystemGetFileHandle), device, handleOut);
        if (f == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, f + file::async, 0);
    }
    else
        device = ld32(c, f + file::device);
    handle = ld32(c, f + file::handle);

    if (call(c, mod(c, RwFSOpenFile), name, f) == 0)
    {
        st32(c, f + file::inUse, 0);
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_tkSema)));
        ret(c, 0);
        return;
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_tkSema)));
    st32(c, f + file::device, device);
    st32(c, f + file::handle, handle);
    ret(c, ld32(c, f + file::handle));
}
