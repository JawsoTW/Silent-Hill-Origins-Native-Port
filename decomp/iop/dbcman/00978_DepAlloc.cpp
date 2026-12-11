// dbcman 0x0978 DepAlloc(): takes the first free dep for a driver (info = {id1, id2, function table}): registered, no port or
// slot yet, no name. Returns its number, or -1 when all are taken.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0978, DepAlloc)
{
    const uint32_t info = arg(c, 0);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t d = depAt(c, i);
        if (ld32(c, d + dep::state) != 0)
            continue;
        st32(c, d + dep::state, 1);
        st32(c, d + dep::id1, ld32(c, info + 0x0));
        st32(c, d + dep::id2, ld32(c, info + 0x4));
        const uint32_t funcs = ld32(c, info + 0x8);
        st32(c, d + dep::port, static_cast<uint32_t>(-1));
        st32(c, d + dep::slot, static_cast<uint32_t>(-1));
        st8(c, d + dep::name, 0);
        st32(c, d + dep::funcs, funcs);
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
