// rwa 0x8BC4 int HeapsOpen(): empties g_heaps and makes the FreeList of Heap records (8 per block, 64-aligned).
// Returns 1, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x8BC4, HeapsOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_heaps), mod(c, g_heaps));
    st32(c, mod(c, g_heaps) + 4, mod(c, g_heaps));
    if (call(c, mod(c, FreeListCreate), 0x1C, 8, 0x40, 0, mod(c, g_heapPool), 0x40800) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, mod(c, g_heapsOpen), 1);
    ret(c, 1);
}
