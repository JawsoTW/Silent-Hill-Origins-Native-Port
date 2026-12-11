// rwa 0x5744 HandleAlloc(const HandleDesc *desc): desc's own Handle space when it gives one (flags = 1: not to be
// freed), else a Handle from g_handles (flags = 0). Quirk kept: a failed FreeListAlloc still writes the flags, at
// address 0x10.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970;

IOP_DECOMP(rwa, 0x5744, HandleAlloc)
{
    const uint32_t desc = arg(c, 0);
    frame(c, 0x18);
    const uint32_t space = ld32(c, desc + 0x14);
    if (space != 0)
    {
        st32(c, space + handle::flags, 1);
        ret(c, space);
        return;
    }
    const uint32_t h = call(c, mod(c, FreeListAlloc), mod(c, g_handles), 0x3080B);
    st32(c, h + handle::flags, 0);
    ret(c, h);
}
