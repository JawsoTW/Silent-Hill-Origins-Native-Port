// 0x1A9C20 SiftHeap_1A9C20(heap, hole, n, item): the heap adjust of an array of n pointers ordered by the float at
// +0xC (smallest on top): the hole at `hole` moves down to a leaf through the smaller child, then item goes back up
// while its key is below its parent's (not above `hole`) and is stored there. Returns the address it went to.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A9C20, SiftHeap_1A9C20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), item = arg(ctx, 3);
    const int32_t top = static_cast<int32_t>(arg(ctx, 1)), n = static_cast<int32_t>(arg(ctx, 2));
    auto at = [&](int32_t i) { return heap + (static_cast<uint32_t>(i) << 2); };
    int32_t hole = top;
    int32_t child = 2 * hole + 2;
    while (child < n)
    {
        const float left = g.ldf(g.ld32(at(child) - 4u) + 0xCu);
        const float right = g.ldf(g.ld32(at(child)) + 0xCu);
        ctx->f[0] = right;
        if (FPU_C_OLT_S(left, right))
            --child;
        g.st32(at(hole), g.ld32(at(child)));
        hole = child;
        child = 2 * hole + 2;
    }
    if (child == n)
    {
        g.st32(at(hole), g.ld32(at(child) - 4u));
        hole = child - 1;
    }
    int32_t parent = (hole - 1) / 2;
    while (top < hole)
    {
        const uint32_t up = g.ld32(at(parent));
        const float key = g.ldf(up + 0xCu);
        ctx->f[0] = key;
        if (!FPU_C_OLT_S(g.ldf(item + 0xCu), key))
            break;
        g.st32(at(hole), up);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    g.st32(at(hole), item);
    setReg(ctx, 3, static_cast<uint32_t>(parent));
    ret(ctx, at(hole));
}
