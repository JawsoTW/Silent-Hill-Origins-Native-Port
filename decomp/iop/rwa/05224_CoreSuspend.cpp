// rwa 0x5224 CoreSuspend(): marks the core suspended and suspends the main scheduler (0x6428 on 0x67FC's object).
// Returns that call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MainScheduler = 0x67FC, SchedulerSuspend = 0x6428;

IOP_DECOMP(rwa, 0x5224, CoreSuspend)
{
    frame(c, 0x18);
    st32(c, mod(c, g_coreSuspended), 1);
    ret(c, call(c, mod(c, SchedulerSuspend), call(c, mod(c, MainScheduler)), 0));
}
