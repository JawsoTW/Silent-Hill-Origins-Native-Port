// rwa 0x3970 FreeListAlloc(FreeList *list, hint): hands out a free entry: the first clear bit of the first block
// that has one (bits are taken from the top, 0x80 first), else a new block (MemAlloc(size, hint)) put at the front
// of the block list with its first entry taken. Returns the entry, 0 when the new block can't be allocated.
// Quirk kept: a fully used bitmap byte counts 8 entries off the block's total and a partly used one only the ones
// it tests, so a short last byte can run the count below zero and test bits past the block's last entry.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

// where entry slot of block starts
static uint32_t entryAddress(Ctx &c, uint32_t list, uint32_t block, uint32_t heapSize, uint32_t slot)
{
    const uint32_t alignment = ld32(c, list + fl::alignment);
    const uint32_t first = (block + heapSize + alignment + 7) & ~(alignment - 1);
    return first + ld32(c, list + fl::entrySize) * slot;
}

IOP_DECOMP(rwa, 0x3970, FreeListAlloc)
{
    const uint32_t list = arg(c, 0), hint = arg(c, 1);
    frame(c, 0x28);
    const uint32_t heapSize = ld32(c, list + fl::heapSize);
    const uint32_t head = list + fl::blocks;
    uint32_t found = 0;
    for (uint32_t block = ld32(c, head); block != head && found == 0; block = ld32(c, block + link::next))
    {
        int32_t left = static_cast<int32_t>(ld32(c, list + fl::perBlock));
        for (uint32_t byte = 0; byte < heapSize && found == 0; ++byte)
        {
            const uint32_t used = block + 8 + byte;
            const uint32_t bits = ld8(c, used);
            if (bits == 0xFF)
            {
                left -= 8;
                continue;
            }
            for (uint32_t bit = 0; bit < 8 && left != 0; ++bit, --left)
            {
                const uint32_t mask = (0x80u >> bit) & 0xFF;
                if ((bits & mask) == 0)
                {
                    st8(c, used, bits | mask);
                    found = entryAddress(c, list, block, heapSize, byte * 8 + bit);
                    break;
                }
            }
        }
    }
    if (found != 0)
    {
        ret(c, found);
        return;
    }

    const uint32_t size = ld32(c, list + fl::alignment) + (heapSize + 8) +
                          ld32(c, list + fl::perBlock) * ld32(c, list + fl::entrySize);
    const uint32_t block = call(c, mod(c, MemAlloc), size, hint);
    if (block == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, stub::memset), block + 8, 0, heapSize);
    st32(c, block + link::next, ld32(c, head + link::next));
    st32(c, block + link::prev, head);
    st32(c, ld32(c, head + link::next) + link::prev, block);
    st32(c, head + link::next, block);
    st8(c, block + 8, 0x80);
    ret(c, entryAddress(c, list, block, heapSize, 0));
}
