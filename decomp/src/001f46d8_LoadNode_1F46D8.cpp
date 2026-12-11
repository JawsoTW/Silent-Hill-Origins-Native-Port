// 0x1F46D8 LoadNode(parent, &cursor, flags): reads one node that SaveNode wrote at *cursor (header {id, size (16
// bits) | child count & 0xFFF << 16 | type << 28}, then the value) and moves the cursor past the value. The node is
// the parent itself when the ids match, else the first child found by FindById10(child, id, 0); when there is none
// a new 0x28-byte node is made (0x2023C0(0x28, 2); vtables 0x6A2820 / 0x6A2808, id, type, parent, rest 0) and linked
// at the end of the parent's child list (0x202160(0xC) link). Its value is set (SetValueBuffer(node, value, size)).
// With flags bit 0 a {length, bytes} string after it is skipped. Then the children are read into it, one call each
// (the count read again every time). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F46D8, LoadNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t parent = arg(ctx, 0), cursor = arg(ctx, 1);
    const uint32_t flags = arg(ctx, 2) & 0xFFFFu;
    const Frame frame(ctx, 0xB0);

    const uint32_t header = g.ld32(cursor);
    const uint32_t value = header + 8u;
    g.st32(cursor, value + g.ld16(header + 4u));
    const uint32_t type = g.ld32(header + 4u) >> 28;
    const uint32_t id = g.ld32(header);
    const uint32_t size = g.ld16(header + 4u);
    g.st32(frame.at(0), type);

    uint32_t node = g.ld32(parent + 0x10u) == id ? parent : 0u;
    if (node == 0)
    {
        for (uint32_t link = g.ld32(parent + 4u); link != 0 && node == 0; link = g.ld32(link + 4u))
            node = call(rdram, ctx, runtime, 0x1F4EE0u, {g.ld32(link), id, 0u}); // FindById10
    }
    if (node == 0)
    {
        node = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
        g.st32(node + 0xCu, 0x6A2820u);
        g.st32(node + 0x24u, 0x6A2808u);
        g.st32(node + 0x10u, id);
        g.st32(node + 0x14u, g.ld32(frame.at(0)));
        g.st32(node + 0x0u, 0);
        g.st32(node + 0x4u, 0);
        g.st32(node + 0x8u, 0);
        g.st32(node + 0x18u, 0);
        g.st32(node + 0x1Cu, 0);
        g.st32(node + 0x20u, parent);
        setReg(ctx, 3, g.ld32(frame.at(0)));
        call(rdram, ctx, runtime, 0x1F5248u, {node, value, size}); // SetValueBuffer
        const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        const uint32_t last = g.ld32(parent + 8u);
        g.st32(link + 0u, node);
        g.st32(link + 8u, last);
        g.st32(link + 4u, 0);
        if (last != 0)
            g.st32(last + 4u, link);
        if (g.ld32(parent + 4u) == 0)
            g.st32(parent + 4u, link);
        g.st32(parent + 8u, link);
        g.st32(parent, g.ld32(parent) + 1u);
    }
    else
    {
        call(rdram, ctx, runtime, 0x1F5248u, {node, value, size}); // SetValueBuffer
    }
    if (flags & 1u)
    {
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at) + 4u);
    }
    for (uint32_t k = 0; k < (g.ld16(header + 6u) & 0xFFFu); ++k)
        call(rdram, ctx, runtime, 0x1F46D8u, {node, cursor, flags});
    ret(ctx, 0);
}
