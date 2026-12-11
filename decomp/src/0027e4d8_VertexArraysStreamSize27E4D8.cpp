// 0x27E4D8 VertexArraysStreamSize27E4D8(owner) (RenderWare plugin stream size): 0 without the owner's block (plugin
// slot at gp-0x7810), 4 for an empty one; else 4, plus for each 0x40-byte entry: 4, the name (+4) with its 0 when
// there is one (strlen hook, engine globals + 0xF4), 0x10 + the entry's +0x14 bytes, and +0x18 items of a size made
// from the flags (+8): 12 for bit 2, +12 for bit 0x10, +4 for bit 8, +8 for bit 4; then 0x10 more.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x27E4D8, VertexArraysStreamSize27E4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    const uint32_t block = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7810u));
    if (block == 0)
        return ret(ctx, 0);
    uint32_t size = 4;
    for (uint32_t i = 0; i < g.ld32(block); ++i)
    {
        const uint32_t entry = g.ld32(block + 4u) + i * 0x40u;
        size += 4;
        const uint32_t name = g.ld32(entry + 4u), flags = g.ld32(entry + 8u);
        if (name != 0)
            size += 1u + call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xF4u), {name});
        const uint32_t base = (flags & 2u) != 0 ? 0xCu : 0u;
        uint32_t item = (flags & 0x10u) != 0 ? base + 0xCu : base;
        if ((flags & 8u) != 0)
            item += 4u;
        size += 0x10u + g.ld32(entry + 0x14u);
        const uint32_t itemSize = (flags & 4u) != 0 ? item + 8u : item;
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(itemSize)) *
                                static_cast<int32_t>(g.ld32(entry + 0x18u));
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        // a0-a2 as the game's loop leaves them (the next strlen call sees them)
        setReg(ctx, 4, (flags & 4u) != 0 ? static_cast<uint32_t>(product) : (flags & 0x10u));
        setReg(ctx, 5, g.ld32(entry + 0x14u));
        setReg(ctx, 6, item);
        size += static_cast<uint32_t>(product) + 0x10u;
    }
    return ret(ctx, size);
}
