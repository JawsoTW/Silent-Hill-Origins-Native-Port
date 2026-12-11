// rwa 0x5930 PutSwapped(uint8_t **cursor, const void *src, size): writes the 1, 2 or 4 byte value at src to
// *cursor byte-swapped and moves *cursor past it. Other sizes do nothing. Returns nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x5930, PutSwapped)
{
    const uint32_t cursor = arg(c, 0), src = arg(c, 1), size = arg(c, 2);
    const uint32_t out = ld32(c, cursor);
    if (size == 1)
    {
        st8(c, out, ld8(c, src));
        st32(c, cursor, out + 1);
    }
    else if (size == 2)
    {
        const uint32_t v = ld16(c, src);
        st16(c, out, ((v & 0xFF) << 8) | ((v & 0xFF00) >> 8));
        st32(c, cursor, out + 2);
    }
    else if (size == 4)
    {
        const uint32_t v = ld32(c, src);
        st32(c, out, (v >> 24) | ((v & 0xFF0000) >> 8) | ((v & 0xFF00) << 8) | (v << 24));
        st32(c, cursor, out + 4);
    }
}
