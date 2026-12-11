// padman 0x01A8 PadThreadsDone(): 1 when none of the pad's six command threads (+0x18C, +0x190, +0x198..+0x1A4) exists in a
// non-dormant state.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x01A8, PadThreadsDone)
{
    const uint32_t f = frame(c, 0x68);
    const uint32_t p = arg(c, 0);
    const uint32_t status = f + 0x10;
    int32_t n = 0;
    if (call(c, mod(c, stub::ReferThreadStatus), ld32(c, p + 0x18C), status) == 0)
        n = (ld32(c, status + 0x8) & 0x10) == 0 ? 1 : 0;
    static const uint32_t others[] = {0x190, 0x198, 0x19C, 0x1A0, 0x1A4};
    for (uint32_t o : others)
        if (call(c, mod(c, stub::ReferThreadStatus), ld32(c, p + o), status) == 0 && !(ld32(c, status + 0x8) & 0x10))
            ++n;
    ret(c, n < 1 ? 1 : 0);
}
