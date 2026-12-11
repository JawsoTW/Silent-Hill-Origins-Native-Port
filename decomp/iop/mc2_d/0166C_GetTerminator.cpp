// mc2_d 0x166C GetTerminator(): (port, slot): GetTerminatorOnce up to three times, until it gives something above 0. Returns its last result.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x166C, GetTerminator)
{
    frame(c, 0x20);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::GetTerminatorOnce), arg(c, 0), arg(c, 1));
        if (static_cast<int32_t>(r) > 0)
            break;
    }
    ret(c, r);
}
