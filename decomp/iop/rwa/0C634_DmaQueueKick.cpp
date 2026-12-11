// rwa 0xC634 int DmaQueueKick(DmaQueue *q): an empty queue goes idle (state 1) and fires its idle event (channel,
// q); returns 1. Otherwise it becomes its channel's running queue and starts its oldest block: on failure the
// queue is stuck (state 4) and 0 is returned; else the queue runs (3), the block runs (4), its started event fires
// (q, block) and 1 is returned.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894, DmaStart = 0xC82C;

IOP_DECOMP(rwa, 0xC634, DmaQueueKick)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x20);
    if (ld32(c, q + dmaq::next) == q)
    {
        st32(c, q + dmaq::state, 1);
        if (ld32(c, q + dmaq::idle + event::kind) != event::kNone)
            call(c, mod(c, EventFire), q + dmaq::idle, ld32(c, q + dmaq::channel), q);
        ret(c, 1);
        return;
    }
    st32(c, mod(c, dmaq::g_running) + ld32(c, q + dmaq::channel) * 32, q);
    const uint32_t b = ld32(c, q + dmaq::prev) - dmaq::bNode;
    if (call(c, mod(c, DmaStart), ld32(c, q + dmaq::channel), b) == 0)
    {
        st32(c, q + dmaq::state, 4);
        ret(c, 0);
        return;
    }
    st32(c, q + dmaq::state, 3);
    st32(c, b + dmaq::bState, 4);
    if (ld32(c, b + dmaq::bStarted + event::kind) != event::kNone)
        call(c, mod(c, EventFire), b + dmaq::bStarted, q, b);
    ret(c, 1);
}
