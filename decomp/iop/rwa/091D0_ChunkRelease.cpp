// rwa 0x91D0 ChunkRelease(Chunk *ch, void *p): unlinks the block whose data is p (the chunk's end stands in for
// a missing neighbour). Returns nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x91D0, ChunkRelease)
{
    const uint32_t ch = arg(c, 0), p = arg(c, 1);
    uint32_t block = ld32(c, ch + 8);
    do
    {
        if (block + 0xC == p)
        {
            const uint32_t prev = ld32(c, block + 4);
            if (prev != ld32(c, ch + 0xC))
                st32(c, prev, ld32(c, block));
            const uint32_t next = ld32(c, block);
            if (next != ld32(c, ch + 0xC))
                st32(c, next + 4, ld32(c, block + 4));
            return;
        }
        block = ld32(c, block);
    } while (block != ld32(c, ch + 0xC));
}
