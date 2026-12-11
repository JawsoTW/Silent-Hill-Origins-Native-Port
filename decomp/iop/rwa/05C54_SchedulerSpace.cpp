// rwa 0x5C54 void *SchedulerSpace(): the object allocator SchedulerOpen gives ObjectCreate: always the static
// g_schedulerSpace.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x5C54, SchedulerSpace) { ret(c, mod(c, g_schedulerSpace)); }
