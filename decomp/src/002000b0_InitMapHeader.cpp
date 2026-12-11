// 0x2000B0 InitMapHeader(map): map {+0 header, +4 size 0, +8 byte 0}; the 0x18-byte header node comes from the free
// list at 0x338290+8 (or 0x1DA4D8(0x18) when that is empty) and is set to {+0 0, +4 0, +8 itself, +0xC itself}.
// The header is re-read from the map for every store, as the game does. Returns map.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2000B0, InitMapHeader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t map = arg(ctx, 0);
    constexpr uint32_t kNodePool = 0x338290u;
    g.st32(map + 0x0u, 0);
    uint32_t header = g.ld32(kNodePool + 0x8u);
    if (header == 0)
        header = call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u, kNodePool}); // (a1 still holds the pool)
    else
        g.st32(kNodePool + 0x8u, g.ld32(header));
    g.st32(map + 0x0u, header);
    g.st8(map + 0x8u, 0);
    g.st32(map + 0x4u, 0);
    g.st32(header + 0x0u, 0);
    g.st32(g.ld32(map) + 0x4u, 0);
    const uint32_t h1 = g.ld32(map);
    g.st32(h1 + 0x8u, h1);
    const uint32_t h2 = g.ld32(map);
    g.st32(h2 + 0xCu, h2);
    ret(ctx, map);
}
