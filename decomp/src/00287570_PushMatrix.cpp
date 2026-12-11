// 0x287570 PushMatrix(matrix): pushes a level on the matrix stack at 0x7063B0 (depth +0x610, under 31; slots
// +0x590, each created with 0x24BFD0 the first time it is used): the new top is a copy of the one below, or with a
// matrix given, matrix times the one below (0x24B670(top, matrix, below)). Marks the cached values (+0x6F0, +0x704)
// stale either way; returns 1, or 0 when the stack is full.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x287570, PushMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kStack = 0x7063B0u, kSlots = kStack + 0x590u;
    const uint32_t matrix = arg(ctx, 0);
    const bool room = static_cast<int32_t>(g.ld32(kStack + 0x610u)) < 0x1F;
    if (room)
    {
        const uint32_t depth = g.ld32(kStack + 0x610u) + 1u;
        g.st32(kStack + 0x610u, depth);
        if (g.ld32(kSlots + depth * 4u) == 0)
        {
            const uint32_t created = call(rdram, ctx, runtime, 0x24BFD0u);
            g.st32(kSlots + g.ld32(kStack + 0x610u) * 4u, created);
        }
        const uint32_t top = g.ld32(kStack + 0x610u);
        const uint32_t to = g.ld32(kSlots + top * 4u), below = g.ld32(kSlots + (top - 1u) * 4u);
        if (matrix == 0)
        {
            for (uint32_t row = 0; row < 4; ++row) // lq / sq: 16-byte aligned
            {
                const uint32_t from = (below + row * 0x10u) & ~0xFu, at = (to + row * 0x10u) & ~0xFu;
                const uint64_t low = g.ld64(from), high = g.ld64(from + 8u);
                g.st64(at, low);
                g.st64(at + 8u, high);
            }
        }
        else
            call(rdram, ctx, runtime, 0x24B670u, {to, matrix, below});
    }
    g.st32(kStack + 0x704u, 0);
    g.st32(kStack + 0x6F0u, 0);
    return ret(ctx, room ? 1u : 0u);
}
