// rwa 0x5B88 int SchedulerOpen(): empties g_objects, makes the scheduler's node FreeList (0x1C-byte nodes, 16
// per block, 64-aligned) and the main scheduler object (class g_rootClass, made in g_schedulerSpace through
// SchedulerSpace). Returns 1, or 0 with nothing left open.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650, FreeListDestroy = 0x38B0, ObjectCreate = 0x5CB4,
                          SchedulerSpace = 0x5C54;

IOP_DECOMP(rwa, 0x5B88, SchedulerOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_schedulerClosing), 0);
    st32(c, mod(c, g_objects), mod(c, g_objects));
    st32(c, mod(c, g_objects) + 4, mod(c, g_objects));
    if (call(c, mod(c, FreeListCreate), 0x1C, 0x10, 0x40, 0, mod(c, g_schedulerNodes), 0x4080B) != 0)
    {
        st32(c, mod(c, g_schedulerOpen), 1);
        const uint32_t s = call(c, mod(c, ObjectCreate), ld32(c, mod(c, g_rootClass)), 0, 0, 0, mod(c, SchedulerSpace), 0);
        st32(c, mod(c, g_mainScheduler), s);
        if (s != 0)
        {
            ret(c, 1);
            return;
        }
        call(c, mod(c, FreeListDestroy), mod(c, g_schedulerNodes));
    }
    st32(c, mod(c, g_schedulerOpen), 0);
    ret(c, 0);
}
