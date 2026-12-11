// rwa 0x337C TimerElapsedTicks(): system clock ticks (low word) since g_timeBase. Quirk kept: when the low word
// has wrapped below the base the result is one tick short (0xFFFFFFFF - (base - now)).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x337C, TimerElapsedTicks)
{
    const uint32_t clock = frame(c, 0x20) + 0x18;
    call(c, mod(c, stub::GetSystemTime), clock);
    const uint32_t now = ld32(c, clock), base = ld32(c, mod(c, g_timeBase));
    st32(c, clock, now < base ? 0xFFFFFFFFu - (base - now) : now - base);
    ret(c, ld32(c, clock));
}
