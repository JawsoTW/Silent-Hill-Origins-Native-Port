// rwa 0xF570 WatchPause(): clears bit 0 of g_watchFlag, so WatchThread waits (a tail call: ClearEventFlag's result).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF570, WatchPause)
{
    ret(c, call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_watchFlag)), 1, arg(c, 2), arg(c, 3)));
}
