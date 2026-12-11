// libsd 0x0B90 CopyBytes(dest, src, count): copies count bytes, one at a time. v0 is left holding the last byte
// copied (untouched when count is 0).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x0B90, CopyBytes)
{
    uint32_t dest = arg(c, 0), src = arg(c, 1), count = arg(c, 2);
    while (count-- != 0)
    {
        c.v0 = ld8(c, src++);
        st8(c, dest++, c.v0);
    }
}
