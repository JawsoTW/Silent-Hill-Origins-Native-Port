// rwa 0x3374 TimerElapsed(): jumps on to TimerElapsedTicks (0x337C).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x3374, TimerElapsed)
{
    ret(c, call(c, mod(c, 0x337C), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
