// dbcman 0x0A84 DepAttach(): a device turned up for registered dep i (info = {port, slot, ?, name[16]}): the dep is attached,
// takes the port, slot and name, and is linked to the first open socket that wants it (state 3 then). Returns 1, or
// -1 when the dep was not just registered.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0A84, DepAttach)
{
    frame(c, 0x18);
    const uint32_t i = arg(c, 0), info = arg(c, 1);
    const uint32_t d = depAt(c, i);
    if (ld32(c, d + dep::state) != 1)
        return ret(c, static_cast<uint32_t>(-1));
    st32(c, d + dep::state, 2);
    for (uint32_t j = 0; j < 16; ++j)
        st8(c, d + dep::name + j, ld8(c, info + 8 + j));
    st32(c, d + dep::port, ld32(c, info + 0x0));
    st32(c, d + dep::slot, ld32(c, info + 0x4));
    if (call(c, mod(c, fn::LinkDep), i, d + dep::id1, d + dep::port) == 1)
        st32(c, d + dep::state, 3);
    ret(c, 1);
}
