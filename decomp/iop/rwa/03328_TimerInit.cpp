// rwa 0x3328 TimerInit(): works out g_ticksPerSecond and takes the time base. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t TimerReset = 0x3368;

IOP_DECOMP(rwa, 0x3328, TimerInit)
{
    const uint32_t clock = frame(c, 0x20) + 0x18;
    call(c, mod(c, stub::USec2SysClock), 1000000, clock);
    st32(c, mod(c, g_ticksPerSecond), ld32(c, clock));
    call(c, mod(c, TimerReset));
    ret(c, 1);
}
