// 0x1F43A8 DestroyNode(node, flags): the destructor of a settings tree node (node {+0 child count, +4 first child
// link, +8 last child link, +0xC vtable, +0x10 id, +0x14 type, +0x18 value buffer, +0x1C size, +0x20 parent,
// +0x24 vtable}; links {+0 node, +4 next, +8 prev}). Sets the vtable at +0x24 (0x6A2808), deletes the children
// (DeleteListItems), takes its own link out of the parent's child list (if it is there: freed, count lowered),
// frees the value buffer, sets the vtable at +0xC (0x6A2820), frees every link of its own child list from the front,
// and with flags bit 0 frees the node itself.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F43A8, DestroyNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const auto freeMem = [&](uint32_t p) { return call(rdram, ctx, runtime, 0x2022E0u, {p}); }; // OperatorDelete
    // unlinks a link from a list {+0 count, +4 first, +8 last}
    const auto unlink = [&](uint32_t list, uint32_t link) {
        const uint32_t prev = g.ld32(link + 8u), next = g.ld32(link + 4u);
        g.st32(prev == 0 ? list + 4u : prev + 4u, next);
        g.st32(next == 0 ? list + 8u : next + 8u, prev);
    };

    g.st32(node + 0x24u, 0x6A2808u);
    setReg(ctx, 2, 0x6A2808u);
    call(rdram, ctx, runtime, 0x1F4B28u, {node, flags}); // DeleteListItems
    const uint32_t parent = g.ld32(node + 0x20u);
    if (parent != 0)
    {
        g.st32(frame.at(0), node);
        uint32_t link = g.ld32(parent + 4u);
        while (link != 0 && g.ld32(link) != node)
            link = g.ld32(link + 4u);
        if (link != 0)
        {
            unlink(parent, link);
            freeMem(link);
            g.st32(parent, g.ld32(parent) - 1u);
        }
    }
    freeMem(g.ld32(node + 0x18u));
    uint32_t result = 0x6A2820u;
    g.st32(node + 0xCu, 0x6A2820u);
    while (g.ld32(node + 4u) != 0)
    {
        const uint32_t link = g.ld32(node + 4u);
        unlink(node, link);
        freeMem(link);
        g.st32(node, g.ld32(node) - 1u);
        result = 0;
    }
    if (flags & 1u)
        result = freeMem(node);
    ret(ctx, result);
}
