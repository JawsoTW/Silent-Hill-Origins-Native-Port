// rwa 0xC710 int DmaQueueBlockDone(a0, DmaQueue *q): the queue's oldest block is through: it is done (state 2),
// leaves the queue and its done event fires (q, block). The next block is started (on failure the queue is stuck,
// state 5); once the queue is empty it goes idle (1) and fires its idle event (a0, q). Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894, DmaStart = 0xC82C;

IOP_DECOMP(rwa, 0xC710, DmaQueueBlockDone)
{
    const uint32_t a0 = arg(c, 0), q = arg(c, 1);
    frame(c, 0x20);
    const uint32_t node = ld32(c, q + dmaq::prev), done = node - dmaq::bNode;
    st32(c, done + dmaq::bState, 2);
    st32(c, ld32(c, node + 4), ld32(c, node));     // prev->next = next
    st32(c, ld32(c, node) + 4, ld32(c, node + 4)); // next->prev = prev
    if (ld32(c, done + dmaq::bDone + event::kind) != event::kNone)
        call(c, mod(c, EventFire), done + dmaq::bDone, q, done);
    if (ld32(c, q + dmaq::next) != q)
    {
        const uint32_t b = ld32(c, q + dmaq::prev) - dmaq::bNode;
        if (call(c, mod(c, DmaStart), ld32(c, q + dmaq::channel), b) == 0)
        {
            st32(c, q + dmaq::state, 5);
            ret(c, 1);
            return;
        }
        st32(c, b + dmaq::bState, 4);
        if (ld32(c, b + dmaq::bStarted + event::kind) != event::kNone)
            call(c, mod(c, EventFire), b + dmaq::bStarted, q, b);
    }
    if (ld32(c, q + dmaq::next) == q)
    {
        st32(c, q + dmaq::state, 1);
        if (ld32(c, q + dmaq::idle + event::kind) != event::kNone)
            call(c, mod(c, EventFire), q + dmaq::idle, a0, q);
    }
    ret(c, 1);
}
