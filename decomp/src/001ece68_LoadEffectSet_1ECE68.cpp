// 0x1ECE68 LoadEffectSet_1ECE68(obj, name): with both, finds the set 0x2EEB08(name, 0x6A1E98) and allocates two
// arrays of its count (+4) words (the allocator of 0x24CB50; the second cleared with 0x3124F4), clears the first
// and walks obj twice with 0x255168(obj, 0x1ED0F8 / 0x1ED1F8, &{first, name, second, found}); the result is a new
// 12-byte node {obj, found, second} (0x2023C0). The first array is freed again. Returns the node, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECE68, LoadEffectSet_1ECE68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (reg64(ctx, 4) == 0 || reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    Frame f(ctx, 0x80);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x255168 sees next to the block
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t at[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    const uint32_t set = call(rdram, ctx, runtime, 0x2EEB08u, {name, 0x6A1E98u});
    if (set == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t first = call(rdram, ctx, runtime, g.ld32(heap), {g.ld32(set + 4u) << 2, 0});
    if (first == 0)
    {
        ret(ctx, 0);
        return;
    }
    heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t second = call(rdram, ctx, runtime, g.ld32(heap), {g.ld32(set + 4u) << 2, 0});
    call(rdram, ctx, runtime, 0x3124F4u, {second, 0, g.ld32(set + 4u) << 2});
    uint32_t node = 0;
    if (second != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(set + 4u));
        for (int32_t k = 0; k < n; ++k)
            g.st32(first + static_cast<uint32_t>(k) * 4u, 0);
        const uint32_t block = f.at(0);
        g.st32(block + 4u, name);
        g.st32(block, first);
        g.st32(block + 0xCu, 0);
        g.st32(block + 8u, second);
        call(rdram, ctx, runtime, 0x255168u, {obj, 0x1ED0F8u, block});
        call(rdram, ctx, runtime, 0x255168u, {obj, 0x1ED1F8u, block});
        node = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2});
        const uint32_t found = g.ld32(block + 0xCu);
        g.st32(node, obj);
        g.st32(node + 8u, second);
        g.st32(node + 4u, found);
    }
    heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    call(rdram, ctx, runtime, g.ld32(heap + 4u), {first});
    ret(ctx, node);
}
