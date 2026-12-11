// rwa 0x9DC4 RingPop(Ring *r): drops the first entry (head moves on, wrapping; used goes down). No check for an
// empty ring. Returns nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9DC4, RingPop)
{
    const uint32_t r = arg(c, 0);
    uint32_t head = ld8(c, r + ring::head) + 1;
    const uint32_t size = ld8(c, r + ring::size);
    if (head >= size)
        head -= size;
    st8(c, r + ring::used, ld8(c, r + ring::used) - 1);
    st8(c, r + ring::head, head);
}
