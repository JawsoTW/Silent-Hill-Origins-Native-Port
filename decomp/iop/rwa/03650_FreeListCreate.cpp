// rwa 0x3650 FreeListCreate(entrySize, entriesPerBlock, alignment, preallocBlocks, FreeList *space, hint): a
// FreeList of entries of entrySize bytes (rounded up to alignment, 1 when 0), with preallocBlocks blocks made at
// once. space, when given, holds the FreeList (flags 3); otherwise it comes from g_freeListOfLists, or MemAlloc
// before that exists (flags 2). Links it into g_freeLists and returns it; 0 when an allocation fails.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC, FreeListDiscard = 0x380C, FreeListAlloc = 0x3970;

IOP_DECOMP(rwa, 0x3650, FreeListCreate)
{
    const uint32_t entrySize = arg(c, 0), perBlock = arg(c, 1);
    uint32_t alignment = arg(c, 2);
    uint32_t blocksLeft = arg(c, 3);
    uint32_t list = arg(c, 4);
    const uint32_t hint = arg(c, 5);
    frame(c, 0x30);
    if (alignment == 0)
        alignment = 1;
    if (list == 0)
    {
        const uint32_t lists = ld32(c, mod(c, g_freeListOfLists));
        if (lists != 0)
            list = call(c, mod(c, FreeListAlloc), lists, 0x30800);
        else
            list = call(c, mod(c, MemAlloc), fl::size, hint);
        if (list == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, list + fl::flags, 2);
    }
    else
        st32(c, list + fl::flags, 3);

    const uint32_t rounded = (entrySize + alignment - 1) & ~(alignment - 1);
    st32(c, list + fl::entrySize, rounded);
    st32(c, list + fl::perBlock, perBlock);
    st32(c, list + fl::alignment, alignment);
    const uint32_t heapSize = ((perBlock + 7) & ~7u) >> 3;
    st32(c, list + fl::heapSize, heapSize);
    st32(c, list + fl::blocks + link::next, list + fl::blocks);
    st32(c, list + fl::blocks + link::prev, list + fl::blocks);
    const uint32_t blockSize = alignment + (heapSize + 8) + perBlock * rounded;

    while (blocksLeft != 0)
    {
        const uint32_t block = call(c, mod(c, MemAlloc), blockSize, hint);
        if (block == 0)
        {
            call(c, mod(c, FreeListDiscard), list);
            ret(c, 0);
            return;
        }
        st32(c, block + link::prev, 0);
        st32(c, block + link::next, 0);
        st32(c, block + link::next, ld32(c, list + fl::blocks + link::next));
        st32(c, block + link::prev, list + fl::blocks);
        st32(c, ld32(c, list + fl::blocks + link::next) + link::prev, block);
        st32(c, list + fl::blocks + link::next, block);
        call(c, mod(c, stub::memset), block + 8, 0, heapSize);
        --blocksLeft;
    }

    const uint32_t lk = list + fl::link;
    st32(c, lk + link::next, ld32(c, mod(c, g_freeLists + link::next)));
    st32(c, lk + link::prev, mod(c, g_freeLists));
    st32(c, ld32(c, mod(c, g_freeLists + link::next)) + link::prev, lk);
    st32(c, mod(c, g_freeLists + link::next), lk);
    ret(c, list);
}
