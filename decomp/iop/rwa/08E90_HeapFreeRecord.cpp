// rwa 0x8E90 HeapFreeRecord(Heap *h): gives the record back to g_heapPool (unless it is the caller's, flag 1).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x8E90, HeapFreeRecord)
{
    const uint32_t h = arg(c, 0);
    frame(c, 0x18);
    if ((ld32(c, h + heap::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_heapPool), h);
}
