// dbcman 0x0E88 DepSetUnlinked(): marks linked dep i attached again (state 3 -> 2). Returns 1, or 0 when it was not linked.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0E88, DepSetUnlinked)
{
    const uint32_t d = depAt(c, arg(c, 0));
    if (static_cast<int32_t>(ld32(c, d + dep::state)) < 3)
        return ret(c, 0);
    st32(c, d + dep::state, 2);
    ret(c, 1);
}
