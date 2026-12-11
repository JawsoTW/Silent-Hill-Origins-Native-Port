// dbcman 0x0C00 DepFindFree(): the first dep that is attached and not yet linked and matches a socket's wish list (wish = {flags, id1, port,
// slot, id2, name[16]}; flags 1 = same id1, 2 = same port and slot, 4 = same id2, 8 = same name). Returns its
// number, or -1.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0C00, DepFindFree)
{
    const uint32_t wish = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t d = depAt(c, i);
        const int32_t state = static_cast<int32_t>(ld32(c, d + dep::state));
        if (state != 2)
            continue;
        const uint32_t flags = ld32(c, wish + 0x0);
        if ((flags & 1) && ld32(c, d + dep::id1) != ld32(c, wish + 0x4))
            continue;
        if ((flags & 2) && (ld32(c, d + dep::port) != ld32(c, wish + 0x8) || ld32(c, d + dep::slot) != ld32(c, wish + 0xC)))
            continue;
        if ((flags & 4) && ld32(c, d + dep::id2) != ld32(c, wish + 0x10))
            continue;
        if ((flags & 8) && namesDiffer(c, d + dep::name, wish + 0x14))
            continue;
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
