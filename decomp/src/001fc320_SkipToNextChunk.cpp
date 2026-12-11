// 0x1FC320 SkipToNextChunk(it, found): it {+0 current chunk, +4 wanted id}; chunks {+0 size, +4 type, +8 id,
// +0xC header size} end at a 0 size. Steps over chunks: 0x20000000 / 0x40000000 by size; 0x80000000 by size when
// its id is the wanted one (found = 1), else by its header size (found = 0); any other type stops the walk once
// found is set, else is stepped over by size. Returns the current chunk (or, when stopped, the game's last compare:
// 1 for types above 0x40000000, else 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC320, SkipToNextChunk, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t it = arg(ctx, 0);
    uint32_t found = arg(ctx, 1);
    constexpr uint32_t kGroup = 0x20000000u, kList = 0x40000000u, kTagged = 0x80000000u;
    while (g.ld32(g.ld32(it)) != 0)
    {
        const uint32_t chunk = g.ld32(it);
        const uint32_t type = g.ld32(chunk + 0x4u);
        uint32_t step = g.ld32(chunk);
        if (type == kTagged)
        {
            if (g.ld32(it + 0x4u) == g.ld32(chunk + 0x8u))
                found = 1;
            else
            {
                found = 0;
                step = g.ld32(chunk + 0xCu);
            }
        }
        else if (type != kGroup && type != kList && found != 0)
        {
            setReg(ctx, 5, found);
            ret(ctx, type > kList ? 1u : 0u);
            return;
        }
        g.st32(it, chunk + step);
    }
    setReg(ctx, 5, found);
    ret(ctx, g.ld32(it));
}
