// 0x1EC1D0 FreeTree1EC1D0(node): frees a binary tree: first the children at +0x10 and +0x14 (recursively), then the
// item at +0 (0x1ECD58(it), cleared) and the one at +0x24 (0x1EA058(it)); +0x24, +0x10 and +0x14 = 0; then the node
// goes back through the second function of the allocator returned by 0x24CB50(): fn(node).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC1D0, FreeTree1EC1D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4);
    const uint32_t node = static_cast<uint32_t>(node64);
    for (const uint32_t off : {0x10u, 0x14u})
    {
        const uint32_t child = g.ld32(node + off);
        setReg(ctx, 4, child);
        if (child != 0)
            call(rdram, ctx, runtime, 0x1EC1D0u);
    }
    const uint32_t item = g.ld32(node);
    setReg(ctx, 4, item);
    if (item != 0)
    {
        call(rdram, ctx, runtime, 0x1ECD58u);
        g.st32(node, 0);
    }
    const uint32_t extra = g.ld32(node + 0x24u);
    setReg(ctx, 4, extra);
    if (extra != 0)
        call(rdram, ctx, runtime, 0x1EA058u);
    g.st32(node + 0x24u, 0);
    g.st32(node + 0x10u, 0);
    g.st32(node + 0x14u, 0);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, node64);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
