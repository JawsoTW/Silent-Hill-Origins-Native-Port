// dbcman 0x0E48 DepSetLinked(): marks attached dep i linked (state 2 -> 3). Returns 1, or 0 when it was not just attached.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0E48, DepSetLinked)
{
    const uint32_t d = depAt(c, arg(c, 0));
    if (ld32(c, d + dep::state) != 2)
        return ret(c, 0);
    st32(c, d + dep::state, 3);
    ret(c, 1);
}
