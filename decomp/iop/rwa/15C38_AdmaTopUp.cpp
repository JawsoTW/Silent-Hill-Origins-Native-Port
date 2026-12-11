// rwa 0x15C38 int AdmaTopUp(Object *o): queues one more request (AdmaQueueRequest) while fewer than p[0x84] - 1 are
// queued; returns 1 when p[0x84] - 1 are queued (after it), else 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t AdmaQueueRequest = 0x1601C;

IOP_DECOMP(rwa, 0x15C38, AdmaTopUp)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    const uint32_t p = o + 0x40;
    if (ld32(c, p + 0xB8) < ld32(c, p + 0x84) - 1)
        call(c, mod(c, AdmaQueueRequest), o);
    ret(c, ld32(c, p + 0xB8) == ld32(c, p + 0x84) - 1 ? 1 : 0);
}
