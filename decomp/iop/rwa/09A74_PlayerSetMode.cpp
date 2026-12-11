// rwa 0x9A74 Object *PlayerSetMode(Object *o, index, const int *mode): the "mode" input of a player: mode 1 sets
// the state to 8 (unless it is 3), mode 3 to 4 (unless it is 5), mode 2 leaves it; the mode is stored and the
// object moved to the head of its parent's children. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9A74, PlayerSetMode)
{
    const uint32_t o = arg(c, 0), mode = ld32(c, arg(c, 2));
    const uint32_t d = ld32(c, o + rwobj::data);
    if (mode == 3)
    {
        if (ld32(c, d + 0x28) != 5)
            st32(c, d + 0x28, 4);
    }
    else if (mode == 1)
    {
        if (ld32(c, d + 0x28) != 3)
            st32(c, d + 0x28, 8);
    }
    st32(c, d + 0x20, mode);

    const uint32_t lk = o + rwobj::childLink;
    if (const uint32_t next = ld32(c, lk + link::next); next != 0)
    {
        st32(c, ld32(c, lk + link::prev) + link::next, next);
        st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    }
    st32(c, lk + link::next, ld32(c, ld32(c, o + rwobj::parent) + rwobj::children));
    st32(c, lk + link::prev, ld32(c, o + rwobj::parent) + rwobj::children);
    st32(c, ld32(c, ld32(c, o + rwobj::parent) + rwobj::children) + link::prev, lk);
    st32(c, ld32(c, o + rwobj::parent) + rwobj::children, lk);
    ret(c, o);
}
