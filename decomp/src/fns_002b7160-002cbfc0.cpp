// Hand-written game functions 0x2B7160 to 0x2CBFC0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2B7160 InsertGridObject
//   0x2B7338 UnfileGridObject_2B7338
//   0x2B7820 LinkGridPair
//   0x2B7A70 FileGridObject
//   0x2B7C48 BoundsAroundPoint
//   0x2B7CC8 SetHalfB810
//   0x2B7CE8 GetHalfB810
//   0x2B7D08 SetFieldC018
//   0x2B7D28 LinkPair2B7D28
//   0x2B7DE8 FreeLinkedPairs
//   0x2B7EA0 CollectRingIds
//   0x2B80A0 BuildIndexList
//   0x2B81F0 Slot16At2B81F0
//   0x2B8220 TransformVertexPairs_2B8220
//   0x2B86D0 TransformInertiaByTranspose
//   0x2B8978 UpdateRigidBodies_2B8978
//   0x2B91D8 AddContactRow
//   0x2B93E0 FinishSolverBlock
//   0x2B9620 BuildContactRows_2B9620
//   0x2BA138 GetJointBodyFrame
//   0x2BA520 QuaternionProductHalfMatrix
//   0x2BA738 BuildJointRows_2BA738
//   0x2BD540 CountJointRows
//   0x2BD918 CountConeJointRows_2BD918
//   0x2BDD88 ResetStream2BDD88
//   0x2BDDF8 PushStreamEntry
//   0x2BDE50 AdvanceStream
//   0x2BDEC0 CountDrawPasses
//   0x2BDF78 RotateQuaternionAxis
//   0x2BE0F8 IntegrateQuaternion
//   0x2BE220 IntegrateBodyOrientation
//   0x2BE530 IntegrateBodies
//   0x2BE8C8 IntegrateBodiesPacked
//   0x2BEC98 AddScaledVelocities
//   0x2BED68 MergeIslands
//   0x2BEFB0 BuildIslands_2BEFB0
//   0x2BFBD8 BuildSolverIslands_2BFBD8
//   0x2C01C0 BuildAndSolve
//   0x2C0328 PackedSize
//   0x2C0368 MeshBlockSize
//   0x2C0430 LayoutSolverBuffers_2C0430
//   0x2C0748 MeshBlockSize2
//   0x2C0880 LayoutSolverArrays_2C0880
//   0x2C0EB0 Return0_2C0EB0
//   0x2C0EB8 InitMixer
//   0x2C0F18 Reset2C0F18
//   0x2C0F60 TransformTableEntry
//   0x2C1060 ScaleSolverRows_2C1060
//   0x2C1BF0 AssignToBins
//   0x2C1CB8 MergeBinSets
//   0x2C1E10 SplitContact
//   0x2C2198 SplitBlocks_2C2198
//   0x2C48B0 LayoutOffsets
//   0x2C4938 MeshDataSize
//   0x2C49B0 LayOutWorkBuffers
//   0x2C4B30 CollidePairs_2C4B30
//   0x2C5130 LayoutSize
//   0x2C5180 FreeMeshBuffers
//   0x2C5220 CollectMeshTriangles
//   0x2C55C0 AddShapeRecord_2C55C0
//   0x2C5C88 AddShapeRecords_2C5C88
//   0x2C6138 FindBoxPairs_2C6138
//   0x2C6388 AddContactGroup_2C6388
//   0x2C68C8 ApplyHitToBoth
//   0x2C6990 AddPathPoint
//   0x2C6AA0 RemoveCheapestPoint_2C6AA0
//   0x2C6F90 AddClippedPath_2C6F90
//   0x2C7A40 CollideConvexPair
//   0x2C7CF0 MakeContacts_2C7CF0
//   0x2C8238 PruneContacts
//   0x2C8CC0 ReduceContacts
//   0x2CAA38 BodyTimeOfImpact
//   0x2CB858 CollidePairList
//   0x2CBC70 ClosestPointOnPolygon
//   0x2CBFC0 ClosestSegmentParams

// ===== 0x2B7160 InsertGridObject (was 002b7160_InsertGridObject.cpp) =====
// 0x2B7160 InsertGridObject (grid, id, box): stores object id's box grown by the grid's margin (+0xC014) as its 32-byte record (+0 high
// corner, +0x10 low corner, at grid + id * 32), registers it (0x2B6A08 (grid, record, id)) and, when it lies inside the grid's
// bounds (+0x7FE0 high, +0x7FF0 low), walks down the cell tree from node 0 (0x2B65A0 (child box, record, cell box) picks the
// child that holds it; 20-byte nodes at +0x9820 hold a halfword per child, 0x8000 marking a leaf) and files it with
// 0x2B7A70 (grid, id, node, child, cell box); 0xFFFF as the child when it does not fit. Returns grid
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b7160 {
PS2X_DECOMP(0x2B7160, InsertGridObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    const uint64_t grid64 = reg64(ctx, 4);
    const uint32_t grid = static_cast<uint32_t>(grid64), id = arg(ctx, 1) & 0xFFFF, box = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const auto copy16 = [&](uint32_t to, uint32_t from) { // lq / sq: 16-byte aligned
        from &= ~15u;
        to &= ~15u;
        for (uint32_t i = 0; i < 16; i += 4)
            g.st32(to + i, g.ld32(from + i));
    };
    const uint32_t rec = grid + id * 32, margin = grid + 0xC014;
    for (uint32_t i = 0; i < 12; i += 4)
        st(rec + 0x10 + i, sub_s(ld(box + 0x10 + i), ld(margin)));
    for (uint32_t i = 0; i < 12; i += 4)
        st(rec + i, add_s(ld(box + i), ld(margin)));
    setReg(ctx, 5, rec);
    setReg(ctx, 6, id);
    jal(rdram, ctx, runtime, 0x2B6A08u);
    copy16(sp + 0x10, grid + 0x7FF0); // the grid's bounds: low corner
    copy16(sp, grid + 0x7FE0);        // and high corner
    uint64_t child = 0xFFFF;
    uint32_t node = 0;
    const bool inside = le_s(ld(sp + 0x10), ld(rec + 0x10)) && le_s(ld(rec), ld(sp)) && le_s(ld(sp + 0x14), ld(rec + 0x14)) &&
                        le_s(ld(rec + 4), ld(sp + 4)) && le_s(ld(sp + 0x18), ld(rec + 0x18)) && le_s(ld(rec + 8), ld(sp + 8));
    if (inside)
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x2B65A0u, {sp + 0x20, rec, sp});
            child = reg64(ctx, 2);
            if (child == 0xFFFF)
                break;
            copy16(sp, sp + 0x20); // the child's box becomes the cell box
            copy16(sp + 0x10, sp + 0x30);
            const uint32_t slot = grid + 0x9820 + static_cast<uint32_t>(child) * 2 + node * 0x14;
            if (g.ld16(slot) & 0x8000)
                break;
            node = g.ld16(slot);
        }
    setReg64(ctx, 4, grid64);
    setReg(ctx, 5, id);
    setReg(ctx, 6, node);
    setReg64(ctx, 7, child);
    setReg(ctx, 8, sp);
    jal(rdram, ctx, runtime, 0x2B7A70u);
    setReg64(ctx, 2, grid64);
    retVoid(ctx);
}
} // namespace fn_002b7160

// ===== 0x2B7338 UnfileGridObject_2B7338 (was 002b7338_UnfileGridObject_2B7338.cpp) =====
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
namespace fn_002b7338 {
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
} // namespace fn_002b7338

// ===== 0x2B7820 LinkGridPair (was 002b7820_LinkGridPair.cpp) =====
// 0x2B7820 LinkGridPair (grid, cell, other, arg): takes a free pair record (grid+0x981C, 0x14 bytes, free list at grid+0xC00E), files it
// under cell's slot for other (grid+0x9820 + cell*0x14 + other*2) and sets it to (other << 20 | cell << 10 | 0x3FF) with
// eight empty halfwords (0x83FF). Then walks the chain that slot held (grid+0x881E / +0x8820 words: flags+index, next):
// live entries (0x8000) are asked 0x2B65A0 for a sub-slot of the new record and linked into it, then 0x2B6468 decides to
// bump the sub-slot's count (+0x400, up to 0x7C00) or clear the entry's live bit; other entries are chained to the record
#include "decomp_d.h"
namespace fn_002b7820 {
PS2X_DECOMP(0x2B7820, LinkGridPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t grid = arg(ctx, 0), cell = arg(ctx, 1) & 0xFFFF, other = arg(ctx, 2) & 0xFFFF, extra = arg(ctx, 3);
    const uint32_t sp = frame.at(0);
    const uint32_t hi = grid + 0x8000;
    const uint32_t index = g.ld16(hi + 0x400E), recOff = index * 0x14;
    const uint32_t record = hi + 0x181C + recOff, slots = hi + 0x1820;
    const uint32_t slot = slots + cell * 0x14 + other * 2;
    const uint32_t nextFree = g.ld16(record), held = g.ld16(slot);
    g.st16(hi + 0x400E, nextFree);
    uint32_t cur = held & 0x3FF;
    g.st16(slot, index);
    g.st32(record, other << 20 | cell << 10 | 0x3FF);
    for (uint32_t i = 0; i < 8; ++i)
        g.st16(slots + recOff + i * 2, 0x83FF);
    setReg(ctx, 2, slots + recOff);
    const uint32_t links = hi + 0x20, flagsAt = hi + 0x81E, nextAt = hi + 0x820;
    while (cur != 0x3FF)
    {
        const uint32_t flags = flagsAt + cur * 4, nextLink = nextAt + cur * 4;
        const uint32_t v = g.ld16(flags), entry = v & 0x3FF, next = g.ld16(nextLink);
        if (v & 0x8000)
        {
            const uint32_t obj = grid + entry * 32;
            const uint32_t sub = jal(rdram, ctx, runtime, 0x2B65A0u, {sp, obj, extra}) & 0xFFFF;
            const uint32_t subAt = slots + recOff + sub * 2;
            const uint32_t was = g.ld16(subAt) & 0x3FF;
            g.st16(nextLink, was);
            g.st16(subAt, (g.ld16(subAt) & 0xFC00) | cur);
            g.st16(links + entry * 2, index << 6 | (sub & 0x3F));
            if (jal(rdram, ctx, runtime, 0x2B6468u, {obj, sp, was, links + entry * 2}) != 0)
            {
                const uint32_t n = g.ld16(subAt);
                setReg(ctx, 2, n + 0x400);
                if ((n & 0x7C00) != 0x7C00)
                    g.st16(subAt, n + 0x400);
            }
            else
            {
                setReg(ctx, 2, g.ld16(flags) & 0x7FFF);
                g.st16(flags, g.ld16(flags) & 0x7FFF);
            }
        }
        else
        {
            const uint32_t first = g.ld16(record) & 0x3FF, word = g.ld32(record);
            g.st16(nextLink, first);
            g.st32(record, (word & 0xFFFFFC00u) | cur);
            setReg(ctx, 2, index << 6 | 0x3F);
            g.st16(links + entry * 2, index << 6 | 0x3F);
        }
        cur = next;
    }
    retVoid(ctx);
}
} // namespace fn_002b7820

// ===== 0x2B7A70 FileGridObject (was 002b7a70_FileGridObject.cpp) =====
// 0x2B7A70 FileGridObject (grid, id, node, child, cellBox): files object id in node's list (20-byte nodes at +0x9820) using a slot from the
// free list (head +0x981A; 4-byte slots at +0x881E: object id, next). With child 0xFFFF the slot joins the node's own list
// (+0x981C word, low 10 bits); otherwise it joins child's list (halfword per child, low 10 bits; bits 10-14 count) and
// 0x2B6468 (record, cellBox) says whether the object fills the child: then the slot is marked (0x8000), the child's count
// grows (up to 31) and from 4 on the child is split with 0x2B7820 (grid, node, child, cellBox) unless the node pool is
// empty (+0xC00E = 0x3FF). The object's +0x20 halfword (at grid + 0x8020 + id * 2) = node << 6 | child (low 6 bits)
#include "decomp_d.h"
namespace fn_002b7a70 {
PS2X_DECOMP(0x2B7A70, FileGridObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t grid64 = reg64(ctx, 4), box64 = reg64(ctx, 8);
    const uint32_t grid = static_cast<uint32_t>(grid64), id = arg(ctx, 1) & 0xFFFF, node = arg(ctx, 2) & 0xFFFF;
    const uint32_t child = arg(ctx, 3) & 0xFFFF;
    const uint32_t b = grid + 0x8000;
    const uint32_t free = g.ld16(b + 0x181A);
    const uint32_t slotId = b + 0x81E + free * 4, slotNext = b + 0x820 + free * 4;
    if (child == 0xFFFF) // into the node's own list
    {
        const uint32_t list = b + 0x181C + node * 0x14;
        const uint32_t next = g.ld16(slotNext);
        const uint32_t word = (g.ld32(list) & 0xFFFFFC00u) | free;
        g.st16(b + 0x181A, static_cast<uint16_t>(next));
        g.st16(slotId, static_cast<uint16_t>(id | (g.ld16(slotId) & 0xFC00)));
        const uint32_t first = g.ld16(list) & 0x3FF;
        g.st32(list, word);
        g.st16(slotNext, static_cast<uint16_t>(first));
        g.st16(b + id * 2 + 0x20, static_cast<uint16_t>((node << 6) | 0x3F));
        ret(ctx, first);
        return;
    }
    const uint32_t list = b + 0x1820 + child * 2 + node * 0x14;
    g.st16(b + 0x181A, g.ld16(slotNext));
    g.st16(slotId, static_cast<uint16_t>(id));
    g.st16(slotNext, static_cast<uint16_t>(g.ld16(list) & 0x3FF));
    g.st16(list, static_cast<uint16_t>(free | (g.ld16(list) & 0xFC00)));
    g.st16(b + id * 2 + 0x20, static_cast<uint16_t>((node << 6) | (child & 0x3F)));
    setReg(ctx, 4, grid + id * 32);
    setReg64(ctx, 5, box64);
    jal(rdram, ctx, runtime, 0x2B6468u); // does the object fill the child?
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st16(slotId, static_cast<uint16_t>(g.ld16(slotId) | 0x8000));
    const uint32_t counted = g.ld16(list);
    if ((counted & 0x7C00) != 0x7C00)
        g.st16(list, static_cast<uint16_t>(counted + 0x400));
    if (((g.ld16(list) >> 10) & 0x1F) < 4)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld16(b + 0x400E) == 0x3FF)
    {
        ret(ctx, 0x3FF);
        return;
    }
    setReg64(ctx, 4, grid64);
    setReg(ctx, 5, node);
    setReg(ctx, 6, child);
    setReg64(ctx, 7, box64);
    jal(rdram, ctx, runtime, 0x2B7820u); // split the child
    retVoid(ctx);
}
} // namespace fn_002b7a70

// ===== 0x2B7C48 BoundsAroundPoint (was 002b7c48_BoundsAroundPoint.cpp) =====
// 0x2B7C48 BoundsAroundPoint (world, i, out): the box around point i (32-byte points, 16-bit index) grown by the radius at world +
// 0xC014: max corner out+0x10 = p + r, min corner out+0 = p - r (r re-read for every field, as the game does).
// f0 = the last value, v0 = world + 0x8000
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b7c48 {
PS2X_DECOMP(0x2B7C48, BoundsAroundPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), out = arg(ctx, 2);
    const uint32_t point = world + ((arg(ctx, 1) & 0xFFFFu) << 5);
    const uint32_t radius = world + 0x8000u + 0x4014u;
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(out + 0x10 + i, add_s(g.ldf(point + 0x10 + i), g.ldf(radius)));
    float v = 0;
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        v = sub_s(g.ldf(point + i), g.ldf(radius));
        g.stf(out + i, v);
    }
    ctx->f[0] = v;
    ret(ctx, world + 0x8000u);
}
} // namespace fn_002b7c48

// ===== 0x2B7CC8 SetHalfB810 (was 002b7cc8_SetHalfB810.cpp) =====
// 0x2B7CC8 SetHalfB810(value, value2, value3): the 16-bit entry (b & 0xFFFF) of the table at p+0xB810 = value;
// returns p.
#include "ps2x_decomp.h"
namespace fn_002b7cc8 {
PS2X_DECOMP(0x2B7CC8, SetHalfB810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1), value3 = arg(ctx, 2);
    g.st16(value + 0xB810 + ((value2 & 0xFFFFu) << 1), static_cast<uint16_t>(value3));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns value (the whole register)
    retVoid(ctx);
}
} // namespace fn_002b7cc8

// ===== 0x2B7CE8 GetHalfB810 (was 002b7ce8_GetHalfB810.cpp) =====
// 0x2B7CE8 GetHalfB810(value, value2): the 16-bit entry (b & 0xFFFF) of the table at p+0xB810.
#include "ps2x_decomp.h"
namespace fn_002b7ce8 {
PS2X_DECOMP(0x2B7CE8, GetHalfB810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, g.ld16(value + 0xB810 + ((value2 & 0xFFFFu) << 1)));
}
} // namespace fn_002b7ce8

// ===== 0x2B7D08 SetFieldC018 (was 002b7d08_SetFieldC018.cpp) =====
// 0x2B7D08 SetFieldC018(value, value2): p+0xC018 = value; returns p.
#include "ps2x_decomp.h"
namespace fn_002b7d08 {
PS2X_DECOMP(0x2B7D08, SetFieldC018, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    g.st32(value + 0xC018, value2);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns value (the whole register)
    retVoid(ctx);
}
} // namespace fn_002b7d08

// ===== 0x2B7D28 LinkPair2B7D28 (was 002b7d28_LinkPair2B7D28.cpp) =====
// 0x2B7D28 LinkPair2B7D28 (pool, x, y): takes two nodes A and B off the pool's free list (16-bit index at pool+0xC, 8-byte nodes
// {u16 prev, next, other, twin} at pool->+8; none left (0xFFFF): returns 0); A = {x, x's next, y, B}, B = {y, y's
// next, x, A}, A put after node x and B after node y. Returns the node after B
#include "decomp_d.h"
namespace fn_002b7d28 {
PS2X_DECOMP(0x2B7D28, LinkPair2B7D28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), x = arg(ctx, 1), y = arg(ctx, 2);
    if (g.ld16(pool + 0xC) == 0xFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld16(pool + 0xC), nodes = g.ld32(pool + 8);
    const uint32_t x16 = x & 0xFFFFu, y16 = y & 0xFFFFu;
    const uint32_t na = nodes + (a << 3), nx = nodes + (x16 << 3), ny = nodes + (y16 << 3);
    const uint32_t b = g.ld16(na + 2);
    g.st16(pool + 0xC, static_cast<uint16_t>(b));
    const uint32_t nb = nodes + (b << 3);
    g.st16(pool + 0xC, g.ld16(nb + 2));
    g.st16(na + 4, static_cast<uint16_t>(y));
    g.st16(na + 6, static_cast<uint16_t>(b));
    g.st16(nb + 4, static_cast<uint16_t>(x));
    g.st16(nb + 6, static_cast<uint16_t>(a));
    uint32_t nxt = g.ld16(nx + 2);
    g.st16(na, static_cast<uint16_t>(x16));
    g.st16(na + 2, static_cast<uint16_t>(nxt));
    g.st16(nodes + (nxt << 3), static_cast<uint16_t>(a));
    g.st16(nx + 2, static_cast<uint16_t>(a));
    nxt = g.ld16(ny + 2);
    g.st16(nb, static_cast<uint16_t>(y16));
    g.st16(nb + 2, static_cast<uint16_t>(nxt));
    g.st16(nodes + (nxt << 3), static_cast<uint16_t>(b));
    g.st16(ny + 2, static_cast<uint16_t>(b));
    ret(ctx, nodes + (nxt << 3));
}
} // namespace fn_002b7d28

// ===== 0x2B7DE8 FreeLinkedPairs (was 002b7de8_FreeLinkedPairs.cpp) =====
// 0x2B7DE8 FreeLinkedPairs (pool, i): while node i's next (8-byte nodes {u16 prev, next, ?, twin} at pool->+8) isn't i itself, the
// node after it and that node's twin are unlinked from their rings and pushed on the pool's free list (16-bit head at
// pool+0xC; the twin ends up on top, pointing at the first). v0 = i * 8 after the loop, &node i when it was empty
#include "decomp_d.h"
namespace fn_002b7de8 {
PS2X_DECOMP(0x2B7DE8, FreeLinkedPairs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), i = arg(ctx, 1) & 0xFFFFu;
    const uint32_t nodes = g.ld32(pool + 8);
    auto node = [&](uint32_t n) { return nodes + (n << 3); };
    const uint32_t self = node(i);
    if (g.ld16(self + 2) == i)
    {
        ret(ctx, self);
        return;
    }
    do
    {
        const uint32_t n = g.ld16(node(i) + 2), a = node(n);
        // unlink n from its ring
        const uint32_t aNext = g.ld16(a + 2), aPrev = g.ld16(a), twin = g.ld16(a + 6);
        g.st16(node(aNext), static_cast<uint16_t>(aPrev));
        g.st16(node(aPrev) + 2, static_cast<uint16_t>(aNext));
        // and its twin from the other one
        const uint32_t b = node(twin);
        const uint32_t bNext = g.ld16(b + 2), bPrev = g.ld16(b);
        g.st16(node(bNext), static_cast<uint16_t>(bPrev));
        g.st16(node(bPrev) + 2, static_cast<uint16_t>(bNext));
        // both onto the free list
        g.st16(a + 2, g.ld16(pool + 0xC));
        g.st16(pool + 0xC, static_cast<uint16_t>(n));
        g.st16(b + 2, static_cast<uint16_t>(n));
        g.st16(pool + 0xC, static_cast<uint16_t>(twin));
    } while (g.ld16(self + 2) != i);
    ret(ctx, i << 3);
}
} // namespace fn_002b7de8

// ===== 0x2B7EA0 CollectRingIds (was 002b7ea0_CollectRingIds.cpp) =====
// 0x2B7EA0 CollectRingIds (list, start, out, seen, sort (t0)): walks the ring of 8-byte nodes at list +8 from node start (+2 next, +4 id) and
// writes each id whose bit is clear in the seen mask to out (halfwords); with sort they are then bubble sorted ascending.
// Returns how many
#include "decomp_d.h"
namespace fn_002b7ea0 {
PS2X_DECOMP(0x2B7EA0, CollectRingIds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), start = arg(ctx, 1) & 0xFFFF, out = arg(ctx, 2), seen = arg(ctx, 3);
    const bool sort = reg64(ctx, 8) != 0;
    const uint32_t nodes = g.ld32(list + 8); // ids are read from the table as it was at the start
    uint32_t count = 0;
    for (uint32_t v = g.ld16(nodes + start * 8 + 2); v != start; v = g.ld16(g.ld32(list + 8) + v * 8 + 2))
    {
        const uint32_t id = g.ld16(nodes + v * 8 + 4);
        if ((g.ld32(seen + (id >> 5) * 4) & (1u << (id & 31))) == 0)
        {
            g.st16(out + count * 2, static_cast<uint16_t>(id));
            ++count;
        }
    }
    if (sort)
        for (uint32_t n = count; n >= 2; --n) // bubble sort
            for (uint32_t j = 0; j + 1 < n; ++j)
            {
                const uint16_t next = g.ld16(out + j * 2 + 2);
                if (next < g.ld16(out + j * 2))
                {
                    const uint16_t here = g.ld16(out + j * 2);
                    g.st16(out + j * 2, next);
                    g.st16(out + j * 2 + 2, here);
                }
            }
    ret(ctx, count);
}
} // namespace fn_002b7ea0

// ===== 0x2B80A0 BuildIndexList (was 002b80a0_BuildIndexList.cpp) =====
// 0x2B80A0 BuildIndexList(heap, n, m): takes a block of 0x10 + (n + 2m) * 8 bytes from the bump pointer heap->+8:
// header {n +0, m +4, entries +8, (u16) n +0xC}; entries i < n get {i, i} (two u16), then entries n .. n + 2m - 2 get
// next = i + 1 at +2, and the last one 0xFFFF (a free chain). Returns the block.
#include "ps2x_decomp.h"
namespace fn_002b80a0 {
PS2X_DECOMP(0x2B80A0, BuildIndexList, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), n = arg(ctx, 1), m = arg(ctx, 2);
    const uint32_t blk = g.ld32(heap + 8);
    g.st32(blk + 8, blk + 0x10);
    g.st32(heap + 8, blk + (n + m * 2) * 8 + 0x10);
    g.st32(blk, n);
    g.st32(blk + 4, m);
    const uint32_t items = blk + 0x10;
    auto pair = [&](uint32_t i)
    {
        g.st16(items + i * 8, static_cast<uint16_t>(i));
        g.st16(items + i * 8 + 2, static_cast<uint16_t>(i));
    };
    if (n != 0)
    {
        // (unrolled by 4 in the original; a negative n runs on as the original does)
        const uint32_t first = static_cast<int32_t>(n) <= 0 ? 1u : (n & 3u);
        uint32_t i = 0;
        for (; i < first; ++i)
            pair(i);
        if (first == 0 || i < n)
            do
            {
                for (int k = 0; k < 4; ++k)
                    pair(i + k);
                i += 4;
            } while (i < n);
    }
    const uint32_t end = n + m * 2 - 1;
    uint32_t i = n;
    if (n < end)
    {
        const uint32_t e = g.ld32(blk + 8);
        do
        {
            g.st16(e + i * 8 + 2, static_cast<uint16_t>(i + 1));
            ++i;
        } while (i < end);
    }
    g.st16(g.ld32(blk + 8) + i * 8 + 2, 0xFFFF);
    g.st16(blk + 0xC, static_cast<uint16_t>(n));
    ret(ctx, blk);
}
} // namespace fn_002b80a0

// ===== 0x2B81F0 Slot16At2B81F0 (was 002b81f0_Slot16At2B81F0.cpp) =====
// 0x2B81F0 Slot16At2B81F0 (base, i): ((base + i * 2) << 3) + 0x10
#include "decomp_d.h"
namespace fn_002b81f0 {
PS2X_DECOMP(0x2B81F0, Slot16At2B81F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, ((arg(ctx, 0) + (arg(ctx, 1) << 1)) << 3) + 0x10);
}
} // namespace fn_002b81f0

// ===== 0x2B8220 TransformVertexPairs_2B8220 (was 002b8220_TransformVertexPairs_2B8220.cpp) =====
// 0x2B8220 TransformVertexPairs_2B8220(out, &second, firstAndList, &mats): for each entry i of the list (the
// high word of firstAndList: +0 the indices, +4 the count) with matrix i (mats +0, 0x30 apart: three rows 0x10
// apart, the scale at +0xC): P = the matrix times itself; out[index] (32 bytes) = first[index] (the low word) with
// +0..+8 scaled by the scale squared and +0x10..+0x18 taken through P; second +0 [i] the same, in place. The
// 64-bit arguments, the copies and P's rows stay on the stack as the game leaves them; v0 is left at the count and
// f0 at the last result.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b8220 {
PS2X_DECOMP(0x2B8220, TransformVertexPairs_2B8220, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), secondAt = arg(ctx, 1), matsAt = arg(ctx, 3);
    const Frame frame(ctx, 0xA0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.stu64(at(0x20), reg64(ctx, 6));
    g.stu64(at(0), reg64(ctx, 4));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(at(0x10) + o, g.ld32(secondAt + o));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(at(0x30) + o, g.ld32(matsAt + o));
    const uint32_t list = g.ld32(at(0x24)), first = g.ld32(at(0x20));
    uint32_t m = g.ld32(at(0x30));
    const uint32_t copyAt = at(0x70), rows = at(0x40), row = at(0x90), scaleAt = at(0x4C);
    // v (32 bytes): +0..+8 = from x scale, +0x10..+0x18 = from +0x10..+0x18 through P (rows at sp +0x40..+0x60)
    auto apply = [&](uint32_t v, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(from + o), g.ldf(scaleAt)));
        for (uint32_t c = 0; c < 12; c += 4)
        {
            const float sum = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(from + 0x10), g.ldf(rows + c)),
                                                  FPU_MUL_S(g.ldf(from + 0x14), g.ldf(rows + 0x10 + c))),
                                        FPU_MUL_S(g.ldf(from + 0x18), g.ldf(rows + 0x20 + c)));
            g.stf(v + 0x10 + c, sum);
            ctx->f[0] = sum;
        }
    };
    uint32_t i = 0;
    if (g.ld32(list + 4) != 0)
    {
        do
        {
            const uint32_t index = g.ld32(g.ld32(list) + 4 * i);
            const uint32_t second = g.ld32(at(0x10)) + 0x20 * i;
            ++i;
            for (uint32_t o = 0; o < 0x20; o += 8)
                g.stu64(copyAt + o, g.ldu64(second + o));
            g.stf(scaleAt, FPU_MUL_S(g.ldf(m + 0xC), g.ldf(m + 0xC)));
            for (uint32_t r = 0; r < 3; ++r) // P's row r: (m[c] R0 + m[4 + c] R1) + m[8 + c] R2, R = the matrix's row r
            {
                const uint32_t R = m + 0x10 * r;
                for (uint32_t c = 0; c < 12; c += 4)
                    g.stf(row + c, FPU_MUL_S(g.ldf(m + c), g.ldf(R)));
                for (uint32_t k = 1; k < 3; ++k)
                    for (uint32_t c = 0; c < 12; c += 4)
                    {
                        const float term = FPU_MUL_S(g.ldf(m + 0x10 * k + c), g.ldf(R + 4 * k));
                        g.stf(row + c, FPU_ADD_S(g.ldf(row + c), term));
                    }
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(rows + 0x10 * r + o, g.ld32(row + o));
            }
            m += 0x30;
            apply(out + index * 32, first + index * 32);
            apply(second, copyAt);
        } while (i != g.ld32(list + 4));
    }
    setReg(ctx, 2, g.ld32(list + 4));
    retVoid(ctx);
}
} // namespace fn_002b8220

// ===== 0x2B86D0 TransformInertiaByTranspose (was 002b86d0_TransformInertiaByTranspose.cpp) =====
// 0x2B86D0 TransformInertiaByTranspose (out, inertia, rot): out = rot^T * inertia * rot for 3x3 matrices in rows of 0x10 (each sum k0 + k1 then + k2). rot is
// re-read for every entry after the first, after the store before it, like the game; f0 is left as rot[0][2] and v0 as out
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002b86d0 {
PS2X_DECOMP(0x2B86D0, TransformInertiaByTranspose, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), I = arg(ctx, 1), R = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const auto r = [&](int i, int j) { return ld(R + i * 0x10 + j * 4); };
    float rot[3][3], in[3][3], t[3][3];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
        {
            rot[i][j] = r(i, j);
            in[i][j] = ld(I + i * 0x10 + j * 4);
        }
    // t = rot^T * inertia
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            t[i][j] = add_s(add_s(mul_s(rot[0][i], in[0][j]), mul_s(rot[1][i], in[1][j])), mul_s(rot[2][i], in[2][j]));
    // out = t * rot, rot re-read after the first entry
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
        {
            const bool first = i == 0 && j == 0;
            const float r0 = first ? rot[0][0] : r(0, j), r1 = first ? rot[1][0] : r(1, j), r2 = first ? rot[2][0] : r(2, j);
            st(out + i * 0x10 + j * 4, add_s(add_s(mul_s(t[i][0], r0), mul_s(t[i][1], r1)), mul_s(t[i][2], r2)));
        }
    ctx->f[0] = r(0, 2);
    ret(ctx, out);
}
} // namespace fn_002b86d0

// ===== 0x2B8978 UpdateRigidBodies_2B8978 (was 002b8978_UpdateRigidBodies_2B8978.cpp) =====
// 0x2B8978 UpdateRigidBodies_2B8978(bodies, &inertias, &outs, invMass, mass, inertiaPos, vel, flags, f12 dt):
// the 64-bit arguments are stored whole, and the low words are used, except that mass's high word is the list (+0
// indices, +4 count). First, for each listed body: its world inertia goes into inertias +0 [i] (0x30 each). That
// is TransformInertiaByTranspose_2B86D0 from mass and inertiaPos when the flag's bit 1 is set, else a diagonal of
// mass +0x2C, with +0xC from mass +0xC. With bit 1 set, the spin (vel +0x10, 0x20 per body) also gets the
// gyroscopic correction: the inverse world inertia (from invMass) times the spin, crossed with the spin. When the
// step is not tiny it is scaled through a square-root factor, and then added to bodies +0x10. Then inertias +4 and
// outs +4 = the count. Each out (outs +0, 0x20 apart) = vel / dt + body x the scale squared, and the spin part =
// vel spin / dt + P x body spin, where P is the world inertia times itself. v0 is left at the list and f0 at the
// last product.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b8978 {
PS2X_DECOMP(0x2B8978, UpdateRigidBodies_2B8978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inertiasAt = arg(ctx, 1), outsAt = arg(ctx, 2);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1F0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.stu64(at(0x20), reg64(ctx, 8));
    g.stu64(at(0), reg64(ctx, 4));
    g.st32(at(0x100), outsAt);
    g.stu64(at(0x10), reg64(ctx, 7));
    g.stu64(at(0x30), reg64(ctx, 9));
    g.stu64(at(0x40), reg64(ctx, 10));
    g.stu64(at(0x50), reg64(ctx, 11));
    const uint32_t bodies = g.ld32(at(0)), invMass = g.ld32(at(0x10)), mass = g.ld32(at(0x20)), list = g.ld32(at(0x24));
    const uint32_t inertiaPos = g.ld32(at(0x30)), vel = g.ld32(at(0x40)), flags = g.ld32(at(0x50));
    auto index = [&](uint32_t i) { return g.ld32(g.ld32(list) + 4 * i); };
    auto flagged = [&](uint32_t idx) { return (g.ld32(flags + 4 * idx) & 2) != 0; };
    if (g.ld32(list + 4) != 0)
    {
        g.st32(at(0x104), mass);
        g.st32(at(0x108), vel);
        g.st32(at(0x10C), invMass);
        uint32_t i = 0;
        do
        {
            const uint32_t idx = index(i), inertia = g.ld32(inertiasAt) + 0x30 * i;
            float scale;
            if (flagged(idx))
            {
                call(rdram, ctx, runtime, 0x2B86D0u, {inertia, mass + idx * 0x30, inertiaPos + idx * 64});
                scale = g.ldf(mass + idx * 0x30 + 0xC);
            }
            else // a diagonal of +0x2C
            {
                const uint32_t from = mass + idx * 0x30;
                const float d = g.ldf(from + 0x2C);
                g.st32(inertia + 4, 0);
                g.stf(inertia, d);
                g.st32(inertia + 8, 0);
                g.st32(inertia + 0x10, 0);
                g.st32(inertia + 0x18, 0);
                g.stf(inertia + 0x14, d);
                g.st32(inertia + 0x20, 0);
                g.stf(inertia + 0x28, d);
                g.st32(inertia + 0x24, 0);
                scale = g.ldf(from + 0xC);
            }
            g.stf(inertia + 0xC, scale);
            ctx->f[0] = scale;
            if (flagged(idx)) // the gyroscopic correction
            {
                const uint32_t m = at(0x80), spin = vel + idx * 32 + 0x10;
                call(rdram, ctx, runtime, 0x2B86D0u, {m, invMass + idx * 0x30, inertiaPos + idx * 64});
                auto through = [&](uint32_t c) { // (w0 M0c + w1 M1c) + w2 M2c
                    const float a = FPU_MUL_S(g.ldf(spin), g.ldf(m + c));
                    const float b = FPU_MUL_S(g.ldf(spin + 4), g.ldf(m + 0x10 + c));
                    return FPU_ADD_S(FPU_ADD_S(a, b), FPU_MUL_S(g.ldf(spin + 8), g.ldf(m + 0x20 + c)));
                };
                const float l0 = through(0), l1 = through(4), l2 = through(8);
                g.stf(at(0x70), l0);
                g.stf(at(0x74), l1);
                g.stf(at(0x78), l2);
                const float w0 = g.ldf(spin), w1 = g.ldf(spin + 4), w2 = g.ldf(spin + 8);
                const float c0 = FPU_SUB_S(FPU_MUL_S(l1, w2), FPU_MUL_S(l2, w1));
                const float c1 = FPU_SUB_S(FPU_MUL_S(l2, w0), FPU_MUL_S(l0, w2));
                const float c2 = FPU_SUB_S(FPU_MUL_S(l0, w1), FPU_MUL_S(l1, w0));
                g.stf(at(0x60), c0);
                g.stf(at(0x64), c1);
                g.stf(at(0x68), c2);
                const float crossSq2 = FPU_ADD_S(FPU_MUL_S(c0, c0), FPU_MUL_S(c1, c1));
                const float crossSq = FPU_ADD_S(crossSq2, FPU_MUL_S(c2, c2));
                ctx->f[0] = crossSq2;
                const float tiny = asFloat(0x00800000u); // the smallest normal float
                if (setCC(ctx, FPU_C_LT_S(tiny, crossSq)))
                {
                    const float spinSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(w0, w0), FPU_MUL_S(w1, w1)), FPU_MUL_S(w2, w2));
                    ctx->f[0] = FPU_MUL_S(FPU_MUL_S(FPU_MUL_S(spinSq, FPU_SQRT_S(crossSq)), dt), dt);
                    const float step = FPU_MUL_S(ctx->f[0], 0.25f);
                    if (setCC(ctx, FPU_C_LT_S(tiny, step)))
                    {
                        const float lw01 = FPU_ADD_S(FPU_MUL_S(l0, w0), FPU_MUL_S(l1, w1));
                        const float energy = FPU_ADD_S(lw01, FPU_MUL_S(l2, w2));
                        const float half = FPU_MUL_S(energy, 0.5f);
                        const float root = FPU_SQRT_S(FPU_DIV_S(FPU_ADD_S(half, step), half));
                        const float b0 = through(0), b1 = through(4);
                        g.stf(at(0xB0), b0);
                        g.stf(at(0xB4), b1);
                        const float b2 = through(8);
                        const float k = FPU_DIV_S(FPU_SUB_S(1.0f, root), dt);
                        const float e2 = FPU_ADD_S(c2, FPU_MUL_S(b2, k)), e0 = FPU_ADD_S(c0, FPU_MUL_S(b0, k));
                        const float e1 = FPU_ADD_S(c1, FPU_MUL_S(b1, k));
                        g.stf(at(0xB8), e2);
                        g.stf(at(0xB0), e0);
                        g.stf(at(0xB4), e1);
                        const float inv = FPU_DIV_S(1.0f, root);
                        g.stf(at(0x68), FPU_MUL_S(e2, inv));
                        g.stf(at(0x60), FPU_MUL_S(e0, inv));
                        g.stf(at(0x64), FPU_MUL_S(e1, inv));
                        ctx->f[0] = k;
                    }
                    const uint32_t body = bodies + idx * 32;
                    for (uint32_t o = 0; o < 12; o += 4)
                    {
                        ctx->f[0] = g.ldf(at(0x60) + o);
                        g.stf(body + 0x10 + o, FPU_ADD_S(g.ldf(body + 0x10 + o), ctx->f[0]));
                    }
                }
            }
            ++i;
        } while (i != g.ld32(list + 4));
    }
    const float invDt = FPU_DIV_S(1.0f, dt);
    ctx->f[0] = 1.0f;
    g.st32(inertiasAt + 4, g.ld32(list + 4));
    if (g.ld32(list + 4) != 0)
    {
        const uint32_t rows = at(0xC0), row = at(0xF0), scaleAt = at(0xCC);
        uint32_t i = 0;
        do
        {
            const uint32_t m = g.ld32(inertiasAt) + 0x30 * i;
            g.stf(scaleAt, FPU_MUL_S(g.ldf(m + 0xC), g.ldf(m + 0xC)));
            const uint32_t idx = index(i);
            for (uint32_t r = 0; r < 3; ++r) // P's row r: (m[c] R0 + m[4 + c] R1) + m[8 + c] R2, R = the matrix's row r
            {
                const uint32_t R = m + 0x10 * r;
                for (uint32_t c = 0; c < 12; c += 4)
                    g.stf(row + c, FPU_MUL_S(g.ldf(m + c), g.ldf(R)));
                for (uint32_t k = 1; k < 3; ++k)
                    for (uint32_t c = 0; c < 12; c += 4)
                    {
                        const float term = FPU_MUL_S(g.ldf(m + 0x10 * k + c), g.ldf(R + 4 * k));
                        g.stf(row + c, FPU_ADD_S(g.ldf(row + c), term));
                    }
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(rows + 0x10 * r + o, g.ld32(row + o));
            }
            const uint32_t out = g.ld32(outsAt) + 0x20 * i, v = vel + idx * 32, b = bodies + idx * 32;
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(out + o, FPU_ADD_S(FPU_MUL_S(invDt, g.ldf(v + o)), FPU_MUL_S(g.ldf(b + o), g.ldf(scaleAt))));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(out + 0x10 + o, FPU_MUL_S(invDt, g.ldf(v + 0x10 + o)));
            for (uint32_t k = 0; k < 3; ++k)
                for (uint32_t c = 0; c < 12; c += 4)
                {
                    ctx->f[0] = FPU_MUL_S(g.ldf(b + 0x10 + 4 * k), g.ldf(rows + 0x10 * k + c));
                    g.stf(out + 0x10 + c, FPU_ADD_S(g.ldf(out + 0x10 + c), ctx->f[0]));
                }
            ++i;
        } while (i != g.ld32(list + 4));
    }
    g.st32(outsAt + 4, g.ld32(list + 4));
    setReg(ctx, 2, list);
    retVoid(ctx);
}
} // namespace fn_002b8978

// ===== 0x2B91D8 AddContactRow (was 002b91d8_AddContactRow.cpp) =====
// 0x2B91D8 AddContactRow (solver, contact): appends a contact row for the current body (+0xF8) into the solver's 4-wide arrays: slot k = +0x108
// + the body's row count (table +0xB8); nine floats of the contact (+0x40..+0x60) go to lane k & 3 of block k >> 2 of the
// arrays at +0x28, +0x1C, +0x64, +0x10, +0x34, +0x40, +0x4C, +0x58, +0x88; its four 12-byte vectors (+0, +0x10, +0x20, +0x30)
// into the 64-byte record of that lane (block k >> 2 of 256 bytes at +0), with the body's pair of ids (+0xAC, 8 bytes per
// body) and the body index beside them; +0x68 into the word array at +0x94. Returns the body's new row count
#include "decomp_d.h"
namespace fn_002b91d8 {
PS2X_DECOMP(0x2B91D8, AddContactRow, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), c = arg(ctx, 1);
    const uint32_t body = g.ld32(s + 0xF8);
    const uint32_t k = g.ld32(s + 0x108) + g.ld32(g.ld32(s + 0xB8) + body * 4);
    const uint32_t block = static_cast<uint32_t>(static_cast<int32_t>(k) >> 2), lane = k & 3;
    const uint32_t off = block * 16 + lane * 4;
    const uint32_t firstArrays[] = {0x28, 0x1C, 0x64, 0x10, 0x34}; // for contact +0x40, +0x44, ... +0x50
    for (uint32_t i = 0; i < 5; ++i)
        g.st32(g.ld32(s + firstArrays[i]) + off, g.ld32(c + 0x40 + i * 4));
    const uint32_t lastArray = g.ld32(s + 0x88);
    const uint32_t pair = g.ld32(s + 0xAC) + body * 8;
    const uint32_t idA = g.ld32(pair), idB = g.ld32(pair + 4);
    const uint32_t moreArrays[] = {0x40, 0x4C, 0x58}; // for +0x54, +0x58, +0x5C
    for (uint32_t i = 0; i < 3; ++i)
        g.st32(g.ld32(s + moreArrays[i]) + off, g.ld32(c + 0x54 + i * 4));
    const uint32_t last = g.ld32(c + 0x60);
    std::memcpy(&ctx->f[0], &last, 4); // (f0 carries the last float)
    g.st32(lastArray + off, last);
    const uint32_t rec = block * 256 + lane * 64;
    const auto copy12 = [&](uint32_t at) {
        const uint32_t to = g.ld32(s) + rec + at;
        g.stu64(to, g.ldu64(c + at));
        g.st32(to + 8, g.ld32(c + at + 8));
    };
    copy12(0);
    copy12(0x10);
    g.st32(g.ld32(s) + rec + 0xC, idA);
    g.st32(g.ld32(s) + rec + 0x1C, g.ld32(s + 0xF8));
    copy12(0x20);
    copy12(0x30);
    const uint32_t words = g.ld32(s + 0x94), counts = g.ld32(s + 0xB8);
    g.st32(g.ld32(s) + rec + 0x2C, idB);
    g.st32(g.ld32(s) + rec + 0x3C, g.ld32(s + 0xF8));
    g.st32(words + (block * 4 + lane) * 4, g.ld32(c + 0x68));
    const uint32_t count = counts + g.ld32(s + 0xF8) * 4;
    g.st32(count, g.ld32(count) + 1);
    ret(ctx, g.ld32(count));
}
} // namespace fn_002b91d8

// ===== 0x2B93E0 FinishSolverBlock (was 002b93e0_FinishSolverBlock.cpp) =====
// 0x2B93E0 FinishSolverBlock (solver): pads the current block's row count (solver+0xB8[solver+0xF8]) up to a multiple of 4 with empty rows
// (0x2B91D8 with the zero row at 0x6AE668), takes the padding back off the count, then moves every row array pointer
// (+4 and +0x98 by rows, +0x14..+0x8C by rows / 4) on, adds the rows to solver+0xDC[+0xE0] and +0x108, the old count to
// solver+0xD0[+0xD4], +0x100 and +0x104, and counts one more block (+0xC4[+0xD4], +0xB0, +0xF8). Returns the new block number
#include "decomp_d.h"
namespace fn_002b93e0 {
PS2X_DECOMP(0x2B93E0, FinishSolverBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t s = arg(ctx, 0);
    const uint32_t rows = g.ld32(g.ld32(s + 0xB8) + g.ld32(s + 0xF8) * 4);
    const uint32_t padded = (rows + 3) & ~3u;
    for (uint32_t n = rows; n != padded; ++n)
        jal(rdram, ctx, runtime, 0x2B91D8u, {s, 0x6AE668u});
    const uint32_t quads = static_cast<uint32_t>(static_cast<int32_t>(padded) >> 2);
    const uint32_t countAt = g.ld32(s + 0xB8) + g.ld32(s + 0xF8) * 4;
    const uint32_t blockRows = g.ld32(s + 0xDC), blockStarts = g.ld32(s + 0xD0);
    g.st32(countAt, g.ld32(countAt) - (padded - rows));
    static const uint32_t kByFour[] = {0x14, 0x20, 0x2C, 0x38, 0x44, 0x50, 0x5C, 0x68, 0x8C};
    uint32_t byFour[9];
    const uint32_t first = g.ld32(s + 4) + padded;
    for (int i = 0; i < 9; ++i)
        byFour[i] = g.ld32(s + kByFour[i]) + quads;
    const uint32_t last = g.ld32(s + 0x98) + padded, blocks = g.ld32(s + 0xB0) + 1;
    const uint32_t rowsAt = g.ld32(s + 0xE0) * 4 + blockRows;
    g.st32(s + 4, first);
    for (int i = 0; i < 9; ++i)
        g.st32(s + kByFour[i], byFour[i]);
    g.st32(s + 0xB0, blocks);
    g.st32(s + 0x98, last);
    g.st32(rowsAt, g.ld32(rowsAt) + padded);
    const uint32_t startAt = g.ld32(s + 0xD4) * 4 + blockStarts;
    g.st32(startAt, g.ld32(startAt) + rows);
    const uint32_t countsAt = g.ld32(s + 0xD4) * 4 + g.ld32(s + 0xC4);
    g.st32(countsAt, g.ld32(countsAt) + 1);
    const uint32_t a = g.ld32(s + 0x100) + rows, b = g.ld32(s + 0x104) + rows, c = g.ld32(s + 0x108) + padded;
    const uint32_t block = g.ld32(s + 0xF8) + 1;
    g.st32(s + 0x100, a);
    g.st32(s + 0x104, b);
    g.st32(s + 0xF8, block);
    g.st32(s + 0x108, c);
    ret(ctx, block);
}
} // namespace fn_002b93e0

// ===== 0x2B9620 BuildContactRows_2B9620 (was 002b9620_BuildContactRows_2B9620.cpp) =====
// 0x2B9620 BuildContactRows_2B9620(solver, joint, f12 step): turns a contact joint into solver rows. The joint
// holds up to +0xAC contacts from +0xC, each 0x28 bytes: position, depth +0xC, surface +0x10, normal +0x14. Bodies
// A and B come from the cells +0xB8 / +0xC0 in the tables +0xB4 / +0xBC (0xFFFF none); their positions are at the
// end of their frames. The axis is the joint's +0..+8. The solver records the bodies' ids (+0x20) in its pair list
// (+0xAC, at +0xF8) and counts +0xBC. For each contact, unless its surface's +0x20 has bit 3: velocities at the
// point (PointVelocity_2ADF58) give the relative motion D, or -normal when the normal is long. Rows are added
// through AddContactRow_2B91D8: the normal row (depth only when it is not positive, bounce when D along the axis
// is below step x a constant, the surface's or joint's bounds). Unless joint +0xCE bit 0 is set, two friction rows
// follow along tangents T1 and T2: the surface's +0xC (bit 0), or the axis x D normalized, or an axis x a fixed
// vector when that is short, rotated 45 degrees. Their limits come from the surface (bits 1, 4) or joint +0xC4 x
// +0xD0 x a count- based table. FinishSolverBlock_2B93E0 ends it. Constants are read through gp as the game does.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002b9620 {
PS2X_DECOMP(0x2B9620, BuildContactRows_2B9620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t solver = arg(ctx, 0), joint = arg(ctx, 1);
    const float step = ctx->f[12];
    const Frame frame(ctx, 0x220);
    auto at = [&](uint32_t off) { return frame.at(off); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t row = at(0), velA = at(0xB0), velB = at(0xC0), ra = at(0x90), rb = at(0xA0), d = at(0xD0);
    const uint32_t t1 = at(0x70), t2 = at(0x80), e = at(0xE0), f = at(0xF0);
    const float softness = FPU_MUL_S(g.ldf(joint + 0xD0), g.ldf(0x6AE6E8u + 4 * g.ld32(joint + 0xAC)));
    g.st32(at(0x104), 0x6AE6D8u); // (the origin, for a missing body)
    g.st32(at(0x100), g.ld32(at(0x104)));
    auto bodyOf = [&](uint32_t tableAt, uint32_t cellAt) -> uint32_t {
        const uint32_t cell = g.ld16(joint + cellAt);
        return cell == 0xFFFF ? 0u : g.ld32(g.ld32(g.ld32(joint + tableAt) + 0x10) + cell * 0xC + 4);
    };
    const uint32_t bodyA = bodyOf(0xB4, 0xB8), bodyB = bodyOf(0xBC, 0xC0);
    auto positionOf = [&](uint32_t body) {
        return g.ld32(g.ld32(g.ld32(body) + 0x10)) + g.ld32(body + 4) * 64 + 0x30;
    };
    if (bodyA != 0)
        g.st32(at(0x100), positionOf(bodyA));
    if (bodyB != 0)
        g.st32(at(0x104), positionOf(bodyB));
    const uint32_t pair = g.ld32(solver + 0xF8);
    g.st32(g.ld32(solver + 0xB8) + 4 * pair, 0);
    g.st32(solver + 0xBC, g.ld32(solver + 0xBC) + 1);
    g.st32(g.ld32(solver + 0xAC) + 8 * g.ld32(solver + 0xF8),
           bodyA != 0 ? static_cast<int16_t>(g.ld16(bodyA + 0x20)) : -1);
    g.st32(g.ld32(solver + 0xAC) + 8 * g.ld32(solver + 0xF8) + 4,
           bodyB != 0 ? static_cast<int16_t>(g.ld16(bodyB + 0x20)) : -1);
    g.st32(at(0x108), 0);
    // the row's two angular parts: ra x v (body A) and v x rb with -v (body B)
    auto angular = [&](uint32_t v) {
        const float v0 = g.ldf(v), v1 = g.ldf(v + 4), v2 = g.ldf(v + 8);
        if (bodyA != 0)
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(row + o, g.ld32(v + o));
            const float r0 = g.ldf(ra), r1 = g.ldf(ra + 4), r2 = g.ldf(ra + 8);
            g.stf(row + 0x10, FPU_SUB_S(FPU_MUL_S(r1, v2), FPU_MUL_S(r2, v1)));
            g.stf(row + 0x18, FPU_SUB_S(FPU_MUL_S(r0, v1), FPU_MUL_S(r1, v0)));
            g.stf(row + 0x14, FPU_SUB_S(FPU_MUL_S(r2, v0), FPU_MUL_S(r0, v2)));
        }
        if (bodyB != 0)
        {
            g.stf(row + 0x20, FPU_NEG_S(v0));
            g.stf(row + 0x24, FPU_NEG_S(v1));
            g.stf(row + 0x28, FPU_NEG_S(v2));
            const float r0 = g.ldf(rb), r1 = g.ldf(rb + 4), r2 = g.ldf(rb + 8);
            g.stf(row + 0x34, FPU_SUB_S(FPU_MUL_S(v2, r0), FPU_MUL_S(v0, r2)));
            g.stf(row + 0x38, FPU_SUB_S(FPU_MUL_S(v0, r1), FPU_MUL_S(v1, r0)));
            g.stf(row + 0x30, FPU_SUB_S(FPU_MUL_S(v1, r2), FPU_MUL_S(v2, r1)));
        }
    };
    auto dotD = [&](uint32_t v) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(d), g.ldf(v)), FPU_MUL_S(g.ldf(d + 4), g.ldf(v + 4))),
                         FPU_MUL_S(g.ldf(d + 8), g.ldf(v + 8)));
    };
    auto addRow = [&]() { call(rdram, ctx, runtime, 0x2B91D8u, {solver, row}); };
    const float tiny = g.ldf(gp - 0x7EA4), noFriction = g.ldf(gp - 0x7EA0), bounceAt = g.ldf(gp - 0x7E9C);
    const float nearAxis = g.ldf(gp - 0x7E98), halfRoot2 = g.ldf(gp - 0x7E94), unbounded = g.ldf(0x6B3A68u);
    if (g.ld32(joint + 0xAC) != 0) // the two velocity buffers' addresses, kept on the stack
    {
        g.st32(at(0x10C), velA);
        g.st32(at(0x110), velB);
    }
    for (uint32_t i = 0; i < g.ld32(joint + 0xAC); g.st32(at(0x108), ++i))
    {
        const uint32_t contact = joint + 0xC + 0x28 * i, surface = g.ld32(contact + 0x10);
        call(rdram, ctx, runtime, 0x3124F4u, {velA, 0, 0xC});
        call(rdram, ctx, runtime, 0x3124F4u, {velB, 0, 0xC});
        const uint32_t flags = surface != 0 ? g.ld32(surface + 0x20) : 0u;
        if (flags & 8)
            continue;
        const uint32_t posA = g.ld32(at(0x100)), posB = g.ld32(at(0x104));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(ra + o, FPU_SUB_S(g.ldf(contact + o), g.ldf(posA + o)));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(rb + o, FPU_SUB_S(g.ldf(contact + o), g.ldf(posB + o)));
        if (bodyA != 0)
            call(rdram, ctx, runtime, 0x2ADF58u, {bodyA, contact, velA});
        if (bodyB != 0)
            call(rdram, ctx, runtime, 0x2ADF58u, {bodyB, contact, velB});
        const uint32_t normal = contact + 0x14;
        const float n0 = g.ldf(normal), n1 = g.ldf(normal + 4), n2 = g.ldf(normal + 8);
        const float normalSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(n0, n0), FPU_MUL_S(n1, n1)), FPU_MUL_S(n2, n2));
        const bool longNormal = !setCC(ctx, FPU_C_LT_S(normalSq, tiny));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(d + o, longNormal ? FPU_NEG_S(g.ldf(normal + o)) : FPU_SUB_S(g.ldf(velA + o), g.ldf(velB + o)));

        // the normal row
        angular(joint);
        const float depth = g.ldf(contact + 0xC);
        g.stf(at(0x40), setCC(ctx, FPU_C_LE_S(depth, 0.0f)) ? depth : 0.0f);
        if (flags & 4)
        {
            g.st32(at(0x48), g.ld32(surface));
            g.st32(at(0x60), g.ld32(surface + 8));
            g.st32(at(0x4C), g.ld32(surface + 4));
        }
        else
        {
            g.st32(at(0x48), 0);
            g.st32(at(0x4C), 0);
            g.stf(at(0x60), noFriction);
        }
        const float bounce = (flags & 0x20) ? g.ldf(surface + 0x18) : g.ldf(joint + 0xC8);
        const float limit = FPU_MUL_S(step, bounceAt);
        const float along = dotD(joint);
        g.stf(at(0x5C), unbounded);
        g.st32(at(0x58), 0);
        g.stf(at(0x54), unbounded);
        g.st32(at(0x50), 0);
        g.stf(at(0x44), setCC(ctx, FPU_C_LT_S(along, limit)) ? FPU_MUL_S(FPU_NEG_S(bounce), along) : 0.0f);
        addRow();
        if (g.ld16(joint + 0xCE) & 1)
            continue;

        // the two friction rows
        for (uint32_t o : {0x40u, 0x60u, 0x44u, 0x4Cu, 0x54u, 0x50u})
            g.st32(at(o), 0);
        const float a0 = g.ldf(joint), a1 = g.ldf(joint + 4), a2 = g.ldf(joint + 8);
        if (flags & 1) // the surface's own direction
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(t1 + o, g.ld32(surface + 0xC + o));
            const float x = g.ldf(t1), y = g.ldf(t1 + 4), z = g.ldf(t1 + 8);
            g.stf(t2, FPU_SUB_S(FPU_MUL_S(y, a2), FPU_MUL_S(z, a1)));
            g.stf(t2 + 8, FPU_SUB_S(FPU_MUL_S(x, a1), FPU_MUL_S(y, a0)));
            g.stf(t2 + 4, FPU_SUB_S(FPU_MUL_S(z, a0), FPU_MUL_S(x, a2)));
        }
        else
        {
            const float d0 = g.ldf(d), d1 = g.ldf(d + 4), d2 = g.ldf(d + 8);
            float e0 = FPU_SUB_S(FPU_MUL_S(a1, d2), FPU_MUL_S(a2, d1));
            float e1 = FPU_SUB_S(FPU_MUL_S(a2, d0), FPU_MUL_S(a0, d2));
            float e2 = FPU_SUB_S(FPU_MUL_S(a0, d1), FPU_MUL_S(a1, d0));
            g.stf(e, e0);
            g.stf(e + 4, e1);
            g.stf(e + 8, e2);
            const float eSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(e0, e0), FPU_MUL_S(e1, e1)), FPU_MUL_S(e2, e2));
            if (setCC(ctx, FPU_C_LT_S(eSq, tiny))) // the axis x a fixed vector instead
            {
                auto fixed = [&]() {
                    return setCC(ctx, FPU_C_LT_S(FPU_ABS_S(g.ldf(joint)), nearAxis)) ? 0x6AE700u : 0x6AE710u;
                };
                const float p = FPU_MUL_S(g.ldf(joint + 4), g.ldf(fixed() + 8));
                g.stf(e, FPU_SUB_S(p, FPU_MUL_S(g.ldf(joint + 8), g.ldf(fixed() + 4))));
                const float q = FPU_MUL_S(g.ldf(joint + 8), g.ldf(fixed()));
                g.stf(e + 4, FPU_SUB_S(q, FPU_MUL_S(g.ldf(joint), g.ldf(fixed() + 8))));
                const float r = FPU_MUL_S(g.ldf(joint), g.ldf(fixed() + 4));
                g.stf(e + 8, FPU_SUB_S(r, FPU_MUL_S(g.ldf(joint + 4), g.ldf(fixed()))));
            }
            e0 = g.ldf(e);
            e1 = g.ldf(e + 4);
            e2 = g.ldf(e + 8);
            const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(e0, e0), FPU_MUL_S(e1, e1)), FPU_MUL_S(e2, e2));
            const float k = FPU_RSQRT_S(1.0f, len2);
            e0 = FPU_MUL_S(e0, k);
            e2 = FPU_MUL_S(e2, k);
            e1 = FPU_MUL_S(e1, k);
            g.stf(e, e0);
            g.stf(e + 8, e2);
            g.stf(e + 4, e1);
            const float f2 = FPU_SUB_S(FPU_MUL_S(e0, a1), FPU_MUL_S(e1, a0));
            const float f0 = FPU_SUB_S(FPU_MUL_S(e1, a2), FPU_MUL_S(e2, a1));
            const float f1 = FPU_SUB_S(FPU_MUL_S(e2, a0), FPU_MUL_S(e0, a2));
            g.stf(f + 8, f2);
            g.stf(f, f0);
            g.stf(f + 4, f1);
            // e and axis x e, turned 45 degrees: (e + f) / sqrt 2 and (e - f) / sqrt 2
            g.stf(t1, FPU_MUL_S(FPU_ADD_S(e0, f0), halfRoot2));
            g.stf(t1 + 4, FPU_MUL_S(FPU_ADD_S(e1, f1), halfRoot2));
            g.stf(t1 + 8, FPU_MUL_S(FPU_ADD_S(e2, f2), halfRoot2));
            g.stf(t2, FPU_MUL_S(FPU_SUB_S(e0, f0), halfRoot2));
            g.stf(t2 + 4, FPU_MUL_S(FPU_SUB_S(e1, f1), halfRoot2));
            g.stf(t2 + 8, FPU_MUL_S(FPU_SUB_S(e2, f2), halfRoot2));
        }
        if (flags & 2)
        {
            g.st32(at(0x48), g.ld32(surface + 0x28));
            g.st32(at(0x5C), g.ld32(surface + 0x24));
        }
        else
        {
            g.st32(at(0x48), 0);
            g.stf(at(0x5C), FPU_MUL_S(FPU_MUL_S(g.ldf(joint + 0xC4), softness), halfRoot2));
        }
        if (flags & 0x10)
            g.stf(at(0x5C), FPU_MUL_S(FPU_MUL_S(g.ldf(surface + 0x1C), softness), halfRoot2));
        g.stf(at(0x58), FPU_NEG_S(g.ldf(at(0x5C))));
        const bool moving = setCC(ctx, FPU_C_LT_S(tiny, normalSq));
        if (moving)
            g.stf(at(0x44), dotD(t1));
        angular(t1);
        addRow();
        if (flags & 2)
        {
            g.st32(at(0x48), g.ld32(surface + 0x30));
            g.st32(at(0x5C), g.ld32(surface + 0x2C));
            g.stf(at(0x58), FPU_NEG_S(g.ldf(surface + 0x2C)));
        }
        if (setCC(ctx, FPU_C_LT_S(tiny, normalSq)))
            g.stf(at(0x44), dotD(t2));
        angular(t2);
        addRow();
    }
    call(rdram, ctx, runtime, 0x2B93E0u, {solver});
    retVoid(ctx);
}
} // namespace fn_002b9620

// ===== 0x2BA138 GetJointBodyFrame (was 002ba138_GetJointBodyFrame.cpp) =====
// 0x2BA138 GetJointBodyFrame (ref, local, outQuat, outFrame, outMatrix): finds the body a joint end refers to (ref: world at +0, u16 slot at
// +4, 0xFFFF = none; the world's slot table +0x10 holds 12-byte entries, body at +4 and static frame at +8). For a body
// the frame is its solver matrix (table at solver+0, 64 bytes each) and its rotation the solver quaternion (solver+0x10)
// with its centre offset (+8); otherwise the static frame (or the world itself unless its type +0x5C has flag 2 at
// +0x40) is turned into a quaternion by 0x293348 with no offset. *outFrame = frame + 0x30; outQuat = rotation * the
// local quaternion (local +0); outMatrix = that rotation as a 3x4 matrix whose origin is the local point (local +0x10)
// less the offset, taken into the frame. Returns the body (0 for none)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ba138 {
PS2X_DECOMP(0x2BA138, GetJointBodyFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t ref = arg(ctx, 0), local = arg(ctx, 1), outQuat = arg(ctx, 2), outFrame = arg(ctx, 3), out = arg(ctx, 4);
    const uint32_t offset = frame.at(0), rot = frame.at(0x20);
    const auto slotEntry = [&](uint32_t slot) { return g.ld32(g.ld32(ref) + 0x10) + slot * 12; };
    const uint32_t slot = g.ld16(ref + 4);
    const uint32_t body = slot != 0xFFFF ? g.ld32(slotEntry(slot) + 4) : 0;
    uint32_t basis;
    if (body != 0)
    {
        const uint32_t index = g.ld32(body + 4);
        basis = g.ld32(g.ld32(g.ld32(body) + 0x10)) + index * 64;
        g.stu64(offset, g.ldu64(body + 8));
        g.st32(offset + 8, g.ld32(body + 0x10));
        const uint32_t q = g.ld32(g.ld32(g.ld32(body) + 0x10) + 0x10) + index * 16;
        const uint64_t q0 = g.ldu64(q), q1 = g.ldu64(q + 8);
        g.stu64(rot, q0);
        g.stu64(rot + 8, q1);
    }
    else
    {
        const uint32_t again = g.ld16(ref + 4);
        if (again != 0xFFFF)
            basis = g.ld32(slotEntry(again) + 8);
        else
        {
            const uint32_t world = g.ld32(ref);
            basis = (g.ld32(g.ld32(world + 0x5C) + 0x40) & 2) ? 0 : world;
        }
        g.st32(offset, 0);
        g.st32(offset + 4, 0);
        g.st32(offset + 8, 0);
        setReg(ctx, 9, ref); // the game still holds ref in t1
        jal(rdram, ctx, runtime, 0x293348u, {rot, basis});
    }
    g.st32(outFrame, basis + 0x30);
    // outQuat = rot * local, written (and local re-read) step by step as the game does
    const float x = g.ldf(rot), y = g.ldf(rot + 4), z = g.ldf(rot + 8), w = g.ldf(rot + 0xC);
    const auto l = [&](int i) { return g.ldf(local + i * 4); };
    const float qw = sub_s(mul_s(w, l(3)), add_s(add_s(mul_s(x, l(0)), mul_s(y, l(1))), mul_s(z, l(2))));
    g.stf(outQuat + 0xC, qw);
    float qx = sub_s(mul_s(y, l(2)), mul_s(z, l(1)));
    g.stf(outQuat, qx);
    float qy = sub_s(mul_s(z, l(0)), mul_s(x, l(2)));
    g.stf(outQuat + 4, qy);
    float qz = sub_s(mul_s(x, l(1)), mul_s(y, l(0)));
    g.stf(outQuat + 8, qz);
    qx = add_s(qx, mul_s(l(0), w)); g.stf(outQuat, qx);
    qy = add_s(qy, mul_s(l(1), w)); g.stf(outQuat + 4, qy);
    qz = add_s(qz, mul_s(l(2), w)); g.stf(outQuat + 8, qz);
    qx = add_s(qx, mul_s(x, l(3))); g.stf(outQuat, qx);
    qy = add_s(qy, mul_s(y, l(3))); g.stf(outQuat + 4, qy);
    qz = add_s(qz, mul_s(z, l(3))); g.stf(outQuat + 8, qz);
    // the rotation matrix of outQuat
    const float xx = mul_s(qx, qx), yy = mul_s(qy, qy), zz = mul_s(qz, qz);
    const float wz = mul_s(qw, qz), yz = mul_s(qy, qz), wx = mul_s(qw, qx), zx = mul_s(qz, qx), wy = mul_s(qw, qy), xy = mul_s(qx, qy);
    g.st32(out + 0x30, 0);
    g.st32(out + 0x34, 0);
    g.st32(out + 0x38, 0);
    g.st32(out + 0xC, 3);
    const uint32_t scratch = frame.at(0x30);
    g.stf(scratch, xx); g.stf(scratch + 4, yy); g.stf(scratch + 8, zz);
    g.stf(scratch + 0x10, yz); g.stf(scratch + 0x14, zx); g.stf(scratch + 0x18, xy);
    g.stf(scratch + 0x20, wx); g.stf(scratch + 0x24, wy); g.stf(scratch + 0x28, wz);
    const auto twice = [](float v) { return add_s(v, v); };
    g.stf(out + 0x28, sub_s(1.0f, twice(add_s(xx, yy))));
    g.stf(out + 0x00, sub_s(1.0f, twice(add_s(yy, zz))));
    g.stf(out + 0x04, twice(add_s(xy, wz)));
    g.stf(out + 0x08, twice(sub_s(zx, wy)));
    g.stf(out + 0x10, twice(sub_s(xy, wz)));
    g.stf(out + 0x14, sub_s(1.0f, twice(add_s(xx, zz))));
    g.stf(out + 0x18, twice(add_s(yz, wx)));
    g.stf(out + 0x20, twice(add_s(zx, wy)));
    g.stf(out + 0x24, twice(sub_s(yz, wx)));
    // the origin: (local point - offset) through the basis' rows, plus its position
    float d[3];
    for (int i = 0; i < 3; ++i)
        d[i] = sub_s(g.ldf(local + 0x10 + i * 4), g.ldf(offset + i * 4));
    for (int i = 0; i < 3; ++i)
        g.stf(frame.at(0x10) + i * 4, d[i]);
    float p[3];
    for (int i = 0; i < 3; ++i)
    {
        p[i] = add_s(add_s(mul_s(d[0], g.ldf(basis + i * 4)), mul_s(d[1], g.ldf(basis + 0x10 + i * 4))), mul_s(d[2], g.ldf(basis + 0x20 + i * 4)));
        g.stf(frame.at(0x60) + i * 4, p[i]);
    }
    float last = 0.0f;
    for (int i = 0; i < 3; ++i)
    {
        last = g.ldf(basis + 0x30 + i * 4);
        g.stf(out + 0x30 + i * 4, add_s(p[i], last));
    }
    ctx->f[0] = last;
    ret(ctx, body);
}
} // namespace fn_002ba138

// ===== 0x2BA520 QuaternionProductHalfMatrix (was 002ba520_QuaternionProductHalfMatrix.cpp) =====
// 0x2BA520 QuaternionProductHalfMatrix (p, q, pq, m): pq = the quaternion product of p and q (x, y, z, w), and m = a 3x4 block of the half pair products
// the solver uses with them (twelve floats, sums of four of the sixteen p[i] * q[j] each, halved); f0 is left as m +8
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ba520 {
PS2X_DECOMP(0x2BA520, QuaternionProductHalfMatrix, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pa = arg(ctx, 0), qa = arg(ctx, 1), pq = arg(ctx, 2), m = arg(ctx, 3);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    float p[4], q[4];
    for (int i = 0; i < 4; ++i)
    {
        p[i] = ld(pa + 4 * i);
        q[i] = ld(qa + 4 * i);
    }
    float P[4][4]; // P[i][j] = p[i] * q[j]
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            P[i][j] = mul_s(p[i], q[j]);
    const float half = fbits(0x3F000000u);
    const float w0 = sub_s(add_s(sub_s(P[3][0], P[0][3]), P[2][1]), P[1][2]);
    const float w1 = add_s(add_s(sub_s(neg_s(P[1][3]), P[2][0]), P[3][1]), P[0][2]);
    const float w2 = add_s(sub_s(sub_s(P[1][0], P[2][3]), P[0][1]), P[3][2]);
    const float w3 = add_s(add_s(add_s(P[3][3], P[0][0]), P[1][1]), P[2][2]);
    const float m0 = mul_s(add_s(sub_s(sub_s(P[0][3], P[3][0]), P[1][2]), P[2][1]), half);
    const float m1 = mul_s(sub_s(add_s(sub_s(P[0][2], P[3][1]), P[1][3]), P[2][0]), half);
    const float m2 = mul_s(add_s(add_s(sub_s(neg_s(P[3][2]), P[0][1]), P[1][0]), P[2][3]), half);
    const float m3 = mul_s(sub_s(sub_s(add_s(P[3][3], P[0][0]), P[2][2]), P[1][1]), half);
    const float m4 = mul_s(add_s(add_s(add_s(P[0][1], P[3][2]), P[2][3]), P[1][0]), half);
    const float m5 = mul_s(sub_s(add_s(sub_s(P[0][2], P[3][1]), P[2][0]), P[1][3]), half);
    const float m6 = mul_s(add_s(sub_s(sub_s(P[1][0], P[2][3]), P[3][2]), P[0][1]), half);
    const float m7 = mul_s(sub_s(add_s(sub_s(P[1][1], P[2][2]), P[3][3]), P[0][0]), half);
    const float m8 = mul_s(add_s(add_s(add_s(P[1][2], P[2][1]), P[3][0]), P[0][3]), half);
    const float m9 = mul_s(add_s(add_s(add_s(P[2][0], P[1][3]), P[0][2]), P[3][1]), half);
    const float m10 = mul_s(sub_s(sub_s(add_s(P[1][2], P[2][1]), P[0][3]), P[3][0]), half);
    const float m11 = mul_s(add_s(sub_s(sub_s(P[2][2], P[1][1]), P[0][0]), P[3][3]), half);
    st(pq + 0xC, w3);
    st(pq + 4, w1);
    st(pq + 8, w2);
    st(pq, w0);
    st(m + 0x2C, m11);
    st(m, m0);
    st(m + 4, m1);
    st(m + 8, m2);
    st(m + 0xC, m3);
    st(m + 0x28, m10);
    const float rest[] = {m4, m5, m6, m7, m8, m9};
    for (uint32_t i = 0; i < 6; ++i)
        st(m + 0x10 + 4 * i, rest[i]);
    ctx->f[0] = m2;
    retVoid(ctx);
}
} // namespace fn_002ba520

// ===== 0x2BA738 BuildJointRows_2BA738 (was 002ba738_BuildJointRows_2BA738.cpp) =====
// 0x2BA738 BuildJointRows_2BA738(solver, joint, f12 rate, f13 step): the constraint rows of a 6-axis joint (its
// settings at joint +0x4C: +0x3C the locked axes, bits 8/0x10/0x20 linear x/y/z, 1/2/4 angular; +0x8C the driven
// ones). GetJointBodyFrame_2BA138 gives each body's frame (A at stack +0x150, B at +0x190, position at +0x30 of
// each) and QuaternionProductHalfMatrix_2BA520 the relative rotation q (+0x230) with its half-angle matrix
// (+0x240). Each row starts as a copy of the template at 0x6AE668 (0x6C bytes) on the stack and goes to
// AddContactRow_2B91D8: locked linear axes (B's frame axes, the offset of A's anchor in B's frame as the error),
// locked angular x and swing y/z, a linear limit along the anchor offset (NormalizeOrUp_2B4830, limits +0x44 /
// +0x58), soft linear springs (+0x70 targets, +0x90/+0x94 stiffness and damping), angular motors towards the
// target orientation (joint +0x60) and spin (joint +0x8C), a twist limit and a swing cone limit. Spring rows get
// compliance and mixing from the stiffness/damping pair and the constants at gp-0x7E90...-0x7E0C. A joint giving
// no row gets one empty row. Ends with FinishSolverBlock_2B93E0 (its v0). The solver's pair list (solver +0xAC,
// +0xB8, +0xBC at index +0xF8) gets the bodies' ids (-1 for none). All the game's stack temporaries are kept.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002ba738 {
PS2X_DECOMP(0x2BA738, BuildJointRows_2BA738, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t solver = arg(ctx, 0), joint = arg(ctx, 1);
    const float rate = ctx->f[12], step = ctx->f[13];
    const float stepRate = FPU_MUL_S(step, rate);
    const Frame frame(ctx, 0x560);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto params = [&]() { return g.ld32(joint + 0x4C); };
    auto gpf = [&](int32_t off) { return g.ldf(reg(ctx, 28) + static_cast<uint32_t>(off)); };
    const float kMax = g.ldf(0x6B3A6Cu), kMin = g.ldf(0x6B3A70u); // +FLT_MAX / -FLT_MAX
    struct V3 { float x, y, z; };
    auto ld3 = [&](uint32_t a) { return V3{g.ldf(a), g.ldf(a + 4), g.ldf(a + 8)}; };
    auto st3 = [&](uint32_t a, const V3 &v) { g.stf(a, v.x); g.stf(a + 4, v.y); g.stf(a + 8, v.z); };
    auto neg3 = [&](uint32_t to, uint32_t from) { st3(to, {FPU_NEG_S(g.ldf(from)), FPU_NEG_S(g.ldf(from + 4)), FPU_NEG_S(g.ldf(from + 8))}); };
    auto copy3 = [&](uint32_t to, uint32_t from) { for (uint32_t k = 0; k < 12; k += 4) g.st32(to + k, g.ld32(from + k)); };
    auto cross = [&](const V3 &a, const V3 &b) {
        return V3{FPU_SUB_S(FPU_MUL_S(a.y, b.z), FPU_MUL_S(a.z, b.y)), FPU_SUB_S(FPU_MUL_S(a.z, b.x), FPU_MUL_S(a.x, b.z)),
                  FPU_SUB_S(FPU_MUL_S(a.x, b.y), FPU_MUL_S(a.y, b.x))};
    };
    auto dot = [&](const V3 &a, const V3 &b) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(a.x, b.x), FPU_MUL_S(a.y, b.y)), FPU_MUL_S(a.z, b.z));
    };
    auto newRow = [&](uint32_t row) { for (uint32_t o = 0; o < 0x6C; o += 4) g.st32(row + o, g.ld32(0x6AE668u + o)); };
    auto addRow = [&](uint32_t row) { call(rdram, ctx, runtime, 0x2B91D8u, {solver, row}); };
    uint32_t rows = 0;
    // a spring row's compliance (+0x48), mixing (+0x60) and spring term (+0x4C) from stiffness k at params +stiff and
    // damping at +stiff+4, with the constants at gp+limit / gp+scale / gp+mix; false (no row) without a spring
    auto spring = [&](uint32_t row, float zero, uint32_t stiff, int32_t limit, int32_t scale, int32_t mix) {
        const float k = g.ldf(params() + stiff);
        const float denom = FPU_ADD_S(FPU_MUL_S(step, k), g.ldf(params() + stiff + 4));
        if (!setCC(ctx, FPU_C_LT_S(zero, denom)))
            return false;
        const float inv = FPU_DIV_S(1.0f, denom);
        float compliance = FPU_MUL_S(stepRate, gpf(limit));
        compliance = setCC(ctx, FPU_C_LT_S(inv, compliance)) ? FPU_MUL_S(stepRate, gpf(scale)) : FPU_SUB_S(inv, stepRate);
        g.stf(row + 0x48, compliance);
        g.stf(row + 0x60, gpf(mix));
        g.stf(row + 0x4C, FPU_MUL_S(FPU_MUL_S(inv, step), g.ldf(params() + stiff)));
        return true;
    };
    // a rotation matrix from quaternion q (x, y, z, w) with the game's products at +products: xx yy zz _ yz zx xy _
    // wx wy wz
    auto quatMatrix = [&](float x, float y, float z, float w, uint32_t m, uint32_t products) {
        const float xx = FPU_MUL_S(x, x), yy = FPU_MUL_S(y, y), zz = FPU_MUL_S(z, z);
        const float yz = FPU_MUL_S(y, z), zx = FPU_MUL_S(z, x), xy = FPU_MUL_S(x, y);
        const float wx = FPU_MUL_S(w, x), wy = FPU_MUL_S(w, y), wz = FPU_MUL_S(w, z);
        const float pr[12] = {xx, yy, zz, 0, yz, zx, xy, 0, wx, wy, wz, 0};
        for (uint32_t i = 0; i < 12; ++i)
            if ((i & 3) != 3)
                g.stf(products + 4 * i, pr[i]);
        auto twice = [&](float v) { return FPU_ADD_S(v, v); };
        g.stf(m + 0x00, FPU_SUB_S(1.0f, twice(FPU_ADD_S(yy, zz))));
        g.stf(m + 0x04, twice(FPU_ADD_S(xy, wz)));
        g.stf(m + 0x08, twice(FPU_SUB_S(zx, wy)));
        g.st32(m + 0x0C, 3);
        g.stf(m + 0x10, twice(FPU_SUB_S(xy, wz)));
        g.stf(m + 0x14, FPU_SUB_S(1.0f, twice(FPU_ADD_S(xx, zz))));
        g.stf(m + 0x18, twice(FPU_ADD_S(yz, wx)));
        g.stf(m + 0x20, twice(FPU_ADD_S(zx, wy)));
        g.stf(m + 0x24, twice(FPU_SUB_S(yz, wx)));
        g.stf(m + 0x28, FPU_SUB_S(1.0f, twice(FPU_ADD_S(xx, yy))));
    };

    // the bodies' frames, the anchor offsets and the relative rotation
    setReg(ctx, 8, at(0x150));
    call(rdram, ctx, runtime, 0x2BA138u, {joint + 0x50, params() + 4, at(0x210), at(0x440)});
    const uint32_t bodyA = reg(ctx, 2);
    g.stf(at(0x44C), 0.0f);
    setReg(ctx, 8, at(0x190));
    call(rdram, ctx, runtime, 0x2BA138u, {joint + 0x58, params() + 0x20, at(0x220), at(0x444)});
    const uint32_t bodyB = reg(ctx, 2);
    g.stf(at(0x448), 0.0f);
    g.st32(at(0x450), g.ld32(at(0x44C)));
    g.st32(at(0x454), g.ld32(at(0x44C)));
    {
        const V3 anchor = ld3(at(0x180)), a = ld3(g.ld32(at(0x440))), b = ld3(g.ld32(at(0x444))), other = ld3(at(0x1C0));
        st3(at(0x280), {FPU_SUB_S(anchor.x, a.x), FPU_SUB_S(anchor.y, a.y), FPU_SUB_S(anchor.z, a.z)});
        st3(at(0x290), {FPU_SUB_S(anchor.x, b.x), FPU_SUB_S(anchor.y, b.y), FPU_SUB_S(anchor.z, b.z)});
        st3(at(0x270), {FPU_SUB_S(anchor.x, other.x), FPU_SUB_S(anchor.y, other.y), FPU_SUB_S(anchor.z, other.z)});
    }
    {
        const uint32_t ids = g.ld32(solver + 0xAC);
        g.st32(g.ld32(solver + 0xB8) + 4 * g.ld32(solver + 0xF8), 0);
        g.st32(solver + 0xBC, g.ld32(solver + 0xBC) + 1);
        const uint32_t pair = ids + 8 * g.ld32(solver + 0xF8);
        g.st32(pair, bodyA != 0 ? static_cast<uint32_t>(static_cast<int16_t>(g.ld16(bodyA + 0x20))) : 0xFFFFFFFFu);
        const uint32_t pair2 = g.ld32(solver + 0xAC) + 8 * g.ld32(solver + 0xF8);
        g.st32(pair2 + 4, bodyB != 0 ? static_cast<uint32_t>(static_cast<int16_t>(g.ld16(bodyB + 0x20))) : 0xFFFFFFFFu);
    }
    call(rdram, ctx, runtime, 0x2BA520u, {at(0x210), at(0x220), at(0x230), at(0x240)});
    const float qx = g.ldf(at(0x230)), qy = g.ldf(at(0x234)), qz = g.ldf(at(0x238)), qw = g.ldf(at(0x23C));
    quatMatrix(qx, qy, qz, qw, at(0x1D0), at(0x2C0));
    {
        const V3 offset = ld3(at(0x270));
        g.stf(at(0x200), dot(offset, ld3(at(0x190))));
        g.stf(at(0x208), dot(offset, ld3(at(0x1B0))));
        g.stf(at(0x204), dot(offset, ld3(at(0x1A0))));
    }
    g.st32(at(0x45C), at(0x2B0));
    g.st32(at(0x458), at(0x270));
    const uint32_t row = at(0), row2 = at(0x70), row3 = at(0xE0);
    auto hardLimits = [&](uint32_t r, int32_t mix) {
        g.stf(r + 0x5C, kMax);
        g.stf(r + 0x58, kMin);
        g.stf(r + 0x54, kMax);
        g.stf(r + 0x50, kMin);
        g.st32(r + 0x48, 0);
        g.st32(r + 0x4C, 0);
        g.stf(r + 0x60, gpf(mix));
    };
    // locked linear axes: along B's frame axes, the error is the anchor offset in B's frame
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (!(g.ld32(params() + 0x3C) & (8u << i)))
            continue;
        newRow(row);
        const uint32_t axisAt = at(0x190 + 16 * i);
        g.stf(row + 0x40, FPU_NEG_S(g.ldf(at(0x200) + 4 * i)));
        if (bodyA != 0)
        {
            neg3(row, axisAt);
            st3(at(0x2A0), cross(ld3(axisAt), ld3(at(0x280))));
            copy3(row + 0x10, at(0x2A0));
        }
        if (bodyB != 0)
        {
            copy3(row + 0x20, axisAt);
            st3(at(0x2A0), cross(ld3(at(0x290)), ld3(axisAt)));
            copy3(row + 0x30, at(0x2A0));
        }
        hardLimits(row, -0x7E90);
        ++rows;
        addRow(row);
    }
    // locked twist (angular x)
    if (g.ld32(params() + 0x3C) & 1)
    {
        newRow(row);
        g.stf(row + 0x40, FPU_NEG_S(qx));
        if (bodyA != 0)
            copy3(row + 0x10, at(0x24C));
        if (bodyB != 0)
            neg3(row + 0x30, at(0x24C));
        hardLimits(row, -0x7E8C);
        ++rows;
        addRow(row);
    }
    // locked swing: y (2), z (4) or both (6)
    const uint32_t swingLocks = g.ld32(params() + 0x3C) & 6;
    if (swingLocks == 2 || swingLocks == 4)
    {
        newRow(row);
        const uint32_t bAxis = swingLocks == 2 ? at(0x1A0) : at(0x1B0);
        g.stf(row + 0x40, g.ldf(swingLocks == 2 ? at(0x1E0) : at(0x1F0)));
        const V3 c = cross(ld3(at(0x150)), ld3(bAxis));
        g.stf(at(0x2A0), c.x);
        g.stf(at(0x2A8), c.z);
        g.stf(at(0x2A4), c.y);
        if (bodyA != 0)
            copy3(row + 0x10, at(0x2A0));
        if (bodyB != 0)
            neg3(row + 0x30, at(0x2A0));
        hardLimits(row, -0x7E88);
        ++rows;
        addRow(row);
    }
    else if (swingLocks == 6)
    {
        newRow(row);
        newRow(row2);
        g.stf(row + 0x40, FPU_NEG_S(qy));
        g.stf(row2 + 0x40, FPU_NEG_S(qz));
        if (bodyA != 0)
        {
            copy3(row + 0x10, at(0x258));
            copy3(row2 + 0x10, at(0x264));
        }
        if (bodyB != 0)
        {
            neg3(row + 0x30, at(0x258));
            neg3(row2 + 0x30, at(0x264));
        }
        hardLimits(row, -0x7E84);
        hardLimits(row2, -0x7E84);
        rows += 2;
        addRow(row);
        addRow(row2);
    }
    // a linear limit along the anchor offset: 2 past the upper end (+0x44), 1 past the lower (+0x58)
    call(rdram, ctx, runtime, 0x2B4830u, {at(0x2B0), at(0x270)});
    const float along = ctx->f[0];
    float past = 0.0f;
    uint32_t limitSide = 0;
    {
        const uint32_t p = params();
        if (g.ld32(p + 0x40) & 0x38)
        {
            past = FPU_SUB_S(along, g.ldf(p + 0x44));
            if (setCC(ctx, FPU_C_LT_S(0.0f, past)))
                limitSide = 2;
        }
        if (limitSide == 0 && (g.ld32(p + 0x54) & 0x38))
        {
            past = FPU_SUB_S(along, g.ldf(p + 0x58));
            if (setCC(ctx, FPU_C_LT_S(0.0f, past)))
                limitSide = 1;
        }
    }
    if (limitSide != 0)
    {
        newRow(row);
        g.stf(row + 0x40, FPU_NEG_S(past));
        const V3 axis = ld3(at(0x2B0));
        const V3 c1 = cross(ld3(at(0x280)), axis), c2 = cross(ld3(at(0x290)), axis);
        st3(at(0x2F0), c1);
        st3(at(0x300), c2);
        if (bodyA != 0)
        {
            st3(row, {FPU_NEG_S(axis.x), FPU_NEG_S(axis.y), FPU_NEG_S(axis.z)});
            st3(row + 0x10, {FPU_NEG_S(c1.x), FPU_NEG_S(c1.y), FPU_NEG_S(c1.z)});
        }
        if (bodyB != 0)
        {
            copy3(row + 0x20, at(0x2B0));
            copy3(row + 0x30, at(0x300));
        }
        // past the upper end with the lower one also on: the bounce term
        g.st32(row + 0x58, 0);
        if (limitSide == 2)
        {
            const uint32_t p = params();
            if (g.ld32(p + 0x54) & 0x38)
            {
                const float lower = g.ldf(p + 0x58);
                if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_SUB_S(along, lower))) &&
                    !setCC(ctx, FPU_C_EQ_S(g.ldf(p + 0x68), kMax)))
                    g.stf(row + 0x58, FPU_MUL_S(g.ldf(p + 0x68), FPU_SUB_S(g.ldf(p + 0x44), lower)));
            }
        }
        g.st32(row + 0x50, 0);
        g.stf(row + 0x54, kMax);
        g.stf(row + 0x5C, kMax);
        if (limitSide != 1)
        {
            g.stf(row + 0x60, gpf(-0x7E74));
            ++rows;
            addRow(row);
        }
        else if (spring(row, g.ldf(row + 0x50), 0x68, -0x7E80, -0x7E7C, -0x7E78))
        {
            ++rows;
            addRow(row);
        }
    }
    // soft linear axes: towards the targets at params +0x70 (bit i), with the velocity target +0x7C (bit i << 8)
    // and force limit +0x98 (bit i << 16)
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t bit = 8u << i;
        if (g.ld32(params() + 0x3C) & bit)
            continue;
        const uint32_t mode = g.ld32(params() + 0x8C);
        if (!(mode & (bit << 8 | bit)))
            continue;
        newRow(row);
        if (mode & bit)
            g.stf(row + 0x40, FPU_SUB_S(g.ldf(joint + 0x70 + 4 * i), g.ldf(at(0x200) + 4 * i)));
        if (mode & bit << 8)
            g.stf(row + 0x44, FPU_NEG_S(g.ldf(joint + 0x7C + 4 * i)));
        if (mode & bit << 16)
        {
            g.stf(row + 0x5C, g.ldf(params() + 0x98));
            g.stf(row + 0x58, FPU_NEG_S(g.ldf(params() + 0x98)));
        }
        else
        {
            g.stf(row + 0x5C, kMax);
            g.stf(row + 0x58, kMin);
        }
        const uint32_t axisAt = at(0x190 + 16 * i);
        if (bodyA != 0)
        {
            neg3(row, axisAt);
            st3(row + 0x10, cross(ld3(axisAt), ld3(at(0x280))));
        }
        if (bodyB != 0)
        {
            copy3(row + 0x20, axisAt);
            st3(row + 0x30, cross(ld3(at(0x290)), ld3(axisAt)));
        }
        if (spring(row, 0.0f, 0x90, -0x7E70, -0x7E6C, -0x7E68))
        {
            ++rows;
            addRow(row);
        }
    }
    // angular motors (params +0x8C bits 1/2/4 target angle, 0x100/0x200/0x400 target spin, 0x10000.. force limit)
    const float tx = g.ldf(joint + 0x60), ty = g.ldf(joint + 0x64), tz = g.ldf(joint + 0x68), tw = g.ldf(joint + 0x6C);
    const uint32_t spinAt = at(0x310); // half the target spin times the target quaternion (x, y, z, w)
    bool motorsDone = !(g.ld32(params() + 0x8C) & 0x707);
    if (!motorsDone)
    {
        const float wx = g.ldf(joint + 0x8C), wy = g.ldf(joint + 0x90), wz = g.ldf(joint + 0x94);
        g.stf(spinAt + 0xC, FPU_MUL_S(FPU_SUB_S(FPU_SUB_S(FPU_MUL_S(FPU_NEG_S(tx), wx), FPU_MUL_S(ty, wy)), FPU_MUL_S(tz, wz)), 0.5f));
        g.stf(spinAt + 0x0, FPU_MUL_S(FPU_SUB_S(FPU_ADD_S(FPU_MUL_S(tw, wx), FPU_MUL_S(tz, wy)), FPU_MUL_S(ty, wz)), 0.5f));
        g.stf(spinAt + 0x8, FPU_MUL_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(ty, wx), FPU_MUL_S(tx, wy)), FPU_MUL_S(tw, wz)), 0.5f));
        g.stf(spinAt + 0x4, FPU_MUL_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(FPU_NEG_S(tz), wx), FPU_MUL_S(tw, wy)), FPU_MUL_S(tx, wz)), 0.5f));
    }
    const float hx = g.ldf(spinAt), hy = g.ldf(spinAt + 4), hz = g.ldf(spinAt + 8), hw = g.ldf(spinAt + 0xC);
    if (!motorsDone && !(g.ld32(params() + 0x3C) & 7) && (g.ld32(params() + 0x8C) & 0x7000000))
    {
        // all three angular axes free: one row per axis through the half-angle matrix
        motorsDone = true;
        g.stf(at(0x32C), FPU_SUB_S(FPU_MUL_S(qw, tw), FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(qx, tx), FPU_MUL_S(qy, ty)), FPU_MUL_S(qz, tz))));
        g.stf(at(0x320), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qy, tz), FPU_MUL_S(qz, ty)), FPU_MUL_S(tx, qw)), FPU_MUL_S(qx, tw)));
        g.stf(at(0x324), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qz, tx), FPU_MUL_S(qx, tz)), FPU_MUL_S(ty, qw)), FPU_MUL_S(qy, tw)));
        g.stf(at(0x328), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qx, ty), FPU_MUL_S(qy, tx)), FPU_MUL_S(tz, qw)), FPU_MUL_S(qz, tw)));
        g.stf(at(0x36C), FPU_SUB_S(FPU_MUL_S(qw, hw), FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(qx, hx), FPU_MUL_S(qy, hy)), FPU_MUL_S(qz, hz))));
        g.stf(at(0x360), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qy, hz), FPU_MUL_S(qz, hy)), FPU_MUL_S(hx, qw)), FPU_MUL_S(qx, hw)));
        g.stf(at(0x368), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qx, hy), FPU_MUL_S(qy, hx)), FPU_MUL_S(hz, qw)), FPU_MUL_S(qz, hw)));
        g.stf(at(0x364), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qz, hx), FPU_MUL_S(qx, hz)), FPU_MUL_S(hy, qw)), FPU_MUL_S(qy, hw)));
        for (uint32_t k = 0; k < 12; k += 4)
        {
            const float a = g.ldf(at(0x240) + k), b = g.ldf(at(0x24C) + k), c = g.ldf(at(0x258) + k), d = g.ldf(at(0x264) + k);
            g.stf(at(0x330) + k, FPU_SUB_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(tx, a), FPU_MUL_S(tw, b)), FPU_MUL_S(tz, c)), FPU_MUL_S(ty, d)));
            g.stf(at(0x33C) + k, FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(ty, a), FPU_MUL_S(tz, b)), FPU_MUL_S(tw, c)), FPU_MUL_S(tx, d)));
            g.stf(at(0x348) + k, FPU_ADD_S(FPU_SUB_S(FPU_ADD_S(FPU_MUL_S(tz, a), FPU_MUL_S(ty, b)), FPU_MUL_S(tx, c)), FPU_MUL_S(tw, d)));
        }
        const uint32_t three[3] = {row, row2, row3};
        for (const uint32_t r : three)
            newRow(r);
        const uint32_t mode = g.ld32(params() + 0x8C);
        if (mode & 7)
            for (uint32_t i = 0; i < 3; ++i)
                g.stf(three[i] + 0x40, FPU_NEG_S(g.ldf(at(0x320) + 4 * i)));
        if (g.ld32(params() + 0x8C) & 0x700)
            for (uint32_t i = 0; i < 3; ++i)
                g.st32(three[i] + 0x44, g.ld32(at(0x360) + 4 * i));
        for (uint32_t i = 0; i < 3; ++i)
        {
            const uint32_t p = params();
            if (g.ld32(p + 0x8C) & 0x70000)
            {
                g.stf(three[i] + 0x58, FPU_NEG_S(g.ldf(p + 0xB0)));
                g.stf(three[i] + 0x5C, g.ldf(p + 0xB0));
            }
            else
            {
                g.stf(three[i] + 0x58, kMin);
                g.stf(three[i] + 0x5C, kMax);
            }
            g.st32(three[i] + 0x50, 0);
            g.st32(three[i] + 0x54, 0);
            if (bodyA != 0)
                copy3(three[i] + 0x10, at(0x330) + 12 * i);
            if (bodyB != 0)
                neg3(three[i] + 0x30, at(0x330) + 12 * i);
        }
        const float k = g.ldf(params() + 0xA8);
        const float denom = FPU_ADD_S(FPU_MUL_S(step, k), g.ldf(params() + 0xAC));
        if (setCC(ctx, FPU_C_LT_S(0.0f, denom)))
        {
            const float inv = FPU_DIV_S(1.0f, denom);
            float compliance = FPU_MUL_S(stepRate, gpf(-0x7E64));
            compliance = setCC(ctx, FPU_C_LT_S(inv, compliance)) ? FPU_MUL_S(stepRate, gpf(-0x7E60)) : FPU_SUB_S(inv, stepRate);
            const float term = FPU_MUL_S(FPU_MUL_S(inv, step), g.ldf(params() + 0xA8));
            for (const uint32_t r : three)
            {
                g.stf(r + 0x48, compliance);
                g.stf(r + 0x60, gpf(-0x7E5C));
                g.stf(r + 0x4C, term);
            }
            rows += 3;
            for (const uint32_t r : three)
                addRow(r);
        }
    }
    if (!motorsDone)
    {
        const float r00 = g.ldf(at(0x1D0));
        // twist (angular x) when not locked
        if (!(g.ld32(params() + 0x3C) & 1) && (g.ld32(params() + 0x8C) & 0x101))
        {
            const float halfCos = FPU_DIV_S(1.0f, FPU_SQRT_S(FPU_MUL_S(FPU_ADD_S(r00, 1.0f), 0.5f)));
            const float targetLen = FPU_DIV_S(1.0f, FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(tw, tw), FPU_MUL_S(tx, tx))));
            const float scale = FPU_MUL_S(halfCos, targetLen);
            const float sinPart = FPU_MUL_S(scale, FPU_SUB_S(FPU_MUL_S(tw, qw), FPU_MUL_S(tx, qx)));
            const float f5 = FPU_MUL_S(sinPart, halfCos), f7 = FPU_NEG_S(sinPart);
            newRow(row);
            if (g.ld32(params() + 0x8C) & 1)
                g.stf(row + 0x40, FPU_MUL_S(scale, FPU_ADD_S(FPU_MUL_S(tx, qw), FPU_MUL_S(tw, qx))));
            if (g.ld32(params() + 0x8C) & 0x100)
                g.stf(row + 0x44, FPU_MUL_S(FPU_MUL_S(f7, targetLen), FPU_SUB_S(FPU_MUL_S(tw, hx), FPU_MUL_S(tx, hw))));
            if (g.ld32(params() + 0x8C) & 0x10000)
            {
                g.stf(row + 0x58, FPU_NEG_S(g.ldf(params() + 0xA4)));
                g.stf(row + 0x5C, g.ldf(params() + 0xA4));
            }
            else
            {
                g.stf(row + 0x58, kMin);
                g.stf(row + 0x5C, kMax);
            }
            g.st32(row + 0x50, 0);
            g.st32(row + 0x54, 0);
            const float ka = FPU_MUL_S(f5, qx), kb = FPU_MUL_S(FPU_MUL_S(f7, halfCos), qw);
            const V3 a = ld3(at(0x240)), b = ld3(at(0x24C));
            g.stf(at(0x2A0), FPU_ADD_S(FPU_MUL_S(a.x, ka), FPU_MUL_S(b.x, kb)));
            g.stf(at(0x2A8), FPU_ADD_S(FPU_MUL_S(a.z, ka), FPU_MUL_S(b.z, kb)));
            g.stf(at(0x2A4), FPU_ADD_S(FPU_MUL_S(a.y, ka), FPU_MUL_S(b.y, kb)));
            if (bodyA != 0)
                copy3(row + 0x10, at(0x2A0));
            if (bodyB != 0)
                neg3(row + 0x30, at(0x2A0));
            if (spring(row, 0.0f, 0x9C, -0x7E58, -0x7E54, -0x7E50))
            {
                ++rows;
                addRow(row);
            }
        }
        // swing (angular y / z) when not locked
        const uint32_t freeSwing = ~(g.ld32(params() + 0x3C) & 6);
        if (g.ld32(params() + 0x8C) & 0x606)
        {
            const float r00b = g.ldf(at(0x1D0));
            const float c1 = FPU_ADD_S(r00b, 1.0f);
            const float twiceC1 = FPU_ADD_S(c1, c1);
            const float t4 = FPU_MUL_S(FPU_ADD_S(FPU_MUL_S(tw, tw), FPU_MUL_S(tx, tx)), 4.0f);
            const float rootC = FPU_SQRT_S(twiceC1), rootT = FPU_SQRT_S(t4);
            const float halfT = FPU_MUL_S(t4, 0.5f);
            const float swingScale = FPU_DIV_S(1.0f, FPU_ADD_S(c1, rootC));
            const float targetScale = FPU_DIV_S(1.0f, FPU_ADD_S(halfT, rootT));
            const float swingRate = FPU_DIV_S(FPU_ADD_S(rootC, 1.0f),
                                              FPU_MUL_S(c1, FPU_ADD_S(FPU_ADD_S(twiceC1, twiceC1), FPU_MUL_S(FPU_ADD_S(r00b, 3.0f), rootC))));
            const float targetRate = FPU_DIV_S(FPU_ADD_S(rootT, 1.0f),
                                               FPU_MUL_S(t4, FPU_MUL_S(FPU_ADD_S(FPU_ADD_S(t4, t4), FPU_MUL_S(FPU_ADD_S(halfT, 2.0f), rootT)), 0.5f)));
            const uint32_t target = at(0x3B0);
            quatMatrix(tx, ty, tz, tw, target, at(0x3F0));
            g.st32(at(0x3E0), 0);
            g.st32(at(0x3E4), 0);
            g.st32(at(0x3E8), 0);
            st3(at(0x3A0), cross(ld3(joint + 0x8C), V3{g.ldf(target), g.ldf(target + 4), g.ldf(target + 8)}));
            const V3 a0 = ld3(at(0x150));
            st3(at(0x370), cross(a0, ld3(at(0x190))));
            st3(at(0x380), cross(a0, ld3(at(0x1A0))));
            st3(at(0x390), cross(a0, ld3(at(0x1B0))));
            // one swing row: axis 1 (y) or 2 (z)
            auto swingRow = [&](uint32_t axis, int32_t threshold, int32_t limit, int32_t scale, int32_t mix) {
                if (!setCC(ctx, FPU_C_LT_S(gpf(threshold), twiceC1)))
                    return;
                newRow(row);
                const float rAxis = g.ldf(at(0x1D0) + 0x10 * axis);
                const float tAxis = g.ldf(target + 4 * axis);
                if (g.ld32(params() + 0x8C) & (1u << axis))
                    g.stf(row + 0x40, FPU_SUB_S(FPU_MUL_S(rAxis, swingScale), FPU_MUL_S(tAxis, targetScale)));
                {
                    const float spin = FPU_MUL_S(FPU_MUL_S(g.ldf(at(0x3A0)), g.ldf(target + 4 * axis)), targetRate);
                    const float value = FPU_SUB_S(FPU_MUL_S(g.ldf(at(0x3A0) + 4 * axis), targetScale), spin);
                    if (g.ld32(params() + 0x8C) & (0x100u << axis))
                        g.stf(row + 0x44, value);
                }
                const uint32_t vAt = at(0x370) + 0x10 * axis;
                const float k = FPU_MUL_S(g.ldf(at(0x1D0) + 0x10 * axis), swingRate);
                const V3 base = ld3(at(0x370)), v = ld3(vAt);
                g.stf(vAt, FPU_ADD_S(FPU_MUL_S(v.x, swingScale), FPU_MUL_S(base.x, k)));
                g.stf(vAt + 8, FPU_ADD_S(FPU_MUL_S(v.z, swingScale), FPU_MUL_S(base.z, k)));
                g.stf(vAt + 4, FPU_ADD_S(FPU_MUL_S(v.y, swingScale), FPU_MUL_S(base.y, k)));
                if (bodyA != 0)
                    copy3(row + 0x10, vAt);
                if (bodyB != 0)
                    neg3(row + 0x30, vAt);
                const uint32_t p = params();
                if (g.ld32(p + 0x8C) & (0x10000u << axis))
                {
                    g.stf(row + 0x58, FPU_NEG_S(g.ldf(p + 0xB0)));
                    g.stf(row + 0x5C, g.ldf(p + 0xB0));
                }
                else
                {
                    g.stf(row + 0x58, kMin);
                    g.stf(row + 0x5C, kMax);
                }
                g.st32(row + 0x50, 0);
                g.st32(row + 0x54, 0);
                if (spring(row, g.ldf(row + 0x50), 0xA8, limit, scale, mix))
                {
                    ++rows;
                    addRow(row);
                }
            };
            if (freeSwing & 2)
                swingRow(1, -0x7E4C, -0x7E48, -0x7E44, -0x7E40);
            if (freeSwing & 4)
                swingRow(2, -0x7E3C, -0x7E38, -0x7E34, -0x7E30);
        }
    }
    // twist limit: params +0x48 / +0x5C (the cosines of the limits), on with bit 1 of +0x40 / +0x54
    {
        const uint32_t p = params();
        const float upper = g.ldf(p + 0x48), lower = g.ldf(p + 0x5C);
        const float lower2 = FPU_MUL_S(lower, lower), upper2 = FPU_MUL_S(upper, upper);
        float past = 0.0f;
        uint32_t side = 0;
        if (g.ld32(p + 0x40) & 1)
        {
            past = FPU_ADD_S(FPU_MUL_S(FPU_MUL_S(FPU_NEG_S(FPU_SUB_S(1.0f, upper2)), qw), qw), FPU_MUL_S(FPU_MUL_S(upper2, qx), qx));
            if (setCC(ctx, FPU_C_LT_S(0.0f, past)))
                side = 2;
        }
        if (side == 0 && (g.ld32(p + 0x54) & 1))
        {
            past = FPU_ADD_S(FPU_MUL_S(FPU_MUL_S(FPU_NEG_S(FPU_SUB_S(1.0f, lower2)), qw), qw), FPU_MUL_S(FPU_MUL_S(lower2, qx), qx));
            if (setCC(ctx, FPU_C_LT_S(0.0f, past)))
                side = 1;
        }
        if (side != 0)
        {
            const float c2 = side == 2 ? upper2 : lower2;
            newRow(row);
            const float twice = FPU_ADD_S(FPU_SUB_S(1.0f, c2), FPU_SUB_S(1.0f, c2));
            g.stf(row + 0x40, past);
            const float ka = FPU_MUL_S(twice, qw), kb = FPU_MUL_S(c2, FPU_MUL_S(qx, -2.0f));
            const V3 a = ld3(at(0x240)), b = ld3(at(0x24C));
            g.stf(at(0x2A8), FPU_ADD_S(FPU_MUL_S(a.z, ka), FPU_MUL_S(b.z, kb)));
            g.stf(at(0x2A0), FPU_ADD_S(FPU_MUL_S(a.x, ka), FPU_MUL_S(b.x, kb)));
            g.stf(at(0x2A4), FPU_ADD_S(FPU_MUL_S(a.y, ka), FPU_MUL_S(b.y, kb)));
            if (bodyA != 0)
                copy3(row + 0x10, at(0x2A0));
            if (bodyB != 0)
                neg3(row + 0x30, at(0x2A0));
            g.st32(row + 0x5C, 0);
            g.stf(row + 0x58, kMin);
            if (side != 1)
            {
                g.stf(row + 0x50, kMin);
                g.stf(row + 0x60, gpf(-0x7E20));
                g.st32(row + 0x54, 0);
                ++rows;
                addRow(row);
            }
            else if (spring(row, g.ldf(row + 0x5C), 0x74, -0x7E2C, -0x7E28, -0x7E24))
            {
                g.st32(row + 0x50, 0);
                g.st32(row + 0x54, 0);
                ++rows;
                addRow(row);
            }
        }
    }
    // swing cone limit: the cone's half-angle tangents from params +0x4C/+0x50 (upper, on with bits 6 of +0x40) and
    // +0x60/+0x64 (lower, bits 6 of +0x54), each at most gp-0x7E1C
    {
        const uint32_t p = params();
        const float cap = gpf(-0x7E1C);
        const float lowY = FPU_MIN_S(g.ldf(p + 0x60), cap), lowZ = FPU_MIN_S(g.ldf(p + 0x64), cap);
        const float upY = FPU_MIN_S(g.ldf(p + 0x4C), cap), upZ = FPU_MIN_S(g.ldf(p + 0x50), cap);
        const float twistLen = FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(qw, qw), FPU_MUL_S(qx, qx)));
        const float swingLen = FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(qy, qy), FPU_MUL_S(qz, qz)));
        const float r10 = g.ldf(at(0x1E0)), r20 = g.ldf(at(0x1F0));
        const float upYk = FPU_DIV_S(FPU_MUL_S(r10, FPU_ADD_S(upY, 1.0f)), FPU_SUB_S(1.0f, upY));
        const float lowYk = FPU_DIV_S(FPU_MUL_S(r10, FPU_ADD_S(lowY, 1.0f)), FPU_SUB_S(1.0f, lowY));
        const float lowZk = FPU_DIV_S(FPU_MUL_S(r20, FPU_ADD_S(lowZ, 1.0f)), FPU_SUB_S(1.0f, lowZ));
        const float upZk = FPU_DIV_S(FPU_MUL_S(r20, FPU_ADD_S(upZ, 1.0f)), FPU_SUB_S(1.0f, upZ));
        const float twistLen1 = FPU_ADD_S(twistLen, 1.0f);
        const float swing2 = FPU_MUL_S(FPU_ADD_S(swingLen, swingLen), twistLen);
        const float bound = FPU_MUL_S(FPU_ADD_S(twistLen, twistLen), twistLen1);
        const float bound2 = FPU_MUL_S(bound, bound);
        const float inv1 = FPU_DIV_S(1.0f, twistLen1);
        const float lowerSum = FPU_ADD_S(FPU_MUL_S(r10, lowYk), FPU_MUL_S(r20, lowZk));
        const float upperSum = FPU_ADD_S(FPU_MUL_S(r10, upYk), FPU_MUL_S(r20, upZk));
        uint32_t side = 0;
        float upperInv = 0.0f, root = 0.0f, err = 0.0f;
        if ((g.ld32(p + 0x40) & 6) && setCC(ctx, FPU_C_LT_S(bound2, upperSum)))
        {
            upperInv = FPU_DIV_S(1.0f, upperSum);
            root = FPU_SQRT_S(upperInv);
            g.stf(at(0x44C), root);
            err = FPU_SUB_S(FPU_MUL_S(swingLen, inv1), FPU_MUL_S(swing2, root));
            side = 2;
        }
        else if ((g.ld32(p + 0x54) & 6) && setCC(ctx, FPU_C_LT_S(bound2, lowerSum)))
        {
            const float lowerInv = FPU_DIV_S(1.0f, lowerSum);
            g.stf(at(0x448), lowerInv);
            root = FPU_SQRT_S(lowerInv);
            g.stf(at(0x450), root);
            err = FPU_SUB_S(FPU_MUL_S(swingLen, inv1), FPU_MUL_S(swing2, root));
            side = 1;
        }
        if (side != 0)
        {
            g.stf(at(0x454), err);
            const float ky = side == 2 ? upYk : lowYk, kz = side == 2 ? upZk : lowZk;
            const float inv = side == 2 ? upperInv : g.ldf(at(0x448));
            const float r = side == 2 ? g.ldf(at(0x44C)) : g.ldf(at(0x450));
            const float s = FPU_MUL_S(FPU_MUL_S(swing2, inv), r);
            const float k0 = FPU_DIV_S(FPU_SUB_S(FPU_MUL_S(g.ldf(at(0x1D0)), r), FPU_MUL_S(inv1, 0.5f)), swing2);
            const float k1 = FPU_MUL_S(s, ky), k2 = FPU_MUL_S(s, kz);
            const V3 b0 = ld3(at(0x190)), b1 = ld3(at(0x1A0)), b2 = ld3(at(0x1B0));
            const V3 v{FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(b0.x, k0), FPU_MUL_S(b1.x, k1)), FPU_MUL_S(b2.x, k2)),
                       FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(b0.y, k0), FPU_MUL_S(b1.y, k1)), FPU_MUL_S(b2.y, k2)),
                       FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(b0.z, k0), FPU_MUL_S(b1.z, k1)), FPU_MUL_S(b2.z, k2))};
            st3(at(0x420), v);
            st3(at(0x430), cross(v, ld3(at(0x150))));
            newRow(row);
            g.stf(row + 0x40, FPU_NEG_S(g.ldf(at(0x454))));
            if (bodyA != 0)
                copy3(row + 0x10, at(0x430));
            if (bodyB != 0)
                neg3(row + 0x30, at(0x430));
            g.st32(row + 0x58, 0);
            g.stf(row + 0x5C, kMax);
            if (side != 1)
            {
                g.stf(row + 0x54, kMax);
                g.stf(row + 0x60, gpf(-0x7E0C));
                g.st32(row + 0x50, 0);
                ++rows;
                addRow(row);
            }
            else if (spring(row, g.ldf(row + 0x58), 0x80, -0x7E18, -0x7E14, -0x7E10))
            {
                g.st32(row + 0x50, 0);
                g.st32(row + 0x54, 0);
                ++rows;
                addRow(row);
            }
        }
    }
    if (rows == 0) // an empty row
    {
        newRow(row);
        g.stf(row + 0x58, kMin);
        g.stf(row + 0x5C, kMax);
        g.st32(row + 0x50, 0);
        g.st32(row + 0x54, 0);
        g.st32(row + 0x60, 0);
        addRow(row);
    }
    call(rdram, ctx, runtime, 0x2B93E0u, {solver});
    retVoid(ctx);
}
} // namespace fn_002ba738

// ===== 0x2BD540 CountJointRows (was 002bd540_CountJointRows.cpp) =====
// 0x2BD540 CountJointRows (joint): counts the solver rows joint needs. Its description (joint+0x4C) holds the locked-axis flags (+0x3C)
// and the active-limit flags (+0x8C); with none active it returns 0. Otherwise both bodies' frames are fetched (0x2BA138
// on joint+0x50 / +0x58) and their relative quaternion (0x2BA520) turned into a matrix on the stack. Each free linear
// axis with an active limit adds a row when the limit pair +0x90/+0x94 is open (the game checks that same pair for all
// three axes); angular: with no axis locked and a cone limit (bits 0x7000000) +0xA8/+0xAC open adds 3 and stops, else a
// free twist axis with +0x9C/+0xA0 open adds 1, and each free swing axis adds 1 when the matrix's x-x term passes
// its threshold (gp-0x7E08 / gp-0x7E04) and +0xA8/+0xAC is open
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002bd540 {
PS2X_DECOMP(0x2BD540, CountJointRows, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1C0);
    const uint32_t joint = arg(ctx, 0);
    const uint32_t first = g.ld32(joint + 0x4C);
    if (g.ld32(first + 0x8C) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sp = frame.at(0);
    // the two bodies' frames: rotations at +0xC0/+0xD0, positions in the matrices at +0x00/+0x40 (+0x30)
    jal(rdram, ctx, runtime, 0x2BA138u, {joint + 0x50, first + 4, sp + 0xC0, sp + 0x160, sp});
    jal(rdram, ctx, runtime, 0x2BA138u, {joint + 0x58, g.ld32(joint + 0x4C) + 0x20, sp + 0xD0, sp + 0x164, sp + 0x40});
    for (int i = 0; i < 3; ++i) // the offset between the anchors (not used further)
        g.stf(sp + 0x120 + i * 4, sub_s(g.ldf(sp + 0x30 + i * 4), g.ldf(sp + 0x70 + i * 4)));
    jal(rdram, ctx, runtime, 0x2BA520u, {sp + 0xC0, sp + 0xD0, sp + 0xE0, sp + 0xF0});
    // the relative quaternion as a rotation matrix (rows at +0x80, +0x90, +0xA0; +0x8C = 3, +0xB0 = 0)
    const float x = g.ldf(sp + 0xE0), y = g.ldf(sp + 0xE4), z = g.ldf(sp + 0xE8), w = g.ldf(sp + 0xEC);
    const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
    const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y), xy = mul_s(x, y);
    g.stf(sp + 0x130, xx); g.stf(sp + 0x134, yy); g.stf(sp + 0x138, zz);
    g.stf(sp + 0x140, yz); g.stf(sp + 0x144, zx); g.stf(sp + 0x148, xy);
    g.stf(sp + 0x150, wx); g.stf(sp + 0x154, wy); g.stf(sp + 0x158, wz);
    const auto twice = [](float v) { return add_s(v, v); };
    const float m00 = sub_s(1.0f, twice(add_s(yy, zz)));
    const float m02 = twice(sub_s(zx, wy));
    g.stf(sp + 0x80, m00);
    g.stf(sp + 0x84, twice(add_s(xy, wz)));
    g.stf(sp + 0x88, m02);
    g.st32(sp + 0x8C, 3);
    g.stf(sp + 0x90, twice(sub_s(xy, wz)));
    g.stf(sp + 0x94, sub_s(1.0f, twice(add_s(xx, zz))));
    g.stf(sp + 0x98, twice(add_s(yz, wx)));
    g.stf(sp + 0xA0, twice(add_s(zx, wy)));
    g.stf(sp + 0xA4, twice(sub_s(yz, wx)));
    g.stf(sp + 0xA8, sub_s(1.0f, twice(add_s(xx, yy))));
    g.st32(sp + 0xB0, 0);
    g.st32(sp + 0xB4, 0);
    g.st32(sp + 0xB8, 0);
    const uint32_t desc = g.ld32(joint + 0x4C);
    float f0 = m02; // f0 is left holding the last value the game computed
    const auto open = [&](uint32_t a, uint32_t b) { f0 = add_s(g.ldf(desc + a), g.ldf(desc + b)); return lt_s(0.0f, f0); };
    const auto done = [&](uint32_t rows) { ctx->f[0] = f0; ret(ctx, rows); };
    const uint32_t locked = g.ld32(desc + 0x3C);
    uint32_t rows = 0;
    for (uint32_t bit = 8; bit <= 0x20; bit <<= 1) // the linear axes; active bits are bit and bit << 8
        if (!(locked & bit) && (g.ld32(desc + 0x8C) & (bit << 8 | bit)) && open(0x90, 0x94))
            ++rows;
    const uint32_t active = g.ld32(desc + 0x8C);
    if (!(active & 0x707))
    {
        done(rows);
        return;
    }
    if (!(locked & 7) && (active & 0x7000000))
    {
        if (open(0xA8, 0xAC))
            rows += 3;
        done(rows);
        return;
    }
    if (!(locked & 1) && (g.ld32(desc + 0x8C) & 0x101) && open(0x9C, 0xA0))
        ++rows;
    const uint32_t lockedNow = g.ld32(desc + 0x3C);
    f0 = m00;
    if (!(g.ld32(desc + 0x8C) & 0x606))
    {
        done(rows);
        return;
    }
    f0 = add_s(m00, 1.0f);
    const float swing = twice(f0);
    if (!(lockedNow & 2))
    {
        f0 = g.ldf(0x6BB070u - 0x7E08u);
        if (lt_s(f0, swing) && open(0xA8, 0xAC))
            ++rows;
    }
    if (!(lockedNow & 4))
    {
        f0 = g.ldf(0x6BB070u - 0x7E04u);
        if (lt_s(f0, swing) && open(0xA8, 0xAC))
            ++rows;
    }
    done(rows);
}
} // namespace fn_002bd540

// ===== 0x2BD918 CountConeJointRows_2BD918 (was 002bd918_CountConeJointRows_2BD918.cpp) =====
// 0x2BD918 CountConeJointRows_2BD918(joint, maxOnly): counts the solver rows a joint with linear, twist and
// swing limits needs. Its description (joint +0x4C) has two flag words, +0x40 (the "upper" side, state 2) and
// +0x54 (the "lower" side, state 1): bits 0x38 linear, bit 0 twist, bits 6 swing. With neither set it returns 0.
// With maxOnly it returns the count the flags allow (one row per kind). Otherwise both bodies' frames are fetched
// (GetJointBodyFrame_2BA138 on joint +0x50 / +0x58), their relative quaternion
// (QuaternionProductHalfMatrix_2BA520) is turned into a matrix on the stack, and each kind adds a row when its
// limit is passed: linear when the distance between the anchors (NormalizeOrUp_2B4830) is beyond +0x44 / +0x58,
// twist when (1 - c^2) w^2 < c^2 x^2 for the cosine c at +0x48 / +0x5C, swing when the matrix's +0x10 / +0x20
// terms, scaled by the limits +0x4C/+0x50 / +0x60/+0x64 (capped by a constant), exceed (2s(s + 1))^2 with s = |(x,
// w)|. v0 is the count; f0 is left at the last value the game computed.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002bd918 {
PS2X_DECOMP(0x2BD918, CountConeJointRows_2BD918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t joint = arg(ctx, 0);
    const Frame frame(ctx, 0x1C0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    const uint32_t desc = g.ld32(joint + 0x4C);
    if (g.ld32(desc + 0x40) == 0 && g.ld32(desc + 0x54) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (arg(ctx, 1) != 0)
    {
        const uint32_t flags = g.ld32(g.ld32(joint + 0x4C) + 0x40) | g.ld32(g.ld32(joint + 0x4C) + 0x54);
        const uint32_t rows = ((flags & 0x38) != 0) + (flags & 1);
        ret(ctx, (flags & 6) ? rows + 1 : rows);
        return;
    }
    // the two bodies' frames: rotations at +0xE0/+0xF0, anchors in the matrices at +0x20/+0x60 (+0x30)
    call(rdram, ctx, runtime, 0x2BA138u, {joint + 0x50, desc + 4, at(0xE0), at(0x170), at(0x20)});
    call(rdram, ctx, runtime, 0x2BA138u, {joint + 0x58, g.ld32(joint + 0x4C) + 0x20, at(0xF0), at(0x174), at(0x60)});
    for (uint32_t o = 0; o < 12; o += 4) // the offset between the anchors
        g.stf(at(o), FPU_SUB_S(g.ldf(at(0x50 + o)), g.ldf(at(0x90 + o))));
    call(rdram, ctx, runtime, 0x2BA520u, {at(0xE0), at(0xF0), at(0x130), at(0x100)});
    // the relative quaternion as a rotation matrix (rows at +0xA0, +0xB0, +0xC0; +0xAC = 3, +0xD0 = 0)
    const float x = g.ldf(at(0x130)), y = g.ldf(at(0x134)), z = g.ldf(at(0x138)), w = g.ldf(at(0x13C));
    const float xx = FPU_MUL_S(x, x), yy = FPU_MUL_S(y, y), zz = FPU_MUL_S(z, z);
    const float wz = FPU_MUL_S(w, z), yz = FPU_MUL_S(y, z), wx = FPU_MUL_S(w, x), zx = FPU_MUL_S(z, x);
    const float wy = FPU_MUL_S(w, y), xy = FPU_MUL_S(x, y);
    g.stf(at(0x140), xx);
    g.stf(at(0x144), yy);
    g.stf(at(0x148), zz);
    g.stf(at(0x150), yz);
    g.stf(at(0x154), zx);
    g.stf(at(0x158), xy);
    g.stf(at(0x160), wx);
    g.stf(at(0x164), wy);
    g.stf(at(0x168), wz);
    auto twice = [](float v) { return FPU_ADD_S(v, v); };
    g.stf(at(0xA0), FPU_SUB_S(1.0f, twice(FPU_ADD_S(yy, zz))));
    g.stf(at(0xA4), twice(FPU_ADD_S(xy, wz)));
    g.stf(at(0xA8), twice(FPU_SUB_S(zx, wy)));
    g.st32(at(0xAC), 3);
    const float m10 = twice(FPU_SUB_S(xy, wz));
    g.stf(at(0xB0), m10);
    g.stf(at(0xB4), FPU_SUB_S(1.0f, twice(FPU_ADD_S(xx, zz))));
    g.stf(at(0xB8), twice(FPU_ADD_S(yz, wx)));
    const float m20 = twice(FPU_ADD_S(zx, wy));
    g.stf(at(0xC0), m20);
    g.stf(at(0xC4), twice(FPU_SUB_S(yz, wx)));
    g.stf(at(0xC8), FPU_SUB_S(1.0f, twice(FPU_ADD_S(xx, yy))));
    g.st32(at(0xD0), 0);
    g.st32(at(0xD4), 0);
    g.st32(at(0xD8), 0);
    call(rdram, ctx, runtime, 0x2B4830u, {at(0x10), at(0)});
    const float distance = ctx->f[0];
    float f0 = distance; // f0 is left holding the last value the game computed
    // which side's limit is passed: 2 the +0x40 side, 1 the +0x54 side, 0 none; each kind passed adds a row
    auto passed = [&](float v) {
        f0 = v;
        return setCC(ctx, FPU_C_LT_S(0.0f, v));
    };
    uint32_t rows = 0;
    const uint32_t limits = g.ld32(joint + 0x4C);
    const uint32_t upper = g.ld32(limits + 0x40), lower = g.ld32(limits + 0x54);
    auto countIf = [&](uint32_t side) {
        if (side != 0)
            ++rows;
    };
    // linear
    uint32_t side = 0;
    if ((upper & 0x38) && passed(FPU_SUB_S(distance, g.ldf(limits + 0x44))))
        side = 2;
    else if ((lower & 0x38) && passed(FPU_SUB_S(distance, g.ldf(limits + 0x58))))
        side = 1;
    countIf(side);
    // twist: (1 - c^2) w^2 against c^2 x^2
    if ((upper & 1) || (lower & 1))
    {
        const float upperCos2 = FPU_MUL_S(g.ldf(limits + 0x48), g.ldf(limits + 0x48));
        const float lowerCos2 = FPU_MUL_S(g.ldf(limits + 0x5C), g.ldf(limits + 0x5C));
        auto twist = [&](float cos2) {
            const float ww = FPU_MUL_S(FPU_MUL_S(FPU_NEG_S(FPU_SUB_S(1.0f, cos2)), w), w);
            return FPU_ADD_S(ww, FPU_MUL_S(FPU_MUL_S(cos2, x), x));
        };
        f0 = upperCos2;
        side = 0;
        if ((upper & 1) && passed(twist(upperCos2)))
            side = 2;
        else if ((lower & 1) && passed(twist(lowerCos2)))
            side = 1;
        countIf(side);
    }
    // swing
    if ((upper & 6) || (lower & 6))
    {
        const float cap = g.ldf(reg(ctx, 28) - 0x7E00);
        const float s = FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(w, w), FPU_MUL_S(x, x)));
        // (the game also takes the square root of y^2 + z^2 here and does not use it)
        auto ratio = [&](float m, uint32_t limitAt) {
            const float limit = FPU_MIN_S(g.ldf(limits + limitAt), cap);
            return FPU_MUL_S(m, FPU_DIV_S(FPU_MUL_S(m, FPU_ADD_S(limit, 1.0f)), FPU_SUB_S(1.0f, limit)));
        };
        const float upperSwing = FPU_ADD_S(ratio(m10, 0x4C), ratio(m20, 0x50));
        const float lowerSwing = FPU_ADD_S(ratio(m10, 0x60), ratio(m20, 0x64));
        const float bound0 = FPU_MUL_S(twice(s), FPU_ADD_S(s, 1.0f));
        const float bound = FPU_MUL_S(bound0, bound0);
        f0 = upperSwing;
        side = 0;
        if ((upper & 6) && setCC(ctx, FPU_C_LT_S(bound, upperSwing)))
        {
            f0 = FPU_SQRT_S(FPU_DIV_S(1.0f, upperSwing)); // computed and not used
            side = 2;
        }
        else if ((lower & 6) && setCC(ctx, FPU_C_LT_S(bound, lowerSwing)))
        {
            f0 = FPU_SQRT_S(FPU_DIV_S(1.0f, lowerSwing));
            side = 1;
        }
        countIf(side);
    }
    ctx->f[0] = f0;
    ret(ctx, rows);
}
} // namespace fn_002bd918

// ===== 0x2BDD88 ResetStream2BDD88 (was 002bdd88_ResetStream2BDD88.cpp) =====
// 0x2BDD88 ResetStream2BDD88(obj): zeroes 26 fields of obj (+4 to +0x108); returns obj.
#include "ps2x_decomp.h"
namespace fn_002bdd88 {
PS2X_DECOMP(0x2BDD88, ResetStream2BDD88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x108, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x5C, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x8C, 0);
    g.st32(obj + 0xB0, 0);
    g.st32(obj + 0xBC, 0);
    g.st32(obj + 0xEC, 0);
    g.st32(obj + 0xE0, 0);
    g.st32(obj + 0xD4, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xA4, 0);
    g.st32(obj + 0x98, 0);
    g.st32(obj + 0x78, 0);
    g.st32(obj + 0x84, 0);
    g.st32(obj + 0xF4, 0);
    g.st32(obj + 0xFC, 0);
    g.st32(obj + 0xF8, 0);
    g.st32(obj + 0x100, 0);
    g.st32(obj + 0x104, 0);
    retVoid(ctx);
}
} // namespace fn_002bdd88

// ===== 0x2BDDF8 PushStreamEntry (was 002bddf8_PushStreamEntry.cpp) =====
// 0x2BDDF8 PushStreamEntry(obj, value): adds value and three 0s to the arrays at obj+0xE8 / +0xC4 / +0xDC / +0xD0
// (counts at +0xEC, +0xC8, +0xE0); returns the last slot.
#include "ps2x_decomp.h"
namespace fn_002bddf8 {
PS2X_DECOMP(0x2BDDF8, PushStreamEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0xE8);
    const uint32_t t2 = g.ld32(obj + 0xC4);
    const uint32_t t3 = t1 + (g.ld32(obj + 0xEC) << 2);
    const uint32_t t4 = g.ld32(obj + 0xDC);
    g.st32(t3, value);
    const uint32_t t5 = g.ld32(obj + 0xD0);
    const uint32_t t6 = t2 + (g.ld32(obj + 0xC8) << 2);
    g.st32(t6, 0);
    const uint32_t t7 = t4 + (g.ld32(obj + 0xE0) << 2);
    g.st32(t7, 0);
    const uint32_t t8 = t5 + (g.ld32(obj + 0xE0) << 2);
    g.st32(t8, 0);
    ret(ctx, t8);
}
} // namespace fn_002bddf8

// ===== 0x2BDE50 AdvanceStream (was 002bde50_AdvanceStream.cpp) =====
// 0x2BDE50 AdvanceStream(obj): rounds obj+0x100 up to 4, adds the current entry's size to +0xF4 and one to each
// count; returns the new +0xD4.
#include "ps2x_decomp.h"
namespace fn_002bde50 {
PS2X_DECOMP(0x2BDE50, AdvanceStream, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0xFC);
    const uint32_t t2 = g.ld32(obj + 0xE8);
    const uint32_t t3 = (g.ld32(obj + 0x100) + 3) & 0xFFFFFFFCu;
    g.st32(obj + 0x100, t3);
    const uint32_t t4 = g.ld32(obj + 0xF4) + g.ld32(t2 + (t1 << 2));
    const uint32_t t5 = g.ld32(obj + 0xEC) + 1;
    const uint32_t t6 = g.ld32(obj + 0xD4);
    const uint32_t t7 = g.ld32(obj + 0xC8) + 1;
    const uint32_t t8 = g.ld32(obj + 0xE0) + 1;
    g.st32(obj + 0xFC, t1 + 1);
    g.st32(obj + 0xF4, t4);
    g.st32(obj + 0xEC, t5);
    g.st32(obj + 0xC8, t7);
    g.st32(obj + 0xE0, t8);
    g.st32(obj + 0xD4, t6 + 1);
    ret(ctx, t6 + 1);
}
} // namespace fn_002bde50

// ===== 0x2BDEC0 CountDrawPasses (was 002bdec0_CountDrawPasses.cpp) =====
// 0x2BDEC0 CountDrawPasses (obj, x): from the material flags m = obj->+0x4C->+0x3C: one pass each for bits 3, 4, 5 and 0, one more when bits
// 1-2 are 1 or 2 and two when 3; plus 0x2BD540(obj) and 0x2BD918(obj, x)
#include "decomp_d.h"
namespace fn_002bdec0 {
PS2X_DECOMP(0x2BDEC0, CountDrawPasses, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t m = g.ld32(g.ld32(static_cast<uint32_t>(obj64) + 0x4C) + 0x3C);
    uint32_t n = (m & 8) != 0 ? 1u : 0u;
    if ((m & 0x10) != 0)
        ++n;
    if ((m & 0x20) != 0)
        ++n;
    n += m & 1;
    const uint32_t blend = m & 6;
    if (blend == 2 || blend == 4)
        n += 1;
    else if (blend == 6)
        n += 2;
    // the game leaves a1 = m & 0x20 and a2 = m & 6 in the argument registers
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, m & 0x20);
    setReg(ctx, 6, blend);
    n += jal(rdram, ctx, runtime, 0x2BD540u);
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, x);
    n += jal(rdram, ctx, runtime, 0x2BD918u);
    ret(ctx, n);
}
} // namespace fn_002bdec0

// ===== 0x2BDF78 RotateQuaternionAxis (was 002bdf78_RotateQuaternionAxis.cpp) =====
// 0x2BDF78 RotateQuaternionAxis (q, axis, angle f12): turns the quaternion q (x, y, z, w floats) by angle about axis (x, y, z; any length): with
// the axis length L (nothing when |L| is below [gp-0x7DFC]), n = axis / L, s / c = 0x26C590 sinf / 0x26C3A0 cosf of
// L * angle / 2: q = (c*q.xyz + w*s*n + s*(n x q.xyz), c*w - s*(q.xyz . n)). f0 is left with c * q.y
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002bdf78 {
PS2X_DECOMP(0x2BDF78, RotateQuaternionAxis, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    const uint32_t q = arg(ctx, 0), axis = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float ax = ld(axis), ay = ld(axis + 4), az = ld(axis + 8);
    const float length = sqrt_s(add_s(add_s(mul_s(ax, ax), mul_s(ay, ay)), mul_s(az, az)));
    const float epsilon = ld(reg(ctx, 28) - 0x7DFC);
    if (lt_s(abs_s(length), epsilon))
    {
        ctx->f[0] = epsilon;
        ctx->f[1] = abs_s(length);
        ctx->f[2] = length;
        retVoid(ctx);
        return;
    }
    const float half = mul_s(mul_s(length, ctx->f[12]), 0.5f);
    const float inverse = div_s(1.0f, length);
    const float nz = mul_s(inverse, az), nx = mul_s(inverse, ax), ny = mul_s(inverse, ay);
    st(sp + 0x18, nz);
    st(sp + 0x10, nx);
    st(sp + 0x14, ny);
    ctx->f[12] = half;
    jal(rdram, ctx, runtime, 0x26C590u); // sinf
    const float s = ctx->f[0];
    ctx->f[12] = half;
    jal(rdram, ctx, runtime, 0x26C3A0u); // cosf
    const float c = ctx->f[0];
    const float qx = ld(q), qy = ld(q + 4), qz = ld(q + 8), qw = ld(q + 0xC);
    const float w = sub_s(mul_s(qw, c), mul_s(add_s(add_s(mul_s(qx, nx), mul_s(qy, ny)), mul_s(qz, nz)), s));
    const float crossX = sub_s(mul_s(ny, qz), mul_s(nz, qy));
    const float crossY = sub_s(mul_s(nz, qx), mul_s(nx, qz));
    const float crossZ = sub_s(mul_s(nx, qy), mul_s(ny, qx));
    st(sp, crossX);
    st(sp + 4, crossY);
    st(sp + 8, crossZ);
    st(q + 0xC, w);
    const float ws = mul_s(qw, s);
    const float cy = mul_s(c, qy);
    st(q + 8, add_s(add_s(mul_s(ws, nz), mul_s(c, qz)), mul_s(s, crossZ)));
    st(q, add_s(add_s(mul_s(ws, nx), mul_s(c, qx)), mul_s(s, crossX)));
    st(q + 4, add_s(add_s(mul_s(ws, ny), cy), mul_s(s, crossY)));
    ctx->f[0] = cy;
    retVoid(ctx);
}
} // namespace fn_002bdf78

// ===== 0x2BE0F8 IntegrateQuaternion (was 002be0f8_IntegrateQuaternion.cpp) =====
// 0x2BE0F8 IntegrateQuaternion (q, w; f12 = dt): q += dt * (half the product of q with the angular velocity w), then normalised; returns q
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002be0f8 {
PS2X_DECOMP(0x2BE0F8, IntegrateQuaternion, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t q64 = reg64(ctx, 4);
    const uint32_t q = static_cast<uint32_t>(q64), w = arg(ctx, 1);
    const float dt = ctx->f[12], half = fbits(0x3F000000u);
    const float wy = g.ldf(w + 4), qz = g.ldf(q + 8), qw = g.ldf(q + 0xC), wx = g.ldf(w), wz = g.ldf(w + 8);
    const float qy = g.ldf(q + 4), qx = g.ldf(q);
    const float ex = mul_s(sub_s(add_s(mul_s(qw, wx), mul_s(qz, wy)), mul_s(qy, wz)), half);
    const float ey = mul_s(add_s(add_s(mul_s(neg_s(qz), wx), mul_s(qw, wy)), mul_s(qx, wz)), half);
    const float ez = mul_s(add_s(sub_s(mul_s(qy, wx), mul_s(qx, wy)), mul_s(qw, wz)), half);
    const float ew = mul_s(sub_s(sub_s(mul_s(neg_s(qx), wx), mul_s(qy, wy)), mul_s(qz, wz)), half);
    const float x = add_s(qx, mul_s(dt, ex));
    const float y = add_s(qy, mul_s(dt, ey));
    const float z = add_s(qz, mul_s(dt, ez));
    g.stf(q, x);
    g.stf(q + 4, y);
    ctx->f[12] = mul_s(dt, ew);
    g.stf(q + 8, z);
    const float nw = add_s(qw, ctx->f[12]);
    g.stf(q + 0xC, nw);
    ctx->f[0] = add_s(mul_s(nw, nw), add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    const float inv = rsqrt_s(fbits(0x3F800000u), ctx->f[0]);
    g.stf(q + 0xC, mul_s(nw, inv));
    g.stf(q, mul_s(x, inv));
    g.stf(q + 8, mul_s(z, inv));
    g.stf(q + 4, mul_s(y, inv));
    setReg64(ctx, 2, q64);
    retVoid(ctx);
}
} // namespace fn_002be0f8

// ===== 0x2BE220 IntegrateBodyOrientation (was 002be220_IntegrateBodyOrientation.cpp) =====
// 0x2BE220 IntegrateBodyOrientation (world, i, dt f12): steps body i: with bit 0 of world+0x18[i] the spin about its fixed axis (world+0x50[i]) is
// applied by 0x2BDF78 and taken out of the angular velocity copy; 0x2BE0F8 turns the quaternion (world+0x10[i]) by that
// velocity (world+8[i] +0x10), the position (world+0[i] matrix +0x30) moves by the linear velocity * dt, and the matrix
// is rebuilt from the quaternion (scaled by 2 / |q|^2; +0xC set to 3) and passed to 0x24B650
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002be220 {
PS2X_DECOMP(0x2BE220, IntegrateBodyOrientation, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t w = arg(ctx, 0), i = arg(ctx, 1);
    const float dt = ctx->f[12];
    const uint32_t sp = frame.at(0), spin = sp + 0x10;
    const uint32_t flags = g.ld32(g.ld32(w + 0x18) + i * 4);
    const uint32_t vel = g.ld32(w + 8) + i * 32, mat = g.ld32(w) + i * 64, quat = g.ld32(w + 0x10) + i * 16;
    g.stu64(spin, g.ldu64(vel + 0x10));
    g.st32(spin + 8, g.ld32(vel + 0x18));
    if (flags & 1)
    {
        const uint32_t axis = g.ld32(w + 0x50) + i * 16;
        float along = add_s(add_s(mul_s(g.ldf(spin), g.ldf(axis)), mul_s(g.ldf(spin + 4), g.ldf(axis + 4))), mul_s(g.ldf(spin + 8), g.ldf(axis + 8)));
        ctx->f[12] = mul_s(along, dt);
        jal(rdram, ctx, runtime, 0x2BDF78u, {quat, axis});
        along = neg_s(along);
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(spin + c, add_s(g.ldf(spin + c), mul_s(g.ldf(axis + c), along)));
    }
    ctx->f[12] = dt;
    jal(rdram, ctx, runtime, 0x2BE0F8u, {quat, spin});
    for (uint32_t c = 0; c < 12; c += 4)
        g.stf(sp + c, add_s(g.ldf(mat + 0x30 + c), mul_s(g.ldf(vel + c), dt)));
    // the rotation matrix of q = (x, y, z, w) scaled by s = 2 / |q|^2
    const auto q = [&](int k) { return g.ldf(quat + k * 4); };
    const float s = div_s(2.0f, add_s(mul_s(q(3), q(3)), add_s(add_s(mul_s(q(0), q(0)), mul_s(q(1), q(1))), mul_s(q(2), q(2)))));
    const float xs = mul_s(q(0), s), ys = mul_s(q(1), s), zs = mul_s(q(2), s);
    const float wx = mul_s(xs, q(3)), wy = mul_s(ys, q(3)), wz = mul_s(zs, q(3));
    const float xx = mul_s(q(0), xs), yy = mul_s(q(1), ys), zz = mul_s(q(2), zs);
    const float yz = mul_s(q(1), zs), xz = mul_s(q(2), xs), xy = mul_s(q(0), ys);
    g.stf(mat + 0x00, sub_s(1.0f, add_s(yy, zz)));
    g.stf(mat + 0x04, add_s(xy, wz));
    g.stf(mat + 0x08, sub_s(xz, wy));
    g.stf(mat + 0x10, sub_s(xy, wz));
    g.stf(mat + 0x14, sub_s(1.0f, add_s(zz, xx)));
    g.stf(mat + 0x18, add_s(yz, wx));
    g.stf(mat + 0x20, add_s(xz, wy));
    g.stf(mat + 0x24, sub_s(yz, wx));
    g.stf(mat + 0x28, sub_s(1.0f, add_s(xx, yy)));
    g.st32(mat + 0xC, 3);
    g.st32(mat + 0x30, 0);
    g.st32(mat + 0x34, 0);
    g.st32(mat + 0x38, 0);
    g.stu64(mat + 0x30, g.ldu64(sp));
    g.st32(mat + 0x38, g.ld32(sp + 8));
    jal(rdram, ctx, runtime, 0x24B650u, {mat});
    retVoid(ctx);
}
} // namespace fn_002be220

// ===== 0x2BE530 IntegrateBodies (was 002be530_IntegrateBodies.cpp) =====
// 0x2BE530 IntegrateBodies (mats, quats, {vels, list}, axes, flags, dt f12): IntegrateBodyOrientation for every body index in list (+0 indices,
// +4 count; list rides in the upper half of a2): the fixed-axis spin (flags bit 0, 0x2BDF78) is taken out of the angular
// velocity copy, 0x2BE0F8 turns the quaternion, the matrix is rebuilt from it (2 / |q|^2) and its position moved by the
// linear velocity * dt, then 0x24B650. v0 is left as the count
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002be530 {
PS2X_DECOMP(0x2BE530, IntegrateBodies, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x140);
    const uint32_t mats = arg(ctx, 0), quats = arg(ctx, 1), axes = arg(ctx, 3), flags = arg(ctx, 4);
    const uint64_t packed = reg64(ctx, 6);
    const uint32_t vels = static_cast<uint32_t>(packed), list = static_cast<uint32_t>(packed >> 32);
    const float dt = ctx->f[12];
    const uint32_t spin = frame.at(0x50), pos = frame.at(0x60);
    g.stu64(frame.at(0), reg64(ctx, 4));
    g.stu64(frame.at(0x10), reg64(ctx, 5));
    g.stu64(frame.at(0x20), packed);
    g.stu64(frame.at(0x30), reg64(ctx, 7));
    g.stu64(frame.at(0x40), reg64(ctx, 8));
    if (g.ld32(list + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t n = 0;
    do
    {
        const uint32_t i = g.ld32(g.ld32(list) + n * 4);
        const uint32_t vel = vels + i * 32;
        const float sx = g.ldf(vel + 0x10), sy = g.ldf(vel + 0x14), sz = g.ldf(vel + 0x18);
        g.stf(spin, sx);
        g.stf(spin + 4, sy);
        g.stf(spin + 8, sz);
        if (g.ld32(flags + i * 4) & 1)
        {
            const uint32_t axis = axes + i * 16;
            const float along = add_s(add_s(mul_s(sx, g.ldf(axis)), mul_s(sy, g.ldf(axis + 4))), mul_s(sz, g.ldf(axis + 8)));
            ctx->f[12] = mul_s(along, dt);
            jal(rdram, ctx, runtime, 0x2BDF78u, {quats + i * 16, axis});
            for (uint32_t c = 0; c < 12; c += 4)
                g.stf(spin + c, sub_s(g.ldf(spin + c), mul_s(g.ldf(axis + c), along)));
        }
        ctx->f[12] = dt;
        const uint32_t quat = quats + i * 16;
        jal(rdram, ctx, runtime, 0x2BE0F8u, {quat, spin});
        const uint32_t mat = mats + i * 64;
        g.stu64(pos, g.ldu64(mat + 0x30));
        g.st32(pos + 8, g.ld32(mat + 0x38));
        const auto q = [&](int k) { return g.ldf(quat + k * 4); };
        const float s = div_s(2.0f, add_s(mul_s(q(3), q(3)), add_s(add_s(mul_s(q(0), q(0)), mul_s(q(1), q(1))), mul_s(q(2), q(2)))));
        const float xs = mul_s(q(0), s), ys = mul_s(q(1), s), zs = mul_s(q(2), s);
        const float wx = mul_s(xs, q(3)), wy = mul_s(ys, q(3)), wz = mul_s(zs, q(3));
        const float xx = mul_s(q(0), xs), yy = mul_s(q(1), ys), zz = mul_s(q(2), zs);
        const float yz = mul_s(q(1), zs), xz = mul_s(q(2), xs), xy = mul_s(q(0), ys);
        g.stf(mat + 0x00, sub_s(1.0f, add_s(yy, zz)));
        g.stf(mat + 0x04, add_s(xy, wz));
        g.stf(mat + 0x08, sub_s(xz, wy));
        g.stf(mat + 0x10, sub_s(xy, wz));
        g.stf(mat + 0x14, sub_s(1.0f, add_s(zz, xx)));
        g.stf(mat + 0x18, add_s(yz, wx));
        g.stf(mat + 0x20, add_s(xz, wy));
        g.stf(mat + 0x24, sub_s(yz, wx));
        g.st32(mat + 0x30, 0);
        g.st32(mat + 0x34, 0);
        g.st32(mat + 0x38, 0);
        g.st32(mat + 0xC, 3);
        g.stf(mat + 0x28, sub_s(1.0f, add_s(xx, yy)));
        // the position: velocity * dt, then plus the old position
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(mat + 0x30 + c, mul_s(g.ldf(vel + c), dt));
        g.stf(mat + 0x30, add_s(g.ldf(mat + 0x30), g.ldf(pos)));
        const float y = g.ldf(mat + 0x34), z = g.ldf(mat + 0x38);
        g.stf(mat + 0x34, add_s(y, g.ldf(pos + 4)));
        g.stf(mat + 0x38, add_s(z, g.ldf(pos + 8)));
        jal(rdram, ctx, runtime, 0x24B650u, {mat});
        ++n;
    } while (n != g.ld32(list + 4));
    ret(ctx, g.ld32(list + 4));
}
} // namespace fn_002be530

// ===== 0x2BE8C8 IntegrateBodiesPacked (was 002be8c8_IntegrateBodiesPacked.cpp) =====
// 0x2BE8C8 IntegrateBodiesPacked (mats, quats, velocities, {axes, list}, flags, dt f12): IntegrateBodies (0x2BE530) with the velocities packed in
// list order (velocities -> +0 array, 32 bytes per list entry) and the list in the upper half of a3
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002be8c8 {
PS2X_DECOMP(0x2BE8C8, IntegrateBodiesPacked, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x160);
    const uint32_t mats = arg(ctx, 0), quats = arg(ctx, 1), flags = arg(ctx, 4);
    const uint64_t packed = reg64(ctx, 7);
    const uint32_t axes = static_cast<uint32_t>(packed), list = static_cast<uint32_t>(packed >> 32);
    const uint32_t info = frame.at(0x20);
    // the velocity block descriptor (12 bytes) is copied first; its first word is the velocity array
    g.stu64(info, g.ldu64(arg(ctx, 2)));
    g.st32(info + 8, g.ld32(arg(ctx, 2) + 8));
    const float dt = ctx->f[12];
    const uint32_t spin = frame.at(0x50), pos = frame.at(0x60);
    g.stu64(frame.at(0), reg64(ctx, 4));
    g.stu64(frame.at(0x10), reg64(ctx, 5));
    g.stu64(frame.at(0x30), packed);
    g.stu64(frame.at(0x40), reg64(ctx, 8));
    if (g.ld32(list + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t n = 0;
    do
    {
        const uint32_t i = g.ld32(g.ld32(list) + n * 4);
        const uint32_t vel = g.ld32(info) + n * 32; // by list position, not body index
        const float sx = g.ldf(vel + 0x10), sy = g.ldf(vel + 0x14), sz = g.ldf(vel + 0x18);
        g.stf(spin, sx);
        g.stf(spin + 4, sy);
        g.stf(spin + 8, sz);
        if (g.ld32(flags + i * 4) & 1)
        {
            const uint32_t axis = axes + i * 16;
            const float along = add_s(add_s(mul_s(sx, g.ldf(axis)), mul_s(sy, g.ldf(axis + 4))), mul_s(sz, g.ldf(axis + 8)));
            ctx->f[12] = mul_s(along, dt);
            jal(rdram, ctx, runtime, 0x2BDF78u, {quats + i * 16, axis});
            for (uint32_t c = 0; c < 12; c += 4)
                g.stf(spin + c, sub_s(g.ldf(spin + c), mul_s(g.ldf(axis + c), along)));
        }
        ctx->f[12] = dt;
        const uint32_t quat = quats + i * 16;
        jal(rdram, ctx, runtime, 0x2BE0F8u, {quat, spin});
        const uint32_t mat = mats + i * 64;
        g.stu64(pos, g.ldu64(mat + 0x30));
        g.st32(pos + 8, g.ld32(mat + 0x38));
        const auto q = [&](int k) { return g.ldf(quat + k * 4); };
        const float s = div_s(2.0f, add_s(mul_s(q(3), q(3)), add_s(add_s(mul_s(q(0), q(0)), mul_s(q(1), q(1))), mul_s(q(2), q(2)))));
        const float xs = mul_s(q(0), s), ys = mul_s(q(1), s), zs = mul_s(q(2), s);
        const float wx = mul_s(xs, q(3)), wy = mul_s(ys, q(3)), wz = mul_s(zs, q(3));
        const float xx = mul_s(q(0), xs), yy = mul_s(q(1), ys), zz = mul_s(q(2), zs);
        const float yz = mul_s(q(1), zs), xz = mul_s(q(2), xs), xy = mul_s(q(0), ys);
        g.stf(mat + 0x00, sub_s(1.0f, add_s(yy, zz)));
        g.stf(mat + 0x04, add_s(xy, wz));
        g.stf(mat + 0x08, sub_s(xz, wy));
        g.stf(mat + 0x10, sub_s(xy, wz));
        g.stf(mat + 0x14, sub_s(1.0f, add_s(zz, xx)));
        g.stf(mat + 0x18, add_s(yz, wx));
        g.stf(mat + 0x20, add_s(xz, wy));
        g.stf(mat + 0x24, sub_s(yz, wx));
        g.st32(mat + 0x30, 0);
        g.st32(mat + 0x34, 0);
        g.st32(mat + 0x38, 0);
        g.st32(mat + 0xC, 3);
        g.stf(mat + 0x28, sub_s(1.0f, add_s(xx, yy)));
        // the position: velocity * dt, then plus the old position
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(mat + 0x30 + c, mul_s(g.ldf(vel + c), dt));
        g.stf(mat + 0x30, add_s(g.ldf(mat + 0x30), g.ldf(pos)));
        const float y = g.ldf(mat + 0x34), z = g.ldf(mat + 0x38);
        g.stf(mat + 0x34, add_s(y, g.ldf(pos + 4)));
        g.stf(mat + 0x38, add_s(z, g.ldf(pos + 8)));
        jal(rdram, ctx, runtime, 0x24B650u, {mat});
        ++n;
    } while (n != g.ld32(list + 4));
    ret(ctx, g.ld32(list + 4));
}
} // namespace fn_002be8c8

// ===== 0x2BEC98 AddScaledVelocities (was 002bec98_AddScaledVelocities.cpp) =====
// 0x2BEC98 AddScaledVelocities (positions a0, velocities a1 low, list a1 high 32 bits, dt f12): the list is {u32 *indices, u32 count};
// for each index i, position[i] (32-byte entries, fields 0-2 and 4-6) += dt * velocity[i]. All six position fields are
// read before any is stored; each velocity field is read just before its store. The two register halves are spilled to
// a 0x20-byte stack frame, as the game does. v0 = the last velocity entry (or 0), f0 = the last dt * velocity
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002bec98 {
PS2X_DECOMP(0x2BEC98, AddScaledVelocities, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t positions = arg(ctx, 0), velocities = arg(ctx, 1);
    const uint32_t list = static_cast<uint32_t>(reg64(ctx, 5) >> 32);
    const float dt = farg(ctx, 0);
    const Frame frame(ctx, 0x20);
    g.st64(frame.at(0x10), reg64(ctx, 5));
    g.st64(frame.at(0x00), reg64(ctx, 4));
    uint32_t lastVel = g.ld32(list + 4);
    if (lastVel != 0)
    {
        static const uint32_t kField[6] = {0x0, 0x4, 0x8, 0x10, 0x14, 0x18};
        uint32_t i = 0, count;
        do
        {
            const uint32_t entry = g.ld32(g.ld32(list) + i * 4) << 5;
            ++i;
            count = g.ld32(list + 4);
            const uint32_t vel = velocities + entry, pos = positions + entry;
            float p[6];
            for (int k = 0; k < 6; ++k)
                p[k] = g.ldf(pos + kField[k]);
            for (int k = 0; k < 6; ++k)
            {
                ctx->f[0] = mul_s(dt, g.ldf(vel + kField[k]));
                g.stf(pos + kField[k], add_s(p[k], ctx->f[0]));
            }
            lastVel = vel;
        } while (i != count);
    }
    ret(ctx, lastVel);
}
} // namespace fn_002bec98

// ===== 0x2BED68 MergeIslands (was 002bed68_MergeIslands.cpp) =====
// 0x2BED68 MergeIslands (set, a, b, x, y): joins islands a and b (0x28-byte records: +0 rank, +4 size, +8/+0xC member list head/tail,
// +0x10/+0x14/+0x18 count/first/last of one link list, +0x1C/+0x20/+0x24 of another) and appends link x to the first list
// and y to the second (each when given). For a != b the higher rank (b on a tie, its rank then + 1) keeps everything, the
// other record is filled from the set's last record (set+8 + (count-1)*0x28, set+4 counts down) and its members relinked
#include "decomp_d.h"
namespace fn_002bed68 {
PS2X_DECOMP(0x2BED68, MergeIslands, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0), a = arg(ctx, 1), x = arg(ctx, 3), y = arg(ctx, 4);
    uint32_t b = arg(ctx, 2);
    // appends link at to the list whose count sits at list (first at +4, last at +8); v0 is left as the new count
    const auto append = [&](uint32_t island, uint32_t list, uint32_t at) {
        const uint32_t n = g.ld32(island + list);
        g.st32(at, 0);
        if (n == 0)
        {
            g.st32(island + list + 4, at);
            g.st32(island + list, 1);
            setReg(ctx, 2, 1);
        }
        else
        {
            const uint32_t last = g.ld32(island + list + 8);
            g.st32(island + list, n + 1);
            g.st32(last, at);
            setReg(ctx, 2, n + 1);
        }
        g.st32(island + list + 8, at);
    };
    if (a == b)
    {
        if (x != 0)
            append(b, 0x10, x);
        if (y != 0)
            append(a, 0x1C, y);
        retVoid(ctx);
        return;
    }
    const uint32_t rankA = g.ld32(a), rankB = g.ld32(b);
    uint32_t keep = a;
    if (!(rankB < rankA))
    {
        keep = b;
        b = a;
        if (rankB == rankA)
            g.st32(keep, rankB + 1);
    }
    const uint32_t gone = b;
    // the gone island's members go after the kept island's
    const uint32_t goneSize = g.ld32(gone + 4);
    g.st32(g.ld32(gone + 8), g.ld32(keep + 8));
    const uint32_t keepSize = g.ld32(keep + 4), goneHead = g.ld32(gone + 8), keepTail = g.ld32(keep + 0xC);
    g.st32(keep + 4, keepSize + goneSize);
    g.st32(keepTail + 8, goneHead);
    const uint32_t goneCount = g.ld32(gone + 0x10), goneTail = g.ld32(gone + 0xC);
    g.st32(goneHead + 4, 0);
    g.st32(keep + 0xC, goneTail);
    // then the two link lists
    for (uint32_t list = 0x10; list <= 0x1C; list += 0xC)
    {
        const uint32_t n = list == 0x10 ? goneCount : g.ld32(gone + list);
        if (n == 0)
            continue;
        const uint32_t have = g.ld32(keep + list);
        if (have == 0)
        {
            const uint32_t first = g.ld32(gone + list + 4);
            g.st32(keep + list, n);
            g.st32(keep + list + 4, first);
        }
        else
        {
            const uint32_t last = g.ld32(keep + list + 8), first = g.ld32(gone + list + 4);
            g.st32(keep + list, have + n);
            g.st32(last, first);
        }
        g.st32(keep + list + 8, g.ld32(gone + list + 8));
    }
    if (x != 0)
        append(keep, 0x10, x);
    if (y != 0)
        append(keep, 0x1C, y);
    // the set's last island moves into the freed record
    const uint32_t count = g.ld32(set + 4) - 1;
    g.st32(set + 4, count);
    if (count == 0)
    {
        ret(ctx, count + 1);
        return;
    }
    const uint32_t last = set + count * 0x28;
    uint64_t words[4];
    for (int i = 0; i < 4; ++i)
        words[i] = g.ldu64(last + 8 + i * 8);
    for (int i = 0; i < 4; ++i)
        g.stu64(gone + i * 8, words[i]);
    g.stu64(gone + 0x20, g.ldu64(last + 0x28));
    g.st32(g.ld32(gone + 8) + 4, gone);
    ret(ctx, last);
}
} // namespace fn_002bed68

// ===== 0x2BEFB0 BuildIslands_2BEFB0 (was 002befb0_BuildIslands_2BEFB0.cpp) =====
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
namespace fn_002befb0 {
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
} // namespace fn_002befb0

// ===== 0x2BFBD8 BuildSolverIslands_2BFBD8 (was 002bfbd8_BuildSolverIslands_2BFBD8.cpp) =====
// 0x2BFBD8 BuildSolverIslands_2BFBD8(islands, out, states, a3 unused, extraBodies, extraCount): copies the
// islands (islands +4 of them from +8, 0x28 bytes each) into the solver's block list out: out +4 = the block
// count, blocks from out +0x10 (0x28 each). Each block gets its bodies (island +4 of them in a list from +8: node
// +8 next, +0xC body) appended to the shared body array out +8 (block +0 points at its part, +0xC the count, +0x14
// the sum of the bodies' u16 +0xC), its joints (island +0x10 of them, list from +0x14 linking at joint +8)
// appended to out +0xC (block +8, +0x10 the count), and its contacts (island +0x1C, list from +0x20 linking at
// contact +0xD4) chained through contact +0xDC from block +4; +0x18 = 0. Then each extra body whose state (states
// + 16 x its u16 +0x20) is already set gets the state cleared; one that is not, and whose bit is set in its
// owner's mask (body +0x24 -> +0x60), gets a block of its own with just itself (its joints array part and contacts
// left alone). v0 is 0 when any loop ran.
#include "ps2x_decomp.h"
namespace fn_002bfbd8 {
PS2X_DECOMP(0x2BFBD8, BuildSolverIslands_2BFBD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t islands = arg(ctx, 0), out = arg(ctx, 1), states = arg(ctx, 2);
    const uint32_t extraBodies = arg(ctx, 4), extraCount = arg(ctx, 5);
    const uint32_t islandCount = g.ld32(islands + 4);
    const uint32_t blocks = g.ld32(out + 0x10);
    uint32_t bodiesUsed = 0, jointsUsed = 0, blockCount = 0;
    for (uint32_t i = 0; i < islandCount; ++i)
    {
        const uint32_t island = islands + 8 + 0x28 * i, block = blocks + 0x28 * i;
        const uint32_t bodyCount = g.ld32(island + 4), jointCount = g.ld32(island + 0x10);
        const uint32_t contactCount = g.ld32(island + 0x1C);
        // the bodies, and the sum of their row counts
        const uint32_t bodyPart = g.ld32(out + 8) + 4 * bodiesUsed;
        g.st32(block, bodyPart);
        uint32_t rows = 0, node = g.ld32(island + 8);
        for (uint32_t k = 0; k < bodyCount; ++k)
        {
            const uint32_t body = g.ld32(node + 0xC);
            node = g.ld32(node + 8);
            g.st32(bodyPart + 4 * k, body);
            rows += g.ld16(body + 0xC);
        }
        bodiesUsed += bodyCount;
        g.st32(block + 0x14, rows);
        g.st32(block + 0xC, bodyCount);
        // the joints
        const uint32_t jointPart = g.ld32(out + 0xC) + 4 * jointsUsed;
        g.st32(block + 8, jointPart);
        uint32_t link = g.ld32(island + 0x14);
        for (uint32_t k = 0; k < jointCount; ++k)
        {
            g.st32(jointPart + 4 * k, link - 8);
            link = g.ld32(link);
        }
        g.st32(block + 0x10, jointCount);
        jointsUsed += jointCount;
        // the contacts, chained through +0xDC
        link = g.ld32(island + 0x20);
        g.st32(block + 4, 0);
        uint32_t last = 0;
        for (uint32_t k = 0; k < contactCount; ++k)
        {
            const uint32_t contact = link - 0xD4;
            g.st32(k == 0 ? block + 4 : last + 0xDC, contact);
            last = contact;
            link = g.ld32(link);
        }
        if (last != 0)
            g.st32(last + 0xDC, 0);
        g.st32(block + 0x18, 0);
        blockCount = i + 1;
    }
    g.st32(out + 4, blockCount);
    if (islandCount != 0)
        setReg(ctx, 2, 0);
    // bodies outside the islands: each enabled one not yet handled gets a block of its own
    blockCount = islandCount;
    for (uint32_t k = 0; k < extraCount; ++k)
    {
        const uint32_t body = g.ld32(extraBodies + 4 * k);
        const uint32_t id = g.ld16(body + 0x20), state = states + 16 * id;
        if (g.ld32(state) != 0)
        {
            g.st32(state, 0);
            continue;
        }
        if (!(g.ld32(g.ld32(g.ld32(body + 0x24) + 0x60) + 4 * (id >> 5)) & (1u << (id & 31))))
            continue;
        const uint32_t slot = g.ld32(out + 8) + 4 * bodiesUsed, block = g.ld32(out + 0x10) + 0x28 * blockCount;
        g.st32(slot, body);
        g.st32(block + 0xC, 1);
        g.st32(block + 0x14, g.ld16(body + 0xC));
        g.st32(block + 0x18, 0);
        g.st32(block, slot);
        g.st32(block + 0x10, 0);
        g.st32(block + 4, 0);
        ++blockCount;
        ++bodiesUsed;
    }
    if (extraCount != 0)
        setReg(ctx, 2, 0);
    g.st32(out + 4, blockCount);
    retVoid(ctx);
}
} // namespace fn_002bfbd8

// ===== 0x2C01C0 BuildAndSolve (was 002c01c0_BuildAndSolve.cpp) =====
// 0x2C01C0 BuildAndSolve (a, b, rows, count, t0..t3, and two stack arguments): clears b +4 and the first word of each of count 16-byte
// rows, then calls 0x2BEFB0 (b, rows, count, t0, t1, t2, t3, stack 0; stack: stack 1) and 0x2BFBD8 (b, a, rows, count, t0, t1,
// t2, t3; stack: stack 0, stack 1). Returns what the second leaves
#include "decomp_d.h"
namespace fn_002c01c0 {
PS2X_DECOMP(0x2C01C0, BuildAndSolve, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = frame.at(0), in = frame.oldSp; // the caller's stack arguments
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), rows = arg(ctx, 2), count = arg(ctx, 3);
    const uint32_t t0 = arg(ctx, 4), t1 = arg(ctx, 5), t2 = arg(ctx, 6), t3 = arg(ctx, 7);
    const uint32_t stack0 = g.ld32(in), stack1 = g.ld32(in + 8);
    g.st32(b + 4, 0);
    for (uint32_t i = 0; i < count; ++i)
        g.st32(rows + i * 16, 0);
    g.st32(sp, stack1);
    jal(rdram, ctx, runtime, 0x2BEFB0u, {b, rows, count, t0, t1, t2, t3, stack0});
    g.st32(sp, stack0);
    g.st32(sp + 8, stack1);
    jal(rdram, ctx, runtime, 0x2BFBD8u, {b, a, rows, count, t0, t1, t2, t3});
    retVoid(ctx);
}
} // namespace fn_002c01c0

// ===== 0x2C0328 PackedSize (was 002c0328_PackedSize.cpp) =====
// 0x2C0328 PackedSize(desc): bytes for a block of desc->+8 16-byte items and desc->+0x10 - 1 0x28-byte records, each
// part rounded up to 16, plus a 0x30 header.
#include "ps2x_decomp.h"
namespace fn_002c0328 {
PS2X_DECOMP(0x2C0328, PackedSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    const uint32_t records = ((g.ld32(desc + 0x10) - 1) * 0x28u + 0xF) & ~0xFu;
    const uint32_t items = ((g.ld32(desc + 8) << 4) + 0xF) & ~0xFu;
    ret(ctx, records + 0x30 + items);
}
} // namespace fn_002c0328

// ===== 0x2C0368 MeshBlockSize (was 002c0368_MeshBlockSize.cpp) =====
// 0x2C0368 MeshBlockSize(desc): the bytes needed for a mesh block described by desc (x = +0x28, y = +0x14, z =
// +0x10), each part rounded up to 16 and the whole too: 2x*0x60 + 4 * up16(8x) + 4 * up16(4y) + up16(4z) +
// 5 * 16x + 2 * up16(64 * (4x / 3)). Added up in the original's order.
#include "ps2x_decomp.h"
namespace fn_002c0368 {
PS2X_DECOMP(0x2C0368, MeshBlockSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t x4 = g.ld32(desc + 0x28) << 2;
    const uint32_t y = g.ld32(desc + 0x14), z = g.ld32(desc + 0x10);
    const uint32_t third = x4 / 3;
    const uint32_t x = x4 >> 2;
    const uint32_t a0 = up16(x << 3), a1 = up16(y << 2), a2 = up16(z << 2), v1 = x << 4;
    const uint32_t a3 = up16(third << 6);
    uint32_t v = (x << 1) * 0x60u;
    v += a0 + a0 + a1 + a1 + a1 + a1 + a2 + a0 + a0 + v1 + v1 + v1 + v1 + v1 + a3 + a3;
    ret(ctx, up16(v));
}
} // namespace fn_002c0368

// ===== 0x2C0430 LayoutSolverBuffers_2C0430 (was 002c0430_LayoutSolverBuffers_2C0430.cpp) =====
// 0x2C0430 LayoutSolverBuffers_2C0430(arena, upload, layout, &base, n, m, k): carves the solver's work arrays
// for n rows, m bodies and k blocks out of the arena (cursor +8). The block starts at the cursor rounded up to 16
// (stored at *base), and the cursor moves past the whole size: 192 x (n / 4) bytes, then 8 x (n / 4) four times,
// 4m four times, 4k, 16 x (n / 4) five times and 64 x (n / 3) twice, each rounded up to 16 (signed divisions
// toward zero). Twelve of those parts are handed out in order to the layout's fields (+0, +0x1C, +0x28, +0x34,
// +0x10, +0x40, +4, +0x4C, +0x70, +0x64, +0x88, +0x94); a part that would end past the size gets 0 and the next
// one tries the same offset. The last two use *base read again. The layout's counts get n, m, k, n / 4 and 2 x (n
// / 4) rounded up to 16, and the upload header (+0 = 0x11004550, +0xC = 0x11004AA0, +8 and +0x14 = n rounded up).
// v0 is left at -16.
#include "ps2x_decomp.h"
namespace fn_002c0430 {
PS2X_DECOMP(0x2C0430, LayoutSolverBuffers_2C0430, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arena = arg(ctx, 0), upload = arg(ctx, 1), layout = arg(ctx, 2), baseAt = arg(ctx, 3);
    const int32_t n = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t m = arg(ctx, 5), k = arg(ctx, 6);
    auto align16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t quarter = static_cast<uint32_t>(n / 4), third = static_cast<uint32_t>(n / 3);
    const uint32_t rowsSize = quarter * 2 * 0x60;
    const uint32_t quarter8 = align16(quarter * 8), bodies4 = align16(m * 4), blocks4 = align16(k * 4);
    const uint32_t quarter16 = quarter * 16, third64 = align16(third * 64);
    const uint32_t size = rowsSize + 4 * quarter8 + 4 * bodies4 + blocks4 + 2 * quarter16 + 3 * align16(quarter16) +
                          2 * third64;
    const uint32_t base = align16(g.ld32(arena + 8));
    g.st32(baseAt, base);
    g.st32(arena + 8, align16(base + size));
    // the parts, in order; one that does not fit gets 0
    uint32_t used = 0;
    auto part = [&](uint32_t from, uint32_t bytes) -> uint32_t {
        if (static_cast<int32_t>(size) < static_cast<int32_t>(used + bytes))
            return 0;
        const uint32_t p = from + used;
        used += bytes;
        return p;
    };
    g.st32(layout + 0x00, part(base, rowsSize));
    g.st32(layout + 0x1C, part(base, quarter8));
    g.st32(layout + 0x28, part(base, quarter8));
    g.st32(layout + 0x34, part(base, bodies4));
    g.st32(layout + 0x10, part(base, bodies4));
    g.st32(layout + 0x40, part(base, bodies4));
    g.st32(layout + 0x04, part(base, bodies4));
    g.st32(layout + 0x4C, part(base, blocks4));
    g.st32(layout + 0x70, part(base, quarter8));
    g.st32(layout + 0x64, part(base, quarter8));
    const uint32_t base2 = g.ld32(baseAt);
    g.st32(layout + 0x88, part(base2, quarter16));
    const uint32_t last = part(base2, quarter16);
    // the counts
    const uint32_t n16 = align16(static_cast<uint32_t>(n)), m16 = align16(m), k16 = align16(k);
    const uint32_t quarter16s = align16(quarter), half16 = align16(quarter * 2);
    g.st32(layout + 0x94, last);
    g.st32(layout + 0x30, half16);
    g.st32(layout + 0x0C, m16);
    g.st32(layout + 0x54, k16);
    g.st32(layout + 0x6C, quarter16s);
    g.st32(layout + 0x9C, n16);
    g.st32(layout + 0x24, half16);
    g.st32(layout + 0x3C, m16);
    g.st32(layout + 0x18, m16);
    g.st32(layout + 0x48, m16);
    g.st32(layout + 0x78, quarter16s);
    g.st32(layout + 0x90, n16);
    g.st32(upload + 0x14, n16);
    g.st32(upload + 0x00, 0x11004550u);
    g.st32(upload + 0x0C, 0x11004AA0u);
    g.st32(upload + 0x08, n16);
    ret(ctx, 0xFFFFFFF0u);
}
} // namespace fn_002c0430

// ===== 0x2C0748 MeshBlockSize2 (was 002c0748_MeshBlockSize2.cpp) =====
// 0x2C0748 MeshBlockSize2(desc): like 0x2C0368 MeshBlockSize, for the other mesh kind (x = +0x28, w = +0x14,
// z = +0x10, t = +0x20 + +0x18): the parts each rounded up to 16 and the whole too, added up in the original's order.
#include "ps2x_decomp.h"
namespace fn_002c0748 {
PS2X_DECOMP(0x2C0748, MeshBlockSize2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t x = g.ld32(desc + 0x28);
    const uint32_t x4 = x << 2;
    const uint32_t t = g.ld32(desc + 0x20) + g.ld32(desc + 0x18);
    const uint32_t w = g.ld32(desc + 0x14), z = g.ld32(desc + 0x10);
    const uint32_t a1 = x << 4, t7 = w << 5;
    const uint32_t t4 = up16(t << 2);
    const uint32_t v1 = up16(x4 << 2);
    const uint32_t a3 = up16(z << 2);
    const uint32_t a2 = up16(x << 8);
    const uint32_t t0 = up16(t << 3);
    const uint32_t t3 = up16((x4 / 3) << 2);
    const uint32_t w30 = up16(w * 0x30u);
    uint32_t v = (a1 << 1) + t7 + (t << 6) + t4 + v1 + v1 + a3 + a3;
    v += w30 + w30 + t7 + a2;
    for (int i = 0; i < 12; ++i)
        v += a1;
    v += t3 + t0 + t4 + a3 + a3 + a3 + a3;
    ret(ctx, up16(v));
}
} // namespace fn_002c0748

// ===== 0x2C0880 LayoutSolverArrays_2C0880 (was 002c0880_LayoutSolverArrays_2C0880.cpp) =====
// 0x2C0880 LayoutSolverArrays_2C0880(arena, upload, layout, &base, n, m, k, j): the bigger sibling of
// LayoutSolverBuffers_2C0430: carves 29 arrays for n rows, m bodies, k blocks and j joints out of the arena
// (cursor +8, start rounded up to 16 into *base). Sizes, each rounded up to 16: 4n (14 times, two spare), 32m
// twice, 64k, 4k twice, 16 x (n / 4) twice, 4j six times, 48m twice, 64n, 4 x (n / 3) and 8k (signed divisions
// toward zero). The first seven go to the upload header (+0x30, +0x48, +0x3C, +0xC, +0, +0x54, +0x60), the rest to
// the layout; a part that would end past the size gets 0 and the next one tries the same offset. *base is read
// again for the layout's +0x10 and +0x7C runs. Both get their counts (n, m, k, j, n / 3; the header +0x18 / +0x24
// = 0x11004000 and n rounded up), and the sizes 4n x 10 and 8k stay on the stack as the game leaves them. v0 is
// left at 3.
#include "ps2x_decomp.h"
namespace fn_002c0880 {
PS2X_DECOMP(0x2C0880, LayoutSolverArrays_2C0880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arena = arg(ctx, 0), upload = arg(ctx, 1), layout = arg(ctx, 2), baseAt = arg(ctx, 3);
    const int32_t n = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t m = arg(ctx, 5), k = arg(ctx, 6), j = arg(ctx, 7);
    const Frame frame(ctx, 0xC0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto align16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t rows4 = align16(static_cast<uint32_t>(n) * 4);
    g.st32(at(0), m);
    for (uint32_t o = 4; o <= 0x28; o += 4)
        g.st32(at(o), rows4);
    const uint32_t bodies32 = align16(m * 32), blocks64 = align16(k * 64), blocks4 = align16(k * 4);
    const uint32_t quarter16 = static_cast<uint32_t>(n / 4) * 16, joints4 = align16(j * 4);
    const uint32_t bodies48 = align16(m * 48), rows64 = align16(static_cast<uint32_t>(n) * 64);
    const uint32_t blocks8 = align16(k * 8), third4 = align16(static_cast<uint32_t>(n / 3) * 4);
    g.st32(at(0x2C), blocks8);
    const uint32_t size = 14 * rows4 + 2 * bodies32 + blocks64 + 2 * blocks4 + 2 * quarter16 + 6 * joints4 +
                          2 * bodies48 + rows64 + third4 + blocks8;
    const uint32_t base = align16(g.ld32(arena + 8));
    g.st32(baseAt, base);
    g.st32(upload + 0x24, 0x11004000u);
    g.st32(upload + 0x18, 0x11004000u);
    g.st32(arena + 8, align16(base + size));
    // the parts, in order; one that does not fit gets 0
    uint32_t used = 0;
    auto part = [&](uint32_t from, uint32_t bytes) -> uint32_t {
        if (static_cast<int32_t>(size) < static_cast<int32_t>(used + bytes))
            return 0;
        const uint32_t p = from + used;
        used += bytes;
        return p;
    };
    g.st32(upload + 0x30, part(base, bodies32));
    g.st32(upload + 0x48, part(base, blocks64));
    g.st32(upload + 0x3C, part(base, blocks4));
    g.st32(upload + 0x0C, part(base, quarter16));
    g.st32(upload + 0x00, part(base, quarter16));
    g.st32(upload + 0x54, part(base, joints4));
    g.st32(upload + 0x60, part(base, joints4));
    const uint32_t n16 = align16(static_cast<uint32_t>(n));
    for (uint32_t o : {0x64u, 0x28u, 0x1Cu, 0x34u, 0x4Cu, 0x40u, 0x10u, 0x04u, 0x58u})
        g.st32(upload + o, 0);
    for (uint32_t o : {0x08u, 0x2Cu, 0x20u, 0x14u})
        g.st32(upload + o, n16);
    g.st32(upload + 0x38, m);
    g.st32(upload + 0x50, k);
    g.st32(upload + 0x44, k);
    g.st32(upload + 0x5C, j);
    g.st32(upload + 0x68, j);
    g.st32(layout + 0x118, part(base, bodies48));
    g.st32(layout + 0x10C, part(base, bodies32));
    g.st32(layout + 0x000, part(base, rows64));
    const uint32_t base2 = g.ld32(baseAt);
    for (uint32_t o : {0x10u, 0x1Cu, 0x28u, 0x34u, 0x40u, 0x4Cu, 0x58u, 0x88u, 0x64u, 0x70u})
        g.st32(layout + o, part(base2, rows4));
    const uint32_t base3 = g.ld32(baseAt);
    g.st32(layout + 0x7C, part(base3, rows4));
    g.st32(layout + 0x94, part(base3, rows4));
    g.st32(layout + 0xA0, part(base3, third4));
    g.st32(layout + 0xAC, part(base3, blocks8));
    g.st32(layout + 0xB8, part(base3, blocks4));
    for (uint32_t o : {0xC4u, 0xD0u, 0xDCu, 0xE8u})
        g.st32(layout + o, part(base3, joints4));
    // the counts
    for (uint32_t o : {0x0Cu, 0x18u, 0x24u, 0x30u, 0x3Cu, 0x48u, 0x54u, 0x60u, 0x90u, 0x6Cu, 0x78u, 0x84u, 0x9Cu})
        g.st32(layout + o, static_cast<uint32_t>(n));
    g.st32(layout + 0x114, m);
    g.st32(layout + 0x120, m);
    for (uint32_t o : {0xF0u, 0xCCu, 0xD8u, 0xE4u})
        g.st32(layout + o, j);
    g.st32(layout + 0xC0, k);
    g.st32(layout + 0xB4, k);
    g.st32(layout + 0xA8, static_cast<uint32_t>(n / 3));
    ret(ctx, 3);
}
} // namespace fn_002c0880

// ===== 0x2C0EB0 Return0_2C0EB0 (was 002c0eb0_Return0_2C0EB0.cpp) =====
// 0x2C0EB0 Return0_2C0EB0(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_002c0eb0 {
PS2X_DECOMP(0x2C0EB0, Return0_2C0EB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_002c0eb0

// ===== 0x2C0EB8 InitMixer (was 002c0eb8_InitMixer.cpp) =====
// 0x2C0EB8 InitMixer(obj, p, n, value): sets the sizes of a buffer of n bytes (n/4 words, n/2 halves) in p and obj
// and zeroes p's counters; returns n/2.
#include "ps2x_decomp.h"
namespace fn_002c0eb8 {
PS2X_DECOMP(0x2C0EB8, InitMixer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), n = arg(ctx, 2), value = arg(ctx, 3);
    g.st32(p + 0x7C, value);
    // n / 4 rounded toward 0 (the sign test looks at the whole 64-bit register, as the code does)
    const uint32_t rounded = static_cast<int64_t>(reg64(ctx, 6)) > -1 ? n : n + 3;
    g.st32(p + 0x20, 0);
    const uint32_t words = static_cast<uint32_t>(static_cast<int32_t>(rounded) >> 2);
    g.st32(p + 0x2C, 0);
    g.st32(p + 0x84, words);
    g.st32(p + 0x80, words << 1);
    g.st32(p + 0x38, 0);
    g.st32(p + 0x14, 0);
    g.st32(p + 0x44, 0);
    g.st32(p + 8, 0);
    g.st32(p + 0x50, 0);
    g.st32(p + 0x74, 0);
    g.st32(p + 0x68, 0);
    g.st32(p + 0x8C, words);
    g.st32(p + 0x98, words);
    g.st32(obj + 0x10, words);
    g.st32(obj + 4, words);
    ret(ctx, words << 1);
}
} // namespace fn_002c0eb8

// ===== 0x2C0F18 Reset2C0F18 (was 002c0f18_Reset2C0F18.cpp) =====
// 0x2C0F18 Reset2C0F18 (obj, rec): obj->+0x11C = obj->+0x110 = 0, 0x2BDD88(obj, rec), then rec's +0x10 +0x40 +0x4C +0x34 +4 = 0;
// returns what 0x2BDD88 returns
#include "decomp_d.h"
namespace fn_002c0f18 {
PS2X_DECOMP(0x2C0F18, Reset2C0F18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), rec = arg(ctx, 1);
    g.st32(obj + 0x11C, 0);
    g.st32(obj + 0x110, 0);
    jal(rdram, ctx, runtime, 0x2BDD88u);
    for (uint32_t o : {0x10u, 0x40u, 0x4Cu, 0x34u, 4u})
        g.st32(rec + o, 0);
    retVoid(ctx);
}
} // namespace fn_002c0f18

// ===== 0x2C0F60 TransformTableEntry (was 002c0f60_TransformTableEntry.cpp) =====
// 0x2C0F60 TransformTableEntry (table, out, m, i, j t0, k t1): entry e = table->+0 + i*0x100 + j*0x40 + k*0x20. out.pos (+0..8) =
// e.pos * m->+0xC (the scale, read again for each field); out.dir (+0x10..0x18) = e.dir (+0x10) times the 3x3 part of
// m (rows at +0, +0x10, +0x20): out[4 + r] = e.x*m[r][0] + e.y*m[r][1] + e.z*m[r][2]. v0 = &e.dir.y, f0 = out.dir.z
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002c0f60 {
PS2X_DECOMP(0x2C0F60, TransformTableEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1), m = arg(ctx, 2);
    const uint32_t e = g.ld32(arg(ctx, 0)) + (arg(ctx, 3) << 8) + ((reg(ctx, 9) << 5) + (reg(ctx, 8) << 6));
    for (uint32_t f = 0; f < 3; ++f)
        g.stf(out + f * 4, mul_s(g.ldf(e + f * 4), g.ldf(m + 0xC)));
    const uint32_t dir = e + 0x10;
    float last = 0;
    for (uint32_t r = 0; r < 3; ++r)
    {
        const uint32_t row = m + r * 0x10;
        last = add_s(add_s(mul_s(g.ldf(dir), g.ldf(row)), mul_s(g.ldf(dir + 4), g.ldf(row + 4))),
                     mul_s(g.ldf(dir + 8), g.ldf(row + 8)));
        g.stf(out + 0x10 + r * 4, last);
    }
    ctx->f[0] = last;
    ret(ctx, dir + 4);
}
} // namespace fn_002c0f60

// ===== 0x2C1060 ScaleSolverRows_2C1060 (was 002c1060_ScaleSolverRows_2C1060.cpp) =====
// 0x2C1060 ScaleSolverRows_2C1060(&rows, &lo, &hi, &loB, &hiB, &diag, &rhs, &out, [stack] &frames, f12 k): the
// nine arguments point at 12-byte array descriptors (+0 the array, +4 the count); the function copies them to its
// stack (the first as 16 bytes). For each of the out count rows i (row blocks of 0x100 at rows +0 + 256i: four
// sub-rows of 0x40, each four 3-vectors; bodies at block +0xC and +0x2C, -1 none): each sub-row c's squared length
// is summed through TransformTableEntry_2C0F60 (table = the rows descriptor, out at sp+0x90, the body's frame from
// frames + 0x30 x id, t1 = 0 for the first body, 1 for the second), plus k x diag[i][c]. Each nonzero sum s
// becomes 1 / sqrt(s) (r), and s x r is kept as well. The sub-row is scaled by r; the limits lo/loB (unless equal
// to the constant at 0x6B3B10) and hi/hiB (unless equal to 0x6B3B14) by s x r; diag by r squared; rhs and out by
// r. v0 is left at &diag[last], or the stack argument with no rows; f0 at the last product.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002c1060 {
PS2X_DECOMP(0x2C1060, ScaleSolverRows_2C1060, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1A0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    const float k = ctx->f[12];
    // the descriptors' copies: rows +0 (16 bytes), lo +0x10, hi +0x20, loB +0x30, hiB +0x40, diag +0x50, rhs +0x60,
    // out +0x70, frames +0x80
    auto copy12 = [&](uint32_t from, uint32_t to) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    g.stu64(at(0), g.ldu64(arg(ctx, 0)));
    g.stu64(at(8), g.ldu64(arg(ctx, 0) + 8));
    const uint32_t framesAt = g.ld32(at(0x1A0));
    copy12(arg(ctx, 1), at(0x10));
    copy12(arg(ctx, 2), at(0x20));
    copy12(arg(ctx, 3), at(0x30));
    copy12(arg(ctx, 4), at(0x40));
    copy12(arg(ctx, 5), at(0x50));
    g.st32(at(0xD0), at(0x50));
    copy12(arg(ctx, 6), at(0x60));
    g.st32(at(0xD4), at(0x60));
    g.st32(at(0xD8), at(0x70));
    copy12(arg(ctx, 7), at(0x70));
    copy12(framesAt, at(0x80));
    g.st32(at(0xDC), at(0x80));
    const uint32_t count = g.ld32(at(0x74));
    g.st32(at(0xE0), count);
    if (count == 0)
    {
        ret(ctx, framesAt);
        return;
    }
    const uint32_t entry = at(0x90), sums = at(0xB0), scaled = at(0xC0);
    const float lowFree = g.ldf(0x6B3B10u), highFree = g.ldf(0x6B3B14u);
    float f0 = 0.0f;
    uint32_t i = 0;
    do
    {
        for (uint32_t o = 0; o < 0x20; o += 4)
            g.st32(sums + o, 0);
        g.st32(at(0xE4), i * 256);
        const uint32_t block = g.ld32(at(0)) + i * 256;
        const int32_t bodyA = static_cast<int32_t>(g.ld32(block + 0xC));
        const int32_t bodyB = static_cast<int32_t>(g.ld32(block + 0x2C));
        // each sub-row's squared length, per body
        auto addBody = [&](int32_t body, uint32_t which) {
            const uint32_t bodyFrame = g.ld32(g.ld32(at(0xDC))) + static_cast<uint32_t>(body) * 0x30;
            for (uint32_t c = 0; c < 4; ++c)
            {
                call(rdram, ctx, runtime, 0x2C0F60u, {at(0), entry, bodyFrame, i, c, which});
                const float x0 = g.ldf(entry), x1 = g.ldf(entry + 4), x2 = g.ldf(entry + 8);
                const float y0 = g.ldf(entry + 0x10), y1 = g.ldf(entry + 0x14), y2 = g.ldf(entry + 0x18);
                float sq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x0, x0), FPU_MUL_S(x1, x1)), FPU_MUL_S(x2, x2));
                sq = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(sq, FPU_MUL_S(y0, y0)), FPU_MUL_S(y1, y1)), FPU_MUL_S(y2, y2));
                g.stf(sums + 4 * c, FPU_ADD_S(g.ldf(sums + 4 * c), sq));
            }
        };
        if (bodyA != -1)
            addBody(bodyA, 0);
        if (bodyB != -1)
            addBody(bodyB, 1);
        const uint32_t diag = g.ld32(at(0x50)) + i * 16;
        for (uint32_t c = 0; c < 4; ++c)
            g.stf(sums + 4 * c, FPU_ADD_S(g.ldf(sums + 4 * c), FPU_MUL_S(k, g.ldf(diag + 4 * c))));
        for (uint32_t c = 0; c < 4; ++c)
        {
            const float s = g.ldf(sums + 4 * c);
            if (!setCC(ctx, FPU_C_EQ_S(s, 0.0f)))
            {
                const float r = FPU_RSQRT_S(1.0f, s);
                g.stf(sums + 4 * c, r);
                g.stf(scaled + 4 * c, FPU_MUL_S(s, r));
            }
        }
        // the sub-rows
        const uint32_t rowBlock = g.ld32(at(0)) + g.ld32(at(0xE4));
        for (uint32_t c = 0; c < 4; ++c)
            for (uint32_t v = 0; v < 4; ++v)
                for (uint32_t o = 0; o < 12; o += 4)
                {
                    const uint32_t a = rowBlock + 0x40 * c + 0x10 * v + o;
                    g.stf(a, FPU_MUL_S(g.ldf(a), g.ldf(sums + 4 * c)));
                }
        // the limits, unless free
        auto limits = [&](uint32_t descAt, float free) {
            for (uint32_t c = 0; c < 4; ++c)
            {
                const uint32_t a = g.ld32(descAt) + i * 16 + 4 * c;
                const float v = g.ldf(a);
                if (!setCC(ctx, FPU_C_EQ_S(v, free)))
                    g.stf(a, FPU_MUL_S(v, g.ldf(scaled + 4 * c)));
            }
        };
        limits(at(0x10), lowFree);
        limits(at(0x20), highFree);
        limits(at(0x30), lowFree);
        limits(at(0x40), highFree);
        // diag by r squared, rhs and out by r
        const uint32_t d = g.ld32(g.ld32(at(0xD0))) + i * 16;
        const uint32_t rhs = g.ld32(g.ld32(at(0xD4))) + i * 16, out = g.ld32(g.ld32(at(0xD8))) + i * 16;
        for (uint32_t c = 0; c < 4; ++c)
        {
            const float r = g.ldf(sums + 4 * c);
            g.stf(d + 4 * c, FPU_MUL_S(g.ldf(d + 4 * c), FPU_MUL_S(r, r)));
        }
        for (uint32_t c = 0; c < 4; ++c)
            g.stf(rhs + 4 * c, FPU_MUL_S(g.ldf(rhs + 4 * c), g.ldf(sums + 4 * c)));
        for (uint32_t c = 0; c < 4; ++c)
        {
            f0 = FPU_MUL_S(g.ldf(out + 4 * c), g.ldf(sums + 4 * c));
            g.stf(out + 4 * c, f0);
        }
        setReg(ctx, 2, d);
        ++i;
    } while (i != g.ld32(at(0xE0)));
    ctx->f[0] = f0;
    retVoid(ctx);
}
} // namespace fn_002c1060

// ===== 0x2C1BF0 AssignToBins (was 002c1bf0_AssignToBins.cpp) =====
// 0x2C1BF0 AssignToBins(obj): spreads the list at obj->+0x28 (next at +0, size: u16 at (node->+8)->+0x28) over 4 bins
// of the capacity at gp-0x7048 (u16): bins at obj+8 = {first node, space left}, in order, moving to the next bin when
// a node doesn't fit. Each node's data gets its order (+0x24) and bin (+0x22); obj->+0x2C = last bin used,
// obj->+0x38 = total size. Returns 0 if they didn't fit in 4 bins, else 1.
#include "ps2x_decomp.h"
namespace fn_002c1bf0 {
PS2X_DECOMP(0x2C1BF0, AssignToBins, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t cap = g.ld16(reg(ctx, 28) - 0x7048u);
    uint32_t node = g.ld32(obj + 0x28);
    for (uint32_t i : {1u, 0u, 7u, 6u, 3u, 2u, 5u, 4u}) // the original's store order
        g.st32(obj + 8 + i * 4, (i & 1) ? cap : 0);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x2C, 0);
    uint32_t ok = 1, bin = 0, order = 0;
    uint32_t item = obj + 8, space = obj + 0xC;
    while (node != 0)
    {
        if (g.ld32(space) < g.ld16(g.ld32(node + 8) + 0x28))
        {
            if (bin >= 3)
                ok = 0;
            else
            {
                ++bin;
                item += 8;
                space += 8;
                g.st32(obj + 0x2C, bin);
            }
        }
        const uint32_t data = g.ld32(node + 8);
        const uint32_t left = g.ld32(space);
        const uint32_t size = g.ld16(data + 0x28);
        g.st32(item, node);
        g.st32(space, left - size);
        g.st16(data + 0x24, static_cast<uint16_t>(order));
        const uint32_t total = g.ld32(obj + 0x38);
        ++order;
        node = g.ld32(node);
        g.st16(data + 0x22, static_cast<uint16_t>(bin));
        g.st32(obj + 0x38, total + size);
    }
    ret(ctx, ok);
}
} // namespace fn_002c1bf0

// ===== 0x2C1CB8 MergeBinSets (was 002c1cb8_MergeBinSets.cpp) =====
// 0x2C1CB8 MergeBinSets(a, b): merges the one of a / b at the higher address into the lower one (see AssignToBins):
// the totals at +0x30..+0x44 are added, the source's node list (+0x28) is linked after the last bin's first node of
// the target (bins at +8, last bin number +0x2C), that bin then gets the source's last bin's node, and the source's
// +4 points at the target. Returns the target.
#include "ps2x_decomp.h"
namespace fn_002c1cb8 {
PS2X_DECOMP(0x2C1CB8, MergeBinSets, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t a2C = g.ld32(a + 0x2C), b2C = g.ld32(b + 0x2C);
    const bool aFirst = a < b;
    const uint32_t d = aFirst ? a : b, s = aFirst ? b : a;
    const uint32_t dBin = aFirst ? a2C : b2C, sBin = aFirst ? b2C : a2C;
    // (the original's exact order of loads and stores, so overlapping objects come out the same)
    const uint32_t s3C = g.ld32(s + 0x3C), d3C = g.ld32(d + 0x3C), d40 = g.ld32(d + 0x40), d38 = g.ld32(d + 0x38);
    g.st32(d + 0x3C, d3C + s3C);
    const uint32_t dLast = d + 8 + dBin * 8, sLast = s + sBin * 8 + 8;
    const uint32_t last = g.ld32(dLast), s40 = g.ld32(s + 0x40), s28 = g.ld32(s + 0x28), d44 = g.ld32(d + 0x44);
    g.st32(d + 0x40, d40 + s40);
    g.st32(last, s28);
    const uint32_t s38 = g.ld32(s + 0x38), head = g.ld32(s + 0x28), last2 = g.ld32(dLast);
    g.st32(d + 0x38, d38 + s38);
    g.st32(head + 4, last2);
    const uint32_t s44 = g.ld32(s + 0x44), d30 = g.ld32(d + 0x30), sl = g.ld32(sLast);
    g.st32(d + 0x44, d44 + s44);
    g.st32(dLast, sl);
    const uint32_t s30 = g.ld32(s + 0x30), d34 = g.ld32(d + 0x34);
    g.st32(s + 4, d);
    g.st32(d + 0x30, d30 + s30);
    g.st32(d + 0x34, d34 + g.ld32(s + 0x34));
    setReg64(ctx, 2, reg64(ctx, aFirst ? 4 : 5));
    retVoid(ctx);
}
} // namespace fn_002c1cb8

// ===== 0x2C1E10 SplitContact (was 002c1e10_SplitContact.cpp) =====
// 0x2C1E10 SplitContact (world, chain, contact): splits a contact between two sub-parts: when a free record is left (world+0x8C, 0xE0 bytes,
// used +0x90 of +0x94) the contact is copied there (keeping the record's +0xB0) and pushed on chain (+4, linked at +0xDC).
// Each point's offsets are rebuilt by 0x2ADF58 against the other side's part (zeroed when it has none), the normal impulse
// (+0x18) is halved and shared, and the second body's joint list (+0x2C when +8 bit 0x40) is moved to the copy. Then the
// contact keeps body A (+0xB4) only and the copy body B (+0xBC); without a copy the part's and island's row counts are
// given back (0x2C1BF0). Returns the copy (0 when none)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002c1e10 {
PS2X_DECOMP(0x2C1E10, SplitContact, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t w = arg(ctx, 0), chain = arg(ctx, 1), src = arg(ctx, 2);
    const uint32_t sp = frame.at(0);
    const uint32_t islands = g.ld32(w + 0xE8);
    const uint32_t used = g.ld32(w + 0x90);
    uint32_t copy = 0;
    if (used < g.ld32(w + 0x94))
    {
        g.st32(w + 0x90, used + 1);
        copy = g.ld32(w + 0x8C) + used * 0xE0;
        const uint32_t keep = g.ld32(copy + 0xB0);
        uint64_t words[4] = {};
        for (uint32_t o = 0; o < 0xE0; o += 0x20)
        {
            for (int k = 0; k < 4; ++k)
                words[k] = g.ldu64(src + o + k * 8);
            for (int k = 0; k < 4; ++k)
                g.stu64(copy + o + k * 8, words[k]);
        }
        // the copy loop leaves its last words in a3 / t0-t2, which the first call below still sees
        setReg(ctx, 7, src + 0xE0);
        setReg64(ctx, 8, words[1]);
        setReg64(ctx, 9, words[2]);
        setReg64(ctx, 10, words[3]);
        const uint32_t head = g.ld32(chain + 4);
        g.st32(copy + 0xB0, keep);
        g.st32(copy + 0xDC, head);
        g.st32(chain + 4, copy);
    }
    else
    {
        setReg(ctx, 7, w);
        setReg(ctx, 8, used);
    }
    const uint32_t bodyB = g.ld32(src + 0xBC), bodyA = g.ld32(src + 0xB4);
    g.st32(sp, bodyA);
    const uint32_t partA = g.ld16(src + 0xB8) != 0xFFFF ? g.ld32(g.ld32(bodyA + 0x10) + g.ld16(src + 0xB8) * 0xC + 4) : 0;
    const uint32_t partB = g.ld16(src + 0xC0) != 0xFFFF ? g.ld32(g.ld32(bodyB + 0x10) + g.ld16(src + 0xC0) * 0xC + 4) : 0;
    if (g.ld32(src + 0xAC) != 0)
    {
        g.st32(sp + 4, src + 0x18);
        const auto zero3 = [&](uint32_t p) {
            g.st32(p + 0x20, 0);
            g.st32(p + 0x28, 0);
            g.st32(p + 0x24, 0);
        };
        for (uint32_t i = 0; i < g.ld32(src + 0xAC); ++i)
        {
            const uint32_t off = i * 0x28;
            if (partA != 0)
                jal(rdram, ctx, runtime, 0x2ADF58u, {partB, src + off + 0xC, src + off + 0x20});
            else
                zero3(src + off);
            if (copy == 0)
                continue;
            if (partB != 0)
                jal(rdram, ctx, runtime, 0x2ADF58u, {partA, src + off + 0xC, copy + off + 0x20});
            else
                zero3(copy + off);
            const uint32_t impulse = g.ld32(sp + 4) + off;
            const uint32_t flags = g.ld32(bodyB + 8);
            ctx->f[0] = mul_s(g.ldf(impulse), 0.5f);
            g.stf(impulse, ctx->f[0]);
            g.stf(copy + 0x18 + off, ctx->f[0]);
            for (uint32_t joint = (flags & 0x40) != 0 ? g.ld32(bodyB + 0x2C) : 0; joint != 0; joint = g.ld32(joint + 0x10))
                if (g.ld32(joint + 0xC) == src)
                {
                    g.st32(joint + 0xC, copy);
                    break;
                }
        }
    }
    g.st32(src + 0xBC, 0);
    g.st16(src + 0xC0, 0xFFFF);
    g.st32(src + 0xD4, g.ld32(islands + g.ld16(g.ld32(sp) + 0x20) * 4));
    if (copy != 0)
    {
        g.st32(copy + 0xB4, 0);
        g.st16(copy + 0xB8, 0xFFFF);
        g.st32(copy + 0xD4, g.ld32(islands + g.ld16(bodyB + 0x20) * 4));
        ret(ctx, copy);
        return;
    }
    // no copy: give the rows back to the part and the island
    const uint32_t island = g.ld32(islands + g.ld16(bodyB + 0x20) * 4);
    const uint32_t points = g.ld32(src + 0xAC);
    const uint32_t partRows = g.ld16(partB + 0x28);
    const uint32_t rows = points * 3 + 3, rounded = rows & ~3u, quads = rows >> 2;
    const uint32_t partGroups = g.ld16(partB + 0x2A);
    const uint32_t islandRows = g.ld32(island + 0x38) - quads, islandGroups = g.ld32(island + 0x44) - rounded;
    g.st16(partB + 0x2A, partGroups - rounded);
    g.st32(island + 0x38, islandRows);
    g.st16(partB + 0x28, partRows - quads);
    g.st32(island + 0x44, islandGroups);
    setReg(ctx, 8, partRows - quads); // t0, a1, a2 still hold the new counts
    jal(rdram, ctx, runtime, 0x2C1BF0u, {island, islandRows, islandGroups, island});
    ret(ctx, 0);
}
} // namespace fn_002c1e10

// ===== 0x2C2198 SplitBlocks_2C2198 (was 002c2198_SplitBlocks_2C2198.cpp) =====
// 0x2C2198 SplitBlocks_2C2198(world): splits the solver's blocks (world +0xD4, +0xC8 of them, 0x28 each) into
// pieces whose rows fit. World +0xE4 = the bins (0x4C each, one per body of a block), +0xE8 a table from body id
// (u16 +0x20) to bin, +0xEC the node store, +0xF0 a scratch joint list, +0x44 the row budget; gp-0x7048 (u16, the
// rows one slot holds) = 0x28. For each block not flagged (+0x18 bit 0; +0 bodies, +4 contacts chained through
// +0xDC, +8 joints, +0xC / +0x10 their counts), the bodies' parts (body +0x10 rows of 0xC, the part at +4; part
// +0x26 / +0x28 rows, +0x2A words) count the rows of their joints (CountDrawPasses_2BDEC0) and contacts ((3 x
// points + 3) / 4, points at +0xAC); a part over gp-0x7048 sheds contacts (beyond that many dropped, the others
// cut to the deepest point). Over the budget, or not fitting 4 slots or 0x155 words, the block is laid out by
// sets: bins joined through their joints (MergeBinSets_2C1CB8, union-find at bin +4), each set assigned
// (AssignToBins_2C1BF0; 0 ends the call with 0) and given a share; each contact's points cut to the shares and
// word room and its rows placed in the parts' slots (else dropped, gp-0x7558 = 1); contacts joining two sets merge
// them when they fit, else go to SplitContact_2C1E10; then each set gets a block (the first this one, the others
// appended), with its bodies, joints and contacts. Last, every block's parts are filled into 4 slots (block u16
// +0x20.. +0x26, +0x1C the total). Returns world. A both-ends-dead contact or a slot list that runs out without
// reaching the part makes the game's slot fit go round for good (copied).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: divu by 0 leaves lo all ones and the dividend in HI, and the break does not stop the game; the
// EE's break 7 traps (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002c2198 {
PS2X_DECOMP(0x2C2198, SplitBlocks_2C2198, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0);
    const Frame frame(ctx, 0x170);
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto limit = [&]() { return static_cast<uint32_t>(g.ld16(gp - 0x7048)); };
    auto mirror = [&](int r, uint32_t v) { setReg(ctx, r, v); }; // t1 t2 t3 as the game leaves them, for the calls
    auto add16 = [&](uint32_t a, uint32_t v) { g.st16(a, static_cast<uint16_t>(g.ld16(a) + v)); };
    const uint32_t bins = g.ld32(world + 0xE4), table = g.ld32(world + 0xE8);
    g.st32(at(0xA0), world);
    g.st32(at(0xA4), 0);
    g.st32(at(0xA8), bins);
    g.st16(gp - 0x7048, 0x28);
    g.st32(at(0xAC), table);
    const uint32_t blockCount = g.ld32(world + 0xC8);
    g.st32(at(0xB0), blockCount);
    // a body's part for row i (body +0x10: rows of 0xC, the part at +4)
    auto part = [&](uint32_t body, uint32_t i) { return g.ld32(g.ld32(body + 0x10) + 0xC * i + 4); };
    // the body is live: its bit (u16 +0x20) is set in its owner's mask (+0x24 -> +0x60)
    auto live = [&](uint32_t body) {
        const uint32_t owner = g.ld32(body + 0x24);
        if (owner == 0)
            return false;
        const uint32_t id = g.ld16(body + 0x20);
        return (g.ld32(g.ld32(owner + 0x60) + 4 * (id >> 5)) & (1u << (id & 31))) != 0;
    };
    auto liveEnd = [&](uint32_t obj, uint32_t end) { return g.ld16(obj + end + 4) != 0xFFFF && live(g.ld32(obj + end)); };
    // the bin's set root (bin +4 the parent), pointing the bins on the way straight at it
    auto find = [&](uint32_t bin) {
        uint32_t root = bin;
        while (g.ld32(root + 4) != 0)
            root = g.ld32(root + 4);
        while (bin != root)
        {
            const uint32_t next = g.ld32(bin + 4);
            g.st32(bin + 4, root);
            bin = next;
        }
        return root;
    };
    auto binOf = [&](uint32_t body) { return g.ld32(table + 4 * g.ld16(body + 0x20)); };
    auto setOf = [&](uint32_t obj, uint32_t end) { return find(binOf(g.ld32(obj + end))); };
    // fits need more rows into the 4 slots (node at nodes + 4k, room at frees + 4k) from target's slot (u16 +0x22) on:
    // a slot without room hands back the parts at its end (walking back through the nodes' +4) until there is room,
    // and they move on to the next slot; reaching target's own node moves target on as well
    auto place = [&](uint32_t target, uint32_t nodes, uint32_t frees, uint32_t need) {
        uint32_t k = g.ld16(target + 0x22);
        if (k >= 4)
            return false;
        const auto done = [&](bool ok) {
            mirror(9, frees + 4 * k);
            mirror(10, 4 * k);
            mirror(11, nodes + 4 * k);
            return ok;
        };
        uint32_t last = 0;
        while (k < 4)
        {
            uint32_t node = g.ld32(nodes + 4 * k), room = g.ld32(frees + 4 * k), passed = 0;
            if (node == 0)
                node = last;
            last = node;
            if (node == 0)
                continue; // (the game goes round this slot for good)
            g.st32(nodes + 4 * k, node);
            if (room >= need)
            {
                g.st32(frees + 4 * k, room - need);
                return done(true);
            }
            for (;;)
            {
                if (k == 3)
                    return done(false);
                const uint32_t p = g.ld32(node + 8);
                if (p == target)
                {
                    const uint32_t quads = g.ld16(target + 0x28);
                    g.st32(frees + 4 * k, room + quads);
                    need += passed + quads;
                    g.st32(nodes + 4 * k, g.ld32(node + 4));
                    ++k;
                    break;
                }
                const uint32_t quads = g.ld16(p + 0x28);
                node = g.ld32(node + 4);
                passed += quads;
                room += quads;
                if (node == 0)
                    break; // (the same slot again)
                g.st32(nodes + 4 * k, node);
                if (room < need)
                    continue;
                g.st32(frees + 4 * k, room - need);
                if (passed == 0)
                    return done(true);
                if (k >= 3)
                    return done(false);
                need = passed;
                ++k;
                break;
            }
        }
        return done(false);
    };
    for (uint32_t b = 0; b < blockCount; ++b)
    {
        g.st32(at(0xC0), 0x28 * b);
        const uint32_t block = g.ld32(world + 0xD4) + 0x28 * b;
        if (!(g.ld32(block + 0x18) & 1))
        {
            const uint32_t bodies = g.ld32(block), contacts = g.ld32(block + 4);
            uint32_t rows = 0; // s5
            g.st32(at(0xB8), 0); // a part went over the limit
            // 1. each body's bin: counters cleared, the table entry; its parts' counters cleared, then each of its joints'
            // passes (CountDrawPasses_2BDEC0, twice) added to the parts at both ends
            for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
            {
                const uint32_t body = g.ld32(bodies + 4 * i), bin = bins + 0x4C * i;
                g.st32(bin + 0x30, 0);
                g.st32(bin + 0x34, 0);
                g.st32(table + 4 * g.ld16(body + 0x20), bin);
                for (uint32_t k = 0; k < g.ld16(body + 0xC); ++k)
                {
                    const uint32_t p = part(body, k);
                    if (p != 0)
                    {
                        g.st16(p + 0x2A, 0);
                        g.st16(p + 0x26, 0);
                        g.st16(p + 0x28, 0);
                    }
                }
                for (uint32_t k = 0; k < g.ld16(body + 0x14); ++k)
                {
                    const uint32_t joint = g.ld32(g.ld32(body + 0x18) + 4 * k);
                    const uint32_t quads = (call(rdram, ctx, runtime, 0x2BDEC0u, {joint, 1}) + 3) >> 2;
                    const uint32_t passes = call(rdram, ctx, runtime, 0x2BDEC0u, {joint, 1});
                    for (const uint32_t idOff : {0x54u, 0x5Cu})
                    {
                        const uint32_t p = part(body, g.ld16(joint + idOff));
                        if (p == 0)
                            continue;
                        rows += quads;
                        add16(p + 0x26, quads);
                        add16(p + 0x28, quads);
                        add16(p + 0x2A, passes);
                    }
                }
            }
            // 2. the block's joints the same, for each live end (+0x50 body, u16 +0x54 its row, 0xFFFF none; +0x58/+0x5C)
            for (uint32_t k = 0; k < g.ld32(block + 0x10); ++k)
            {
                const uint32_t joint = g.ld32(g.ld32(block + 8) + 4 * k);
                const uint32_t quads = (call(rdram, ctx, runtime, 0x2BDEC0u, {joint, 1}) + 3) >> 2;
                const uint32_t passes = call(rdram, ctx, runtime, 0x2BDEC0u, {joint, 1});
                for (const uint32_t end : {0x50u, 0x58u})
                {
                    if (!liveEnd(joint, end))
                        continue;
                    rows += quads;
                    const uint32_t p = part(g.ld32(joint + end), g.ld16(joint + end + 4));
                    add16(p + 0x26, quads);
                    add16(p + 0x28, quads);
                    add16(p + 0x2A, passes);
                }
            }
            // 3. the contacts (chained through +0xDC; ends +0xB4/+0xB8 and +0xBC/+0xC0, +0xAC points): each live end adds
            // (3 x points + 3) / 4 to its part's +0x28 (flagging one over the limit) and that sum's multiple of 4 to
            // +0x2A; its bin counts the contact (+0x30) and the rows (+0x34)
            if (contacts != 0)
            {
                mirror(9, 0xFFFFFFFCu);
                mirror(10, limit());
                mirror(11, 0xC);
            }
            for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0xDC))
            {
                for (const uint32_t end : {0xB4u, 0xBCu})
                {
                    if (!liveEnd(c, end))
                        continue;
                    const uint32_t body = g.ld32(c + end), n = 3 * g.ld32(c + 0xAC) + 3, quads = n >> 2;
                    const uint32_t p = part(body, g.ld16(c + end + 4));
                    rows += quads;
                    add16(p + 0x28, quads);
                    add16(p + 0x2A, n & ~3u);
                    if (limit() < g.ld16(p + 0x28))
                        g.st32(at(0xB8), 1);
                    const uint32_t bin = binOf(body);
                    g.st32(bin + 0x30, g.ld32(bin + 0x30) + 1);
                    g.st32(bin + 0x34, g.ld32(bin + 0x34) + quads);
                }
            }
            // 4. a part over the limit: its contacts are taken off again; once more of them than the limit, the rest are
            // dropped (points 0), the others keep just their deepest point (the least +0x18, moved to the front) and
            // count as one row on each live end
            if (g.ld32(at(0xB8)) != 0)
            {
                for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
                {
                    const uint32_t body = g.ld32(bodies + 4 * i);
                    for (uint32_t k = 0; k < g.ld16(body + 0xC); ++k)
                    {
                        const uint32_t p = part(body, k);
                        if (p == 0 || !(limit() < g.ld16(p + 0x28)))
                            continue;
                        uint32_t onPart = 0;
                        for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0xDC))
                        {
                            const uint32_t points = g.ld32(c + 0xAC);
                            if (points == 0)
                                continue;
                            uint32_t other;
                            if (g.ld32(c + 0xB4) == body)
                            {
                                if (part(body, g.ld16(c + 0xB8)) != p)
                                    continue;
                                other = 0xBC;
                            }
                            else if (g.ld32(c + 0xBC) == body)
                            {
                                if (part(body, g.ld16(c + 0xC0)) != p)
                                    continue;
                                other = 0xB4;
                            }
                            else
                                continue;
                            const uint32_t n = 3 * points + 3, quads = n >> 2, words = n & ~3u;
                            ++onPart;
                            add16(p + 0x28, 0u - quads);
                            add16(p + 0x2A, 0u - words);
                            rows -= quads;
                            uint32_t otherPart = 0;
                            if (liveEnd(c, other))
                            {
                                rows -= quads;
                                otherPart = part(g.ld32(c + other), g.ld16(c + other + 4));
                                add16(otherPart + 0x28, 0u - quads);
                                add16(otherPart + 0x2A, 0u - words);
                            }
                            if (limit() < onPart)
                            {
                                g.st32(c + 0xAC, 0);
                                continue;
                            }
                            if (points >= 2)
                            {
                                // PS2RECOMP-QUIRK: c.lt.s
                                uint32_t deepest = 0;
                                float least = g.ldf(c + 0x18), depth = 0.0f;
                                for (uint32_t q = 1; q < points; ++q)
                                {
                                    depth = g.ldf(c + 0x18 + 0x28 * q);
                                    if (setCC(ctx, FPU_C_LT_S(depth, least)))
                                    {
                                        least = depth;
                                        deepest = q;
                                    }
                                }
                                ctx->f[0] = depth;
                                ctx->f[1] = least;
                                if (deepest != 0)
                                    for (uint32_t o = 0; o < 0x28; o += 4)
                                        g.st32(c + 0xC + o, g.ld32(c + 0xC + 0x28 * deepest + o));
                                g.st32(c + 0xAC, 1);
                            }
                            rows += 1;
                            const uint32_t keptWords = (3 * g.ld32(c + 0xAC) + 3) & ~3u;
                            add16(p + 0x28, 1);
                            add16(p + 0x2A, keptWords);
                            if (otherPart != 0)
                            {
                                ++rows;
                                add16(otherPart + 0x28, 1);
                                add16(otherPart + 0x2A, keptWords);
                            }
                        }
                    }
                }
            }
            // 5. it is laid out body by body (6-11) when the rows are over the world's budget (+0x44), or the parts'
            // +0x28 do not fit 4 slots of the limit each (in order, the first slot starting from what is at sp +0), or
            // their +0x2A come to 0x155 or more
            bool split = g.ld32(world + 0x44) < rows;
            mirror(9, split);
            if (!split && g.ld32(block + 0xC) != 0)
            {
                mirror(11, bodies);
                mirror(10, limit());
                uint32_t slots = 0, words = 0, slot = at(0);
                for (uint32_t i = 0; i < g.ld32(block + 0xC) && !split; ++i)
                {
                    const uint32_t body = g.ld32(bodies + 4 * i);
                    for (uint32_t k = 0; k < g.ld16(body + 0xC) && !split; ++k)
                    {
                        const uint32_t p = part(body, k);
                        words += g.ld16(p + 0x2A);
                        split = words >= 0x155;
                        if (limit() < g.ld32(slot) + g.ld16(p + 0x28))
                        {
                            slot += 4;
                            if (++slots >= 4)
                            {
                                split = true;
                                break;
                            }
                            g.st32(slot, 0);
                        }
                        g.st32(slot, g.ld32(slot) + g.ld16(p + 0x28));
                    }
                }
                mirror(9, split);
            }
            if (split)
            {
                const uint32_t bodyCount = g.ld32(block + 0xC);
                // 6. each body's bin gets a list of nodes for its parts (world +0xEC on, 0x10 each: +0 next, +4 previous,
                // +8 part, +0xC body): bin +0 the body, +0x28 the first node, +8 the last, +0x44 four times the parts'
                // +0x26 (and each part's +0x28 set back to its +0x26); +0x2C +0x38 +0x3C +4 +0x48 = 0, +0x40 = 1
                uint32_t node = g.ld32(world + 0xEC);
                g.st32(node + 4, 0);
                g.st32(node + 8, 0);
                g.st32(node, 0);
                uint32_t used = 0;
                for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
                {
                    const uint32_t body = g.ld32(bodies + 4 * i), bin = bins + 0x4C * i;
                    uint32_t prev = 0;
                    g.st32(bin + 0x28, node);
                    g.st32(bin + 0x44, 0);
                    g.st32(bin, body);
                    g.st32(bin + 0x38, 0);
                    g.st32(bin + 0x2C, 0);
                    g.st32(node + 4, 0);
                    for (uint32_t k = 0; k < g.ld16(body + 0xC); ++k)
                    {
                        g.st32(bin + 8, node);
                        g.st32(node + 8, part(body, k));
                        g.st32(node + 4, prev);
                        g.st32(node + 0xC, body);
                        g.st32(node, 0);
                        if (prev != 0)
                            g.st32(prev, node);
                        prev = node;
                        used += 0x10;
                        node = g.ld32(world + 0xEC) + used;
                        const uint32_t p = part(body, k);
                        const uint32_t quads = g.ld16(p + 0x26);
                        g.st16(p + 0x28, static_cast<uint16_t>(quads));
                        g.st32(bin + 0x44, g.ld32(bin + 0x44) + 4 * quads);
                    }
                    g.st32(bin + 0x3C, 0);
                    g.st32(bin + 0x40, 1);
                    g.st32(bin + 4, 0);
                    g.st32(bin + 0x48, 0);
                }
                // 7. the joints join their live ends' sets (MergeBinSets_2C1CB8 when both are live and apart; with
                // neither, the second end's set); the joint's +8 is that set, which counts it (+0x3C)
                const uint32_t jointCount = g.ld32(block + 0x10);
                g.st32(at(0xB4), bodyCount);
                for (uint32_t k = 0; k < jointCount; ++k)
                {
                    const uint32_t joint = g.ld32(g.ld32(block + 8) + 4 * k);
                    uint32_t set;
                    if (liveEnd(joint, 0x50) && liveEnd(joint, 0x58))
                    {
                        const uint32_t setA = setOf(joint, 0x50), setB = setOf(joint, 0x58);
                        set = setA == setB ? setB : call(rdram, ctx, runtime, 0x2C1CB8u, {setA, setB});
                    }
                    else
                        set = setOf(joint, liveEnd(joint, 0x50) ? 0x50 : 0x58);
                    g.st32(joint + 8, set);
                    g.st32(set + 0x3C, g.ld32(set + 0x3C) + 1);
                }
                // 8. each set (at its first body; not again right after itself): AssignToBins_2C1BF0 (0 gives up and
                // returns 0); then its share +0x34 = 4 when it is below the room (budget - set +0x38), else the room /
                // its contacts (+0x30), at least 1, and 4 from 3 up
                uint32_t lastSet = 0;
                for (uint32_t i = 0; i < g.ld32(block + 0xC); ++i)
                {
                    const uint32_t set = find(binOf(g.ld32(g.ld32(block) + 4 * i)));
                    if (g.ld32(set + 4) != 0 || set == lastSet)
                        continue;
                    lastSet = set;
                    if (call(rdram, ctx, runtime, 0x2C1BF0u, {set}) == 0)
                    {
                        ret(ctx, 0);
                        return;
                    }
                    const uint32_t room = g.ld32(world + 0x44) - g.ld32(set + 0x38);
                    if (g.ld32(set + 0x34) < room)
                    {
                        g.st32(set + 0x34, 4);
                        continue;
                    }
                    // PS2RECOMP-QUIRK: divu by 0 (lo all ones, the dividend in HI, as PS2Recomp leaves them; then the
                    // game's break 7)
                    const uint32_t each = g.ld32(set + 0x30);
                    uint32_t share;
                    if (each == 0)
                    {
                        ctx->lo = 0xFFFFFFFFFFFFFFFFull;
                        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(room)));
                        share = 0xFFFFFFFFu;
                        runtime->handleBreak(rdram, ctx);
                    }
                    else
                    {
                        share = room / each;
                        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(share)));
                        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(room % each)));
                    }
                    g.st32(set + 0x34, share);
                    if (share == 0)
                        g.st32(set + 0x34, 1);
                    if (g.ld32(set + 0x34) >= 3)
                        g.st32(set + 0x34, 4);
                }
                // 9. each contact: points cut to its live ends' sets' shares (4 for a dead end), then to what fits the
                // sets' word room (0x154 - set +0x44; both ends in one set count twice), and its rows placed in its
                // ends' parts' slots (the sets' slot nodes +8 + 8k and room +0xC + 8k, copied to sp +0x30/+0x10 for
                // the first end's set and +0x40/+0x20 for the second): one set takes the part with the greater +0x24
                // first. Placed, the parts' +0x28 grow by the rows and the sets are reassigned (AssignToBins_2C1BF0)
                // and take the words (+0x44); not, the contact is dropped (points 0, gp-0x7558 set)
                if (contacts != 0)
                    g.st32(at(0xBC), 0xFFFFFFFCu);
                for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0xDC))
                {
                    uint32_t setA = 0, setB = 0, shareA = 4, shareB = 4;
                    if (liveEnd(c, 0xB4))
                    {
                        setA = setOf(c, 0xB4);
                        shareA = g.ld32(setA + 0x34);
                    }
                    if (liveEnd(c, 0xBC))
                    {
                        setB = setOf(c, 0xBC);
                        shareB = g.ld32(setB + 0x34);
                    }
                    const uint32_t share = shareB < shareA ? shareB : shareA;
                    if (share < g.ld32(c + 0xAC))
                        g.st32(c + 0xAC, share);
                    for (uint32_t k = 0; k < 4; ++k)
                    {
                        if (setA != 0)
                        {
                            g.st32(at(0x30 + 4 * k), g.ld32(setA + 8 + 8 * k));
                            g.st32(at(0x10 + 4 * k), g.ld32(setA + 0xC + 8 * k));
                        }
                        if (setB != 0)
                        {
                            g.st32(at(0x40 + 4 * k), g.ld32(setB + 8 + 8 * k));
                            g.st32(at(0x20 + 4 * k), g.ld32(setB + 0xC + 8 * k));
                        }
                    }
                    const auto wordsFor = [&](bool twice) {
                        const uint32_t w = (3 * g.ld32(c + 0xAC) + 3) & ~3u;
                        return twice ? 2 * w : w;
                    };
                    const auto cut = [&](uint32_t points) { g.st32(c + 0xAC, points - 1); };
                    uint32_t words = wordsFor(setA == setB);
                    uint32_t partA = 0, partB = 0;
                    if (setA != 0)
                    {
                        if (g.ld32(c + 0xB4) != 0)
                            partA = part(g.ld32(c + 0xB4), g.ld16(c + 0xB8));
                        while (0x154 - g.ld32(setA + 0x44) < words)
                        {
                            cut(g.ld32(c + 0xAC));
                            words = wordsFor(setA == setB);
                        }
                    }
                    if (setB != 0)
                    {
                        if (g.ld32(c + 0xBC) != 0)
                            partB = part(g.ld32(c + 0xBC), g.ld16(c + 0xC0));
                        if (setB != setA)
                            while (0x154 - g.ld32(setB + 0x44) < words)
                            {
                                cut(g.ld32(c + 0xAC));
                                words = wordsFor(false);
                            }
                    }
                    const uint32_t quads = (3 * g.ld32(c + 0xAC) + 3) >> 2;
                    if (setA == setB)
                    {
                        if (g.ld16(partB + 0x24) < g.ld16(partA + 0x24))
                            std::swap(partA, partB);
                        if (!place(partB, at(0x30), at(0x10), quads))
                            g.st32(c + 0xAC, 0);
                        else
                        {
                            add16(partB + 0x28, quads);
                            if (place(partA, at(0x30), at(0x10), quads))
                            {
                                add16(partA + 0x28, quads);
                                call(rdram, ctx, runtime, 0x2C1BF0u, {setA});
                            }
                            else
                            {
                                g.st32(c + 0xAC, 0);
                                add16(partB + 0x28, 0u - quads);
                            }
                        }
                    }
                    else if (setA != 0)
                    {
                        if (!place(partA, at(0x30), at(0x10), quads))
                            g.st32(c + 0xAC, 0);
                        else
                        {
                            add16(partA + 0x28, quads);
                            if (setB == 0)
                                call(rdram, ctx, runtime, 0x2C1BF0u, {setA});
                            else if (place(partB, at(0x40), at(0x20), quads))
                            {
                                add16(partB + 0x28, quads);
                                call(rdram, ctx, runtime, 0x2C1BF0u, {setA});
                                call(rdram, ctx, runtime, 0x2C1BF0u, {setB});
                            }
                            else
                            {
                                g.st32(c + 0xAC, 0);
                                add16(partA + 0x28, 0u - quads);
                            }
                        }
                    }
                    else
                    {
                        if (place(partB, at(0x40), at(0x20), quads))
                        {
                            add16(partB + 0x28, quads);
                            call(rdram, ctx, runtime, 0x2C1BF0u, {setB});
                        }
                        else
                            g.st32(c + 0xAC, 0);
                    }
                    if (g.ld32(c + 0xAC) == 0)
                    {
                        if (g.ld32(gp - 0x7558) == 0)
                            g.st32(gp - 0x7558, 1);
                    }
                    else
                    {
                        if (setA != 0)
                            g.st32(setA + 0x44, g.ld32(setA + 0x44) + words);
                        if (setB != 0 && setB != setA)
                            g.st32(setB + 0x44, g.ld32(setB + 0x44) + words);
                    }
                }
                // 10. each contact's set (+0xD4): with both ends live and apart, the sets are merged (MergeBinSets_2C1CB8,
                // then AssignToBins_2C1BF0) when their words come under 0x155 and the other set's parts (its nodes from
                // +0x28) fit the lower-addressed set's free slots (copied to sp +0x58 + 8k), else the contact is split
                // off (SplitContact_2C1E10)
                for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0xDC))
                {
                    mirror(9, c + 0xBC);
                    if (!(liveEnd(c, 0xB4) && liveEnd(c, 0xBC)))
                    {
                        g.st32(c + 0xD4, setOf(c, liveEnd(c, 0xB4) ? 0xB4 : 0xBC));
                        continue;
                    }
                    const uint32_t setA = setOf(c, 0xB4), setB = setOf(c, 0xBC);
                    mirror(11, setA);
                    if (setA == setB)
                    {
                        g.st32(c + 0xD4, setB);
                        continue;
                    }
                    bool fits = false;
                    if (g.ld32(setA + 0x44) + g.ld32(setB + 0x44) < 0x155)
                    {
                        const uint32_t keep = setA < setB ? setA : setB;
                        uint32_t node = g.ld32((setA < setB ? setB : setA) + 0x28);
                        uint32_t k = g.ld32(keep + 0x2C);
                        for (uint32_t i = k; i < 4; ++i)
                        {
                            g.st32(at(0x58 + 8 * i), g.ld32(keep + 8 + 8 * i));
                            g.st32(at(0x5C + 8 * i), g.ld32(keep + 0xC + 8 * i));
                        }
                        mirror(9, k < 4 ? 4 : k);
                        fits = true;
                        for (; node != 0; node = g.ld32(node))
                        {
                            const uint32_t quads = g.ld16(g.ld32(node + 8) + 0x28);
                            if (g.ld32(at(0x5C + 8 * k)) < quads)
                            {
                                if (k >= 3)
                                {
                                    fits = false;
                                    break;
                                }
                                ++k;
                            }
                            g.st32(at(0x5C + 8 * k), g.ld32(at(0x5C + 8 * k)) - quads);
                        }
                        mirror(10, k);
                    }
                    if (fits)
                    {
                        const uint32_t set = call(rdram, ctx, runtime, 0x2C1CB8u, {setA, setB});
                        call(rdram, ctx, runtime, 0x2C1BF0u, {set});
                        g.st32(c + 0xD4, set);
                    }
                    else
                        call(rdram, ctx, runtime, 0x2C1E10u, {world, block, c});
                }
                // 11. each set's bin +0x48 = its block (the root's: this block for the first, then new blocks at the
                // end of the list, world +0xC8 counting them), each block taking the bodies (its nodes' bodies, each
                // once in a row) and joints (+0x3C of them) from this block's arrays on; the joints and contacts are
                // dealt to their sets' blocks (contacts chained in front, through +0xDC from block +4)
                const uint32_t blockJoints = g.ld32(block + 0x10);
                uint32_t bodyAt = g.ld32(block), jointAt = g.ld32(block + 8);
                bool first = true;
                for (uint32_t i = 0; i < g.ld32(at(0xB4)); ++i)
                {
                    const uint32_t bin = g.ld32(at(0xA8)) + 0x4C * i;
                    const uint32_t parent = g.ld32(bin + 4);
                    if (parent != 0)
                    {
                        g.st32(bin + 0x48, g.ld32(parent + 0x48));
                        continue;
                    }
                    if (first)
                    {
                        g.st32(bin + 0x48, block);
                        first = false;
                    }
                    else
                    {
                        const uint32_t n = g.ld32(world + 0xC8);
                        g.st32(bin + 0x48, g.ld32(world + 0xD4) + 0x28 * n);
                        g.st32(world + 0xC8, n + 1);
                    }
                    const uint32_t to = g.ld32(bin + 0x48);
                    g.st32(to + 0x18, 0);
                    g.st32(to + 0xC, 0);
                    g.st32(to + 0x14, 0);
                    g.st32(to, bodyAt);
                    g.st32(to + 0x10, 0);
                    g.st32(to + 8, jointAt);
                    bodyAt += 4 * g.ld32(bin + 0x40);
                    g.st32(to + 4, 0);
                    jointAt += 4 * g.ld32(bin + 0x3C);
                    uint32_t lastBody = 0;
                    for (uint32_t n = g.ld32(bin + 0x28); n != 0; n = g.ld32(n))
                    {
                        const uint32_t body = g.ld32(n + 0xC);
                        if (body == lastBody)
                            continue;
                        lastBody = body;
                        const uint32_t into = g.ld32(bin + 0x48), count = g.ld32(into + 0xC);
                        g.st32(g.ld32(into) + 4 * count, body);
                        g.st32(into + 0xC, count + 1);
                        g.st32(into + 0x14, g.ld32(into + 0x14) + g.ld16(body + 0xC));
                    }
                }
                mirror(9, bodyAt);
                mirror(10, jointAt);
                if (g.ld32(at(0xB4)) != 0)
                    mirror(11, 0x4C);
                if (blockJoints != 0)
                {
                    const uint32_t copy = g.ld32(world + 0xF0), from = g.ld32(block + 8);
                    for (uint32_t k = 0; k < blockJoints; ++k)
                        g.st32(copy + 4 * k, g.ld32(from + 4 * k));
                    for (uint32_t k = 0; k < blockJoints; ++k)
                    {
                        const uint32_t joint = g.ld32(g.ld32(world + 0xF0) + 4 * k);
                        const uint32_t to = g.ld32(g.ld32(joint + 8) + 0x48), count = g.ld32(to + 0x10);
                        g.st32(g.ld32(to + 8) + 4 * count, joint);
                        g.st32(to + 0x10, count + 1);
                    }
                }
                for (uint32_t c = contacts; c != 0;)
                {
                    const uint32_t next = g.ld32(c + 0xDC), to = g.ld32(g.ld32(c + 0xD4) + 0x48);
                    g.st32(c + 0xDC, g.ld32(to + 4));
                    g.st32(to + 4, c);
                    c = next;
                }
            }
        }
        g.st32(at(0xC0), 0x28 * (b + 1));
        g.st32(at(0xA4), b + 1);
    }
    // 12. every block not flagged (+0x18 bit 0): its bodies' parts' +0x28 filled into 4 slots of the limit (u16 +0x20
    // .. +0x26), +0x1C = the limit times the slot plus what the slot holds, until the slots run out
    g.st32(at(0xA4), 0);
    for (uint32_t i = 0; i != g.ld32(world + 0xC8); g.st32(at(0xA4), ++i))
    {
        const uint32_t block = g.ld32(world + 0xD4) + 0x28 * i;
        if (g.ld32(block + 0x18) & 1)
            continue;
        for (uint32_t o = 0x20; o < 0x28; o += 2)
            g.st16(block + o, 0);
        g.st32(block + 0x1C, 0);
        uint32_t slot = 0;
        bool full = false;
        const uint32_t bodies = g.ld32(block), count = g.ld32(block + 0xC);
        for (uint32_t k = 0; k < count && !full; ++k)
        {
            const uint32_t body = g.ld32(bodies + 4 * k);
            const uint32_t lim = limit();
            uint32_t base = slot * lim;
            for (uint32_t r = 0; r < g.ld16(body + 0xC) && !full; ++r)
            {
                const uint32_t p = part(body, r);
                if (static_cast<int32_t>(lim) < static_cast<int32_t>(g.ld16(block + 0x20 + 2 * slot) + g.ld16(p + 0x28)))
                {
                    base += lim;
                    g.st32(block + 0x1C, base);
                    ++slot;
                }
                if (slot >= 4)
                {
                    full = true;
                    break;
                }
                add16(block + 0x20 + 2 * slot, g.ld16(p + 0x28));
                g.st32(block + 0x1C, g.ld32(block + 0x1C) + g.ld16(p + 0x28));
            }
        }
    }
    ret(ctx, world);
}
} // namespace fn_002c2198

// ===== 0x2C48B0 LayoutOffsets (was 002c48b0_LayoutOffsets.cpp) =====
// 0x2C48B0 LayoutOffsets(desc, out, n, m, k): lays out parts one after another from desc->+8 (each start rounded up
// to 16): out[0] = start, out[1] after n 0x4C-byte records, out[2] after n words, out[3] after k 16-byte items;
// desc->+8 = the end after m more words. Returns out[2].
#include "ps2x_decomp.h"
namespace fn_002c48b0 {
PS2X_DECOMP(0x2C48B0, LayoutOffsets, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0), out = arg(ctx, 1), n = arg(ctx, 2), m = arg(ctx, 3), k = arg(ctx, 4);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t p0 = up16(g.ld32(desc + 8));
    g.st32(out, p0);
    const uint32_t p1 = up16(up16(n * 0x4Cu + p0)); // rounded twice, as the original
    g.st32(out + 4, p1);
    const uint32_t p2 = up16(up16(p1 + (n << 2)));
    g.st32(out + 8, p2);
    const uint32_t p3 = up16(up16(p2 + (k << 4)));
    g.st32(out + 0xC, p3);
    g.st32(desc + 8, up16(p3 + (m << 2)));
    ret(ctx, p2);
}
} // namespace fn_002c48b0

// ===== 0x2C4938 MeshDataSize (was 002c4938_MeshDataSize.cpp) =====
// 0x2C4938 MeshDataSize (mesh): bytes for a mesh's arrays, each rounded up to 16: verts * 0x4C + verts * 4 + strips (+0x14) * 16 +
// indices (+0xC) * 4 (verts at +8)
#include "decomp_d.h"
namespace fn_002c4938 {
PS2X_DECOMP(0x2C4938, MeshDataSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0);
    auto align16 = [](uint32_t n) { return (n + 0xF) & 0xFFFFFFF0u; };
    const uint32_t verts = g.ld32(mesh + 8), strips = g.ld32(mesh + 0x14), indices = g.ld32(mesh + 0xC);
    ret(ctx, align16(verts * 0x4C) + align16(verts << 2) + align16(strips << 4) + align16(indices << 2));
}
} // namespace fn_002c4938

// ===== 0x2C49B0 LayOutWorkBuffers (was 002c49b0_LayOutWorkBuffers.cpp) =====
// 0x2C49B0 LayOutWorkBuffers (pool, out, _, cfg): sizes and allocates out's work buffers from cfg (+0x30 count, +0x34, +0x38): counts +0x14 /
// +0x28 = count + 1, +8 / +0x20 = count * 2; buffers +0xC (0x2D5608: 20 bytes each), +0x24 (0x2D5678: 32, aligned 16),
// +0 (8 each), +0x18 (64, aligned 16), all with tag 0x30900; then carves pool's space (from [pool+8], 16-byte steps): +0x2C
// 0x120 * [+0x34] bytes, +0x38 32 * ([+0x34] + 8) (+0x40 the count * 2), +0x44 0x4C * [+0x38], +0x58 0x60 * [+0x38]
// (+0x4C / +0x60 the count, +0x7C = 1), moves [pool+8] past them and calls 0x2D56E0 (the new end)
#include "decomp_d.h"
namespace fn_002c49b0 {
PS2X_DECOMP(0x2C49B0, LayOutWorkBuffers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), out = arg(ctx, 1), cfg = arg(ctx, 3);
    const uint32_t kTag = 0x30900;
    const auto align = [](uint32_t v) { return (v + 15) & 0xFFFFFFF0u; };
    const uint32_t entries = g.ld32(cfg + 0x30) + 1;
    g.st32(out + 0x14, entries);
    g.st32(out + 0x28, entries);
    g.st32(out + 8, g.ld32(cfg + 0x30) << 1);
    g.st32(out + 0x20, g.ld32(cfg + 0x30) << 1);
    g.st32(out + 0xC, jal(rdram, ctx, runtime, 0x2D5608u, {entries * 0x14, kTag}));
    g.st32(out + 0x24, jal(rdram, ctx, runtime, 0x2D5678u, {g.ld32(out + 0x28) << 5, 0x10, kTag}));
    g.st32(out, jal(rdram, ctx, runtime, 0x2D5608u, {g.ld32(out + 8) << 3, kTag}));
    const uint32_t big = jal(rdram, ctx, runtime, 0x2D5678u, {g.ld32(out + 0x20) << 6, 0x10, kTag});
    const uint32_t n34 = g.ld32(cfg + 0x34);
    g.st32(out + 0x34, n34);
    const uint32_t at2C = align(g.ld32(pool + 8));
    g.st32(out + 0x2C, at2C);
    const uint32_t rows = g.ld32(cfg + 0x34) + 8;
    g.st32(out + 0x40, rows << 1);
    const uint32_t at38 = align(align(n34 * 0x120 + at2C));
    g.st32(out + 0x18, big);
    const uint32_t n38 = g.ld32(cfg + 0x38);
    g.st32(out + 0x38, at38);
    g.st32(out + 0x4C, n38);
    const uint32_t at44 = align(align(at38 + (rows << 5)));
    g.st32(out + 0x44, at44);
    const uint32_t n38b = g.ld32(cfg + 0x38);
    const uint32_t at58 = align(align(n38 * 0x4C + at44));
    g.st32(out + 0x60, n38b);
    g.st32(out + 0x7C, 1);
    g.st32(out + 0x58, at58);
    const uint32_t end = n38b * 0x60 + at58;
    g.st32(pool + 8, end);
    jal(rdram, ctx, runtime, 0x2D56E0u, {end});
    retVoid(ctx);
}
} // namespace fn_002c49b0

// ===== 0x2C4B30 CollidePairs_2C4B30 (was 002c4b30_CollidePairs_2C4B30.cpp) =====
// 0x2C4B30 CollidePairs_2C4B30(world, pairs, pairCount, contacts, maxContacts): runs the VU0 collision over the
// candidate pairs (0x14 bytes each: +0 object A, +4 u16 index A, +8 object B, +0xC u16 index B, +0x10 the pair's
// data) and writes at most maxContacts contacts (0xE0 bytes each). The collider state is world +0x37C; the space
// is *(world +0x70), and its tables give a word and a float (+0xC014/+0xC018 from its +0) kept for the run. For
// each pair: both ends' frames go to sp+0 / sp+0x20 (IfBitSetCall2B7C48_2AD2E0 for an indexed end,
// DrawWithTransform_2A9CC0 otherwise); 0x2C5C88 gathers each end's shapes (A against B, then B against A when A
// had any), 0x2C6138 tests them, and each hit it reports (8 bytes from the state's +0) goes through 0x2C6388. When
// the state's overflow flag (+0x78) is set, the batch stops (before the pair's hits when it was not the batch's
// first pair, which is then retried). Then the batch's contact groups (state +0x30 of them at +0x2C, 0x120 bytes
// each) are turned into contacts by 0x2C7CF0, consecutive groups for the same two ends (+0x58/+0x5C and
// +0xD8/+0xDC: same object and index, or both indices 0xFFFF) together. Returns the number of contacts made.
#include "ps2x_decomp.h"
namespace fn_002c4b30 {
PS2X_DECOMP(0x2C4B30, CollidePairs_2C4B30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), pairs = arg(ctx, 1), pairCount = arg(ctx, 2);
    const uint32_t contacts = arg(ctx, 3), maxContacts = arg(ctx, 4);
    const Frame frame(ctx, 0x110);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.st32(at(0x44), pairCount);
    g.st32(at(0x40), pairs);
    g.st32(at(0x48), contacts);
    g.st32(at(0x4C), maxContacts);
    if (pairCount == 0 || maxContacts == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t state = world + 0x37C;
    const uint32_t space = g.ld32(g.ld32(world + 0x70));
    g.st32(at(0x54), 0);
    g.st32(at(0x58), space);
    const uint32_t tables = g.ld32(space) + 0x8000;
    g.st32(at(0x5C), g.ld32(tables + 0x4018));
    g.st32(state + 0x70, g.ld32(tables + 0x4014));
    g.st32(state + 0x74, g.ld32(g.ld32(at(0x58)) + 0xC));
    call(rdram, ctx, runtime, 0x2D4778u, {world});
    // (the game checks pairCount and maxContacts again here)
    g.st32(at(0x60), 0); // the pair index, also at +0x54, and its offsets at +0x64 / +0x68
    g.st32(at(0x64), 0);
    g.st32(at(0x68), 8);
    g.st32(state + 0x30, 0);
    const uint32_t endA = at(0), endB = at(0x20);
    // two contact groups belong together when both ends match: the same object and index, or both indices 0xFFFF
    auto sameEnd = [&](uint32_t f, uint32_t h) {
        const uint32_t indexF = g.ld16(f + 4), indexH = g.ld16(h + 4);
        if (indexF == 0xFFFF && indexH == 0xFFFF)
            return true;
        return g.ld32(f) == g.ld32(h) && indexF == indexH;
    };
    uint32_t made = 0;
    for (;;)
    {
        g.st32(at(0x50), g.ld32(at(0x60)));
        g.st32(state + 0x3C, 0);
        g.st32(state + 0x78, 0);
        uint32_t i = g.ld32(at(0x54));
        while (i < pairCount)
        {
            const uint32_t pair = pairs + 0x14 * i;
            if (g.ld16(pair + 4) != 0xFFFF)
                call(rdram, ctx, runtime, 0x2AD2E0u, {g.ld32(at(0x58)), g.ld32(pair), endA});
            else
                call(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(pair), 0, 0, endA});
            if (g.ld16(pair + 0xC) != 0xFFFF)
                call(rdram, ctx, runtime, 0x2AD2E0u, {g.ld32(at(0x58)), g.ld32(pair + 8), endB});
            else
                call(rdram, ctx, runtime, 0x2A9CC0u, {g.ld32(pair + 8), 0, 0, endB});
            g.st32(state + 0x04, 0);
            g.st32(state + 0x1C, 0);
            g.st32(state + 0x10, 0);
            g.st32(state + 0x5C, 0);
            call(rdram, ctx, runtime, 0x2C5C88u, {state, pair, 0, endA, endB, pair + 8});
            const uint32_t shapesA = reg(ctx, 2);
            uint32_t shapesB = 0;
            if (shapesA != 0)
            {
                call(rdram, ctx, runtime, 0x2C5C88u, {state, pair + 8, 0, endB, endA, pair});
                shapesB = reg(ctx, 2);
            }
            if (shapesB != 0)
            {
                call(rdram, ctx, runtime, 0x2C6138u, {state, shapesA, shapesB, g.ld32(pair + 0x10), g.ld32(at(0x5C))});
                const uint32_t hits = reg(ctx, 2);
                if (g.ld32(state + 0x78) != 0 && g.ld32(at(0x50)) < g.ld32(at(0x54)))
                    break; // full: this pair is done again after the batch
                for (uint32_t k = 0; k < hits; ++k)
                {
                    ctx->f[12] = g.ldf(state + 0x70);
                    call(rdram, ctx, runtime, 0x2C6388u, {state, world, g.ld32(state) + 8 * k});
                }
            }
            ++i;
            g.st32(at(0x60), g.ld32(at(0x60)) + 1);
            g.st32(at(0x64), g.ld32(at(0x64)) + 0x14);
            g.st32(at(0x54), i);
            g.st32(at(0x68), g.ld32(at(0x68)) + 0x14);
            if (i >= pairCount || g.ld32(state + 0x78) != 0)
                break;
        }
        const bool morePairs = i < pairCount;
        // the batch's contact groups
        uint32_t done = 0, group = g.ld32(state + 0x2C);
        if (g.ld32(state + 0x30) != 0 && made < maxContacts)
        {
            do
            {
                const uint32_t left = g.ld32(state + 0x30) - done;
                uint32_t run = 1;
                if (run < left)
                {
                    setReg(ctx, 11, g.ld16(group + 0x5C)); // (t3 as the game leaves it)
                    while (run < left && sameEnd(group + 0x58, group + 0x120 * run + 0x58) &&
                           sameEnd(group + 0xD8, group + 0x120 * run + 0xD8))
                        ++run;
                }
                call(rdram, ctx, runtime, 0x2C7CF0u, {state, group, run, contacts + made * 0xE0, maxContacts - made});
                done += run;
                group += run * 0x120;
                made += reg(ctx, 2);
            } while (done < g.ld32(state + 0x30) && made < maxContacts);
        }
        if (!morePairs || made >= maxContacts)
            break;
        g.st32(state + 0x30, 0);
    }
    ret(ctx, made);
}
} // namespace fn_002c4b30

// ===== 0x2C5130 LayoutSize (was 002c5130_LayoutSize.cpp) =====
// 0x2C5130 LayoutSize(desc): bytes for desc->+0x34 = a 0x120-byte parts (+ 32 * (a + 8)) and desc->+0x38 = b
// 0x4C-byte and 0x60-byte records (each of those two rounded up to 16).
#include "ps2x_decomp.h"
namespace fn_002c5130 {
PS2X_DECOMP(0x2C5130, LayoutSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    const uint32_t b = g.ld32(desc + 0x38), a = g.ld32(desc + 0x34);
    const uint32_t r4c = (b * 0x4Cu + 0xF) & ~0xFu, r60 = (b * 0x60u + 0xF) & ~0xFu;
    ret(ctx, a * 0x120u + ((a + 8) << 5) + r4c + r60);
}
} // namespace fn_002c5130

// ===== 0x2C5180 FreeMeshBuffers (was 002c5180_FreeMeshBuffers.cpp) =====
// 0x2C5180 FreeMeshBuffers (m): frees the buffers +0xC and +0 with the free hook at 0x7310D4 and +0x24 and +0x18 with 0x2B4B40, each
// only when it is not a fixed address (bits 0x70000000 clear); v0 is left as the last call's result or those bits
#include "decomp_d.h"
namespace fn_002c5180 {
PS2X_DECOMP(0x2C5180, FreeMeshBuffers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const uint32_t kFixed = 0x70000000u;
    uint32_t p = g.ld32(m + 0xC);
    if ((p & kFixed) == 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {p});
    p = g.ld32(m + 0x24);
    if ((p & kFixed) == 0)
        jal(rdram, ctx, runtime, 0x2B4B40u, {p});
    p = g.ld32(m);
    if ((p & kFixed) == 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {p});
    p = g.ld32(m + 0x18);
    if ((p & kFixed) == 0)
    {
        jal(rdram, ctx, runtime, 0x2B4B40u, {p});
        retVoid(ctx);
        return;
    }
    ret(ctx, p & kFixed);
}
} // namespace fn_002c5180

// ===== 0x2C5220 CollectMeshTriangles (was 002c5220_CollectMeshTriangles.cpp) =====
// 0x2C5220 CollectMeshTriangles (mesh, pairKey, partId, other, idBase, template): for each triangle (mesh+0x44, 0x4C bytes, mesh+0x48 of them)
// without flag 0x10 at +0x48, while contact records (mesh+0x58, 0x60 bytes, used +0x5C of +0x60) and pairs (mesh+0xC,
// 0x14 bytes, used +0x10 of +0x14) are left: copies it into a record (type 0x6AEC28, material from template +0x4C..+0x5A),
// with mesh+0x50 bit 1 rebuilds and normalizes (0x2B4830) its normal (skipping it below FLT_MIN), sets the plane distance
// (+0x1C), and files a pair (pairKey's 8 bytes, partId, record, other) that 0x2A9F80 fills. Running out sets mesh+0x78 = 1.
// Returns the pairs made
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002c5220 {
PS2X_DECOMP(0x2C5220, CollectMeshTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t mesh = arg(ctx, 0), key = arg(ctx, 1), part = arg(ctx, 2) & 0xFFFF, other = arg(ctx, 3);
    const uint32_t idBase = arg(ctx, 4), tmpl = arg(ctx, 5);
    const uint32_t sp = frame.at(0);
    g.st32(sp, key);
    g.st32(sp + 8, idBase);
    g.st32(sp + 0x10, 0);
    g.st32(sp + 0xC, 0);
    g.st32(sp + 4, part);
    const float tiny = fbits(0x00800000u);
    uint32_t made = 0;
    uint32_t tri = g.ld32(mesh + 0x44);
    for (uint32_t i = 0; i < g.ld32(mesh + 0x48); ++i, tri += 0x4C)
    {
        if (g.ld32(tri + 0x48) & 0x10)
            continue;
        const uint32_t used = g.ld32(mesh + 0x5C);
        if (!(used < g.ld32(mesh + 0x60)) || !(g.ld32(mesh + 0x10) < g.ld32(mesh + 0x14)))
        {
            g.st32(mesh + 0x78, 1);
            ret(ctx, made);
            return;
        }
        const uint32_t rec = g.ld32(mesh + 0x58) + used * 0x60;
        g.st32(mesh + 0x5C, used + 1);
        for (uint32_t o = 0; o < 0x40; o += 0x20)
        {
            uint64_t w[4];
            for (int k = 0; k < 4; ++k)
                w[k] = g.ldu64(tri + o + k * 8);
            for (int k = 0; k < 4; ++k)
                g.stu64(rec + o + k * 8, w[k]);
        }
        const uint64_t tail = g.ldu64(tri + 0x40);
        const uint32_t tailWord = g.ld32(tri + 0x48);
        g.stu64(rec + 0x40, tail);
        g.st32(rec + 0x48, tailWord);
        g.st32(rec + 0x5C, 0x6AEC28u);
        const uint32_t friction = g.ld32(tmpl + 0x4C), material = g.ld16(tmpl + 0x5A);
        g.st32(rec + 0x4C, friction);
        const uint32_t meshFlags = g.ld32(mesh + 0x50);
        const uint32_t bounce = g.ld32(tmpl + 0x50);
        g.st16(rec + 0x5A, material);
        g.st32(rec + 0x50, bounce);
        g.st32(rec + 0x54, g.ld32(tmpl + 0x54));
        if (meshFlags & 2)
        {
            // the normal from the three corners (+0, +0x10, +0x20)
            const auto v = [&](int corner, int axis) { return g.ldf(tri + corner * 0x10 + axis * 4); };
            for (int axis = 0; axis < 3; ++axis)
            {
                const int a = (axis + 1) % 3, b = (axis + 2) % 3; // the products use axis a, the differences axis b
                const float d0 = sub_s(v(1, b), v(2, b)), d1 = sub_s(v(2, b), v(0, b)), d2 = sub_s(v(0, b), v(1, b));
                g.stf(rec + 0x30 + axis * 4, add_s(add_s(mul_s(v(0, a), d0), mul_s(v(1, a), d1)), mul_s(v(2, a), d2)));
            }
            jal(rdram, ctx, runtime, 0x2B4830u, {rec + 0x30, rec + 0x30});
            if (lt_s(ctx->f[0], tiny))
                continue;
        }
        ++made;
        g.st32(sp + 0x10, made);
        const float dist = add_s(add_s(mul_s(g.ldf(rec + 0x30), g.ldf(tri)), mul_s(g.ldf(rec + 0x34), g.ldf(tri + 4))), mul_s(g.ldf(rec + 0x38), g.ldf(tri + 8)));
        const uint32_t n = g.ld32(mesh + 0x10);
        const uint32_t pair = g.ld32(mesh + 0xC) + n * 0x14, boxes = g.ld32(mesh + 0x24) + n * 32;
        g.stf(rec + 0x1C, dist);
        const uint64_t keyWord = g.ldu64(key);
        g.stu64(pair, keyWord);
        g.st32(pair + 8, rec);
        g.st16(pair + 4, part);
        g.st32(pair + 0x10, other);
        setReg(ctx, 8, 0x14); // the game leaves the pair size, the part id and the key in t0-t2
        setReg(ctx, 9, part);
        setReg64(ctx, 10, keyWord);
        jal(rdram, ctx, runtime, 0x2A9F80u, {rec, other, 0, boxes});
        g.st32(pair + 0xC, g.ld32(tri + 0x44) + idBase);
        g.st32(mesh + 0x10, g.ld32(mesh + 0x10) + 1);
    }
    ret(ctx, made);
}
} // namespace fn_002c5220

// ===== 0x2C55C0 AddShapeRecord_2C55C0 (was 002c55c0_AddShapeRecord_2C55C0.cpp) =====
// 0x2C55C0 AddShapeRecord_2C55C0(world, ref, part, shape, t0 matrix, t1 tag, t2 record, t3 boxes; testBox and
// extra on the stack): adds shape's collision records at record / matrix (the world's lists as
// AddShapeRecords_2C5C88 has them; their counts +0x10 / +0x1C set from where these point, and the matrix taken).
// Full lists set world +0x78 = 1 and return 0. A shape whose description (+0x5C) lacks bit 1 at +0x40 is one
// record (unless its type, u16 +0, is 0): +0 the ref's 8 bytes with part at +4, +8 the shape, +0xC tag, +0x10 the
// matrix; returns 1. Type 8 (a group, shape +0x40: +0 children of 0x60, +4 their count): each child gets a matrix
// (the given one, its own, or both multiplied by the VU0 microprogram at 0xE68) and a box (boxes, or its box
// method / func_2D4A70), and, with one child, boxes, or a box meeting testBox (VU0 microprogram 0xDF0, margin
// world +0x70), nests (tag << 16 plus the child's index); returns the child count. Others test testBox grown /
// shrunk by the margin: bit 4 (a mesh) asks shape's method +0x48 and then CollectMeshTriangles_2C5220; else (no
// boxes) the box goes into the shape's space (InverseTransformBox_2B3818), its method +0x44 adds records to the
// world's list, and each gets the ref, part, tag << 16 added to +0xC, a matrix and a box, nesting when its
// description has bit 1 (+8 = 1 then); returns that count. With boxes given those return 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002c55c0 {
PS2X_DECOMP(0x2C55C0, AddShapeRecord_2C55C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), ref = arg(ctx, 1), part = arg(ctx, 2) & 0xFFFF, shape = arg(ctx, 3);
    const uint32_t matrix = reg(ctx, 8), tag = reg(ctx, 9), record = reg(ctx, 10), boxes = reg(ctx, 11);
    const Frame frame(ctx, 0x110);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto copyQ = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        to &= ~0xFu;
        from &= ~0xFu;
        for (uint32_t o = 0; o < bytes; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    auto quad = [&](uint32_t a) { a &= ~0xFu; return _mm_setr_ps(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(a + 12)); };
    auto storeQuad = [&](uint32_t a, __m128 v) {
        a &= ~0xFu;
        float l[4];
        std::memcpy(l, &v, 16);
        for (int k = 0; k < 4; ++k)
            g.stf(a + 4 * k, l[k]);
    };
    auto indexOf = [&](uint32_t rec) {
        return static_cast<uint32_t>(static_cast<int32_t>((rec - g.ld32(world + 0xC)) * 0xCCCCCCCDu) >> 2);
    };
    // obj's matrix into mat: the given one (description bit 2), obj's own (none given), or obj's times the given one
    auto placeMatrix = [&](uint32_t mat, uint32_t obj, uint32_t desc) {
        if (g.ld32(desc + 0x40) & 2)
            copyQ(mat, matrix, 0x40);
        else if (matrix == 0)
            copyQ(mat, obj, 0x40);
        else
        {
            for (uint32_t k = 0; k < 4; ++k)
            {
                ctx->vu0_vf[1 + k] = quad(obj + 0x10 * k);
                ctx->vu0_vf[5 + k] = quad(matrix + 0x10 * k);
            }
            ctx->vu0_tpc = 0xE68;
            runtime->executeVU0Microprogram(rdram, ctx, 0xE68);
            const uint64_t flags = static_cast<uint64_t>(g.ld32(obj + 0xC)) & g.ld32(matrix + 0xC);
            setReg64(ctx, 8, g.ld32(obj + 0xC));
            setReg64(ctx, 9, g.ld32(matrix + 0xC));
            setReg64(ctx, 10, flags);
            g.st32(mat + 0xC, static_cast<uint32_t>(flags));
            for (uint32_t k = 0; k < 4; ++k)
                storeQuad(mat + 0x10 * k, ctx->vu0_vf[9 + k]);
        }
    };
    // obj's box into box: func_2D4A70 for types 1-5 when the default at 0x683034 is set, else its method (+0x10)
    auto placeBox = [&](uint32_t obj, uint32_t desc, uint32_t mat, uint32_t box) {
        if (g.ld32(0x683034u) == 0x3372F0u && g.ld16(g.ld32(obj + 0x5C)) - 1u < 5)
            call(rdram, ctx, runtime, 0x2D4A70u, {obj, mat, 0, box});
        else
            call(rdram, ctx, runtime, g.ld32(desc + 0x10), {obj, mat, 0, box});
    };
    // AddShapeRecord_2C55C0 again for obj, with testBox / extra passed on
    auto nest = [&](uint32_t obj, uint32_t mat, uint32_t subTag, uint32_t rec, uint32_t subBoxes) {
        g.st32(at(0), g.ld32(at(0x110)));
        g.st32(at(8), g.ld32(at(0x118)));
        setReg(ctx, 8, mat);
        setReg(ctx, 9, subTag);
        setReg(ctx, 10, rec);
        setReg(ctx, 11, subBoxes);
        call(rdram, ctx, runtime, 0x2C55C0u, {world, g.ld32(at(0x40)), g.ld32(at(0x44)), obj});
    };
    const uint32_t n = indexOf(record);
    const uint32_t m = static_cast<uint32_t>(static_cast<int32_t>(matrix - g.ld32(world + 0x18)) >> 6);
    setReg(ctx, 8, m);
    g.st32(at(0x40), ref);
    g.st32(at(0x48), tag);
    g.st32(at(0x44), part);
    g.st32(world + 0x1C, m);
    g.st32(world + 0x10, n);
    if (!(m < g.ld32(world + 0x20)) || !(n < g.ld32(world + 0x14)))
    {
        g.st32(world + 0x78, 1);
        ret(ctx, 0);
        return;
    }
    const uint32_t desc = g.ld32(shape + 0x5C);
    g.st32(world + 0x1C, m + 1);
    const uint32_t flags = g.ld32(desc + 0x40);
    if (!(flags & 1))
    {
        if (g.ld16(desc) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(record + 0x10, matrix);
        for (uint32_t b = 0; b < 8; ++b)
            g.st8(record + b, g.ld8(ref + b));
        g.st32(record + 0xC, g.ld32(at(0x48)));
        g.st32(record + 8, shape);
        g.st16(record + 4, static_cast<uint16_t>(g.ld32(at(0x44))));
        g.st32(world + 0x10, g.ld32(world + 0x10) + 1);
        ret(ctx, 1);
        return;
    }
    g.st32(at(0x48), tag << 16);
    const float margin = g.ldf(world + 0x70);
    if (g.ld16(desc) == 8)
    {
        // a group: each child, while the lists have room
        const uint32_t group = g.ld32(shape + 0x40);
        g.st32(at(0x58), tag << 16);
        g.st32(at(0x4C), 0);
        g.st32(at(0x50), g.ld32(group + 4));
        g.st32(at(0x54), g.ld32(group + 4) < 2);
        uint32_t child = g.ld32(group), rec = record;
        for (; g.ld32(at(0x4C)) < g.ld32(at(0x50)); child += 0x60)
        {
            const uint32_t used = g.ld32(world + 0x1C), recs = g.ld32(world + 0x10);
            if (!(used < g.ld32(world + 0x20)) || !(recs < g.ld32(world + 0x14)))
            {
                g.st32(world + 0x78, 1);
                break;
            }
            const uint32_t childDesc = g.ld32(child + 0x5C);
            const uint32_t mat = g.ld32(world + 0x18) + 0x40 * used, box = g.ld32(world + 0x24) + 0x20 * recs;
            placeMatrix(mat, child, childDesc);
            bool keep = true;
            if (boxes != 0)
                copyQ(box, boxes, 0x20);
            else
            {
                placeBox(child, childDesc, mat, box);
                if (g.ld32(at(0x54)) == 0)
                {
                    ctx->vu0_vf[2] = quad(box);
                    ctx->vu0_vf[1] = quad(box + 0x10);
                    ctx->vu0_vf[4] = quad(g.ld32(at(0x110)));
                    ctx->vu0_vf[3] = quad(g.ld32(at(0x110)) + 0x10);
                    uint32_t bits;
                    std::memcpy(&bits, &margin, 4);
                    setReg(ctx, 8, bits);
                    ctx->vu0_vf[5] = _mm_castsi128_ps(ctx->r[8]);
                    ctx->vu0_tpc = 0xDF0;
                    runtime->executeVU0Microprogram(rdram, ctx, 0xDF0);
                    setReg(ctx, 2, ctx->vi[1]);
                    keep = ctx->vi[1] != 0;
                }
            }
            if (keep)
            {
                nest(child, mat, g.ld32(at(0x58)), rec, boxes);
                rec = g.ld32(world + 0xC) + 0x14 * g.ld32(world + 0x10);
            }
            g.st32(at(0x58), g.ld32(at(0x58)) + 1);
            g.st32(at(0x4C), g.ld32(at(0x4C)) + 1);
        }
        ret(ctx, g.ld32(at(0x50)));
        return;
    }
    // testBox grown at the minimum and shrunk at the maximum by the margin
    const uint32_t testBox = g.ld32(at(0x110));
    for (const uint32_t o : {0x30u, 0x34u, 0x38u})
        g.stf(at(o), margin);
    const float lowX = FPU_ADD_S(g.ldf(testBox), margin), lowY = FPU_ADD_S(g.ldf(testBox + 4), margin);
    const float lowZ = FPU_ADD_S(g.ldf(testBox + 8), margin);
    g.stf(at(0x10), lowX);
    g.stf(at(0x14), lowY);
    g.stf(at(0x18), lowZ);
    const float highX = FPU_SUB_S(g.ldf(testBox + 0x10), margin), highY = FPU_SUB_S(g.ldf(testBox + 0x14), margin);
    const float highZ = FPU_SUB_S(g.ldf(testBox + 0x18), margin);
    g.stf(at(0x20), highX);
    g.stf(at(0x24), highY);
    g.stf(at(0x28), highZ);
    ctx->f[0] = highZ;
    ctx->f[1] = highX;
    ctx->f[2] = highY;
    if (flags & 4)
    {
        // a mesh
        if (boxes != 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg(ctx, 8, world + 0x44);
        if (call(rdram, ctx, runtime, g.ld32(shape + 0x48), {shape, matrix, at(0x10), g.ld32(at(0x118))}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg(ctx, 8, g.ld32(at(0x48)));
        setReg(ctx, 9, shape);
        (static_cast<void>(call(rdram, ctx, runtime, 0x2C5220u, {world, g.ld32(at(0x40)), g.ld32(at(0x44)), matrix})), retVoid(ctx));
        return;
    }
    if (boxes != 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x2B3818u, {at(0x10), at(0x10), matrix});
    g.st32(at(0x4C), 0);
    g.st32(at(0x50), call(rdram, ctx, runtime, g.ld32(shape + 0x44), {shape, at(0x10), g.ld32(at(0x118)), world + 0xC}));
    uint32_t rec = record, box = g.ld32(world + 0x24) + 0x20 * indexOf(record);
    uint32_t next = g.ld32(world + 0xC) + 0x14 * g.ld32(world + 0x10);
    for (; g.ld32(at(0x4C)) < g.ld32(at(0x50)); rec += 0x14, box += 0x20)
    {
        const uint32_t used = g.ld32(world + 0x1C);
        if (!(used < g.ld32(world + 0x20)))
        {
            g.st32(world + 0x78, 1);
            break;
        }
        const uint32_t obj = g.ld32(rec + 8), objDesc = g.ld32(obj + 0x5C);
        const uint32_t mat = g.ld32(world + 0x18) + 0x40 * used;
        g.st32(rec, g.ld32(ref));
        g.st32(rec + 0xC, g.ld32(rec + 0xC) + g.ld32(at(0x48)));
        g.st16(rec + 4, static_cast<uint16_t>(g.ld32(at(0x44))));
        g.st32(rec + 0x10, mat);
        placeMatrix(mat, obj, objDesc);
        placeBox(obj, objDesc, mat, box);
        if (g.ld32(objDesc + 0x40) & 1)
        {
            nest(obj, mat, g.ld32(rec + 0xC), next, 0);
            g.st32(rec + 8, 1);
            next = g.ld32(world + 0xC) + 0x14 * g.ld32(world + 0x10);
        }
        else
            g.st32(world + 0x1C, g.ld32(world + 0x1C) + 1);
        g.st32(at(0x4C), g.ld32(at(0x4C)) + 1);
    }
    ret(ctx, g.ld32(at(0x50)));
}
} // namespace fn_002c55c0

// ===== 0x2C5C88 AddShapeRecords_2C5C88 (was 002c5c88_AddShapeRecords_2C5C88.cpp) =====
// 0x2C5C88 AddShapeRecords_2C5C88(world, ref, boxes, box, t0 testBox, t1 extra): adds the collision records of
// the shape ref +0 (u16 ref +4 its part, 0xFFFF for the whole) to the world's lists: records (world +0xC, +0x10 of
// them, room for +0x14; 0x14 each), matrices (+0x18, +0x1C used, room +0x20; 0x40 each) and boxes (+0x24, 0x20
// each, one per record). The whole shape: its matrix (identity when its description, shape +0x5C, has bit 2 at
// +0x40; else the shape's own) and the box go in through AddShapeRecord_2C55C0. A compound shape (u16 +0xC parts
// in a list from +0x10, 0xC each: +0 the part, +8 its local matrix or 0): each part's matrix (the local one, the
// part's own, or both multiplied by the VU0 microprogram at 0xE68) and box (from the boxes list stepping 0x20, the
// one box for a single part, else the part's box method, description +0x10, or func_2D4A70 when the default at
// 0x683034 is set), then, with more than one part, the box tested against testBox by the VU0 microprogram at 0xDF0
// (margin world +0x70): kept parts nest (bit 1: AddShapeRecord_2C55C0) or become records (+0 the ref's 8 bytes
// with the part index at +4, +8 the part, +0xC 0, +0x10 the matrix). Lists full sets world +0x78 = 1. Returns the
// records added.
// 
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_002c5c88 {
PS2X_DECOMP(0x2C5C88, AddShapeRecords_2C5C88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), ref = arg(ctx, 1), boxes = arg(ctx, 2);
    const uint32_t box = arg(ctx, 3), testBox = reg(ctx, 8), extra = reg(ctx, 9);
    const Frame frame(ctx, 0xE0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // lq / sq copies (both addresses forced to a quadword)
    auto copyQ = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        to &= ~0xFu;
        from &= ~0xFu;
        for (uint32_t o = 0; o < bytes; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    auto quad = [&](uint32_t a) { a &= ~0xFu; return _mm_setr_ps(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(a + 12)); };
    auto storeQuad = [&](uint32_t a, __m128 v) {
        a &= ~0xFu;
        float l[4];
        std::memcpy(l, &v, 16);
        for (int k = 0; k < 4; ++k)
            g.stf(a + 4 * k, l[k]);
    };
    const uint32_t first = g.ld32(world + 0x10);
    g.st32(at(0x20), first);
    g.st32(at(0x28), g.ld32(world + 0x18) + 0x40 * g.ld32(world + 0x20));
    g.st32(at(0x10), box);
    uint32_t rec = g.ld32(world + 0xC) + 0x14 * first;
    uint32_t mat = g.ld32(world + 0x18) + 0x40 * g.ld32(world + 0x1C);
    uint32_t boxOut = g.ld32(world + 0x24) + 0x20 * first;
    g.st32(at(0x24), g.ld32(world + 0xC) + 0x14 * g.ld32(world + 0x14));
    const float margin = g.ldf(world + 0x70);
    g.st32(at(0x14), testBox);
    g.st32(at(0x18), extra);
    setReg(ctx, 10, g.ld32(world + 0xC)); // (t2 t3 as the game leaves them)
    setReg(ctx, 11, first << 5);
    // AddShapeRecord_2C55C0(world, ref, part, shape, t0 matrix, t1 0, t2 record, t3 boxes) with testBox / extra on the
    // stack
    auto nest = [&](uint32_t part, uint32_t shape, uint32_t from) {
        g.st32(at(0), g.ld32(at(0x14)));
        g.st32(at(8), g.ld32(at(0x18)));
        setReg(ctx, 8, mat);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, rec);
        setReg(ctx, 11, from);
        call(rdram, ctx, runtime, 0x2C55C0u, {world, ref, part, shape});
    };
    if (g.ld16(ref + 4) == 0xFFFF)
    {
        const uint32_t shape = g.ld32(ref), desc = g.ld32(shape + 0x5C);
        if (g.ld32(desc + 0x40) & 2)
        {
            ctx->f[0] = 0.0f;
            ctx->f[1] = 1.0f;
            g.stf(mat + 0x30, 0.0f);
            g.stf(mat, 1.0f);
            g.st32(mat + 0xC, g.ld32(mat + 0xC) | 0x20003);
            g.stf(mat + 0x28, 1.0f);
            g.stf(mat + 0x14, 1.0f);
            for (const uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
                g.stf(mat + o, 0.0f);
        }
        else
            copyQ(mat, shape, 0x40);
        copyQ(g.ld32(world + 0x24) + 0x20 * first, g.ld32(at(0x10)), 0x20);
        nest(g.ld16(ref + 4), g.ld32(ref), boxes);
        ret(ctx, g.ld32(world + 0x10) - g.ld32(at(0x20)));
        return;
    }
    const uint32_t shape = g.ld32(ref);
    g.st32(at(0x1C), g.ld16(shape + 0xC));
    uint32_t entry = g.ld32(shape + 0x10), from = boxes;
    for (uint32_t i = 0; i < g.ld32(at(0x1C)); ++i, entry += 0xC, from = from != 0 ? from + 0x20 : 0)
    {
        if (!(mat < g.ld32(at(0x28)) && rec < g.ld32(at(0x24))))
        {
            g.st32(world + 0x78, 1);
            break;
        }
        const uint32_t part = g.ld32(entry), local = g.ld32(entry + 8), desc = g.ld32(part + 0x5C);
        // its matrix
        if (g.ld32(desc + 0x40) & 2)
            copyQ(mat, local, 0x40);
        else if (local == 0)
            copyQ(mat, part, 0x40);
        else
        {
            for (uint32_t k = 0; k < 4; ++k)
            {
                ctx->vu0_vf[1 + k] = quad(part + 0x10 * k);
                ctx->vu0_vf[5 + k] = quad(local + 0x10 * k);
            }
            ctx->vu0_tpc = 0xE68;
            runtime->executeVU0Microprogram(rdram, ctx, 0xE68);
            const uint64_t flags = static_cast<uint64_t>(g.ld32(part + 0xC)) & g.ld32(local + 0xC);
            setReg64(ctx, 8, g.ld32(part + 0xC));
            setReg64(ctx, 9, g.ld32(local + 0xC));
            setReg64(ctx, 10, flags);
            g.st32(mat + 0xC, static_cast<uint32_t>(flags));
            for (uint32_t k = 0; k < 4; ++k)
                storeQuad(mat + 0x10 * k, ctx->vu0_vf[9 + k]);
        }
        // its box
        if (from != 0)
            copyQ(boxOut, from, 0x20);
        else if (g.ld32(at(0x1C)) == 1)
            copyQ(boxOut, g.ld32(at(0x10)), 0x20);
        else if (g.ld32(0x683034u) == 0x3372F0u && g.ld16(g.ld32(g.ld32(entry) + 0x5C)) - 1u < 5)
            call(rdram, ctx, runtime, 0x2D4A70u, {g.ld32(entry), mat, 0, boxOut});
        else
            call(rdram, ctx, runtime, g.ld32(desc + 0x10), {g.ld32(entry), mat, 0, boxOut});
        // with more than one part, only one whose box meets testBox
        if (g.ld32(at(0x1C)) != 1)
        {
            ctx->vu0_vf[2] = quad(boxOut);
            ctx->vu0_vf[1] = quad(boxOut + 0x10);
            ctx->vu0_vf[4] = quad(g.ld32(at(0x14)));
            ctx->vu0_vf[3] = quad(g.ld32(at(0x14)) + 0x10);
            uint32_t bits;
            std::memcpy(&bits, &margin, 4);
            setReg(ctx, 8, bits);
            ctx->vu0_vf[5] = _mm_castsi128_ps(ctx->r[8]);
            ctx->vu0_tpc = 0xDF0;
            runtime->executeVU0Microprogram(rdram, ctx, 0xDF0);
            setReg(ctx, 2, ctx->vi[1]);
            if (ctx->vi[1] == 0)
                continue;
        }
        if (g.ld32(desc + 0x40) & 1)
        {
            nest(i & 0xFFFF, g.ld32(entry), from);
            const uint32_t n = g.ld32(world + 0x10);
            mat = g.ld32(world + 0x18) + 0x40 * g.ld32(world + 0x1C);
            rec = g.ld32(world + 0xC) + 0x14 * n;
            boxOut = g.ld32(world + 0x24) + 0x20 * n;
        }
        else
        {
            g.st32(rec + 0x10, mat);
            boxOut += 0x20;
            for (uint32_t b = 0; b < 8; ++b)
                g.st8(rec + b, g.ld8(ref + b));
            mat += 0x40;
            g.st16(rec + 4, static_cast<uint16_t>(i));
            g.st32(rec + 0xC, 0);
            g.st32(rec + 8, g.ld32(entry));
            rec += 0x14;
        }
    }
    const uint32_t count = static_cast<uint32_t>(static_cast<int32_t>((rec - g.ld32(world + 0xC)) * 0xCCCCCCCDu) >> 2);
    g.st32(world + 0x1C, static_cast<uint32_t>(static_cast<int32_t>(mat - g.ld32(world + 0x18)) >> 6));
    g.st32(world + 0x10, count);
    ret(ctx, count - g.ld32(at(0x20)));
}
} // namespace fn_002c5c88

// ===== 0x2C6138 FindBoxPairs_2C6138 (was 002c6138_FindBoxPairs_2C6138.cpp) =====
// 0x2C6138 FindBoxPairs_2C6138(pairs, n1, n2, maskA, maskB): pairs up the n1 records of pairs +0xC (0x14 each:
// +0 a key, u16 +4 a group, +8 the owner, 1 for none) against the n2 records after them, with their boxes (pairs
// +0x24, 0x20 each: the min / max quadwords), up to pairs +8 pairs written to pairs +0 (record, record). Skipped:
// a record without an owner, two with the same key and group, two in group 0xFFFF, a pair whose bit (group x maskA
// +4 + group) is set in maskA's words from +0xC, or whose owners' u16 +0x5A make a set bit in maskB's. The boxes
// are tested by the VU0 microprogram at 0xDF0 (vf2/vf1 the first box, vf4/vf3 the second, vf5 x the margin pairs
// +0x70; vi1 is the answer). Running out of room sets pairs +0x78 = 1. Returns the pair count, also stored at
// pairs +4.
// \nPS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_002c6138 {
PS2X_DECOMP(0x2C6138, FindBoxPairs_2C6138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pairs = arg(ctx, 0), n1 = arg(ctx, 1), n2 = arg(ctx, 2), maskA = arg(ctx, 3), maskB = arg(ctx, 4);
    const Frame frame(ctx, 0xA0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto quad = [&](uint32_t a) { a &= ~0xFu; return _mm_setr_ps(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(a + 12)); };
    auto bit = [&](uint32_t mask, uint32_t i) { return (g.ld32(mask + 0xC + 4 * (i >> 5)) & (1u << (i & 31))) != 0; };
    const float margin = g.ldf(pairs + 0x70);
    ctx->f[0] = margin;
    const uint32_t first = g.ld32(pairs + 0xC), boxes = g.ld32(pairs + 0x24), room = g.ld32(pairs + 8);
    g.st32(at(4), g.ld32(pairs));
    g.st32(at(0), first + 0x14 * n1);
    g.st32(at(8), boxes + 0x20 * n1);
    uint32_t found = 0;
    if (n1 != 0 && room != 0)
    {
        for (uint32_t i = 0; i < n1 && found < room; ++i)
        {
            const uint32_t a = first + 0x14 * i, boxA = boxes + 0x20 * i;
            g.st32(at(0xC), a + 0x14);
            if (g.ld32(a + 8) == 1)
                continue;
            for (uint32_t j = 0; j < n2; ++j)
            {
                const uint32_t b = g.ld32(at(0)) + 0x14 * j, boxB = g.ld32(at(8)) + 0x20 * j;
                const uint32_t ownerB = g.ld32(b + 8);
                if (ownerB == 1)
                    continue;
                const uint32_t groupA = g.ld16(a + 4), groupB = g.ld16(b + 4);
                if (g.ld32(a) == g.ld32(b) && groupA == groupB)
                    continue;
                if (groupA == 0xFFFF && groupB == 0xFFFF)
                    continue;
                if (maskA != 0 && bit(maskA, groupA * g.ld32(maskA + 4) + groupB))
                    continue;
                if (maskB != 0 && bit(maskB, g.ld16(g.ld32(a + 8) + 0x5A) * g.ld32(maskB + 4) + g.ld16(ownerB + 0x5A)))
                    continue;
                ctx->vu0_vf[2] = quad(boxA);
                ctx->vu0_vf[1] = quad(boxA + 0x10);
                ctx->vu0_vf[4] = quad(boxB);
                ctx->vu0_vf[3] = quad(boxB + 0x10);
                uint32_t bits;
                std::memcpy(&bits, &margin, 4);
                setReg(ctx, 8, bits);
                ctx->vu0_vf[5] = _mm_castsi128_ps(ctx->r[8]);
                ctx->vu0_tpc = 0xDF0;
                runtime->executeVU0Microprogram(rdram, ctx, 0xDF0);
                setReg(ctx, 2, ctx->vi[1]);
                if (ctx->vi[1] == 0)
                    continue;
                const uint32_t out = g.ld32(at(4)) + 8 * found;
                g.st32(out, a);
                g.st32(out + 4, b);
                if (++found >= room)
                {
                    g.st32(pairs + 0x78, 1);
                    break;
                }
            }
        }
    }
    g.st32(pairs + 4, found);
    ret(ctx, found);
}
} // namespace fn_002c6138

// ===== 0x2C6388 AddContactGroup_2C6388 (was 002c6388_AddContactGroup_2C6388.cpp) =====
// 0x2C6388 AddContactGroup_2C6388(state, world, hit, f12 maxDepth): turns one VU0 hit (two shape pointers) into
// the next contact group (state +0x2C, 0x120 bytes each, state +0x30 used of +0x34; their points from state +0x38,
// 16 bytes each, +0x3C used of +0x40). With no room for 16 more points or another group the state's overflow flag
// +0x78 is set and 0 returned. The group's points are tested by HitTestAndReact2D0D30_2D1230 when either shape's
// type flags (+8 -> +0x5C -> +0x40) have bit 0x10 (then LoadVu0CollisionData_2D4778 reloads the VU0 data), else by
// HitTestAndReact2CE908_2CEC78 (world +0x70 -> +4, f12 = maxDepth, f13 = state +0x74). A group is kept (1
// returned) when the test found something and its depth +0x110 is at most maxDepth: state +0x30 and +0x3C (each
// end's point count +0x54 / +0xD4 when 5 or more) move on, and each end (+0x58 / +0xD8) gets its shape's id (8
// bytes), +0xC word, three floats (+0x4C/+0x50/+0x54 of its geometry) and type flags. For a flat end (flag 0x40,
// geometry kind +0x48 not 0xE) the plane normal (+0x30) is turned by the shape's matrix (+0x10); unless kind bit 0
// is set, it is flipped when the other shape's extent along it (GetExtentInFrame_2AA0A8 to the stack) lies more on
// its far side. f0 is left at the last value the game used.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002c6388 {
PS2X_DECOMP(0x2C6388, AddContactGroup_2C6388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0), world = arg(ctx, 1), hit = arg(ctx, 2);
    const float maxDepth = ctx->f[12];
    const Frame frame(ctx, 0x90);
    auto at = [&](uint32_t off) { return frame.at(off); };
    const uint32_t pointsUsed = g.ld32(state + 0x3C);
    if (g.ld32(state + 0x40) < pointsUsed + 16 || g.ld32(state + 0x30) >= g.ld32(state + 0x34))
    {
        g.st32(state + 0x78, 1);
        ret(ctx, 0);
        return;
    }
    const uint32_t shapeA = g.ld32(hit), shapeB = g.ld32(hit + 4);
    const uint32_t group = g.ld32(state + 0x2C) + 0x120 * g.ld32(state + 0x30);
    auto typeFlags = [&](uint32_t shape) { return g.ld32(g.ld32(g.ld32(shape + 8) + 0x5C) + 0x40); };
    const uint32_t either = typeFlags(shapeA) | typeFlags(shapeB);
    g.st32(group + 0x50, g.ld32(state + 0x38) + pointsUsed * 16);
    const uint32_t space = g.ld32(world + 0x70);
    ctx->f[13] = g.ldf(state + 0x74);
    uint32_t found;
    if (either & 0x10)
    {
        ctx->f[12] = maxDepth;
        call(rdram, ctx, runtime, 0x2D1230u, {g.ld32(space + 4), hit, group});
        found = reg(ctx, 2);
        call(rdram, ctx, runtime, 0x2D4778u, {g.ld32(space + 4)});
    }
    else
    {
        ctx->f[12] = maxDepth;
        call(rdram, ctx, runtime, 0x2CEC78u, {g.ld32(space + 4), hit, group});
        found = reg(ctx, 2);
    }
    bool kept = false;
    if (found != 0)
    {
        ctx->f[0] = g.ldf(group + 0x110);
        kept = setCC(ctx, FPU_C_LE_S(ctx->f[0], maxDepth));
    }
    if (!kept)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t groupCount = g.ld32(state + 0x30) + 1;
    g.st32(state + 0x30, groupCount);
    if (groupCount >= g.ld32(state + 0x34))
        g.st32(state + 0x78, 1);
    if (g.ld16(group + 0x54) >= 5)
        g.st32(state + 0x3C, g.ld32(state + 0x3C) + g.ld16(group + 0x54));
    if (g.ld16(group + 0xD4) >= 5)
        g.st32(state + 0x3C, g.ld32(state + 0x3C) + g.ld16(group + 0xD4));
    // one end of the group (+0x58 + end x 0x80) from its shape; other is the other end's shape
    auto fillEnd = [&](uint32_t end, uint32_t shape, uint32_t other, uint32_t extentAt) {
        const uint32_t e = group + 0x80 * end;
        g.stu64(e + 0x58, g.ldu64(shape));
        g.st16(e + 0x7E, 0);
        const uint32_t geometry = g.ld32(shape + 8);
        g.st32(e + 0x78, g.ld32(geometry + 0x4C));
        g.st32(e + 0x6C, g.ld32(shape + 0xC));
        g.st32(e + 0x70, g.ld32(geometry + 0x54));
        const uint32_t flags = g.ld32(g.ld32(geometry + 0x5C) + 0x40);
        g.st16(e + 0x7C, flags);
        ctx->f[0] = g.ldf(geometry + 0x50);
        g.stf(e + 0x74, ctx->f[0]);
        if (!(flags & 0x40))
            return;
        const uint32_t kind = g.ld16(geometry + 0x48);
        g.st16(e + 0x7E, kind);
        if (kind == 0xE)
            return;
        // the plane normal through the shape's matrix
        const uint32_t m = g.ld32(shape + 0x10), normal = e + 0x60;
        const float g0 = g.ldf(geometry + 0x30), g1 = g.ldf(geometry + 0x34), g2 = g.ldf(geometry + 0x38);
        for (uint32_t c = 0; c < 12; c += 4)
        {
            const float last = FPU_MUL_S(g2, g.ldf(m + 0x20 + c));
            const float first = FPU_ADD_S(FPU_MUL_S(g0, g.ldf(m + c)), FPU_MUL_S(g1, g.ldf(m + 0x10 + c)));
            g.stf(normal + c, FPU_ADD_S(first, last));
            ctx->f[0] = last;
        }
        if (kind & 1)
            return;
        call(rdram, ctx, runtime, 0x2AA0A8u,
             {g.ld32(other + 8), g.ld32(other + 0x10), normal, at(extentAt), at(extentAt + 4)});
        // the plane's distance along the normal: the shape's position (matrix +0x30) plus the geometry's +0x10 offset
        const uint32_t m2 = g.ld32(shape + 0x10);
        const float n0 = g.ldf(normal), n1 = g.ldf(normal + 4), n2 = g.ldf(normal + 8);
        const float a = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(m2 + 0x30), n0), FPU_MUL_S(g.ldf(m2 + 0x34), n1)),
                                  FPU_MUL_S(g.ldf(m2 + 0x38), n2));
        const float b = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(geometry + 0x10), g.ldf(geometry + 0x30)),
                                            FPU_MUL_S(g.ldf(geometry + 0x14), g.ldf(geometry + 0x34))),
                                  FPU_MUL_S(g.ldf(geometry + 0x18), g.ldf(geometry + 0x38)));
        const float d = FPU_ADD_S(a, b);
        ctx->f[0] = d;
        const float below = FPU_SUB_S(d, g.ldf(at(extentAt))), above = FPU_SUB_S(g.ldf(at(extentAt + 4)), d);
        if (setCC(ctx, FPU_C_LT_S(above, below)))
        {
            ctx->f[0] = FPU_NEG_S(n0);
            g.stf(normal, ctx->f[0]);
            g.stf(normal + 4, FPU_NEG_S(n1));
            g.stf(normal + 8, FPU_NEG_S(n2));
        }
    };
    fillEnd(0, g.ld32(hit), g.ld32(hit + 4), 0);
    fillEnd(1, g.ld32(hit + 4), g.ld32(hit), 8);
    ret(ctx, 1);
}
} // namespace fn_002c6388

// ===== 0x2C68C8 ApplyHitToBoth (was 002c68c8_ApplyHitToBoth.cpp) =====
// 0x2C68C8 ApplyHitToBoth (pair, hit): 0x2A9FA8(a->+8, a->+0x10, 0, &-hit->+0x100.., t0 = hit) on the first body a = pair->+0 (0 gives 0);
// then hit->+0xD0 = hit->+0x50 (+ 16 * hit->+0x54 when that is 5 or more) and 0x2A9FA8(b->+8, b->+0x10, 1, hit + 0x100,
// t0 = hit + 0x80) on the second b = pair->+4; returns whether that worked
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002c68c8 {
PS2X_DECOMP(0x2C68C8, ApplyHitToBoth, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t hit64 = reg64(ctx, 5);
    const uint32_t pair = arg(ctx, 0), hit = static_cast<uint32_t>(hit64);
    const uint32_t base = g.ld32(hit + 0x50);
    Frame frame(ctx, 0x50);
    const uint32_t dir = frame.at(0);
    const float x = neg_s(g.ldf(hit + 0x100)), y = neg_s(g.ldf(hit + 0x104)), z = neg_s(g.ldf(hit + 0x108));
    g.stf(dir + 0, x);
    g.stf(dir + 4, y);
    g.stf(dir + 8, z);
    const uint32_t a = g.ld32(pair);
    setReg64(ctx, 8, hit64);
    jal(rdram, ctx, runtime, 0x2A9FA8u, {g.ld32(a + 8), g.ld32(a + 0x10), 0u, dir});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(hit + 0xD0, base);
    if (g.ld16(hit + 0x54) >= 5)
        g.st32(hit + 0xD0, base + (g.ld16(hit + 0x54) << 4));
    const uint32_t b = g.ld32(pair + 4);
    setReg(ctx, 8, hit + 0x80);
    jal(rdram, ctx, runtime, 0x2A9FA8u, {g.ld32(b + 8), g.ld32(b + 0x10), 1u, hit + 0x100});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_002c68c8

// ===== 0x2C6990 AddPathPoint (was 002c6990_AddPathPoint.cpp) =====
// 0x2C6990 AddPathPoint (pos, path; f12 = value, f13 = spacing): appends pos to path (0x28-byte entries, count +0xAC; point at +0xC,
// f12 at +0x18, +0x1C cleared) unless the spacing is 0 or more and pos is within it (summed |dx|+|dy|+|dz|) of the first
// point, or (with 2 or more points) of the last one; returns 1 when added, else 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002c6990 {
PS2X_DECOMP(0x2C6990, AddPathPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 0), path = arg(ctx, 1);
    const uint32_t count = g.ld32(path + 0xAC);
    const float limit = ctx->f[13];
    if (count != 0)
    {
        ctx->f[0] = 0.0f;
        if (le_s(0.0f, limit))
        {
            const float px = g.ldf(pos), py = g.ldf(pos + 4), pz = g.ldf(pos + 8);
            ctx->f[0] = add_s(add_s(abs_s(sub_s(g.ldf(path + 0xC), px)), abs_s(sub_s(g.ldf(path + 0x10), py))),
                              abs_s(sub_s(g.ldf(path + 0x14), pz)));
            if (le_s(ctx->f[0], limit))
            {
                ret(ctx, 0);
                return;
            }
            if (count >= 2)
            {
                const uint32_t last = path + count * 0x28 - 0x1C;
                ctx->f[0] = add_s(add_s(abs_s(sub_s(g.ldf(last), px)), abs_s(sub_s(g.ldf(last + 4), py))),
                                  abs_s(sub_s(g.ldf(last + 8), pz)));
                if (le_s(ctx->f[0], limit))
                {
                    ret(ctx, 0);
                    return;
                }
            }
        }
    }
    const uint32_t e = path + count * 0x28;
    const uint64_t xy = g.ldu64(pos);
    const uint32_t z = g.ld32(pos + 8);
    g.stu64(e + 0xC, xy);
    g.st32(e + 0x14, z);
    g.st32(e + 0x1C, 0);
    const uint32_t n = g.ld32(path + 0xAC);
    g.stf(e + 0x18, ctx->f[12]);
    g.st32(path + 0xAC, n + 1);
    ret(ctx, 1);
}
} // namespace fn_002c6990

// ===== 0x2C6AA0 RemoveCheapestPoint_2C6AA0 (was 002c6aa0_RemoveCheapestPoint_2C6AA0.cpp) =====
// 0x2C6AA0 RemoveCheapestPoint_2C6AA0(points, costs, count): one step of simplifying a closed outline: points
// are 12 bytes (x, y, z), costs[i] the cost of dropping point i, -1 for points already dropped. The live point
// with the smallest cost (below the constant at 0x6B3B38; the first one wins ties) is dropped (cost -1). Then the
// live neighbours around it are found, wrapping round: next and the one after (next2), prev and the one before
// (prev2). prev's cost becomes |(prev - prev2) x (next - prev2)|^2 / (|next - prev2|^4 + 1) and next's cost |(next
// - prev) x (next2 - prev)|^2 / (|next2 - prev|^4 + 1); the differences and cross products stay on the stack as
// the game leaves them. Returns 1, or 0 when no point was live; f0 is left at the last value the game used.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002c6aa0 {
PS2X_DECOMP(0x2C6AA0, RemoveCheapestPoint_2C6AA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t points = arg(ctx, 0), costs = arg(ctx, 1), count = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto cost = [&](uint32_t i) { return g.ldf(costs + 4 * i); };
    auto dropped = [&](float c) { return setCC(ctx, FPU_C_EQ_S(c, -1.0f)); };
    // the cheapest live point
    float best = g.ldf(0x6B3B38u);
    uint32_t cheapest = count;
    for (uint32_t i = 0; i < count; ++i)
    {
        const float c = cost(i);
        ctx->f[0] = c;
        if (!dropped(c) && setCC(ctx, FPU_C_LT_S(c, best)))
        {
            best = c;
            cheapest = i;
        }
    }
    if (cheapest == count)
    {
        ret(ctx, 0);
        return;
    }
    g.stf(costs + 4 * cheapest, -1.0f);
    // the live neighbours, wrapping round (each search gives up after count steps)
    auto after = [&](uint32_t i) { return i + 1 < count ? i + 1 : 0u; };
    auto before = [&](uint32_t i) { return i != 0 ? i - 1 : count - 1; };
    uint32_t next = cheapest;
    for (uint32_t n = 0; n < count; ++n)
    {
        next = after(next);
        if (!dropped(cost(next)))
            break;
    }
    uint32_t next2 = next;
    for (uint32_t n = 0; n < count; ++n)
    {
        next2 = after(next2);
        if (!dropped(cost(next2)))
            break;
    }
    uint32_t prev = cheapest;
    for (uint32_t n = 0; n < count; ++n)
    {
        prev = before(prev);
        if (!dropped(cost(prev)))
            break;
    }
    uint32_t prev2 = prev;
    for (uint32_t n = 0; n < count; ++n)
    {
        prev2 = before(prev2);
        if (!dropped(cost(prev2)))
            break;
    }
    // cost of a corner: |(a - o) x (b - o)|^2 / (|b - o|^4 + 1), with a - o, b - o and the cross product on the stack
    auto corner = [&](uint32_t o, uint32_t a, uint32_t b, uint32_t crossAt, uint32_t aAt, uint32_t bAt) {
        const uint32_t po = points + 12 * o, pa = points + 12 * a, pb = points + 12 * b;
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(at(aAt + k), FPU_SUB_S(g.ldf(pa + k), g.ldf(po + k)));
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(at(bAt + k), FPU_SUB_S(g.ldf(pb + k), g.ldf(po + k)));
        const float ax = g.ldf(at(aAt)), ay = g.ldf(at(aAt + 4)), az = g.ldf(at(aAt + 8));
        const float bx = g.ldf(at(bAt)), by = g.ldf(at(bAt + 4)), bz = g.ldf(at(bAt + 8));
        const float cx = FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by));
        const float cy = FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz));
        const float cz = FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx));
        g.stf(at(crossAt + 8), cz);
        g.stf(at(crossAt), cx);
        g.stf(at(crossAt + 4), cy);
        const float bLen2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(bx, bx), FPU_MUL_S(by, by)), FPU_MUL_S(bz, bz));
        const float crossLen2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(cx, cx), FPU_MUL_S(cy, cy)), FPU_MUL_S(cz, cz));
        return FPU_DIV_S(crossLen2, FPU_ADD_S(FPU_MUL_S(bLen2, bLen2), 1.0f));
    };
    g.stf(costs + 4 * prev, corner(prev2, prev, next, 0, 0x10, 0x20));
    const float nextCost = corner(prev, next, next2, 0x30, 0x40, 0x50);
    g.stf(costs + 4 * next, nextCost);
    ctx->f[0] = nextCost;
    ret(ctx, 1);
}
} // namespace fn_002c6aa0

// ===== 0x2C6F90 AddClippedPath_2C6F90 (was 002c6f90_AddClippedPath_2C6F90.cpp) =====
// 0x2C6F90 AddClippedPath_2C6F90(planes, points, count, out, f12 offset, f13 bias): adds a polyline (points 16
// bytes apart) to out through AddPathPoint_2C6990. Each point's height is a = (r80 . p - r8C) / (r80 . r100) minus
// b = (r0 . p - rC) / (r0 . r100), with r0, r80, r100 the vectors at planes +0, +0x80, +0x100. One point is added
// with f12 = a - b - bias, f13 = 0, and AddPathPoint's v0 returned. For more, d = a - b - offset - bias goes on
// the stack; when even the lowest point has d > 0 nothing is added. Else the closed outline is clipped at d = 0
// (crossing points interpolated, d = 0) into a stack list of 12-byte points, and the length f13 = the summed x+y+z
// distances from the first point to each other one, times gp-0x7DF8 / (count - 1). With up to 4 points left each
// is added with f12 = d + offset; with more, each point's corner cost (the formula RemoveCheapestPoint_2C6AA0
// uses; the lowest point's is the constant at 0x6B3B3C) goes on the stack, RemoveCheapestPoint drops all but 4,
// and the 4 left are added. Returns 1 (also for count 0); f0 is left at the last value the game used.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002c6f90 {
PS2X_DECOMP(0x2C6F90, AddClippedPath_2C6F90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t planes = arg(ctx, 0), points = arg(ctx, 1), count = arg(ctx, 2), out = arg(ctx, 3);
    const float offset = ctx->f[12], bias = ctx->f[13];
    const Frame frame(ctx, 0x2C0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    if (count == 0)
    {
        ret(ctx, 1);
        return;
    }
    auto dot = [&](uint32_t a, uint32_t b) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(a), g.ldf(b)), FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4))),
                         FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    const float upper = dot(planes + 0x80, planes + 0x100), lower = dot(planes, planes + 0x100);
    auto height = [&](uint32_t p) {
        return FPU_SUB_S(FPU_DIV_S(FPU_SUB_S(dot(planes + 0x80, p), g.ldf(planes + 0x8C)), upper),
                         FPU_DIV_S(FPU_SUB_S(dot(planes, p), g.ldf(planes + 0xC)), lower));
    };
    if (count == 1)
    {
        ctx->f[12] = FPU_SUB_S(height(points), bias);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x2C6990u, {points, out});
        retVoid(ctx); // v0 is AddPathPoint's
        return;
    }
    // each point's d (stack +0), the lowest one, and the summed x+y+z distances from the first point
    const uint32_t dist = at(0x00), costs = at(0x40), clipDist = at(0x80), clipped = at(0xE0);
    float length = 0.0f;
    uint32_t lowest = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t p = points + 16 * i;
        const float d = FPU_SUB_S(FPU_SUB_S(height(p), offset), bias);
        g.stf(dist + 4 * i, d);
        if (i == 0)
            continue;
        if (setCC(ctx, FPU_C_LT_S(d, g.ldf(dist + 4 * lowest))))
            lowest = i;
        length = FPU_ADD_S(length, FPU_ADD_S(FPU_ADD_S(FPU_ABS_S(FPU_SUB_S(g.ldf(points), g.ldf(p))),
                                                       FPU_ABS_S(FPU_SUB_S(g.ldf(points + 4), g.ldf(p + 4)))),
                                             FPU_ABS_S(FPU_SUB_S(g.ldf(points + 8), g.ldf(p + 8)))));
    }
    float f0 = g.ldf(dist + 4 * lowest);
    if (setCC(ctx, FPU_C_LT_S(0.0f, f0)))
    {
        ctx->f[0] = f0;
        ret(ctx, 1);
        return;
    }
    // count - 1 as an unsigned number
    const uint32_t segments = count - 1;
    float segmentsF;
    if (static_cast<int32_t>(segments) >= 0)
        segmentsF = FPU_CVT_S_W(static_cast<int32_t>(segments));
    else
    {
        const float half = FPU_CVT_S_W(static_cast<int32_t>((segments >> 1) | (segments & 1)));
        segmentsF = FPU_ADD_S(half, half);
    }
    length = FPU_MUL_S(length, FPU_DIV_S(g.ldf(reg(ctx, 28) - 0x7DF8), segmentsF));
    // clip the closed outline at d = 0: the points with d <= 0 and the crossings, each with its d
    uint32_t kept = 0, lowestKept = 16;
    auto addCrossing = [&](uint32_t from, uint32_t to, float dFrom, float dTo) {
        const float t = FPU_DIV_S(dFrom, FPU_SUB_S(dFrom, dTo));
        const uint32_t q = points + 16 * from, p = points + 16 * to, c = clipped + 12 * kept;
        for (uint32_t k = 0; k < 12; k += 4)
        {
            f0 = FPU_MUL_S(t, FPU_SUB_S(g.ldf(p + k), g.ldf(q + k)));
            g.stf(c + k, FPU_ADD_S(g.ldf(q + k), f0));
        }
        g.stf(clipDist + 4 * kept, 0.0f);
        ++kept;
    };
    uint32_t prev = segments;
    for (uint32_t i = 0; i < count; ++i)
    {
        const float d = g.ldf(dist + 4 * i), dPrev = g.ldf(dist + 4 * prev);
        f0 = d;
        if (setCC(ctx, FPU_C_LE_S(d, 0.0f)))
        {
            if (setCC(ctx, FPU_C_LT_S(0.0f, dPrev)))
                addCrossing(prev, i, dPrev, d);
            const uint32_t p = points + 16 * i, c = clipped + 12 * kept;
            for (uint32_t k = 0; k < 12; k += 4)
                g.st32(c + k, g.ld32(p + k));
            if (i == lowest)
                lowestKept = kept;
            f0 = d;
            g.stf(clipDist + 4 * kept, d);
            ++kept;
        }
        else if (setCC(ctx, FPU_C_LE_S(dPrev, 0.0f)))
            addCrossing(prev, i, dPrev, d);
        prev = i;
    }
    ctx->f[0] = f0;
    setReg(ctx, 8, clipDist + 4 * kept);
    auto addPoint = [&](uint32_t i) {
        ctx->f[12] = FPU_ADD_S(g.ldf(clipDist + 4 * i), offset);
        ctx->f[13] = length;
        call(rdram, ctx, runtime, 0x2C6990u, {clipped + 12 * i, out});
    };
    if (kept <= 4)
    {
        for (uint32_t i = 0; i < kept; ++i)
            addPoint(i);
        ret(ctx, 1);
        return;
    }
    // each corner's cost, starting with the last point: |(c - p) x (n - p)|^2 / (|n - p|^4 + 1), with c - p, n - p
    // and the cross product on the stack
    setReg(ctx, 8, 12);
    const float lowestCost = g.ldf(0x6B3B3Cu);
    uint32_t before = kept - 2, corner = kept - 1;
    for (uint32_t next = 0; next < kept; ++next)
    {
        if (corner == lowestKept)
            g.stf(costs + 4 * corner, lowestCost);
        else
        {
            const uint32_t po = clipped + 12 * before, pa = clipped + 12 * corner, pb = clipped + 12 * next;
            for (uint32_t k = 0; k < 12; k += 4)
                g.stf(at(0x210 + k), FPU_SUB_S(g.ldf(pa + k), g.ldf(po + k)));
            for (uint32_t k = 0; k < 12; k += 4)
                g.stf(at(0x220 + k), FPU_SUB_S(g.ldf(pb + k), g.ldf(po + k)));
            const float ax = g.ldf(at(0x210)), ay = g.ldf(at(0x214)), az = g.ldf(at(0x218));
            const float bx = g.ldf(at(0x220)), by = g.ldf(at(0x224)), bz = g.ldf(at(0x228));
            const float cx = FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by));
            const float cy = FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz));
            const float cz = FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx));
            g.stf(at(0x208), cz);
            g.stf(at(0x200), cx);
            g.stf(at(0x204), cy);
            const float bLen2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(bx, bx), FPU_MUL_S(by, by)), FPU_MUL_S(bz, bz));
            const float crossLen2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(cx, cx), FPU_MUL_S(cy, cy)), FPU_MUL_S(cz, cz));
            g.stf(costs + 4 * corner, FPU_DIV_S(crossLen2, FPU_ADD_S(FPU_MUL_S(bLen2, bLen2), 1.0f)));
        }
        before = corner;
        corner = next;
    }
    for (uint32_t n = 4; n < kept; ++n)
        call(rdram, ctx, runtime, 0x2C6AA0u, {clipped, costs, kept});
    // add the points still live
    for (uint32_t i = 0; i < kept; ++i)
    {
        ctx->f[0] = g.ldf(costs + 4 * i);
        if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], -1.0f)))
            addPoint(i);
    }
    ret(ctx, 1);
}
} // namespace fn_002c6f90

// ===== 0x2C7A40 CollideConvexPair (was 002c7a40_CollideConvexPair.cpp) =====
// 0x2C7A40 CollideConvexPair (pair, contact, margin f12): the two shapes (+0x50.. and +0xD0.. halves of the pair) are run through the
// distance query 0x2CCF40 (kinds 1 -> 0, 2 -> 1, else 2; result distance at stack+0x110 against radius sum +0x78 + +0xF8
// plus +0x110); when it hits within the margin the contact gets the pair's point (+0x100), ids, frictions (min of the
// two), the manifold from 0x2C6F90, zero impulses and the two materials (+0x6C/+0xEC) per point, and a normal override
// from a one-sided shape (+0x7C/+0xFC bit 0x40). Returns 1 for a contact, else 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002c7a40 {
PS2X_DECOMP(0x2C7A40, CollideConvexPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x170);
    const uint32_t pair = arg(ctx, 0), contact = arg(ctx, 1);
    const float margin = ctx->f[12];
    const uint32_t sp = frame.at(0), work = sp + 0x10, dist = sp + 0x110, kindA = sp + 0x114, kindB = sp + 0x118;
    const float rA = g.ldf(pair + 0x78), rB = g.ldf(pair + 0xF8);
    const float radii = add_s(rA, rB);
    const uint32_t typeA = g.ld16(pair + 0x54), typeB = g.ld16(pair + 0xD4);
    const float gap = sub_s(rB, rA);
    g.stf(dist, add_s(g.ldf(pair + 0x110), radii));
    const auto kind = [](uint32_t t) { return t == 1 ? 0u : t == 2 ? 1u : 2u; };
    g.st32(kindA, kind(typeA));
    g.st32(kindB, kind(typeB));
    ctx->f[12] = gap;
    ctx->f[13] = g.ldf(pair + 0x10C);
    g.st32(sp, pair);
    g.st32(sp + 8, work);
    const uint32_t hit = jal(rdram, ctx, runtime, 0x2CCF40u,
        {g.ld32(pair + 0x50), typeA, g.ld32(pair + 0xD0), typeB, pair + 0x100, dist, kindA, kindB});
    ctx->f[0] = sub_s(g.ldf(dist), radii);
    ctx->f[12] = margin;
    if (lt_s(margin, ctx->f[0]) || hit == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t point = g.ldu64(pair + 0x100);
    const uint32_t pointZ = g.ld32(pair + 0x108);
    g.stu64(contact, point);
    g.st32(contact + 8, pointZ);
    g.stu64(contact + 0xB4, g.ldu64(pair + 0x58));
    g.stu64(contact + 0xBC, g.ldu64(pair + 0xD8));
    ctx->f[13] = radii;
    const uint32_t a = g.ld8(kindA), b = g.ld8(kindB);
    const float frictionA = min_s(g.ldf(pair + 0x70), g.ldf(pair + 0xF0));
    g.st16(contact + 0xCE, 0);
    g.stf(contact + 0xC4, frictionA);
    g.st32(contact + 0xAC, 0);
    const float frictionB = min_s(g.ldf(pair + 0x74), g.ldf(pair + 0xF4));
    g.st8(contact + 0xCC, a);
    g.st8(contact + 0xCD, b);
    g.stf(contact + 0xC8, frictionB);
    jal(rdram, ctx, runtime, 0x2C6F90u, {pair, work, hit, contact});
    if (g.ld32(contact + 0xAC) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = 0.0f;
    for (uint32_t i = 0, p = contact + 0x20; i < g.ld32(contact + 0xAC); ++i, p += 0x28)
    {
        const uint32_t matA = g.ld32(pair + 0x6C);
        g.stf(p + 8, 0.0f);
        g.st32(p + 0xC, matA);
        g.stf(p + 4, 0.0f);
        const uint32_t matB = g.ld32(pair + 0xEC);
        g.stf(p, 0.0f);
        g.st32(p + 0x10, matB);
    }
    // a one-sided shape decides the normal: A's flipped, or B's as it is
    const auto oneSided = [&](uint32_t half, uint32_t kindAt) {
        const uint32_t sides = g.ld16(pair + half + 0x2E);
        if ((g.ld16(pair + half + 6) & ~sides) != 0)
            return true;
        return g.ld32(kindAt) == 2 && (sides & 1) != 0;
    };
    if ((g.ld16(pair + 0x7C) & 0x40) != 0 && g.ld16(pair + 0x7E) != 0xE)
    {
        if (oneSided(0x50, kindA))
        {
            ctx->f[0] = neg_s(g.ldf(pair + 0x60));
            g.stf(contact, ctx->f[0]);
            g.stf(contact + 4, neg_s(g.ldf(pair + 0x64)));
            ctx->f[0] = neg_s(g.ldf(pair + 0x68));
            g.stf(contact + 8, ctx->f[0]);
        }
    }
    else if ((g.ld16(pair + 0xFC) & 0x40) != 0 && g.ld16(pair + 0xFE) != 0xE)
    {
        if (oneSided(0xD0, kindB))
        {
            const uint64_t n = g.ldu64(pair + 0xE0);
            const uint32_t nz = g.ld32(pair + 0xE8);
            g.stu64(contact, n);
            g.st32(contact + 8, nz);
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002c7a40

// ===== 0x2C7CF0 MakeContacts_2C7CF0 (was 002c7cf0_MakeContacts_2C7CF0.cpp) =====
// 0x2C7CF0 MakeContacts_2C7CF0(state, groups, count, contacts, maxContacts): turns count contact groups for the
// same two ends (0x120 bytes each; the first one's ends +0x58/+0x5C and +0xD8/+0xDC: object and u16 index, 0xFFFF
// none) into contacts (0xE0 bytes each). An end's flags are its object's +8 (0 for none). When either end has flag
// 0x20 no contacts are made: each end with flag 0x40 only gets a touch record (below, contact 0) and 0 is
// returned. Otherwise CollideConvexPair_2C7A40 (f12 = state +0x70) fills contacts from slot 1 on, one per group
// that touches, until maxContacts - 1 are made; then either 0x2C8CC0 reduces them (when the word at gp-0x753C is
// set; f12 = state +0x74, its answer is the count) or the last one is moved to slot 0 (its +0xB0 word kept). When
// either end has flag 0x40, each contact made gives each such end a touch record: state +0x64 holds up to +0x6C
// records of 0x14 bytes (+0x68 used): +0 the object, +4 the other end's object and index (8 bytes), +0xC the
// contact, +0x10 the object's previous first record (+0x2C, which becomes this one). Returns the number of
// contacts.
#include "ps2x_decomp.h"
namespace fn_002c7cf0 {
PS2X_DECOMP(0x2C7CF0, MakeContacts_2C7CF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0), groups = arg(ctx, 1), count = arg(ctx, 2), contacts = arg(ctx, 3);
    const Frame frame(ctx, 0xC0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.st32(at(0), reg(ctx, 8));
    if (count == 0)
    {
        ret(ctx, 0);
        return;
    }
    // each end's object flags (+8), 0 for none
    g.st32(at(4), g.ld16(groups + 0x5C) == 0xFFFF ? 0u : g.ld32(g.ld32(groups + 0x58) + 8));
    g.st32(at(8), g.ld16(groups + 0xDC) == 0xFFFF ? 0u : g.ld32(g.ld32(groups + 0xD8) + 8));
    // a touch record for the end whose object is at +objAt, the other end at +otherAt
    auto touch = [&](uint32_t objAt, uint32_t otherAt, uint32_t contact) {
        const uint32_t used = g.ld32(state + 0x68);
        if (used >= g.ld32(state + 0x6C))
            return;
        const uint32_t object = g.ld32(groups + objAt);
        const uint32_t record = g.ld32(state + 0x64) + 0x14 * used;
        g.st32(state + 0x68, used + 1);
        g.st32(record, object);
        g.stu64(record + 4, g.ldu64(groups + otherAt));
        g.st32(record + 0xC, contact);
        g.st32(record + 0x10, g.ld32(object + 0x2C));
        g.st32(object + 0x2C, record);
    };
    if ((g.ld32(at(4)) & 0x20) || (g.ld32(at(8)) & 0x20)) // triggers: no contacts
    {
        if (g.ld32(at(4)) & 0x40)
            touch(0x58, 0xD8, 0);
        if (g.ld32(at(8)) & 0x40)
            touch(0xD8, 0x58, 0);
        ret(ctx, 0);
        return;
    }
    uint32_t slot = contacts + 0xE0;
    g.st32(at(0xC), slot);
    const uint32_t flags = g.ld32(at(4)) | g.ld32(at(8));
    g.st32(at(0x10), flags);
    uint32_t made = 0;
    const uint32_t room = g.ld32(at(0)) - 1;
    if (room != 0)
    {
        uint32_t group = groups;
        for (uint32_t k = 0; k < count && made < room; ++k, group += 0x120)
        {
            ctx->f[12] = g.ldf(state + 0x70);
            call(rdram, ctx, runtime, 0x2C7A40u, {group, slot});
            if (reg(ctx, 2) != 0)
            {
                ++made;
                slot += 0xE0;
            }
        }
    }
    uint32_t result = 0;
    if (made != 0)
    {
        if (g.ld32(reg(ctx, 28) - 0x753C) != 0)
        {
            ctx->f[12] = g.ldf(state + 0x74);
            call(rdram, ctx, runtime, 0x2C8CC0u, {g.ld32(at(0xC)), made, g.ld32(state + 0x7C), contacts, g.ld32(at(0))});
            result = reg(ctx, 2);
        }
        else // the last contact moves to slot 0, whose +0xB0 stays
        {
            const uint32_t keep = g.ld32(contacts + 0xB0), last = contacts + made * 0xE0;
            for (uint32_t o = 0; o < 0xE0; o += 8)
                g.stu64(contacts + o, g.ldu64(last + o));
            g.st32(contacts + 0xB0, keep);
            result = made;
        }
    }
    if (g.ld32(at(0x10)) & 0x40)
    {
        const bool touchA = g.ld32(at(4)) & 0x40, touchB = g.ld32(at(8)) & 0x40;
        for (uint32_t k = 0; k < result; ++k)
        {
            if (touchA)
                touch(0x58, 0xD8, contacts + 0xE0 * k);
            if (touchB)
                touch(0xD8, 0x58, contacts + 0xE0 * k);
        }
    }
    ret(ctx, result);
}
} // namespace fn_002c7cf0

// ===== 0x2C8238 PruneContacts (was 002c8238_PruneContacts.cpp) =====
// 0x2C8238 PruneContacts(contacts, count; f12 tolerance): turns off contacts (0xE0 each; +0xAC active) that another
// contact covers. Contact fields: normal +0, point +0xC, depth +0x18, ids +0x2C / +0x30, the object +0xB4 with a
// part index +0xB8 (16 bits, 0xFFFF: the object itself; otherwise word 0 of entry index (0xC each) of the object's
// +0x10 table), kinds +0xCC / +0xCD (bytes), the link +0xDC.
//   The active contacts are linked (each in front of the ones before) into one list when there are fewer than 5
//   (nothing more is done with fewer than 2 active), otherwise into 16 lists by id +0x2C & 0xF (cleared first with
//   0x3124F4(lists, 0, 0x40)).
//   Pass 1 (kinds +0xCD, gp-0x7DF4) over every pair A, B (B after A in a list): both ids equal (the first counts as
//   equal when the part's type record (+0x5C) has +0x40 bit 2 set), then
//     A of kind 2 and B of kind 0 / 1 with A's depth below B's: B goes off when it is off already or when
//       |A.normal . (A.point - B.point)| < tolerance * k + max(|A.depth|, |B.depth|) * 0.5;
//     B of kind 2 and A of kind 0 / 1 with B's depth below A's: the same the other way round, and then A goes off
//       and A's turn ends.
//   Between the passes the single list drops the contacts gone off, or the 16 lists are rebuilt by id +0x30.
//   Pass 2 the same with kinds +0xCC and gp-0x7DF0.
// The differences are kept on the frame (+0x40 / +0x50 pass 1, +0x60 / +0x70 pass 2), as the game does, and f0 is
// left as the game leaves it.
// 0xD0-byte frame: the lists +0, ra +0x80, s2..s0 +0x90..+0xB0, f20 +0xC0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002c8238 {
PS2X_DECOMP(0x2C8238, PruneContacts, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t contacts = reg(ctx, 4), count = reg(ctx, 5);
    const float tolerance = ctx->f[12];
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], 6 * sizeof(uint64_t));
    const int slotOf[3] = {0xB0, 0xA0, 0x90}; // s0..s2
    for (int i = 0; i < 3; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x80u, ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0xC0u, f20);
    float f0 = ctx->f[0];
    const auto finish = [&]() {
        ctx->f[0] = f0;
        std::memcpy(&ctx->r[16], saved, 6 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        ctx->f[20] = g.ldf(sp + 0xC0u);
        retVoid(ctx);
    };
    const auto contact = [&](uint32_t i) { return contacts + i * 0xE0u; };
    const auto active = [&](uint32_t c) { return g.ld32(c + 0xACu) != 0; };
    const auto next = [&](uint32_t c) { return g.ld32(c + 0xDCu); };
    // count elements through the game's unrolled loop (exactly count for a count below 0x80000000)
    const auto unrolled = [&](const auto &body) {
        uint32_t k = 0;
        if (static_cast<int32_t>(count) <= 0)
            body(k++);
        else
        {
            for (uint32_t r = count & 3u; r != 0; --r)
                body(k++);
            if ((count & 3u) == 0)
                for (int q = 0; q < 4; ++q)
                    body(k++);
        }
        while (k < count)
            for (int q = 0; q < 4; ++q)
                body(k++);
    };
    const auto clearLists = [&]() {
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0x40u);
        call(rdram, ctx, runtime, 0x3124F4u);
        f0 = ctx->f[0];
    };
    const auto bucketBy = [&](uint32_t idOffset) {
        if (count == 0)
            return;
        unrolled([&](uint32_t k) {
            const uint32_t c = contact(k);
            if (!active(c))
                return;
            const uint32_t list = sp + (g.ld32(c + idOffset) & 0xFu) * 4u;
            g.st32(c + 0xDCu, g.ld32(list));
            g.st32(list, c);
        });
    };
    // |n . (p - q)| < tolerance * k + max(|da|, |db|) * 0.5, with p - q stored at d; f0 as the game leaves it
    const auto covers = [&](uint32_t p, uint32_t q, uint32_t d, float k) {
        const float dx = sub_s(g.ldf(p + 0xCu), g.ldf(q + 0xCu));
        g.stf(d, dx);
        const float dy = sub_s(g.ldf(p + 0x10u), g.ldf(q + 0x10u));
        g.stf(d + 4u, dy);
        const float dz = sub_s(g.ldf(p + 0x14u), g.ldf(q + 0x14u));
        g.stf(d + 8u, dz);
        const float half = mul_s(max_s(abs_s(g.ldf(p + 0x18u)), abs_s(g.ldf(q + 0x18u))), 0.5f);
        f0 = mul_s(g.ldf(p + 8u), dz);
        const float dist = abs_s(add_s(add_s(mul_s(g.ldf(p), dx), mul_s(g.ldf(p + 4u), dy)), f0));
        return lt_s(dist, add_s(mul_s(tolerance, k), half));
    };
    // what the last pair compared left in t0-t2 (seen by the second 0x3124F4 call), t3 = 2 once there was one
    bool anyPair = false;
    uint32_t lastT0 = 0, lastT1 = 0, lastT2 = 0;
    const auto pass = [&](uint32_t lists, uint32_t kindOffset, uint32_t kOffset, uint32_t dA, uint32_t dB) {
        for (uint32_t l = 0; l < lists; ++l)
            for (uint32_t a = g.ld32(sp + l * 4u); a != 0; a = next(a))
            {
                uint32_t b = next(a);
                if (b == 0)
                    continue;
                const uint32_t part = g.ld16(a + 0xB8u);
                const float k = g.ldf(gp - kOffset);
                for (; b != 0; b = next(b))
                {
                    bool sameFirst = g.ld32(a + 0x2Cu) == g.ld32(b + 0x2Cu);
                    const bool sameSecond = g.ld32(a + 0x30u) == g.ld32(b + 0x30u);
                    const uint32_t object = part == 0xFFFFu
                                                ? g.ld32(a + 0xB4u)
                                                : g.ld32(g.ld16(a + 0xB8u) * 0xCu + g.ld32(g.ld32(a + 0xB4u) + 0x10u));
                    const uint32_t kindA = g.ld8(a + kindOffset), kindB = g.ld8(b + kindOffset);
                    if ((g.ld32(g.ld32(object + 0x5Cu) + 0x40u) & 4u) != 0)
                        sameFirst = true;
                    anyPair = true;
                    lastT0 = sameFirst;
                    lastT1 = kindA;
                    lastT2 = sameSecond;
                    if (kindA == 2u)
                    {
                        if (kindB >= 2u || !sameFirst || !sameSecond)
                            continue;
                        f0 = g.ldf(b + 0x18u);
                        if (!lt_s(g.ldf(a + 0x18u), f0))
                            continue;
                        if (!active(b) || covers(a, b, dA, k))
                            g.st32(b + 0xACu, 0);
                    }
                    else
                    {
                        if (kindB != 2u || kindA >= 2u || !sameFirst || !sameSecond)
                            continue;
                        f0 = g.ldf(b + 0x18u);
                        if (!lt_s(f0, g.ldf(a + 0x18u)))
                            continue;
                        if (!active(a) || covers(b, a, dB, k))
                        {
                            g.st32(a + 0xACu, 0);
                            break;
                        }
                    }
                }
            }
    };

    uint32_t lists;
    if (count < 5u)
    {
        lists = 1;
        g.st32(sp, 0);
        uint32_t live = 0, last = 0;
        if (count != 0)
        {
            unrolled([&](uint32_t k) {
                const uint32_t c = contact(k);
                if (!active(c))
                    return;
                g.st32(c + 0xDCu, last);
                ++live;
                last = c;
            });
            g.st32(sp, last);
        }
        if (live < 2u)
            return finish();
    }
    else
    {
        lists = 16;
        clearLists();
        bucketBy(0x2Cu);
    }
    pass(lists, 0xCDu, 0x7DF4u, sp + 0x40u, sp + 0x50u);
    if (lists == 1u)
    {
        if (g.ld32(sp) != 0) // drop the contacts gone off
        {
            uint32_t link = sp;
            do
            {
                const uint32_t c = g.ld32(link);
                if (active(c))
                    link = c + 0xDCu;
                else
                    g.st32(link, next(c));
            } while (g.ld32(link) != 0);
        }
    }
    else
    {
        setReg(ctx, 7, 16); // a3: the list loop's end
        if (anyPair)
        {
            setReg(ctx, 8, lastT0);
            setReg(ctx, 9, lastT1);
            setReg(ctx, 10, lastT2);
            setReg(ctx, 11, 2);
        }
        else // the first linking loop's (four contacts a time) pointers
        {
            setReg(ctx, 8, contact(count - 1u));
            setReg(ctx, 9, contact(count) + 0xDCu);
            setReg(ctx, 10, contact(count) + 0xDCu);
        }
        clearLists();
        bucketBy(0x30u);
    }
    pass(lists, 0xCCu, 0x7DF0u, sp + 0x60u, sp + 0x70u);
    finish();
}
} // namespace fn_002c8238

// ===== 0x2C8CC0 ReduceContacts (was 002c8cc0_ReduceContacts.cpp) =====
// 0x2C8CC0 ReduceContacts(in, count, sort, out, maxOut, f12 scale): merges the contact manifolds of a body pair.
// A manifold is 0xE0 bytes: +0 the normal, +0xC up to 4 points of 0x28 bytes (position, depth +0xC, ...), +0xAC
// the point count, +0xB0 kept by the output, +0xCC / +0xCD two bits per point, +0xD8 an index and +0xDC a link.
// One manifold (or all points in one): it is copied to out (out +0xB0 kept) and its first point's bits repeated
// for each point; returns 1. Otherwise (after 0x2C8238(in, count, scale) when sort is set) manifolds with points
// are grouped: one joins the first group whose first manifold has a normal within gp-0x7DEC (dot product) and
// whose plane is within scale * gp-0x7DE8 of its first point (either way); up to maxOut groups (out +0xD8 the
// first manifold, the others linked by +0xDC). A one-manifold group is copied as it is. Otherwise the normal is
// the normalized (0x2B4830) point-weighted sum of the normals; with up to 4 points the group's points are all
// kept (but those within scale * gp-0x7DE0 of one already in); with more, the points farthest both ways along
// the axis from the deepest point to the centroid and along normal x that axis are kept (each unless within
// scale * gp-0x7DE4 of one already in), the first one's manifold giving the rest.
// Returns the group count (0 when nothing is in).
// 0x170-byte frame: the normal sum +0, the point sum +0x10, a plane offset +0x20, the axis +0x30, the deepest
// point / the second axis +0x40, the chosen manifolds / points +0x50..+0x60.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_002c8cc0 {
namespace
{
const uint32_t kSize = 0xE0u, kPoint = 0x28u;

void copyBytes(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from, uint32_t n)
{
    for (uint32_t o = 0; o < n; o += 8u)
    {
        const uint64_t v = g.ld64(from + o);
        g.st64(to + o, v);
    }
}
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
// Copies a whole manifold, keeping the destination's +0xB0.
void copyManifold(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint32_t kept = g.ld32(to + 0xB0u);
    copyBytes(g, to, from, kSize);
    g.st32(to + 0xB0u, kept);
}
// Repeats the first point's two bits (in +0xCC and +0xCD) for each point.
void repeatBits(const ps2x_decomp::Guest &g, uint32_t m)
{
    const uint32_t n = g.ld32(m + 0xACu);
    if (!(1u < n))
        return;
    uint32_t a = g.ld8(m + 0xCCu), b = g.ld8(m + 0xCDu);
    for (uint32_t i = 1; i < n; ++i)
    {
        a |= a << 2;
        b |= b << 2;
    }
    g.st8(m + 0xCCu, static_cast<uint8_t>(a));
    g.st8(m + 0xCDu, static_cast<uint8_t>(b));
}
}

PS2X_DECOMP(0x2C8CC0, ReduceContacts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t in = arg(ctx, 0), count = arg(ctx, 1), out = arg(ctx, 3), maxOut = arg(ctx, 4);
    const bool sort = arg(ctx, 2) != 0;
    const float scale = ctx->f[12];
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x170);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    const uint32_t savedAt[9] = {0x120u, 0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x90u, reg64(ctx, 31));
    const uint32_t savedF[7] = {22, 26, 25, 24, 23, 21, 20};
    for (int i : savedF)
        g.stf(sp + 0x130u + (i - 20) * 8u, ctx->f[i]);
    const auto finish = [&](uint32_t result) {
        setReg(ctx, 2, result);
        for (int i = 0; i < 9; ++i)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
            std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
        }
        setReg64(ctx, 31, g.ld64(sp + 0x90u));
        for (int i : savedF)
            ctx->f[i] = g.ldf(sp + 0x130u + (i - 20) * 8u);
        retVoid(ctx);
    };
    const auto ufloat = [](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };
    const auto record = [&](uint32_t base, uint32_t i) { return base + i * kSize; };

    g.st32(sp + 0x50u, 0);
    if (count == 0 || maxOut == 0)
        return finish(0);
    if (count == 1)
    {
        if (g.ld32(in + 0xACu) == 0)
            return finish(0);
        copyManifold(g, out, in);
        repeatBits(g, out);
        return finish(1);
    }
    if (sort)
    {
        ctx->f[12] = scale;
        call(rdram, ctx, runtime, 0x2C8238u);
    }
    // All the points in one manifold: that one is the answer.
    uint32_t total = 0, last = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t n = g.ld32(record(in, i) + 0xACu);
        if (n != 0)
        {
            total += n;
            last = i;
        }
    }
    if (total == 0)
        return finish(0);
    if (total == g.ld32(record(in, last) + 0xACu))
    {
        copyManifold(g, out, record(in, last));
        repeatBits(g, out);
        return finish(1);
    }

    // Group the manifolds by normal and plane.
    uint32_t groups = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t m = record(in, i);
        if (g.ld32(m + 0xACu) == 0)
            continue;
        uint32_t k = 0;
        if (groups != 0)
        {
            const float cosLimit = g.ldf(gp - 0x7DECu), planeK = g.ldf(gp - 0x7DE8u);
            const float nx = g.ldf(m), ny = g.ldf(m + 4u), nz = g.ldf(m + 8u);
            for (; k < groups; ++k)
            {
                const uint32_t first = record(in, g.ld32(record(out, k) + 0xD8u));
                ctx->f[0] = add_s(add_s(mul_s(nx, g.ldf(first)), mul_s(ny, g.ldf(first + 4u))), mul_s(nz, g.ldf(first + 8u)));
                if (!lt_s(cosLimit, ctx->f[0]))
                    continue;
                const float dx = sub_s(g.ldf(m + 0xCu), g.ldf(first + 0xCu));
                g.stf(sp + 0x20u, dx);
                const float dy = sub_s(g.ldf(m + 0x10u), g.ldf(first + 0x10u));
                g.stf(sp + 0x24u, dy);
                const float dz = sub_s(g.ldf(m + 0x14u), g.ldf(first + 0x14u));
                g.stf(sp + 0x28u, dz);
                const float limit = mul_s(scale, planeK);
                const bool onMine = lt_s(abs_s(add_s(add_s(mul_s(g.ldf(m), dx), mul_s(g.ldf(m + 4u), dy)), mul_s(g.ldf(m + 8u), dz))), limit);
                ctx->f[0] = abs_s(add_s(add_s(mul_s(g.ldf(first), dx), mul_s(g.ldf(first + 4u), dy)), mul_s(g.ldf(first + 8u), dz)));
                const bool onTheirs = lt_s(ctx->f[0], limit);
                if (onMine || onTheirs)
                {
                    g.st32(m + 0xDCu, g.ld32(first + 0xDCu));
                    g.st32(first + 0xDCu, m);
                    break;
                }
            }
        }
        if (k == groups && groups < maxOut)
        {
            g.st32(record(out, groups) + 0xD8u, i);
            ++groups;
            g.st32(m + 0xDCu, 0);
        }
    }
    if (groups == 0)
        return finish(0);

    // Points closer than limit (Manhattan) to one of the n points at q are left out; the last distance is left in
    // f0. (The game's loop is unrolled by 4, and its 4-at-a-time part, which leaves only the z part in f0, is never
    // reached: a group's output has at most 3 points before one is added.)
    const auto nearAny = [&](uint32_t p, uint32_t q, uint32_t n, float limit) {
        const float px = g.ldf(p), py = g.ldf(p + 4u), pz = g.ldf(p + 8u);
        for (uint32_t k = 0; k < n; ++k, q += kPoint)
        {
            const float adz = abs_s(sub_s(pz, g.ldf(q + 8u)));
            const float d = add_s(add_s(abs_s(sub_s(px, g.ldf(q))), abs_s(sub_s(py, g.ldf(q + 4u)))), adz);
            ctx->f[0] = d;
            if (lt_s(d, limit))
                return true;
        }
        return false;
    };
    // Appends point p of manifold from to the group's output (its bits moved up to the new slot), unless near one.
    const auto addPoint = [&](uint32_t o, uint32_t from, uint32_t p, float limit) {
        const uint32_t bitsA = g.ld8(from + 0xCCu), bitsB = g.ld8(from + 0xCDu);
        const uint32_t n = g.ld32(o + 0xACu);
        if (n != 0 && nearAny(p, o + 0xCu, n, limit))
            return;
        copyBytes(g, o + 0xCu + n * kPoint, p, kPoint);
        const uint32_t shift = (n * 2u) & 0x1Fu;
        g.st8(o + 0xCCu, static_cast<uint8_t>(g.ld8(o + 0xCCu) | (bitsA << shift)));
        g.st8(o + 0xCDu, static_cast<uint8_t>(g.ld8(o + 0xCDu) | (bitsB << shift)));
        g.st32(o + 0xACu, g.ld32(o + 0xACu) + 1u);
    };

    uint32_t maxAlong = 0, maxAcross = 0, minAcross = 0; // the chosen manifolds (s7, fp, t9), kept between groups
    const float one = 1.0f;
    for (uint32_t k = 0; k < groups; ++k)
    {
        const uint32_t o = record(out, k);
        const uint32_t first = record(in, g.ld32(o + 0xD8u));
        if (g.ld32(first + 0xDCu) == 0)
        {
            copyManifold(g, o, first);
            repeatBits(g, o);
            continue;
        }
        // The group's normal (point-weighted), point sum and deepest point.
        uint32_t points = 0;
        for (uint32_t m = first; m != 0; m = g.ld32(m + 0xDCu))
            points += g.ld32(m + 0xACu);
        float deepest = g.ldf(0x6B3B48u);
        for (int c = 0; c < 3; ++c)
        {
            g.st32(sp + 8u - c * 4u, 0);
            g.st32(sp + 0x18u - c * 4u, 0);
        }
        for (uint32_t m = first; m != 0; m = g.ld32(m + 0xDCu))
        {
            const uint32_t n = g.ld32(m + 0xACu);
            for (uint32_t c = 0; c < 3; ++c)
            {
                ctx->f[0] = mul_s(g.ldf(m + c * 4u), ufloat(n));
                g.stf(sp + c * 4u, add_s(g.ldf(sp + c * 4u), ctx->f[0]));
            }
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint32_t p = m + 0xCu + i * kPoint;
                for (uint32_t c = 0; c < 3; ++c)
                    g.stf(sp + 0x10u + c * 4u, add_s(g.ldf(sp + 0x10u + c * 4u), g.ldf(p + c * 4u)));
                ctx->f[0] = g.ldf(p + 0xCu);
                if (lt_s(ctx->f[0], deepest))
                {
                    copy12(g, sp + 0x40u, p);
                    deepest = ctx->f[0];
                }
            }
        }
        setReg(ctx, 4, sp);
        setReg(ctx, 5, sp);
        call(rdram, ctx, runtime, 0x2B4830u);
        for (uint32_t c = 0; c < 3; ++c)
        {
            const float inv = div_s(one, ufloat(points));
            ctx->f[0] = g.ldf(sp + 0x10u + c * 4u);
            g.stf(sp + 0x10u + c * 4u, mul_s(ctx->f[0], inv));
        }

        if (points < 5u)
        {
            // Keep every point (but near duplicates).
            copyManifold(g, o, first);
            const float dupK = g.ldf(gp - 0x7DE0u);
            for (uint32_t m = g.ld32(first + 0xDCu); m != 0; m = g.ld32(m + 0xDCu))
            {
                const uint32_t n = g.ld32(m + 0xACu);
                for (uint32_t i = 0; i < n; ++i)
                    addPoint(o, m, m + 0xCu + i * kPoint, mul_s(scale, dupK));
            }
            copy12(g, o, sp);
            continue;
        }

        // More than 4: the axis from the deepest point to the centroid, and the normal x that axis.
        const float ax = sub_s(g.ldf(sp + 0x10u), g.ldf(sp + 0x40u));
        const float ay = sub_s(g.ldf(sp + 0x14u), g.ldf(sp + 0x44u));
        const float az = sub_s(g.ldf(sp + 0x18u), g.ldf(sp + 0x48u));
        g.stf(sp + 0x30u, ax);
        g.stf(sp + 0x34u, ay);
        g.stf(sp + 0x38u, az);
        ctx->f[0] = abs_s(az);
        if (lt_s(add_s(add_s(abs_s(ax), abs_s(ay)), ctx->f[0]), fbits(0x00800000u)))
            g.stf(sp + 0x30u, one);
        const float nx = g.ldf(sp), ny = g.ldf(sp + 4u), nz = g.ldf(sp + 8u);
        const float dx = g.ldf(sp + 0x30u), dy = g.ldf(sp + 0x34u), dz = g.ldf(sp + 0x38u);
        const float cx = sub_s(mul_s(ny, dz), mul_s(nz, dy));
        const float cz = sub_s(mul_s(nx, dy), mul_s(ny, dx));
        ctx->f[0] = mul_s(nx, dz);
        const float cy = sub_s(mul_s(nz, dx), ctx->f[0]);
        g.stf(sp + 0x40u, cx);
        g.stf(sp + 0x48u, cz);
        g.stf(sp + 0x44u, cy);
        float maxA = g.ldf(0x6B3B4Cu), maxC = maxA, minC = g.ldf(0x6B3B48u);
        ctx->f[14] = minC; // the smallest along the axis
        for (uint32_t m = first; m != 0; m = g.ld32(m + 0xDCu))
        {
            const uint32_t n = g.ld32(m + 0xACu);
            if (n == 0)
                continue;
            ctx->f[15] = dz;
            ctx->f[13] = cx;
            ctx->f[12] = cy;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint32_t p = m + 0xCu + i * kPoint;
                const float px = g.ldf(p), py = g.ldf(p + 4u), pz = g.ldf(p + 8u);
                const float along = add_s(add_s(mul_s(dx, px), mul_s(dy, py)), mul_s(dz, pz));
                if (lt_s(maxA, along))
                {
                    g.st32(sp + 0x54u, i);
                    maxA = along;
                    maxAlong = m;
                }
                if (lt_s(along, ctx->f[14]))
                {
                    g.st32(sp + 0x50u, m);
                    ctx->f[14] = along;
                    g.st32(sp + 0x58u, i);
                }
                ctx->f[0] = add_s(add_s(mul_s(cx, px), mul_s(cy, py)), mul_s(cz, pz));
                if (lt_s(maxC, ctx->f[0]))
                {
                    g.st32(sp + 0x5Cu, i);
                    maxC = ctx->f[0];
                    maxAcross = m;
                }
                if (lt_s(ctx->f[0], minC))
                {
                    g.st32(sp + 0x60u, i);
                    minC = ctx->f[0];
                    minAcross = m;
                }
            }
        }
        // The farthest along the axis first (its manifold gives the rest), then the others unless the same point.
        const uint32_t iAlong = g.ld32(sp + 0x54u);
        copyManifold(g, o, maxAlong);
        copy12(g, o, sp);
        copyBytes(g, o + 0xCu, maxAlong + 0xCu + iAlong * kPoint, kPoint);
        g.st32(o + 0xACu, 1);
        const float limit = mul_s(scale, g.ldf(gp - 0x7DE4u));
        const auto same = [&](uint32_t m, uint32_t i, uint32_t m2, uint32_t i2) { return m == m2 && i == i2; };
        const uint32_t iAcross = g.ld32(sp + 0x5Cu);
        if (!same(maxAcross, iAcross, maxAlong, iAlong))
        {
            const uint32_t bitsA = g.ld8(maxAcross + 0xCCu), bitsB = g.ld8(maxAcross + 0xCDu);
            const uint32_t p = maxAcross + 0xCu + iAcross * kPoint;
            float d = abs_s(sub_s(g.ldf(p), g.ldf(o + 0xCu)));
            d = add_s(d, abs_s(sub_s(g.ldf(p + 4u), g.ldf(o + 0x10u))));
            ctx->f[0] = g.ldf(o + 0x14u);
            d = add_s(d, abs_s(sub_s(g.ldf(p + 8u), ctx->f[0])));
            if (!lt_s(d, limit))
            {
                copyBytes(g, o + 0x34u, p, kPoint);
                g.st8(o + 0xCCu, static_cast<uint8_t>(g.ld8(o + 0xCCu) | (bitsA << 2)));
                g.st8(o + 0xCDu, static_cast<uint8_t>(g.ld8(o + 0xCDu) | (bitsB << 2)));
                g.st32(o + 0xACu, g.ld32(o + 0xACu) + 1u);
            }
        }
        const uint32_t minAlong = g.ld32(sp + 0x50u), iMin = g.ld32(sp + 0x58u);
        if (!same(minAlong, iMin, maxAlong, iAlong) && !same(minAlong, iMin, maxAcross, iAcross))
            addPoint(o, minAlong, minAlong + 0xCu + iMin * kPoint, limit);
        const uint32_t iMinC = g.ld32(sp + 0x60u);
        if (!same(minAcross, iMinC, maxAlong, iAlong) && !same(minAcross, iMinC, maxAcross, iAcross) &&
            !same(minAcross, iMinC, g.ld32(sp + 0x50u), g.ld32(sp + 0x58u)))
            addPoint(o, minAcross, minAcross + 0xCu + iMinC * kPoint, limit);
    }
    return finish(groups);
}
} // namespace fn_002c8cc0

// ===== 0x2CAA38 BodyTimeOfImpact (was 002caa38_BodyTimeOfImpact.cpp) =====
// 0x2CAA38 BodyTimeOfImpact(world, pair, timeA, timeB): finds when the two bodies of a contact pair first touch
// within the step (conservative advancement). pair +0 / +4 are the two bodies: body +0 its system, u16 +4 its
// index there (system +0x10 records of 0xC bytes, +4 the rigid body), +8 the object (+0x4C its skin, +0x5C its
// class: +0x24 the radius function, +0x40 flags), +0x10 its transform. A rigid body has +0 the solver (+0x10 the
// arrays: +0 matrices of 0x40 bytes, +8 velocities of 0x20 (linear, angular), +0x10 orientations), +4 its index
// and +8 its centre of mass. A body without a time (timeA / timeB 0) is fixed: its bounding sphere is from
// 0x2A9E80 and it does not move. The spheres (0x2B1820) give the gap; with no time to close it the answer is
// 0. Then up to 5 rounds: each moving body is stepped to the time (0x2BE220), its matrix built from its
// orientation (centre of mass 0x24BCD0, 0x24BE90 unless the class flag 2) and put back; 0x2C6388 finds the
// closest features (world +0x37C) and 0x2CCF40 their contact points, whose approach speeds give the next safe
// step (at most the radius bound). Returns 1 with the time stored (only where earlier than what is there), or 0
// when the bodies don't meet within the step.
// 0x3C0-byte frame: the stack arguments +0 / +8, 0x2B4830's input +0x10 / +0x20, the relative velocity +0x30,
// the point velocity difference +0x40, the spheres +0x50 / +0x60, the contact points +0x70, the two bodies' saved
// orientation / position / -centre / matrix parts (+0x170..+0x1D8, +0x1E0..+0x248), the point velocities +0x250 /
// +0x260 and offsets +0x270 / +0x280, the 0x2CCF40 outputs +0x290..+0x298, the arguments +0x29C..+0x2A4, +0x2A8
// the skin difference, +0x2AC the angular bound, +0x2B0 the relative speed, +0x2B4 the index then the round,
// +0x2B8 world + 0x37C, +0x2BC the points; ra +0x2C0, fp / s7..s0 +0x2D0..+0x350, f20..f31 +0x360..+0x3B8.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_002caa38 {
namespace
{
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
void copy16(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
    g.st64(to, lo);
    g.st64(to + 8u, hi);
}
}

PS2X_DECOMP(0x2CAA38, BodyTimeOfImpact, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), pair = arg(ctx, 1);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x3C0);
    const uint32_t sp = f.at(0);
    g.st32(sp + 0x29Cu, world);
    const int savedRegs[9] = {30, 16, 17, 18, 19, 20, 21, 22, 23};
    const uint32_t savedAt[9] = {0x2D0u, 0x350u, 0x340u, 0x330u, 0x320u, 0x310u, 0x300u, 0x2F0u, 0x2E0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x2C0u, reg64(ctx, 31));
    for (int i = 20; i <= 31; ++i)
        g.stf(sp + 0x360u + (i - 20) * 8u, ctx->f[i]);
    const uint64_t pairReg = reg64(ctx, 5);
    g.st32(sp + 0x2B8u, world + 0x37Cu);
    g.st32(sp + 0x2A0u, arg(ctx, 2));
    g.st32(sp + 0x2A4u, arg(ctx, 3));
    const auto restore = [&]() {
        for (int i = 0; i < 9; ++i)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
            std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
        }
        setReg64(ctx, 31, g.ld64(sp + 0x2C0u));
        for (int i = 20; i <= 31; ++i)
            ctx->f[i] = g.ldf(sp + 0x360u + (i - 20) * 8u);
        retVoid(ctx); // v0 set
    };
    const auto len2 = [&](uint32_t v) {
        return add_s(add_s(mul_s(g.ldf(v), g.ldf(v)), mul_s(g.ldf(v + 4u), g.ldf(v + 4u))), mul_s(g.ldf(v + 8u), g.ldf(v + 8u)));
    };
    const auto radiusFn = [&](uint32_t obj) { return g.ld32(g.ld32(obj + 0x5Cu) + 0x24u); };

    // The radius bound: both objects' radii plus twice their skins, times world +0x28.
    setReg(ctx, 4, g.ld32(g.ld32(pair) + 8u));
    call(rdram, ctx, runtime, radiusFn(reg(ctx, 4)));
    {
        const uint32_t objA = g.ld32(g.ld32(pair) + 8u), objB = g.ld32(g.ld32(pair + 4u) + 8u);
        setReg(ctx, 5, objA);
        setReg(ctx, 4, objB);
    }
    float bound = add_s(ctx->f[0], add_s(g.ldf(reg(ctx, 5) + 0x4Cu), g.ldf(reg(ctx, 5) + 0x4Cu)));
    call(rdram, ctx, runtime, radiusFn(reg(ctx, 4)));
    const float skinB2 = add_s(g.ldf(g.ld32(g.ld32(pair + 4u) + 8u) + 0x4Cu), g.ldf(g.ld32(g.ld32(pair + 4u) + 8u) + 0x4Cu));
    const float minStep = mul_s(g.ldf(world + 0x24u), g.ldf(world));
    bound = mul_s(add_s(bound, add_s(ctx->f[0], skinB2)), g.ldf(world + 0x28u));

    // Each body's rigid body and velocity record (none when fixed), its speed and its bounding sphere.
    uint32_t rbA = 0, velA = 0, rbB = 0, velB = 0;
    float speedA = 0.0f, speedB = 0.0f, limit = 0.0f;
    const auto movingBody = [&](uint32_t body, uint32_t sphereAt, uint32_t &rb, uint32_t &vel, float &speed) {
        g.st32(sp + 0x2B4u, g.ld16(body + 4u));
        const uint32_t system = g.ld32(body);
        rb = g.ld32(g.ld32(system + 0x10u) + g.ld32(sp + 0x2B4u) * 0xCu + 4u);
        vel = g.ld32(g.ld32(g.ld32(rb) + 0x10u) + 8u) + g.ld32(rb + 4u) * 0x20u;
        speed = sqrt_s(len2(vel + 0x10u));
        setReg(ctx, 4, system);
        setReg(ctx, 5, g.ld32(sp + 0x2B4u));
        setReg(ctx, 6, sp + sphereAt);
        call(rdram, ctx, runtime, 0x2B1820u);
    };
    const auto fixedBody = [&](uint32_t body, uint32_t sphereAt) {
        setReg(ctx, 6, sp + sphereAt);
        setReg(ctx, 5, g.ld32(body + 0x10u));
        setReg(ctx, 4, g.ld32(body + 8u));
        call(rdram, ctx, runtime, 0x2A9E80u);
    };
    if (g.ld32(sp + 0x2A0u) != 0)
        movingBody(g.ld32(pair), 0x50u, rbA, velA, speedA);
    else
    {
        fixedBody(g.ld32(pair), 0x50u);
        limit = g.ldf(g.ld32(sp + 0x2A4u));
    }
    if (g.ld32(sp + 0x2A4u) != 0)
    {
        movingBody(g.ld32(pair + 4u), 0x60u, rbB, velB, speedB);
        const uint32_t timeA = g.ld32(sp + 0x2A0u), timeB = g.ld32(sp + 0x2A4u);
        if (timeA == 0)
        {
            g.stf(sp + 0x30u, neg_s(g.ldf(velB)));
            g.stf(sp + 0x34u, neg_s(g.ldf(velB + 4u)));
            g.stf(sp + 0x38u, neg_s(g.ldf(velB + 8u)));
        }
        else
        {
            limit = min_s(g.ldf(timeA), g.ldf(timeB));
            g.stf(sp + 0x30u, sub_s(g.ldf(velA), g.ldf(velB)));
            g.stf(sp + 0x34u, sub_s(g.ldf(velA + 4u), g.ldf(velB + 4u)));
            g.stf(sp + 0x38u, sub_s(g.ldf(velA + 8u), g.ldf(velB + 8u)));
        }
    }
    else
    {
        fixedBody(g.ld32(pair + 4u), 0x60u);
        limit = g.ldf(g.ld32(sp + 0x2A0u));
        copy12(g, sp + 0x30u, velA);
    }

    // The gap between the spheres and when the relative velocity closes it.
    g.stf(sp + 0x20u, sub_s(g.ldf(sp + 0x50u), g.ldf(sp + 0x60u)));
    g.stf(sp + 0x24u, sub_s(g.ldf(sp + 0x54u), g.ldf(sp + 0x64u)));
    g.stf(sp + 0x28u, sub_s(g.ldf(sp + 0x58u), g.ldf(sp + 0x68u)));
    float reach = add_s(g.ldf(sp + 0x5Cu), g.ldf(sp + 0x6Cu));
    setReg(ctx, 4, sp + 0x10u);
    setReg(ctx, 5, sp + 0x20u);
    call(rdram, ctx, runtime, 0x2B4830u);
    const float dist = ctx->f[0];
    const float vx = g.ldf(sp + 0x30u), vy = g.ldf(sp + 0x34u), vz = g.ldf(sp + 0x38u);
    const float vv = add_s(add_s(mul_s(vx, vx), mul_s(vy, vy)), mul_s(vz, vz));
    ctx->f[15] = vv;
    g.stf(sp + 0x2B0u, sqrt_s(vv));
    reach = add_s(reach, add_s(bound, bound));
    float time = 0.0f;
    const auto fail = [&](float f0) {
        ctx->f[0] = f0;
        setReg(ctx, 2, 0);
        restore();
    };
    if (lt_s(reach, dist))
    {
        const float dx = g.ldf(sp + 0x20u), dy = g.ldf(sp + 0x24u), dz = g.ldf(sp + 0x28u);
        const float near = sub_s(dist, reach), far = add_s(dist, reach);
        const float dzv = mul_s(dz, vz);
        const float dv = add_s(add_s(mul_s(dx, vx), mul_s(dy, vy)), dzv);
        const float gg = mul_s(far, near);
        if (lt_s(g.ldf(gp - 0x7DDCu), dv))
            return fail(dzv);
        const float c = mul_s(vv, gg), dv2 = mul_s(dv, dv);
        if (lt_s(dv2, c))
            return fail(c);
        time = div_s(sub_s(neg_s(dv), sqrt_s(sub_s(dv2, c))), vv);
    }
    if (lt_s(time, minStep))
        time = minStep;
    ctx->f[15] = add_s(speedA, speedB);
    float maxStep;
    {
        const float tiny = fbits(0x00800000u);
        float f0 = tiny;
        if (lt_s(tiny, ctx->f[15]))
        {
            f0 = g.ldf(gp - 0x7DD8u);
            maxStep = div_s(f0, ctx->f[15]);
        }
        else
            maxStep = g.ldf(0x6B3B58u);
        if (le_s(limit, time))
            return fail(f0);
    }

    // Conservative advancement, up to 5 rounds.
    g.st32(sp + 0x2B4u, 0);
    g.st32(sp + 0x2BCu, sp + 0x70u);
    float skinSum;
    {
        const float angular = add_s(mul_s(g.ldf(sp + 0x5Cu), speedA), mul_s(g.ldf(sp + 0x6Cu), speedB));
        const uint32_t objB = g.ld32(g.ld32(pair + 4u) + 8u), objA = g.ld32(g.ld32(pair) + 8u);
        const float skinA = g.ldf(objA + 0x4Cu);
        g.stf(sp + 0x2ACu, angular);
        g.stf(sp + 0x2A8u, sub_s(g.ldf(objB + 0x4Cu), skinA));
        skinSum = add_s(g.ldf(objB + 0x4Cu), skinA);
    }
    // Steps a moving body to the time and sets its matrix from its orientation, then puts the orientation and
    // position back. at: the frame block for its saved state (orientation +0, position +0x10, -centre +0x20,
    // matrix parts +0x30..+0x68); sphereAt: where its stepped position goes.
    const auto stepBody = [&](uint32_t rb, uint32_t body, uint32_t at, uint32_t sphereAt) {
        const uint32_t solver = g.ld32(g.ld32(rb) + 0x10u), index = g.ld32(rb + 4u);
        setReg(ctx, 6, index << 4);
        const uint32_t quat = g.ld32(solver + 0x10u) + (index << 4);
        const uint32_t out = g.ld32(body + 0x10u);
        const uint32_t mat = g.ld32(solver) + (index << 6);
        copy16(g, sp + at, quat);
        copy12(g, sp + at + 0x10u, mat + 0x30u);
        ctx->f[12] = time;
        if (lt_s(0.0f, time))
        {
            setReg(ctx, 5, g.ld32(rb + 4u));
            setReg(ctx, 4, g.ld32(g.ld32(rb) + 0x10u));
            call(rdram, ctx, runtime, 0x2BE220u);
        }
        copy12(g, sp + sphereAt, mat + 0x30u);
        const float w = g.ldf(quat + 0xCu), x = g.ldf(quat), y = g.ldf(quat + 4u), z = g.ldf(quat + 8u);
        const float s = div_s(2.0f, add_s(mul_s(w, w), add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z))));
        const float x2 = mul_s(x, s), y2 = mul_s(g.ldf(quat + 4u), s), z2 = mul_s(g.ldf(quat + 8u), s);
        const uint32_t m = sp + at + 0x30u; // x2 y2 z2 _, wx wy wz _, xx yy zz _, yz xz xy
        g.stf(m, x2);
        g.stf(m + 4u, y2);
        g.stf(m + 8u, z2);
        g.stf(m + 0x10u, mul_s(x2, g.ldf(quat + 0xCu)));
        g.stf(m + 0x14u, mul_s(y2, g.ldf(quat + 0xCu)));
        g.stf(m + 0x18u, mul_s(z2, g.ldf(quat + 0xCu)));
        g.stf(m + 0x20u, mul_s(g.ldf(quat), x2));
        const float yy = mul_s(g.ldf(quat + 4u), y2);
        g.stf(m + 0x24u, yy);
        const float zz = mul_s(g.ldf(quat + 8u), z2);
        g.stf(m + 0x28u, zz);
        const float one = 1.0f;
        const float m00 = sub_s(one, add_s(yy, zz));
        g.stf(m + 0x30u, mul_s(g.ldf(quat + 4u), z2));
        g.stf(m + 0x34u, mul_s(g.ldf(quat + 8u), x2));
        g.stf(m + 0x38u, mul_s(g.ldf(quat), y2));
        const auto M = [&](uint32_t o) { return g.ldf(m + o); };
        g.stf(out, m00);
        g.stf(out + 4u, add_s(M(0x38u), M(0x18u)));
        g.stf(out + 8u, sub_s(M(0x34u), M(0x14u)));
        g.stf(out + 0x10u, sub_s(M(0x38u), M(0x18u)));
        g.stf(out + 0x14u, sub_s(one, add_s(M(0x28u), M(0x20u))));
        g.stf(out + 0x18u, add_s(M(0x30u), M(0x10u)));
        g.stf(out + 0x20u, add_s(M(0x34u), M(0x14u)));
        g.stf(out + 0x24u, sub_s(M(0x30u), M(0x10u)));
        ctx->f[0] = sub_s(one, add_s(M(0x20u), M(0x24u)));
        g.stf(out + 0x28u, ctx->f[0]);
        g.st32(out + 0x30u, 0);
        g.st32(out + 0x34u, 0);
        g.st32(out + 0x38u, 0);
        g.st32(out + 0xCu, 3);
        copy12(g, out + 0x30u, mat + 0x30u);
        const uint32_t centre = sp + at + 0x20u;
        g.stf(centre, neg_s(g.ldf(rb + 8u)));
        g.stf(centre + 4u, neg_s(g.ldf(rb + 0xCu)));
        ctx->f[0] = neg_s(g.ldf(rb + 0x10u));
        g.stf(centre + 8u, ctx->f[0]);
        setReg(ctx, 4, out);
        setReg(ctx, 5, centre);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x24BCD0u);
        const uint32_t obj = g.ld32(body + 8u);
        setReg(ctx, 5, obj);
        setReg(ctx, 4, out);
        if ((g.ld32(g.ld32(obj + 0x5Cu) + 0x40u) & 2u) == 0)
        {
            setReg(ctx, 6, 1);
            call(rdram, ctx, runtime, 0x24BE90u);
        }
        copy16(g, quat, sp + at);
        copy12(g, mat + 0x30u, sp + at + 0x10u);
    };

    bool hit = false;
    for (;;)
    {
        if (rbA != 0)
            stepBody(rbA, g.ld32(pair), 0x170u, 0x50u);
        if (rbB != 0)
            stepBody(rbB, g.ld32(pair + 4u), 0x1E0u, 0x60u);
        const uint32_t closest = g.ld32(sp + 0x2B8u);
        g.st32(closest + 0x30u, 0);
        g.st32(closest + 0x3Cu, 0);
        ctx->f[12] = mul_s(sub_s(limit, time), add_s(g.ldf(sp + 0x2ACu), g.ldf(sp + 0x2B0u)));
        setReg(ctx, 4, g.ld32(sp + 0x2B8u));
        setReg(ctx, 5, g.ld32(sp + 0x29Cu));
        setReg64(ctx, 6, pairReg);
        call(rdram, ctx, runtime, 0x2C6388u);
        if (reg(ctx, 2) == 0)
        {
            setReg(ctx, 2, 0);
            break;
        }
        // The contact points of the closest features (feature record c: +0 / +0x80 the two planes, +0x100 the
        // normal).
        const uint32_t c = g.ld32(g.ld32(sp + 0x2B8u) + 0x2Cu);
        setReg(ctx, 9, sp + 0x290u);
        setReg(ctx, 10, sp + 0x294u);
        setReg(ctx, 11, sp + 0x298u);
        ctx->f[12] = g.ldf(sp + 0x2A8u);
        setReg(ctx, 8, c + 0x100u);
        setReg(ctx, 5, g.ld16(c + 0x54u));
        setReg(ctx, 7, g.ld16(c + 0xD4u));
        g.st32(sp, c);
        g.st32(sp + 8u, g.ld32(sp + 0x2BCu));
        g.stf(sp + 0x290u, add_s(g.ldf(c + 0x110u), skinSum));
        setReg(ctx, 6, g.ld32(c + 0xD0u));
        setReg(ctx, 4, g.ld32(c + 0x50u));
        ctx->f[13] = g.ldf(c + 0x10Cu);
        call(rdram, ctx, runtime, 0x2CCF40u);
        const uint32_t points = reg(ctx, 2);
        float step = limit;
        const float floor = sub_s(g.ldf(sp + 0x290u), skinSum);
        if (points != 0)
        {
            const float ax = g.ldf(sp + 0x50u), ay = g.ldf(sp + 0x54u), az = g.ldf(sp + 0x58u);
            const float bx = g.ldf(sp + 0x60u), by = g.ldf(sp + 0x64u), bz = g.ldf(sp + 0x68u);
            // the velocity at the point p of a body at (ox, oy, oz) with velocity record v (0 when fixed)
            const auto pointVelocity = [&](uint32_t v, uint32_t p, float ox, float oy, float oz, uint32_t velAt, uint32_t offAt) {
                if (v == 0)
                {
                    g.st32(sp + velAt + 8u, 0);
                    g.st32(sp + velAt + 4u, 0);
                    g.st32(sp + velAt, 0);
                    return;
                }
                const float rx = sub_s(g.ldf(p), ox);
                g.stf(sp + offAt, rx);
                const float ry = sub_s(g.ldf(p + 4u), oy);
                g.stf(sp + offAt + 4u, ry);
                const float rz = sub_s(g.ldf(p + 8u), oz);
                g.stf(sp + offAt + 8u, rz);
                const float cx = sub_s(mul_s(g.ldf(v + 0x14u), rz), mul_s(g.ldf(v + 0x18u), ry));
                g.stf(sp + velAt, cx);
                const float cy = sub_s(mul_s(g.ldf(v + 0x18u), rx), mul_s(g.ldf(v + 0x10u), rz));
                g.stf(sp + velAt + 4u, cy);
                const float cz = sub_s(mul_s(g.ldf(v + 0x10u), ry), mul_s(g.ldf(v + 0x14u), rx));
                g.stf(sp + velAt + 8u, cz);
                g.stf(sp + velAt, add_s(cx, g.ldf(v)));
                g.stf(sp + velAt + 4u, add_s(cy, g.ldf(v + 4u)));
                g.stf(sp + velAt + 8u, add_s(cz, g.ldf(v + 8u)));
            };
            uint32_t p = sp + 0x70u;
            for (uint32_t i = 0; i < points; ++i, p += 0x10u)
            {
                pointVelocity(velA, p, ax, ay, az, 0x250u, 0x270u);
                pointVelocity(velB, p, bx, by, bz, 0x260u, 0x280u);
                const float dx = sub_s(g.ldf(sp + 0x250u), g.ldf(sp + 0x260u));
                const float dy = sub_s(g.ldf(sp + 0x254u), g.ldf(sp + 0x264u));
                const float dz = sub_s(g.ldf(sp + 0x258u), g.ldf(sp + 0x268u));
                g.stf(sp + 0x40u, dx);
                g.stf(sp + 0x44u, dy);
                g.stf(sp + 0x48u, dz);
                const float nx = g.ldf(c + 0x100u), ny = g.ldf(c + 0x104u), nz = g.ldf(c + 0x108u);
                ctx->f[13] = ny;
                ctx->f[14] = nz;
                const float approach = add_s(add_s(mul_s(dx, nx), mul_s(dy, ny)), mul_s(dz, nz));
                ctx->f[15] = approach;
                if (!lt_s(approach, 0.0f))
                    continue;
                // the gap at p between the two planes along the normal
                const float px = g.ldf(p), py = g.ldf(p + 4u), pz = g.ldf(p + 8u);
                const float bnx = mul_s(g.ldf(c + 0x80u), nx);
                ctx->f[12] = mul_s(g.ldf(c + 0x84u), ny);
                const float bp = add_s(add_s(mul_s(g.ldf(c + 0x80u), px), mul_s(g.ldf(c + 0x84u), py)), mul_s(g.ldf(c + 0x88u), pz));
                const float ap = add_s(add_s(mul_s(g.ldf(c), px), mul_s(g.ldf(c + 4u), py)), mul_s(g.ldf(c + 8u), pz));
                const float bn = add_s(add_s(bnx, ctx->f[12]), mul_s(g.ldf(c + 0x88u), nz));
                const float an = add_s(add_s(mul_s(g.ldf(c), nx), mul_s(g.ldf(c + 4u), ny)), mul_s(g.ldf(c + 8u), nz));
                const float gap = sub_s(sub_s(div_s(sub_s(bp, g.ldf(c + 0x8Cu)), bn), div_s(sub_s(ap, g.ldf(c + 0xCu)), an)), skinSum);
                g.stf(sp + 0x290u, lt_s(gap, floor) ? floor : gap);
                const float d = g.ldf(sp + 0x290u);
                if (le_s(d, bound))
                {
                    step = -1.0f;
                    break;
                }
                const float left = add_s(d, mul_s(bound, -2.0f));
                const float t = div_s(neg_s(left), approach);
                g.stf(sp + 0x290u, left);
                if (lt_s(t, step))
                    step = t;
            }
        }
        ctx->f[0] = 0.0f;
        if (le_s(step, 0.0f))
        {
            hit = true;
            break;
        }
        if (lt_s(maxStep, step))
            step = maxStep;
        time = add_s(time, step);
        if (lt_s(limit, time))
        {
            setReg(ctx, 2, 0);
            break;
        }
        g.st32(sp + 0x2B4u, g.ld32(sp + 0x2B4u) + 1u);
        if (g.ld32(sp + 0x2B4u) >= 5u)
        {
            hit = true;
            break;
        }
    }
    if (hit)
    {
        const uint32_t timeA = g.ld32(sp + 0x2A0u);
        if (timeA != 0)
        {
            ctx->f[0] = g.ldf(timeA);
            if (lt_s(time, ctx->f[0]))
                g.stf(timeA, time);
        }
        const uint32_t timeB = g.ld32(sp + 0x2A4u);
        if (timeB != 0)
        {
            ctx->f[0] = g.ldf(timeB);
            if (lt_s(time, ctx->f[0]))
                g.stf(timeB, time);
        }
        setReg(ctx, 2, 1);
    }
    restore();
}
} // namespace fn_002caa38

// ===== 0x2CB858 CollidePairList (was 002cb858_CollidePairList.cpp) =====
// 0x2CB858 CollidePairList(self, pairs, count, slots, records32, records4, go): runs the collision tests for the
// count pairs (0x14 bytes each: object +0 with its id +4, object +8 with its id +0xC, +0x10 passed on). Nothing
// when count or go is 0. First the state at self +0x37C gets the world's (*(self +0x70)) tolerance (*world +
// 0xC014) at +0x70 and the world's +0xC at +0x74, and LoadVu0CollisionData 0x2D4778(self, world) runs. Then for each
// pair while the state's +0x78 stays 0:
//   each object's slot (the halfword at slots + 2 * (object +0x20)) picks its records (slot * 32 into records32,
//     slot * 4 into records4; none for slot 0 or an id of 0xFFFF);
//   the boxes: 0x2AD2E0(world, object, box) or, for an id of 0xFFFF, 0x2A9CC0(object, 0, 0, box) (+0 / +0x20);
//   state +4, +0x1C, +0x10, +0x5C cleared; a = 0x2C5C88(state, pair, A's record32, box A, box B, pair +8) and, when
//     that gives something, b = 0x2C5C88(state, pair +8, B's record32, box B, box A, pair);
//   with both, n = 0x2C6138(state, a, b, pair +0x10, *world + 0xC018), and 0x2CAA38(self, state +0 entry k (8
//     bytes each), A's record4, B's record4) for k < n, whose results are summed.
// Returns the sum. (The game's loop over the n contacts is unrolled by four; a negative n would run on, as in
// the game.)
// 0x110-byte frame: box A +0, box B +0x20, pairs +0x40, count +0x44, slots +0x48, records32 +0x4C, records4
// +0x50, world +0x54, the world's +0xC018 +0x58, A's record4 +0x5C, B's record32 +0x60, ra +0x70, fp +0x80,
// s7..s0 +0x90..+0x100.
#include "ps2x_decomp.h"
namespace fn_002cb858 {
PS2X_DECOMP(0x2CB858, CollidePairList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = reg(ctx, 4);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x100, 0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x80u, saved[16]);
    g.st64(sp + 0x88u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x70u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    g.st32(sp + 0x44u, reg(ctx, 6));
    g.st32(sp + 0x40u, reg(ctx, 5));
    g.st32(sp + 0x48u, reg(ctx, 7));
    g.st32(sp + 0x4Cu, reg(ctx, 8));
    g.st32(sp + 0x50u, reg(ctx, 9));
    if (reg(ctx, 6) == 0 || reg(ctx, 10) == 0)
        return finish(0);
    const uint32_t state = self + 0x37Cu, boxA = sp, boxB = sp + 0x20u;
    const uint32_t world = g.ld32(g.ld32(self + 0x70u));
    g.st32(sp + 0x54u, world);
    g.st32(sp + 0x58u, g.ld32(g.ld32(world) + 0xC018u));
    g.st32(state + 0x70u, g.ld32(g.ld32(world) + 0xC014u));
    g.st32(state + 0x74u, g.ld32(world + 0xCu));
    setReg(ctx, 4, self);
    setReg(ctx, 5, world);
    fn(0x2D4778u);
    uint64_t total = 0;
    const auto pairAt = [&](uint32_t i) { return g.ld32(sp + 0x40u) + i * 0x14u; };
    // the slot of an object reference (object, id): 0 when there is none
    const auto slotOfRef = [&](uint32_t ref) -> uint32_t {
        if (g.ld16(ref + 4u) == 0xFFFFu)
            return 0;
        return g.ld16(g.ld32(sp + 0x48u) + g.ld16(g.ld32(ref) + 0x20u) * 2u);
    };
    const auto box = [&](uint32_t ref, uint32_t to) {
        if (g.ld16(ref + 4u) == 0xFFFFu)
        {
            setReg(ctx, 4, g.ld32(ref));
            setReg(ctx, 5, 0);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, to);
            fn(0x2A9CC0u);
        }
        else
        {
            setReg(ctx, 6, to);
            setReg(ctx, 5, g.ld32(ref));
            setReg(ctx, 4, g.ld32(sp + 0x54u));
            fn(0x2AD2E0u);
        }
    };
    for (uint32_t i = 0; i < g.ld32(sp + 0x44u) && g.ld32(state + 0x78u) == 0; ++i)
    {
        g.st32(sp + 0x5Cu, 0);
        uint32_t recordA = 0, recordB4 = 0;
        if (const uint32_t slot = slotOfRef(pairAt(i)); slot != 0)
        {
            g.st32(sp + 0x5Cu, g.ld32(sp + 0x50u) + slot * 4u);
            recordA = g.ld32(sp + 0x4Cu) + slot * 32u;
        }
        g.st32(sp + 0x60u, 0);
        if (const uint32_t slot = slotOfRef(pairAt(i) + 8u); slot != 0)
        {
            g.st32(sp + 0x60u, g.ld32(sp + 0x4Cu) + slot * 32u);
            recordB4 = g.ld32(sp + 0x50u) + slot * 4u;
        }
        box(pairAt(i), boxA);
        box(pairAt(i) + 8u, boxB);
        const uint32_t pair = pairAt(i);
        g.st32(state + 4u, 0);
        g.st32(state + 0x1Cu, 0);
        g.st32(state + 0x10u, 0);
        g.st32(state + 0x5Cu, 0);
        setReg(ctx, 4, state);
        setReg(ctx, 5, pair);
        setReg(ctx, 6, recordA);
        setReg(ctx, 7, boxA);
        setReg(ctx, 8, boxB);
        setReg(ctx, 9, pair + 8u);
        const uint64_t a = fn(0x2C5C88u);
        if (a == 0)
            continue;
        setReg(ctx, 5, pair + 8u);
        setReg(ctx, 6, g.ld32(sp + 0x60u));
        setReg(ctx, 7, boxB);
        setReg(ctx, 9, pair);
        setReg(ctx, 4, state);
        setReg(ctx, 8, boxA);
        const uint64_t b = fn(0x2C5C88u);
        if (b == 0)
            continue;
        setReg64(ctx, 6, b);
        setReg(ctx, 8, g.ld32(sp + 0x58u));
        setReg64(ctx, 5, a);
        setReg(ctx, 4, state);
        setReg(ctx, 7, g.ld32(pairAt(i) + 0x10u));
        const uint64_t n = fn(0x2C6138u);
        if (n == 0)
            continue;
        const auto contact = [&](uint64_t k) {
            setReg(ctx, 4, self);
            setReg(ctx, 6, g.ld32(sp + 0x5Cu));
            setReg(ctx, 7, recordB4);
            setReg(ctx, 5, g.ld32(state) + static_cast<uint32_t>(k) * 8u);
            total = sext(static_cast<uint32_t>(total) + static_cast<uint32_t>(fn(0x2CAA38u)));
        };
        uint64_t k = 0;
        if (static_cast<int64_t>(n) <= 0) // (the game starts in the middle of its unrolled loop)
            contact(k++);
        else
            for (uint64_t r = n & 3u; r != 0; --r)
                contact(k++);
        if (static_cast<int64_t>(n) > 0 && (n & 3u) == 0)
            for (int q = 0; q < 4; ++q)
                contact(k++);
        while (k < n)
            for (int q = 0; q < 4; ++q)
                contact(k++);
    }
    finish(total);
}
} // namespace fn_002cb858

// ===== 0x2CBC70 ClosestPointOnPolygon (was 002cbc70_ClosestPointOnPolygon.cpp) =====
// 0x2CBC70 ClosestPointOnPolygon(verts, count, normal, point, out, edgeOut): finds where point lands on the polygon
// (count vertices, stride 0x10, normal n). For each edge i (vertex i to the next, the last one wrapping to 0) with
// e = v[i+1] - v[i] and w = point - v[i], s = e . (n x w) is how far outside that edge the point is (s >= 0); the
// edge with the largest s^2 / |e|^2 (compared as s^2 * bestLen > bestS^2 * len, starting from -FLT_MAX (0x6B3B5C)
// and 1) is written to *edgeOut (count when there is none; *edgeOut = count first). With no such edge the point is
// dropped onto the plane through v[0]: out = point + n * ((v[0] - point) . n), and the result is 2. Otherwise
// out = the point on that edge nearest point (t = (e . w) / |e|^2: v[i] when t <= 0, v[i+1] when |e|^2 <= t, both
// giving 0; else 1). Each dot is (x0*y0 + x1*y1) + x2*y2; n, point and the vertices are read again for each out
// component, as the game does.
// 0x40-byte frame: e +0, the last loop's w +0x10, v[0] - point +0x20, w +0x30 (no calls, no ra).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002cbc70 {
PS2X_DECOMP(0x2CBC70, ClosestPointOnPolygon, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t verts = reg(ctx, 4), count = reg(ctx, 5), normal = reg(ctx, 6), point = reg(ctx, 7);
    const uint32_t out = reg(ctx, 8), edgeOut = reg(ctx, 9);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    const auto dot = [](float x0, float y0, float x1, float y1, float x2, float y2) {
        return add_s(add_s(mul_s(x0, y0), mul_s(x1, y1)), mul_s(x2, y2));
    };
    const auto next = [&](uint32_t i) { return static_cast<int32_t>(i - (count - 1u)) < 0 ? i + 1u : 0u; };
    const auto vtx = [&](uint32_t i, uint32_t c) { return g.ldf(verts + i * 0x10u + c * 4u); };

    float bestS2 = g.ldf(0x6B3B5Cu), bestLen = 1.0f;
    g.st32(edgeOut, count);
    if (count != 0)
    {
        const float px = g.ldf(point), py = g.ldf(point + 4u), pz = g.ldf(point + 8u);
        const float n1 = g.ldf(normal + 4u), n2 = g.ldf(normal + 8u), n0 = g.ldf(normal);
        float e[3] = {}, w[3] = {};
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t j = next(i);
            e[2] = sub_s(vtx(j, 2), vtx(i, 2));
            e[0] = sub_s(vtx(j, 0), vtx(i, 0));
            e[1] = sub_s(vtx(j, 1), vtx(i, 1));
            w[0] = sub_s(px, vtx(i, 0));
            w[1] = sub_s(py, vtx(i, 1));
            w[2] = sub_s(pz, vtx(i, 2));
            const float c0 = sub_s(mul_s(n1, w[2]), mul_s(n2, w[1]));
            const float c1 = sub_s(mul_s(n2, w[0]), mul_s(n0, w[2]));
            const float c2 = sub_s(mul_s(n0, w[1]), mul_s(n1, w[0]));
            const float s = add_s(add_s(mul_s(e[0], c0), mul_s(e[1], c1)), mul_s(e[2], c2));
            if (!le_s(0.0f, s))
                continue;
            const float s2 = mul_s(s, s);
            const float len = add_s(add_s(mul_s(e[0], e[0]), mul_s(e[1], e[1])), mul_s(e[2], e[2]));
            if (lt_s(mul_s(bestS2, len), mul_s(s2, bestLen)))
            {
                g.st32(edgeOut, i);
                bestS2 = s2;
                bestLen = len;
            }
        }
        g.stf(sp + 0x18u, w[2]);
        g.stf(sp + 0x14u, w[1]);
        g.stf(sp + 0x10u, w[0]);
        g.stf(sp + 8u, e[2]);
        g.stf(sp + 4u, e[1]);
        g.stf(sp, e[0]);
    }
    const uint32_t edge = g.ld32(edgeOut);
    if (edge == count)
    {
        const float dx = sub_s(g.ldf(verts), g.ldf(point)); // v[0] - point, read in the game's order
        const float dy = sub_s(g.ldf(verts + 4u), g.ldf(point + 4u));
        const float dz = sub_s(g.ldf(verts + 8u), g.ldf(point + 8u));
        g.stf(sp + 0x24u, dy);
        g.stf(sp + 0x28u, dz);
        g.stf(sp + 0x20u, dx);
        const auto d = [&]() {
            return dot(dx, g.ldf(normal), dy, g.ldf(normal + 4u), dz, g.ldf(normal + 8u));
        };
        float dd = d();
        g.stf(out, add_s(g.ldf(point), mul_s(g.ldf(normal), dd)));
        dd = d();
        g.stf(out + 4u, add_s(g.ldf(point + 4u), mul_s(g.ldf(normal + 4u), dd)));
        dd = d();
        const float z = mul_s(g.ldf(normal + 8u), dd);
        g.stf(out + 8u, add_s(g.ldf(point + 8u), z));
        ctx->f[0] = z;
        setReg(ctx, 2, 2);
        return retVoid(ctx);
    }
    const uint32_t j = next(edge);
    const uint32_t a = verts + edge * 0x10u;
    const float ex = sub_s(vtx(j, 0), g.ldf(a)), ey = sub_s(vtx(j, 1), g.ldf(a + 4u)), ez = sub_s(vtx(j, 2), g.ldf(a + 8u));
    g.stf(sp, ex);
    g.stf(sp + 4u, ey);
    g.stf(sp + 8u, ez);
    const float len = add_s(add_s(mul_s(ex, ex), mul_s(ey, ey)), mul_s(ez, ez));
    const float wx = sub_s(g.ldf(point), g.ldf(a)), wz = sub_s(g.ldf(point + 8u), g.ldf(a + 8u));
    const float wy = sub_s(g.ldf(point + 4u), g.ldf(a + 4u));
    g.stf(sp + 0x30u, wx);
    g.stf(sp + 0x38u, wz);
    g.stf(sp + 0x34u, wy);
    const float t = dot(ex, wx, ey, wy, ez, wz);
    float k;
    uint32_t result = 0;
    if (le_s(t, 0.0f))
        k = 0.0f;
    else if (le_s(len, t))
        k = 1.0f;
    else
    {
        k = div_s(t, len);
        result = 1;
    }
    const float mx = mul_s(g.ldf(sp), k), my = mul_s(g.ldf(sp + 4u), k), mz = mul_s(g.ldf(sp + 8u), k);
    g.stf(out, add_s(g.ldf(a), mx));
    const float y = add_s(g.ldf(a + 4u), my);
    g.stf(out + 4u, y);
    g.stf(out + 8u, add_s(g.ldf(a + 8u), mz));
    ctx->f[0] = y;
    setReg(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002cbc70

// ===== 0x2CBFC0 ClosestSegmentParams (was 002cbfc0_ClosestSegmentParams.cpp) =====
// 0x2CBFC0 ClosestSegmentParams(p1, d1, p2, d2, sOut, tOut, spanOut; f12 sMin, f13 sMax, f14 tMin, f15 tMax): the
// parameters s and t of the nearest points p1 + s*d1 and p2 + t*d2 of two lines, each kept in its range. With
// a = d1.d1, e = d2.d2, b = d1.d2, c = d1.r, f = d2.r (r = p2 - p1; each dot (x0*y0 + x1*y1) + x2*y2):
//   a = 0: s = sMin, and t = -f / e clamped (tMin when e is also 0);
//   e = 0: t = tMin, s = c / a clamped;
//   a*e - b^2 <= a*e * eps (gp-0x7DD4, the lines parallel): the range of s the t range covers
//     (c/a + b/a * t for both ends) is clipped to [sMin, sMax]; when it misses, s and t are the touching ends,
//     otherwise s = its low end, *spanOut = its length and t = (s*b - f) / e;
//   else s = (c*e - f*b) / den and t = (c*b - f*a) / den, but a clamped s gives t = (s*b - f) / e, and a clamped t
//     gives s = (t*b + c) / a again, both clamped.
// *spanOut is 0 except in the parallel overlap. Returns 1 for the general case, else 0. Clamping compares the
// numerators with the range ends times the divisor, as the game does; f0 is left as the game leaves it.
// 0x20-byte frame: r +0, f20 +0x10, f21 +0x18 (no calls, no ra).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002cbfc0 {
PS2X_DECOMP(0x2CBFC0, ClosestSegmentParams, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p1 = reg(ctx, 4), d1 = reg(ctx, 5), p2 = reg(ctx, 6), d2 = reg(ctx, 7);
    const uint32_t sOut = reg(ctx, 8), tOut = reg(ctx, 9), spanOut = reg(ctx, 10);
    const float sMin = ctx->f[12], sMax = ctx->f[13], tMin = ctx->f[14], tMax = ctx->f[15];
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.stf(sp + 0x18u, ctx->f[21]);
    g.stf(sp + 0x10u, ctx->f[20]);
    const auto dot = [](float x0, float y0, float x1, float y1, float x2, float y2) {
        return add_s(add_s(mul_s(x0, y0), mul_s(x1, y1)), mul_s(x2, y2));
    };
    const float d1x = g.ldf(d1), d1y = g.ldf(d1 + 4u), d1z = g.ldf(d1 + 8u);
    const float d2x = g.ldf(d2), d2y = g.ldf(d2 + 4u), d2z = g.ldf(d2 + 8u);
    const float a = dot(d1x, d1x, d1y, d1y, d1z, d1z), e = dot(d2x, d2x, d2y, d2y, d2z, d2z);
    const float rz = sub_s(g.ldf(p2 + 8u), g.ldf(p1 + 8u));
    const float rx = sub_s(g.ldf(p2), g.ldf(p1));
    float f0 = g.ldf(p1 + 4u);
    const float ry = sub_s(g.ldf(p2 + 4u), f0);
    g.stf(sp + 8u, rz);
    g.stf(sp, rx);
    g.stf(sp + 4u, ry);
    uint32_t result = 0;
    // clamps num / den into [lo, hi] (compared as num against lo*den and hi*den); the game's f0 follows
    const auto clampDiv = [&](uint32_t to, float num, float den, float lo, float hi) {
        if (le_s(num, mul_s(lo, den)))
            g.stf(to, lo);
        else if (f0 = mul_s(hi, den), le_s(f0, num))
            g.stf(to, hi);
        else
            g.stf(to, f0 = div_s(num, den));
    };
    // general-case clamp with strict compares: true when num / den was clamped
    const auto clampStrict = [&](uint32_t to, float num, float den, float lo, float hi) {
        if (lt_s(num, mul_s(lo, den)))
        {
            g.stf(to, lo);
            return true;
        }
        f0 = mul_s(hi, den);
        if (lt_s(f0, num))
        {
            g.stf(to, hi);
            return true;
        }
        return false;
    };

    if (eq_s(a, 0.0f))
    {
        g.stf(sOut, sMin);
        g.st32(spanOut, 0);
        if (eq_s(e, 0.0f))
            g.stf(tOut, tMin);
        else
        {
            f0 = dot(g.ldf(d2), rx, g.ldf(d2 + 4u), ry, g.ldf(d2 + 8u), rz);
            clampDiv(tOut, neg_s(f0), e, tMin, tMax);
        }
    }
    else if (eq_s(e, 0.0f))
    {
        g.stf(tOut, tMin);
        g.st32(spanOut, 0);
        const float c = dot(g.ldf(d1), rx, g.ldf(d1 + 4u), ry, f0 = g.ldf(d1 + 8u), rz);
        f0 = mul_s(f0, rz);
        clampDiv(sOut, c, a, sMin, sMax);
    }
    else
    {
        const float eps = g.ldf(reg(ctx, 28) - 0x7DD4u);
        const float b = dot(d1x, d2x, d1y, d2y, d1z, d2z);
        const float ae = mul_s(a, e);
        const float den = sub_s(ae, mul_s(b, b));
        const float ff = dot(d2x, rx, d2y, ry, d2z, rz);
        f0 = mul_s(d2z, rz);
        const float c = dot(d1x, rx, d1y, ry, d1z, rz);
        // s again from a clamped t: (t*b + c) / a, clamped
        const auto sFromT = [&]() {
            f0 = mul_s(g.ldf(tOut), b);
            const float num = add_s(f0, c);
            if (!clampStrict(sOut, num, a, sMin, sMax))
                g.stf(sOut, f0 = div_s(num, a));
        };
        if (lt_s(mul_s(ae, eps), den))
        {
            result = 1;
            f0 = mul_s(c, e);
            const float sNum = sub_s(f0, mul_s(ff, b));
            if (clampStrict(sOut, sNum, den, sMin, sMax))
            {
                f0 = mul_s(g.ldf(sOut), b);
                const float tNum = sub_s(f0, ff);
                if (clampStrict(tOut, tNum, e, tMin, tMax))
                    sFromT();
                else
                    g.stf(tOut, f0 = div_s(tNum, e));
            }
            else
            {
                f0 = mul_s(ff, a);
                const float tNum = sub_s(mul_s(c, b), f0);
                if (clampStrict(tOut, tNum, den, tMin, tMax))
                    sFromT();
                else
                {
                    const float k = div_s(1.0f, den);
                    g.stf(sOut, mul_s(sNum, k));
                    g.stf(tOut, f0 = mul_s(tNum, k));
                }
            }
            g.st32(spanOut, 0);
        }
        else
        {
            const float inv = div_s(1.0f, ae);
            const float k = mul_s(e, inv);
            const float base = mul_s(c, k), slope = mul_s(b, k);
            const bool up = lt_s(0.0f, slope);
            // (as the game names them: "low" is compared with sMin, "high" with sMax, whichever way s runs)
            const float lowT = up ? tMax : tMin, highT = up ? tMin : tMax;
            const float sLow = add_s(base, mul_s(lowT, slope));
            f0 = add_s(base, mul_s(highT, slope));
            if (le_s(sLow, sMin))
            {
                g.stf(sOut, sMin);
                g.st32(spanOut, 0);
                g.stf(tOut, lowT);
            }
            else if (le_s(sMax, f0))
            {
                g.stf(sOut, sMax);
                g.st32(spanOut, 0);
                g.stf(tOut, highT);
            }
            else
            {
                f0 = max_s(f0, sMin);
                const float span = sub_s(min_s(sLow, sMax), f0);
                g.stf(sOut, f0);
                const float scale = mul_s(a, inv);
                g.stf(spanOut, span);
                f0 = mul_s(sub_s(mul_s(g.ldf(sOut), b), ff), scale);
                g.stf(tOut, f0);
            }
        }
    }
    ctx->f[0] = f0;
    ctx->f[20] = g.ldf(sp + 0x10u);
    ctx->f[21] = g.ldf(sp + 0x18u);
    setReg(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002cbfc0
