// rwa 0x3B40 FreeListFree(FreeList *list, entry): finds the block holding entry, clears its bit and moves the block
// to the front of the list; when the list gives empty blocks back (flags bit 1), the block is now empty and it is
// not the only block, it is freed instead. Does nothing when no block holds entry. Returns nothing.
// Quirks kept: the slot is worked out from the end of the bitmap, not from the aligned first entry, so with an
// alignment padding the wrong bit can be cleared; an address one past a block's last entry counts as inside it.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x3B40, FreeListFree)
{
    const uint32_t list = arg(c, 0), entry = arg(c, 1);
    frame(c, 0x18);
    const uint32_t heapSize = ld32(c, list + fl::heapSize);
    const uint32_t head = list + fl::blocks;
    for (uint32_t block = ld32(c, head); block != head; block = ld32(c, block + link::next))
    {
        const uint32_t start = block + heapSize + 8;
        if (entry < start)
            continue;
        const uint32_t entrySize = ld32(c, list + fl::entrySize);
        if (start + ld32(c, list + fl::perBlock) * entrySize < entry)
            continue;

        const uint32_t slot = divu(entry - start, entrySize);
        const uint32_t used = block + 8 + (slot >> 3);
        st8(c, used, ld8(c, used) & (~(0x80u >> (slot & 7)) & 0xFF));

        st32(c, ld32(c, block + link::prev) + link::next, ld32(c, block + link::next));
        st32(c, ld32(c, block + link::next) + link::prev, ld32(c, block + link::prev));
        const uint32_t first = ld32(c, head + link::next);
        if (first != head && (ld32(c, list + fl::flags) & 2) != 0)
        {
            uint32_t total = 0;
            for (uint32_t i = 0; i < heapSize; ++i)
                total += ld8(c, block + 8 + i);
            if (total == 0)
            {
                call(c, mod(c, MemFree), block);
                return;
            }
        }
        st32(c, block + link::next, first);
        st32(c, block + link::prev, head);
        st32(c, ld32(c, head + link::next) + link::prev, block);
        st32(c, head + link::next, block);
        return;
    }
}
