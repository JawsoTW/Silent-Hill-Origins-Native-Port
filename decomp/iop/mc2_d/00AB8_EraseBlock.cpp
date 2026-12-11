// mc2_d 0x0AB8 EraseBlock(): (port, slot, page): EraseBlockOnce up to three times, until it gives nonzero. Returns its last result.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0AB8, EraseBlock)
{
    frame(c, 0x28);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::EraseBlockOnce), arg(c, 0), arg(c, 1), arg(c, 2));
        if (r != 0)
            break;
    }
    ret(c, r);
}
