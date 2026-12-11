// rwa 0x1374 int RwsStreamFindName(RwsStream *st, const char *name): the index of the first data entry whose name
// (+4) is the same (strcmp through g_stringFns), or -1.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1374, RwsStreamFindName)
{
    const uint32_t st = arg(c, 0), name = arg(c, 1);
    frame(c, 0x28);
    const uint32_t strcmpAt = mod(c, g_stringFns) + 0x24;
    for (uint32_t i = 0; i < ld32(c, ld32(c, st + 0x118) + 0xC); i++)
    {
        const uint32_t n = ld32(c, ld32(c, ld32(c, st + 0x118) + 0x10) + (i << 5) + 4);
        if (n == 0)
            continue;
        c.v0 = ld32(c, strcmpAt); // jalr v0
        if (call(c, c.v0, n, name) == 0)
        {
            ret(c, i);
            return;
        }
    }
    ret(c, 0xFFFFFFFFu);
}
