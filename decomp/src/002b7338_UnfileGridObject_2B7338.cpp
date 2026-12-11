// 0x2B7338 UnfileGridObject_2B7338(grid, id): the reverse of FileGridObject_2B7A70. Frees the object's linked
// pairs (FreeLinkedPairs_2B7DE8 on grid +0xC010), then takes its slot (4-byte slots at +0x881E: owner id in the
// low 10 bits, 0x8000 = fills the child, next at +2; 0x3FF ends a list) out of the list it is in, from its +0x20
// halfword (grid + 0x8020 + id * 2: node << 6 | child, child 0x3F = the node's own list, the +0x981C word's low 10
// bits, else the child's halfword at +0x9820, bits 10-14 a count). For a marked slot in a child the count goes
// down by one, except at 31 (saturated), where it is set from the list again (31 when its head is marked, 0 when
// empty; an unmarked head makes the game loop for good). The slot goes on the free list (+0x981A). Then a node
// other than 0 with an empty list whose 8 children are all marked and empty is given back: its parent's child
// halfword (the word's bits 10-19 the parent, bits 20-22 the child) becomes 0x83FF and the node goes on the node
// free list (+0xC00E, kept in its word). v0 as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B7338, UnfileGridObject_2B7338, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0), id = arg(ctx, 1) & 0xFFFF;
    const uint32_t base = grid + 0x8000;
    const Frame frame(ctx, 0x50);
    auto at = [&](uint32_t o) { return frame.at(o); };
    call(rdram, ctx, runtime, 0x2B7DE8u, {g.ld32(base + 0x4010), id});
    auto slot = [&](uint32_t k) { return base + 0x81E + 4 * k; }; // owner / mark; the next index at +2
    auto owner = [&](uint32_t k) { return g.ld16(slot(k)) & 0x3FF; };
    auto node = [&](uint32_t n) { return base + 0x181C + 0x14 * n; };              // the list word
    auto child = [&](uint32_t n, uint32_t c) { return base + 0x1820 + 0x14 * n + 2 * c; };
    // the link that holds the object's slot: the list head copied to local, or a slot's next
    auto find = [&](uint32_t local) {
        uint32_t link = local, k = g.ld16(local);
        if (owner(k) != id && k != 0x3FF)
        {
            do
            {
                link = slot(k) + 2;
                k = g.ld16(link);
            } while (owner(k) != id && k != 0x3FF);
        }
        return link;
    };
    const uint32_t place = g.ld16(base + 0x20 + 2 * id);
    g.st16(at(0), static_cast<uint16_t>(place >> 6));
    g.st16(at(2), static_cast<uint16_t>((place & 0x3F) == 0x3F ? 0xFFFF : place & 0x3F));
    uint32_t gone;
    if (g.ld16(at(2)) == 0xFFFF)
    {
        // the node's own list (the word's low 10 bits)
        const uint32_t n = g.ld16(at(0));
        g.st16(at(4), static_cast<uint16_t>(g.ld16(node(n)) & 0x3FF));
        const uint32_t link = find(at(4));
        gone = g.ld16(link);
        if (link == at(4))
        {
            const uint32_t w = node(g.ld16(at(0)));
            g.st32(w, (g.ld32(w) & 0xFFFFFC00u) | g.ld16(slot(gone) + 2));
        }
        else
            g.st16(link, g.ld16(slot(gone) + 2));
    }
    else
    {
        const uint32_t n = g.ld16(at(0)), c = g.ld16(at(2));
        g.st16(at(6), static_cast<uint16_t>(g.ld16(child(n, c)) & 0x3FF));
        const uint32_t link = find(at(6));
        gone = g.ld16(link);
        if (link == at(6))
        {
            const uint32_t h = child(g.ld16(at(0)), g.ld16(at(2)));
            g.st16(h, static_cast<uint16_t>(g.ld16(slot(gone) + 2) | (g.ld16(h) & 0xFC00)));
        }
        else
            g.st16(link, g.ld16(slot(gone) + 2));
        if (g.ld16(slot(gone)) & 0x8000)
        {
            // a slot that filled the child: one fewer in its count (bits 10-14), recounted when saturated
            const uint32_t h = child(g.ld16(at(0)), g.ld16(at(2)));
            const uint32_t v = g.ld16(h);
            if ((v & 0x7C00) != 0x7C00)
                g.st16(h, static_cast<uint16_t>(v - 0x400));
            else
            {
                const uint32_t head = v & 0x3FF;
                uint32_t count = 0;
                if (head != 0x3FF)
                {
                    // the game's count never moves past the head: 31 when it is marked, for good when it is not
                    if (!(g.ld16(slot(head)) & 0x8000))
                        for (static volatile int never = 0; never == 0;)
                            ;
                    count = 31;
                }
                g.st16(h, static_cast<uint16_t>((g.ld16(h) & 0x83FF) | count << 10));
            }
        }
    }
    // the slot onto the free list
    g.st16(slot(gone) + 2, g.ld16(base + 0x181A));
    g.st16(base + 0x181A, static_cast<uint16_t>(gone));
    const uint32_t n = g.ld16(at(0));
    if (n == 0)
    {
        ret(ctx, base + 4 * gone);
        return;
    }
    const uint32_t own = g.ld16(node(n)) & 0x3FF;
    if (own != 0x3FF)
    {
        ret(ctx, own);
        return;
    }
    // every child marked and empty? (v0 as the game leaves it on the early returns)
    for (uint32_t c = 0; c < 8; ++c)
    {
        if (!(g.ld16(child(n, c)) & 0x8000))
        {
            ret(ctx, (c & 3) == 0 ? c : 0);
            return;
        }
        if ((g.ld16(child(n, c)) & 0x3FF) != 0x3FF)
        {
            ret(ctx, child(n, c));
            return;
        }
    }
    // give the node back
    const uint32_t word = g.ld32(node(n));
    const uint32_t parent = (word >> 10) & 0x3FF, which = (word >> 19) & 0xE;
    const uint32_t at83 = base + 0x14 * parent + which;
    g.st16(at83 + 0x1820, 0x83FF);
    const uint32_t freeHead = g.ld16(base + 0x400E);
    g.st16(base + 0x400E, static_cast<uint16_t>(g.ld16(at(0))));
    g.st32(node(n), freeHead);
    ret(ctx, at83);
}
