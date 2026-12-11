// rtfssiop 0x1D00 _makeInt(offset): the little-endian 32-bit number at g_sectorBuffer + offset (any alignment).
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1D00, makeInt)
{
    const uint32_t at = mod(c, g_sectorBuffer) + arg(c, 0);
    const uint32_t b0 = ld8(c, at + 0), b1 = ld8(c, at + 1), b2 = ld8(c, at + 2), b3 = ld8(c, at + 3);
    ret(c, (b3 << 24) + ((b2 << 16) + (b0 + (b1 << 8))));
}
