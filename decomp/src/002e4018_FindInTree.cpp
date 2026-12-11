// 0x2E4018 FindInTree (node, &found, test, data, self): searches the tree under node (or the root at gp-0x6F98) for an entry that
// test(root, entry, data) accepts (returns 1): with self = 1 node itself is tried first; then each child (ring at +0x10,
// links 0x18 into the entry) and, depth first, its own children; returns the entry (0 when none) and sets found
// (when given) to node for a direct hit (the top node for a child hit; 0 when none)
#include "decomp_d.h"

PS2X_DECOMP(0x2E4018, FindInTree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint64_t found64 = reg64(ctx, 5), test64 = reg64(ctx, 6), data64 = reg64(ctx, 7), self = reg64(ctx, 8);
    const uint32_t found = static_cast<uint32_t>(found64);
    const uint64_t node64 = reg64(ctx, 4) != 0 ? reg64(ctx, 4) : static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x6BB070u - 0x6F98u))));
    const uint32_t node = static_cast<uint32_t>(node64);
    if (self == 1)
    {
        setReg64(ctx, 4, node64);
        setReg64(ctx, 5, node64);
        setReg64(ctx, 6, data64);
        jal(rdram, ctx, runtime, static_cast<uint32_t>(test64));
        if (reg64(ctx, 2) == 1)
        {
            if (found != 0)
                g.st32(found, node);
            setReg64(ctx, 2, node64);
            retVoid(ctx);
            return;
        }
    }
    const uint32_t head = node + 0x10;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t entry = link - 0x18;
        setReg64(ctx, 4, node64);
        setReg(ctx, 5, entry);
        setReg64(ctx, 6, data64);
        jal(rdram, ctx, runtime, static_cast<uint32_t>(test64));
        if (reg64(ctx, 2) == 1)
        {
            if (found != 0)
                g.st32(found, node);
            ret(ctx, entry);
            return;
        }
        setReg(ctx, 4, entry);
        setReg64(ctx, 5, found64);
        setReg64(ctx, 6, test64);
        setReg64(ctx, 7, data64);
        setReg(ctx, 8, 0);
        jal(rdram, ctx, runtime, 0x2E4018u);
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    if (found != 0)
        g.st32(found, 0);
    ret(ctx, 0);
}
