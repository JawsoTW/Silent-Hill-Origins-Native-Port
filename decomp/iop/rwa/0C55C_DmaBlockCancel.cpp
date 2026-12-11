// rwa 0xC55C int DmaBlockCancel(Block *b): a block still queued (state 3) gets its started event, leaves the queue,
// becomes done and gets its done event. Returns the state it had.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894;

IOP_DECOMP(rwa, 0xC55C, DmaBlockCancel)
{
    const uint32_t b = arg(c, 0);
    frame(c, 0x20);
    const uint32_t was = ld32(c, b + dmaq::bState);
    if (ld32(c, b + dmaq::bState) == 3)
    {
        if (ld32(c, b + dmaq::bStarted + event::kind) != event::kNone)
            call(c, mod(c, EventFire), b + dmaq::bStarted, 0, b);
        const uint32_t node = b + dmaq::bNode;
        st32(c, ld32(c, node + 4), ld32(c, node));     // prev->next = next
        st32(c, ld32(c, node) + 4, ld32(c, node + 4)); // next->prev = prev
        st32(c, b + dmaq::bState, 2);
        if (ld32(c, b + dmaq::bDone + event::kind) != event::kNone)
            call(c, mod(c, EventFire), b + dmaq::bDone, 0, b);
    }
    ret(c, was);
}
