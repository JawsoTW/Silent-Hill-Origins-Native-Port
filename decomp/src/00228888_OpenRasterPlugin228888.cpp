// 0x228888 OpenRasterPlugin228888(instance, offset): an engine plugin's open callback. Keeps its offset at
// 0x6B3E98 and sets up its 0x64-byte block in the engine instance (0x730FC8 + offset): the 0x34 bytes from +0x2C
// cleared (0x3124F4 memset), +0 pointing at them, +0x28 / +0x30-+0x40 and byte +0x4C 0, byte +0x4D 0x80, and at
// +0x60 its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: entries of the size at 0x5C0430, the count per
// block at gp - 0x7C3C, alignment 4, gp - 0x7C38 blocks preallocated in the space at 0x702DF8, flags 0x40407).
// With a list it counts the open (0x6B3E9C) and returns instance; else 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x228888, OpenRasterPlugin228888, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t kInstance = 0x730FC8u, kCleared = kInstance + 0x2Cu;
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t offset = reg(ctx, 5);
    g.st32(0x6B3E98u, offset);
    setReg64(ctx, 16, kCleared); // s0-s2 as the game keeps them (callees save them)
    setReg64(ctx, 17, kInstance);
    setReg64(ctx, 18, instance);
    call(rdram, ctx, runtime, 0x3124F4u, {offset + kCleared, 0u, 0x34u}); // memset
    const uint32_t at = g.ld32(0x6B3E98u);
    const uint32_t block = at + kInstance;
    setReg64(ctx, 16, sext(at + kCleared));
    g.st8(block + 0x4Du, 0x80);
    g.st32(block, at + kCleared);
    g.st32(block + 0x38u, 0);
    g.st32(block + 0x3Cu, 0);
    g.st32(block + 0x40u, 0);
    g.st32(block + 0x30u, 0);
    g.st32(block + 0x34u, 0);
    g.st8(block + 0x4Cu, 0);
    g.st32(block + 0x28u, 0);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {g.ld32(0x5C0430u), g.ld32(gp - 0x7C3Cu), 4u, g.ld32(gp - 0x7C38u), 0x702DF8u, 0x40407u});
    g.st32(g.ld32(0x6B3E98u) + kInstance + 0x60u, list);
    uint64_t result = 0;
    if (list != 0)
    {
        g.st32(0x6B3E9Cu, g.ld32(0x6B3E9Cu) + 1u);
        result = instance;
    }
    for (int i = 0; i < 3; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
