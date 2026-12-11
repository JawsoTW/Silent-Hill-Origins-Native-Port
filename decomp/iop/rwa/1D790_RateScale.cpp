// rwa 0x1D790 uint32_t RateScale(Stream *st, uint32_t b): the middle 32 bits of the 64-bit product st[0x34] * b
// (MulTo64; hi << 16 | lo >> 16), a 16.16 scale.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MulTo64 = 0x59F4;

IOP_DECOMP(rwa, 0x1D790, RateScale)
{
    const uint32_t st = arg(c, 0), b = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    call(c, mod(c, MulTo64), ld32(c, st + 0x34), b, fr + 0x1C, fr + 0x18);
    ret(c, ld32(c, fr + 0x1C) << 16 | ld32(c, fr + 0x18) >> 16);
}
