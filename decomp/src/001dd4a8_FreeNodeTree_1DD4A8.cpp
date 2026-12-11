// 0x1DD4A8 FreeNodeTree(node): puts a node, its siblings and (recursively) their children back on the free list.
// The links sit at node + [0x33E664] (+0x20 first child, +0x24 next sibling); each freed node's +0x20 link takes the
// old free head [0x33E668] and becomes the head. Children are freed before their parent. Returns [0x33E664] (the
// delay slot's load), or leaves v0 as it was for no node.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD4A8, FreeNodeTree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t node = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}, {31, 0x0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto restore = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    };
    constexpr uint32_t kLinkOffset = 0x33E664u, kFreeHead = 0x33E668u;
    if (node == 0)
    {
        restore();
        return retVoid(ctx);
    }
    do
    {
        const uint32_t links = node + g.ld32(kLinkOffset);
        const uint32_t child = g.ld32(links + 0x20u), next = g.ld32(links + 0x24u);
        if (child != 0)
        {
            setReg(ctx, 4, child);
            call(rdram, ctx, runtime, 0x1DD4A8u, {}); // FreeNodeTree
        }
        g.st32(node + g.ld32(kLinkOffset) + 0x20u, g.ld32(kFreeHead));
        g.st32(kFreeHead, node);
        node = next;
    } while (node != 0);
    restore();
    return ret(ctx, g.ld32(kLinkOffset));
}
