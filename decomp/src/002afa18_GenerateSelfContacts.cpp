// 0x2AFA18 GenerateSelfContacts (world): for each island (world+0xD4, 0x28 bytes, world+0xC8 of them) without bit 0 of +0x18: every body of it
// (+0 list, +0xC count) with two or more parts and bit 4 of +8 gets a self pair (0x14 bytes at world+0x80, used +0x84
// of +0x88: body, 0x8000, body, 0x8000, body+0x1C); the new pairs go to 0x2C4B30 with the free contact records (world+0x8C,
// 0xE0 bytes, used +0x90 of +0x94), and the contacts it makes are pushed on the island's contact chain (+4, linked at
// contact+0xDC). Returns world
#include "decomp_d.h"

PS2X_DECOMP(0x2AFA18, GenerateSelfContacts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t w = arg(ctx, 0);
    for (uint32_t i = 0; i < g.ld32(w + 0xC8); ++i)
    {
        const uint32_t island = g.ld32(w + 0xD4) + i * 0x28;
        if (g.ld32(island + 0x18) & 1)
            continue;
        const uint32_t start = g.ld32(w + 0x84);
        for (uint32_t j = 0; j < g.ld32(island + 0xC); ++j)
        {
            const uint32_t body = g.ld32(g.ld32(island) + j * 4);
            if (g.ld16(body + 0xC) < 2 || (g.ld32(body + 8) & 0x10) == 0)
                continue;
            const uint32_t n = g.ld32(w + 0x84);
            if (!(n < g.ld32(w + 0x88)))
                continue;
            const uint32_t pair = g.ld32(w + 0x80) + n * 0x14;
            g.st32(w + 0x84, n + 1);
            g.st32(pair, body);
            g.st32(pair + 8, body);
            g.st16(pair + 4, 0x8000);
            const uint32_t material = g.ld32(body + 0x1C);
            g.st16(pair + 0xC, 0x8000);
            g.st32(pair + 0x10, material);
        }
        const uint32_t pairs = g.ld32(w + 0x84) - start;
        const uint32_t used = g.ld32(w + 0x90);
        const uint32_t made = jal(rdram, ctx, runtime, 0x2C4B30u,
            {w, g.ld32(w + 0x80) + start * 0x14, pairs, g.ld32(w + 0x8C) + used * 0xE0, g.ld32(w + 0x94) - used});
        if (made == 0)
            continue;
        uint32_t off = g.ld32(w + 0x90) * 0xE0;
        for (uint32_t k = 0; k < made; ++k, off += 0xE0)
        {
            g.st32(g.ld32(w + 0x8C) + off + 0xDC, g.ld32(island + 4));
            g.st32(island + 4, g.ld32(w + 0x8C) + off);
        }
        g.st32(w + 0x90, g.ld32(w + 0x90) + made);
    }
    ret(ctx, w);
}
