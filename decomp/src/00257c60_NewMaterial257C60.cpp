// 0x257C60 NewMaterial257C60(): allocates a material from the free list in the engine-globals word at the offset in
// 0x6B3FC8 (RwFreeList alloc hook, hint 0x30007): refcount halfword +0x18 = 1, colour +4 = {255, 255, 255, 255},
// texture +0 and pipeline +8 = 0, surface properties +0xC..+0x17 copied from the 12 bytes at 0x5C1258 (unaligned
// moves as in the game), then 0x24E560(0x5C1240, material). Returns it, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x257C60, NewMaterial257C60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t slot = g.ld32(0x6B3FC8u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot);
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(slot), 0x30007});
    const uint64_t matv = reg64(ctx, 2);
    const uint32_t mat = static_cast<uint32_t>(matv);
    setReg(ctx, 3, 1);
    if (matv == 0)
        return ret(ctx, 0);
    g.st16(mat + 0x18, 1);
    const uint32_t colour = stackFrame.at(0);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(colour + i, 0xFF);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(mat + 4 + i, g.ld8(colour + i));
    g.st32(mat, 0);
    g.st32(mat + 8, 0);
    uint64_t props = 0;
    for (uint32_t i = 0; i < 8; ++i)
        props |= static_cast<uint64_t>(g.ld8(0x5C1258u + i)) << (i * 8);
    const uint32_t last = g.ld32(0x5C1260u);
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(mat + 0xC + i, static_cast<uint8_t>(props >> (i * 8)));
    g.st32(mat + 0x14, last);
    setReg(ctx, 8, 0x5C1258u);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C1240u, mat});
    setReg64(ctx, 2, matv);
    ctx->pc = reg(ctx, 31);
}
