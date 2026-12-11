// rwa 0xDD54 int StreamRemove(Source *src): takes a source out of its list (unless it is already done, state 4).
// If one of its requests (of this source, not yet through) has its done event off (kind 1), that request takes
// it over (kind 2) and 0 is returned; otherwise 1. No interrupt lock.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xDD54, StreamRemove)
{
    const uint32_t src = arg(c, 0);
    bool waiting = false;
    if (ld32(c, src + stream::sState) != 4)
    {
        st32(c, ld32(c, src + 4), ld32(c, src));     // prev->next = next
        st32(c, ld32(c, src) + 4, ld32(c, src + 4)); // next->prev = prev
        for (uint32_t i = 0; i < 2; ++i)
        {
            const uint32_t r = ld32(c, src + stream::sRequests + i * 4);
            if (r != 0 && ld32(c, r + dmaq::bDone + event::kind) == event::kNone &&
                ld32(c, r + dmaq::bDone + event::arg) == src && ld32(c, r + dmaq::bState) != 2)
            {
                st32(c, r + dmaq::bDone + event::kind, event::kCall);
                waiting = true;
                break;
            }
        }
    }
    c.v0 = waiting ? 0 : 1;
}
