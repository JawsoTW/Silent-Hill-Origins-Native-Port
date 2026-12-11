// 0x24C638 RwFreeListFree24C638(list, entry): gives an entry back to a free list. The list: +0 entry size, +4
// entries per block, +8 the bitmap size, +0x10 the block ring (head sentinel), +0x18 flags. Each block: +0 next,
// +4 prev, +8 the bitmap (one bit per entry, high bit first), then the entries. The block holding entry gets its
// bit cleared; with flags bit 1 a block left empty (0x24C608 AllBytesZero over its bitmap) is unlinked and freed
// (the memory hook at 0x730FC8 + 0x10C). Returns list, or 0 when no block holds the entry.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24C638, RwFreeListFree24C638, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t list = reg64(ctx, 4);
    const uint32_t l = reg(ctx, 4), entry = reg(ctx, 5);
    const uint32_t ring = l + 0x10u, bitmapSize = g.ld32(l + 8u), header = bitmapSize + 8u;
    setReg64(ctx, 17, list); // s0-s2 as the game keeps them (callees save them)
    setReg64(ctx, 18, sext(0x730FC8u));
    // PS2RECOMP-QUIRK: divu by 0 (an entry size of 0) gives 0xFFFFFFFF here and the game's break 7 goes to
    // handleBreak; the EE traps.
    auto divu = [](uint32_t a, uint32_t b) { return b != 0 ? a / b : 0xFFFFFFFFu; };
    uint64_t result = 0;
    for (uint32_t block = g.ld32(ring); block != ring; block = g.ld32(block))
    {
        setReg64(ctx, 16, sext(block));
        const uint32_t first = block + header;
        if (entry < first)
            continue;
        const uint32_t size = g.ld32(l);
        if (g.ld32(l + 4u) * size + first < entry)
            continue;
        if (size == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7
        const uint32_t index = divu(entry - first, size);
        const uint32_t bitmap = block + 8u, at = bitmap + (index >> 3);
        const uint32_t bit = static_cast<uint32_t>(static_cast<int32_t>(0x80) >> ((index - ((index >> 3) << 3)) & 31u));
        g.st8(at, static_cast<uint8_t>(g.ld8(at) & ~(bit & 0xFFu)));
        result = list;
        if ((g.ld32(l + 0x18u) & 2u) != 0)
        {
            setReg64(ctx, 6, sext(bitmap));
            setReg64(ctx, 7, sext(header));
            if (call(rdram, ctx, runtime, 0x24C608u, {bitmap, bitmapSize}) != 0) // the block is empty: free it
            {
                g.st32(g.ld32(block + 4u), g.ld32(block));
                const uint32_t next = g.ld32(block);
                g.st32(next + 4u, g.ld32(block + 4u));
                setReg64(ctx, 5, sext(next));
                call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu), {block});
            }
        }
        break;
    }
    for (int i = 0; i < 3; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
