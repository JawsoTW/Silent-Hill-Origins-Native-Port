// rwa 0xE89C RecordBlockStarted(a0, Block *b, Ring *ring): a record block's started callback. A block that still
// points at the shared record buffer counts as an overrun (+0x40). Leaf, v0 untouched.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_recordBuffer = 0x1E6EC;

IOP_DECOMP(rwa, 0xE89C, RecordBlockStarted)
{
    const uint32_t b = arg(c, 1), ring = arg(c, 2);
    if (ld32(c, b + dmaq::bSpu) == ld32(c, mod(c, g_recordBuffer)))
        st32(c, ring + 0x40, ld32(c, ring + 0x40) + 1);
}
