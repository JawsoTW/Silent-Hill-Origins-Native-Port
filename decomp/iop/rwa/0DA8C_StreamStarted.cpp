// rwa 0xDA8C StreamStarted(a0, a1, Source *src): the first piece of a source started: fires the source's started
// event (a0, src).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894;

IOP_DECOMP(rwa, 0xDA8C, StreamStarted)
{
    const uint32_t a0 = arg(c, 0), src = arg(c, 2);
    frame(c, 0x18);
    if (ld32(c, src + stream::sStarted + event::kind) != event::kNone)
        call(c, mod(c, EventFire), src + stream::sStarted, a0, src);
}
