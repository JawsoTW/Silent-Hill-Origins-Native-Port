// 0x1A96F8 AllocSlot_1A98A8(pool, handle): handle = {u16 block, u16 index}. When block is 0xFFFF or index is the last
// (pool+8 - 1): block = 0x1A98C0(pool) (-1 -> returns 0), its header word = (old block << 16) | 0xFFFF and the slot
// is index 0 of it; else the next index of the same block. Returns the slot address (block base 0x1A98A8(pool,
// block) + 4 + index * (pool+4) * 4) and updates *handle.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A96F8, AllocSlot_1A98A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pool = reg64(ctx, 4);
    const uint32_t p = static_cast<uint32_t>(pool), hp = arg(ctx, 1);
    const uint32_t h = g.ld32(hp);
    const uint32_t block = h & 0xFFFFu, index = h >> 16;
    uint64_t useBlock = block;
    uint32_t base, newIndex;
    const bool newBlock = block == 0xFFFFu || index == g.ld32(p + 8u) - 1u;
    if (!newBlock)
    {
        setReg64(ctx, 4, pool);
        setReg(ctx, 5, block);
        call(rdram, ctx, runtime, 0x1A98A8u);
        newIndex = index + 1u;
        base = reg(ctx, 2) + 4u + ((g.ld32(p + 4u) * newIndex) << 2);
    }
    else
    {
        setReg64(ctx, 4, pool);
        call(rdram, ctx, runtime, 0x1A98C0u);
        useBlock = reg64(ctx, 2);
        if (useBlock == ~0ull)
            return ret(ctx, 0);
        setReg64(ctx, 4, pool);
        setReg64(ctx, 5, useBlock);
        call(rdram, ctx, runtime, 0x1A98A8u);
        const uint32_t header = reg(ctx, 2);
        g.st32(header, (block << 16) | 0xFFFFu);
        newIndex = 0;
        base = header + 4u;
    }
    g.st32(hp, (newIndex << 16) | static_cast<uint32_t>(useBlock));
    ret(ctx, base);
}
