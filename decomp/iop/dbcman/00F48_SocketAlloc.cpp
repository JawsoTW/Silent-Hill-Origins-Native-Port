// dbcman 0x0F48 SocketAlloc(): opens the first free socket with the EE's wish list (info = {flags, id1, port, slot, id2,
// name[16]}) and EE buffers buf0/buf1, and links it at once to a matching device if one is there (state 2 then).
// Returns its number, or -1 when all are open.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0F48, SocketAlloc)
{
    frame(c, 0x28);
    const uint32_t info = arg(c, 0), buf0 = arg(c, 1), buf1 = arg(c, 2);
    for (uint32_t i = 0; i < COUNT; ++i)
    {
        const uint32_t s = sockAt(c, i);
        if (static_cast<int32_t>(ld32(c, s + sock::state)) > 0)
            continue;
        st32(c, s + sock::state, 1);
        st32(c, s + sock::buf0, buf0);
        st32(c, s + sock::buf1, buf1);
        st32(c, s + sock::flags, ld32(c, info + 0x00));
        st32(c, s + sock::id1, ld32(c, info + 0x04));
        st32(c, s + sock::port, ld32(c, info + 0x08));
        st32(c, s + sock::slot, ld32(c, info + 0x0C));
        st32(c, s + sock::id2, ld32(c, info + 0x10));
        for (uint32_t j = 0; j < 16; ++j)
            st8(c, s + sock::name + j, ld8(c, info + 0x14 + j));
        if (call(c, mod(c, fn::LinkSocket), i, s + sock::flags) == 1)
            st32(c, s + sock::state, 2);
        return ret(c, i);
    }
    ret(c, static_cast<uint32_t>(-1));
}
