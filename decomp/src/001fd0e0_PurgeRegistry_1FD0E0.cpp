// 0x1FD0E0 PurgeRegistry(all): walks the map that GetStatic_701A58 (0x1FCBC8) returns (an SGI STL red-black tree:
// node {colour (0 red, 1 black), parent, left, right, key +0x10, entry +0x14}; the static holds the header and the
// node count) and, for every entry unused (+0x50 == 0) or all of them when all != 0: clears +0xC and, when it owns
// a buffer (+8), deletes the buffer and the entry (OperatorDelete 0x2022E0) and erases the node, with
// _Rb_tree_rebalance_for_erase inline (rotations included) and the node going back on the free list at 0x338298.
// The registers that code leaves reach the next call, so they are mirrored as the game has them (a0-t3).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FD0E0, PurgeRegistry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t all = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const int saves[3][2] = {{18, 0x60}, {17, 0x70}, {16, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    const uint32_t itAt = frame.at(0); // the iterator, kept in the frame
    constexpr uint32_t kRed = 0, kBlack = 1, kFreeNodes = 0x338290u;

    // a0-t3 (r4-r11) as the game's code leaves them
    uint64_t r[8];
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto u = [](uint64_t v) { return static_cast<uint32_t>(v); };
    const auto getStatic = [&]() {
        sync();
        call(rdram, ctx, runtime, 0x1FCBC8u, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto colour = [&](uint32_t n) { return g.ld32(n); };
    const auto parent = [&](uint32_t n) { return g.ld32(n + 4u); };
    const auto left = [&](uint32_t n) { return g.ld32(n + 8u); };
    const auto right = [&](uint32_t n) { return g.ld32(n + 0xCu); };

    reload();
    g.st32(itAt, left(g.ld32(getStatic()))); // begin()
    for (;;)
    {
        const uint32_t end = g.ld32(getStatic());
        a1 = sext(g.ld32(itAt));
        g.st32(frame.at(0x10), end);
        if (u(a1) == end)
            break;

        const uint32_t node = u(a1);
        g.st32(frame.at(0x10), node);
        const uint32_t entry = g.ld32(node + 0x14u);
        g.st32(frame.at(0x30), node);
        a2 = sext(itAt);
        // ++it
        if (right(node) != 0)
        {
            g.st32(itAt, right(node));
            while (left(g.ld32(itAt)) != 0)
                g.st32(itAt, left(g.ld32(itAt)));
        }
        else
        {
            a0 = sext(parent(node));
            if (node == right(u(a0)))
            {
                g.st32(itAt, u(a0));
                for (;;)
                {
                    a0 = sext(parent(u(a0)));
                    if (g.ld32(itAt) != right(u(a0)))
                        break;
                    g.st32(itAt, u(a0));
                }
            }
            if (right(g.ld32(itAt)) != u(a0))
                g.st32(itAt, u(a0));
        }
        g.st32(frame.at(0x20), g.ld32(frame.at(0x30)));

        if (g.ld32(entry + 0x50u) != 0 && all == 0)
            continue;
        a0 = sext(g.ld32(entry + 8u));
        g.st32(entry + 0xCu, 0u);
        if (u(a0) == 0)
            continue;
        sync();
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(entry->buffer)
        reload();
        a0 = sext(entry);
        sync();
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(entry)
        reload();
        const uint32_t stat = getStatic();
        t3 = sext(stat);

        // erase the node: _Rb_tree_rebalance_for_erase(z, root, leftmost, rightmost)
        const uint32_t z = g.ld32(frame.at(0x10));
        a1 = sext(z);
        g.st32(frame.at(0x20), z);
        a3 = sext(z);
        g.st32(frame.at(0x40), z);
        const uint32_t header = g.ld32(stat);
        t2 = sext(header + 0xCu);
        t1 = sext(header + 4u);
        a0 = sext(header + 8u);
        const uint32_t rootAt = u(t1), leftmostAt = u(a0), rightmostAt = u(t2);
        uint32_t y = z;
        if (left(z) == 0)
            t0 = sext(right(z));
        else if (right(z) == 0)
            t0 = sext(left(z));
        else
        {
            y = right(z);
            while (left(y) != 0)
                y = left(y);
            t0 = sext(right(y));
        }
        a3 = sext(y);
        uint32_t x = u(t0);
        if (y != z) // y takes z's place
        {
            g.st32(left(z) + 4u, y);
            g.st32(y + 8u, left(z));
            a2 = sext(y);
            if (y != right(z))
            {
                a2 = sext(parent(y));
                if (x != 0)
                    g.st32(x + 4u, u(a2));
                g.st32(parent(y) + 8u, x);
                g.st32(y + 0xCu, right(z));
                g.st32(right(z) + 4u, y);
            }
            if (g.ld32(rootAt) == z)
                g.st32(rootAt, y);
            else if (left(parent(z)) == z)
                g.st32(parent(z) + 8u, y);
            else
                g.st32(parent(z) + 0xCu, y);
            g.st32(y + 4u, parent(z));
            a0 = sext(colour(y));
            g.st32(y, colour(z));
            g.st32(z, u(a0));
            a3 = sext(z);
        }
        else
        {
            a2 = sext(parent(y));
            if (x != 0)
                g.st32(x + 4u, u(a2));
            if (g.ld32(rootAt) == y)
                g.st32(rootAt, x);
            else if (left(parent(y)) == y)
                g.st32(parent(y) + 8u, x);
            else
                g.st32(parent(y) + 0xCu, x);
            if (g.ld32(leftmostAt) == z)
            {
                uint32_t m = parent(z);
                if (right(z) != 0)
                    for (m = x; left(m) != 0;)
                        m = left(m);
                g.st32(leftmostAt, m);
            }
            if (g.ld32(rightmostAt) == z)
            {
                uint32_t m = parent(z);
                if (left(z) != 0)
                    for (m = x; right(m) != 0;)
                        m = right(m);
                g.st32(rightmostAt, m);
            }
        }

        // rotations, as the game has them inline (a0 / a1 hold the rotated pair)
        const auto rotateLeft = [&](uint32_t n, uint64_t &reg) { // reg = n->right moves up
            const uint32_t up = right(n);
            reg = sext(up);
            g.st32(n + 0xCu, left(up));
            if (left(up) != 0)
                g.st32(left(up) + 4u, n);
            g.st32(up + 4u, parent(n));
            if (g.ld32(rootAt) == n)
                g.st32(rootAt, up);
            else if (n == left(parent(n)))
                g.st32(parent(n) + 8u, up);
            else
                g.st32(parent(n) + 0xCu, up);
            g.st32(up + 8u, n);
            g.st32(n + 4u, up);
        };
        const auto rotateRight = [&](uint32_t n, uint64_t &reg) { // reg = n->left moves up
            const uint32_t up = left(n);
            reg = sext(up);
            g.st32(n + 8u, right(up));
            if (right(up) != 0)
                g.st32(right(up) + 4u, n);
            g.st32(up + 4u, parent(n));
            if (g.ld32(rootAt) == n)
                g.st32(rootAt, up);
            else if (n == right(parent(n)))
                g.st32(parent(n) + 0xCu, up);
            else
                g.st32(parent(n) + 8u, up);
            g.st32(up + 0xCu, n);
            g.st32(n + 4u, up);
        };
        const auto blackOrNone = [&](uint32_t n) { return n == 0 || colour(n) == kBlack; };

        if (colour(u(a3)) != kRed) // a black node went: fix the colours
        {
            while (u(t0) != g.ld32(rootAt) && (u(t0) == 0 || colour(u(t0)) == kBlack))
            {
                const uint32_t xp = u(a2);
                a0 = sext(left(xp));
                if (u(t0) == u(a0)) // x is a left child
                {
                    a0 = sext(right(xp));
                    if (colour(u(a0)) == kRed)
                    {
                        g.st32(u(a0), kBlack);
                        g.st32(xp, kRed);
                        rotateLeft(xp, a0);
                        a0 = sext(right(xp));
                    }
                    const uint32_t w = u(a0);
                    a1 = sext(left(w));
                    if (blackOrNone(u(a1)) && blackOrNone(right(w)))
                    {
                        g.st32(w, kRed);
                        t0 = a2;
                        a2 = sext(parent(u(t0)));
                        continue;
                    }
                    if (blackOrNone(right(w)))
                    {
                        if (u(a1) != 0)
                            g.st32(u(a1), kBlack);
                        g.st32(w, kRed);
                        rotateRight(w, a1);
                    }
                    a0 = sext(right(xp));
                    g.st32(u(a0), colour(xp));
                    g.st32(xp, kBlack);
                    if (right(u(a0)) != 0)
                        g.st32(right(u(a0)), kBlack);
                    rotateLeft(xp, a0);
                    break;
                }
                else // the mirror image
                {
                    if (colour(u(a0)) == kRed)
                    {
                        g.st32(u(a0), kBlack);
                        g.st32(xp, kRed);
                        rotateRight(xp, a0);
                        a0 = sext(left(xp));
                    }
                    const uint32_t w = u(a0);
                    a1 = sext(right(w));
                    if (blackOrNone(u(a1)) && blackOrNone(left(w)))
                    {
                        g.st32(w, kRed);
                        t0 = a2;
                        a2 = sext(parent(u(t0)));
                        continue;
                    }
                    if (blackOrNone(left(w)))
                    {
                        if (u(a1) != 0)
                            g.st32(u(a1), kBlack);
                        g.st32(w, kRed);
                        rotateLeft(w, a1);
                    }
                    a0 = sext(left(xp));
                    g.st32(u(a0), colour(xp));
                    g.st32(xp, kBlack);
                    if (left(u(a0)) != 0)
                        g.st32(left(u(a0)), kBlack);
                    rotateRight(xp, a0);
                    break;
                }
            }
            if (u(t0) != 0)
                g.st32(u(t0), kBlack);
        }
        // the node goes back on the free list
        g.st32(u(a3), g.ld32(kFreeNodes + 8u));
        g.st32(kFreeNodes + 8u, u(a3));
        g.st32(stat + 4u, g.ld32(stat + 4u) - 1u);
    }
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    retVoid(ctx);
}
