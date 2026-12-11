// rwa 0x3534 FreeListOpen(): starts the FreeList system: an empty g_freeLists and g_freeListOfLists (in its own
// static space, 16 FreeLists per block), which is then taken back out of g_freeLists. Returns 1, or 0 on failure.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x3534, FreeListOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_freeLists + link::next), mod(c, g_freeLists));
    st32(c, mod(c, g_freeLists + link::prev), mod(c, g_freeLists));
    st32(c, mod(c, g_freeListsOpen), 1);
    const uint32_t lists = call(c, mod(c, FreeListCreate), fl::size, 16, 0x40, 0, mod(c, g_freeListOfListsSpace),
                                0x40800);
    st32(c, mod(c, g_freeListOfLists), lists);
    if (lists == 0)
    {
        st32(c, mod(c, g_freeListsOpen), 0);
        ret(c, 0);
        return;
    }
    st32(c, ld32(c, lists + fl::link + link::prev) + link::next, ld32(c, lists + fl::link + link::next));
    const uint32_t again = ld32(c, mod(c, g_freeListOfLists));
    st32(c, ld32(c, again + fl::link + link::next) + link::prev, ld32(c, again + fl::link + link::prev));
    ret(c, 1);
}
