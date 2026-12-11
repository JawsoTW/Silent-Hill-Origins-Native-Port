// 0x24EEC0 HeapAllocBlock(heap, size): rounds size up to 32 bytes and takes the first free block (flag bit 0 at
// +0x10 clear, size at +0xC) of heap's list (from heap+4, linked by +4) that is big enough; NULL when none is.
// A block more than 0x40 bytes bigger is split (0x24ED20(block, size)). When the block was heap's first free one,
// heap+4 moves on past the used blocks. Marks the block used and returns its data (block + 0x20).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24EEC0, HeapAllocBlock24EEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t heap = arg(ctx, 0);
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t need = sx(reg(ctx, 5) + 0x1Fu) & ~uint64_t{0x1F}; // compared as 64-bit values, as the game does
    uint32_t found = 0;
    for (uint32_t block = g.ld32(heap + 4u); block != 0 && found == 0;) {
        if ((g.ld32(block + 0x10u) & 1u) == 0 && !(sx(g.ld32(block + 0xCu)) < need))
            found = block;
        block = g.ld32(block + 4u);
    }
    if (found == 0)
        return ret(ctx, 0);
    const uint32_t blockSize = g.ld32(found + 0xCu);
    if (sx(static_cast<uint32_t>(need) + 0x40u) < sx(blockSize)) {
        setReg(ctx, 3, blockSize);
        call(rdram, ctx, runtime, 0x24ED20u, {found, static_cast<uint32_t>(need)});
    }
    if (found == g.ld32(heap + 4u)) {
        uint32_t next;
        do {
            next = g.ld32(g.ld32(heap + 4u) + 4u);
            g.st32(heap + 4u, next);
        } while (next != 0 && (g.ld32(next + 0x10u) & 1u));
    }
    g.st32(found + 0x10u, 1);
    setReg(ctx, 3, 1);
    return ret(ctx, found + 0x20u);
}
