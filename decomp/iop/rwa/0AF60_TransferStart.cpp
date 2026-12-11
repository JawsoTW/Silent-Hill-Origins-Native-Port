// rwa 0xAF60 TransferStart(const uint32_t desc[4], bytes, Request *r, maxBlocks, const uint32_t done[2]): splits a
// transfer of `bytes` into blocks of desc[3] bytes (the last one shorter) and queues the first min(maxBlocks, all)
// of them (0xDC74), each calling TransferBlockDone when it is through. done (callback, argument) is kept for the end.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t QueueBlocks = 0xDC74, TransferFillBlocks = 0xAEAC, TransferBlockDone = 0xB080;

IOP_DECOMP(rwa, 0xAF60, TransferStart)
{
    const uint32_t desc = arg(c, 0), bytes = arg(c, 1), r = arg(c, 2), maxBlocks = arg(c, 3), done = arg(c, 4);
    const uint32_t f = frame(c, 0x38);
    st32(c, r + xfer::doneCallback, ld32(c, done));
    st32(c, r + xfer::doneCallback + 4, ld32(c, done + 4));
    const uint32_t blockBytes = ld32(c, desc + 0xC);
    uint32_t blocks = divu(bytes, blockBytes);
    uint32_t lastBytes = blockBytes;
    if (blocks * blockBytes < bytes)
    {
        lastBytes = bytes - blocks * blockBytes;
        ++blocks;
    }
    const uint32_t now = maxBlocks < blocks ? maxBlocks : blocks;
    const uint32_t left = blocks - now;
    st32(c, r + xfer::blocksLeft, left);
    st32(c, r + xfer::maxBlocks, maxBlocks);
    st32(c, r + xfer::inFlight, now);
    st32(c, r + xfer::lastBytes, lastBytes);
    const uint32_t callback = f + 0x2C; // {2, TransferBlockDone, r}
    st32(c, callback, 2);
    st32(c, callback + 4, mod(c, TransferBlockDone));
    st32(c, callback + 8, r);
    call(c, mod(c, TransferFillBlocks), r, now, desc, 0, ld32(c, desc + 0xC), callback);
    if (left == 0)
        st32(c, r + (now - 1) * xfer::blockSize + xfer::bBytes, ld32(c, r + xfer::lastBytes));
    call(c, mod(c, QueueBlocks), r, now, 1);
}
