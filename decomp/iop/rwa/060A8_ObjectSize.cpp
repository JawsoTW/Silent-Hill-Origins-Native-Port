// rwa 0x60A8 uint32_t ObjectSize(const Class *cls, flags, uint32_t *dataOffset): the bytes an object of cls
// takes: the 0x28-byte header, the class's data block (aligned to its alignment; *dataOffset = where it starts,
// or 0 without data), 4 for its own reference count (flag 2), and with ports (flag 1) 8 plus 12 per input and 8
// per output. dataOffset may be 0 (a local is used).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x60A8, ObjectSize)
{
    const uint32_t klass = arg(c, 0), flags = arg(c, 1);
    uint32_t out = arg(c, 2);
    const uint32_t f = frame(c, 0x8);
    if (out == 0)
        out = f + 4;

    const uint32_t layout = ld32(c, klass + rwclass::layout);
    uint32_t size;
    if (rwclass::dataSize(layout) != 0)
    {
        const uint32_t mask = rwclass::dataAlign(layout) - 1;
        st32(c, out, (0x28 + mask) & ~mask);
        size = ld32(c, out) + rwclass::dataSize(ld32(c, klass + rwclass::layout));
    }
    else
    {
        st32(c, out, 0);
        size = 0x28;
    }
    if (flags & 2)
        size += 4;
    if (flags & 1)
    {
        const uint32_t ports = ld32(c, klass + rwclass::ports);
        size += 8 + 12 * ld16(c, ports + 0xC) + 8 * ld16(c, ports + 0xE);
    }
    ret(c, size);
}
