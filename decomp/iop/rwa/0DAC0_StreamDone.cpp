// rwa 0xDAC0 StreamDone(Block *r, a1, Source *src): the last piece of a source is through. Its request slot for
// the block's kind is cleared; when another channel still has an unfinished piece of the source, that piece takes
// over the done event (kind 2) and nothing else happens. Otherwise the other slot is cleared too, the source is
// done (state 4) and its done event fires (r, src).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894;

IOP_DECOMP(rwa, 0xDAC0, StreamDone)
{
    const uint32_t r = arg(c, 0), src = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    uint32_t other = 0;
    st32(c, src + stream::sRequests + ld32(c, r + dmaq::bKind) * 4, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t p = ld32(c, src + stream::sRequests + i * 4);
        if (p != 0 && ld32(c, p + dmaq::bDone + event::arg) == src && ld32(c, p + dmaq::bState) != 2)
        {
            st32(c, p + dmaq::bDone + event::kind, event::kCall);
            other = p;
            break;
        }
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    if (other != 0)
        return;
    st32(c, src + stream::sRequests + (ld32(c, r + dmaq::bKind) == 0 ? 1 : 0) * 4, 0);
    st32(c, src + stream::sState, 4);
    if (ld32(c, src + stream::sDone + event::kind) != event::kNone)
        call(c, mod(c, EventFire), src + stream::sDone, r, src);
}
