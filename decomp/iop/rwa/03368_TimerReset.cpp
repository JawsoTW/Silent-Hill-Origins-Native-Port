// rwa 0x3368 TimerReset(): reads the system time into g_timeBase (a tail call: GetSystemTime's result).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x3368, TimerReset)
{
    ret(c, call(c, mod(c, stub::GetSystemTime), mod(c, g_timeBase), arg(c, 1), arg(c, 2), arg(c, 3)));
}
