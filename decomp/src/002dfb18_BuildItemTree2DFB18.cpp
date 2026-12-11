// 0x2DFB18 BuildItemTree2DFB18 (owner, items, count): looks up the two templates 0x6AF3D0 and 0x6AF220 (0x2DB348), allocates one buffer
// (0x2DC1D8(.., 0x3080D)) big enough for a root, count item nodes and a count-word array, and builds the root from
// owner (0x2D9990(owner, template1, ctx)) and one node per items[i] (template2) with the stack context {2, 0, 0, the
// callback 0x2E05F0, &next, current}. Globals: gp-0x73F0 root, gp-0x6FC8 the node array, gp-0x73EC count, gp-0x73F4 = 1
// on success, after which the root is handed (0x2D9CF0(root, 5, 1, {count, array})). If the root fails the buffer is freed
// (0x2DC200); if a node fails, the nodes built so far (newest first) and the root are released (0x2D9AD0(.., 0)) and the
// globals cleared, but the buffer is kept. Returns 1 on success, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DFB18, BuildItemTree2DFB18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), items = arg(ctx, 1), count = arg(ctx, 2), gp = reg(ctx, 28);
    const Frame frame(ctx, 0xD0);
    const uint32_t rootTemplate = jal(rdram, ctx, runtime, 0x2DB348u, {0x6AF3D0u});
    const uint32_t itemTemplate = jal(rdram, ctx, runtime, 0x2DB348u, {0x6AF220u});
    const uint32_t itemPart = g.ld16(itemTemplate + 0x14) * 8 + g.ld16(itemTemplate + 0x16) * 8 + 0x28;
    const uint32_t size = (count + 1) * 0x18 + (g.ld16(rootTemplate + 0x14) * 8 + g.ld16(rootTemplate + 0x16) * 8 + 0x1C) + itemPart + count * 4;
    setReg(ctx, 6, itemPart); // left in a2 by the game's size sum
    const uint32_t buffer = jal(rdram, ctx, runtime, 0x2DC1D8u, {size, 0x3080Du});
    if (buffer == 0)
    {
        ret(ctx, 0);
        return;
    }
    // the build context: +0 2, +4 / +8 0, +0xC callback, +0x10 -> the next free byte (+0x20), +0x14 the current node
    const uint32_t build = frame.at(0x10), next = frame.at(0x30);
    g.st32(build + 8, 0);
    g.st32(build + 0, 2);
    g.st32(build + 4, 0);
    g.st32(next, buffer + 0x18);
    g.st32(build + 0xC, 0x2E05F0u);
    g.st32(build + 0x10, next);
    g.st32(build + 0x14, buffer);
    const uint32_t root = jal(rdram, ctx, runtime, 0x2D9990u, {owner, rootTemplate, build});
    g.st32(gp - 0x73F0, root);
    if (root == 0)
    {
        jal(rdram, ctx, runtime, 0x2DC200u, {buffer});
        ret(ctx, 0);
        return;
    }
    uint32_t node = g.ld32(next);
    g.st32(gp - 0x6FC8, node); // the node array
    node += count * 4;
    for (uint32_t i = 0; i < count; ++i)
    {
        g.st32(next, node + 0x18);
        g.st32(build + 0x14, node);
        const uint32_t made = jal(rdram, ctx, runtime, 0x2D9990u, {g.ld32(items + i * 4), itemTemplate, build});
        g.st32(g.ld32(gp - 0x6FC8) + i * 4, made);
        if (g.ld32(g.ld32(gp - 0x6FC8) + i * 4) == 0)
        {
            for (int32_t j = static_cast<int32_t>(i) - 1; j != -1; --j)
                jal(rdram, ctx, runtime, 0x2D9AD0u, {g.ld32(g.ld32(gp - 0x6FC8) + j * 4), 0});
            jal(rdram, ctx, runtime, 0x2D9AD0u, {g.ld32(gp - 0x73F0), 0});
            g.st32(gp - 0x73EC, 0);
            g.st32(gp - 0x73F0, 0); // the buffer is not freed here
            ret(ctx, 0);
            return;
        }
        node = g.ld32(next);
    }
    const uint32_t array = g.ld32(gp - 0x6FC8);
    g.st32(gp - 0x73F4, 1);
    g.st32(frame.at(0), count);
    g.st32(frame.at(4), array);
    g.st32(gp - 0x73EC, count);
    jal(rdram, ctx, runtime, 0x2D9CF0u, {g.ld32(gp - 0x73F0), 5, 1, frame.at(0)});
    ret(ctx, 1);
}
