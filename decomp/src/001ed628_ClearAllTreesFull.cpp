// 0x1ED628 ClearAllTreesFull(set): for each of the count (set+4) pairs at (set+8), 8 bytes each: the tree at
// pair.second gets what TreeClear_1E7EC8 (0x1ED3E0) does, written out here for the root (node+0x12C = 0; 0x1E7EC8
// when node+0 and both table entries are set) with 0x1ED3E0 for its two children. Returns 0 (the count when <= 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED628, ClearAllTreesFull, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCount = 0x4, kPairs = 0x8;
    const uint32_t set = arg(ctx, 0);
    uint32_t pair = g.ld32(set + kPairs);
    int32_t n = static_cast<int32_t>(g.ld32(set + kCount));
    if (n <= 0)
        return ret(ctx, static_cast<uint32_t>(n));
    for (int32_t i = 0; i < n; pair += 8u)
    {
        const uint32_t node = g.ld32(pair + 4u);
        const uint32_t owner = g.ld32(node);
        g.st32(node + 0x12Cu, 0);
        setReg(ctx, 6, owner);
        if (owner != 0)
        {
            const uint32_t tab = g.ld32(g.ld32(node + 4u) + 8u);
            const uint32_t ia = (g.ld32(node + 8u) << 2) + tab;
            const uint32_t ib = (g.ld32(node + 0xCu) << 2) + tab;
            const uint32_t a = g.ld32(ia), b = g.ld32(ib);
            setReg(ctx, 2, ia);
            setReg(ctx, 4, a);
            setReg(ctx, 5, b);
            if (a != 0 && b != 0)
            {
                setReg(ctx, 7, 0);
                call(rdram, ctx, runtime, 0x1E7EC8u);
            }
        }
        uint32_t child = g.ld32(node + 0x14u);
        setReg(ctx, 4, child);
        if (child != 0)
            call(rdram, ctx, runtime, 0x1ED3E0u);
        child = g.ld32(node + 0x10u);
        setReg(ctx, 4, child);
        if (child != 0)
            call(rdram, ctx, runtime, 0x1ED3E0u);
        ++i;
        n = static_cast<int32_t>(g.ld32(set + kCount));
    }
    ret(ctx, 0);
}
