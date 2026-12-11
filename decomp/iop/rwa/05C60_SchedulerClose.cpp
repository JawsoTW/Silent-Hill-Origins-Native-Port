// rwa 0x5C60 SchedulerClose(): destroys the main scheduler object and the node FreeList.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ObjectDestroy = 0x6318, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x5C60, SchedulerClose)
{
    frame(c, 0x18);
    st32(c, mod(c, g_schedulerClosing), 1);
    call(c, mod(c, ObjectDestroy), ld32(c, mod(c, g_mainScheduler)), 0, 0);
    st32(c, mod(c, g_mainScheduler), 0);
    call(c, mod(c, FreeListDestroy), mod(c, g_schedulerNodes));
    st32(c, mod(c, g_schedulerOpen), 0);
}
