// rwa 0x8EC8 void *HeapAlloc(Heap *h, uint32_t size): size bytes from the first chunk with room (ChunkAlloc), or
// from a new chunk put at the head of the list. Returns 0 when no chunk can be made.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChunkAlloc = 0x90F8, ChunkCreate = 0x9084;

IOP_DECOMP(rwa, 0x8EC8, HeapAlloc)
{
    const uint32_t h = arg(c, 0), size = arg(c, 1);
    frame(c, 0x28);
    const uint32_t head = h + heap::chunks;
    uint32_t p = 0;
    for (uint32_t ch = ld32(c, head); ch != head;)
    {
        p = call(c, mod(c, ChunkAlloc), ch, size, ld32(c, h + heap::alignment));
        ch = ld32(c, ch);
        if (p != 0)
            break;
    }
    if (p == 0)
    {
        const uint32_t ch = call(c, mod(c, ChunkCreate), ld32(c, h + heap::chunkSize));
        if (ch == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, ch + link::next, ld32(c, head));
        st32(c, ch + link::prev, head);
        st32(c, ld32(c, head) + link::prev, ch);
        st32(c, head, ch);
        p = call(c, mod(c, ChunkAlloc), ch, size, ld32(c, h + heap::alignment));
    }
    ret(c, p);
}
