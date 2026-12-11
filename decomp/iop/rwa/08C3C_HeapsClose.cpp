// rwa 0x8C3C HeapsClose(): destroys every Heap and the record FreeList.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t HeapDestroy = 0x8E14, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x8C3C, HeapsClose)
{
    frame(c, 0x18);
    const uint32_t head = mod(c, g_heaps);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, head))
        call(c, mod(c, HeapDestroy), lk - heap::link);
    c.v0 = head;
    call(c, mod(c, FreeListDestroy), mod(c, g_heapPool));
    st32(c, mod(c, g_heapsOpen), 0);
}
