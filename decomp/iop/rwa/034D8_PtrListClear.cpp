// rwa 0x34D8 PtrListClear(Link *list): unlinks and frees every node, from the back. Returns nothing.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x34D8, PtrListClear)
{
    const uint32_t l = arg(c, 0);
    frame(c, 0x18);
    for (uint32_t node = ld32(c, l + link::prev); node != l; node = ld32(c, l + link::prev))
    {
        st32(c, ld32(c, node + link::next) + link::prev, ld32(c, node + link::prev));
        const uint32_t next = ld32(c, node + link::next), prev = ld32(c, node + link::prev);
        st32(c, prev + link::next, next);
        c.v0 = prev; // left in v0 for FreeListFree, which hands it back
        call(c, mod(c, FreeListFree), mod(c, g_ptrNodes), node);
    }
}
