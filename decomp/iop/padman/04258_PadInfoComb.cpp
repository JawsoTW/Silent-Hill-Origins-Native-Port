// padman 0x4258 PadInfoComb(): padInfoComb(port, slot, comb, which): comb -1 = the combination count; else byte which+1 (which
// -1..2) of combination comb (+0xD8 + comb*4), or -1. 0 when the pad is not ready, -1 when it has no config
// mode.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4258, PadInfoComb)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const int32_t comb = static_cast<int32_t>(arg(c, 2)), which = static_cast<int32_t>(arg(c, 3));
    if (ld16(c, p + 0x1B0) != 1)
        return ret(c, 0);
    if (ld8(c, p + 0xC0) < 2)
        return ret(c, static_cast<uint32_t>(-1));
    if (comb == -1)
        return ret(c, ld8(c, p + 0xC6));
    if (!(comb < static_cast<int32_t>(ld8(c, p + 0xC6))) || which < -1 || which > 2)
        return ret(c, static_cast<uint32_t>(-1));
    ret(c, ld8(c, p + 0xD8 + comb * 4 + (which + 1)));
}
