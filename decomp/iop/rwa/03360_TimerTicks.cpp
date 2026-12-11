// rwa 0x3360 TimerTicks(): jumps on to TimerElapsed (0x3374, which jumps on to 0x337C).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x3360, TimerTicks)
{
    ret(c, call(c, mod(c, 0x3374), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
