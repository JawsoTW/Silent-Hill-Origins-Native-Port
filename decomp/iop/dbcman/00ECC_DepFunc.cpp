// dbcman 0x0ECC DepFunc(): function k of attached dep i's function table, or 0 when the dep is not attached.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0ECC, DepFunc)
{
    const uint32_t d = depAt(c, arg(c, 0));
    if (static_cast<int32_t>(ld32(c, d + dep::state)) < 2)
        return ret(c, 0);
    ret(c, ld32(c, ld32(c, d + dep::funcs) + arg(c, 1) * 4));
}
