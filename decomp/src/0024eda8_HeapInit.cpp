// 0x24EDA8 HeapInit(heap, size): makes the area [heap, heap + size) one free block: the first block starts at
// heap + 0x27 rounded down to 32, its size is the end (rounded down to 32) minus that minus 0x20; under 32 bytes
// it gives up with 0. Block = {heap +0, 0 +4, 0 +8, size +0xC, 0 +0x10}; heap->+0 and +4 = the block. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24EDA8, HeapInit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0);
    const uint32_t block = (heap + 0x27) & ~0x1Fu;
    const uint32_t size = ((heap + arg(ctx, 1)) & ~0x1Fu) - block - 0x20;
    if (static_cast<int32_t>(size) < 0x20)
        return ret(ctx, 0);
    g.st32(block + 0xC, size);
    g.st32(block, heap);
    g.st32(block + 4, 0);
    g.st32(block + 8, 0);
    g.st32(block + 0x10, 0);
    g.st32(heap + 4, block);
    g.st32(heap, block);
    ret(ctx, 1);
}
