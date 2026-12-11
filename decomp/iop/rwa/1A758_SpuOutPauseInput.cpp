// rwa 0x1A758 Object *SpuOutPauseInput(Object *o, index, const int *args): the "pause" input: args[2] sets flag
// 0x1000 at +0x240, 0 clears it (as SpuOutPauseSetter). Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A758, SpuOutPauseInput)
{
    const uint32_t o = arg(c, 0), args = arg(c, 2);
    const uint32_t flags = o + 0x240;
    if (ld32(c, args + 8) == 0)
        st16(c, flags, ld16(c, flags) & 0xEFFF);
    else
        st16(c, flags, ld16(c, flags) | 0x1000);
    ret(c, o);
}
