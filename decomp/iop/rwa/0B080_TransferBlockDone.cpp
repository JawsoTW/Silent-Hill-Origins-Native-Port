// rwa 0xB080 TransferBlockDone(a0, a1, Request *r): a block of r is through. When it was the last one in flight,
// the next min(maxBlocks, left) blocks are queued, carrying on from the last block (its destination moved on by
// its size); when none are left the done callback (if any) is fired through 0xC894 on the request's done event
// (set to 2).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t QueueBlocks = 0xDC74, TransferFillBlocks = 0xAEAC, FireEvent = 0xC894;

IOP_DECOMP(rwa, 0xB080, TransferBlockDone)
{
    const uint32_t r = arg(c, 2);
    frame(c, 0x28);
    st32(c, r + xfer::inFlight, ld32(c, r + xfer::inFlight) - 1);
    if (ld32(c, r + xfer::inFlight) != 0)
        return;
    uint32_t left = ld32(c, r + xfer::blocksLeft);
    const uint32_t previous = ld32(c, r + xfer::maxBlocks);
    if (left == 0)
    {
        if (ld32(c, r + xfer::doneCallback) != 0)
        {
            st32(c, r + xfer::doneEvent, 2);
            call(c, mod(c, FireEvent), r + xfer::doneEvent);
        }
        return;
    }
    const uint32_t now = previous < left ? previous : left;
    left -= now;
    st32(c, r + xfer::blocksLeft, left);
    st32(c, r + xfer::inFlight, now);
    const uint32_t last = r + (previous - 1) * xfer::blockSize;
    st32(c, last + xfer::bDest, ld32(c, last + xfer::bDest) + ld32(c, last + xfer::bBytes));
    call(c, mod(c, TransferFillBlocks), r, now, last + xfer::bKind, 0, ld32(c, last + xfer::bBytes), 0);
    if (left == 0)
        st32(c, r + (now - 1) * xfer::blockSize + xfer::bBytes, ld32(c, r + xfer::lastBytes));
    call(c, mod(c, QueueBlocks), r, now, 1);
}
