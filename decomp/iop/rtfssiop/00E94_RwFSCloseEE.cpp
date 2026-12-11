// rtfssiop 0x0E94 RwFSCloseEE(handle): the EE's close request: closes the file under g_eeSema. Returns
// SignalSema's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSCloseFile = 0x1A40;

IOP_DECOMP(rtfssiop, 0x0E94, RwFSCloseEE)
{
    const uint32_t f = fileFromHandle(c, arg(c, 0));
    frame(c, 0x18);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
    call(c, mod(c, RwFSCloseFile), f);
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema))));
}
