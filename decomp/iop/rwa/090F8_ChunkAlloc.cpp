// rwa 0x90F8 void *ChunkAlloc(Chunk *ch, uint32_t size, uint32_t alignment): first fit: walks the chunk's
// blocks for a gap after a block big enough for a header and size bytes with the data aligned, links a new block
// header there and returns its data, or 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x90F8, ChunkAlloc)
{
    const uint32_t ch = arg(c, 0), size = arg(c, 1), mask = arg(c, 2) - 1;
    const uint32_t need = size + 0xC;
    uint32_t block = ld32(c, ch + 8), found = 0;
    for (;;)
    {
        const uint32_t next = ld32(c, block), used = ld32(c, block + 8);
        if ((next - block) - (used + 0xC) >= need)
        {
            const uint32_t end = block + used + 0xC;
            found = ((end + 0xC + mask) & ~mask) - 0xC;
            if (!(next < found + need) && !(found < end))
                break;
            found = 0;
        }
        block = next;
        if (next == ld32(c, ch + 0xC))
            break;
    }
    if (found == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, found, ld32(c, block));
    st32(c, found + 4, block);
    if (ld32(c, found) != ld32(c, ch + 0xC))
        st32(c, ld32(c, found) + 4, found);
    if (ld32(c, found + 4) != ld32(c, ch + 0xC))
        st32(c, ld32(c, found + 4), found);
    st32(c, found + 8, size);
    ret(c, found + 0xC);
}
