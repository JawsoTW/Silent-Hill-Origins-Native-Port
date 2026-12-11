// 0x1EC538 FreeNode_1EC538(node): frees the children +0xC and +0x10 first (recursively), then the node's data +0x1C
// (when set) and the node itself with the free function (+4) of the allocator from 0x24CB50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC538, FreeNode_1EC538, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const uint32_t left = g.ld32(node + 0xCu);
    setReg(ctx, 4, left);
    if (left != 0)
        call(rdram, ctx, runtime, 0x1EC538u, {left});
    const uint32_t right = g.ld32(node + 0x10u);
    setReg(ctx, 4, right);
    if (right != 0)
        call(rdram, ctx, runtime, 0x1EC538u, {right});
    const uint32_t data = g.ld32(node + 0x1Cu);
    setReg(ctx, 2, data);
    if (data != 0)
    {
        const uint32_t fn = g.ld32(call(rdram, ctx, runtime, 0x24CB50u, {}) + 4u);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {g.ld32(node + 0x1Cu)});
    }
    const uint32_t fn = g.ld32(call(rdram, ctx, runtime, 0x24CB50u, {}) + 4u);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {node});
    retVoid(ctx);
}
