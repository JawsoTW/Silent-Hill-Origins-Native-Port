// rwa 0x9D5C RingPush(Ring *r): takes the entry after the last used one, clears its flag 8 and returns it, or 0 when
// the ring is full.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9D5C, RingPush)
{
    const uint32_t r = arg(c, 0);
    const uint32_t size = ld8(c, r + ring::size);
    const uint32_t used = ld8(c, r + ring::used);
    if (used == size)
    {
        ret(c, 0);
        return;
    }
    uint32_t index = ld8(c, r + ring::head) + used;
    if (index >= size)
        index -= size;
    st8(c, r + ring::used, ld8(c, r + ring::used) + 1);
    const uint32_t e = ld32(c, r + ring::entries) + index * ring::entrySize;
    st32(c, e, ld32(c, e) & ~8u);
    ret(c, e);
}
