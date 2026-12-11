// rwa 0x9D44 RingInit(Ring *r, entries, uint8_t size): an empty ring over size entries of 20 bytes.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9D44, RingInit)
{
    const uint32_t r = arg(c, 0);
    st8(c, r + ring::used, 0);
    st8(c, r + ring::spare, 0);
    st8(c, r + ring::head, 0);
    st8(c, r + ring::size, arg(c, 2));
    st32(c, r + ring::entries, arg(c, 1));
}
