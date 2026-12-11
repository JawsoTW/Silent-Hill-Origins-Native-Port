// rwa 0x13910 StreamPlayerStarted(Stream *st, int failed, Object *o): the stream's start callback. A failed start
// sets the state to 1. Otherwise the block ring at o+0x210 is built over o[0x1D8] entries (20 bytes each
// at o[0x20C]; block records of 16 bytes at o[0x208]): each entry { 0, o, the stream's data (st[0x118] +0x20),
// its block record, the done callback o+0x218 }, each block record +4 = 3 and +0xC = 2; the done callback is
// StreamPlayerBlockDone with o. Then RingInit. Either way the pass
// ends with PlayerFinished (its v0).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t RingInit = 0x9D44, PlayerFinished = 0x98BC, StreamPlayerBlockDone = 0x13CB4;

IOP_DECOMP(rwa, 0x13910, StreamPlayerStarted)
{
    const uint32_t st = arg(c, 0), failed = arg(c, 1), o = arg(c, 2);
    frame(c, 0x18);
    if (failed != 0)
    {
        st32(c, o + 0x68, 1);
        ret(c, call(c, mod(c, PlayerFinished), o));
        return;
    }
    const uint32_t records = ld32(c, o + 0x208), count = ld32(c, o + 0x1D8), entries = ld32(c, o + 0x20C);
    st32(c, o + 0x218, mod(c, StreamPlayerBlockDone));
    st32(c, o + 0x21C, o);
    for (uint32_t i = 0; i < count; i++)
    {
        const uint32_t e = entries + i * 20, rec = records + (i << 4);
        st32(c, e + 0x0, 0);
        st32(c, e + 0x4, o);
        st32(c, e + 0x10, o + 0x218);
        st32(c, e + 0x8, ld32(c, ld32(c, st + 0x118) + 0x20));
        st32(c, e + 0xC, rec);
        st32(c, rec + 4, 3);
        st32(c, rec + 0xC, 2);
    }
    call(c, mod(c, RingInit), o + 0x210, entries, count);
    ret(c, call(c, mod(c, PlayerFinished), o));
}
