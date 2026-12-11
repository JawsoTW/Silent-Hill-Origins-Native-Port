// dbcman 0x1148 SocketFindFree(): the first open, unlinked socket whose wish list a dep matches (ids = the dep's {id1, id2}, where
// = its {port, slot, ?, ?, name[16]}). Returns its number, or -1.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1148, SocketFindFree)
{
    const uint32_t ids = arg(c, 0), where = arg(c, 1);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t s = sockAt(c, i);
        if (ld32(c, s + sock::state) != 1)
            continue;
        const uint32_t flags = ld32(c, s + sock::flags);
        if ((flags & 1) && ld32(c, s + sock::id1) != ld32(c, ids + 0x0))
            continue;
        if ((flags & 2) && (ld32(c, s + sock::port) != ld32(c, where + 0x0) || ld32(c, s + sock::slot) != ld32(c, where + 0x4)))
            continue;
        if ((flags & 4) && ld32(c, s + sock::id2) != ld32(c, ids + 0x4))
            continue;
        if ((flags & 8) && namesDiffer(c, s + sock::name, where + 0x8))
            continue;
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
