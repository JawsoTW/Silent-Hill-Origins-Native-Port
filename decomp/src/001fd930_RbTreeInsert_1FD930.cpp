// 0x1FD930 RbTreeInsert(result, tree, x, y, value): std::_Rb_tree<const char *, ...>::_M_insert for a map keyed
// by C strings (compared with strcmp 0x31287C). The new node (24 bytes: colour, parent, left, right, the 8-byte
// value) comes from the node allocator's free list at 0x338290 + 8, else 0x1DA4D8. It goes left of y when y is the
// header, x is set or the key sorts before y's, else right, keeping the header's leftmost / rightmost up to date;
// then the red-black rebalance (_Rb_tree_rebalance, with both rotations) runs inline. The node count goes up and
// the result iterator points at the new node. Returns result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FD930, RbTreeInsert, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t result64 = reg64(ctx, 4);
    const uint32_t result = static_cast<uint32_t>(result64), tree = arg(ctx, 1), x = arg(ctx, 2), y = arg(ctx, 3),
                   value = arg(ctx, 4);
    const Frame frame(ctx, 0x50);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    enum { kColor = 0x0u, kParent = 0x4u, kLeft = 0x8u, kRight = 0xCu, kValue = 0x10u };
    const uint32_t nodeAllocator = 0x338290u;

    const auto newNode = [&]() {
        uint32_t node = g.ld32(nodeAllocator + 8u); // free list
        if (node != 0)
            g.st32(nodeAllocator + 8u, g.ld32(node));
        else
        {
            call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u});
            node = static_cast<uint32_t>(reg64(ctx, 2));
        }
        if (node + kValue != 0)
            g.stu64(node + kValue, g.ldu64(value)); // construct the value
        return node;
    };

    bool insertLeft = y == g.ld32(tree) || x != 0;
    if (!insertLeft)
    {
        setReg(ctx, 4, g.ld32(value));
        setReg(ctx, 5, g.ld32(y + kValue));
        call(rdram, ctx, runtime, 0x31287Cu, {}); // strcmp(key, key of y)
        insertLeft = static_cast<int64_t>(reg64(ctx, 2)) < 0;
    }
    const uint32_t z = newNode();
    if (insertLeft)
    {
        g.st32(y + kLeft, z);
        const uint32_t header = g.ld32(tree);
        if (y == header)
        {
            g.st32(y + kParent, z); // root
            g.st32(g.ld32(tree) + kRight, z);
        }
        else if (y == g.ld32(header + kLeft))
            g.st32(header + kLeft, z); // leftmost
    }
    else
    {
        g.st32(y + kRight, z);
        const uint32_t header = g.ld32(tree);
        if (y == g.ld32(header + kRight))
            g.st32(header + kRight, z); // rightmost
    }
    g.st32(z + kParent, y);
    g.st32(z + kLeft, 0u);
    g.st32(z + kRight, 0u);
    const uint32_t rootSlot = g.ld32(tree) + kParent;
    g.st32(z + kColor, 0u); // red

    const auto parent = [&](uint32_t n) { return g.ld32(n + kParent); };
    // rotations as _Rb_tree_rotate_left / _right, testing the parent's links in the game's order
    const auto rotateLeft = [&](uint32_t n) {
        const uint32_t r = g.ld32(n + kRight);
        g.st32(n + kRight, g.ld32(r + kLeft));
        if (g.ld32(r + kLeft) != 0)
            g.st32(g.ld32(r + kLeft) + kParent, n);
        g.st32(r + kParent, parent(n));
        if (n == g.ld32(rootSlot))
            g.st32(rootSlot, r);
        else if (n == g.ld32(parent(n) + kLeft))
            g.st32(parent(n) + kLeft, r);
        else
            g.st32(parent(n) + kRight, r);
        g.st32(r + kLeft, n);
        g.st32(n + kParent, r);
    };
    const auto rotateRight = [&](uint32_t n) {
        const uint32_t l = g.ld32(n + kLeft);
        g.st32(n + kLeft, g.ld32(l + kRight));
        if (g.ld32(l + kRight) != 0)
            g.st32(g.ld32(l + kRight) + kParent, n);
        g.st32(l + kParent, parent(n));
        if (n == g.ld32(rootSlot))
            g.st32(rootSlot, l);
        else if (n == g.ld32(parent(n) + kRight))
            g.st32(parent(n) + kRight, l);
        else
            g.st32(parent(n) + kLeft, l);
        g.st32(l + kRight, n);
        g.st32(n + kParent, l);
    };

    uint32_t n = z;
    if (n != g.ld32(rootSlot) && g.ld32(y + kColor) == 0)
    {
        do
        {
            const uint32_t p = parent(n), gp = parent(p);
            const uint32_t gpLeft = g.ld32(gp + kLeft);
            if (p == gpLeft)
            {
                const uint32_t uncle = g.ld32(gp + kRight);
                if (uncle != 0 && g.ld32(uncle + kColor) == 0)
                {
                    g.st32(gpLeft + kColor, 1u);
                    g.st32(uncle + kColor, 1u);
                    g.st32(parent(parent(n)) + kColor, 0u);
                    n = parent(parent(n));
                }
                else
                {
                    if (n == g.ld32(p + kRight))
                    {
                        n = p;
                        rotateLeft(n);
                    }
                    g.st32(parent(n) + kColor, 1u);
                    g.st32(parent(parent(n)) + kColor, 0u);
                    rotateRight(parent(parent(n)));
                }
            }
            else
            {
                const uint32_t uncle = gpLeft;
                if (uncle != 0 && g.ld32(uncle + kColor) == 0)
                {
                    g.st32(p + kColor, 1u);
                    g.st32(uncle + kColor, 1u);
                    g.st32(parent(parent(n)) + kColor, 0u);
                    n = parent(parent(n));
                }
                else
                {
                    if (n == g.ld32(p + kLeft))
                    {
                        n = p;
                        rotateRight(n);
                    }
                    g.st32(parent(n) + kColor, 1u);
                    g.st32(parent(parent(n)) + kColor, 0u);
                    rotateLeft(parent(parent(n)));
                }
            }
        } while (n != g.ld32(rootSlot) && g.ld32(parent(n) + kColor) == 0);
    }
    g.st32(g.ld32(rootSlot) + kColor, 1u); // the root is black
    g.st32(tree + 4u, g.ld32(tree + 4u) + 1u); // node count
    g.st32(result, z);
    setReg64(ctx, 2, result64);
    retVoid(ctx);
}
