// rtfssiop 0x2710 TkSkyIOPFSystemClose(handle): closes a TkSky file; returns 0, or 9 for a bad handle. An async file
// first has its pending operation cancelled. Quirk kept: a file that is still async after that is closed without
// taking g_tkSema (and stays marked in use), but g_tkSema is signalled either way.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t rtFsAsyncFcancel = 0x3948;
static constexpr uint32_t RwFSCloseFile = 0x1A40;

IOP_DECOMP(rtfssiop, 0x2710, TkSkyIOPFSystemClose)
{
    const int32_t index = static_cast<int32_t>(arg(c, 0)) - 1;
    frame(c, 0x18);
    if (index < 0)
    {
        ret(c, 9);
        return;
    }
    const uint32_t f = ld32(c, mod(c, g_files)) + index * 0x90;
    if (ld32(c, f + file::async) != 0)
        call(c, mod(c, rtFsAsyncFcancel), f, 1);
    if (ld32(c, f + file::async) == 0)
    {
        st32(c, f + file::inUse, 0);
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_tkSema)));
    }
    call(c, mod(c, RwFSCloseFile), f);
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_tkSema)));
    ret(c, 0);
}
