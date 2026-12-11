// dbcman 0x0B68 DepDetach(): the device of dep i went away: unlinks it when linked, and it goes back to registered with no port,
// slot or name. Returns 1, or -1 when it was not attached.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0B68, DepDetach)
{
    frame(c, 0x18);
    const uint32_t i = arg(c, 0);
    const uint32_t d = depAt(c, i);
    const int32_t state = static_cast<int32_t>(ld32(c, d + dep::state));
    if (state < 2)
        return ret(c, static_cast<uint32_t>(-1));
    if (state >= 3)
        call(c, mod(c, fn::UnlinkDep), i);
    st32(c, d + dep::state, 1);
    st32(c, d + dep::port, static_cast<uint32_t>(-1));
    st32(c, d + dep::slot, static_cast<uint32_t>(-1));
    st8(c, d + dep::name, 0);
    ret(c, 1);
}
