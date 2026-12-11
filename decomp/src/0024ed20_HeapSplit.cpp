// 0x24ED20 HeapSplit(block, size): cuts a new block nb at block + size + 0x20 off the end of block (heap blocks of
// 0x24EDA8 HeapInit: {owner +0, next +4, prev +8, size +0xC, flags +0x10}). If block's next is a free block (+0x10
// bit 0 clear), nb takes it over: nb->next = its next and nb's size = block's size - size + its size; otherwise
// nb->next = block's next and its size = block's size - size - 0x20. Then block->next = nb, nb->flags = 0,
// nb->prev = block, nb's next->prev = nb, block's size = size, nb->owner = block->owner. Returns the owner.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24ED20, HeapSplit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t nb = block + size + 0x20;
    const uint32_t next = g.ld32(block + 4);
    uint32_t nbSize;
    if (next != 0 && (~g.ld32(next + 0x10) & 1u) != 0)
    {
        g.st32(nb + 4, g.ld32(next + 4));
        const uint32_t n2 = g.ld32(block + 4);
        const uint32_t mine = g.ld32(block + 0xC);
        nbSize = mine - size + g.ld32(n2 + 0xC);
    }
    else
    {
        g.st32(nb + 4, next);
        nbSize = g.ld32(block + 0xC) - size - 0x20;
    }
    g.st32(nb + 0xC, nbSize);
    g.st32(block + 4, nb);
    g.st32(nb + 0x10, 0);
    const uint32_t nbNext = g.ld32(nb + 4);
    g.st32(nb + 8, block);
    if (nbNext != 0)
        g.st32(nbNext + 8, nb);
    const uint32_t owner = g.ld32(block);
    g.st32(block + 0xC, size);
    g.st32(nb, owner);
    ret(ctx, owner);
}
