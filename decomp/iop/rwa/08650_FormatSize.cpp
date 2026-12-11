// rwa 0x8650 uint32_t FormatSize(const WaveFormat *f): the bytes a copy of f takes: 0x1C, 0x10 more with a data
// type, plus the extension.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x8650, FormatSize)
{
    const uint32_t f = arg(c, 0);
    uint32_t size = ld32(c, f + wfmt::dataType) != 0 ? 0x2C : 0x1C;
    if (ld32(c, f + wfmt::ext) != 0)
        size += ld32(c, f + wfmt::extSize);
    ret(c, size);
}
