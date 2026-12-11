// rwa 0x8FA8 HeapFree(Heap *h, void *p): returns p to the chunk it lies in (strictly inside the chunk's span).
// A chunk left empty is freed, except that the last chunk is kept (put back at the head). Returns nothing.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChunkRelease = 0x91D0, ChunkIsEmpty = 0x9248, ChunkFree = 0x90F0;

IOP_DECOMP(rwa, 0x8FA8, HeapFree)
{
    const uint32_t h = arg(c, 0), p = arg(c, 1);
    frame(c, 0x20);
    const uint32_t head = h + heap::chunks;
    for (uint32_t ch = ld32(c, head); ch != head; ch = ld32(c, ch))
    {
        if (!(ch < p && p < ch + ld32(c, h + heap::chunkSize)))
            continue;
        call(c, mod(c, ChunkRelease), ch, p);
        if (call(c, mod(c, ChunkIsEmpty), ch) == 0)
            return;
        st32(c, ld32(c, ch + link::prev) + link::next, ld32(c, ch + link::next));
        st32(c, ld32(c, ch + link::next) + link::prev, ld32(c, ch + link::prev));
        if (ld32(c, head) == head)
        {
            st32(c, ch + link::next, ld32(c, head));
            st32(c, ch + link::prev, head);
            st32(c, ld32(c, head) + link::prev, ch);
            st32(c, head, ch);
        }
        else
            call(c, mod(c, ChunkFree), ch);
        return;
    }
}
