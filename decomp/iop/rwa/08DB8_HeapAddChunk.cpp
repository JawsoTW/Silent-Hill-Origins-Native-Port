// rwa 0x8DB8 Chunk *HeapAddChunk(Heap *h): a new chunk at the head of the heap's chunk list, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChunkCreate = 0x9084;

IOP_DECOMP(rwa, 0x8DB8, HeapAddChunk)
{
    const uint32_t h = arg(c, 0);
    frame(c, 0x18);
    const uint32_t ch = call(c, mod(c, ChunkCreate), ld32(c, h + heap::chunkSize));
    if (ch == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t head = h + heap::chunks;
    st32(c, ch + link::next, ld32(c, head));
    st32(c, ch + link::prev, head);
    st32(c, ld32(c, head) + link::prev, ch);
    st32(c, head, ch);
    ret(c, ch);
}
