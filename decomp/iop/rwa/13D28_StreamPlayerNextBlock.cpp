// rwa 0x13D28 RingEntry *StreamPlayerNextBlock(Object *o): takes the stream's next block for the ring. Returns 0
// when the ring is full (count byte o+0x211 == size byte o+0x213) or the stream has no block ready (fn_1EE0).
// Otherwise the ring's next entry (RingPush) gets the block (e[4]); its block record: kind 2 (+0xC), the block
// number (the block's address less the stream's data start st[0x118] +0x10, / 32) and the block's bytes
// (fn_2E4C). When the stream is at its end (st[0xFC] == 0) and not looping (flag 0x4000 off at st[0x188]) the
// entry is marked as the last (flag 8). Returns the entry.
// (The original first tests state == 3 and then, inside that, state == 8, which can never both hold.)
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamNextBlock = 0x1EE0, RingPush = 0x9D5C, StreamBlockBytes = 0x2E4C;

IOP_DECOMP(rwa, 0x13D28, StreamPlayerNextBlock)
{
    const uint32_t o = arg(c, 0), st = o + 0x74;
    const uint32_t f = frame(c, 0x28);
    if (ld8(c, o + 0x211) == ld8(c, o + 0x213))
    {
        ret(c, 0);
        return;
    }
    const uint32_t block = call(c, mod(c, StreamNextBlock), st, f + 0x24);
    if (block == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t e = call(c, mod(c, RingPush), o + 0x210);
    st32(c, e + 4, block);
    st32(c, ld32(c, e + 0xC) + 0xC, 2);
    st32(c, ld32(c, e + 0xC), (ld32(c, ld32(c, f + 0x24)) - ld32(c, ld32(c, st + 0x118) + 0x10)) >> 5);
    st32(c, ld32(c, e + 0xC) + 8, call(c, mod(c, StreamBlockBytes), st, ld32(c, f + 0x24), 0));
    if (ld32(c, st + 0xFC) == 0 && (ld32(c, st + 0x188) & 0x4000) == 0)
        st32(c, e, ld32(c, e) | 8);
    ret(c, e);
}
