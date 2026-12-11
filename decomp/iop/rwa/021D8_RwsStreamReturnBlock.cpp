// rwa 0x21D8 void RwsStreamReturnBlock(RwsStream *st, void *data): under the stream's semaphore, gives a played
// block back (state 1, empty). A block of the read buffer (data inside st[0x144], st[0x160] bytes) also moves the
// next-to-read position st[0x154]: when the block after it is the play position st[0x158], both reset to the
// fill position st[0x15C]; otherwise st[0x154] goes to the first block from it that is not being filled (flag 1),
// going round at most once more and stopping at block 0. Any other address is taken as a second-buffer block.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x21D8, RwsStreamReturnBlock)
{
    const uint32_t st = arg(c, 0), data = arg(c, 1);
    frame(c, 0x20);
    SemaphoreWait(c, st + 0x18C);
    const uint32_t blockSize = ld32(c, ld32(c, st + 0x118) + 0x20);
    const uint32_t reads = ld32(c, st + 0x144);
    if (data >= reads && data < reads + ld32(c, st + 0x160))
    {
        const uint32_t i = divu(data - reads, blockSize);
        st32(c, ld32(c, st + 0x148) + i * 20 + 0x10, 1);
        const uint32_t count = ld32(c, st + 0x164);
        uint32_t next = i + 1;
        if (next == count)
            next = 0;
        if (next == ld32(c, st + 0x158))
        {
            st32(c, st + 0x154, ld32(c, st + 0x15C));
            st32(c, st + 0x158, ld32(c, st + 0x154));
        }
        else
        {
            uint32_t pos = ld32(c, st + 0x154);
            const uint32_t blocks = ld32(c, st + 0x148);
            bool wrapOnce = true;
            while (ld32(c, blocks + pos * 20 + 0x10) & 1)
            {
                if (++pos == count)
                {
                    pos = 0;
                    if (!wrapOnce)
                        break;
                    wrapOnce = false;
                }
            }
            st32(c, st + 0x154, pos);
        }
    }
    else
        st32(c, ld32(c, st + 0x16C) + divu(data - ld32(c, st + 0x168), blockSize) * 20 + 0x10, 1);
    SemaphoreSignal(c, st + 0x18C);
}
