// rwa 0xF584 WatchResume(): sets bit 0 of g_watchFlag, letting WatchThread run (a tail call: SetEventFlag's result).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF584, WatchResume)
{
    ret(c, call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_watchFlag)), 1, arg(c, 2), arg(c, 3)));
}
