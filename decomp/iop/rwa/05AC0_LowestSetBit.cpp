// rwa 0x5AC0 LowestSetBit(mask): index of the lowest set bit of mask, 32 when none is set.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x5AC0, LowestSetBit)
{
    const uint32_t mask = arg(c, 0);
    uint32_t bit = 0;
    while (bit < 32 && (mask & (1u << bit)) == 0)
        ++bit;
    ret(c, bit);
}
