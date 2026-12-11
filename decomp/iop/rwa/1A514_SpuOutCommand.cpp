// rwa 0x1A514 SpuOutCommand(Object *o, int cmd): with the flags at +0x240: cmd 1 (stopped, flag 0x200, and not yet
// starting, flag 1) starts: sets 1 and 0x40, clears 0x200; cmd 2 (running, flag 0x100, and not yet stopping, flag
// 2) stops: sets 2 and 4, clears 0x100. Either clears the counter at +0x23C. v0 is left as it was.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A514, SpuOutCommand)
{
    const uint32_t o = arg(c, 0), cmd = arg(c, 1);
    const uint32_t flags = o + 0x240;
    if (cmd == 1)
    {
        const uint32_t f = ld16(c, flags);
        if (!(f & 0x200) || (f & 1))
            return;
        st16(c, flags, f | 1);
        st16(c, flags, ld16(c, flags) | 0x40);
        st16(c, flags, ld16(c, flags) & 0xFDFF);
        st16(c, o + 0x23C, 0);
    }
    else if (cmd == 2)
    {
        const uint32_t f = ld16(c, flags);
        if (!(f & 0x100) || (f & 2))
            return;
        st16(c, flags, f | 2);
        st16(c, flags, ld16(c, flags) | 4);
        st16(c, flags, ld16(c, flags) & 0xFEFF);
        st16(c, o + 0x23C, 0);
    }
}
