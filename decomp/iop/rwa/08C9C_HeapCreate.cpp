// rwa 0x8C9C Heap *HeapCreate(entrySize, count, alignment, chunks, Heap *space): a Heap whose chunks hold count
// entries of entrySize (each with its 12-byte header) plus the alignment and the chunk header, linked at the head
// of g_heaps, with chunks chunks made up front. The record is space (flag 1) or from g_heapPool. Returns it, or 0
// (a chunk that can't be made destroys the Heap again).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970, HeapAddChunk = 0x8DB8, HeapDestroy = 0x8E14;

IOP_DECOMP(rwa, 0x8C9C, HeapCreate)
{
    const uint32_t entrySize = arg(c, 0), count = arg(c, 1), alignment = arg(c, 2);
    uint32_t chunks = arg(c, 3), h = arg(c, 4);
    frame(c, 0x28);
    if (h == 0)
    {
        h = call(c, mod(c, FreeListAlloc), mod(c, g_heapPool), 0x30800);
        if (h == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, h + heap::flags, 0);
    }
    else
        st32(c, h + heap::flags, 1);
    st32(c, h + heap::alignment, alignment);
    st32(c, h + heap::chunkSize, alignment + (entrySize + 0xC) * count + 0x1C);
    st32(c, h + heap::chunks, h + heap::chunks);
    st32(c, h + heap::chunks + 4, h + heap::chunks);
    const uint32_t head = mod(c, g_heaps), lk = h + heap::link;
    st32(c, lk + link::next, ld32(c, head));
    st32(c, lk + link::prev, head);
    st32(c, ld32(c, head) + link::prev, lk);
    st32(c, head, lk);
    while (chunks-- != 0)
        if (call(c, mod(c, HeapAddChunk), h) == 0)
        {
            call(c, mod(c, HeapDestroy), h);
            ret(c, 0);
            return;
        }
    ret(c, h);
}
