// rwa 0x38B0 FreeListDestroy(FreeList *list): unlinks it from g_freeLists, frees every block, then the FreeList
// itself unless it lives in the caller's space (back to g_freeListOfLists, or MemFree when that is 0 or is this
// list). Returns nothing.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x38B0, FreeListDestroy)
{
    const uint32_t list = arg(c, 0);
    frame(c, 0x18);
    const uint32_t lk = list + fl::link;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    for (uint32_t block = ld32(c, list + fl::blocks); block != list + fl::blocks;
         block = ld32(c, list + fl::blocks))
    {
        st32(c, ld32(c, block + link::prev) + link::next, ld32(c, block + link::next));
        st32(c, ld32(c, block + link::next) + link::prev, ld32(c, block + link::prev));
        call(c, mod(c, MemFree), block);
    }
    if ((ld32(c, list + fl::flags) & 1) != 0)
        return;
    const uint32_t lists = ld32(c, mod(c, g_freeListOfLists));
    if (lists == list || lists == 0)
        call(c, mod(c, MemFree), list);
    else
        call(c, mod(c, FreeListFree), lists, list);
}
