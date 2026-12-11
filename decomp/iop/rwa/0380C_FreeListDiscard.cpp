// rwa 0x380C FreeListDiscard(FreeList *list): frees every block, then the FreeList itself unless it lives in the
// caller's space (back to g_freeListOfLists, or MemFree when that is 0 or is this list). Unlike FreeListDestroy it
// does not unlink the list from g_freeLists (FreeListCreate uses it before linking). Returns nothing.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, FreeListFree = 0x3B40;

// shared with FreeListDestroy
static void freeBlocksAndList(Ctx &c, uint32_t list)
{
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

IOP_DECOMP(rwa, 0x380C, FreeListDiscard)
{
    frame(c, 0x18);
    freeBlocksAndList(c, arg(c, 0));
}
