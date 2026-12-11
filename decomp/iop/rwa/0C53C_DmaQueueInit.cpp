// rwa 0xC53C DmaQueue *DmaQueueInit(DmaQueue *q, channel): an empty idle queue on that channel, no idle event.
// Returns q.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xC53C, DmaQueueInit)
{
    const uint32_t q = arg(c, 0);
    st32(c, q + dmaq::next, q);
    st32(c, q + dmaq::prev, q);
    st32(c, q + dmaq::channel, arg(c, 1));
    st32(c, q + dmaq::state, 1);
    st32(c, q + dmaq::idle + event::kind, event::kNone);
    ret(c, q);
}
