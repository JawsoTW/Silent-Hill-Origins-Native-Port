// 0x282068 CreateSkin (vertexCount, boneCount, usedBoneCount, keepWeightCount, weights, boneIndices, matrices): makes a skin record
// (0x48 bytes from the allocator hook 0x730FC8+0x118 on the heap word at 0x67E6E0+0x18, cleared). Unless keepWeightCount, +0x10 =
// the most weights any vertex uses (1-4: leading non-zero words of its 16-byte weight row). Unless usedBoneCount is given, the
// bones the weighted slots name (bytes of each vertex's index word) are listed once each in a stack buffer. One block
// (hook +0x108) then holds the used-bone list (+8, count +4), boneCount 64-byte matrices (+0xC, rounded up to 16; copied
// last to first with lq/sq), the index words (+0x14) and the weight rows (+0x18); +0 = boneCount. When that block can't be
// had the record is freed (hook +0x11C) and 0 returned
#include "decomp_d.h"

PS2X_DECOMP(0x282068, CreateSkin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1B0);
    const uint32_t count = arg(ctx, 0), bones = arg(ctx, 1), givenUsed = arg(ctx, 2), keepWeightCount = arg(ctx, 3);
    const uint32_t weights = reg(ctx, 8), indices = reg(ctx, 9), matrices = reg(ctx, 10);
    const uint32_t sp = frame.at(0), usedCount = sp + 0x100; // the used-bone list is built at sp, its length at sp + 0x100
    const uint32_t hooks = 0x730FC8u, heapWord = 0x67E6E0u + 0x18;
    g.st32(usedCount, givenUsed);
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x118), {g.ld32(heapWord), 0x30116});
    const uint32_t skin = static_cast<uint32_t>(reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x3124F4u, {skin, 0, 0x48});
    const uint32_t maxWeights = skin + 0x10;
    if (keepWeightCount == 0)
    {
        g.st32(maxWeights, 1);
        bool full = false;
        for (uint32_t i = 0; i < count && !full; ++i)
        {
            const uint32_t row = weights + i * 16;
            for (uint32_t k = g.ld32(maxWeights); k < 4 && g.ld32(row + k * 4) != 0;)
            {
                g.st32(maxWeights, ++k);
                if (k == 4)
                    full = true;
            }
        }
    }
    uint32_t used = givenUsed;
    if (givenUsed == 0)
    {
        g.st32(usedCount, 0);
        for (uint32_t i = 0; i < count; ++i)
            for (uint32_t j = 0; j < g.ld32(maxWeights); ++j)
            {
                if (g.ld32(weights + i * 16 + j * 4) == 0)
                    continue;
                const uint32_t bone = (g.ld32(indices + i * 4) >> ((j * 8) & 31)) & 0xFF;
                const uint32_t listed = g.ld32(usedCount);
                bool fresh = true;
                for (uint32_t k = 0; k < listed && fresh; ++k)
                    fresh = g.ld8(sp + k) != bone;
                if (fresh)
                {
                    g.st8(sp + listed, bone);
                    g.st32(usedCount, listed + 1);
                }
            }
        used = g.ld32(usedCount);
    }
    const uint32_t size = count * 0x14 + (bones << 6) + used + 0xF;
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {size, 0x30116});
    const uint32_t block = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(skin + 0x44, block);
    if (block == 0)
    {
        jal(rdram, ctx, runtime, g.ld32(hooks + 0x11C), {g.ld32(heapWord), skin});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {block, 0, size});
    const uint32_t list = g.ld32(skin + 0x44);
    const uint32_t mats = (list + used + 0xF) & ~0xFu;
    g.st32(skin + 0x0, bones);
    g.st32(skin + 0x4, used);
    g.st32(skin + 0x8, list);
    g.st32(skin + 0xC, mats);
    g.st32(skin + 0x18, mats + (bones << 6) + (count << 2));
    g.st32(skin + 0x14, mats + (bones << 6));
    if (used != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {list, sp, used});
    if (matrices != 0)
    {
        for (uint32_t b = g.ld32(skin) - 1; b != 0xFFFFFFFFu; --b) // last matrix first, 16 bytes at a time (lq/sq round down)
            for (uint32_t q = 0; q < 64; q += 16)
            {
                const uint32_t from = (matrices + b * 64 + q) & ~0xFu, to = (g.ld32(skin + 0xC) + b * 64 + q) & ~0xFu;
                for (uint32_t w = 0; w < 16; w += 4)
                    g.st32(to + w, g.ld32(from + w));
            }
    }
    if (indices != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(skin + 0x14), indices, count << 2});
    if (weights != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(skin + 0x18), weights, count << 4});
    ret(ctx, skin);
}
