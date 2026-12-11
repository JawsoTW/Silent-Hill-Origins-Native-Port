// padman 0x4158 PadInfoAct(): padInfoAct(port, slot, act, which): act -1 = the actuator count; else byte which-1 (which 1..4) of
// actuator act's info (+0xC8 + act*4), or -1. 0 when the pad is not ready or has no config mode.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4158, PadInfoAct)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const int32_t act = static_cast<int32_t>(arg(c, 2)), which = static_cast<int32_t>(arg(c, 3));
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2)
        return ret(c, 0);
    if (act == -1)
        return ret(c, ld8(c, p + 0xC5));
    if (!(act < static_cast<int32_t>(ld8(c, p + 0xC5))) || which < 1 || which > 4)
        return ret(c, static_cast<uint32_t>(-1));
    ret(c, ld8(c, p + 0xC8 + act * 4 + (which - 1)));
}
