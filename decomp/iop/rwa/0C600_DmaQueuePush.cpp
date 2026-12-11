// rwa 0xC600 DmaQueuePush(DmaQueue *q, Block *b): puts b at the front of the queue (queued, state 3) and marks the
// queue as having work (state 2). Leaf; v0 untouched.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xC600, DmaQueuePush)
{
    const uint32_t q = arg(c, 0), b = arg(c, 1);
    const uint32_t node = b + dmaq::bNode;
    st32(c, node, ld32(c, q + dmaq::next));
    st32(c, node + 4, q);
    st32(c, ld32(c, q + dmaq::next) + 4, node);
    st32(c, q + dmaq::next, node);
    st32(c, b + dmaq::bState, 3);
    st32(c, q + dmaq::state, 2);
}
