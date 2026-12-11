// rwa 0x1A4D8 SpuOutPauseSetter(Object *o, const int *args): the "pause" input: args[2] sets flag 0x1000 at +0x240,
// 0 clears it. v0 is left as it was.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A4D8, SpuOutPauseSetter)
{
    const uint32_t flags = arg(c, 0) + 0x240, args = arg(c, 1);
    if (ld32(c, args + 8) == 0)
        st16(c, flags, ld16(c, flags) & 0xEFFF);
    else
        st16(c, flags, ld16(c, flags) | 0x1000);
}
