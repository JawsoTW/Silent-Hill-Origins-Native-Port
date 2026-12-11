// rwa 0xE7A0 PlayBlockStarted(a0, Block *b, Ring *ring): a play block's started callback. A block that still points
// at the shared (silent) play buffer counts as an underrun (+0x40). Leaf, v0 untouched.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE7A0, PlayBlockStarted)
{
    const uint32_t b = arg(c, 1), ring = arg(c, 2);
    if (ld32(c, b + dmaq::bIop) == ld32(c, mod(c, g_playBuffer)))
        st32(c, ring + 0x40, ld32(c, ring + 0x40) + 1);
}
