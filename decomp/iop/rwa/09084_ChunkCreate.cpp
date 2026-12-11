// rwa 0x9084 Chunk *ChunkCreate(uint32_t size): a MemAlloc'd chunk of size bytes holding one empty block
// header right after the chunk header (its next is the chunk's end). Returns it, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x9084, ChunkCreate)
{
    const uint32_t size = arg(c, 0);
    frame(c, 0x18);
    saveRa(c, 0x14); // the allocator hook reads this slot as a stack argument
    const uint32_t ch = call(c, mod(c, MemAlloc), size, 0x30800);
    if (ch == 0)
        return;
    st32(c, ch + 8, ch + 0x10);
    st32(c, ch + 0xC, ch + size);
    st32(c, ld32(c, ch + 8) + 8, 0);
    st32(c, ld32(c, ch + 8) + 4, 0);
    st32(c, ld32(c, ch + 8), ld32(c, ch + 0xC));
}
