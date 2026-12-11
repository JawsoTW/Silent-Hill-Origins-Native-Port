// 0x1FDCC0 TreeInsertUnique(result, tree, value): an old SGI STL _Rb_tree::insert_unique for a map keyed by a
// string (strcmp of value +0 against node key +0x10; nodes: colour +0, parent +4, left +8, right +0xC; the header
// at tree +0). Walks down to the insert point, steps the iterator back once (inline decrement) when the key went
// left, and either inserts (0x1FD930(out, tree, x, y, value)) or finds the equal key. result = {iterator, inserted}.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FDCC0, TreeInsertUnique, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t result = arg(ctx, 0), tree = arg(ctx, 1), value = arg(ctx, 2);
    const Frame frame(ctx, 0x90);
    const int saves[5][2] = {{18, 0x60}, {19, 0x50}, {20, 0x40}, {17, 0x70}, {16, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));

    const uint32_t it = frame.at(0);
    uint32_t y = g.ld32(tree);       // the header
    uint32_t x = g.ld32(y + 4u);     // the root
    bool goesLeft = true;
    while (x != 0)
    {
        y = x;
        goesLeft = static_cast<int32_t>(call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(value), g.ld32(y + 0x10u)})) < 0; // strcmp
        x = goesLeft ? g.ld32(y + 8u) : g.ld32(y + 0xCu);
    }
    g.st32(it, y);
    const auto insert = [&](uint32_t out) {
        setReg(ctx, 8, value);
        call(rdram, ctx, runtime, 0x1FD930u, {out, tree, x, y, value});
        g.st32(result + 4u, 1u);
        g.st32(result, g.ld32(out));
        ret(ctx, result);
    };
    if (goesLeft)
    {
        const uint32_t leftmost = g.ld32(g.ld32(tree) + 8u);
        g.st32(frame.at(0x10), leftmost);
        if (y == leftmost) // j == begin()
        {
            insert(frame.at(0x20));
            return;
        }
        // --j
        const uint32_t node = y;
        if (g.ld32(node) == 0 && g.ld32(g.ld32(node + 4u) + 4u) == node) // the header: go to the rightmost
            g.st32(it, g.ld32(node + 0xCu));
        else if (g.ld32(node + 8u) != 0)
        {
            uint32_t n = g.ld32(node + 8u);
            while (g.ld32(n + 0xCu) != 0)
                n = g.ld32(n + 0xCu);
            g.st32(it, n);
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
        }
    }
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(g.ld32(it) + 0x10u), g.ld32(value)})) < 0)
    {
        insert(frame.at(0x10));
        return;
    }
    g.st32(result + 4u, 0u);
    g.st32(result, g.ld32(it));
    ret(ctx, result);
}
