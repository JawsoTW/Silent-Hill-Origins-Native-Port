// 0x1EC260 CloneNode_1EC260(src): allocates a 0x134-byte node with the allocator from 0x24CB50 (its first word is the
// alloc function, called with (0x134, 0)). The node gets src's words +0/+4/+8 at +4/+8/+0xC, +0 and +0x10..+0x28
// cleared, bytes +0x2C..+0x12B cleared and +0x130 = 1.0. Then the children src+0xC and src+0x10 are cloned, and both
// results go to +0x10 (the game's own quirk: the first clone is overwritten), and +0x24 = 0x1E9F70(src+0x18). When the
// allocation fails the stores still go to the null node at address 0x10 and 0x24.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC260, CloneNode_1EC260, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    const uint32_t w0 = g.ld32(src), w1 = g.ld32(src + 4u), w2 = g.ld32(src + 8u);
    const uint32_t heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t node = call(rdram, ctx, runtime, g.ld32(heap), {0x134u, 0});
    if (node != 0)
    {
        g.st32(node + 4u, w0);
        g.st32(node + 8u, w1);
        g.st32(node + 0xCu, w2);
        g.st32(node, 0);
        g.st32(node + 0x18u, 0);
        g.st32(node + 0x14u, 0);
        g.st32(node + 0x10u, 0);
        g.st32(node + 0x12Cu, 0);
        g.st32(node + 0x24u, 0);
        g.st32(node + 0x1Cu, 0);
        g.st32(node + 0x20u, 0);
        g.st32(node + 0x28u, 0);
        for (uint32_t k = 0x12Bu; k >= 0x2Cu; --k)
            g.st8(node + k, 0);
        g.st32(node + 0x130u, 0x3F800000u);
    }
    const uint32_t left = g.ld32(src + 0xCu);
    if (left != 0)
        g.st32(node + 0x10u, call(rdram, ctx, runtime, 0x1EC260u, {left}));
    const uint32_t right = g.ld32(src + 0x10u);
    if (right != 0)
        g.st32(node + 0x10u, call(rdram, ctx, runtime, 0x1EC260u, {right}));
    g.st32(node + 0x24u, call(rdram, ctx, runtime, 0x1E9F70u, {g.ld32(src + 0x18u)}));
    ret(ctx, node);
}
