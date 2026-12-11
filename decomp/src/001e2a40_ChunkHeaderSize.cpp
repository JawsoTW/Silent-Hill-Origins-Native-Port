// 0x1E2A40 ChunkHeaderSize(chunk): by the kind word at the record the first word of chunk points to: 0x1101 or 0x1102
// -> (word at +0x10 of the object at chunk+0x14) + 4; 0x1103 -> count (chunk+4) * 20 + 0x18; 0x1104 -> count * 28 +
// 0x30; anything else (or chunk 0) -> 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E2A40, ChunkHeaderSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t chunk = arg(ctx, 0);
    uint32_t size = 0;
    if (chunk != 0)
    {
        const uint32_t kind = g.ld32(g.ld32(chunk));
        if (kind == 0x1101u || kind == 0x1102u)
            size = g.ld32(g.ld32(chunk + 0x14u) + 0x10u) + 4u;
        else if (kind == 0x1103u)
            size = g.ld32(chunk + 4u) * 20u + 0x18u;
        else if (kind == 0x1104u)
            size = g.ld32(chunk + 4u) * 28u + 0x30u;
    }
    ret(ctx, size);
}
