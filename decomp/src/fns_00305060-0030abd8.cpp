// Hand-written game functions 0x305060 to 0x30ABD8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x305060 ReleaseNode
//   0x3051B0 PushNew16
//   0x305208 PushFront10
//   0x305218 MergeTrees
//   0x3052E0 LinkNodeEntries
//   0x305698 MarkLinkedEntries
//   0x305908 ConnectNodeLinks
//   0x305B38 AssignColors
//   0x305C08 ForEachUniqueKey
//   0x305CD8 CountKind1or2
//   0x305D38 CollectRefs305D38
//   0x305E00 NewPair
//   0x305E50 BuildNodeTables
//   0x306178 RunLoadSteps
//   0x3061F0 Log2
//   0x306230 RadixExchangeSort
//   0x306360 SortByKey
//   0x306400 SortByKey
//   0x306568 Return64_306568
//   0x306570 RwMatrixStreamWrite
//   0x306720 MatrixStreamRead
//   0x3068C0 InitVifUploadPacket
//   0x306990 PS2AllNodeBody
//   0x306DD8 BuildGeometryPacket
//   0x3070A0 SetLimit3070A0
//   0x307100 SetChild18
//   0x307130 Address686910
//   0x307140 SetupStreamPacket
//   0x307200 Nothing307200
//   0x307208 SetField14To7FFF8
//   0x307218 AttachOrStore307218
//   0x307258 Kind307258
//   0x307280 NewListHead
//   0x307310 DoNothing307310
//   0x307318 SetRasterFormat
//   0x307448 Call307280ReturnOut
//   0x307470 Forward307470To3079E0
//   0x307490 WriteMaterialPacket
//   0x3079B8 Call307310WithOwner
//   0x3079E0 UnpackStripAttributes
//   0x307E88 ReadVertexFormat
//   0x3082F0 InitState14
//   0x308360 ReturnFalse308360
//   0x308368 NewHeader40
//   0x3083D0 SetPlatformSlot
//   0x3085F8 SetRasterLayout3
//   0x3086D0 SetRasterLayoutC
//   0x3087A0 SetRasterLayout10
//   0x308858 SetChild14
//   0x308888 SetCallback
//   0x3088E8 SetTransformField
//   0x308980 Address6869A0
//   0x308990 SetupDrawChain
//   0x308BE0 SubmitMeshList
//   0x308DD8 modff
//   0x308E78 logf
//   0x308FC8 logf
//   0x3092F8 NextTreeLeaf
//   0x3094E0 BeginBoxPair
//   0x3096C8 New309770
//   0x309738 SetUpAndRegister
//   0x309770 InitSoundVoice
//   0x309820 CallField4C3099D0Return1
//   0x309880 InitTransformState
//   0x3099D0 DestroyUnlessOwned309A18
//   0x309A18 DecrementCount
//   0x309AA8 WriteSphereChunk
//   0x309C18 ReadSphereChunk
//   0x309DA8 StreamWriteShape
//   0x30A428 ReadTypedChunk
//   0x30A620 ReadVectorChunk
//   0x30A720 WriteTwoFloatChunk
//   0x30A878 ReadTwoFloatChunk
//   0x30A9E8 WriteType14Mesh
//   0x30ABD8 ReadType14Mesh

// ===== 0x305060 ReleaseNode (was 00305060_ReleaseNode.cpp) =====
// 0x305060 ReleaseNode (tree, node, owner): drops one reference of the node's entry (0x304EA0(node->+0x1C->+8, owner), +8); when it reaches 0 the
// entry is freed (0x304FA0(table, entry)) and every child (node->+4 of them, indexes at node->+8, -1 = none) that is not in use (by
// the 0x305020(node->+0 + 0x20, owner) index into the child's 12-byte record at node->+0->+0x30: its +4 table, or its
// +8 when the index is -1) is released too (recursively, the child node = tree->+8 + index * 0x28); returns 0, or the
// count left
#include "decomp_d.h"
namespace fn_00305060 {
PS2X_DECOMP(0x305060, ReleaseNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t tree = arg(ctx, 0), node = arg(ctx, 1), owner = arg(ctx, 2);
    const uint32_t key = g.ld32(node) + 0x20;
    const uint32_t entry = jal(rdram, ctx, runtime, 0x304EA0u, {g.ld32(g.ld32(node + 0x1C) + 8), owner});
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t left = g.ld32(entry + 8) - 1;
    g.st32(entry + 8, left);
    if (left != 0)
    {
        ret(ctx, left);
        return;
    }
    jal(rdram, ctx, runtime, 0x304FA0u, {g.ld32(g.ld32(node + 0x1C) + 8), entry});
    for (uint32_t k = 0; k < g.ld32(node + 4); ++k)
    {
        if (g.ld32(g.ld32(node + 8) + k * 4) == 0xFFFFFFFFu)
            continue;
        const uint32_t record = g.ld32(g.ld32(node) + 0x30) + k * 0xC;
        jal(rdram, ctx, runtime, 0x305020u, {key, owner});
        const uint64_t index = reg64(ctx, 2);
        const uint32_t inUse = index != ~0ull ? g.ld32(g.ld32(record + 4) + (static_cast<uint32_t>(index) << 2))
                                              : g.ld32(record + 8);
        if (inUse == 0)
        {
            const uint32_t child = g.ld32(tree + 8) + g.ld32(g.ld32(node + 8) + k * 4) * 0x28;
            jal(rdram, ctx, runtime, 0x305060u, {tree, child, owner});
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00305060

// ===== 0x3051B0 PushNew16 (was 003051b0_PushNew16.cpp) =====
// 0x3051B0 PushNew16 (list): n = 0x303370(16) (an allocation); with n: n's +4 +0 +0xC = 0, n->+8 = *list, *list = n,
// returns n; else 0
#include "decomp_d.h"
namespace fn_003051b0 {
PS2X_DECOMP(0x3051B0, PushNew16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint32_t n = jal(rdram, ctx, runtime, 0x303370u, {0x10u});
    if (n == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(n + 4, 0);
    g.st32(n, 0);
    g.st32(n + 0xC, 0);
    g.st32(n + 8, g.ld32(list));
    g.st32(list, n);
    ret(ctx, n);
}
} // namespace fn_003051b0

// ===== 0x305208 PushFront10 (was 00305208_PushFront10.cpp) =====
// 0x305208 PushFront10(obj, p): pushes node onto the list *head (node+0x10 = old head, *head = node); returns the old
// head.
#include "ps2x_decomp.h"
namespace fn_00305208 {
PS2X_DECOMP(0x305208, PushFront10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj);
    g.st32(p + 0x10, t1);
    g.st32(obj, p);
    ret(ctx, t1);
}
} // namespace fn_00305208

// ===== 0x305218 MergeTrees (was 00305218_MergeTrees.cpp) =====
// 0x305218 MergeTrees (&roots, a, b): goes up from a and b to their top nodes (parent at +0xC); the same top: nothing (returns 0).
// Else b's top goes at the end of the sibling chain (+4) of a's top, gets a's top as its parent, and is taken out of
// the root list (next at +8) that starts at *roots; returns b's top
#include "decomp_d.h"
namespace fn_00305218 {
PS2X_DECOMP(0x305218, MergeTrees, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t link = arg(ctx, 0);
    auto top = [&](uint32_t n) {
        while (g.ld32(n + 0xC) != 0)
            n = g.ld32(n + 0xC);
        return n;
    };
    const uint32_t topA = top(arg(ctx, 1)), topB = top(arg(ctx, 2));
    if (topA == topB)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t last = topA;
    while (g.ld32(last + 4) != 0)
        last = g.ld32(last + 4);
    g.st32(last + 4, topB);
    g.st32(topB + 0xC, topA);
    while (g.ld32(link) != topB) // find the root-list link that points at b's top
        link = g.ld32(link) + 8;
    g.st32(link, g.ld32(topB + 8));
    ret(ctx, topB);
}
} // namespace fn_00305218

// ===== 0x3052E0 LinkNodeEntries (was 003052e0_LinkNodeEntries.cpp) =====
// 0x3052E0 LinkNodeEntries (root): for each node from the last one back (root +4 of them, 0x28 bytes from +8): its definition's items
// (+0 -> +0x20 count, +0x24 items of 0xC bytes) must have keys (error 0x1F) that differ (error 0x1E); the node gets its
// list (0x304E28(node, 0x303470(root)) into +0x1C -> +8; none: error 0x20); for each link (+4 of them, node indices at +8,
// -1 none; descriptions of 0xC bytes at definition +0x30) every entry of the linked node's list gets a mode from the
// description (0x305020(items, key) picks +4[slot], -1 the default +8): 0 makes an entry (0x304EE0; none: error 0x20),
// 1 is only allowed for entries in use... (+4 = 1 and another mode: error 0x1D), 2 calls 0x305060(root, other, key);
// then every definition item with a value (+0x28 table) gets an entry (0x304EE0(list, key, value, owner, node)); errors
// are reported (0x24A120(code, ...) / 0x24A068) and returned; else 0
#include "decomp_d.h"
namespace fn_003052e0 {
PS2X_DECOMP(0x3052E0, LinkNodeEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t root = arg(ctx, 0);
    g.st32(frame.at(0x10), root);
    g.st32(frame.at(0x14), g.ld32(root + 4));
    uint32_t node = g.ld32(root + 8) + g.ld32(frame.at(0x14)) * 0x28 - 0x28;
    auto report = [&](uint32_t code) {
        g.st32(frame.at(4), jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
        ret(ctx, code);
    };
    for (;;)
    {
        const uint32_t def = g.ld32(node);
        const uint32_t items = def + 0x20;
        setReg(ctx, 5, def);
        // the definition's item keys: present and all different
        if (g.ld32(def + 0x20) != 0)
        {
            setReg(ctx, 9, 1);
            setReg(ctx, 10, 0xC);
            setReg(ctx, 11, 0xC);
        }
        for (uint32_t i = 0; i < g.ld32(def + 0x20); ++i)
        {
            const uint32_t key = g.ld32(g.ld32(def + 0x24) + i * 0xC);
            setReg(ctx, 6, key);
            if (key == 0)
            {
                g.st32(frame.at(0), 1);
                setReg(ctx, 6, i);
                setReg(ctx, 5, g.ld32(g.ld32(node)));
                report(0x1F);
                return;
            }
            setReg(ctx, 8, i + 1);
            if (i + 1 < g.ld32(def + 0x20))
                setReg(ctx, 7, 1);
            for (uint32_t j = i + 1; j < g.ld32(def + 0x20); ++j)
                if (g.ld32(g.ld32(def + 0x24) + j * 0xC) == key)
                {
                    g.st32(frame.at(0), 1);
                    setReg(ctx, 6, g.ld32(key));
                    setReg(ctx, 5, g.ld32(g.ld32(node)));
                    report(0x1E);
                    return;
                }
        }
        const uint32_t made = jal(rdram, ctx, runtime, 0x303470u, {g.ld32(frame.at(0x10))});
        const uint32_t list = jal(rdram, ctx, runtime, 0x304E28u, {node, made});
        g.st32(g.ld32(node + 0x1C) + 8, list);
        if (reg64(ctx, 2) == 0)
        {
            g.st32(frame.at(0), 1);
            report(0x20);
            return;
        }
        // links: every entry of the linked node's list, by its mode
        for (uint32_t link = 0; link < g.ld32(node + 4); ++link)
        {
            const uint32_t index = g.ld32(g.ld32(node + 8) + link * 4);
            setReg(ctx, 5, 0x28);
            if (index == 0xFFFFFFFFu)
                continue;
            const uint32_t base = g.ld32(g.ld32(frame.at(0x10)) + 8);
            const uint32_t other = base + index * 0x28;
            const uint32_t descs = g.ld32(g.ld32(node) + 0x30);
            const uint32_t desc = descs + link * 0xC;
            setReg(ctx, 7, base);
            setReg(ctx, 6, descs);
            for (uint32_t j = 0; j < g.ld32(g.ld32(g.ld32(other + 0x1C) + 8)); ++j)
            {
                setReg(ctx, 6, g.ld32(other + 0x1C));
                const uint32_t entry = g.ld32(g.ld32(g.ld32(other + 0x1C) + 8) + 0xC) + j * 0x24;
                jal(rdram, ctx, runtime, 0x305020u, {items, g.ld32(entry)});
                const uint64_t slot = reg64(ctx, 2);
                const uint32_t mode = slot != ~0ull ? g.ld32(g.ld32(desc + 4) + static_cast<uint32_t>(slot) * 4) : g.ld32(desc + 8);
                if (mode == 0)
                {
                    const uint32_t owner = g.ld32(node + 0x1C);
                    setReg(ctx, 8, g.ld32(entry + 0x20));
                    jal(rdram, ctx, runtime, 0x304EE0u, {g.ld32(owner + 8), g.ld32(entry), g.ld32(entry + 4), g.ld32(owner)});
                    if (reg64(ctx, 2) == 0)
                    {
                        g.st32(frame.at(0), 1);
                        report(0x20);
                        return;
                    }
                    continue;
                }
                if (g.ld32(entry + 4) == 1)
                {
                    setReg(ctx, 8, link);
                    if (mode == 1)
                        continue;
                    g.st32(frame.at(0), 1);
                    const uint32_t ownerDef = g.ld32(node);
                    setReg(ctx, 5, g.ld32(g.ld32(entry)));
                    setReg(ctx, 6, g.ld32(g.ld32(g.ld32(entry + 0x20))));
                    setReg(ctx, 7, g.ld32(ownerDef));
                    setReg(ctx, 9, g.ld32(desc));
                    setReg(ctx, 10, ownerDef);
                    report(0x1D);
                    return;
                }
                if (mode == 2)
                    jal(rdram, ctx, runtime, 0x305060u, {g.ld32(frame.at(0x10)), other, g.ld32(entry)});
            }
        }
        // the definition's items with a value get entries of their own
        for (uint32_t i = 0; i < g.ld32(items); ++i)
        {
            const uint32_t value = g.ld32(g.ld32(items + 8) + i * 4);
            setReg(ctx, 6, value);
            setReg(ctx, 8, node);
            if (value == 0)
                continue;
            const uint32_t owner = g.ld32(node + 0x1C);
            jal(rdram, ctx, runtime, 0x304EE0u, {g.ld32(owner + 8), g.ld32(g.ld32(items + 4) + i * 0xC), value, g.ld32(owner)});
            if (reg64(ctx, 2) == 0)
            {
                g.st32(frame.at(0), 1);
                report(0x20);
                return;
            }
        }
        const uint32_t left = g.ld32(frame.at(0x14)) - 1;
        node -= 0x28;
        g.st32(frame.at(0x14), left);
        if (left == 0)
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_003052e0

// ===== 0x305698 MarkLinkedEntries (was 00305698_MarkLinkedEntries.cpp) =====
// 0x305698 MarkLinkedEntries (root): for each of root's nodes (+4 of them, at least one, 0x28 bytes each from +8): every used item (+4) of the
// node's definition (+0 -> +0x20: count, +0x24: items of 0xC bytes) gets an entry in the node's list (0x304EE0(list,
// item +0, 0, 1, node); none: error 0x20 reported (0x24A120 / 0x24A068) and 0x20 returned); then for each link (+4 of
// them, node indices at +8, -1 for none, descriptions of 0xC bytes at definition +0x30) every entry of the linked node's
// list is looked up in the definition (0x305020(items, entry +0): its slot picks a mode from description +4, -1 the
// default at +8); mode 2 skips it, mode 0 marks an existing entry (0x304EA0), others make one (0x304EE0, as above): the
// entry's mask (+0x18) gets the link's bit; returns 0
#include "decomp_d.h"
namespace fn_00305698 {
PS2X_DECOMP(0x305698, MarkLinkedEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t root = arg(ctx, 0);
    g.st32(frame.at(0x10), root);
    g.st32(frame.at(0x14), g.ld32(root + 4));
    uint32_t node = g.ld32(root + 8);
    auto listOf = [&](uint32_t n) { return g.ld32(g.ld32(n + 0x1C) + 8); };
    auto fail = [&]() {
        g.st32(frame.at(0), 1);
        g.st32(frame.at(4), jal(rdram, ctx, runtime, 0x24A120u, {0x20}));
        jal(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
        ret(ctx, 0x20);
    };
    for (;;)
    {
        const uint32_t items = g.ld32(node) + 0x20;
        for (uint32_t i = 0, off = 0; i < g.ld32(items); ++i, off += 0xC)
        {
            const uint32_t item = g.ld32(items + 4) + off;
            if (g.ld32(item + 4) == 0)
                continue;
            setReg(ctx, 8, node);
            jal(rdram, ctx, runtime, 0x304EE0u, {listOf(node), g.ld32(item), 0, 1});
            if (reg64(ctx, 2) == 0)
            {
                fail();
                return;
            }
        }
        for (uint32_t link = 0; link < g.ld32(node + 4); ++link)
        {
            const uint32_t index = g.ld32(g.ld32(node + 8) + link * 4);
            if (index == 0xFFFFFFFFu)
                continue;
            const uint32_t other = g.ld32(g.ld32(frame.at(0x10)) + 8) + index * 0x28;
            const uint32_t desc = g.ld32(g.ld32(node) + 0x30) + link * 0xC;
            if (g.ld32(listOf(other)) == 0)
                continue;
            g.st32(frame.at(0x18), 1u << (link & 31));
            for (uint32_t j = 0, off = 0; j < g.ld32(listOf(other)); ++j, off += 0x24)
            {
                const uint32_t entry = g.ld32(listOf(other) + 0xC) + off;
                jal(rdram, ctx, runtime, 0x305020u, {items, g.ld32(entry)});
                const uint64_t slot = reg64(ctx, 2);
                const uint32_t mode = slot != ~0ull ? g.ld32(g.ld32(desc + 4) + static_cast<uint32_t>(slot) * 4) : g.ld32(desc + 8);
                if (mode == 2)
                    continue;
                uint32_t match;
                if (mode == 0)
                {
                    match = jal(rdram, ctx, runtime, 0x304EA0u, {listOf(node), g.ld32(entry)});
                    if (reg64(ctx, 2) == 0)
                        continue;
                }
                else
                {
                    setReg(ctx, 8, node);
                    match = jal(rdram, ctx, runtime, 0x304EE0u, {listOf(node), g.ld32(entry), 0, 1});
                    if (reg64(ctx, 2) == 0)
                    {
                        fail();
                        return;
                    }
                }
                g.st32(match + 0x18, g.ld32(match + 0x18) | g.ld32(frame.at(0x18)));
            }
        }
        const uint32_t left = g.ld32(frame.at(0x14)) - 1;
        g.st32(frame.at(0x14), left);
        node += 0x28;
        if (left == 0)
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_00305698

// ===== 0x305908 ConnectNodeLinks (was 00305908_ConnectNodeLinks.cpp) =====
// 0x305908 ConnectNodeLinks (root, world): for each of root's nodes (+4 of them, 0x28 bytes each from +8): every entry (0x24 bytes) of the node's
// list (+0x1C -> +8: count +0, entries +0xC) without an object (+0xC) gets a new one (0x3051B0(world); none: error 0x20
// reported (0x24A120 / 0x24A068) and 0x20 returned) attached by 0x305208(object, entry); then for each link (+4 of them,
// node indices at +8, -1 for none) the linked node's entries that are in use (+4) are matched in this node's list
// (0x304EA0(list, entry +0)); a match whose mask (+0x18) has the link's bit shares its object: given to the entry
// (0x305208, +0xC) or joined with the entry's own (0x305218(world, entry +0xC, match +0xC)); returns 0
#include "decomp_d.h"
namespace fn_00305908 {
PS2X_DECOMP(0x305908, ConnectNodeLinks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t root = arg(ctx, 0), world = arg(ctx, 1);
    g.st32(frame.at(0x10), root);
    uint32_t left = g.ld32(root + 4), node = g.ld32(root + 8);
    auto listOf = [&](uint32_t n) { return g.ld32(g.ld32(n + 0x1C) + 8); };
    do
    {
        for (uint32_t i = 0, off = 0; i < g.ld32(listOf(node)); ++i, off += 0x24)
        {
            const uint32_t entry = g.ld32(listOf(node) + 0xC) + off;
            if (g.ld32(entry + 0xC) != 0)
                continue;
            const uint32_t made = jal(rdram, ctx, runtime, 0x3051B0u, {world});
            g.st32(entry + 0xC, made);
            if (reg64(ctx, 2) == 0)
            {
                g.st32(frame.at(0), 1);
                g.st32(frame.at(4), jal(rdram, ctx, runtime, 0x24A120u, {0x20}));
                jal(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
                ret(ctx, 0x20);
                return;
            }
            jal(rdram, ctx, runtime, 0x305208u, {made, entry});
        }
        --left;
        g.st32(frame.at(0x14), left);
        g.st32(frame.at(0x1C), node + 0x28);
        for (uint32_t link = 0; link < g.ld32(node + 4); link = g.ld32(frame.at(0x18)))
        {
            g.st32(frame.at(0x18), link + 1);
            const uint32_t index = g.ld32(g.ld32(node + 8) + link * 4);
            if (index == 0xFFFFFFFFu)
                continue;
            const uint32_t other = g.ld32(g.ld32(frame.at(0x10)) + 8) + index * 0x28;
            const uint32_t bit = 1u << (link & 31);
            for (uint32_t j = 0, off = 0; j < g.ld32(listOf(other)); ++j, off += 0x24)
            {
                const uint32_t entry = g.ld32(listOf(other) + 0xC) + off;
                if (g.ld32(entry + 4) == 0)
                    continue;
                const uint32_t match = jal(rdram, ctx, runtime, 0x304EA0u, {listOf(node), g.ld32(entry)});
                if (reg64(ctx, 2) == 0 || (g.ld32(match + 0x18) & bit) == 0)
                    continue;
                if (g.ld32(entry + 0xC) == 0)
                {
                    jal(rdram, ctx, runtime, 0x305208u, {g.ld32(match + 0xC), entry});
                    g.st32(entry + 0xC, g.ld32(match + 0xC));
                }
                else
                    jal(rdram, ctx, runtime, 0x305218u, {world, g.ld32(entry + 0xC), g.ld32(match + 0xC)});
            }
        }
        left = g.ld32(frame.at(0x14));
        node = g.ld32(frame.at(0x1C));
    } while (left != 0);
    ret(ctx, 0);
}
} // namespace fn_00305908

// ===== 0x305B38 AssignColors (was 00305b38_AssignColors.cpp) =====
// 0x305B38 AssignColors(out, list): greedy colouring. For each group (from *list, next group at +8), whose members
// (next at +4) each hold a chain of nodes (first at member->+0, next node +0x10, a used-colours mask at
// (node->+0x14)->+8): the lowest colour not in any of the group's masks is given to every node (+0x1C) and added to
// all of their masks. out->+0xC = the number of colours used (the highest + 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_00305b38 {
PS2X_DECOMP(0x305B38, AssignColors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    uint32_t colours = 0;
    for (uint32_t grp = g.ld32(arg(ctx, 1)); grp != 0; grp = g.ld32(grp + 8))
    {
        uint32_t used = 0;
        for (uint32_t m = grp; m != 0;)
        {
            uint32_t n = g.ld32(m);
            m = g.ld32(m + 4);
            while (n != 0)
            {
                const uint32_t mask = g.ld32(n + 0x14);
                n = g.ld32(n + 0x10);
                used |= g.ld32(mask + 8);
            }
        }
        uint32_t c = 0;
        while (used & 1)
        {
            used >>= 1;
            ++c;
        }
        if (!(c < colours))
            colours = c + 1;
        for (uint32_t m = grp; m != 0; m = g.ld32(m + 4))
        {
            uint32_t n = g.ld32(m);
            if (n == 0)
                continue;
            const uint32_t bit = 1u << (c & 31);
            g.st32(n + 0x1C, c);
            for (;;)
            {
                const uint32_t mask = g.ld32(n + 0x14);
                g.st32(mask + 8, g.ld32(mask + 8) | bit);
                n = g.ld32(n + 0x10);
                if (n == 0)
                    break;
                g.st32(n + 0x1C, c);
            }
        }
    }
    g.st32(out + 0xC, colours);
    ret(ctx, 0);
}
} // namespace fn_00305b38

// ===== 0x305C08 ForEachUniqueKey (was 00305c08_ForEachUniqueKey.cpp) =====
// 0x305C08 ForEachUniqueKey (list, fn, user): walks the list (next at +8); for each node whose key (node->+0->+0) no earlier node has, calls
// fn(key, index, user) (when fn is set) with index counting those nodes from 0; returns how many there were
#include "decomp_d.h"
namespace fn_00305c08 {
PS2X_DECOMP(0x305C08, ForEachUniqueKey, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0);
    const uint64_t fn = reg64(ctx, 5), user = reg64(ctx, 6);
    uint32_t count = 0;
    for (uint32_t node = head; node != 0; node = g.ld32(node + 8))
    {
        uint32_t other = head;
        while (other != node && g.ld32(g.ld32(other)) != g.ld32(g.ld32(node)))
            other = g.ld32(other + 8);
        if (other != node)
            continue; // seen before
        if (fn != 0)
        {
            setReg(ctx, 4, g.ld32(g.ld32(node)));
            setReg(ctx, 5, count);
            setReg64(ctx, 6, user);
            jal(rdram, ctx, runtime, static_cast<uint32_t>(fn));
        }
        count++;
    }
    ret(ctx, count);
}
} // namespace fn_00305c08

// ===== 0x305CD8 CountKind1or2 (was 00305cd8_CountKind1or2.cpp) =====
// 0x305CD8 CountKind1or2(obj): t = (obj->+8)->+0x1C->+8 = {count +0, ..., entries +0xC}: the number of 0x24-byte
// entries whose +4 is 1 or 2.
#include "ps2x_decomp.h"
namespace fn_00305cd8 {
PS2X_DECOMP(0x305CD8, CountKind1or2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = g.ld32(g.ld32(g.ld32(arg(ctx, 0) + 8) + 0x1C) + 8);
    const uint32_t count = g.ld32(t);
    uint32_t n = 0;
    if (count == 0)
        return ret(ctx, 0);
    uint32_t e = g.ld32(t + 0xC) + 4;
    for (uint32_t i = 0; i < count; ++i, e += 0x24)
        if (!(1u < g.ld32(e) - 1)) // +4 is 1 or 2
            ++n;
    ret(ctx, n);
}
} // namespace fn_00305cd8

// ===== 0x305D38 CollectRefs305D38 (was 00305d38_CollectRefs305D38.cpp) =====
// 0x305D38 CollectRefs305D38 (obj): copies the entries of kind 1 or 2 from src = obj->+8 (src->+0x1C->+8: {count +0, array +0xC of 0x24
// bytes}) as {+0, kind +4, +0x1C} triples into obj->+0x1C (the source pointers re-read each time), obj->+0x18 = how many;
// returns 0x306400(obj->+0x1C, that count, 12, 0, 0, -1) (a sort)
#include "decomp_d.h"
namespace fn_00305d38 {
PS2X_DECOMP(0x305D38, CollectRefs305D38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = g.ld32(obj + 8);
    uint32_t n = 0;
    if (g.ld32(g.ld32(g.ld32(src + 0x1C) + 8)) != 0)
    {
        uint32_t i = 0, off = 0, out = 0;
        do
        {
            const uint32_t e = g.ld32(g.ld32(g.ld32(src + 0x1C) + 8) + 0xC) + off;
            if (g.ld32(e + 4) - 1u < 2u)
            {
                const uint32_t d = g.ld32(obj + 0x1C) + out;
                ++n;
                g.st32(d, g.ld32(e));
                out += 0xC;
                g.st32(d + 4, g.ld32(e + 4));
                g.st32(d + 8, g.ld32(e + 0x1C));
            }
            ++i;
            off += 0x24;
        } while (i < g.ld32(g.ld32(g.ld32(src + 0x1C) + 8)));
    }
    const uint32_t list = g.ld32(obj + 0x1C);
    g.st32(obj + 0x18, n);
    jal(rdram, ctx, runtime, 0x306400u, {list, n, 0xCu, 0u, 0u, 0xFFFFFFFFu});
    retVoid(ctx);
}
} // namespace fn_00305d38

// ===== 0x305E00 NewPair (was 00305e00_NewPair.cpp) =====
// 0x305E00 NewPair (obj, unused, &head): p = 0x3033E8(8); *head = p when it was 0; p = {obj, obj->+8}; returns obj->+8
#include "decomp_d.h"
namespace fn_00305e00 {
PS2X_DECOMP(0x305E00, NewPair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), head = arg(ctx, 2);
    const uint32_t p = jal(rdram, ctx, runtime, 0x3033E8u, {8u});
    if (g.ld32(head) == 0)
        g.st32(head, p);
    g.st32(p, obj);
    const uint32_t second = g.ld32(obj + 8);
    g.st32(p + 4, second);
    ret(ctx, second);
}
} // namespace fn_00305e00

// ===== 0x305E50 BuildNodeTables (was 00305e50_BuildNodeTables.cpp) =====
// 0x305E50 BuildNodeTables (obj, desc): counts from 0x305CD8() and 0x305C08(desc, 0, 0); the work heap (0x303370 / 0x3033E8) is cleared
// (0x3124F4); obj +0x14 gets a table of (obj +0xC - 1) * 0x1C + 0x30 bytes (its +2 = the 16-bit count, +4 = obj), obj +0x10
// = 0 and 0x305C08(desc, 0x305E00, &pairs) fills a list of (key, value) pairs; each node (obj +4 of them, 0x28 bytes from
// +8) gets tables (+0xC of obj +0xC words, +0x10 of one more, +0x18 of definition +0x20 words, +0x14 of definition +0x34
// bytes); every entry of the node's list is matched to its pair by key (+0xC table by slot +0x1C), its +0x18 copied to
// +0x10 table (+4 by slot) and ANDed into +0x10 word 0; every definition item (0xC bytes from +0x24) gets the index of the
// first +0xC entry with its key in the +0x18 table (-1: none); obj +0x1C gets 0xC bytes per counted item; 0x305D38(obj)
#include "decomp_d.h"
namespace fn_00305e50 {
PS2X_DECOMP(0x305E50, BuildNodeTables, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t obj = arg(ctx, 0), desc = arg(ctx, 1);
    const uint32_t items = jal(rdram, ctx, runtime, 0x305CD8u);
    const uint32_t pairCount = jal(rdram, ctx, runtime, 0x305C08u, {desc, 0, 0});
    const uint32_t heapEnd = jal(rdram, ctx, runtime, 0x303370u, {0});
    const uint32_t heap = jal(rdram, ctx, runtime, 0x3033E8u, {0});
    jal(rdram, ctx, runtime, 0x3124F4u, {heap, 0, heapEnd - heap});
    auto alloc = [&](uint32_t bytes) { return jal(rdram, ctx, runtime, 0x3033E8u, {bytes}); };
    const uint32_t table = alloc((g.ld32(obj + 0xC) - 1) * 0x1C + 0x30);
    const uint16_t count16 = g.ld16(obj + 0xC);
    g.st32(obj + 0x14, table);
    g.st16(table + 2, count16);
    g.st32(g.ld32(obj + 0x14) + 4, obj);
    g.st32(obj + 0x10, 0);
    g.st32(frame.at(0), 0);
    jal(rdram, ctx, runtime, 0x305C08u, {desc, 0x305E00u, frame.at(0)});
    for (uint32_t n = 0; n < g.ld32(obj + 4); ++n)
    {
        const uint32_t node = g.ld32(obj + 8) + n * 0x28;
        uint32_t words = g.ld32(obj + 0xC);
        if (words != 0)
        {
            g.st32(node + 0xC, alloc(words << 2));
            words = g.ld32(obj + 0xC);
        }
        g.st32(node + 0x10, alloc((words + 1) << 2));
        uint32_t def = g.ld32(node);
        const uint32_t defItems = g.ld32(def + 0x20);
        if (defItems != 0)
        {
            g.st32(node + 0x18, alloc(defItems << 2));
            def = g.ld32(node);
        }
        const uint32_t bytes = g.ld32(def + 0x34);
        if (bytes != 0)
            g.st32(node + 0x14, alloc((bytes + 3) & ~3u));
        // every entry of the node's list: its pair by key and its mask
        uint64_t mask = ~0ull;
        uint32_t list = g.ld32(g.ld32(node + 0x1C) + 8);
        for (uint32_t j = 0; j < g.ld32(list);)
        {
            const uint32_t entry = j < g.ld32(list) ? g.ld32(list + 0xC) + j * 0x24 : 0;
            const uint32_t slot = g.ld32(entry + 0x1C);
            const uint32_t slots = g.ld32(node + 0xC);
            uint32_t pair = 0, k = 0;
            if (pairCount != 0)
            {
                const uint32_t pairs = g.ld32(frame.at(0)), key = g.ld32(entry);
                if (g.ld32(pairs) == key)
                    pair = pairs;
                else
                    for (k = 1; k < pairCount; ++k)
                        if (g.ld32(pairs + k * 8) == key)
                        {
                            pair = pairs + k * 8;
                            break;
                        }
            }
            setReg(ctx, 6, k);      // the game's registers after this entry (seen by the next call)
            setReg(ctx, 8, entry);
            setReg(ctx, 9, j + 1);
            setReg(ctx, 11, slots);
            g.st32(slots + slot * 4, pair);
            ++j;
            g.st32(g.ld32(node + 0x10) + g.ld32(entry + 0x1C) * 4 + 4, g.ld32(entry + 0x18));
            mask &= sext(g.ld32(entry + 0x18));
            list = g.ld32(g.ld32(node + 0x1C) + 8);
        }
        g.st32(g.ld32(node + 0x10), static_cast<uint32_t>(mask));
        setReg(ctx, 5, g.ld32(node + 0x1C));
        setReg64(ctx, 10, mask);
        setReg(ctx, 7, 0);
        // every definition item: the first slot holding its key
        for (uint32_t k = 0; k < g.ld32(g.ld32(node) + 0x20); ++k)
        {
            setReg64(ctx, 10, ~0ull);
            setReg(ctx, 11, 0xC);
            g.st32(g.ld32(node + 0x18) + k * 4, 0xFFFFFFFFu);
            uint32_t s = 0;
            for (; s < g.ld32(obj + 0xC); ++s)
            {
                const uint32_t pair = g.ld32(g.ld32(node + 0xC) + s * 4);
                if (pair == 0)
                    continue;
                setReg(ctx, 5, g.ld32(pair));
                if (g.ld32(pair) == g.ld32(g.ld32(g.ld32(node) + 0x24) + k * 0xC))
                {
                    g.st32(g.ld32(node + 0x18) + k * 4, s);
                    break;
                }
            }
            setReg(ctx, 6, s);
            setReg(ctx, 8, k * 4);
            setReg(ctx, 9, k + 1);
            setReg(ctx, 7, k + 1);
        }
    }
    if (items != 0)
        g.st32(obj + 0x1C, alloc(items * 0xC));
    jal(rdram, ctx, runtime, 0x305D38u, {obj});
    ret(ctx, 0);
}
} // namespace fn_00305e50

// ===== 0x306178 RunLoadSteps (was 00306178_RunLoadSteps.cpp) =====
// 0x306178 RunLoadSteps (x): runs 0x3052E0(x), 0x305698(x), 0x305908(x, &v), 0x305B38(x, &v) in turn (v = 0 in a 0x30-byte stack frame),
// stopping at the first that returns non-zero (that is returned); then returns 0x305E50(x, v)
#include "decomp_d.h"
namespace fn_00306178 {
PS2X_DECOMP(0x306178, RunLoadSteps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t x = arg(ctx, 0), v = frame.at(0);
    g.st32(v, 0);
    jal(rdram, ctx, runtime, 0x3052E0u);
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x305698u, {x});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t fn : {0x305908u, 0x305B38u})
    {
        jal(rdram, ctx, runtime, fn, {x, v});
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x305E50u, {x, g.ld32(v)});
    retVoid(ctx);
}
} // namespace fn_00306178

// ===== 0x3061F0 Log2 (was 003061f0_Log2.cpp) =====
// 0x3061F0 Log2(x): the number of the highest bit set in x (floor of log2), or -1 for 0.
#include "ps2x_decomp.h"
namespace fn_003061f0 {
PS2X_DECOMP(0x3061F0, Log2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t x = arg(ctx, 0);
    if (x == 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t n = 0;
    for (x >>= 1; x != 0; x >>= 1)
        ++n;
    ret(ctx, n);
}
} // namespace fn_003061f0

// ===== 0x306230 RadixExchangeSort (was 00306230_RadixExchangeSort.cpp) =====
// 0x306230 RadixExchangeSort (first, last, size, keyOffset, topBit t0): sorts the records first .. last (inclusive, size bytes
// each) by the 32-bit key at keyOffset, one bit at a time from topBit down (MSB radix exchange). Each pass moves records
// with the bit clear to the front by swapping whole words (records under 4 bytes are never swapped; trailing bytes of
// sizes that are not a multiple of 4 stay put). The upper part is pushed on a stack in the 0x190-byte frame (here a local
// array) and the lower part is done next, but only parts of at least 6 records are split further. As in the game the
// first left scan of a pass reads first's key before checking the bounds. Returns 1 (the last bounds test)
#include "decomp_d.h"
namespace fn_00306230 {
PS2X_DECOMP(0x306230, RadixExchangeSort, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    struct Range { uint32_t first, last, bit; };
    const uint32_t size = arg(ctx, 2), keyOffset = arg(ctx, 3);
    const uint32_t minSpan = size * 4 + size; // a part is split again only if it has at least 6 records
    Range stack[40];
    int depth = 0;
    stack[depth++] = {arg(ctx, 0), arg(ctx, 1), reg(ctx, 8)};
    auto key = [&](uint32_t rec) { return g.ld32(rec + keyOffset); };
    while (depth > 0)
    {
        const Range r = stack[--depth];
        uint32_t first = r.first, last = r.last, bit = r.bit;
        for (;;)
        {
            const uint32_t nextBit = bit >> 1;
            uint32_t left = first, right = last;
            bool checkBounds = false; // the very first left scan reads first's key unchecked
            for (;;)
            {
                bool crossed = false;
                for (;;) // find a record with the bit set from the left
                {
                    if (checkBounds && right < left) { crossed = true; break; }
                    checkBounds = true;
                    if (key(left) & bit) break;
                    left += size;
                }
                if (crossed) break;
                for (;;) // and one with the bit clear from the right
                {
                    if (!(key(right) & bit)) break;
                    right -= size;
                    if (right < left) { crossed = true; break; }
                }
                if (crossed) break;
                if (size >= 4)
                {
                    uint32_t a = left, b = right, n = size;
                    do
                    {
                        const uint32_t wa = g.ld32(a), wb = g.ld32(b);
                        g.st32(b, wa);
                        g.st32(a, wb);
                        a += 4; b += 4; n -= 4;
                    } while (n >= 4);
                }
                left += size;
                right -= size;
            }
            if (nextBit == 0)
                break;
            const uint32_t upperFirst = right + size;
            if (!(last < upperFirst + minSpan))
                stack[depth++] = {upperFirst, last, nextBit};
            const uint32_t lowerLast = left - size;
            if (lowerLast < first + minSpan)
                break;
            last = lowerLast;
            bit = nextBit;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_00306230

// ===== 0x306360 SortByKey (was 00306360_SortByKey.cpp) =====
// 0x306360 SortByKey (base, count, size, keyOff): insertion sort of count records of size bytes on the unsigned word key at
// keyOff: each record moves down, swapping whole words with the one before it (size / 4 of them, a remainder
// under 4 bytes is never swapped), while its key (read once) is below that one's. As in the game there is no
// check for the start of the array (the walk stops at the first record whose key isn't larger)
#include "decomp_d.h"
namespace fn_00306360 {
PS2X_DECOMP(0x306360, SortByKey, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 2), keyOff = arg(ctx, 3);
    uint32_t left = arg(ctx, 1) - 1;
    if (left == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t rec = arg(ctx, 0) + size;
    do
    {
        const uint32_t key = g.ld32(rec + keyOff);
        for (uint32_t prev = rec - size; key < g.ld32(prev + keyOff); prev -= size)
        {
            if (size >= 4)
            {
                uint32_t a = prev, b = prev + size;
                for (uint32_t n = size; n >= 4; n -= 4, a += 4, b += 4)
                {
                    const uint32_t wa = g.ld32(a), wb = g.ld32(b);
                    g.st32(b, wa);
                    g.st32(a, wb);
                }
            }
        }
        rec += size;
    } while (--left != 0);
    ret(ctx, 0); // v0 is left as the last key compare (sltu), which ended the walk: 0
}
} // namespace fn_00306360

// ===== 0x306400 SortByKey (was 00306400_SortByKey.cpp) =====
// 0x306400 SortByKey (base, n, size, keyOffset, lo, hi): nothing without a base, with records smaller than keyOffset + 4, or unless lo < hi; for
// 6 records or more first 0x306230(base, last, size, keyOffset, t0 = 1 << 0x3061F0(..)) (a partial pass); then the record
// with the smallest key word (at keyOffset) among the first five (or n) is swapped (a word at a time) to the front and
// 0x306360(base, n, size, keyOffset) sorts the rest (its result is returned)
#include "decomp_d.h"
namespace fn_00306400 {
PS2X_DECOMP(0x306400, SortByKey, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t base = arg(ctx, 0), size = arg(ctx, 2), keyOffset = arg(ctx, 3);
    const uint64_t n = reg64(ctx, 5), size64 = reg64(ctx, 6), keyOffset64 = reg64(ctx, 7);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 6) < sext(keyOffset + 4))
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, reg64(ctx, 9)); // a0 = hi, as the game leaves it for the calls below
    if (!(reg64(ctx, 8) < reg64(ctx, 9)))
    {
        ret(ctx, n < 6 ? 1u : 0u); // the game's v0 here is the next test (n < 6), done in the branch's delay slot
        return;
    }
    if (!(n < 6))
    {
        const uint32_t last = (static_cast<uint32_t>(n) - 1) * size + base;
        const uint32_t bits = jal(rdram, ctx, runtime, 0x3061F0u);
        setReg(ctx, 8, 1u << (bits & 31));
        jal(rdram, ctx, runtime, 0x306230u, {base, last, size, keyOffset});
    }
    if (n < 2)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t top = static_cast<uint32_t>(n) - 1 < 4 ? static_cast<uint32_t>(n) - 1 : 4;
    uint32_t best = top, bestKey = g.ld32(top * size + base + keyOffset);
    for (int32_t k = static_cast<int32_t>(top) - 1; k != -1; --k)
    {
        const uint32_t key = g.ld32(static_cast<uint32_t>(k) * size + base + keyOffset);
        if (key < bestKey)
        {
            bestKey = key;
            best = static_cast<uint32_t>(k);
        }
    }
    if (best != 0 && !(size < 4))
    {
        uint32_t a = best * size + base, b = base;
        for (uint32_t left = size; !(left < 4); a += 4, b += 4)
        {
            const uint32_t x = g.ld32(b);
            left -= 4;
            const uint32_t y = g.ld32(a);
            g.st32(a, x);
            g.st32(b, y);
        }
    }
    setReg(ctx, 4, base);
    setReg64(ctx, 5, n);
    setReg64(ctx, 6, size64);
    setReg64(ctx, 7, keyOffset64);
    setReg(ctx, 8, best);
    setReg(ctx, 9, 0u - size);
    jal(rdram, ctx, runtime, 0x306360u);
    retVoid(ctx);
}
} // namespace fn_00306400

// ===== 0x306568 Return64_306568 (was 00306568_Return64_306568.cpp) =====
// 0x306568 Return64_306568(): returns 64 (a stub).
#include "ps2x_decomp.h"
namespace fn_00306568 {
PS2X_DECOMP(0x306568, Return64_306568, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 64u);
}
} // namespace fn_00306568

// ===== 0x306570 RwMatrixStreamWrite (was 00306570_RwMatrixStreamWrite.cpp) =====
// 0x306570 RwMatrixStreamWrite (matrix, stream): a matrix whose type bits (+0xC & 3) are 3 is copied through 0x24B6F0 (orthonormalise),
// else its four quadwords are copied as they are; then a matrix chunk (0xD, size from 0x306568, version 0x37002, build
// 0x65) holding a 0x34-byte struct chunk: right / up / at / pos (three floats each) and the type bits, written with
// RwStreamWrite (0x24D6A8); returns the matrix, or 0 after reporting error 0x8000001C (0x24A120 / 0x24A068)
#include "decomp_d.h"
namespace fn_00306570 {
PS2X_DECOMP(0x306570, RwMatrixStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t matrixReg = reg64(ctx, 4);
    const uint32_t matrix = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const uint32_t out = frame.at(0), local = frame.at(0x40), error = frame.at(0x80);
    g.st32(local + 0xC, 0);
    if ((g.ld32(matrix + 0xC) & 3) == 3)
        jal(rdram, ctx, runtime, 0x24B6F0u, {local, matrix});
    else
        for (uint32_t i = 0; i < 0x40; i += 8) // lq / sq: whole quadwords
            g.st64(local + i, g.ld64((matrix & ~15u) + i));
    const uint32_t size = jal(rdram, ctx, runtime, 0x306568u, {local});
    auto fail = [&] {
        g.st32(error, 1);
        g.st32(error + 4, jal(rdram, ctx, runtime, 0x24A120u, {0x8000001Cu}));
        jal(rdram, ctx, runtime, 0x24A068u, {error});
        ret(ctx, 0);
    };
    if (jal(rdram, ctx, runtime, 0x249BD0u, {stream, 0xD, size, 0x37002, 0x65}) == 0 ||
        jal(rdram, ctx, runtime, 0x249BD0u, {stream, 1, 0x34, 0x37002, 0x65}) == 0)
    {
        fail();
        return;
    }
    g.st32(out + 0x30, g.ld32(local + 0xC) & 3);
    for (uint32_t k = 0; k < 4; ++k) // right, up, at, pos: 12 bytes each
    {
        g.stu64(out + k * 0xC, g.ldu64(local + k * 0x10));
        g.st32(out + k * 0xC + 8, g.ld32(local + k * 0x10 + 8));
    }
    if (jal(rdram, ctx, runtime, 0x24D6A8u, {stream, out, 0x34}) == 0)
    {
        fail();
        return;
    }
    setReg64(ctx, 2, matrixReg);
    retVoid(ctx);
}
} // namespace fn_00306570

// ===== 0x306720 MatrixStreamRead (was 00306720_MatrixStreamRead.cpp) =====
// 0x306720 MatrixStreamRead (stream, matrix): finds the struct chunk (0x249C28(stream, 1, &length, &version)); a missing chunk, a version outside
// 0x35000..0x37002 or a short read (0x24D518 of length bytes into a cleared 0x34-byte buffer) reports an error (0x24A120 /
// 0x24A068: 0x8000001A, 0x80000004) and gives 0; a null matrix is created (0x24BFD0; 0 when that fails); the four 3-float
// rows go to the 16-byte rows of the matrix, its flags (+0xC) = the read flags & 3, and a matrix with both flags is
// passed to 0x24B6F0(matrix, matrix); returns the matrix
#include "decomp_d.h"
namespace fn_00306720 {
PS2X_DECOMP(0x306720, MatrixStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t stream = arg(ctx, 0);
    uint64_t matrix = reg64(ctx, 5);
    auto fail = [&](uint32_t at, uint32_t code) {
        g.st32(at, 1);
        g.st32(at + 4, jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {at});
    };
    jal(rdram, ctx, runtime, 0x249C28u, {stream, 1, frame.at(0x50), frame.at(0x54)});
    if (reg64(ctx, 2) == 0)
    {
        fail(frame.at(0), 0x8000001Au);
        ret(ctx, 0);
        return;
    }
    if (g.ld32(frame.at(0x54)) - 0x35000u >= 0x2003u)
    {
        fail(frame.at(0x40), 0x80000004u);
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {frame.at(0), 0, 0x34});
    jal(rdram, ctx, runtime, 0x24D518u, {stream, frame.at(0), g.ld32(frame.at(0x50))});
    if (sext(g.ld32(frame.at(0x50))) != reg64(ctx, 2))
    {
        fail(frame.at(0x40), 0x8000001Au);
        ret(ctx, 0);
        return;
    }
    if (matrix == 0)
    {
        jal(rdram, ctx, runtime, 0x24BFD0u);
        matrix = reg64(ctx, 2);
        if (matrix == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t m = static_cast<uint32_t>(matrix);
    const uint32_t flags = g.ld32(frame.at(0x30)) & 3;
    g.st32(m + 0xC, 0);
    for (uint32_t row = 0; row < 4; ++row)
        for (uint32_t i = 0; i < 12; ++i)
            g.st8(m + row * 16 + i, g.ld8(frame.at(row * 12 + i)));
    g.st32(m + 0xC, flags);
    if (flags == 3)
    {
        uint64_t lastCopy = 0; // a3 = the last 8 bytes the game's copy loaded (+0x24..+0x2B)
        for (uint32_t i = 0; i < 8; ++i)
            lastCopy |= static_cast<uint64_t>(g.ld8(frame.at(0x24 + i))) << (8 * i);
        setReg64(ctx, 7, lastCopy);
        jal(rdram, ctx, runtime, 0x24B6F0u, {m, m});
    }
    setReg64(ctx, 2, matrix);
    retVoid(ctx);
}
} // namespace fn_00306720

// ===== 0x3068C0 InitVifUploadPacket (was 003068c0_InitVifUploadPacket.cpp) =====
// 0x3068C0 InitVifUploadPacket (owner): the object at owner +0x14 gets its upload packet set up: size 0x3D0 (+0x1C), count 0x20 (+0x20),
// +0x18 cleared, the packet at the first 16-byte boundary from +0x28 (+0x24) with words +0x10..+0x1C cleared and its
// first quadword 0 / STCYCL 4,4 (0x01000404) / UNPACK V4-32 of size+4 qwords (0x6C010000 | size + 4); then the setup
// bytes +1..+0xE (1 2 1 1 3 1 2 0 1 0 2 2 0 0) and words +0x10 / +0x14 cleared; returns 1
#include "decomp_d.h"
namespace fn_003068c0 {
PS2X_DECOMP(0x3068C0, InitVifUploadPacket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = g.ld32(arg(ctx, 0) + 0x14);
    const uint32_t packet = (obj + 0x37) & ~15u;
    g.st32(obj + 0x1C, 0x3D0);
    g.st32(obj + 0x24, packet);
    g.st32(obj + 0x20, 0x20);
    g.st32(obj + 0x18, 0);
    g.st32(packet + 0x10, 0);
    g.st32(g.ld32(obj + 0x24) + 0x14, 0);
    g.st32(g.ld32(obj + 0x24) + 0x18, 0);
    g.st32(g.ld32(obj + 0x24) + 0x1C, 0);
    const uint32_t size = g.ld32(obj + 0x1C);
    const uint32_t head = g.ld32(obj + 0x24) & ~15u; // sq
    g.st64(head, 0);
    g.st64(head + 8, static_cast<uint64_t>((size + 4) | 0x6C010000u) << 32 | 0x01000404u);
    g.st8(obj + 5, 3);
    g.st8(obj + 9, 1);
    g.st8(obj + 0xC, 2);
    g.st8(obj + 0xE, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st8(obj + 1, 1);
    g.st8(obj + 2, 2);
    g.st8(obj + 3, 1);
    g.st8(obj + 4, 1);
    g.st8(obj + 6, 1);
    g.st8(obj + 7, 2);
    g.st8(obj + 8, 0);
    g.st8(obj + 0xA, 0);
    g.st8(obj + 0xB, 2);
    g.st8(obj + 0xD, 0);
    ret(ctx, 1);
}
} // namespace fn_003068c0

// ===== 0x306990 PS2AllNodeBody (was 00306990_PS2AllNodeBody.cpp) =====
// 0x306990 PS2AllNodeBody (node, input): the PS2 "all in one" render node (RenderWare PS2All style). A 0xA0-byte state on the stack
// (+0 the node's data, +4 the mesh callbacks, +8 the input object, +0xC mesh header, +0x10 per-mesh slots, +0x14 mode,
// +0x20 1, +0x28..+0x2A flag bytes, +0x2C.. the current mesh) goes to the object callback (data +0x10: (state,
// &state+0x50 holder, 1, state+0x50)); 0 ends with 1. Then the upload header at 0x735650 / count 0x6B41C0: by the
// word at gp-0x6EB0: 0 starts a fresh one (count 2, gp-0x6EB4 = data +0x24), -1 clears it, -5 sets it to 4, others
// copy data +0x24's quadword +0x10 to the current header slot; all but 0 / -1 then write the head quadword (STCYCL 4,4;
// UNPACK of count << 16 | data +0x1C) and 0x242130 sends it. Per mesh: the instance callbacks come from the
// material's object (data +0x18 overriding, the engine default at +0x44 when none), the state's mesh fields are set,
// mode 1 skips straight to the render callback; else the mesh flags get bit 0, a cached slot runs the object's
// check callback (+0) or else all flags 0x7FFF9 are set, flags 0xE run the instance build (0x306DD8; 0 ends with 0),
// and a slot with a resource moves to the front of the engine's resource list; then the render (+0xC) and post-mesh
// (+0x10) callbacks; at the end the node's finish callback (data +0x14); returns 1
#include "decomp_d.h"
namespace fn_00306990 {
PS2X_DECOMP(0x306990, PS2AllNodeBody, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), input = arg(ctx, 1);
    const Frame frame(ctx, 0x150);
    const uint32_t st = frame.at(0);
    const uint32_t data = g.ld32(node + 0x14);
    const uint32_t engine = 0x730FC8u;
    g.st32(st + 4, 0);
    g.st32(st, data);
    const uint32_t object = g.ld32(input);
    g.st32(0x6B41BCu, 0x735660u);
    const uint32_t module = g.ld32(0x6B4190u) + engine;
    g.st32(st + 8, object);
    g.st8(st + 0x29, 0xFF);
    g.st32(st + 0x20, 1);
    g.st32(st + 0xA0, st + 0x50);
    g.st32(st + 0x14, 1);
    g.st32(st + 0x18, 0);
    g.st32(st + 0x1C, 0);
    g.st8(st + 0x28, 0);
    g.st8(st + 0x2A, 0);
    g.st32(st + 0x24, 0);
    g.st32(st + 0xC, 0);
    g.st32(st + 0x10, 0);
    g.st32(0x6B41C0u, 0);
    const uint32_t objectCallback = g.ld32(data + 0x10);
    const uint32_t defaultInstance = g.ld32(module + 0x44); // fp
    if (jal(rdram, ctx, runtime, objectCallback, {st, st + 0xA0, 1, st + 0x50}) == 0)
    {
        ret(ctx, 1);
        return;
    }
    // the upload header
    const uint32_t gp = reg(ctx, 28);
    uint32_t mode = g.ld32(gp - 0x6EB0);
    if (static_cast<int32_t>(g.ld32(st + 0x20)) >= 2)
    {
        g.st32(st + 0x24, 2);
        mode = g.ld32(0x6B41C0u);
    }
    bool writeHead = true;
    if (mode == 0)
    {
        const uint32_t first = g.ld32(data + 0x24);
        g.st32(0x6B41C0u, 2);
        g.st32(gp - 0x6EB4, first);
        writeHead = false;
    }
    else if (mode == 0xFFFFFFFFu)
    {
        g.st32(gp - 0x6EB0, 0);
        writeHead = false;
    }
    else if (mode == 0xFFFFFFFBu)
        g.st32(gp - 0x6EB0, 4);
    else
    {
        const uint32_t src = (g.ld32(data + 0x24) + 0x10) & ~15u, dst = g.ld32(0x6B41BCu) & ~15u; // lq / sq
        g.st64(dst, g.ld64(src));
        g.st64(dst + 8, g.ld64(src + 8));
        g.st32(0x6B41C0u, g.ld32(0x6B41C0u) + 1);
    }
    if (writeHead)
    {
        const uint32_t head = 0x735650u;
        const uint32_t count = g.ld32(0x6B41C0u);
        g.st32(0x6B41BCu, head);
        g.st32(0x6B41C0u, count + 1);
        const uint32_t unpack = (count << 16) | g.ld32(data + 0x1C) | 0x6C000000u;
        g.st64(head, 0);
        g.st64(head + 8, static_cast<uint64_t>(unpack) << 32 | 0x01000404u);
        setReg(ctx, 7, 0);    // a3
        setReg(ctx, 8, head); // t0
    }
    jal(rdram, ctx, runtime, 0x242130u, {g.ld32(st + 0xA0), g.ld32(0x6B41BCu), g.ld32(0x6B41C0u)});
    // the meshes
    const uint32_t header = g.ld32(st + 0xC);
    uint32_t slots = g.ld32(st + 0x10) + 4;
    uint32_t mesh = header + g.ld32(header + 0xC) + 0x10;
    uint32_t lastInstance = 0, callbacks = 0;
    if (g.ld16(header + 4) != 0)
        for (uint32_t i = 0;;)
        {
            setReg(ctx, 6, 0x6B3D60u); // a2
            const uint32_t defaultWord = g.ldu32(0x6B3D60u);
            g.stu32(st + 0x90, defaultWord);
            uint32_t instance = g.ld32(data + 0x18);
            if (instance == 0)
            {
                instance = g.ld32(g.ld32(mesh + 8) + 8);
                if (instance == 0)
                    instance = defaultInstance;
            }
            if (instance != lastInstance)
            {
                const uint32_t owner = g.ld32(instance + 8);
                lastInstance = instance;
                callbacks = g.ld32(owner + 0x14);
                g.st32(st + 4, callbacks);
            }
            g.st32(st + 0x2C, mesh);
            g.st32(st + 0x34, g.ld32(st + 0x14));
            g.st8(st + 0x2B, g.ld8(st + 0x28) & 0x1F);
            g.st32(st + 0x30, slots);
            g.st32(st + 0x38, 0);
            g.st32(st + 0x3C, g.ld32(mesh + 8) + 0xC);
            g.st32(st + 0x40, g.ld32(g.ld32(mesh + 8)));
            g.stu32(st + 0x44, g.ldu32(st + 0x90));
            if (g.ld8(st + 0x2A) != 0)
            {
                const uint32_t word = g.ldu32(g.ld32(mesh + 8) + 4);
                g.stu32(st + 0x44, word);
                setReg(ctx, 6, word); // a2
            }
            if (g.ld32(st + 0x14) != 1)
            {
                const uint32_t flags = g.ld32(st + 0x34) | 1;
                g.st32(st + 0x34, flags);
                setReg(ctx, 5, flags); // a1
                if (g.ld32(g.ld32(st + 0x30)) != 0)
                {
                    const uint32_t check = g.ld32(g.ld32(st + 4));
                    if (check != 0)
                        jal(rdram, ctx, runtime, check, {st});
                }
                else
                    g.st32(st + 0x34, flags | 0x7FFF8u);
                if ((g.ld32(st + 0x34) & 0xE) != 0 && jal(rdram, ctx, runtime, 0x306DD8u, {st}) == 0)
                {
                    ret(ctx, 0);
                    return;
                }
                // a slot holding a resource moves it to the front of the engine's resource list (module +0x24)
                if (g.ld32(g.ld32(g.ld32(st + 0x30))) != 0)
                {
                    auto slot = [&] { return g.ld32(g.ld32(st + 0x30)); };
                    auto list = [&] { return g.ld32(g.ld32(0x6B4198u) + engine + 0x24); };
                    const uint32_t s0 = slot();
                    g.st32(g.ld32(s0 + 4), g.ld32(s0));
                    {
                        const uint32_t s = slot();
                        g.st32(g.ld32(s) + 4, g.ld32(s + 4));
                    }
                    g.st32(slot(), g.ld32(list()));
                    g.st32(slot() + 4, list());
                    g.st32(g.ld32(list()) + 4, slot());
                    g.st32(list(), slot());
                    setReg(ctx, 5, g.ld32(st + 0x30)); // a1, a2: the last loads
                    setReg(ctx, 6, g.ld32(st + 0x30));
                }
            }
            const uint32_t render = g.ld32(g.ld32(st + 4) + 0xC);
            mesh += 0xC;
            jal(rdram, ctx, runtime, render, {st});
            if (const uint32_t post = g.ld32(callbacks + 0x10); post != 0)
                jal(rdram, ctx, runtime, post, {st});
            ++i;
            slots += 4;
            if (i >= g.ld16(header + 4))
                break;
        }
    if (const uint32_t finish = g.ld32(data + 0x14); finish != 0)
        jal(rdram, ctx, runtime, finish, {st});
    ret(ctx, 1);
}
} // namespace fn_00306990

// ===== 0x306DD8 BuildGeometryPacket (was 00306dd8_BuildGeometryPacket.cpp) =====
// 0x306DD8 BuildGeometryPacket (geo): when geo->+0x34 has bit 4 or 8: marks +0x34 | 0x7FFF0; size = +0x2C->+4 (3 * (size - 2) when bit 2 of
// the word at +0xC is set); fills a 24-byte-per-entry table on the stack with 0x263FC0(geo, size, table, &a, &b, &c); drops the old
// packet (its +0x10 = 0) and gets a new one from the renderer hook (geo->+4)->+4 (geo, holder +0x30, that result, 0x263888); fills the
// packet header at +0x18 (size, +0x18 / +0xC words, a / c / b, data start = header + 0x1EF rounded down to 64, then up to 128 when the
// renderer's +0xB4 byte is set), copies the +0x24 + 10 table entries to +0xA8 and, for each renderer slot (8 bytes from +0x20) whose
// flags & 0x2001 are 1, a pair (data start + 16 * entry word, 4 * slot word); then 0x264600(geo). Always: copies the renderer's +0xB5
// header words (every other one from +0x48 of the packet) to the stack, r = hook (geo->+4)->+8(geo), 0x321B90(data start, record +
// record->+8 + 0xDB); returns r (0 when no packet could be made)
#include "decomp_d.h"
namespace fn_00306dd8 {
PS2X_DECOMP(0x306DD8, BuildGeometryPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1C0);
    const uint32_t sp = reg(ctx, 29), geo = arg(ctx, 0);
    const uint32_t table = sp, outA = sp + 0x150, outB = sp + 0x154, outC = sp + 0x158, words = sp + 0x120;
    g.st32(outA, 0);
    const uint32_t holder = g.ld32(geo + 0x30), flags = g.ld32(geo + 0x34), renderer = g.ld32(geo + 4);
    g.st32(outB, 0);
    g.st32(outC, 0);
    uint32_t header = g.ld32(holder) + 0x18;
    if ((flags & 0xC) != 0)
    {
        g.st32(geo + 0x34, flags | 0x7FFF0u);
        uint32_t size = g.ld32(g.ld32(geo + 0x2C) + 4);
        if ((g.ld32(g.ld32(geo + 0xC)) & 2) != 0)
            size = (size - 2) * 3;
        setReg(ctx, 8, outB);
        setReg(ctx, 9, outC);
        const uint32_t made = jal(rdram, ctx, runtime, 0x263FC0u, {geo, size, table, outA});

        // replace the packet
        if (g.ld32(holder) != 0)
            g.st32(g.ld32(holder) + 0x10, 0);
        g.st32(holder, 0);
        const uint32_t packet = jal(rdram, ctx, runtime, g.ld32(renderer + 4), {geo, holder, made, 0x263888u});
        g.st32(holder, packet);
        if (packet == 0)
        {
            ret(ctx, 0);
            return;
        }

        // the header
        header = packet + 0x18;
        g.st32(packet + 0x18, 0);
        g.st32(header + 4, 0);
        g.st32(header + 0x10, g.ld32(geo + 0x18));
        const uint32_t mode = g.ld32(g.ld32(geo + 0xC));
        g.st32(geo + 0x38, mode);
        g.st32(header + 0x14, mode);
        g.st32(header + 0xC, size);
        uint32_t i = 0;
        for (; i < g.ld32(geo + 0x24) + 10; i++)
            for (uint32_t k = 0; k < 0x18; k += 8)
                g.stu64(packet + 0xA8 + i * 0x18 + k, g.ldu64(table + i * 0x18 + k));
        setReg(ctx, 7, i);
        g.st32(header + 0x18, g.ld32(outA));
        g.st32(header + 0x1C, g.ld32(outC));
        g.st32(header + 0x2C, 1);
        g.st32(header + 0x20, g.ld32(outB));
        g.st32(header + 0x24, 0);
        g.st32(header + 0x28, 0);
        uint32_t data = (header + 0x1EF) & ~0x3Fu;
        if (g.ld8(renderer + 0xB4) != 0)
            data = (data + 0x7F) & ~0x7Fu;
        g.st32(header + 8, data);

        // a (data, size) pair for each slot the renderer uses
        uint32_t pair = header + 0x34, s = 0;
        for (; s < g.ld32(geo + 0x24) + 10; s++)
        {
            const uint32_t slot = renderer + 0x20 + s * 8;
            if ((g.ld32(slot) & 0x2001) != 1)
                continue;
            const uint32_t entry = header + 0x98 + s * 0x18;
            const uint32_t at = g.ld32(geo + 0x24) == 0 ? g.ld32(entry) : g.ld32(entry + 4);
            g.st32(pair - 4, g.ld32(header + 8) + at * 16);
            g.st32(pair, g.ld32(slot + 4) * 4);
            pair += 8;
        }
        if (s != 0) // the loop's registers are left for 0x264600
        {
            setReg(ctx, 5, pair);
            setReg(ctx, 6, renderer + 0x20 + s * 8);
            setReg(ctx, 7, s);
            setReg(ctx, 8, header + 0x9C + s * 0x18);
            setReg(ctx, 9, 1);
        }
        jal(rdram, ctx, runtime, 0x264600u, {geo});
    }

    // the header words for the draw hook
    const uint32_t count = g.ld8(renderer + 0xB5);
    setReg(ctx, 5, words);
    setReg(ctx, 6, count);
    setReg(ctx, 7, 0);
    if (count != 0)
    {
        for (uint32_t i = 0; i < count; i++)
            g.st32(words + i * 4, g.ld32(header + 0x30 + i * 8));
        setReg(ctx, 7, count);
        setReg(ctx, 8, words + count * 4);
    }
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(renderer + 8), {geo});
    const uint32_t record = g.ld32(g.ld32(geo + 0x30));
    jal(rdram, ctx, runtime, 0x321B90u, {g.ld32(header + 8), g.ld32(record + 8) + record + 0xDB});
    ret(ctx, r);
}
} // namespace fn_00306dd8

// ===== 0x3070A0 SetLimit3070A0 (was 003070a0_SetLimit3070A0.cpp) =====
// 0x3070A0 SetLimit3070A0 (obj, which, v): with obj and its +0x14 (p) set: which 1 and v nonzero: p->+0x10 = v, which 2:
// p->+0x14 = v, both return obj. Everything else returns 0
#include "decomp_d.h"
namespace fn_003070a0 {
PS2X_DECOMP(0x3070A0, SetLimit3070A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t p = g.ld32(obj + 0x14);
    if (p == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t which = reg64(ctx, 5);
    if (which == 1)
    {
        if (reg64(ctx, 6) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(p + 0x10, v);
        setReg64(ctx, 2, reg64(ctx, 4));
        retVoid(ctx);
        return;
    }
    if (which == 2)
    {
        g.st32(p + 0x14, v);
        setReg64(ctx, 2, reg64(ctx, 4));
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_003070a0

// ===== 0x307100 SetChild18 (was 00307100_SetChild18.cpp) =====
// 0x307100 SetChild18(obj, value): obj->+0x14->+0x18 = value and returns obj; returns 0 when obj or its +0x14 is 0.
#include "ps2x_decomp.h"
namespace fn_00307100 {
PS2X_DECOMP(0x307100, SetChild18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    const uint32_t child = g.ld32(arg(ctx, 0) + 0x14);
    if (child == 0)
        return ret(ctx, 0);
    g.st32(child + 0x18, arg(ctx, 1));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00307100

// ===== 0x307130 Address686910 (was 00307130_Address686910.cpp) =====
// 0x307130 Address686910(): returns 0x686910 (the address of a game object).
#include "ps2x_decomp.h"
namespace fn_00307130 {
PS2X_DECOMP(0x307130, Address686910, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x686910u);
}
} // namespace fn_00307130

// ===== 0x307140 SetupStreamPacket (was 00307140_SetupStreamPacket.cpp) =====
// 0x307140 SetupStreamPacket(src, dst): points dst->+0x10 at gp-0x7300 and dst->+0xC at the packet at 0x686950,
// then fills it from src: packet+8 = src->+0x2C, +0xC and +0 = 0, +0's low byte = the byte at +0x47 + src->u8 +0x24
// of the current record (0x730FC8 + the offset at 0x6B41A8), +0x100 in +0 if src->+0x28 is 0; (gp-0x7300)+4 = 0;
// packet +0x18 = 0x686970, +0x10 = src->+0x28, +0x14 = src->+0x2C. Returns src->+0x28.
#include "ps2x_decomp.h"
namespace fn_00307140 {
PS2X_DECOMP(0x307140, SetupStreamPacket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    g.st32(dst + 0x10, reg(ctx, 28) - 0x7300u);
    g.st32(dst + 0xC, 0x686950u);
    g.st32(0x686958u, g.ld32(src + 0x2C));
    g.st32(g.ld32(dst + 0xC) + 0xC, 0);
    g.st32(g.ld32(dst + 0xC), 0);
    const uint32_t rec = g.ld32(0x6B41A8u) + 0x730FC8u;
    const uint32_t pkt = g.ld32(dst + 0xC);
    const uint32_t idx = g.ld8(src + 0x24);
    const uint32_t word = g.ld32(pkt);
    const uint32_t b = g.ld8(rec + idx + 0x47);
    g.st32(pkt, (word & 0xFFFFFF00u) | b);
    if (g.ld32(src + 0x28) == 0)
    {
        const uint32_t p = g.ld32(dst + 0xC);
        g.st32(p, g.ld32(p) | 0x100u);
    }
    g.st32(g.ld32(dst + 0x10) + 4, 0);
    const uint32_t p = g.ld32(dst + 0xC);
    g.st32(p + 0x18, 0x686970u);
    const uint32_t a = g.ld32(src + 0x28);
    g.st32(p + 0x10, a);
    g.st32(p + 0x14, g.ld32(src + 0x2C));
    ret(ctx, a);
}
} // namespace fn_00307140

// ===== 0x307200 Nothing307200 (was 00307200_Nothing307200.cpp) =====
// 0x307200 Nothing307200 (): does nothing (an empty function)
#include "decomp_d.h"
namespace fn_00307200 {
PS2X_DECOMP(0x307200, Nothing307200, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
} // namespace fn_00307200

// ===== 0x307208 SetField14To7FFF8 (was 00307208_SetField14To7FFF8.cpp) =====
// 0x307208 SetField14To7FFF8(obj): obj+0x14 = 0x7FFF8; returns it.
#include "ps2x_decomp.h"
namespace fn_00307208 {
PS2X_DECOMP(0x307208, SetField14To7FFF8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x14, 0x7FFF8u);
    ret(ctx, 0x7FFF8u);
}
} // namespace fn_00307208

// ===== 0x307218 AttachOrStore307218 (was 00307218_AttachOrStore307218.cpp) =====
// 0x307218 AttachOrStore307218 (obj, out): with obj->+4 set: returns 0x24B670(*out, obj->+4, (word at 0x730FC8) + 0x20);
// else *out = that address and returns 0x730000 (what the game's v0 holds then)
#include "decomp_d.h"
namespace fn_00307218 {
PS2X_DECOMP(0x307218, AttachOrStore307218, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t n = g.ld32(obj + 4), where = g.ld32(0x730FC8u) + 0x20;
    if (n != 0)
    {
        jal(rdram, ctx, runtime, 0x24B670u, {g.ld32(out), n, where});
        retVoid(ctx);
        return;
    }
    g.st32(out, where);
    ret(ctx, 0x730000u);
}
} // namespace fn_00307218

// ===== 0x307258 Kind307258 (was 00307258_Kind307258.cpp) =====
// 0x307258 Kind307258 (obj, out): *out = 2 when bit 4 of obj->+0 is set, else 1; returns 2
#include "decomp_d.h"
namespace fn_00307258 {
PS2X_DECOMP(0x307258, Kind307258, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(out, 1);
    if ((g.ld32(obj) & 4u) != 0)
        g.st32(out, 2);
    ret(ctx, 2);
}
} // namespace fn_00307258

// ===== 0x307280 NewListHead (was 00307280_NewListHead.cpp) =====
// 0x307280 NewListHead (owner, &out, size, tag): 0x22EF58(0, 0x80), n = 0x22F778(size + 0x18, 0) (an allocation); *out = n and its fields
// +4 = 0, +0 = 0, +0xC = owner->+8, +8 = size, +0x10 = 0, +0x14 = tag (each through *out again); returns *out
#include "decomp_d.h"
namespace fn_00307280 {
PS2X_DECOMP(0x307280, NewListHead, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), out = arg(ctx, 1), size = arg(ctx, 2), tag = arg(ctx, 3);
    jal(rdram, ctx, runtime, 0x22EF58u, {0u, 0x80u});
    const uint32_t n = jal(rdram, ctx, runtime, 0x22F778u, {size + 0x18, 0u});
    g.st32(out, n);
    g.st32(n + 4, 0);
    g.st32(g.ld32(out), 0);
    const uint32_t head = g.ld32(out);
    g.st32(head + 0xC, g.ld32(owner + 8));
    g.st32(g.ld32(out) + 8, size);
    const uint32_t last = g.ld32(out);
    g.st32(last + 0x10, 0);
    g.st32(g.ld32(out) + 0x14, tag);
    ret(ctx, last);
}
} // namespace fn_00307280

// ===== 0x307310 DoNothing307310 (was 00307310_DoNothing307310.cpp) =====
// 0x307310 DoNothing307310 (): an empty function: returns at once, v0 untouched
#include "decomp_d.h"
namespace fn_00307310 {
PS2X_DECOMP(0x307310, DoNothing307310, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
} // namespace fn_00307310

// ===== 0x307318 SetRasterFormat (was 00307318_SetRasterFormat.cpp) =====
// 0x307318 SetRasterFormat (raster, x): prepares the raster's data (0x307140(data, raster), 0x307200(data), 0x307208(raster), 0x307218(data, x),
// 0x307258(data, &depth) with data = raster->+8); then from the format flags (raster->+0xC, first word) picks its type
// (+0x29) and flags (+0x28, from the byte at 0x6B3550): bit 0 or bit 4 = 4, no low byte or bit 1 = 3 (| 4), bit 3 = 2
// (| 0x10), else 1 or 6 for bit 5 (| 0x14); flag 2 too unless depth is 2; +0x2A = 1; returns 1
#include "decomp_d.h"
namespace fn_00307318 {
PS2X_DECOMP(0x307318, SetRasterFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t raster = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t data = g.ld32(raster + 8), depthAt = frame.at(0);
    jal(rdram, ctx, runtime, 0x307140u, {data, raster});
    jal(rdram, ctx, runtime, 0x307200u, {data});
    jal(rdram, ctx, runtime, 0x307208u, {raster});
    jal(rdram, ctx, runtime, 0x307218u, {data, x});
    jal(rdram, ctx, runtime, 0x307258u, {data, depthAt});
    const uint32_t format = g.ld32(g.ld32(raster + 0xC));
    const int32_t depth = static_cast<int32_t>(g.ld32(depthAt));
    const uint8_t base = g.ld8(0x6B3550u);
    uint8_t type, flags;
    if (format & 1)
    {
        type = 4;
        flags = base;
    }
    else if ((format & 0xFF) == 0 || (format & 2))
    {
        type = 3;
        flags = base | 4;
    }
    else if (format & 0x10)
    {
        type = 4;
        flags = base;
    }
    else if (format & 8)
    {
        type = 2;
        flags = base | 0x10;
    }
    else
    {
        type = (format & 0x20) ? 6 : 1;
        flags = base | 0x14;
    }
    g.st8(raster + 0x29, type);
    g.st8(raster + 0x28, flags);
    if (depth != 2)
        g.st8(raster + 0x28, g.ld8(raster + 0x28) | 2);
    g.st8(raster + 0x2A, 1);
    ret(ctx, 1);
}
} // namespace fn_00307318

// ===== 0x307448 Call307280ReturnOut (was 00307448_Call307280ReturnOut.cpp) =====
// 0x307448 Call307280ReturnOut (a, &out, ...): calls 0x307280 with the same arguments; returns *out
#include "decomp_d.h"
namespace fn_00307448 {
PS2X_DECOMP(0x307448, Call307280ReturnOut, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x307280u);
    ret(ctx, g.ld32(out));
}
} // namespace fn_00307448

// ===== 0x307470 Forward307470To3079E0 (was 00307470_Forward307470To3079E0.cpp) =====
// 0x307470 Forward307470To3079E0 (...): calls 0x3079E0 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00307470 {
PS2X_DECOMP(0x307470, Forward307470To3079E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x3079E0u)), retVoid(ctx));
}
} // namespace fn_00307470

// ===== 0x307490 WriteMaterialPacket (was 00307490_WriteMaterialPacket.cpp) =====
// 0x307490 WriteMaterialPacket (mat): after 0x22EF58(0, 13) appends to the packet at 0x6B412C: a DMA tag (0x1000000A); the
// alpha-test flag (mat +0x47 not 0xFF, or 0x6B4134; bit 6 of 0x6B3510, kept at gp-0x6F34); the TEST register word at
// 0x5C0F90 with bits 47-57 = 0x6B3510 | +0x29 (stored back too); three VIF UNPACKs (0x3FB / 0x3FC / 0x3FD) of: the
// colour +0x44..+0x47 as floats (rgb scaled by 1/255 or 0x3B011B50 with flag 0x10, alpha by 0x3B011B50); the
// vector at +0x3C times 255 with +0x1C; the blend mode words (0x5C1010 / 0x5C1020, or 0x5C1030 / 0x5C1040 with mode
// bit 3 for the 0x6B3560 / 0x6B3564 cases) and a mode word (0x6B3558 / 0x6B355C, 0x20 for pipeline 3); +0x2B the
// texture slot (+0x28 bits 3-5), its texture (+4 -> +0x18 table) as a new TEX0 when it changed (0x6B3554); the mesh
// header (+0x30 -> +0): +0x1C = 1, the instance word; then with interrupts off its +0x18 count up, and +0x1C up
// (the first time 0x22E5F8 queues it); returns 1
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00307490 {
PS2X_DECOMP(0x307490, WriteMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28); // gp-relative globals below
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x22EF58u, {0, 0xD});
    const uint32_t cursor = 0x6B412Cu, flags = 0x6B3510u;
    auto put = [&](uint64_t lo, uint64_t hi) { // one quadword at the packet cursor
        const uint32_t p = g.ld32(cursor);
        g.st64(p, lo);
        g.st64(p + 8, hi);
        g.st32(cursor, p + 0x10);
    };
    auto copy = [&](uint32_t from) { put(g.ld64(from), g.ld64(from + 8)); };
    auto packFloats = [&](float w0, float w1, float w2, float w3) {
        uint32_t w[4];
        std::memcpy(&w[0], &w0, 4);
        std::memcpy(&w[1], &w1, 4);
        std::memcpy(&w[2], &w2, 4);
        std::memcpy(&w[3], &w3, 4);
        put(w[0] | static_cast<uint64_t>(w[1]) << 32, w[2] | static_cast<uint64_t>(w[3]) << 32);
    };
    put(0x1000000Au, 0);
    put(0, 0x6C0103FA01000404ull); // STCYCL 4/4, UNPACK V4-32 at 0x3FA

    const uint32_t alphaTest = (g.ld8(mat + 0x47) ^ 0xFF) != 0;
    g.st32(gp - 0x6F34, alphaTest);
    if ((alphaTest | g.ld32(0x6B4134u)) != 0)
        g.st64(flags, g.ld64(flags) | 0x40);
    else
        g.st64(flags, g.ld64(flags) & ~0x40ull);
    const uint64_t test = (g.ld64(0x5C0F90u) & 0xFC007FFFFFFFFFFFull) |
                          (static_cast<uint64_t>((g.ld32(flags) | g.ld8(mat + 0x29)) & 0x7FF) << 47);
    const uint64_t testHi = g.ld64(0x5C0F98u);
    g.st64(0x5C0F90u, test);
    g.st64(0x5C0F98u, testHi);
    put(test, testHi);

    put(0, 0x6C0103FB01000404ull);
    const float scale = (g.ld64(flags) & 0x10) != 0 ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float alphaScale = fbits(0x3B011B50u);
    packFloats(mul_s(static_cast<float>(g.ld8(mat + 0x44)), scale), mul_s(static_cast<float>(g.ld8(mat + 0x45)), scale),
               mul_s(static_cast<float>(g.ld8(mat + 0x46)), scale), mul_s(static_cast<float>(g.ld8(mat + 0x47)), alphaScale));

    put(0, 0x6C0103FC01000404ull);
    const uint32_t vec = g.ld32(mat + 0x3C);
    const float k = fbits(0x437F0001u);
    const float w = g.ldf(mat + 0x1C);
    packFloats(mul_s(g.ldf(vec), k), mul_s(g.ldf(vec + 4), k), mul_s(g.ldf(vec + 8), k), w);
    ctx->f[0] = w;

    uint32_t mode = g.ld8(mat + 0x28) & 7;
    put(0, 0x6C0303FD01000404ull);
    const bool other = (g.ld32(0x6B3560u) != 0 && (mode & 4) == 0) || (g.ld32(0x6B3564u) != 0 && (mode & 4) != 0);
    if (other)
    {
        mode |= 8;
        copy(0x5C1030u);
        copy(0x5C1040u);
    }
    else
    {
        copy(0x5C1010u);
        copy(0x5C1020u);
    }
    g.st32(gp - 0x7B18, 0);
    if (g.ld32(0x6B4140u) == 3)
        g.st32(0x6B3558u, 0x20);
    put(mode, static_cast<uint64_t>(g.ld32(0x6B355Cu)) << 32 | g.ld32(0x6B3558u));

    const uint32_t bits = g.ld8(mat + 0x28);
    const uint8_t slot = static_cast<uint8_t>((((bits & 0x10) | (bits & 8)) >> 2) | ((bits & 0x20) >> 5));
    g.st8(mat + 0x2B, slot);
    const uint32_t tex = g.ld32(slot * 4 + g.ld32(g.ld32(mat + 4) + 0x18));
    if (g.ld32(0x6B3554u) != tex)
    {
        put(static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

    g.st32(g.ld32(g.ld32(mat + 0x30)) + 0x1C, 1);
    const uint32_t mesh = g.ld32(g.ld32(mat + 0x30));
    const uint32_t entry = mesh + 0x18;
    put(static_cast<uint64_t>(g.ld32(entry + 8)) << 32 | 0x50000000u,
        static_cast<uint64_t>(g.ld32(g.ld32(mat + 4) + 0x14) | 0x2000000u) << 32 | 0x3000000u);
    do
        ctx->cop0_status &= ~0x10000u; // di; sync.p
    while ((ctx->cop0_status & 0x10000u) != 0);
    g.st32(mesh + 0x18, g.ld32(mesh + 0x18) + 1);
    ctx->cop0_status |= 0x10000u; // ei
    const uint32_t uses = g.ld32(entry + 4) + 1;
    g.st32(entry + 4, uses);
    if (uses == 1)
    {
        setReg(ctx, 5, mesh);
        setReg(ctx, 6, 0x2000000u);
        setReg(ctx, 7, 0x3000000u);
        setReg(ctx, 8, 0x50000000u);
        setReg(ctx, 9, 1);
        setReg(ctx, 10, entry);
        jal(rdram, ctx, runtime, 0x22E5F8u, {entry});
    }
    ret(ctx, 1);
}
} // namespace fn_00307490

// ===== 0x3079B8 Call307310WithOwner (was 003079b8_Call307310WithOwner.cpp) =====
// 0x3079B8 Call307310WithOwner (obj): calls 0x307310(obj->+8, obj); returns 1
#include "decomp_d.h"
namespace fn_003079b8 {
PS2X_DECOMP(0x3079B8, Call307310WithOwner, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x307310u, {g.ld32(obj + 8), obj});
    ret(ctx, 1);
}
} // namespace fn_003079b8

// ===== 0x3079E0 UnpackStripAttributes (was 003079e0_UnpackStripAttributes.cpp) =====
// 0x3079E0 UnpackStripAttributes (job): copies the strip's vertices (0x24 bytes each, from the mesh +0xC) into the packet rows of the
// unpack plan at [[job +0x30]] + 0x18: positions (12 bytes, when job +0x34 has 0x10 and the mesh flags 8), texture coordinates (+0x1C,
// 8 bytes; 0x80 and 1) and colours (+0xC, a word; 0x40 and 0x10); each pass walks the strips in rows (row start +0x98/+0xC8/+0xF8, a
// row holds the +0x90/+0xC0/+0xF0 count while more than the +0x18 limit is left, else the rest moved back by the +0xA4/+0xD4/+0x104
// step; next row +0xA0/+0xD0/+0x100), picking each vertex through the index list (job +0x2C, or the built-in table at 0x6B0B08 with
// flag 0x100) with the triangle-order bytes at 0x6B0B08 (a list or, with flag 2, strips); returns 1
#include "decomp_d.h"
namespace fn_003079e0 {
PS2X_DECOMP(0x3079E0, UnpackStripAttributes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t job = arg(ctx, 0);
    const uint32_t mesh = g.ld32(job + 8);
    const uint32_t plan = g.ld32(g.ld32(job + 0x30)) + 0x18;
    const uint32_t flags = g.ld32(g.ld32(job + 0xC));
    const int32_t total = static_cast<int32_t>(g.ld32(plan + 0xC));
    const uint32_t kOrder = 0x6B0B08u;
    // the triangle-order table: a shift pattern, the first index, and three byte lists
    uint32_t pattern, first, shiftA, shiftB, advance;
    if (flags & 2)
    {
        pattern = g.ld8(kOrder + 7);
        first = g.ld8(kOrder + 8);
        shiftA = kOrder + 9;
        shiftB = kOrder + 0xC;
        advance = kOrder + 0xF;
    }
    else
    {
        pattern = g.ld8(kOrder + 2);
        first = g.ld8(kOrder + 3);
        shiftA = kOrder + 4;
        shiftB = kOrder + 5;
        advance = kOrder + 6;
    }
    const uint32_t overlap = (flags & 1) ? 2u : (flags & 8) ? 1u : 0u; // vertices shared between rows
    uint32_t indices = kOrder;
    if (!(g.ld32(g.ld32(job + 0xC)) & 0x100))
    {
        const uint32_t t = shiftA;
        shiftA = shiftB;
        shiftB = t;
        indices = g.ld32(g.ld32(job + 0x2C));
    }

    uint32_t lastFloat = 0;
    bool anyFloat = false;
    // one pass: rows of the plan (start +rowAt, count +countAt, back step +backAt, next step +stepAt), each vertex copied by copy()
    const auto pass = [&](uint32_t rowAt, uint32_t countAt, uint32_t backAt, uint32_t stepAt, uint32_t base, auto copy) {
        uint32_t at = first, phase = 0;
        uint32_t row = g.ld32(plan + 8) + (g.ld32(plan + rowAt) << 4);
        int32_t left = total;
        while (left > 0)
        {
            uint32_t cursor = row;
            uint32_t n;
            if (static_cast<int32_t>(g.ld32(plan + 0x18)) < left)
            {
                n = g.ld32(plan + countAt);
                left -= static_cast<int32_t>(n - overlap);
            }
            else
            {
                n = static_cast<uint32_t>(left);
                left = 0;
                row -= static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(plan + backAt)))) << 4;
                cursor = row;
            }
            for (; n != 0; n--)
            {
                const uint32_t hi = at << (g.ld8(shiftA + phase) & 31), lo = at << (g.ld8(shiftB + phase) & 31);
                const uint32_t index = (g.ld16(indices + (hi << 1)) + lo) & 0xFFFF;
                cursor = copy(base + index * 0x24, cursor);
                at += g.ld8(advance + phase);
                phase = (pattern >> (phase * 2 & 31)) & 3;
            }
            at -= overlap;
            row += static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(plan + stepAt)))) << 4;
        }
    };
    const uint32_t what = g.ld32(job + 0x34), has = g.ld32(mesh);
    if ((what & 0x10) && (has & 8))
        pass(0x98, 0x90, 0xA4, 0xA0, g.ld32(mesh + 0xC), [&](uint32_t v, uint32_t to) {
            for (uint32_t k = 0; k < 12; k += 4)
                g.st32(to + k, g.ld32(v + k));
            lastFloat = g.ld32(v + 8);
            anyFloat = true;
            return to + 12;
        });
    if ((what & 0x80) && (has & 1))
        pass(0xC8, 0xC0, 0xD4, 0xD0, g.ld32(mesh + 0xC), [&](uint32_t v, uint32_t to) {
            g.st32(to, g.ld32(v + 0x1C));
            g.st32(to + 4, g.ld32(v + 0x20));
            lastFloat = g.ld32(v + 0x20);
            anyFloat = true;
            return to + 8;
        });
    if ((what & 0x40) && (has & 0x10))
        pass(0xF8, 0xF0, 0x104, 0x100, g.ld32(mesh + 0xC), [&](uint32_t v, uint32_t to) {
            g.st32(to, g.ld32(v + 0xC));
            return to + 4;
        });
    if (anyFloat)
        std::memcpy(&ctx->f[0], &lastFloat, 4); // f0 is left holding the last coordinate copied
    ret(ctx, 1);
}
} // namespace fn_003079e0

// ===== 0x307E88 ReadVertexFormat (was 00307e88_ReadVertexFormat.cpp) =====
// 0x307E88 ReadVertexFormat (reader): out = reader +0x14; the format from 0x304358 (none: 4 streams, 0x100, 0x40, mode 3, returns 0);
// copies its stream count (+0x38, none returns 0), +0x30 / +0x34 and mode +0x3C (0 means 3); then for its ten attribute entries
// (+0 name, +8 flags): none clears the slot; flag 1 (bound) or 0x10 (generated) keeps the flags and a size class from the top byte
// (0x60/0x65/0x6E 1, 0x64/0x6D 2, 0x68 3, else 4); a bound one with 0x10, with 0x2000 among 2|4, or flag 8 on an entry past 6 (or
// any past 6 without 2|4) is reported through the [0x73108C] hook and returns 0; 2|4 adds a cleared extra slot; an attribute that is
// neither is reported by its built-in name; at least one entry ends in 0x2638B8(out)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00307e88 {
PS2X_DECOMP(0x307E88, ReadVertexFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x430);
    const uint32_t sp = reg(ctx, 29);
    const uint32_t out = g.ld32(arg(ctx, 0) + 0x14);
    const uint32_t desc = jal(rdram, ctx, runtime, 0x304358u, {arg(ctx, 0)});
    if (desc == 0)
    {
        g.st8(out + 0xB6, 4);
        g.st32(out + 0xBC, 0x100);
        g.st32(out + 0x1F4, 0x40);
        g.st32(out + 0xB0, 3);
        ret(ctx, 0);
        return;
    }
    const uint8_t streams = g.ld8(desc + 0x38);
    g.st8(out + 0xB6, streams);
    if (streams == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(out + 0xBC, g.ld32(desc + 0x30));
    g.st32(out + 0x1F4, g.ld32(desc + 0x34));
    const uint32_t mode = g.ld32(desc + 0x3C);
    g.st32(out + 0xB0, mode != 0 ? mode : 3);
    g.st8(out + 0xB5, 0);

    const auto sizeClass = [](uint32_t flags) -> uint32_t {
        switch (flags & 0xFF000000u)
        {
        case 0x60000000u: case 0x65000000u: case 0x6E000000u: return 1;
        case 0x64000000u: case 0x6D000000u: return 2;
        case 0x68000000u: return 3;
        default: return 4;
        }
    };
    // the built-in attribute names (copied to the stack for the message)
    static const uint32_t kName[10] = {0x6B3D80u, 0x6B3D88u, 0x6B3D90u, 0x6B3D98u, 0x6B3DA0u,
                                       0x6B3DA8u, 0x6B3DB0u, 0x6B3DB8u, 0x6B3DC0u, 0x6B3DC8u};
    static const uint32_t kNameLen[10] = {4, 5, 3, 4, 5, 7, 6, 6, 6, 6};
    uint64_t a3 = ps2x_decomp::reg64(ctx, 7); // registers the message hook sees as the original leaves them
    uint32_t lastFlags = 0, lastEntry = 0, used = 0;
    const auto report = [&](uint32_t buf, uint32_t fmt, uint32_t name, uint32_t i) {
        ps2x_decomp::setReg64(ctx, 7, a3);
        setReg(ctx, 8, i);
        setReg(ctx, 9, desc);
        jal(rdram, ctx, runtime, g.ld32(0x73108Cu), {buf, fmt, name});
        ret(ctx, 0);
    };
    for (uint32_t i = 0; i < 10; i++)
    {
        const uint32_t entry = g.ld32(desc + i * 4);
        if (entry == 0)
        {
            g.st32(out + i * 8 + 0x20, 0);
            continue;
        }
        used++;
        const uint32_t flags = g.ld32(entry + 8);
        lastFlags = flags;
        lastEntry = entry;
        if (flags & 1)
        {
            a3 = i * 8;
            g.st32(out + i * 8 + 0x20, flags);
            if (g.ld32(entry + 8) & 0x10)
                return report(sp, 0x6B0B20u, g.ld32(entry), i);
            g.st32(out + i * 8 + 0x24, sizeClass(flags));
            const uint32_t now = g.ld32(entry + 8);
            if (now & 6)
            {
                if (now & 0x2000)
                    return report(sp + 0x100, 0x6B0BA0u, g.ld32(entry), i);
                const uint8_t extra = g.ld8(out + 0xB5);
                g.st32(out + extra * 4 + 0x80, 0);
                g.st8(out + 0xB5, static_cast<uint8_t>(extra + 1));
            }
            else if (!(i < 6))
                return report(sp + 0x200, 0x6B0C30u, g.ld32(entry), i);
            else if (now & 8)
                return report(sp + 0x300, 0x6B0CC0u, g.ld32(entry), i);
        }
        else if (flags & 0x10)
        {
            a3 = i * 8;
            g.st32(out + i * 8 + 0x20, flags);
            g.st32(out + i * 8 + 0x24, sizeClass(flags));
        }
        else
        {
            for (uint32_t k = 0; k < kNameLen[i]; k++)
                g.st8(sp + 0x100 + k, g.ld8(kName[i] + k));
            return report(sp, 0x6B0D98u, sp + 0x100, i);
        }
    }
    if (used == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 5, lastFlags);
    setReg(ctx, 6, lastEntry);
    ps2x_decomp::setReg64(ctx, 7, a3);
    setReg(ctx, 8, 10);
    setReg(ctx, 9, desc);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2638B8u, {out})), retVoid(ctx));
}
} // namespace fn_00307e88

// ===== 0x3082F0 InitState14 (was 003082f0_InitState14.cpp) =====
// 0x3082F0 InitState14 (obj): r = 0x307E88(obj); when it worked sets up obj->+0x14: +0x18 = 0x5C0EC0, +0x328 = 0x34F9, +0x1C = 0x20,
// +0x14 = 0x114 and clears +0..+0x10; returns r
#include "decomp_d.h"
namespace fn_003082f0 {
PS2X_DECOMP(0x3082F0, InitState14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = g.ld32(arg(ctx, 0) + 0x14);
    jal(rdram, ctx, runtime, 0x307E88u);
    const uint64_t r = reg64(ctx, 2);
    if (r == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(state + 0x18, 0x5C0EC0u);
    g.st32(state + 0x328, 0x34F9u);
    g.st32(state + 0x1C, 0x20u);
    g.st32(state + 0x14, 0x114u);
    for (uint32_t off = 0; off <= 0x10; off += 4)
        g.st32(state + off, 0);
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_003082f0

// ===== 0x308360 ReturnFalse308360 (was 00308360_ReturnFalse308360.cpp) =====
// 0x308360 ReturnFalse308360 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_00308360 {
PS2X_DECOMP(0x308360, ReturnFalse308360, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_00308360

// ===== 0x308368 NewHeader40 (was 00308368_NewHeader40.cpp) =====
// 0x308368 NewHeader40 (x): p = 0x3042B0(x, 0x40); when it worked clears its first 10 words and sets +0x30 = +0x34 = 0x114,
// +0x38 = 4, +0x3C = 0, returning 1; else 0
#include "decomp_d.h"
namespace fn_00308368 {
PS2X_DECOMP(0x308368, NewHeader40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = jal(rdram, ctx, runtime, 0x3042B0u, {arg(ctx, 0), 0x40u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0; i < 10; ++i)
        g.st32(p + 4 * i, 0);
    g.st32(p + 0x30, 0x114);
    g.st32(p + 0x38, 4);
    g.st32(p + 0x3C, 0);
    g.st32(p + 0x34, 0x114);
    ret(ctx, 1);
}
} // namespace fn_00308368

// ===== 0x3083D0 SetPlatformSlot (was 003083d0_SetPlatformSlot.cpp) =====
// 0x3083D0 SetPlatformSlot (obj, item, n): puts item in slot n (0-9) of obj's slot table (0x304358(obj); made with 0x308368(obj) when
// missing) when item's platform name (+0xC) is "PS2" by the compare hook at 0x7310B0 (0 = same); slots 0-5 (the game's table at 0x6B0E10)
// first need item->+8 to have one of the bits 0x68000000 / 0x6C000000 / 0x64000000 / 0x6C000000 / 0x6E000000 (+ bit 0x4000) /
// 0x6E000000 and one compare more before (0 when it differs); returns obj, or 0 when obj / item is 0, n > 9, the bits are missing or the
// table can't be made; a different name on the last compare returns obj unchanged
#include "decomp_d.h"
namespace fn_003083d0 {
PS2X_DECOMP(0x3083D0, SetPlatformSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1), n = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    const uint32_t kCompareHook = 0x7310B0u, kPS2 = 0x6B36C8u;
    const auto compare = [&] { return jal(rdram, ctx, runtime, g.ld32(kCompareHook), {g.ld32(item + 0xC), kPS2}); };

    if (obj == 0 || item == 0 || n >= 10)
    {
        ret(ctx, 0);
        return;
    }
    if (n < 6)
    {
        static const uint32_t kNeed[6] = {0x68000000u, 0x6C000000u, 0x64000000u, 0x6C000000u, 0x6E000000u, 0x6E000000u};
        const uint32_t flags = g.ld32(item + 8);
        if ((flags & kNeed[n]) == 0 || (n == 4 && (flags & 0x4000) == 0))
        {
            ret(ctx, 0);
            return;
        }
        if (compare() != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (compare() != 0)
    {
        ret(ctx, obj);
        return;
    }
    uint32_t table = jal(rdram, ctx, runtime, 0x304358u, {obj});
    if (table == 0)
    {
        if (jal(rdram, ctx, runtime, 0x308368u, {obj}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        table = jal(rdram, ctx, runtime, 0x304358u, {obj});
    }
    g.st32(table + n * 4, item);
    ret(ctx, obj);
}
} // namespace fn_003083d0

// ===== 0x3085F8 SetRasterLayout3 (was 003085f8_SetRasterLayout3.cpp) =====
// 0x3085F8 SetRasterLayout3 (obj, w, h, d): 0 unless obj is set, w > 0, h >= 3, d > 0; the record r = 0x304358(obj) (when there is none, 0x308368(obj)
// must make one, else 0) must have none of the bits 0x1C in r->+0x3C (else 0); then r->+0x3C = 0x3, +0x38 = w, +0x30 = h * w, +0x34 = d * w * 3; returns obj
#include "decomp_d.h"
namespace fn_003085f8 {
PS2X_DECOMP(0x3085F8, SetRasterLayout3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t w = arg(ctx, 1), h = arg(ctx, 2), d = arg(ctx, 3);
    if (obj == 0 || static_cast<int32_t>(w) <= 0 || static_cast<int32_t>(h) < 3 || static_cast<int32_t>(d) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    if (r != 0)
    {
        if (g.ld32(r + 0x3C) & 0x1Cu)
        {
            ret(ctx, 0);
            return;
        }
    }
    else
    {
        jal(rdram, ctx, runtime, 0x308368u, {static_cast<uint32_t>(obj)});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    }
    g.st32(r + 0x3C, 0x3);
    g.st32(r + 0x38, w);
    g.st32(r + 0x30, h * w);
    g.st32(r + 0x34, d * (w * 3));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_003085f8

// ===== 0x3086D0 SetRasterLayoutC (was 003086d0_SetRasterLayoutC.cpp) =====
// 0x3086D0 SetRasterLayoutC (obj, w, h, d): 0 unless obj is set, w > 0, h >= 2, d > 0; the record r = 0x304358(obj) (when there is none, 0x308368(obj)
// must make one, else 0) must have none of the bits 0x13 in r->+0x3C (else 0); then r->+0x3C = 0xC, +0x38 = w, +0x30 = h * w, +0x34 = d * w * 2; returns obj
#include "decomp_d.h"
namespace fn_003086d0 {
PS2X_DECOMP(0x3086D0, SetRasterLayoutC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t w = arg(ctx, 1), h = arg(ctx, 2), d = arg(ctx, 3);
    if (obj == 0 || static_cast<int32_t>(w) <= 0 || static_cast<int32_t>(h) < 2 || static_cast<int32_t>(d) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    if (r != 0)
    {
        if (g.ld32(r + 0x3C) & 0x13u)
        {
            ret(ctx, 0);
            return;
        }
    }
    else
    {
        jal(rdram, ctx, runtime, 0x308368u, {static_cast<uint32_t>(obj)});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    }
    g.st32(r + 0x3C, 0xC);
    g.st32(r + 0x38, w);
    g.st32(r + 0x30, h * w);
    g.st32(r + 0x34, d * (w * 2));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_003086d0

// ===== 0x3087A0 SetRasterLayout10 (was 003087a0_SetRasterLayout10.cpp) =====
// 0x3087A0 SetRasterLayout10 (obj, w, h): 0 unless obj is set, w > 0, h > 0; the record r = 0x304358(obj) (when there is none, 0x308368(obj)
// must make one, else 0) must have none of the bits 0xF in r->+0x3C (else 0); then r->+0x3C = 0x10, +0x38 = w, +0x34 = h * w; returns obj
#include "decomp_d.h"
namespace fn_003087a0 {
PS2X_DECOMP(0x3087A0, SetRasterLayout10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t w = arg(ctx, 1), h = arg(ctx, 2);
    if (obj == 0 || static_cast<int32_t>(w) <= 0 || static_cast<int32_t>(h) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    if (r != 0)
    {
        if (g.ld32(r + 0x3C) & 0xFu)
        {
            ret(ctx, 0);
            return;
        }
    }
    else
    {
        jal(rdram, ctx, runtime, 0x308368u, {static_cast<uint32_t>(obj)});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    }
    g.st32(r + 0x3C, 0x10);
    g.st32(r + 0x38, w);
    g.st32(r + 0x34, h * w);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_003087a0

// ===== 0x308858 SetChild14 (was 00308858_SetChild14.cpp) =====
// 0x308858 SetChild14(obj, value): obj->+0x14->+0x14 = value and returns obj; returns 0 when obj or its +0x14 is 0.
#include "ps2x_decomp.h"
namespace fn_00308858 {
PS2X_DECOMP(0x308858, SetChild14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    const uint32_t child = g.ld32(arg(ctx, 0) + 0x14);
    if (child == 0)
        return ret(ctx, 0);
    g.st32(child + 0x14, arg(ctx, 1));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00308858

// ===== 0x308888 SetCallback (was 00308888_SetCallback.cpp) =====
// 0x308888 SetCallback(obj, fn, arg): sets obj->+0x14's +0x18 = fn and +0x1C = arg; with fn = 0 the default
// (0x5C0EC0, 0x20) instead. Returns obj, or 0 if obj or obj->+0x14 is 0, or fn is set but arg is 0.
#include "ps2x_decomp.h"
namespace fn_00308888 {
PS2X_DECOMP(0x308888, SetCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), fn = arg(ctx, 1), a = arg(ctx, 2);
    if (obj == 0)
        return ret(ctx, 0);
    const uint32_t cb = g.ld32(obj + 0x14);
    if (cb == 0)
        return ret(ctx, 0);
    if (fn == 0)
    {
        g.st32(cb + 0x18, 0x5C0EC0u);
        g.st32(g.ld32(obj + 0x14) + 0x1C, 0x20);
        return ret(ctx, obj);
    }
    if (a == 0)
        return ret(ctx, 0);
    g.st32(cb + 0x18, fn);
    g.st32(g.ld32(obj + 0x14) + 0x1C, a);
    ret(ctx, obj);
}
} // namespace fn_00308888

// ===== 0x3088E8 SetTransformField (was 003088e8_SetTransformField.cpp) =====
// 0x3088E8 SetTransformField (obj, field, value): sets word field - 1 (0..4) of obj's +0x14 record; fields 2-4 ignore a 0 value; returns obj, or
// 0 when there is no record, the field is out of range or the value was ignored
#include "decomp_d.h"
namespace fn_003088e8 {
PS2X_DECOMP(0x3088E8, SetTransformField, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), value = arg(ctx, 2);
    if (obj64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t rec = g.ld32(obj + 0x14);
    const uint32_t index = arg(ctx, 1) - 1;
    if (rec == 0 || index >= 5 || (index >= 1 && index <= 3 && value == 0))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(rec + index * 4, value);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_003088e8

// ===== 0x308980 Address6869A0 (was 00308980_Address6869A0.cpp) =====
// 0x308980 Address6869A0(): returns 0x6869A0 (the address of a game object).
#include "ps2x_decomp.h"
namespace fn_00308980 {
PS2X_DECOMP(0x308980, Address6869A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6869A0u);
}
} // namespace fn_00308980

// ===== 0x308990 SetupDrawChain (was 00308990_SetupDrawChain.cpp) =====
// 0x308990 SetupDrawChain (node, ctx): for each node of the chain (+0x14 next; a node without +8 is skipped): the shape s = node,
// or 0x288D50() filled with 0x288120(s, node) when +0xC is 0; its point table (s->+0 or 0x24A4A8(s->+0) when s->+4 is -1) and count - 1
// (at least 3; 0x24A530 when -1); sets the state hook 0x730FE8 (1 = ctx->+0x68->+0, 9 = its +0x50 low byte, 2 = its nibble 8 when the
// same as nibble 12, else 0; or just 1 = 0 without +0x68), gets the shape's 2-D box (0x288DA8(s, box)) and fills the draw state at
// 0x7063B0 (+0x728 ctx, +0x738 table, +0x73C last point, +0x740 node->+0x10, +0x744 1.0, +0x74C / +0x750 box start, +0x75C / +0x760 1 /
// size, +0x764 count rounded up to even); queues a 0x14-byte packet (0x2488F8, then 0x249038([+0x7F0], packet + 0xC, 0, 0x14)) and goes
// on with the next node; returns node, or 0 when queueing fails
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00308990 {
PS2X_DECOMP(0x308990, SetupDrawChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = reg(ctx, 29), node = arg(ctx, 0), dctx = arg(ctx, 1);
    const uint32_t kState = 0x7063B0u, kStateHook = 0x730FE8u;
    const float one = fbits(0x3F800000u);

    if (node == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(node + 8) != 0)
    {
        // the shape and its point table
        uint32_t shape = node;
        if (g.ld32(node + 0xC) == 0)
        {
            shape = jal(rdram, ctx, runtime, 0x288D50u);
            jal(rdram, ctx, runtime, 0x288120u, {shape, node});
        }
        const uint32_t table = g.ld32(shape + 4) != 0xFFFFFFFFu ? g.ld32(shape)
                                                               : jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(shape)});
        int32_t last = g.ld32(shape + 4) != 0xFFFFFFFFu ? static_cast<int32_t>(g.ld32(shape + 4)) - 1
                                                       : static_cast<int32_t>(jal(rdram, ctx, runtime, 0x24A530u, {g.ld32(shape)})) - 1;
        if (!(2 < last))
            last = 3;
        const uint32_t lastPoint = table + static_cast<uint32_t>(last) * 0x18 - 0x18;

        // the draw state hook
        const uint32_t mode = g.ld32(dctx + 0x68);
        if (mode != 0)
        {
            const uint32_t bits = g.ld32(mode + 0x50);
            const uint32_t nib8 = (bits & 0xF00) >> 8, nib12 = (bits & 0xF000) >> 12;
            const uint32_t fn = g.ld32(kStateHook);
            jal(rdram, ctx, runtime, fn, {1, g.ld32(mode)});
            jal(rdram, ctx, runtime, g.ld32(kStateHook), {9, bits & 0xFF});
            jal(rdram, ctx, runtime, g.ld32(kStateHook), {2, nib8 == nib12 ? nib8 : 0});
        }
        else
            jal(rdram, ctx, runtime, g.ld32(kStateHook), {1, 0});

        // the 2-D box, starting from the first point
        const float px = g.ldf(table + 4), py = g.ldf(table + 8);
        g.stf(sp, px);
        g.stf(sp + 8, px);
        g.stf(sp + 4, py);
        g.stf(sp + 0xC, py);
        ctx->f[1] = px;
        ctx->f[0] = py;
        jal(rdram, ctx, runtime, 0x288DA8u, {shape, sp});
        const float x0 = g.ldf(sp), y0 = g.ldf(sp + 4);
        const float w = sub_s(g.ldf(sp + 8), x0), h = sub_s(g.ldf(sp + 0xC), y0);
        g.stf(kState + 0x74C, x0);
        g.stf(kState + 0x750, y0);
        g.stf(kState + 0x75C, div_s(one, w));
        g.stf(kState + 0x760, div_s(one, h));
        g.st32(kState + 0x728, dctx);
        g.st32(kState + 0x740, g.ld32(node + 0x10));
        g.stf(kState + 0x744, one);
        g.st32(kState + 0x740, g.ld32(node + 0x10));

        // the packet
        const uint32_t packet = jal(rdram, ctx, runtime, 0x2488F8u);
        g.st32(kState + 0x738, table);
        g.st32(kState + 0x73C, lastPoint);
        g.st32(kState + 0x764, static_cast<uint32_t>(last) + (static_cast<uint32_t>(last) & 1));
        g.st16(packet, g.ld16(kState + 0x764));
        g.st32(packet + 8, 0x14);
        g.st32(packet + 4, g.ld32(kState + 0x504));
        if (jal(rdram, ctx, runtime, 0x249038u, {g.ld32(kState + 0x7F0), packet + 0xC, 0, 0x14}) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x308990u, {g.ld32(node + 0x14), dctx});
    ret(ctx, node);
}
} // namespace fn_00308990

// ===== 0x308BE0 SubmitMeshList (was 00308be0_SubmitMeshList.cpp) =====
// 0x308BE0 SubmitMeshList (mesh, context): for each mesh of the list (+0x14, by calling itself): one without data (+0xC 0) gets
// it made (0x288D50, filled by 0x288120); its vertex array and count (+0 / +4, looked up through 0x24A4A8 / 0x24A530
// when +4 is -1); the render states through the device's function (0x730FE8): texture (1) = the context's +0x68
// raster (or none), and with one its address mode (9, flags & 0xFF) and filter (2, the two nibbles of 0xFF00 when
// they agree, else 0); then the batch globals at 0x7063B0 (+0x740 the mesh's +0x10, +0x744 the last vertex's last
// float, +0x728 context, +0x738 the array, +0x768 the strip count ceil((count - 0x28) / 39) above 0, +0x764 count plus
// that) and a 0x14-word packet head (0x2488F8: count, +0x504, 0x14) sent with 0x249038(+0x7E0, head + 0xC, 0); a
// failed send ends with 0, else the result is the mesh
#include "decomp_d.h"
namespace fn_00308be0 {
PS2X_DECOMP(0x308BE0, SubmitMeshList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t meshReg = reg64(ctx, 4);
    const uint32_t mesh = arg(ctx, 0), context = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    if (meshReg == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t data = mesh;
    if (g.ld32(mesh + 0xC) == 0)
    {
        data = jal(rdram, ctx, runtime, 0x288D50u);
        jal(rdram, ctx, runtime, 0x288120u, {data, mesh});
    }
    uint32_t vertices, count = g.ld32(data + 4);
    if (count != 0xFFFFFFFFu)
        vertices = g.ld32(data);
    else
    {
        vertices = jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(data)});
        count = g.ld32(data + 4);
    }
    if (count == 0xFFFFFFFFu)
        count = jal(rdram, ctx, runtime, 0x24A530u, {g.ld32(data)});
    const uint32_t raster = g.ld32(context + 0x68);
    if (raster != 0)
    {
        const uint32_t flags = g.ld32(raster + 0x50);
        uint32_t filter = (flags & 0xF00) >> 8;
        if ((filter ^ ((flags & 0xF000) >> 12)) != 0)
            filter = 0;
        jal(rdram, ctx, runtime, g.ld32(0x730FE8u), {1, g.ld32(raster)});
        jal(rdram, ctx, runtime, g.ld32(0x730FE8u), {9, flags & 0xFF});
        jal(rdram, ctx, runtime, g.ld32(0x730FE8u), {2, filter});
    }
    else
        jal(rdram, ctx, runtime, g.ld32(0x730FE8u), {1, 0});
    const uint32_t batch = 0x7063B0u;
    const float last = g.ldf(count * 0x18 + vertices - 4);
    g.stf(batch + 0x740, g.ldf(mesh + 0x10));
    g.stf(batch + 0x744, last);
    g.st32(batch + 0x728, context);
    const uint32_t head = jal(rdram, ctx, runtime, 0x2488F8u);
    g.st32(batch + 0x738, vertices);
    const int32_t extra = static_cast<int32_t>(count - 0x28);
    if (extra <= 0)
        g.st32(batch + 0x768, 0);
    else
    {
        const int32_t strips = extra / 39;
        g.st32(batch + 0x768, strips + 1);
        if (extra % 39 == 0)
            g.st32(batch + 0x768, strips);
    }
    g.st32(batch + 0x764, count + g.ld32(batch + 0x768));
    g.st16(head, g.ld16(batch + 0x764));
    const uint32_t word = g.ld32(batch + 0x504);
    g.st32(head + 8, 0x14);
    g.st32(head + 4, word);
    setReg(ctx, 8, head); // t0 still holds the head
    if (jal(rdram, ctx, runtime, 0x249038u, {g.ld32(batch + 0x7E0), head + 0xC, 0, batch}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x308BE0u, {g.ld32(mesh + 0x14), context});
    setReg64(ctx, 2, meshReg);
    retVoid(ctx);
}
} // namespace fn_00308be0

// ===== 0x308DD8 modff (was 00308dd8_modff.cpp) =====
// 0x308DD8 modff (x f12, &ip): newlib's modff on the float's bits: *ip = the integer part, returns (f0) the fraction (x - *ip,
// with *ip read back), or a signed 0 when x is whole or too big for a fraction (exponent 23+); |x| < 1: *ip = a
// signed 0 and returns x. v0 is left as the game leaves it (0x80000000, or the inverted mask)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00308dd8 {
PS2X_DECOMP(0x308DD8, modff, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ip = arg(ctx, 0);
    const uint32_t bits = std::bit_cast<uint32_t>(farg(ctx, 0));
    const int32_t exponent = static_cast<int32_t>((bits >> 23) & 0xFFu) - 0x7F;
    const uint32_t sign = bits & 0x80000000u;
    if (exponent >= 23) // no fraction bits
    {
        g.st32(ip, bits);
        ctx->f[0] = std::bit_cast<float>(sign);
        ret(ctx, 0x80000000u);
        return;
    }
    if (exponent < 0) // |x| < 1
    {
        g.st32(ip, sign);
        ctx->f[0] = std::bit_cast<float>(bits);
        ret(ctx, 0x80000000u);
        return;
    }
    const uint32_t fractionMask = 0x007FFFFFu >> exponent;
    if ((bits & fractionMask) == 0) // already whole
    {
        g.st32(ip, bits);
        ctx->f[0] = std::bit_cast<float>(sign);
        ret(ctx, 0x80000000u);
        return;
    }
    g.st32(ip, bits & ~fractionMask);
    ctx->f[0] = sub_s(std::bit_cast<float>(bits), g.ldf(ip));
    ret(ctx, ~fractionMask);
}
} // namespace fn_00308dd8

// ===== 0x308E78 logf (was 00308e78_logf.cpp) =====
// 0x308E78 logf (x): newlib's wrapper w_logf.c: z = __ieee754_logf(x) (0x308FC8); with _LIB_VERSION (0x6ACB58) _IEEE_ (-1),
// x a NaN (0x272CD0) or x above 0 that is the answer; else a struct exception on the stack ("logf" 0x6B0E50, arg1 =
// arg2 = (double) x through 0x1F8150, retval -HUGE (0x6B0E58) for _SVID_ (0) or 0 - HUGE_VAL (0x1F7660, HUGE_VAL at
// 0x6ACB50), type SING (2) for 0 or DOMAIN (1)); _POSIX_ (2) sets errno (0x312268) to ERANGE (0x22) for SING and EDOM
// (0x21) for DOMAIN, otherwise matherr (0x2728C8) answering 0 sets EDOM; a set exc.err goes to errno; the answer is
// (float) retval (0x1F7E60). v0 is left as the game leaves it
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00308e78 {
PS2X_DECOMP(0x308E78, logf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float x = farg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t exc = frame.at(0);
    jal(rdram, ctx, runtime, 0x308FC8u);
    const float z = ctx->f[0];
    const uint32_t version = g.ld32(0x6ACB58u);
    auto answer = [&](uint32_t v0) {
        ctx->f[0] = z;
        ret(ctx, v0);
    };
    if (version == 0xFFFFFFFFu)
    {
        answer(0xFFFFFFFFu);
        return;
    }
    ctx->f[12] = x;
    const uint32_t nan = jal(rdram, ctx, runtime, 0x272CD0u);
    if (nan != 0)
    {
        answer(nan);
        return;
    }
    if (setCC(ctx, lt_s(0.0f, x)))
    {
        answer(0x6B0000u); // lui v0 in a delay slot
        return;
    }
    g.st32(exc + 0x20, 0);
    g.st32(exc + 4, 0x6B0E50u);
    ctx->f[12] = x;
    jal(rdram, ctx, runtime, 0x1F8150u); // (double) x, in v0
    const uint64_t xd = reg64(ctx, 2);
    g.st64(exc + 8, xd);
    g.st64(exc + 0x10, xd);
    if (version == 0)
        g.st64(exc + 0x18, g.ld64(0x6B0E58u));
    else
    {
        setReg64(ctx, 4, 0);
        setReg64(ctx, 5, g.ld64(0x6ACB50u));
        jal(rdram, ctx, runtime, 0x1F7660u);
        g.st64(exc + 0x18, reg64(ctx, 2));
    }
    auto setErrno = [&](uint32_t e) { g.st32(jal(rdram, ctx, runtime, 0x312268u), e); };
    bool viaMatherr;
    if (setCC(ctx, eq_s(x, 0.0f)))
    {
        g.st32(exc, 2);
        viaMatherr = g.ld32(0x6ACB58u) != 2;
        if (!viaMatherr)
            setErrno(0x22);
    }
    else
    {
        g.st32(exc, 1);
        viaMatherr = g.ld32(0x6ACB58u) != 2;
        setReg(ctx, 4, 2); // left in a0 by the _POSIX_ compare
        if (!viaMatherr)
            setErrno(0x21);
    }
    if (viaMatherr && jal(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
        setErrno(0x21);
    if (const uint32_t err = g.ld32(exc + 0x20); err != 0)
        g.st32(jal(rdram, ctx, runtime, 0x312268u), g.ld32(exc + 0x20));
    setReg64(ctx, 4, g.ld64(exc + 0x18));
    jal(rdram, ctx, runtime, 0x1F7E60u);
    retVoid(ctx);
}
} // namespace fn_00308e78

// ===== 0x308FC8 logf (was 00308fc8_logf.cpp) =====
// 0x308FC8 logf (x in f12): fdlibm's __ieee754_logf (natural log, float): 0 gives the constant at 0x6B0E9C (-inf), negative
// gives (x - x) / 0, inf / NaN give x + x; else k + log of the mantissa near 1 by fdlibm's series (ln2_hi / ln2_lo split); the game
// leaves 0x6B0000, 1 or 0x35C288 - mantissa in v0 by the path taken
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00308fc8 {
PS2X_DECOMP(0x308FC8, logf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t ix = std::bit_cast<uint32_t>(ctx->f[12]);
    float x = ctx->f[12];
    int32_t k = 0;
    const float zero = fbits(0), one = fbits(0x3F800000u), half = fbits(0x3F000000u), two = fbits(0x40000000u);
    const float ln2_hi = fbits(0x3F317180u), ln2_lo = fbits(0x3717F7D1u), two25 = fbits(0x4C000000u);
    const float Lg1 = fbits(0x3F2AAAABu), Lg2 = fbits(0x3ECCCCCDu), Lg3 = fbits(0x3E924925u), Lg4 = fbits(0x3E638E29u);
    const float Lg5 = fbits(0x3E3A3325u), Lg6 = fbits(0x3E1CD04Fu), Lg7 = fbits(0x3E178897u);
    const auto done = [&](float r, uint32_t v0) {
        ctx->f[0] = r;
        ret(ctx, v0);
    };

    if (static_cast<int32_t>(ix) < 0x00800000)
    {
        if ((ix & 0x7FFFFFFFu) == 0)
            return done(g.ldf(0x6B0E9Cu), 0x6B0000u); // log(+-0) = -inf
        if (static_cast<int32_t>(ix) < 0)
            return done(div_s(sub_s(x, x), zero), 0x6B0000u); // log(-#) = NaN
        // subnormal: scale up
        k = -25;
        x = mul_s(x, two25);
        ix = std::bit_cast<uint32_t>(x);
    }
    if (static_cast<int32_t>(ix) > 0x7F7FFFFF)
        return done(add_s(x, x), 1);

    k += (static_cast<int32_t>(ix) >> 23) - 127;
    ix &= 0x007FFFFF;
    const uint32_t i = (ix + 0x4AFB20u) & 0x800000u;
    x = fbits(ix | (i ^ 0x3F800000u)); // normalize x or x / 2
    k += static_cast<int32_t>(i) >> 23;
    const float f = sub_s(x, one);
    const float dk = cvtsw(k);

    if (((ix + 15) & 0x007FFFFF) < 16)
    {
        // -2**-9 <= f < 2**-9
        if (eq_s(f, zero))
            return done(k == 0 ? zero : add_s(mul_s(dk, ln2_hi), mul_s(dk, ln2_lo)), 1);
        const float R = mul_s(mul_s(f, f), sub_s(half, mul_s(f, fbits(0x3EAAAAABu))));
        if (k == 0)
            return done(sub_s(f, R), 1);
        return done(sub_s(mul_s(dk, ln2_hi), sub_s(sub_s(R, mul_s(dk, ln2_lo)), f)), 1);
    }

    const float s = div_s(f, add_s(f, two));
    const int32_t lo = static_cast<int32_t>(ix - 0x30A3D0u), j = static_cast<int32_t>(0x35C288u - ix);
    const float z = mul_s(s, s), w = mul_s(z, z);
    const float t1 = mul_s(w, add_s(mul_s(w, add_s(mul_s(w, Lg6), Lg4)), Lg2));
    const float t2 = mul_s(z, add_s(mul_s(w, add_s(mul_s(w, add_s(mul_s(w, Lg7), Lg5)), Lg3)), Lg1));
    const float R = add_s(t2, t1);
    if ((lo | j) > 0)
    {
        const float hfsq = mul_s(mul_s(f, half), f);
        if (k == 0)
            return done(sub_s(f, sub_s(hfsq, mul_s(s, add_s(hfsq, R)))), static_cast<uint32_t>(j));
        return done(sub_s(mul_s(dk, ln2_hi), sub_s(sub_s(hfsq, add_s(mul_s(s, add_s(hfsq, R)), mul_s(dk, ln2_lo))), f)),
                    static_cast<uint32_t>(j));
    }
    if (k == 0)
        return done(sub_s(f, mul_s(s, sub_s(f, R))), static_cast<uint32_t>(j));
    return done(sub_s(mul_s(dk, ln2_hi), sub_s(sub_s(mul_s(s, sub_s(f, R)), mul_s(dk, ln2_lo)), f)), static_cast<uint32_t>(j));
}
} // namespace fn_00308fc8

// ===== 0x3092F8 NextTreeLeaf (was 003092f8_NextTreeLeaf.cpp) =====
// 0x3092F8 NextTreeLeaf (query, start, count, mask): the next leaf of a box query down a binary tree (query +0 the tree, its
// +0x20 the nodes: 16 bytes, two 8-byte child records each: +1 a leaf's count or 0xFF for an inner record, +2 the
// first item or the child node's index; a node's +0 low bits pick the axis, +4 / +0xC its two children's limits); the
// query's stack of (record, axis mask) pairs ends at +0x144 and is popped first. An inner record with mask 0 answers
// the whole subtree as one range (first leaf's start, last leaf's start + count - first start, mask 0); with a mask
// the box (query +4 / +0x10 / +0x1C / +0x28 by axis) picks one child or both (the second pushed, each clearing its own
// mask bits as the box covers that side). A leaf record answers its start, count and the entry's mask
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_003092f8 {
PS2X_DECOMP(0x3092F8, NextTreeLeaf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t query = arg(ctx, 0), startOut = arg(ctx, 1), countOut = arg(ctx, 2), maskOut = arg(ctx, 3);
    auto isInner = [&](uint32_t record) { return g.ld8(record + 1) == 0xFF; };
    auto child = [&](uint32_t base, uint32_t record) { return base + g.ld16(record + 2) * 16; };
    // pop
    uint32_t entry = g.ld32(query + 0x144) - 8;
    uint32_t record = g.ld32(entry);
    g.st32(query + 0x144, entry);
    while (isInner(record))
    {
        const uint32_t top = g.ld32(query + 0x144);
        const uint32_t tree = g.ld32(query);
        if (g.ld32(top + 4) == 0)
        {
            // the whole subtree: its first and last leaves
            const uint32_t base = g.ld32(tree + 0x20);
            const uint32_t node = child(base, record);
            uint32_t first = node;
            while (isInner(first))
                first = child(base, first);
            uint32_t last = node + 8;
            const uint32_t firstStart = g.ld16(first + 2);
            while (isInner(last))
                last = child(g.ld32(tree + 0x20), last) + 8;
            g.st16(startOut, firstStart);
            const uint32_t n = g.ld16(last + 2) + g.ld8(last + 1) - g.ld16(first + 2);
            g.st16(countOut, n);
            g.st32(maskOut, 0);
            ret(ctx, n);
            return;
        }
        const uint32_t node = child(g.ld32(tree + 0x20), record);
        const uint32_t axis = g.ld8(node) & 0xC; // axis * 4
        const uint32_t box = axis + query;
        const float lowLimit = g.ldf(node + 0xC);
        ctx->f[0] = g.ldf(box + 4); // f0 keeps the last box limit loaded
        if (setCC(ctx, lt_s(ctx->f[0], lowLimit)))
            g.st32(top, node); // only the first child
        else
        {
            const float highLimit = g.ldf(node + 4);
            g.st32(top, node + 8); // the second child ...
            ctx->f[0] = g.ldf(box + 0x10);
            if (setCC(ctx, le_s(ctx->f[0], highLimit)))
            {
                // ... and the first, pushed above it
                const float boxHigh = ctx->f[0] = g.ldf(box + 0x1C);
                const uint32_t pushed = top + 8;
                const uint32_t mask = g.ld32(pushed - 4);
                g.st32(top + 8, node);
                g.st32(query + 0x144, pushed);
                g.st32(pushed + 4, mask);
                if (setCC(ctx, le_s(highLimit, boxHigh)))
                    g.st32(pushed + 4, mask & ~(2u << (axis >> 1)));
                const float low = g.ldf(node + 0xC);
                ctx->f[0] = g.ldf(box + 0x28);
                if (setCC(ctx, le_s(ctx->f[0], low)))
                {
                    const uint32_t p = g.ld32(query + 0x144);
                    g.st32(p - 4, g.ld32(p - 4) & ~(1u << (axis >> 1)));
                }
            }
        }
        entry = g.ld32(query + 0x144);
        record = g.ld32(entry);
    }
    const uint32_t start = g.ld16(record + 2);
    const uint32_t mask = g.ld32(entry + 4);
    g.st16(startOut, start);
    g.st32(maskOut, mask);
    g.st16(countOut, g.ld8(record + 1));
    ret(ctx, start);
}
} // namespace fn_003092f8

// ===== 0x3094E0 BeginBoxPair (was 003094e0_BeginBoxPair.cpp) =====
// 0x3094E0 BeginBoxPair (pair, a, boxB, boxC): when a's box (min +4, max +0x10) and boxB (min +0, max +0xC) touch on all three axes (edges
// included): pair+0 = a, +0x35 = a's +0x1C byte when its +0x1E half is 0 (else 0xFF), +0x36 = 0, boxB and boxC copied to +4
// and +0x1C, +0x3C = pair+0x34, +0x40 = bits for each side of a outside boxC (1/4/0x10 max x/y/z, 2/8/0x20 min), and
// +0x144 = pair+0x44 (returned); else +0x144 = pair+0x3C (returned)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_003094e0 {
PS2X_DECOMP(0x3094E0, BeginBoxPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3);
    // each test loads boxB's value into f0, which the game leaves there
    static const uint32_t aOff[6] = {0x10, 0x14, 0x18, 4, 8, 0xC}, bOff[6] = {0, 4, 8, 0xC, 0x10, 0x14};
    bool touch = true;
    for (int i = 0; i < 6 && touch; i++)
    {
        const float av = g.ldf(a + aOff[i]);
        ctx->f[0] = g.ldf(b + bOff[i]);
        touch = i < 3 ? le_s(av, ctx->f[0]) : le_s(ctx->f[0], av);
    }
    if (!touch)
    {
        g.st32(pair + 0x144, pair + 0x3C);
        ret(ctx, pair + 0x3C);
        return;
    }
    g.st16(pair + 0x36, 0);
    g.st8(pair + 0x35, 0xFF);
    g.st32(pair, a);
    if (g.ld16(a + 0x1E) == 0)
        g.st8(pair + 0x35, g.ld8(a + 0x1C));
    {
        const uint64_t b0 = g.ldu64(b), b1 = g.ldu64(b + 8), b2 = g.ldu64(b + 0x10);
        g.stu64(pair + 4, b0);
        g.stu64(pair + 0xC, b1);
        g.stu64(pair + 0x14, b2);
        const uint64_t c0 = g.ldu64(c), c1 = g.ldu64(c + 8), c2 = g.ldu64(c + 0x10);
        g.stu64(pair + 0x1C, c0);
        g.stu64(pair + 0x24, c1);
        g.stu64(pair + 0x2C, c2);
    }
    g.st32(pair + 0x3C, pair + 0x34);
    uint32_t bits = lt_s(g.ldf(a + 0x10), g.ldf(c + 0xC)) ? 1 : 0;
    if (lt_s(g.ldf(a + 0x14), g.ldf(c + 0x10)))
        bits |= 4;
    if (lt_s(g.ldf(a + 0x18), g.ldf(c + 0x14)))
        bits |= 0x10;
    if (lt_s(g.ldf(c), g.ldf(a + 4)))
        bits |= 2;
    if (lt_s(g.ldf(c + 4), g.ldf(a + 8)))
        bits |= 8;
    ctx->f[0] = g.ldf(c + 8);
    if (lt_s(ctx->f[0], g.ldf(a + 0xC)))
        bits |= 0x20;
    g.st32(pair + 0x40, bits);
    g.st32(pair + 0x144, pair + 0x44);
    ret(ctx, pair + 0x44);
}
} // namespace fn_003094e0

// ===== 0x3096C8 New309770 (was 003096c8_New309770.cpp) =====
// 0x3096C8 New309770 (a, b, c, d): p = 0x2AD560(a, b, c, d) (an allocation), then 0x309770(p, a, b, c, d); returns p
#include "decomp_d.h"
namespace fn_003096c8 {
PS2X_DECOMP(0x3096C8, New309770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7);
    jal(rdram, ctx, runtime, 0x2AD560u);
    const uint64_t p = reg64(ctx, 2);
    setReg64(ctx, 4, p);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    jal(rdram, ctx, runtime, 0x309770u);
    setReg64(ctx, 2, p);
    retVoid(ctx);
}
} // namespace fn_003096c8

// ===== 0x309738 SetUpAndRegister (was 00309738_SetUpAndRegister.cpp) =====
// 0x309738 SetUpAndRegister (obj): 0x309820(obj), then 0x2AD5A0(obj->+0, obj); returns 1
#include "decomp_d.h"
namespace fn_00309738 {
PS2X_DECOMP(0x309738, SetUpAndRegister, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x309820u, {obj});
    jal(rdram, ctx, runtime, 0x2AD5A0u, {g.ld32(obj), obj});
    ret(ctx, 1);
}
} // namespace fn_00309738

// ===== 0x309770 InitSoundVoice (was 00309770_InitSoundVoice.cpp) =====
// 0x309770 InitSoundVoice(obj, value, p, q, r): fills a voice: +0 = id, +4 = 0xFFFF, +0x4C = the counter p (+1),
// +0x50/+0x54 and +0x58/+0x5C from two 6-byte items, the float +0x6C = 1.0, the rest 0.
#include "ps2x_decomp.h"
namespace fn_00309770 {
PS2X_DECOMP(0x309770, InitSoundVoice, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), p = arg(ctx, 2), q = arg(ctx, 3), r = arg(ctx, 4);
    g.st32(obj, value);
    g.st16(obj + 4, 0xFFFFu);
    const uint32_t t1 = g.ld16(r + 4);
    const uint32_t t2 = g.ld32(p) + 1;
    g.st32(obj + 0x4C, p);
    g.st32(p, t2);
    g.st16(obj + 0x54, static_cast<uint16_t>(t1));
    const uint32_t t3 = g.ld32(r);
    g.st32(obj + 0x50, t3);
    const uint32_t t4 = g.ld16(q + 4);
    g.st16(obj + 0x5C, static_cast<uint16_t>(t4));
    const uint32_t t5 = g.ld32(q);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x58, t5);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x70, 0);
    g.st32(obj + 0x74, 0);
    g.st32(obj + 0x78, 0);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x64, 0);
    g.stf(obj + 0x6C, 1.0f);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x7C, 0);
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0x84, 0);
    g.st32(obj + 0x8C, 0);
    g.st32(obj + 0x90, 0);
    g.st32(obj + 0x94, 0);
    ctx->f[0] = 1.0f;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00309770

// ===== 0x309820 CallField4C3099D0Return1 (was 00309820_CallField4C3099D0Return1.cpp) =====
// 0x309820 CallField4C3099D0Return1 (obj, ...): calls 0x3099D0(obj->+0x4C, the rest unchanged); returns 1
#include "decomp_d.h"
namespace fn_00309820 {
PS2X_DECOMP(0x309820, CallField4C3099D0Return1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x3099D0u, {g.ld32(arg(ctx, 0) + 0x4C)});
    ret(ctx, 1);
}
} // namespace fn_00309820

// ===== 0x309880 InitTransformState (was 00309880_InitTransformState.cpp) =====
// 0x309880 InitTransformState (st): resets the state block: +0 = 1, a 3x4 identity-like layout at +4 .. +0x38 (+0x10, +0x2C = 1), +0x3C = 0x38,
// +0x44 = +0x58 = 1; six values 0x26C3A0(f12 = gp-0x7CC8) at +0x48 .. +0x64; +0x68 .. +0xB0 filled with gp-0x7CC4 and the
// value at 0x6B3DD0 in (x, x, y) triples; +0x40, +0x54, +0x8C = 0; returns st
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00309880 {
PS2X_DECOMP(0x309880, InitTransformState, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t st = arg(ctx, 0), gp = reg(ctx, 28);
    const uint64_t st64 = reg64(ctx, 4);
    const float one = fbits(0x3F800000u);
    g.st32(st, 1);
    for (uint32_t o : {0x14u, 0x18u, 0x1Cu, 0x30u, 0x34u, 0x38u, 4u})
        g.st32(st + o, 0);
    g.st32(st + 8, 0);
    g.st32(st + 0xC, 0);
    g.stf(st + 0x10, one);
    g.st32(st + 0x20, 0);
    g.st32(st + 0x24, 0);
    g.st32(st + 0x28, 0);
    g.stf(st + 0x2C, one);
    const float angle = g.ldf(gp - 0x7CC8);
    g.stf(st + 0x44, one);
    g.st32(st + 0x40, 0);
    g.st32(st + 0x3C, 0x38);
    auto value = [&] {
        ctx->f[12] = angle;
        jal(rdram, ctx, runtime, 0x26C3A0u);
        return ctx->f[0];
    };
    const float v1 = value();
    const float x = g.ldf(gp - 0x7CC4);
    g.stf(st + 0x48, v1);
    const float v2 = value();
    g.stf(st + 0x4C, v2);
    const float v3 = value();
    g.stf(st + 0x58, one);
    const float y = g.ldf(0x6B3DD0u);
    g.stf(st + 0x68, x);
    g.stf(st + 0x6C, x);
    g.stf(st + 0x70, y);
    g.st32(st + 0x54, 0);
    g.stf(st + 0x50, v3);
    const float v4 = value();
    g.stf(st + 0x74, x);
    g.stf(st + 0x78, x);
    g.stf(st + 0x7C, y);
    g.stf(st + 0x5C, v4);
    const float v5 = value();
    g.stf(st + 0x60, v5);
    const float v6 = value();
    g.stf(st + 0xAC, x);
    g.stf(st + 0xB0, y);
    for (uint32_t o : {0x80u, 0x90u, 0x9Cu}) // (x, x, y) triples; 0x8C is cleared below
    {
        g.stf(st + o, x);
        g.stf(st + o + 4, x);
        g.stf(st + o + 8, y);
    }
    g.stf(st + 0xA8, x);
    g.stf(st + 0x64, v6);
    g.st32(st + 0x8C, 0);
    setReg64(ctx, 2, st64);
    retVoid(ctx);
}
} // namespace fn_00309880

// ===== 0x3099D0 DestroyUnlessOwned309A18 (was 003099d0_DestroyUnlessOwned309A18.cpp) =====
// 0x3099D0 DestroyUnlessOwned309A18 (obj): calls 0x309A18(obj), then frees obj through the free hook (0x7310D4) unless obj->+0x0 is
// still set (its other argument registers as the first call left them); returns 1
#include "decomp_d.h"
namespace fn_003099d0 {
PS2X_DECOMP(0x3099D0, DestroyUnlessOwned309A18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x309A18u, {obj});
    if (g.ld32(obj + 0x0) == 0)
        jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
} // namespace fn_003099d0

// ===== 0x309A18 DecrementCount (was 00309a18_DecrementCount.cpp) =====
// 0x309A18 DecrementCount (count): *count -= 1; returns 1
#include "decomp_d.h"
namespace fn_00309a18 {
PS2X_DECOMP(0x309A18, DecrementCount, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0);
    g.st32(count, g.ld32(count) - 1);
    ret(ctx, 1);
}
} // namespace fn_00309a18

// ===== 0x309AA8 WriteSphereChunk (was 00309aa8_WriteSphereChunk.cpp) =====
// 0x309AA8 WriteSphereChunk (v, out): writes tag 9, then a size-6 part with the three floats at v and a size-7 part with the four floats at v+0xC
// (with 0x249D70) to the stream out->+0 (each part skipped while there is no stream), moving out->+4 on by 0x10, 0x14 and 4;
// returns 1, or 0 when a write fails
#include "decomp_d.h"
namespace fn_00309aa8 {
PS2X_DECOMP(0x309AA8, WriteSphereChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), v = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp + 0x20, 9);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x20, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(sp + 0x24, 6);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x24, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    {
        const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
        const uint32_t stream = g.ld32(out);
        g.stf(sp, x);
        g.stf(sp + 4, y);
        g.stf(sp + 8, z);
        ctx->f[0] = x;
        if (stream != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {stream, sp, 0xC});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        }
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 0x10);
    g.st32(sp + 0x28, 7);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x28, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    {
        const uint32_t q = v + 0xC;
        g.stf(sp + 0x10, g.ldf(q));
        const uint32_t stream = g.ld32(out);
        g.stf(sp + 0x14, g.ldf(q + 4));
        g.stf(sp + 0x18, g.ldf(q + 8));
        ctx->f[0] = g.ldf(q + 0xC);
        g.stf(sp + 0x1C, ctx->f[0]);
        if (stream != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {stream, sp + 0x10, 0x10});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        }
    }
    if (out != 0)
    {
        g.st32(out + 4, g.ld32(out + 4) + 0x14);
        g.st32(out + 4, g.ld32(out + 4) + 4);
    }
    ret(ctx, 1);
}
} // namespace fn_00309aa8

// ===== 0x309C18 ReadSphereChunk (was 00309c18_ReadSphereChunk.cpp) =====
// 0x309C18 ReadSphereChunk (v, in): reads tag 9, then a size-6 part (three floats to v) and a size-7 part (four floats to v+0xC) from the stream
// in->+0 (tag and sizes whole words), moving in->+4 on by 0x10, 0x14 and 4; returns 1, or 0 when a read fails or a word is
// wrong
#include "decomp_d.h"
namespace fn_00309c18 {
PS2X_DECOMP(0x309C18, ReadSphereChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), v = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x20, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x20) != 9)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x24, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x24) != 6)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp, 0xC});
    ctx->f[0] = g.ldf(sp);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    {
        const float y = g.ldf(sp + 4), z = g.ldf(sp + 8);
        g.stf(v, ctx->f[0]);
        g.stf(v + 4, y);
        g.stf(v + 8, z);
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 0x10);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x28, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x28) != 7)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp + 0x10, 0x10});
    ctx->f[0] = g.ldf(sp + 0x10);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    {
        const uint32_t q = v + 0xC;
        const float b = g.ldf(sp + 0x14);
        g.stf(q, ctx->f[0]);
        g.stf(q + 4, b);
        ctx->f[0] = g.ldf(sp + 0x18);
        g.stf(q + 8, ctx->f[0]);
        g.stf(q + 0xC, g.ldf(sp + 0x1C));
    }
    if (in != 0)
    {
        g.st32(in + 4, g.ld32(in + 4) + 0x14);
        g.st32(in + 4, g.ld32(in + 4) + 4);
    }
    ret(ctx, 1);
}
} // namespace fn_00309c18

// ===== 0x309DA8 StreamWriteShape (was 00309da8_StreamWriteShape.cpp) =====
// 0x309DA8 StreamWriteShape (shape, stream): writes a shape to a buffered stream (stream +0 the sink, +4 the running size): the
// word 0xB, then by the shape's kind (the halfword at shape +0x5C, through the jump table at 0x6B0EC0; 11 and up as 4)
// a chunk type and the value 3 written in the order value, type (each through 0x249E08(sink, &word, 4) while there is a
// sink; the size grows by 8), then the kind's writer (shape, stream); each success adds 4 to the size; returns 1, or 0
// when a write fails
#include "decomp_d.h"
namespace fn_00309da8 {
PS2X_DECOMP(0x309DA8, StreamWriteShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shape = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t words = frame.at(0);
    g.st32(words, 0xB);
    if (const uint32_t sink = g.ld32(stream); sink != 0 && jal(rdram, ctx, runtime, 0x249E08u, {sink, words, 4}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    struct Kind
    {
        uint32_t type, slot, writer;
    };
    static const Kind kinds[11] = {
        {0xC, 0x8, 0x30D398u},  {0xD, 0xC, 0x30D3F8u},  {0xE, 0x10, 0x30D458u}, {0xF, 0x14, 0x30D4B8u},
        {0x1F, 0x30, 0x30D888u}, {0x10, 0x18, 0x30D598u}, {0x11, 0x1C, 0x30A720u}, {0x12, 0x20, 0x30D690u},
        {0x13, 0x24, 0x30D718u}, {0x1E, 0x28, 0x30D7A0u}, {0x1D, 0x2C, 0x30B1F0u}};
    const uint32_t index = g.ld16(g.ld32(shape + 0x5C));
    const Kind &kind = kinds[index < 11 ? index : 4];
    g.st32(words + 4, kind.type);
    g.st32(words + kind.slot, 3);
    // the two words: 0 when a write fails while the sink is still there
    bool ok = true;
    if (g.ld32(stream) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(stream), words + kind.slot, 4}) == 0)
            ok = false;
        else if (g.ld32(stream) != 0 && jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(stream), words + 4, 4}) == 0 &&
                 g.ld32(stream) != 0)
            ok = false;
    }
    if (ok && stream != 0)
        g.st32(stream + 4, g.ld32(stream + 4) + 8);
    if (!ok || jal(rdram, ctx, runtime, kind.writer, {shape, stream}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (stream != 0)
        g.st32(stream + 4, g.ld32(stream + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_00309da8

// ===== 0x30A428 ReadTypedChunk (was 0030a428_ReadTypedChunk.cpp) =====
// 0x30A428 ReadTypedChunk (obj, in): reads tag 0xB, size 3 (whole words, else 0) and a type from the stream in->+0, moves in->+4 on by 8, and
// hands the rest to the reader for the type (the game's table at 0x6B0EF0: 0xC 0x30D998, 0xD 0x30DA20, 0xE ReadEmptyChunkTag,
// 0xF ReadFloatChunk, 0x10 ReadVectorChunk, 0x11 ReadTwoFloatChunk, 0x12 0x30DC38, 0x13 0x30DCD0, 0x1D 0x30B488, 0x1E
// 0x30DD70, 0x1F ReadObjectChunk; others give 0); when it succeeds moves in->+4 on by 4 more and returns 1
#include "decomp_d.h"
namespace fn_0030a428 {
PS2X_DECOMP(0x30A428, ReadTypedChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp) != 0xB)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp | 8, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 8) != 3)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 4, 4});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);
    uint32_t reader = 0;
    switch (g.ld32(sp + 4))
    {
    case 0xC: reader = 0x30D998u; break;
    case 0xD: reader = 0x30DA20u; break;
    case 0xE: reader = 0x30DAA8u; break;
    case 0xF: reader = 0x30DB38u; break;
    case 0x10: reader = 0x30A620u; break;
    case 0x11: reader = 0x30A878u; break;
    case 0x12: reader = 0x30DC38u; break;
    case 0x13: reader = 0x30DCD0u; break;
    case 0x1D: reader = 0x30B488u; break;
    case 0x1E: reader = 0x30DD70u; break;
    case 0x1F: reader = 0x30B820u; break;
    default: break;
    }
    if (reader == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, reader, {obj, in});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030a428

// ===== 0x30A620 ReadVectorChunk (was 0030a620_ReadVectorChunk.cpp) =====
// 0x30A620 ReadVectorChunk (obj, in): reads tag 0x10 and size 6 (each a whole word, else 0) and three floats (0x249EA8) from the stream
// in->+0, moves in->+4 on by 0x10, hands the floats to 0x2A81F8(obj, &v) and moves in->+4 on by 4 more; returns 1, or 0
// when a read fails or a word is wrong
#include "decomp_d.h"
namespace fn_0030a620 {
PS2X_DECOMP(0x30A620, ReadVectorChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x20, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x20) != 0x10)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x24, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x24) != 6)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp + 0x10, 0xC});
    ctx->f[0] = g.ldf(sp + 0x10);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.stf(sp, ctx->f[0]);
    g.stf(sp + 4, g.ldf(sp + 0x14));
    g.stf(sp + 8, g.ldf(sp + 0x18));
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 0x10);
    jal(rdram, ctx, runtime, 0x2A81F8u, {obj, sp});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030a620

// ===== 0x30A720 WriteTwoFloatChunk (was 0030a720_WriteTwoFloatChunk.cpp) =====
// 0x30A720 WriteTwoFloatChunk (obj, out): writes tag 0x11, then two size-5 parts with obj's 0x310FE0 and 0x310FE8 floats (with 0x249D70) to the
// stream out->+0 (each part skipped while there is no stream), moving out->+4 on by 8, 8 and 4; returns 1, or 0 when a write
// fails
#include "decomp_d.h"
namespace fn_0030a720 {
PS2X_DECOMP(0x30A720, WriteTwoFloatChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp, 0x11);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x310FE0u, {obj});
    g.stf(sp + 4, ctx->f[0]);
    jal(rdram, ctx, runtime, 0x310FE8u, {obj});
    g.stf(sp + 0xC, ctx->f[0]);
    // two parts: size 5 (at sp+8, then sp+0x10) and the float (sp+4, then sp+0xC)
    const uint32_t sizeAt[2] = {sp | 8, sp + 0x10}, valueAt[2] = {sp + 4, sp + 0xC};
    for (int part = 0; part < 2; part++)
    {
        g.st32(sizeAt[part], 5);
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sizeAt[part], 4});
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
            if (g.ld32(out) != 0)
            {
                jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), valueAt[part], 4});
                if (reg64(ctx, 2) == 0)
                {
                    ret(ctx, 0);
                    return;
                }
            }
        }
        if (out != 0)
            g.st32(out + 4, g.ld32(out + 4) + 8);
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030a720

// ===== 0x30A878 ReadTwoFloatChunk (was 0030a878_ReadTwoFloatChunk.cpp) =====
// 0x30A878 ReadTwoFloatChunk (obj, in): reads tag 0x11 and two parts of size 5 and one float each from the stream in->+0 (moving in->+4 on by 8 per
// part; tag and sizes must be whole words), then hands the floats to 0x310F90(obj; f12, f13) and moves in->+4 on by 4;
// returns 1, or 0 when a read fails or a word is wrong
#include "decomp_d.h"
namespace fn_0030a878 {
PS2X_DECOMP(0x30A878, ReadTwoFloatChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp) != 0x11)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sizeAt[2] = {sp | 8, sp + 0x10}, valueAt[2] = {sp + 4, sp + 0xC};
    for (int part = 0; part < 2; part++)
    {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sizeAt[part], 4});
        bool ok = reg64(ctx, 2) != 0 && g.ld32(sizeAt[part]) == 5;
        if (ok)
        {
            jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), valueAt[part], 4});
            ok = reg64(ctx, 2) != 0;
        }
        if (!ok)
        {
            if (part == 1)
                ctx->f[12] = g.ldf(sp + 4);
            ret(ctx, 0);
            return;
        }
        if (in != 0)
            g.st32(in + 4, g.ld32(in + 4) + 8);
    }
    ctx->f[12] = g.ldf(sp + 4);
    ctx->f[13] = g.ldf(sp + 0xC);
    jal(rdram, ctx, runtime, 0x310F90u, {obj});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030a878

// ===== 0x30A9E8 WriteType14Mesh (was 0030a9e8_WriteType14Mesh.cpp) =====
// 0x30A9E8 WriteType14Mesh (mesh, stream): the writer of ReadType14Mesh (0x30ABD8): with a file (stream +0) a type 0x14 header word
// (0x249E08(file, buf, 4); 0 when it fails), then the counts a = +0x1C, b = +0x20, c = +0x1E (16-bit, 0x249E30), a * 12
// bytes of reals from +4 and c * 12 from +0xC (0x249D70), b * 12, b * 2, (b + 1) * 2, (b + 1) * 2 bytes of 16-bit values from
// +0x14, +0x18, +0x10, +8; a write that fails gives 0, a missing file skips the rest; stream +4 then grows by the size
// and 1 is returned
#include "decomp_d.h"
namespace fn_0030a9e8 {
PS2X_DECOMP(0x30A9E8, WriteType14Mesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t mesh = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto file = [&]() { return g.ld32(streamAt); };
    auto half = [&](uint32_t at) { return static_cast<uint32_t>(g.ld16(frame.at(at))); };
    auto put = [&](uint32_t fn, uint32_t from, uint32_t bytes) {
        jal(rdram, ctx, runtime, fn, {file(), from, bytes});
        return reg64(ctx, 2) != 0;
    };
    g.st32(frame.at(8), 0x14);
    if (file() != 0 && !put(0x249E08u, frame.at(8), 4))
    {
        ret(ctx, 0);
        return;
    }
    const uint16_t a = g.ld16(mesh + 0x1C), b = g.ld16(mesh + 0x20), c = g.ld16(mesh + 0x1E);
    g.st16(frame.at(0), a);
    g.st16(frame.at(2), b);
    g.st16(frame.at(4), c);
    bool failed = false;
    do
    {
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, frame.at(0), 2))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, frame.at(2), 2))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, frame.at(4), 2))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249D70u, g.ld32(mesh + 4), half(0) * 12))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249D70u, g.ld32(mesh + 0xC), half(4) * 12))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, g.ld32(mesh + 0x14), half(2) * 12))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, g.ld32(mesh + 0x18), half(2) * 2))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, g.ld32(mesh + 0x10), (half(2) + 1) * 2))) break;
        if (file() == 0) break;
        failed = !put(0x249E30u, g.ld32(mesh + 8), (half(2) + 1) * 2);
    } while (false);
    if (failed)
    {
        ret(ctx, 0);
        return;
    }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4 + (half(0) + half(4)) * 12 + half(2) * 12 + 6 + half(2) * 6 + 4);
    ret(ctx, 1);
}
} // namespace fn_0030a9e8

// ===== 0x30ABD8 ReadType14Mesh (was 0030abd8_ReadType14Mesh.cpp) =====
// 0x30ABD8 ReadType14Mesh (out, stream): a type 0x14 header word (0x249EF8(stream->file, buf, 4)) and three 16-bit counts a, b, c (0x249E58(file,
// to, 2)); the object 0x30FB28(a, b, c) (0 when that fails) then gets a * 12 bytes of reals at its +4 list, c * 12 at +0xC
// (0x249EA8), b * 12 bytes of 16-bit values at +0x14, b * 2 at +0x18, (b + 1) * 2 at +0x10 and +8 (0x249E58); 0 when a
// read fails; else 0x30FC68(object), *out = object, stream +4 grows by everything read plus 4, and 1
#include "decomp_d.h"
namespace fn_0030abd8 {
PS2X_DECOMP(0x30ABD8, ReadType14Mesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t outAt = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto read = [&](uint32_t fn, uint32_t to, uint32_t bytes) {
        jal(rdram, ctx, runtime, fn, {g.ld32(streamAt), to, bytes});
        return reg64(ctx, 2) != 0;
    };
    if (!read(0x249EF8u, frame.at(8), 4))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t tag = g.ld32(frame.at(8));
    if ((tag & 0xFFFF) != 0x14 || (tag >> 16) != 0 || !read(0x249E58u, frame.at(0), 2) || !read(0x249E58u, frame.at(2), 2) ||
        !read(0x249E58u, frame.at(4), 2))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = jal(rdram, ctx, runtime, 0x30FB28u, {g.ld16(frame.at(0)), g.ld16(frame.at(2)), g.ld16(frame.at(4))});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld16(frame.at(0)), b = g.ld16(frame.at(2)), c = g.ld16(frame.at(4));
    if (!read(0x249EA8u, g.ld32(obj + 4), a * 12) || !read(0x249EA8u, g.ld32(obj + 0xC), c * 12) ||
        !read(0x249E58u, g.ld32(obj + 0x14), b * 12) || !read(0x249E58u, g.ld32(obj + 0x18), b * 2) ||
        !read(0x249E58u, g.ld32(obj + 0x10), (b + 1) * 2) || !read(0x249E58u, g.ld32(obj + 8), (b + 1) * 2))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30FC68u, {obj});
    g.st32(outAt, obj);
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4 + (a + c) * 12 + b * 12 + 6 + b * 6 + 4);
    ret(ctx, 1);
}
} // namespace fn_0030abd8
