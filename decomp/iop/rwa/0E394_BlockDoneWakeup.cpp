// rwa 0xE394 BlockDoneWakeup(a0, Block *b, Waiter *w): a block's done callback that first moves on to the waiter's
// own next callback (+0x48, stored as the block's started callback +0x24 and called with the same arguments), then
// wakes the waiter's thread (+0x44). v0 is WakeupThread's result.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xE394, BlockDoneWakeup)
{
    const uint32_t a0 = arg(c, 0), b = arg(c, 1), w = arg(c, 2);
    frame(c, 0x18);
    st32(c, b + 0x24, ld32(c, w + 0x48));
    c.v0 = ld32(c, b + 0x24); // jalr v0
    call(c, c.v0, a0, b, w);
    call(c, mod(c, stub::WakeupThread), ld32(c, w + 0x44));
}
