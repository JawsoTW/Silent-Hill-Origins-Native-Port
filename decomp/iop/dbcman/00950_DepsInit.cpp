// dbcman 0x0950 DepsInit(): marks all 16 deps free.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0950, DepsInit)
{
    for (int32_t i = COUNT - 1; i >= 0; --i)
        st32(c, depAt(c, i) + dep::state, 0);
    ret(c, static_cast<uint32_t>(-0x28)); // left in v0 by the loop's offset counter
}
