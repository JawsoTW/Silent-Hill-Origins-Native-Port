// mc2_d 0x188C Checksum(): (bytes, n): the xor of n bytes.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x188C, Checksum)
{
    uint32_t p = arg(c, 0), x = 0;
    for (uint32_t n = arg(c, 1); n != 0; --n)
        x ^= ld8(c, p++);
    ret(c, x & 0xFF);
}
