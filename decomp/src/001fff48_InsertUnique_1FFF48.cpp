// 0x1FFF48 InsertUnique(result, tree, key): a red-black tree map's insert_unique by a 32-bit key (unsigned, node
// +0x10; header +0 colour, +4 root / parent, +8 leftmost / left, +0xC right). It finds the parent y for the key; if
// the node before the place (y, or y's predecessor when the key went left and y isn't the first node) has a smaller
// key, the key is new: inserted with 0x1FFBB8(&it, tree, 0, y, key), result = {it, 1}. Otherwise result = {that
// node, 0}. The iterator lives on the stack. Returns result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FFF48, InsertUnique, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t result = arg(ctx, 0), tree = arg(ctx, 1), key = arg(ctx, 2);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t it = frame.at(0);

    uint32_t y = g.ld32(tree); // the header
    bool less = true;
    for (uint32_t x = g.ld32(y + 4u); x != 0;)
    {
        y = x;
        less = g.ld32(key) < g.ld32(y + 0x10u);
        x = less ? g.ld32(y + 8u) : g.ld32(y + 0xCu);
    }
    g.st32(it, y);
    setReg(ctx, 6, 0u);
    setReg(ctx, 7, y);
    setReg(ctx, 8, key);

    const auto insert = [&](uint32_t at) {
        call(rdram, ctx, runtime, 0x1FFBB8u, {at, tree, 0u, y, key});
        g.st32(result + 4u, 1u);
        g.st32(result, g.ld32(at));
    };

    if (less)
    {
        const uint32_t first = g.ld32(g.ld32(tree) + 8u);
        g.st32(frame.at(0x10), first);
        if (y == first)
        {
            insert(frame.at(0x20));
            ret(ctx, result);
            return;
        }
        // --it
        const uint32_t node = y;
        setReg(ctx, 9, it);
        if (g.ld32(node) == 0 && g.ld32(g.ld32(node + 4u) + 4u) == node) // red and the header
            g.st32(it, g.ld32(node + 0xCu));
        else if (g.ld32(node + 8u) != 0)
        {
            uint32_t at = g.ld32(node + 8u);
            while (g.ld32(at + 0xCu) != 0)
                at = g.ld32(at + 0xCu);
            g.st32(it, at);
        }
        else
        {
            uint32_t parent = g.ld32(node + 4u);
            g.st32(it, parent);
            uint32_t child = node;
            while (child == g.ld32(parent + 8u))
            {
                child = g.ld32(it);
                parent = g.ld32(parent + 4u);
                g.st32(it, parent);
            }
            setReg(ctx, 4, parent);
        }
    }

    const uint32_t before = g.ld32(it);
    if (g.ld32(before + 0x10u) < g.ld32(key))
    {
        insert(frame.at(0x10));
        ret(ctx, result);
        return;
    }
    g.st32(result, before);
    g.st32(result + 4u, 0u);
    ret(ctx, result);
}
