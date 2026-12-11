// 0x2BEFB0 BuildIslands_2BEFB0(islands, nodes, a2, a3, t0 unused, joints, jointCount, contacts, [stack]
// contactCount): groups the bodies joined by joints and touching contacts into islands with a union-find. Each
// body has a node (nodes + 16 x its u16 +0x20: +0 parent, 0 for none and itself for a root; +4 the island, at a
// root; +8 the next member; +0xC the body). Islands are islands +8 + 0x28 x i (islands +4 of them; see
// MergeIslands_2BED68: +0 rank, +4 size, member list +8/+0xC, joint list +0x10/+0x14/+0x18, contact list
// +0x1C/+0x20/+0x24). A joint (from the joints array; ends +0x50/+0x54 and +0x58/+0x5C, linked through +8) or a
// contact (contacts + 0xE0 x i, with points (+0xAC); ends +0xB4/+0xB8 and +0xBC/+0xC0, linked through +0xD4) has
// an active end when its u16 index is not 0xFFFF and the body's bit is set in its owner's mask (body +0x24 ->
// +0x60). With one active end the link goes to that body's island (a new one when it has none). Otherwise both
// bodies are used: two free bodies start an island together, a free body joins the other's island, and two islands
// are merged (MergeIslands_2BED68). Finding an island compresses the path to the root. v0 is left as the loops
// leave it: the contacts pointer after any contact, else 4 x jointCount after any joint.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2BEFB0, BuildIslands_2BEFB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t islands = arg(ctx, 0), nodes = arg(ctx, 1);
    const uint32_t joints = arg(ctx, 5), jointCount = arg(ctx, 6);
    const Frame frame(ctx, 0xB0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.st32(at(0), arg(ctx, 7));
    const uint32_t contactCount = g.ld32(at(0xB0));
    auto nodeOf = [&](uint32_t body) { return nodes + 16 * g.ld16(body + 0x20); };
    auto active = [&](uint32_t end) { // end: +0 the body, +4 its u16 index
        if (g.ld16(end + 4) == 0xFFFF)
            return false;
        const uint32_t body = g.ld32(end), id = g.ld16(body + 0x20);
        return (g.ld32(g.ld32(g.ld32(body + 0x24) + 0x60) + 4 * (id >> 5)) & (1u << (id & 31))) != 0;
    };
    // the island of a node in a set (0 for a free node), making every node on the way point at the root
    auto islandOf = [&](uint32_t node) -> uint32_t {
        const uint32_t parent = g.ld32(node);
        if (parent == 0)
            return 0;
        if (parent == node)
            return g.ld32(node + 4);
        uint32_t root = parent;
        while (g.ld32(root) != root)
            root = g.ld32(root);
        for (uint32_t v = node; g.ld32(v) != v;)
        {
            const uint32_t next = g.ld32(v);
            g.st32(v, root);
            v = next;
        }
        return g.ld32(root + 4);
    };
    auto newIsland = [&]() {
        const uint32_t n = g.ld32(islands + 4);
        g.st32(islands + 4, n + 1);
        return islands + 8 + 0x28 * n;
    };
    // a free node joins the island of the node 'to'
    auto join = [&](uint32_t island, uint32_t node, uint32_t to) {
        if (to == 0)
            return;
        g.st32(node, to);
        g.st32(node + 8, 0);
        g.st32(island, g.ld32(island) + 1);
        g.st32(g.ld32(island + 0xC) + 8, node);
        g.st32(island + 4, g.ld32(island + 4) + 1);
        g.st32(island + 0xC, node);
        g.st32(node + 4, 0);
    };
    // one joint or contact: ends at +endA / +endB, link at +linkAt, its island list at +list (count, first, last) and
    // the other list's count at +otherList
    auto place = [&](uint32_t item, uint32_t endA, uint32_t endB, uint32_t linkAt, uint32_t list, uint32_t otherList,
                     uint32_t mergeArg) {
        const uint32_t link = item + linkAt;
        auto append = [&](uint32_t island) { // to an existing island's list
            g.st32(link, 0);
            const uint32_t count = g.ld32(island + list);
            if (count == 0)
            {
                g.st32(island + list + 4, link);
                g.st32(island + list, 1);
            }
            else
            {
                g.st32(island + list, count + 1);
                g.st32(g.ld32(island + list + 8), link);
            }
            g.st32(island + list + 8, link);
        };
        auto first = [&](uint32_t island) { // a new island's lists
            g.st32(link, 0);
            g.st32(island + list + 4, link);
            g.st32(island + list, 1);
            g.st32(island + otherList, 0);
            g.st32(island + list + 8, link);
        };
        const bool activeA = active(item + endA), activeB = active(item + endB);
        if (activeA != activeB) // one body: the link goes to its island
        {
            const uint32_t body = g.ld32(item + (activeA ? endA : endB)), node = nodeOf(body);
            if (g.ld32(node) == 0)
            {
                g.st32(node + 0xC, body);
                const uint32_t island = newIsland();
                g.st32(node, node);
                g.st32(node + 8, 0);
                g.st32(island + 8, node);
                g.st32(island, 1);
                g.st32(node + 4, island);
                g.st32(island + 0xC, node);
                g.st32(island + 4, 1);
                if (link != 0)
                    first(island);
                return;
            }
            const uint32_t island = islandOf(node);
            if (link != 0)
                append(island);
            return;
        }
        const uint32_t bodyA = g.ld32(item + endA), bodyB = g.ld32(item + endB);
        const uint32_t nodeA = nodeOf(bodyA), nodeB = nodeOf(bodyB);
        const bool freeA = g.ld32(nodeA) == 0, freeB = g.ld32(nodeB) == 0;
        if (freeA)
            g.st32(nodeA + 0xC, bodyA);
        if (freeB)
            g.st32(nodeB + 0xC, bodyB);
        if (freeA && freeB) // a new island for both
        {
            const uint32_t island = newIsland();
            g.st32(island, 1);
            if (nodeB == 0 || nodeA == nodeB)
            {
                g.st32(nodeA, nodeA);
                g.st32(nodeA + 8, 0);
                g.st32(island + 8, nodeA);
                g.st32(island + 4, 1);
                g.st32(nodeA + 4, island);
                g.st32(island + 0xC, nodeA);
            }
            else
            {
                g.st32(nodeA, nodeA);
                g.st32(nodeA + 4, island);
                g.st32(nodeA + 8, nodeB);
                g.st32(nodeB, nodeA != 0 ? nodeA : nodeB);
                g.st32(nodeB + 8, 0);
                g.st32(island + 8, nodeA);
                g.st32(nodeB + 4, 0);
                g.st32(island + 4, 2);
                g.st32(island + 0xC, g.ld32(nodeA + 8));
            }
            if (link != 0)
                first(island);
        }
        else if (freeA || freeB) // the free one joins the other's island
        {
            const uint32_t inSet = freeA ? nodeB : nodeA, free = freeA ? nodeA : nodeB;
            const uint32_t island = islandOf(inSet);
            join(island, free, inSet);
            if (link != 0)
                append(island);
        }
        else
        {
            const uint32_t islandA = islandOf(nodeA), islandB = islandOf(nodeB);
            if (mergeArg == 3)
                call(rdram, ctx, runtime, 0x2BED68u, {islands, islandA, islandB, link, 0});
            else
                call(rdram, ctx, runtime, 0x2BED68u, {islands, islandA, islandB, 0, link});
        }
    };
    for (uint32_t i = 0; i < jointCount; ++i)
        place(g.ld32(joints + 4 * i), 0x50, 0x58, 8, 0x10, 0x1C, 3);
    if (jointCount != 0)
        setReg(ctx, 2, 4 * jointCount); // what the loop's last delay slot leaves
    for (uint32_t i = 0; i < contactCount; ++i)
    {
        const uint32_t contact = g.ld32(at(0)) + 0xE0 * i;
        if (g.ld32(contact + 0xAC) != 0)
            place(contact, 0xB4, 0xBC, 0xD4, 0x1C, 0x10, 4);
    }
    if (contactCount != 0)
        setReg(ctx, 2, g.ld32(at(0))); // the contacts pointer, reloaded in the loop's delay slot
    retVoid(ctx);
}
