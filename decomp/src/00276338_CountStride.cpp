// 0x276338 CountStride(list): with head = list+0x10's word and stride = the word +8 of what list+0 points to: how many
// steps of stride from head until the word there is head again (0 when *head is head).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276338, CountStride, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint32_t head = g.ld32(list + 0x10), stride = g.ld32(g.ld32(list) + 8);
    if (g.ld32(head) == head)
        return ret(ctx, 0);
    uint32_t n = 0, at = head;
    do
    {
        at += stride;
        ++n;
    } while (g.ld32(at) != head);
    ret(ctx, n);
}
