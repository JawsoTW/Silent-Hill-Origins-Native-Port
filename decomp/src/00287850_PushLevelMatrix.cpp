// 0x287850 PushLevelMatrix(matrix): pushes a copy of the 64-byte matrix on the stack at 0x7063B0 (depth +0x610 below
// 31; slot +0x590 + 4 * depth, a matrix made with 0x24BFD0 RwMatrixCreate the first time a slot is used) and clears
// +0x704 / +0x6F0 (the cached values); returns 1, or 0 when the stack is full (then only the clearing happens).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x287850, PushLevelMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBase = 0x7063B0u, kSlots = kBase + 0x590u;
    const uint32_t matrix = arg(ctx, 0);
    const uint32_t room = static_cast<int32_t>(g.ld32(kBase + 0x610u)) < 31 ? 1u : 0u;
    if (room)
    {
        const uint32_t depth = g.ld32(kBase + 0x610u) + 1u;
        g.st32(kBase + 0x610u, depth);
        if (g.ld32(kSlots + (depth << 2)) == 0)
        {
            const uint32_t made = call(rdram, ctx, runtime, 0x24BFD0u);
            g.st32(kSlots + (g.ld32(kBase + 0x610u) << 2), made);
        }
        const uint32_t to = g.ld32(kSlots + (g.ld32(kBase + 0x610u) << 2));
        for (uint32_t o = 0; o < 0x40u; o += 0x10u) // lq / sq: 16-byte aligned addresses
        {
            const uint32_t from = (matrix + o) & ~15u, dst = (to + o) & ~15u;
            const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
            g.st64(dst, lo);
            g.st64(dst + 8u, hi);
        }
    }
    setReg(ctx, 3, kBase);
    g.st32(kBase + 0x704u, 0);
    g.st32(kBase + 0x6F0u, 0);
    return ret(ctx, room);
}
