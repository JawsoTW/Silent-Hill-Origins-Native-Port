// 0x1FCBC8 GetStatic_701A58(): the function-local static map at 0x701A58 (guard 0x701A64): the first time, its
// 0x18-byte header node comes from the free list at 0x338290+8 (or 0x1DA4D8(0x18) when that is empty) and is set
// up empty as in InitMapHeader ({+0 0, +4 0, +8 itself, +0xC itself}; map {+0 header, +4 size 0, +8 byte 0}), the
// guard is set and the destructor 0x1FCB50 is registered with atexit (0x314EB8). Returns 0x701A58.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FCBC8, GetStatic_701A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kMap = 0x701A58u, kGuard = 0x701A64u, kNodePool = 0x338290u;
    if (g.ld32(kGuard) == 0)
    {
        uint32_t header = g.ld32(kNodePool + 0x8u);
        g.st32(kMap + 0x0u, 0);
        if (header == 0)
            header = call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u});
        else
            g.st32(kNodePool + 0x8u, g.ld32(header));
        g.st32(kMap + 0x0u, header);
        g.st8(kMap + 0x8u, 0);
        g.st32(kMap + 0x4u, 0);
        g.st32(header + 0x0u, 0);
        g.st32(g.ld32(kMap) + 0x4u, 0);
        const uint32_t h1 = g.ld32(kMap);
        g.st32(h1 + 0x8u, h1);
        const uint32_t h2 = g.ld32(kMap);
        g.st32(h2 + 0xCu, h2);
        g.st32(kGuard, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1FCB50u, 1u});
    }
    ret(ctx, kMap);
}
