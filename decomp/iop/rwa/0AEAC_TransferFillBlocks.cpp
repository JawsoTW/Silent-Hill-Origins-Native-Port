// rwa 0xAEAC TransferFillBlocks(Block *blocks, count, const uint32_t desc[4], sourceStep, destStep,
// const uint32_t callback[3]): fills count blocks: kind desc[0], bytes desc[3], source desc[1] and destination
// desc[2] moving on by sourceStep/destStep per block, the callback (if given) copied into each. Leaf; returns
// nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xAEAC, TransferFillBlocks)
{
    const uint32_t blocks = arg(c, 0), count = arg(c, 1), desc = arg(c, 2), sourceStep = arg(c, 3);
    const uint32_t destStep = arg(c, 4), callback = arg(c, 5);
    uint32_t source = ld32(c, desc + 4), dest = ld32(c, desc + 8);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t b = blocks + i * xfer::blockSize;
        for (uint32_t k = 0; k < 2; ++k)
            st32(c, b + 0x38 + 4 * k, 0);
        st32(c, b + 8, 1);
        st32(c, b + 0x34, 0);
        st32(c, b + xfer::bSource, source);
        st32(c, b + xfer::bDest, dest);
        st32(c, b + xfer::bKind, ld32(c, desc));
        st32(c, b + xfer::bBytes, ld32(c, desc + 0xC));
        st32(c, b + 0x1C, 1);
        if (callback != 0)
        {
            const uint32_t x = ld32(c, callback), y = ld32(c, callback + 4), z = ld32(c, callback + 8);
            st32(c, b + 0x28, x);
            st32(c, b + 0x2C, y);
            st32(c, b + 0x30, z);
        }
        source += sourceStep;
        dest += destStep;
    }
}
