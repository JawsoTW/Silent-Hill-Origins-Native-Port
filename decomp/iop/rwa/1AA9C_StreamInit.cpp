// rwa 0x1AA9C Stream *StreamInit(Stream *st, uint32_t *counts, a2, a3, arg4, arg5, arg6, arg7): clears the three
// shared words st[0], st[4] and st[0x3C] (AtomicStore; a 0 result returns 0), zeroes counts[0..2], runs fn_1D558
// (a2), then sets up the stream: two empty lists (+0x18, +0x20), a done record (+0x28 = StreamDone, +0x2C = st),
// +0x38 = 1, +0x30 = 0, +0x34 = 0x10000, state 6 (+8), +0xC / +0x14 / +0x10 / +0x40 = 0, +0x44 = 0x20, +0x48 = a3
// and +0x4C..+0x58 = arg4..arg7. Returns st.
#include <initializer_list>
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t AtomicStore = 0x1A820, Fn1D558 = 0x1D558, StreamDone = 0x1ABC0;

IOP_DECOMP(rwa, 0x1AA9C, StreamInit)
{
    const uint32_t st = arg(c, 0), counts = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    frame(c, 0x28);
    for (uint32_t off : {0x0u, 0x4u, 0x3Cu})
        if (call(c, mod(c, AtomicStore), st + off, 0) == 0)
        {
            ret(c, 0);
            return;
        }
    st32(c, counts + 0, 0);
    st32(c, counts + 8, 0);
    st32(c, counts + 4, 0);
    call(c, mod(c, Fn1D558), a2);
    st32(c, st + 0x18, st + 0x18);
    st32(c, st + 0x1C, st + 0x18);
    st32(c, st + 0x20, st + 0x20);
    st32(c, st + 0x24, st + 0x20);
    st32(c, st + 0x28, mod(c, StreamDone));
    st32(c, st + 0x2C, st);
    st32(c, st + 0x38, 1);
    st32(c, st + 0x30, 0);
    st32(c, st + 0x34, 0x10000);
    st32(c, st + 8, 6);
    st32(c, st + 0xC, 0);
    st32(c, st + 0x14, 0);
    st32(c, st + 0x48, a3);
    st32(c, st + 0x40, 0);
    st32(c, st + 0x44, 0x20);
    st32(c, st + 0x10, 0);
    for (int i = 4; i < 8; ++i)
        st32(c, st + 0x4C + 4 * (i - 4), arg(c, i));
    ret(c, st);
}
