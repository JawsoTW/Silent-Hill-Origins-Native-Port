// rwa 0x35E4 FreeListClose(): destroys every FreeList still in g_freeLists, then g_freeListOfLists. Returns
// nothing. Quirk kept: g_freeListOfLists is unlinked from g_freeLists by FreeListDestroy although FreeListOpen
// already took it out, so its stale link pointers are written through.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x35E4, FreeListClose)
{
    frame(c, 0x18);
    // v0 holds &g_freeLists (the loop's compare) at each call
    const uint32_t head = mod(c, g_freeLists);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, head))
    {
        c.v0 = head;
        call(c, mod(c, FreeListDestroy), lk - fl::link);
    }
    c.v0 = head;
    call(c, mod(c, FreeListDestroy), ld32(c, mod(c, g_freeListOfLists)));
    st32(c, mod(c, g_freeListOfLists), 0);
    st32(c, mod(c, g_freeListsOpen), 0);
}
