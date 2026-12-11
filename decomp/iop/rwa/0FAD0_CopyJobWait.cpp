// rwa 0xFAD0 int CopyJobWait(short i, short wait): without wait, returns 1 when copy job i is idle, else 0. With
// wait, waits until it is: 1, or -202 when the wait was broken off (WaitEventFlag returned -100).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xFAD0, CopyJobWait)
{
    const int32_t i = static_cast<int16_t>(arg(c, 0));
    const int32_t wait = static_cast<int16_t>(arg(c, 1));
    const uint32_t f = frame(c, 0x20);
    const uint32_t bit = 1u << i;
    if (wait == 0)
    {
        call(c, mod(c, stub::PollEventFlag), ld32(c, mod(c, g_copyFlag)), bit, 1, f + 0x1C);
        return ret(c, (ld32(c, f + 0x1C) & bit) != 0 ? 1 : 0);
    }
    if (call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_copyFlag)), bit, 1, f + 0x18) ==
        static_cast<uint32_t>(-100))
        ret(c, static_cast<uint32_t>(-202));
    else
        ret(c, 1);
}
