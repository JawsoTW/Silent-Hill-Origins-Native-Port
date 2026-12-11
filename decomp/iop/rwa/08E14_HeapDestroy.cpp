// rwa 0x8E14 HeapDestroy(Heap *h): frees every chunk, takes the heap out of g_heaps and frees its record.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChunkFree = 0x90F0, HeapFreeRecord = 0x8E90;

IOP_DECOMP(rwa, 0x8E14, HeapDestroy)
{
    const uint32_t h = arg(c, 0);
    frame(c, 0x18);
    const uint32_t head = h + heap::chunks;
    for (uint32_t ch = ld32(c, head); ch != head; ch = ld32(c, head))
    {
        st32(c, ld32(c, ch + link::prev) + link::next, ld32(c, ch + link::next));
        st32(c, ld32(c, ch + link::next) + link::prev, ld32(c, ch + link::prev));
        call(c, mod(c, ChunkFree), ch);
    }
    const uint32_t lk = h + heap::link;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    call(c, mod(c, HeapFreeRecord), h);
}
