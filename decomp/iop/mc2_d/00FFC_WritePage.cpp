// mc2_d 0x0FFC WritePage(): (port, slot, page, data, size): WritePageOnce up to three times, until it gives nonzero. Returns its last result.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0FFC, WritePage)
{
    frame(c, 0x38);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::WritePageOnce), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3), arg(c, 4));
        if (r != 0)
            break;
    }
    ret(c, r);
}
