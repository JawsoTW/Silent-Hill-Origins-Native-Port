// Hand-written game functions 0x1FCC98 to 0x200890 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1FCC98 RegisterDottedName
//   0x1FCE48 CreateRegistered
//   0x1FD040 FindOrCreateEntry
//   0x1FD0E0 PurgeRegistry_1FD0E0
//   0x1FD730 DestroyNamedSet_1FD730
//   0x1FD888 TreeLowerBound_31287C
//   0x1FD930 RbTreeInsert_1FD930
//   0x1FDCC0 TreeInsertUnique_1FDCC0
//   0x1FDE68 SetVtable6A34E0AndCall1FC470
//   0x1FDE98 CreateFromDef_1FDE98
//   0x1FDFC0 CreateFromEntry
//   0x1FE088 LoadEntryContents
//   0x1FE118 Chain1FD040_1FE170
//   0x1FE140 IncRefAndChain
//   0x1FE170 DecRefAndChain
//   0x1FE1A8 NewNodeAndInsert
//   0x1FE238 FreeTreeTo338298
//   0x1FE2A8 FindFree_1FC700
//   0x1FE338 FindInChunks
//   0x1FE428 FindNamedChunk_1FE428
//   0x1FE548 Set701A68IfFFFF
//   0x1FE580 Call1FE5A0Plus8
//   0x1FE5A0 SetMatrixAndUpdate
//   0x1FE670 StaticInit_1FE548
//   0x1FE690 RefSetString_1FE690
//   0x1FEB08 ClearRef_1FEB08
//   0x1FEC30 ReleaseRef
//   0x1FECD8 AddHook_1FECD8
//   0x1FEE80 StaticInit_701A70
//   0x1FEF98 ClearRef
//   0x1FEFB0 DeletingDtor_1FEFB0
//   0x1FEFE0 SetWord
//   0x1FEFF8 RegisterDeleteMessages
//   0x1FF098 QueueEntry702898
//   0x1FF0E8 ReleaseAllEntries_702898
//   0x1FF188 Dtor_6A35D0
//   0x1FF260 Call1FECD8IfNot701A70
//   0x1FF298 DestroyRefList_1FF298
//   0x1FF308 Init1FECD8_701A80
//   0x1FF338 ListHasItem
//   0x1FF380 Call1FEB08Then1FE690
//   0x1FF3D0 AssignRef1FECD8
//   0x1FF460 NotifyAndRelease
//   0x1FF508 FreeUnflaggedNodes
//   0x1FF580 CreatePool14_5C0134
//   0x1FF5C0 Alloc_5C0134
//   0x1FF620 Free_5C0134
//   0x1FF660 CreatePool38_5C0140
//   0x1FF6A0 AllocTracked
//   0x1FF700 FreeTracked
//   0x1FF740 ClearFieldAtOffset_5C0144
//   0x1FF758 CopyFieldAtOffset_5C0144
//   0x1FF778 RegisterPlugin7FF
//   0x1FF7C0 SetFieldAtOffset_5C0144
//   0x1FF7E0 StaticInit_1FF7E0
//   0x1FF800 StaticDestroy_1FEE80
//   0x1FF820 BroadcastMessageFromStream
//   0x1FF8D8 Call200148_712
//   0x1FF908 ResetPool_702C98
//   0x1FF980 ReadMapChunks_1FF980
//   0x1FFAA0 RegisterReader7FF
//   0x1FFB50 MapFind
//   0x1FFBB8 RbTreeInsertUint_1FFBB8
//   0x1FFF48 InsertUnique_1FFF48
//   0x2000B0 InitMapHeader
//   0x200148 MapInsert_702C98
//   0x2001E8 ReadIntoTempBuffer
//   0x200258 FreeTreeTo338298b
//   0x2002C8 UpdateAll_702CC0
//   0x200368 FindHandler_702CC0
//   0x200430 DestroyItemSet_200430
//   0x200680 FindItemByNameAndValue
//   0x200748 CloneModelFromChunk_200748
//   0x200888 DoNothing_200888
//   0x200890 DoNothing_200890

// ===== 0x1FCC98 RegisterDottedName (was 001fcc98_RegisterDottedName.cpp) =====
// 0x1FCC98 RegisterDottedName(name): adds name to the name registry (the map that 0x1FCBC8 gives: find 0x1FD888,
// insert 0x1FDCC0; a found node's value at +0x14, end = the map's +0). A copy of the name is made (new[] tagged
// 0x202490(strlen + 1, 2), copied by the hook *0x731094); the part before the first '.' is looked up, and a new
// 0x60-byte entry (new 0x202160) gets at +0 the word the found entry starts with (address 0 is read when nothing
// is found), +4/+8/+0xC/+0x50 zero. The (copy, entry) pair is inserted, the copy looked up again and the found
// entry's +8 set to the copy (address 8 when not found). Returns that entry (0 when not found).
// (The game also has a strdup of the prefix after the copy loop, behind a test of the stack pointer: never run.)
#include "ps2x_decomp.h"
namespace fn_001fcc98 {
PS2X_DECOMP(0x1FCC98, RegisterDottedName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x470);
    const uint32_t name = arg(ctx, 0);
    const uint32_t prefix = frame.at(0), found = frame.at(0x200), pair = frame.at(0x210);
    const uint32_t prefixKey = frame.at(0x400), copyKey = frame.at(0x404);
    const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {call(rdram, ctx, runtime, 0x312AE0u, {name}) + 1u, 2u});
    call(rdram, ctx, runtime, g.ld32(0x731094u), {copy, name}); // strcpy
    uint32_t in = name, out = prefix;
    while (g.ld8(in) != 0 && g.ld8(in) != '.')
        g.st8(out++, g.ld8(in++));
    g.st8(out, 0);
    g.st32(prefixKey, prefix);
    auto value = [&](uint32_t map) { // the value of the found node, or 0 at the end
        const uint32_t end = g.ld32(map), node = g.ld32(found);
        g.st32(pair, end);
        return end == node ? 0u : g.ld32(node + 0x14u);
    };
    call(rdram, ctx, runtime, 0x1FD888u, {found, call(rdram, ctx, runtime, 0x1FCBC8u, {}), prefixKey});
    const uint32_t parentWord = g.ld32(value(call(rdram, ctx, runtime, 0x1FCBC8u, {})));
    const uint32_t entry = call(rdram, ctx, runtime, 0x202160u, {0x60u});
    g.st32(entry, parentWord);
    g.st32(entry + 4u, 0);
    g.st32(entry + 8u, 0);
    g.st32(entry + 0x50u, 0);
    g.st32(entry + 0xCu, 0);
    const uint32_t map = call(rdram, ctx, runtime, 0x1FCBC8u, {});
    g.st32(pair + 4u, entry);
    g.st32(pair + 0x10u, copy);
    g.st32(pair + 0x14u, entry);
    g.st32(pair, copy);
    call(rdram, ctx, runtime, 0x1FDCC0u, {found, map, pair}); // insert (copy, entry)
    g.st32(copyKey, copy);
    call(rdram, ctx, runtime, 0x1FD888u, {found, call(rdram, ctx, runtime, 0x1FCBC8u, {}), copyKey});
    const uint32_t added = value(call(rdram, ctx, runtime, 0x1FCBC8u, {}));
    g.st32(added + 8u, copy);
    ret(ctx, added);
}
} // namespace fn_001fcc98

// ===== 0x1FCE48 CreateRegistered (was 001fce48_CreateRegistered.cpp) =====
// 0x1FCE48 CreateRegistered(name, arg): makes an object of the registered kind name (the registry of
// RegisterDottedName 0x1FCC98). When the current entry *0x5C0110 has a name (+8) whose part before the first '.'
// equals name (0x31287C == 0), its full name is used instead. Not registered: 0. A kind without a maker (its +0)
// gets, when 0x206058() says so, a plain 0x34-byte object (new tagged 0x2023C0(0x34, 2): zeroed, the second
// vtable 0x68F7A8 at +0x1C, vtable 0x6A34E0 at +0x30); otherwise the kind is written to address 0 and 0 is
// returned. With a maker: obj = maker(arg) (0 also writes the kind to address 0), then the vtable's +0x34 method
// (this adjusted by its +0x30 short, 0) and +0x1C method (adjust +0x18, arg), 0x1FE140(kind). The object's +0
// is the kind. Returns the object.
#include "ps2x_decomp.h"
namespace fn_001fce48 {
PS2X_DECOMP(0x1FCE48, CreateRegistered, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x460);
    uint32_t name = arg(ctx, 0);
    const uint32_t a1 = arg(ctx, 1);
    const uint32_t found = frame.at(0), prefix = frame.at(0), key = frame.at(0x400);
    constexpr uint32_t kCurrent = 0x5C0110u;
    if (const uint32_t current = g.ld32(kCurrent))
        if (const uint32_t full = g.ld32(current + 8u))
        {
            setReg(ctx, 7, prefix); // a3, left for the fakes below
            uint32_t in = full, out = prefix;
            while (g.ld8(in) != 0 && g.ld8(in) != '.')
                g.st8(out++, g.ld8(in++));
            g.st8(out, 0);
            if (call(rdram, ctx, runtime, 0x31287Cu, {name, prefix}) == 0)
                name = g.ld32(g.ld32(kCurrent) + 8u);
        }
    g.st32(key, name);
    call(rdram, ctx, runtime, 0x1FD888u, {found, call(rdram, ctx, runtime, 0x1FCBC8u, {}), key}); // find
    const uint32_t map = call(rdram, ctx, runtime, 0x1FCBC8u, {});
    const uint32_t end = g.ld32(map), node = g.ld32(found);
    setReg(ctx, 4, node); // a0, left for 0x206058
    g.st32(frame.at(0x10), end);
    const uint32_t kind = end == node ? 0u : g.ld32(node + 0x14u);
    if (kind == 0)
        return ret(ctx, 0);
    uint32_t obj = 0;
    if (call(rdram, ctx, runtime, 0x206058u, {}) != 0)
    {
        obj = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
        g.st32(obj, 0);
        g.st32(obj + 0x30u, 0x6A32D0u);
        g.st32(obj + 4u, 0);
        g.st32(obj + 8u, 0);
        g.st32(obj + 0xCu, 0);
        g.st32(obj + 0x1Cu, 0x68F7A8u);
        g.st32(obj + 0x10u, 0);
        g.st32(obj + 0x18u, 0);
        g.st32(obj + 0x14u, 0);
        g.st32(obj + 0x20u, 0);
        g.st32(obj + 0x2Cu, 0);
        g.st32(obj + 0x24u, 0);
        g.st32(obj + 0x28u, 0);
        g.st32(obj + 0x30u, 0x6A34E0u);
    }
    else
    {
        const uint32_t maker = g.ld32(kind);
        if (maker == 0)
        {
            g.st32(0, kind);
            return ret(ctx, 0);
        }
        obj = call(rdram, ctx, runtime, maker, {a1});
        if (obj != 0)
        {
            uint32_t vt = g.ld32(obj + 0x30u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x34u),
                 {obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x30u))), 0u});
            vt = g.ld32(obj + 0x30u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
                 {obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))), a1});
            call(rdram, ctx, runtime, 0x1FE140u, {kind});
        }
    }
    g.st32(obj, kind);
    ret(ctx, obj);
}
} // namespace fn_001fce48

// ===== 0x1FD040 FindOrCreateEntry (was 001fd040_FindOrCreateEntry.cpp) =====
// 0x1FD040 FindOrCreateEntry(key): looks key up in the map returned by 0x1FCBC8 with 0x1FD888(&it, map, &key) (find);
// an iterator equal to the map's header (the end) means not found. When not found or its value (+0x14) is 0,
// 0x1FCC98(key) creates the entry and the lookup is repeated. Returns the value (0 when still not found).
#include "ps2x_decomp.h"
namespace fn_001fd040 {
PS2X_DECOMP(0x1FD040, FindOrCreateEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t key = arg(ctx, 0);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    const uint32_t it = frame.at(0x0), end = frame.at(0x10);
    auto lookup = [&](uint32_t keyCopy) -> uint32_t
    {
        const uint32_t map = call(rdram, ctx, runtime, 0x1FCBC8u, {});
        call(rdram, ctx, runtime, 0x1FD888u, {it, map, keyCopy});
        const uint32_t header = g.ld32(call(rdram, ctx, runtime, 0x1FCBC8u, {}));
        g.st32(end, header);
        const uint32_t node = g.ld32(it);
        return node == header ? 0u : g.ld32(node + 0x14u);
    };
    g.st32(frame.at(0x20), key);
    uint32_t value = lookup(frame.at(0x20));
    if (value == 0)
    {
        call(rdram, ctx, runtime, 0x1FCC98u, {key});
        g.st32(frame.at(0x24), key);
        value = lookup(frame.at(0x24));
    }
    ret(ctx, value);
}
} // namespace fn_001fd040

// ===== 0x1FD0E0 PurgeRegistry_1FD0E0 (was 001fd0e0_PurgeRegistry_1FD0E0.cpp) =====
// 0x1FD0E0 PurgeRegistry(all): walks the map that GetStatic_701A58 (0x1FCBC8) returns (an SGI STL red-black tree:
// node {colour (0 red, 1 black), parent, left, right, key +0x10, entry +0x14}; the static holds the header and the
// node count) and, for every entry unused (+0x50 == 0) or all of them when all != 0: clears +0xC and, when it owns
// a buffer (+8), deletes the buffer and the entry (OperatorDelete 0x2022E0) and erases the node, with
// _Rb_tree_rebalance_for_erase inline (rotations included) and the node going back on the free list at 0x338298.
// The registers that code leaves reach the next call, so they are mirrored as the game has them (a0-t3).
#include "ps2x_decomp.h"
namespace fn_001fd0e0 {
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
} // namespace fn_001fd0e0

// ===== 0x1FD730 DestroyNamedSet_1FD730 (was 001fd730_DestroyNamedSet_1FD730.cpp) =====
// 0x1FD730 DestroyNamedSet(obj, flags): frees every value (+0x14) in the static tree set (GetStatic_701A58: {+0
// header, +4 count}, nodes {+4 parent, +8 left, +0xC right}), walking it in order with the iterator kept on the
// stack, then empties the tree (FreeTreeTo338298_1FE238(set, root) when it has nodes; header left / right back to
// itself, root 0, count 0). With flags bit 0 the object itself is freed too (a deleting destructor). Returns what
// the game leaves in v0 (flags & 1, or the delete's answer).
#include "ps2x_decomp.h"
namespace fn_001fd730 {
PS2X_DECOMP(0x1FD730, DestroyNamedSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t it = frame.at(0), end = frame.at(0x10), old = frame.at(0x20);

    g.st32(it, g.ld32(g.ld32(call(rdram, ctx, runtime, 0x1FCBC8u, {})) + 8u)); // begin = header->left
    for (;;)
    {
        const uint32_t header = g.ld32(call(rdram, ctx, runtime, 0x1FCBC8u, {}));
        g.st32(end, header);
        uint32_t node = g.ld32(it);
        if (node == header)
            break;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node + 0x14u)}); // OperatorDelete

        // ++it
        node = g.ld32(it);
        g.st32(old, node);
        const uint32_t right = g.ld32(node + 0xCu);
        if (right != 0)
        {
            g.st32(it, right);
            while (g.ld32(g.ld32(it) + 8u) != 0)
                g.st32(it, g.ld32(g.ld32(it) + 8u));
        }
        else
        {
            uint32_t parent = g.ld32(node + 4u);
            while (g.ld32(it) == g.ld32(parent + 0xCu))
            {
                g.st32(it, parent);
                parent = g.ld32(parent + 4u);
            }
            if (g.ld32(g.ld32(it) + 0xCu) != parent)
                g.st32(it, parent);
        }
        g.st32(end, g.ld32(old));
    }

    const uint32_t set = call(rdram, ctx, runtime, 0x1FCBC8u, {});
    if (g.ld32(set + 4u) != 0)
    {
        call(rdram, ctx, runtime, 0x1FE238u, {set, g.ld32(g.ld32(set) + 4u)}); // FreeTreeTo338298_1FE238
        const uint32_t header = g.ld32(set);
        g.st32(header + 8u, header);
        g.st32(g.ld32(set) + 4u, 0u);
        g.st32(g.ld32(set) + 0xCu, g.ld32(set));
        g.st32(set + 4u, 0u);
    }
    uint32_t result = flags & 1u;
    if (result != 0)
        result = call(rdram, ctx, runtime, 0x2022E0u, {obj}); // OperatorDelete
    ret(ctx, result);
}
} // namespace fn_001fd730

// ===== 0x1FD888 TreeLowerBound_31287C (was 001fd888_TreeLowerBound_31287C.cpp) =====
// 0x1FD888 TreeLowerBound_31287C(out, tree, key): walks the search tree (header = *tree, root = header+4; left
// +0xC, right +8, name +0x10) with strcmp(node name, *key): < 0 goes left, else the node is kept and the walk goes
// right. *out = the kept node, or *tree when none was kept or strcmp(*key, its name) < 0. Returns out.
// (0x80-byte frame: kept node at +0, header at +0x10, return address +0x20, s4..s0 at +0x30..+0x70.)
#include "ps2x_decomp.h"
namespace fn_001fd888 {
PS2X_DECOMP(0x1FD888, TreeLowerBound_31287C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t out = reg64(ctx, 4);
    const uint32_t tree = arg(ctx, 1), key = arg(ctx, 2);
    Frame f(ctx, 0x80);
    const int saved[5] = {20, 19, 18, 17, 16};
    for (int k = 0; k < 5; ++k)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved[k]], 16);
        g.st64(f.at(0x30u + 0x10u * k), q[0]);
        g.st64(f.at(0x38u + 0x10u * k), q[1]);
    }
    g.st64(f.at(0x20), reg64(ctx, 31));
    uint32_t kept = g.ld32(tree);
    uint32_t n = g.ld32(kept + 4u);
    while (n != 0)
    {
        setReg(ctx, 4, g.ld32(n + 0x10u));
        setReg(ctx, 5, g.ld32(key));
        call(rdram, ctx, runtime, 0x31287Cu);
        if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
            n = g.ld32(n + 0xCu);
        else
        {
            kept = n;
            n = g.ld32(kept + 8u);
        }
    }
    const uint32_t head = g.ld32(tree);
    g.st32(f.at(0), kept);
    g.st32(f.at(0x10), head);
    uint32_t r = head;
    if (kept != head)
    {
        setReg(ctx, 4, g.ld32(key));
        setReg(ctx, 5, g.ld32(kept + 0x10u));
        call(rdram, ctx, runtime, 0x31287Cu);
        r = static_cast<int64_t>(reg64(ctx, 2)) >= 0 ? g.ld32(f.at(0)) : g.ld32(tree);
    }
    g.st32(static_cast<uint32_t>(out), r);
    setReg(ctx, 2, r);
    setReg64(ctx, 2, out);
    retVoid(ctx);
}
} // namespace fn_001fd888

// ===== 0x1FD930 RbTreeInsert_1FD930 (was 001fd930_RbTreeInsert_1FD930.cpp) =====
// 0x1FD930 RbTreeInsert(result, tree, x, y, value): std::_Rb_tree<const char *, ...>::_M_insert for a map keyed
// by C strings (compared with strcmp 0x31287C). The new node (24 bytes: colour, parent, left, right, the 8-byte
// value) comes from the node allocator's free list at 0x338290 + 8, else 0x1DA4D8. It goes left of y when y is the
// header, x is set or the key sorts before y's, else right, keeping the header's leftmost / rightmost up to date;
// then the red-black rebalance (_Rb_tree_rebalance, with both rotations) runs inline. The node count goes up and
// the result iterator points at the new node. Returns result.
#include "ps2x_decomp.h"
namespace fn_001fd930 {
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
} // namespace fn_001fd930

// ===== 0x1FDCC0 TreeInsertUnique_1FDCC0 (was 001fdcc0_TreeInsertUnique_1FDCC0.cpp) =====
// 0x1FDCC0 TreeInsertUnique(result, tree, value): an old SGI STL _Rb_tree::insert_unique for a map keyed by a
// string (strcmp of value +0 against node key +0x10; nodes: colour +0, parent +4, left +8, right +0xC; the header
// at tree +0). Walks down to the insert point, steps the iterator back once (inline decrement) when the key went
// left, and either inserts (0x1FD930(out, tree, x, y, value)) or finds the equal key. result = {iterator, inserted}.
#include "ps2x_decomp.h"
namespace fn_001fdcc0 {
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
} // namespace fn_001fdcc0

// ===== 0x1FDE68 SetVtable6A34E0AndCall1FC470 (was 001fde68_SetVtable6A34E0AndCall1FC470.cpp) =====
// 0x1FDE68 SetVtable6A34E0AndCall1FC470(obj): sets the vtable at +0x30 to 0x6A34E0 and tail-calls 0x1FC470(obj)
// (a base-class constructor/destructor step). The game's code starts 8 bytes after the bounds in funcs2.json.
#include "ps2x_decomp.h"
namespace fn_001fde68 {
PS2X_DECOMP(0x1FDE68, SetVtable6A34E0AndCall1FC470, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    setReg(ctx, 3, arg(ctx, 0));
    g.st32(arg(ctx, 0) + 0x30u, 0x6A34E0u);
    call(rdram, ctx, runtime, 0x1FC470u, {});
    retVoid(ctx);
}
} // namespace fn_001fde68

// ===== 0x1FDE98 CreateFromDef_1FDE98 (was 001fde98_CreateFromDef_1FDE98.cpp) =====
// 0x1FDE98 CreateFromDef(stream, def, arg): makes an object from its definition. Without a definition: 0. When
// 0x206058 (Global5C0290) is set, a plain 0x34-byte placeholder is made instead (0x2023C0(0x34, 2); its vtable +0x30
// = 0x6A34E0 (0x6A32D0 first), +0x1C = 0x68F7A8, the rest 0) and given the definition (+0). Otherwise the
// definition's create function (def+0, none = 0) makes it from arg; the new object reads itself from the stream and
// gets arg (vtable +0x30's +0x34 and +0x1C callbacks, with their this-deltas at +0x30 / +0x18), the definition's ref
// count goes up (IncRefAndChain) and the object keeps it (+0). When there is no object the definition is stored at
// address 0, as the game does. Returns the object or 0.
#include "ps2x_decomp.h"
namespace fn_001fde98 {
PS2X_DECOMP(0x1FDE98, CreateFromDef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), def = arg(ctx, 1), a = arg(ctx, 2);
    const Frame frame(ctx, 0x50);
    const auto virtualCall = [&](uint32_t obj, uint32_t deltaOff, uint32_t fnOff, uint32_t a1) {
        const uint32_t vtable = g.ld32(obj + 0x30u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + deltaOff));
        const uint32_t fn = g.ld32(vtable + fnOff);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(delta)), a1});
    };

    if (def == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x206058u, {}) != 0) // Global5C0290_206058
    {
        const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
        g.st32(obj + 0x0u, 0);
        g.st32(obj + 0x30u, 0x6A32D0u);
        g.st32(obj + 0x4u, 0);
        g.st32(obj + 0x8u, 0);
        g.st32(obj + 0xCu, 0);
        g.st32(obj + 0x1Cu, 0x68F7A8u);
        g.st32(obj + 0x10u, 0);
        g.st32(obj + 0x18u, 0);
        g.st32(obj + 0x14u, 0);
        g.st32(obj + 0x20u, 0);
        g.st32(obj + 0x2Cu, 0);
        g.st32(obj + 0x24u, 0);
        g.st32(obj + 0x28u, 0);
        g.st32(obj + 0x30u, 0x6A34E0u);
        g.st32(obj, def);
        return ret(ctx, obj);
    }
    const uint32_t create = g.ld32(def);
    if (create == 0)
    {
        g.st32(0, def);
        return ret(ctx, 0);
    }
    const uint32_t obj = call(rdram, ctx, runtime, create, {a});
    if (obj == 0)
    {
        g.st32(0, def);
        return ret(ctx, 0);
    }
    virtualCall(obj, 0x30u, 0x34u, stream);
    virtualCall(obj, 0x18u, 0x1Cu, a);
    call(rdram, ctx, runtime, 0x1FE140u, {def}); // IncRefAndChain
    g.st32(obj, def);
    ret(ctx, obj);
}
} // namespace fn_001fde98

// ===== 0x1FDFC0 CreateFromEntry (was 001fdfc0_CreateFromEntry.cpp) =====
// 0x1FDFC0 CreateFromEntry(owner, name, a, b, c, d): entry = 0x1FD040(owner, name); loads the entry's contents
// first when it has none (+0xC), as LoadEntryContents does (current entry word 0x5C0110 set meanwhile; contents =
// 0x206030(owner, 0); 0x204868(contents, source +8) when there is a source). Returns 0x203A40(contents, a, name,
// b, c, d).
#include "ps2x_decomp.h"
namespace fn_001fdfc0 {
PS2X_DECOMP(0x1FDFC0, CreateFromEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3);
    const uint32_t c = arg(ctx, 4), d = arg(ctx, 5);
    constexpr uint32_t kCurrentEntry = 0x5C0110u;
    const uint32_t entry = call(rdram, ctx, runtime, 0x1FD040u, {});
    if (g.ld32(entry + 0xCu) == 0)
    {
        g.st32(kCurrentEntry, entry);
        const uint32_t contents = call(rdram, ctx, runtime, 0x206030u, {owner, 0u});
        const uint32_t source = g.ld32(entry + 0x8u);
        g.st32(entry + 0xCu, contents);
        if (source != 0)
            call(rdram, ctx, runtime, 0x204868u, {contents, source});
        g.st32(kCurrentEntry, 0);
    }
    call(rdram, ctx, runtime, 0x203A40u, {g.ld32(entry + 0xCu), a, name, b, c, d});
    retVoid(ctx);
}
} // namespace fn_001fdfc0

// ===== 0x1FE088 LoadEntryContents (was 001fe088_LoadEntryContents.cpp) =====
// 0x1FE088 LoadEntryContents(owner, name): entry = 0x1FD040(owner, name); if the entry has no contents yet (+0xC),
// it is made the current entry (word 0x5C0110) while 0x19C668(name) (only for a name), contents = 0x206030(owner, 0)
// (stored at +0xC) and, when the entry has a source at +8, 0x204868(contents, source) run. Ends with
// 0x1FE140(entry), whose result is returned.
#include "ps2x_decomp.h"
namespace fn_001fe088 {
PS2X_DECOMP(0x1FE088, LoadEntryContents, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1);
    constexpr uint32_t kCurrentEntry = 0x5C0110u;
    const uint32_t entry = call(rdram, ctx, runtime, 0x1FD040u, {});
    if (g.ld32(entry + 0xCu) == 0)
    {
        g.st32(kCurrentEntry, entry);
        if (name != 0)
            call(rdram, ctx, runtime, 0x19C668u, {name});
        const uint32_t contents = call(rdram, ctx, runtime, 0x206030u, {owner, 0u});
        const uint32_t source = g.ld32(entry + 0x8u);
        g.st32(entry + 0xCu, contents);
        setReg(ctx, 5, source); // a1 = source, still there for 0x1FE140 when it is 0
        if (source != 0)
            call(rdram, ctx, runtime, 0x204868u, {contents, source});
        g.st32(kCurrentEntry, 0);
    }
    call(rdram, ctx, runtime, 0x1FE140u, {entry});
    retVoid(ctx);
}
} // namespace fn_001fe088

// ===== 0x1FE118 Chain1FD040_1FE170 (was 001fe118_Chain1FD040_1FE170.cpp) =====
// 0x1FE118 Chain1FD040_1FE170(...): 0x1FE170(0x1FD040(...)).
#include "ps2x_decomp.h"
namespace fn_001fe118 {
PS2X_DECOMP(0x1FE118, Chain1FD040_1FE170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FD040u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1FE170u);
    retVoid(ctx);
}
} // namespace fn_001fe118

// ===== 0x1FE140 IncRefAndChain (was 001fe140_IncRefAndChain.cpp) =====
// 0x1FE140 IncRefAndChain(obj): obj+0x50 += 1; if obj+0xC is set, 0x204970(it) (returns its result, else the new count).
#include "ps2x_decomp.h"
namespace fn_001fe140 {
PS2X_DECOMP(0x1FE140, IncRefAndChain, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0x50u) + 1u;
    const uint32_t next = g.ld32(obj + 0xCu);
    g.st32(obj + 0x50u, n);
    setReg(ctx, 2, n);
    if (next != 0)
        call(rdram, ctx, runtime, 0x204970u, {next});
    retVoid(ctx);
}
} // namespace fn_001fe140

// ===== 0x1FE170 DecRefAndChain (was 001fe170_DecRefAndChain.cpp) =====
// 0x1FE170 DecRefAndChain(obj): nothing for a null obj (whole register; v0 untouched); if obj+0x50 is 0 returns -1;
// else obj+0x50 -= 1 and, if obj+0xC is set, 0x2049A0(it) (its result), else returns the new count.
#include "ps2x_decomp.h"
namespace fn_001fe170 {
PS2X_DECOMP(0x1FE170, DecRefAndChain, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return retVoid(ctx);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t c = g.ld32(obj + 0x50u);
    const uint32_t n = c - 1u;
    setReg(ctx, 2, n);
    if (c == 0)
        return retVoid(ctx);
    const uint32_t next = g.ld32(obj + 0xCu);
    g.st32(obj + 0x50u, n);
    if (next != 0)
        call(rdram, ctx, runtime, 0x2049A0u, {next});
    retVoid(ctx);
}
} // namespace fn_001fe170

// ===== 0x1FE1A8 NewNodeAndInsert (was 001fe1a8_NewNodeAndInsert.cpp) =====
// 0x1FE1A8 NewNodeAndInsert(result, key, value): node = 0x202160(0x60) (allocate) {+0 value, +4 0, +8 0, +0xC 0,
// +0x50 0}; then 0x1FDCC0(&out, 0x1FCBC8(), &{key, node}) with the pair also copied at sp+0x20. Returns result.
#include "ps2x_decomp.h"
namespace fn_001fe1a8 {
PS2X_DECOMP(0x1FE1A8, NewNodeAndInsert, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t result = arg(ctx, 0), key = arg(ctx, 1), value = arg(ctx, 2);
    Frame frame(ctx, 0x80);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16); // s3, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16); // s2, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0x60u});
    g.st32(node + 0x0u, value);
    g.st32(node + 0x4u, 0);
    g.st32(node + 0x8u, 0);
    g.st32(node + 0x50u, 0);
    g.st32(node + 0xCu, 0);
    const uint32_t tree = call(rdram, ctx, runtime, 0x1FCBC8u);
    g.st32(frame.at(0x10), key);
    g.st32(frame.at(0x14), node);
    g.st32(frame.at(0x20), key);
    g.st32(frame.at(0x24), node);
    call(rdram, ctx, runtime, 0x1FDCC0u, {frame.at(0), tree, frame.at(0x10)});
    ret(ctx, result);
}
} // namespace fn_001fe1a8

// ===== 0x1FE238 FreeTreeTo338298 (was 001fe238_FreeTreeTo338298.cpp) =====
// 0x1FE238 FreeTreeTo338298(ctxArg, node): for node and its siblings (next at +8): first the same for the children
// (+0xC, recursively), then the node is pushed on the free list at 0x338298 (node+0 = old head).
#include "ps2x_decomp.h"
namespace fn_001fe238 {
PS2X_DECOMP(0x1FE238, FreeTreeTo338298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    uint32_t n = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
        return retVoid(ctx);
    do
    {
        setReg64(ctx, 4, a0);
        call(rdram, ctx, runtime, 0x1FE238u, {static_cast<uint32_t>(a0), g.ld32(n + 0xCu)});
        const uint32_t head = g.ld32(0x338298u);
        const uint32_t next = g.ld32(n + 8u);
        g.st32(n, head);
        g.st32(0x338298u, n);
        setReg(ctx, 2, head);
        n = next;
    } while (n != 0);
    retVoid(ctx);
}
} // namespace fn_001fe238

// ===== 0x1FE2A8 FindFree_1FC700 (was 001fe2a8_FindFree_1FC700.cpp) =====
// 0x1FE2A8 FindFree_1FC700(x): walks the records that 0x1FC700(&it, x, *0x701A68) starts on the stack (next =
// it + it->size, 0x1FC320(&it, 1) after each step) until one is empty (size 0) or has no flag at +4; returns that
// one's data (+8), or 0. (0x30-byte frame: it at +0, return address +0x10, s0 +0x20.)
#include "ps2x_decomp.h"
namespace fn_001fe2a8 {
PS2X_DECOMP(0x1FE2A8, FindFree_1FC700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    Frame f(ctx, 0x30);
    const uint32_t it = f.at(0);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20), q[0]);
        g.st64(f.at(0x28), q[1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 5, a0);
    setReg(ctx, 6, g.ld32(0x701A68u));
    setReg(ctx, 4, it);
    call(rdram, ctx, runtime, 0x1FC700u);
    uint64_t found = 0;
    if (g.ld32(g.ld32(it)) == 0)
    {
        setReg64(ctx, 2, found);
        return retVoid(ctx);
    }
    for (;;)
    {
        const uint32_t v1 = g.ld32(it);
        if (g.ld32(v1 + 4u) == 0)
            found = sext(v1 + 8u);
        const uint32_t size = g.ld32(v1);
        setReg(ctx, 4, it);
        setReg(ctx, 5, 1);
        g.st32(it, v1 + size);
        call(rdram, ctx, runtime, 0x1FC320u);
        if (g.ld32(g.ld32(it)) == 0 || found != 0)
            break;
    }
    setReg64(ctx, 2, found);
    retVoid(ctx);
}
} // namespace fn_001fe2a8

// ===== 0x1FE338 FindInChunks (was 001fe338_FindInChunks.cpp) =====
// 0x1FE338 FindInChunks(key, owner): walks the chunks that 0x1FC700(&it, key, word 0x701A68) starts on: for each
// chunk of type 0 (+4), 0x2018F0(chunk + 8, &found, 0, 0) looks it up, and when the engine's check (word 0x73108C +
// 0x24)(owner, found) says 0 the result's +0x18 is the answer; between chunks it steps by the chunk's size and on
// with 0x1FC320(&it, 1) (SkipToNextChunk), until an answer or a 0-size chunk. Returns the answer or 0.
#include "ps2x_decomp.h"
namespace fn_001fe338 {
PS2X_DECOMP(0x1FE338, FindInChunks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), owner = arg(ctx, 1);
    constexpr uint32_t kEngine = 0x73108Cu;
    Frame frame(ctx, 0x70);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t it = frame.at(0x0), found = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {it, key, g.ld32(0x701A68u)});
    uint32_t answer = 0;
    if (g.ld32(g.ld32(it)) != 0)
    {
        do
        {
            const uint32_t chunk = g.ld32(it);
            if (g.ld32(chunk + 0x4u) == 0)
            {
                g.st32(found, 0);
                const uint32_t result = call(rdram, ctx, runtime, 0x2018F0u, {chunk + 0x8u, found, 0u, 0u});
                if (result != 0 && call(rdram, ctx, runtime, g.ld32(kEngine + 0x24u), {owner, g.ld32(found)}) == 0)
                    answer = g.ld32(result + 0x18u);
            }
            const uint32_t at = g.ld32(it);
            g.st32(it, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {it, 1u});
        } while (g.ld32(g.ld32(it)) != 0 && answer == 0);
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x60)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x50)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x40)), 16);
    std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x30)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    ret(ctx, answer);
}
} // namespace fn_001fe338

// ===== 0x1FE428 FindNamedChunk_1FE428 (was 001fe428_FindNamedChunk_1FE428.cpp) =====
// 0x1FE428 FindNamedChunk(stream, name, skip): walks the stream's chunks (InitPair_1FC320(&at, stream, [0x701A68]),
// then at += size and SkipToNextChunk(&at, 1)) until the zero end word. Each chunk with kind 0 (+4) has its key
// looked up (FindByKey16(chunk + 8, &key, 0, 0)); a found entry whose key name equals the name (the compare at
// 0x73108C + 0x24, 0 = same) counts, and after `skip` such matches the match's +0x18 is the answer. Returns it, or 0.
#include "ps2x_decomp.h"
namespace fn_001fe428 {
PS2X_DECOMP(0x1FE428, FindNamedChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), name = arg(ctx, 1);
    const int32_t skip = static_cast<int32_t>(arg(ctx, 2));
    constexpr uint32_t kStrings = 0x73108Cu;
    const Frame frame(ctx, 0x90);
    const uint32_t at = frame.at(0), key = frame.at(0x10);

    call(rdram, ctx, runtime, 0x1FC700u, {at, stream, g.ld32(0x701A68u)}); // InitPair_1FC320
    if (g.ld32(g.ld32(at)) == 0)
        return ret(ctx, 0);
    int32_t matches = 0;
    uint32_t found = 0;
    do
    {
        const uint32_t chunk = g.ld32(at);
        if (g.ld32(chunk + 4u) == 0)
        {
            g.st32(key, 0);
            const uint32_t entry = call(rdram, ctx, runtime, 0x2018F0u, {chunk + 8u, key, 0u, 0u}); // FindByKey16
            if (entry != 0 && call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {name, g.ld32(key)}) == 0)
            {
                if (matches < skip)
                    ++matches;
                else
                    found = g.ld32(entry + 0x18u);
            }
        }
        const uint32_t now = g.ld32(at);
        g.st32(at, now + g.ld32(now));
        call(rdram, ctx, runtime, 0x1FC320u, {at, 1u}); // SkipToNextChunk
        if (g.ld32(g.ld32(at)) == 0)
            break;
    } while (found == 0);
    ret(ctx, found);
}
} // namespace fn_001fe428

// ===== 0x1FE548 Set701A68IfFFFF (was 001fe548_Set701A68IfFFFF.cpp) =====
// 0x1FE548 Set701A68IfFFFF(a, id): when id is 0xFFFF and a is not 0, the word at 0x701A68 = 0x1FC9A8(0x6A3538).
// v0 is left as 0xFFFF otherwise, as in the game.
#include "ps2x_decomp.h"
namespace fn_001fe548 {
PS2X_DECOMP(0x1FE548, Set701A68IfFFFF, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu || reg64(ctx, 4) == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    call(rdram, ctx, runtime, 0x1FC9A8u, {0x6A3538u});
    g.st32(0x701A68u, reg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_001fe548

// ===== 0x1FE580 Call1FE5A0Plus8 (was 001fe580_Call1FE5A0Plus8.cpp) =====
// 0x1FE580 Call1FE5A0Plus8(a, b, ...): 0x1FE5A0(a, b + 8, ...).
#include "ps2x_decomp.h"
namespace fn_001fe580 {
PS2X_DECOMP(0x1FE580, Call1FE5A0Plus8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE5A0u, {arg(ctx, 0), arg(ctx, 1) + 8u});
    retVoid(ctx);
}
} // namespace fn_001fe580

// ===== 0x1FE5A0 SetMatrixAndUpdate (was 001fe5a0_SetMatrixAndUpdate.cpp) =====
// 0x1FE5A0 SetMatrixAndUpdate(obj, matrix): copies the 0x40-byte matrix (unaligned, 8 bytes at a time) to obj+0x10,
// then 0x24B528(obj + 0x10, 0) and 0x2264B8(obj), whose result is returned.
#include "ps2x_decomp.h"
namespace fn_001fe5a0 {
PS2X_DECOMP(0x1FE5A0, SetMatrixAndUpdate, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), matrix = arg(ctx, 1);
    uint64_t last = 0;
    for (uint32_t i = 0; i < 0x40u; i += 0x20u) // four loads, then four stores, twice (the order the game uses)
    {
        uint64_t part[4];
        for (uint32_t k = 0; k < 4; ++k)
            part[k] = g.ldu64(matrix + i + k * 8u);
        for (uint32_t k = 0; k < 4; ++k)
            g.stu64(obj + 0x10u + i + k * 8u, part[k]);
        last = part[3];
    }
    setReg64(ctx, 6, last); // a2 still holds the last doubleword copied
    call(rdram, ctx, runtime, 0x24B528u, {obj + 0x10u, 0u});
    call(rdram, ctx, runtime, 0x2264B8u, {obj});
    retVoid(ctx);
}
} // namespace fn_001fe5a0

// ===== 0x1FE670 StaticInit_1FE548 (was 001fe670_StaticInit_1FE548.cpp) =====
// 0x1FE670 StaticInit_1FE548(): 0x1FE548(1, 0xFFFF): this file's global constructors (gcc __static_initialization_and_destruction_0).
// The game's code starts 8 bytes after the bounds in funcs2.json.
#include "ps2x_decomp.h"
namespace fn_001fe670 {
PS2X_DECOMP(0x1FE670, StaticInit_1FE548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE548u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001fe670

// ===== 0x1FE690 RefSetString_1FE690 (was 001fe690_RefSetString_1FE690.cpp) =====
// 0x1FE690 RefSetString(ref, name, value): points a ref {+0 target, +6 count (16 bits)} at the shared string entry
// for name / value. Entry (0x38 bytes): +0xC 1, +0x10 0xFFFF, +0x14 name, +0x18 value, +0x1C name hash,
// +0x20 value hash, +0x24 next, +0x28 back link, +0x2C use count. Entries live in 64 buckets (0x701A98, 0x38 each,
// head at +0x24) picked by the sum of the name's (signed) chars.
// - No name or an empty one: the ref goes to the empty target (0x701A70's, SetWord) and, unless it is that target,
//   the target's use count and the ref's count go up; returns the empty target or the new use count.
// - With a count, the current target is kept when its name matches (hash, then the bytes) and, when it has a value,
//   the value matches too; a target without a value takes a copy of the new one (no value hash) and the search goes
//   on. Keeping it counts the use and the ref; returns the new use count.
// - Otherwise the bucket is searched for the name (hash, then the bytes). A found entry without a value takes a
//   copy and the value hash; with a value it is taken as it is (the game compares the values but every outcome is
//   the same). Not found: a new entry (AllocTracked) goes on the front of the bucket with copies of the name and
//   value (0x2023C0, kind 2). The ref points at it, its use count and the ref's count go up; returns the entry.
// Strings are compared inline as the game does, so the registers it leaves feed the next calls.
#include "ps2x_decomp.h"
namespace fn_001fe690 {
PS2X_DECOMP(0x1FE690, RefSetString, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0), name = arg(ctx, 1), value = arg(ctx, 2);
    constexpr uint32_t kEmpty = 0x701A70u, kBuckets = 0x701A98u;
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{17, 0x70}, {18, 0x60}, {19, 0x50}, {16, 0x80}, {20, 0x40}, {21, 0x30}, {22, 0x20}, {23, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto sb = [&](uint32_t p) { return static_cast<int8_t>(g.ld8(p)); };
    // the game's inline strcmp: true when equal; leaves a0 / a1 / a2 where the game's loop leaves them
    const auto same = [&](uint32_t p, uint32_t q) {
        bool equal;
        uint32_t a2 = g.ld8(p);
        if (sb(p) != 0 && sb(q) != 0)
        {
            for (;;)
            {
                if (a2 != g.ld8(q))
                {
                    ++p;
                    setReg(ctx, 4, p);
                    setReg(ctx, 5, q);
                    setReg(ctx, 6, a2);
                    return false;
                }
                ++p;
                ++q;
                a2 = g.ld8(p);
                if (sb(p) == 0 || sb(q) == 0)
                    break;
            }
        }
        equal = sb(p) == sb(q);
        setReg(ctx, 4, p);
        setReg(ctx, 5, q);
        setReg(ctx, 6, a2);
        return equal;
    };
    const auto copyString = [&](uint32_t text) { // a block of strlen + 1 (kind 2) holding a copy
        setReg(ctx, 4, text);
        call(rdram, ctx, runtime, 0x312AE0u, {}); // strlen
        setReg(ctx, 4, static_cast<uint32_t>(reg64(ctx, 2)) + 1u);
        setReg(ctx, 5, 2u);
        call(rdram, ctx, runtime, 0x2023C0u, {});
        const uint32_t block = static_cast<uint32_t>(reg64(ctx, 2));
        setReg(ctx, 4, block);
        setReg(ctx, 5, text);
        call(rdram, ctx, runtime, 0x3129C8u, {}); // strcpy
        return block;
    };
    const auto countRef = [&]() { g.st16(ref + 6u, static_cast<uint16_t>(g.ld16(ref + 6u) + 1u)); };

    if (name == 0 || sb(name) == 0)
    {
        call(rdram, ctx, runtime, 0x1FEFE0u, {ref, g.ld32(kEmpty)}); // SetWord(ref, empty)
        const uint32_t target = g.ld32(ref), empty = g.ld32(kEmpty);
        if (target == empty)
            return ret(ctx, empty);
        const uint32_t uses = g.ld32(target + 0x2Cu) + 1u;
        g.st32(target + 0x2Cu, uses);
        countRef();
        return ret(ctx, uses);
    }

    setReg(ctx, 4, name);
    call(rdram, ctx, runtime, 0x203710u, {}); // StrHashShiftXor
    const uint32_t nameHash = static_cast<uint32_t>(reg64(ctx, 2));
    setReg(ctx, 4, value);
    call(rdram, ctx, runtime, 0x203710u, {});
    const uint32_t valueHash = static_cast<uint32_t>(reg64(ctx, 2));

    // keep the current target when it still matches
    if (static_cast<int16_t>(g.ld16(ref + 6u)) > 0)
    {
        const uint32_t cur = g.ld32(ref);
        setReg(ctx, 5, name);
        if (g.ld32(cur + 0x1Cu) == nameHash && same(g.ld32(cur + 0x14u), name))
        {
            const uint32_t curValue = g.ld32(cur + 0x18u);
            if (curValue == 0)
            {
                if (value != 0)
                    g.st32(cur + 0x18u, copyString(value)); // takes the value, then searches on
            }
            else if (value != 0 && g.ld32(cur + 0x20u) == valueHash && same(curValue, value))
            {
                const uint32_t uses = g.ld32(cur + 0x2Cu) + 1u;
                g.st32(cur + 0x2Cu, uses);
                countRef();
                return ret(ctx, uses);
            }
        }
    }

    // the name's bucket
    int32_t sum = 0;
    uint32_t p = name;
    for (; sb(p) != 0; ++p)
        sum += sb(p);
    setReg(ctx, 4, p);
    setReg(ctx, 5, static_cast<uint32_t>(sum));
    setReg(ctx, 6, g.ld8(name));
    const uint32_t bucketIndex = static_cast<uint32_t>(sum) & 0x3Fu;
    const uint32_t bucket = kBuckets + bucketIndex * 0x38u;
    ctx->lo = sext(bucketIndex * 0x38u); // mult
    ctx->hi = 0;
    uint32_t entry = g.ld32(bucket + 0x24u);
    if (entry != 0)
        setReg(ctx, 7, static_cast<uint32_t>(static_cast<int32_t>(sb(name))));
    for (; entry != 0; entry = g.ld32(entry + 0x24u))
    {
        const uint32_t entryName = g.ld32(entry + 0x14u);
        setReg(ctx, 4, entryName);
        if (entryName == 0)
            continue;
        setReg(ctx, 5, name);
        if (g.ld32(entry + 0x1Cu) != nameHash || !same(entryName, name))
            continue;
        if (g.ld32(entry + 0x18u) == 0)
        {
            if (value != 0)
            {
                g.st32(entry + 0x18u, copyString(value));
                g.st32(entry + 0x20u, valueHash);
            }
        }
        break; // found (an entry with a value is taken whatever its value is)
    }

    if (entry == 0) // a new entry on the front of the bucket
    {
        setReg(ctx, 4, 0x38u);
        call(rdram, ctx, runtime, 0x1FF6A0u, {}); // AllocTracked
        entry = static_cast<uint32_t>(reg64(ctx, 2));
        g.st32(entry + 0xCu, 1u);
        g.st32(entry + 0x24u, 0u);
        g.st16(entry + 0x10u, 0xFFFFu);
        for (uint32_t off : {0x0u, 0x4u, 0x8u, 0x14u, 0x18u, 0x28u, 0x2Cu, 0x30u, 0x34u})
            g.st32(entry + off, 0u);
        const uint32_t head = g.ld32(bucket + 0x24u);
        g.st32(entry + 0x24u, head);
        if (head != 0)
            g.st32(head + 0x28u, entry);
        g.st32(entry + 0x28u, bucket);
        g.st32(bucket + 0x24u, entry);
        ctx->lo = sext(bucketIndex * 0x38u); // mult
        ctx->hi = 0;
        setReg(ctx, 5, bucketIndex * 0x38u);
        setReg(ctx, 6, kBuckets);
        g.st32(entry + 0x14u, copyString(name));
        g.st32(entry + 0x18u, value != 0 ? copyString(value) : 0u);
        g.st32(entry + 0x20u, valueHash);
        g.st32(entry + 0x1Cu, nameHash);
    }

    if (g.ld32(ref) != entry)
        g.st32(ref, entry);
    const uint32_t target = g.ld32(ref);
    g.st32(target + 0x2Cu, g.ld32(target + 0x2Cu) + 1u);
    countRef();
    ret(ctx, g.ld32(ref));
}
} // namespace fn_001fe690

// ===== 0x1FEB08 ClearRef_1FEB08 (was 001feb08_ClearRef_1FEB08.cpp) =====
// 0x1FEB08 ClearRef(ref): lets go of what a ref {+0 target, +6 count (16 bits)} points at. A ref to the empty
// target (0x701A70's) is left alone. With a count of 0 the ref is set to the empty target (SetWord) and that
// target's use count (+0x2C) and the ref's count go up. Otherwise the target's use count and the ref's count go
// down (the ref is cleared at 0); a target left unused (+0x2C = 0) and unowned (+0 = 0) is freed: its buffers
// (+0x14, +0x18) freed, unlinked from its list (+0x24 prev, +0x28 next), the ref set to the empty target as above,
// and the target given back (FreeTracked).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001feb08 {
PS2X_DECOMP(0x1FEB08, ClearRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    constexpr uint32_t kEmpty = 0x701A70u;
    const Frame frame(ctx, 0x40);
    // points the ref at the empty target and counts the use; returns what the game leaves in v0
    const auto setEmpty = [&] {
        call(rdram, ctx, runtime, 0x1FEFE0u, {ref, g.ld32(kEmpty)}); // SetWord
        const uint32_t target = g.ld32(ref), empty = g.ld32(kEmpty);
        if (target == empty)
            return empty;
        const uint32_t uses = g.ld32(target + 0x2Cu) + 1u;
        g.st32(target + 0x2Cu, uses);
        g.st16(ref + 6u, static_cast<uint16_t>(g.ld16(ref + 6u) + 1u));
        return uses;
    };

    const uint32_t target = g.ld32(ref);
    if (target == g.ld32(kEmpty))
        return retVoid(ctx);
    if (static_cast<int16_t>(g.ld16(ref + 6u)) == 0)
        return ret(ctx, setEmpty());
    g.st32(target + 0x2Cu, g.ld32(target + 0x2Cu) - 1u);
    const uint16_t count = static_cast<uint16_t>(g.ld16(ref + 6u) - 1u);
    g.st16(ref + 6u, count);
    if (count == 0)
        g.st32(ref, 0);
    const uint32_t uses = g.ld32(target + 0x2Cu);
    if (uses != 0)
        return ret(ctx, uses);
    const uint32_t owner = g.ld32(target);
    if (owner != 0)
        return ret(ctx, owner);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(target + 0x14u)}); // OperatorDelete
    g.st32(target + 0x14u, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(target + 0x18u)});
    const uint32_t next = g.ld32(target + 0x28u), prev = g.ld32(target + 0x24u);
    g.st32(target + 0x18u, 0);
    if (next != 0)
        g.st32(next + 0x24u, prev);
    if (prev != 0)
        g.st32(prev + 0x28u, next);
    setEmpty();
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF700u, {target})), retVoid(ctx)); // FreeTracked
}
} // namespace fn_001feb08

// ===== 0x1FEC30 ReleaseRef (was 001fec30_ReleaseRef.cpp) =====
// 0x1FEC30 ReleaseRef(owner, ref): ref {+0 handle, +4 s16 count}; nothing when the handle is the null handle
// (word 0x701A70), the count is 0 or the handle's +0x14 is 0. Otherwise finds the node {+0 next, +4 prev,
// +8 owner, +0xC refs} for owner along the chain from the handle, drops ref's count and the node's refs, and when
// those reach 0: while the handle is busy (+0x34) marks the node free (owner 0) and the handle dirty (+0x30);
// otherwise unlinks it and frees it with 0x1FF620. v0 is what the game leaves there.
#include "ps2x_decomp.h"
namespace fn_001fec30 {
PS2X_DECOMP(0x1FEC30, ReleaseRef, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t owner = arg(ctx, 0), ref = arg(ctx, 1);
    const uint32_t handle = g.ld32(ref);
    uint32_t last = g.ld32(0x701A70u);
    if (handle == last)
    {
        ret(ctx, last);
        return;
    }
    if (static_cast<int16_t>(g.ld16(ref + 0x4u)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint16_t count = g.ld16(ref + 0x4u);
    uint32_t seen = g.ld32(handle + 0x14u); // v0: the last word the walk read
    if (seen == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t node = handle, next = 0;
    for (;; node = next)
    {
        if (node == 0)
        {
            ret(ctx, seen);
            return;
        }
        seen = g.ld32(node + 0x8u);
        next = g.ld32(node);
        if (seen == owner)
            break;
    }
    g.st16(ref + 0x4u, static_cast<uint16_t>(count - 1u));
    const uint32_t refs = g.ld32(node + 0xCu) - 1u;
    g.st32(node + 0xCu, refs);
    if (refs != 0)
    {
        ret(ctx, refs);
        return;
    }
    const uint32_t busy = g.ld32(handle + 0x34u);
    if (busy != 0)
    {
        g.st32(node + 0x8u, 0);
        g.st32(handle + 0x30u, 1);
        ret(ctx, busy);
        return;
    }
    const uint32_t prev = g.ld32(node + 0x4u);
    if (prev != 0)
        g.st32(prev, next);
    if (next != 0)
        g.st32(next + 0x4u, prev);
    // (a1-t1 still hold ref, the handle, the new count, owner and 1, as in the game)
    call(rdram, ctx, runtime, 0x1FF620u, {node, ref, handle, static_cast<uint32_t>(count) - 1u, owner, 1u});
    retVoid(ctx);
}
} // namespace fn_001fec30

// ===== 0x1FECD8 AddHook_1FECD8 (was 001fecd8_AddHook_1FECD8.cpp) =====
// 0x1FECD8 AddHook(func, holder, name, priority): adds a callback to the hook list at holder->list, kept sorted
// by priority. A list that is the shared empty one (0x701A70) is left alone. The holder's change counter goes up;
// a callback already on the list only has its reference count raised. When a name is given and the list has one,
// they must match (hash at list +0x20 by StrHashShiftXor 0x203710, then an inline strcmp) or nothing is added. The
// new 20-byte node {next, prev, func, refs = 1, priority} comes from 0x1FF5C0. Returns 1, or 0 when not added.
#include "ps2x_decomp.h"
namespace fn_001fecd8 {
PS2X_DECOMP(0x1FECD8, AddHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t func = arg(ctx, 0), holder = arg(ctx, 1), name = arg(ctx, 2);
    const uint32_t priority = arg(ctx, 3) & 0xFFFFu;
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {18, 0x30}, {19, 0x20}, {20, 0x10}, {16, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    enum { kNext = 0x0u, kPrev = 0x4u, kFunc = 0x8u, kRefs = 0xCu, kPriority = 0x10u };

    const uint32_t list = g.ld32(holder);
    if (list == g.ld32(0x701A70u)) // the shared empty list
        return ret(ctx, 1u);
    g.st16(holder + 4u, static_cast<uint16_t>(g.ld16(holder + 4u) + 1u));

    for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(node + kNext))
        if (g.ld32(node + kFunc) == func)
        {
            g.st32(node + kRefs, g.ld32(node + kRefs) + 1u);
            return ret(ctx, 1u);
        }

    if (name != 0 && g.ld32(list + 0x18u) != 0)
    {
        setReg(ctx, 4, name);
        call(rdram, ctx, runtime, 0x203710u, {}); // StrHashShiftXor(name)
        if (g.ld32(list + 0x20u) != static_cast<uint32_t>(reg64(ctx, 2)))
            return ret(ctx, 0u);
        // strcmp(list name, name) == 0, inline
        uint32_t a = g.ld32(list + 0x18u), b = name;
        for (;;)
        {
            const uint32_t ca = g.ld8(a);
            setReg(ctx, 6, ca);
            if (ca == 0)
                break;
            const uint32_t cb = g.ld8(b);
            if (cb == 0)
                break;
            ++a;
            if (ca != cb)
                return ret(ctx, 0u);
            ++b;
        }
        setReg(ctx, 5, a);
        if (g.ld8(a) != g.ld8(b))
            return ret(ctx, 0u);
    }

    call(rdram, ctx, runtime, 0x1FF5C0u, {0x14u}); // allocate the node
    const uint32_t node = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(node + kFunc, func);
    g.st32(node + kRefs, 1u);
    g.st32(node + kNext, 0u);
    g.st32(node + kPrev, 0u);
    g.st16(node + kPriority, static_cast<uint16_t>(priority));
    if (node == 0)
        return ret(ctx, 0u);

    // insert after the last entry whose priority is below ours, before the first not above it
    uint32_t at = g.ld32(holder); // the list head acts as the first link
    uint32_t next = g.ld32(at + kNext);
    if (next != 0)
    {
        for (;;)
        {
            if (!(g.ld16(at + kPriority) < priority) && !(priority < g.ld16(next + kPriority)))
            {
                g.st32(at + kNext, node);
                g.st32(node + kPrev, at);
                g.st32(next + kPrev, node);
                g.st32(node + kNext, next);
                return ret(ctx, 1u);
            }
            at = next;
            next = g.ld32(at + kNext);
            if (next == 0)
                break;
        }
    }
    g.st32(at + kNext, node);
    g.st32(node + kPrev, at);
    ret(ctx, 1u);
}
} // namespace fn_001fecd8

// ===== 0x1FEE80 StaticInit_701A70 (was 001fee80_StaticInit_701A70.cpp) =====
// 0x1FEE80 StaticInit_701A70(initialize, priority): gcc's static initialization for priority 0xFFFF: the five
// references at 0x701A70-0x701A90 {+0 word, +4 and +6 shorts} are cleared, and the 64 handles of 0x38 bytes at
// 0x701A98 set to {0, 0, 0, +0xC = 1, +0x10 short 0xFFFF, the rest of their words 0}; then an empty delay loop.
// v0 is what the game leaves: -2 after the loop, else 0xFFFF.
#include "ps2x_decomp.h"
namespace fn_001fee80 {
PS2X_DECOMP(0x1FEE80, StaticInit_701A70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu || reg64(ctx, 4) == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    static const uint32_t kRefs[5] = {0x701A70u, 0x701A78u, 0x701A80u, 0x701A88u, 0x701A90u};
    for (uint32_t ref : kRefs)
    {
        g.st32(ref + 0x0u, 0);
        g.st16(ref + 0x6u, 0);
    }
    for (uint32_t ref : kRefs)
        g.st16(ref + 0x4u, 0);
    for (uint32_t i = 0, handle = 0x701A98u; i < 64; ++i, handle += 0x38u)
    {
        g.st32(handle + 0x0u, 0);
        g.st32(handle + 0x4u, 0);
        g.st32(handle + 0x8u, 0);
        g.st32(handle + 0xCu, 1);
        g.st16(handle + 0x10u, 0xFFFFu);
        g.st32(handle + 0x14u, 0);
        g.st32(handle + 0x18u, 0);
        for (uint32_t o = 0x24u; o <= 0x34u; o += 4u)
            g.st32(handle + o, 0);
    }
    // the game's registers after its loops (a1 = 0xFFFF and a0 = -1 are what it leaves too)
    setReg(ctx, 4, 0xFFFFFFFFu);
    setReg(ctx, 5, 0xFFFFu);
    ret(ctx, 0xFFFFFFFEu);
}
} // namespace fn_001fee80

// ===== 0x1FEF98 ClearRef (was 001fef98_ClearRef.cpp) =====
// 0x1FEF98 ClearRef(ref): zeroes an 8-byte reference (a word at +0 and two halfwords at +4 / +6); returns ref.
// 478 call sites. (Name is a guess from its shape.)
#include "ps2x_decomp.h"
namespace fn_001fef98 {
PS2X_DECOMP(0x1FEF98, ClearRef, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    g.st32(ref + 0, 0);
    g.st16(ref + 4, 0);
    g.st16(ref + 6, 0);
    ret(ctx, ref);
}
} // namespace fn_001fef98

// ===== 0x1FEFB0 DeletingDtor_1FEFB0 (was 001fefb0_DeletingDtor_1FEFB0.cpp) =====
// 0x1FEFB0 DeletingDtor_1FEFB0(obj, flags): frees obj (0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001fefb0 {
PS2X_DECOMP(0x1FEFB0, DeletingDtor_1FEFB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001fefb0

// ===== 0x1FEFE0 SetWord (was 001fefe0_SetWord.cpp) =====
// 0x1FEFE0 SetWord(p, value): *p = value (only written when it differs); returns p. (Name is a guess.)
#include "ps2x_decomp.h"
namespace fn_001fefe0 {
PS2X_DECOMP(0x1FEFE0, SetWord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), value = arg(ctx, 1);
    if (g.ld32(p) != value)
        g.st32(p, value);
    ret(ctx, p);
}
} // namespace fn_001fefe0

// ===== 0x1FEFF8 RegisterDeleteMessages (was 001feff8_RegisterDeleteMessages.cpp) =====
// 0x1FEFF8 RegisterDeleteMessages(): sets up the two pools (0x1FF580(0x800, 1), 0x1FF660(0x400, 1)) and registers
// the delete messages with 0x1FE690(slot, name, argument type): iMsgDeleteEventHandler, iMsgDeleteEntity,
// iMsgOnDeleteEntity (CEventHandler*) and OnRegisterDeleteEntity (CAttributeHandler*).
#include "ps2x_decomp.h"
namespace fn_001feff8 {
PS2X_DECOMP(0x1FEFF8, RegisterDeleteMessages, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FF580u, {0x800u, 1u});
    call(rdram, ctx, runtime, 0x1FF660u, {0x400u, 1u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x701A78u, 0x6A3548u /* iMsgDeleteEventHandler */, 0u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x701A80u, 0x6A3560u /* iMsgDeleteEntity */, 0u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x701A88u, 0x6A3578u /* iMsgOnDeleteEntity */, 0x6A3590u /* CEventHandler* */});
    call(rdram, ctx, runtime, 0x1FE690u,
         {0x701A90u, 0x6A35A0u /* OnRegisterDeleteEntity */, 0x6A35B8u /* CAttributeHandler* */});
    retVoid(ctx);
}
} // namespace fn_001feff8

// ===== 0x1FF098 QueueEntry702898 (was 001ff098_QueueEntry702898.cpp) =====
// 0x1FF098 QueueEntry702898(value, data8): adds an entry to the 16-byte-entry queue at 0x702898 (count at 0x5C0128): {
// 1, 8 bytes of data8, value }; returns the entry.
#include "ps2x_decomp.h"
namespace fn_001ff098 {
PS2X_DECOMP(0x1FF098, QueueEntry702898, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x5C0128u);
    const uint32_t e = 0x702898u + n * 16;
    g.st32(e, 1);
    for (uint32_t i = 0; i < 8; ++i) // any alignment
        g.st8(e + 4 + i, g.ld8(arg(ctx, 1) + i));
    g.st32(e + 0xC, arg(ctx, 0));
    g.st32(0x5C0128u, n + 1);
    ret(ctx, e);
}
} // namespace fn_001ff098

// ===== 0x1FF0E8 ReleaseAllEntries_702898 (was 001ff0e8_ReleaseAllEntries_702898.cpp) =====
// 0x1FF0E8 ReleaseAllEntries_702898(): for each of the count (word 0x5C0128, re-read every step) 16-byte entries at
// 0x702898 {+0 used, +4 handle}: a used entry whose handle is not the null handle (word 0x701A70) and whose handle
// points at a non-zero word goes to 0x1FF460(&entry->handle). Then the count is cleared. v0 is left as the game's
// loop leaves it: the count when it was 0 or less, else 0.
#include "ps2x_decomp.h"
namespace fn_001ff0e8 {
PS2X_DECOMP(0x1FF0E8, ReleaseAllEntries_702898, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    constexpr uint32_t kCount = 0x5C0128u, kEntries = 0x702898u, kNullHandle = 0x701A70u;
    const int32_t count = static_cast<int32_t>(g.ld32(kCount));
    uint32_t result = static_cast<uint32_t>(count);
    if (count > 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(kCount)); ++i)
        {
            const uint32_t entry = kEntries + static_cast<uint32_t>(i) * 0x10u;
            const uint32_t handle = g.ld32(entry + 0x4u);
            if (g.ld32(entry) != 0 && handle != g.ld32(kNullHandle) && g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {entry + 0x4u});
        }
        result = 0;
    }
    g.st32(kCount, 0);
    ret(ctx, result);
}
} // namespace fn_001ff0e8

// ===== 0x1FF188 Dtor_6A35D0 (was 001ff188_Dtor_6A35D0.cpp) =====
// 0x1FF188 Dtor_6A35D0(obj, flags): destructor of a class with vtable 0x6A35D0 at +4: when the current reference
// (word 0x701A88) is not the one at 0x701A70 and its first word is set, it is released through 0x1FF460 with a
// stack pair {reference, obj}; then the references at 0x701A78 and 0x701A80 are dropped (0x1FEC30 ReleaseRef), the
// 0x5C0128 entries of 16 bytes at 0x702898 that point at obj (+0xC) are emptied (+0 = 0), and with flags & 1 the
// object is freed (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001ff188 {
PS2X_DECOMP(0x1FF188, Dtor_6A35D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (0x1FF460 is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16); // s1
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    g.st32(obj + 0x4u, 0x6A35D0u);
    const uint32_t pair = frame.at(0x0);
    g.st32(pair + 0x4u, obj);
    const uint32_t current = g.ld32(0x701A88u);
    g.st32(pair + 0x0u, current);
    if (current != g.ld32(0x701A70u) && g.ld32(current) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x701A78u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x701A80u});
    uint32_t v0 = 0x5C0000u; // what the game leaves in v0 (the last word it loaded)
    const int32_t count = static_cast<int32_t>(g.ld32(0x5C0128u));
    if (count > 0)
    {
        uint32_t entry = 0x702898u;
        for (uint32_t left = static_cast<uint32_t>(count); left != 0; --left, entry += 0x10u)
        {
            v0 = g.ld32(entry);
            if (v0 == 0)
                continue;
            v0 = g.ld32(entry + 0xCu);
            if (v0 == obj)
                g.st32(entry, 0);
        }
    }
    setReg(ctx, 2, v0);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj, 1u});
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    retVoid(ctx);
}
} // namespace fn_001ff188

// ===== 0x1FF260 Call1FECD8IfNot701A70 (was 001ff260_Call1FECD8IfNot701A70.cpp) =====
// 0x1FF260 Call1FECD8IfNot701A70(a, p, c, d): 0x1FECD8(a, p, c, d & 0xFFFF) unless *p is the word at 0x701A70
// (then returns *p).
#include "ps2x_decomp.h"
namespace fn_001ff260 {
PS2X_DECOMP(0x1FF260, Call1FECD8IfNot701A70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 7, reg64(ctx, 7) & 0xFFFFu);
    const uint32_t v = g.ld32(arg(ctx, 1));
    setReg(ctx, 2, v);
    if (v != g.ld32(0x701A70u))
        call(rdram, ctx, runtime, 0x1FECD8u);
    retVoid(ctx);
}
} // namespace fn_001ff260

// ===== 0x1FF298 DestroyRefList_1FF298 (was 001ff298_DestroyRefList_1FF298.cpp) =====
// 0x1FF298 DestroyRefList_1FF298(holder): s = holder's handle (+0); unless it is the null handle (word 0x701A70),
// keeps destroying the first entry of s's list (+0): its object (+8, the vtable at +4: this-offset s16 +8,
// function +0xC; called with 3), until the list is empty. An entry with no object (+8 = 0) is read again and again,
// as in the game. Writes {s, 0} at sp+0 / +4 (a local iterator). Returns the last call's v0, else the handle loaded
// last. 0x30-byte frame: ra +0x10, s0 +0x20 (128-bit save).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_001ff298 {
PS2X_DECOMP(0x1FF298, DestroyRefList_1FF298, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    sq(16, sp + 0x20u);
    const uint32_t s = g.ld32(arg(ctx, 0));
    setReg(ctx, 16, s);
    const uint32_t null = g.ld32(0x701A70u);
    setReg(ctx, 2, null);
    if (s != null)
    {
        g.st32(sp, s);
        g.st32(sp + 4u, 0u);
        for (;;)
        {
            const uint32_t entry = g.ld32(s);
            setReg(ctx, 4, entry);
            if (entry == 0)
                break;
            const uint32_t object = g.ld32(entry + 8u);
            setReg(ctx, 6, object);
            setReg(ctx, 5, 3u);
            if (object == 0)
                continue;
            const uint32_t vtable = g.ld32(object + 4u);
            setReg(ctx, 2, vtable);
            const uint32_t fn = g.ld32(vtable + 0xCu);
            setReg(ctx, 3, fn);
            setReg(ctx, 4, object + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 8u)))));
            call(rdram, ctx, runtime, fn); // virtual destructor (this, 3)
        }
    }
    lq(16, sp + 0x20u);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
} // namespace fn_001ff298

// ===== 0x1FF308 Init1FECD8_701A80 (was 001ff308_Init1FECD8_701A80.cpp) =====
// 0x1FF308 Init1FECD8_701A80(p): *p = 0, then 0x1FECD8(p, 0x701A80, 0, 0x8000).
#include "ps2x_decomp.h"
namespace fn_001ff308 {
PS2X_DECOMP(0x1FF308, Init1FECD8_701A80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    call(rdram, ctx, runtime, 0x1FECD8u, {arg(ctx, 0), 0x701A80u, 0u, 0x8000u});
    retVoid(ctx);
}
} // namespace fn_001ff308

// ===== 0x1FF338 ListHasItem (was 001ff338_ListHasItem.cpp) =====
// 0x1FF338 ListHasItem(item, list): 1 when item is the +8 of a node of the list (*list, chained by +0), else 0; 0 also
// when *list is the empty marker at 0x701A70.
#include "ps2x_decomp.h"
namespace fn_001ff338 {
PS2X_DECOMP(0x1FF338, ListHasItem, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    uint32_t node = g.ld32(arg(ctx, 1));
    if (node == g.ld32(0x701A70u))
        return ret(ctx, 0);
    for (node = g.ld32(node); node != 0; node = g.ld32(node))
        if (g.ld32(node + 8) == item)
            return ret(ctx, 1);
    ret(ctx, 0);
}
} // namespace fn_001ff338

// ===== 0x1FF380 Call1FEB08Then1FE690 (was 001ff380_Call1FEB08Then1FE690.cpp) =====
// 0x1FF380 Call1FEB08Then1FE690(a, b, c): 0x1FEB08(a, b, c), then 0x1FE690(a, b, c); returns what the second
// returns.
#include "ps2x_decomp.h"
namespace fn_001ff380 {
PS2X_DECOMP(0x1FF380, Call1FEB08Then1FE690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x1FEB08u);
    call(rdram, ctx, runtime, 0x1FE690u, {a, b, c});
    retVoid(ctx);
}
} // namespace fn_001ff380

// ===== 0x1FF3D0 AssignRef1FECD8 (was 001ff3d0_AssignRef1FECD8.cpp) =====
// 0x1FF3D0 AssignRef1FECD8(a, ref, b, c): 0x1FEC30(a, ref, b, c), 0x1FEB08(ref), 0x1FE690(ref, b, c); then, unless
// ref+0 is the shared empty one (word 0x701A70, which is then returned), 0x1FECD8(a, ref, c, 0x8000) (tail).
#include "ps2x_decomp.h"
namespace fn_001ff3d0 {
PS2X_DECOMP(0x1FF3D0, AssignRef1FECD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t a = arg(ctx, 0), ref = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3);
    call(rdram, ctx, runtime, 0x1FEC30u);
    call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    call(rdram, ctx, runtime, 0x1FE690u, {ref, b, c});
    const uint32_t empty = g.ld32(0x701A70u);
    setReg(ctx, 3, 0x700000u);
    if (g.ld32(ref) == empty)
    {
        setReg(ctx, 4, a);
        ret(ctx, empty);
        return;
    }
    call(rdram, ctx, runtime, 0x1FECD8u, {a, ref, c, 0x8000u});
    retVoid(ctx);
}
} // namespace fn_001ff3d0

// ===== 0x1FF460 NotifyAndRelease (was 001ff460_NotifyAndRelease.cpp) =====
// 0x1FF460 NotifyAndRelease(ref): h = *ref; returns 0 when h has no nodes (h+0). Otherwise, with h->busy (+0x34)
// set, calls the virtual function (vtable at obj+4, entry +0x10 {int16 delta, function at +0x14}) of each node's
// object (node+8, skipped when 0 or when its first word is 0) as fn(obj + delta, ref, obj), nodes linked by +0.
// Then clears busy and, when h->dirty (+0x30) is set, frees the unflagged nodes (0x1FF508) and clears it.
// Returns 1.
#include "ps2x_decomp.h"
namespace fn_001ff460 {
PS2X_DECOMP(0x1FF460, NotifyAndRelease, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t ref = arg(ctx, 0);
    const uint32_t handle = g.ld32(ref);
    uint32_t node = g.ld32(handle);
    if (node == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(handle + 0x34u, 1);
    for (; node != 0; node = g.ld32(node))
    {
        const uint32_t obj = g.ld32(node + 0x8u);
        setReg(ctx, 6, obj); // the game walks with the object in a2 and, once it has one, ref in a1 (both are
        if (obj == 0)        // still there for the 0x1FF508 call below when no virtual call came after)
            continue;
        setReg(ctx, 5, ref);
        if (g.ld32(obj) == 0)
            continue;
        const uint32_t vtable = g.ld32(obj + 0x4u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x10u));
        call(rdram, ctx, runtime, g.ld32(vtable + 0x14u),
             {obj + static_cast<uint32_t>(static_cast<int32_t>(delta)), ref, obj});
    }
    g.st32(g.ld32(ref) + 0x34u, 0);
    const uint32_t h = g.ld32(ref);
    if (g.ld32(h + 0x30u) != 0)
    {
        call(rdram, ctx, runtime, 0x1FF508u, {g.ld32(h)});
        g.st32(g.ld32(ref) + 0x30u, 0);
    }
    ret(ctx, 1);
}
} // namespace fn_001ff460

// ===== 0x1FF508 FreeUnflaggedNodes (was 001ff508_FreeUnflaggedNodes.cpp) =====
// 0x1FF508 FreeUnflaggedNodes(node): walks node {+0 next, +4 prev, +8 flag} by next; each node whose flag is 0 is
// unlinked (prev->next = next, next->prev = prev, for the ones that exist) and passed to 0x1FF620.
#include "ps2x_decomp.h"
namespace fn_001ff508 {
PS2X_DECOMP(0x1FF508, FreeUnflaggedNodes, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // a link may hold any address, special ones included
    for (uint32_t node = arg(ctx, 0); node != 0;)
    {
        const uint32_t flag = g.ld32(node + 8u);
        const uint32_t next = g.ld32(node);
        setReg(ctx, 2, flag);
        if (flag == 0)
        {
            const uint32_t prev = g.ld32(node + 4u);
            setReg(ctx, 2, prev);
            if (prev != 0)
                g.st32(prev, next);
            if (next != 0)
                g.st32(next + 4u, prev);
            call(rdram, ctx, runtime, 0x1FF620u, {node});
        }
        node = next;
        setReg(ctx, 4, node);
    }
    retVoid(ctx);
}
} // namespace fn_001ff508

// ===== 0x1FF580 CreatePool14_5C0134 (was 001ff580_CreatePool14_5C0134.cpp) =====
// 0x1FF580 CreatePool14_5C0134(n, b): the word at 0x5C0134 = 0x24C338(0x14, n (0x14 when 0), 0x10, b, 0, 0x40000);
// returns it.
#include "ps2x_decomp.h"
namespace fn_001ff580 {
PS2X_DECOMP(0x1FF580, CreatePool14_5C0134, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 7, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 4) != 0 ? reg64(ctx, 4) : 0x14u);
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 6, 0x10u);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0x40000u);
    call(rdram, ctx, runtime, 0x24C338u);
    g.st32(0x5C0134u, reg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_001ff580

// ===== 0x1FF5C0 Alloc_5C0134 (was 001ff5c0_Alloc_5C0134.cpp) =====
// 0x1FF5C0 Alloc_5C0134(): the count at 0x5C012C goes up by 1 (the peak at 0x5C0130 goes up by 0x20 when the count
// passes it), then returns the function pointer at 0x7310E0 called with (word at 0x5C0134, 0x40000).
#include "ps2x_decomp.h"
namespace fn_001ff5c0 {
PS2X_DECOMP(0x1FF5C0, Alloc_5C0134, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(0x5C012Cu) + 1u;
    const uint32_t peak = g.ld32(0x5C0130u);
    g.st32(0x5C012Cu, count);
    if (static_cast<int32_t>(peak) < static_cast<int32_t>(count))
        g.st32(0x5C0130u, peak + 0x20u);
    const uint32_t fn = g.ld32(0x7310E0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    call(rdram, ctx, runtime, fn, {g.ld32(0x5C0134u), 0x40000u});
    retVoid(ctx);
}
} // namespace fn_001ff5c0

// ===== 0x1FF620 Free_5C0134 (was 001ff620_Free_5C0134.cpp) =====
// 0x1FF620 Free_5C0134(p): when p is not 0: the count at 0x5C012C goes down by 1 and the function pointer at
// 0x7310E4 is called with (word at 0x5C0134, p).
#include "ps2x_decomp.h"
namespace fn_001ff620 {
PS2X_DECOMP(0x1FF620, Free_5C0134, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 5, reg64(ctx, 4));
    if (reg64(ctx, 4) != 0)
    {
        const uint32_t count = g.ld32(0x5C012Cu);
        const uint32_t fn = g.ld32(0x7310E4u);
        setReg(ctx, 4, g.ld32(0x5C0134u));
        g.st32(0x5C012Cu, count - 1u);
        setReg(ctx, 2, fn);
        setReg(ctx, 6, 0x5C0000u);
        setReg(ctx, 7, 0x5C0000u);
        call(rdram, ctx, runtime, fn);
    }
    retVoid(ctx);
}
} // namespace fn_001ff620

// ===== 0x1FF660 CreatePool38_5C0140 (was 001ff660_CreatePool38_5C0140.cpp) =====
// 0x1FF660 CreatePool38_5C0140(n, b): the word at 0x5C0140 = 0x24C338(0x38, n (10 when 0), 0x10, b, 0, 0x40000);
// returns it.
#include "ps2x_decomp.h"
namespace fn_001ff660 {
PS2X_DECOMP(0x1FF660, CreatePool38_5C0140, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 7, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 4) != 0 ? reg64(ctx, 4) : 0xAu);
    setReg(ctx, 4, 0x38u);
    setReg(ctx, 6, 0x10u);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0x40000u);
    call(rdram, ctx, runtime, 0x24C338u);
    g.st32(0x5C0140u, reg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_001ff660

// ===== 0x1FF6A0 AllocTracked (was 001ff6a0_AllocTracked.cpp) =====
// 0x1FF6A0 AllocTracked(): the count at 0x5C0138 goes up by 1 (the peak at 0x5C013C goes up by 0x40 when the count
// passes it), then returns the allocate function at 0x7310E0 called with (word at 0x5C0140, 0x40000).
#include "ps2x_decomp.h"
namespace fn_001ff6a0 {
PS2X_DECOMP(0x1FF6A0, AllocTracked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t count = ld32(rdram, 0x5C0138u) + 1u;
    const uint32_t peak = ld32(rdram, 0x5C013Cu);
    st32(rdram, 0x5C0138u, count);
    if (static_cast<int32_t>(peak) < static_cast<int32_t>(count))
        st32(rdram, 0x5C013Cu, peak + 0x40u);
    const uint32_t allocFn = ld32(rdram, 0x7310E0u);
    setReg(ctx, 2, allocFn);
    setReg(ctx, 3, 0x730000u);
    call(rdram, ctx, runtime, allocFn, {ld32(rdram, 0x5C0140u), 0x40000u, 0x5C0000u});
    retVoid(ctx);
}
} // namespace fn_001ff6a0

// ===== 0x1FF700 FreeTracked (was 001ff700_FreeTracked.cpp) =====
// 0x1FF700 FreeTracked(p): nothing for 0; otherwise the count at 0x5C0138 goes down by 1 and the free function at
// 0x7310E4 is called with (word at 0x5C0140, p).
#include "ps2x_decomp.h"
namespace fn_001ff700 {
PS2X_DECOMP(0x1FF700, FreeTracked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    setReg(ctx, 5, p);
    if (p == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t count = ld32(rdram, 0x5C0138u) - 1u;
    const uint32_t freeFn = ld32(rdram, 0x7310E4u);
    st32(rdram, 0x5C0138u, count);
    setReg(ctx, 2, freeFn);
    setReg(ctx, 3, count);
    call(rdram, ctx, runtime, freeFn, {ld32(rdram, 0x5C0140u), p, 0x5C0000u, 0x5C0000u});
    retVoid(ctx);
}
} // namespace fn_001ff700

// ===== 0x1FF740 ClearFieldAtOffset_5C0144 (was 001ff740_ClearFieldAtOffset_5C0144.cpp) =====
// 0x1FF740 ClearFieldAtOffset_5C0144(obj): the word at obj + (offset held at 0x5C0144) = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001ff740 {
PS2X_DECOMP(0x1FF740, ClearFieldAtOffset_5C0144, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = ld32(rdram, 0x5C0144u);
    st32(rdram, obj + offset, 0);
    setReg(ctx, 3, offset);
    ret(ctx, obj);
}
} // namespace fn_001ff740

// ===== 0x1FF758 CopyFieldAtOffset_5C0144 (was 001ff758_CopyFieldAtOffset_5C0144.cpp) =====
// 0x1FF758 CopyFieldAtOffset_5C0144(dst, src): with off = the word at 0x5C0144: word dst+off = word src+off;
// returns dst.
#include "ps2x_decomp.h"
namespace fn_001ff758 {
PS2X_DECOMP(0x1FF758, CopyFieldAtOffset_5C0144, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t offset = ld32(rdram, 0x5C0144u);
    const uint32_t value = ld32(rdram, src + offset);
    st32(rdram, dst + offset, value);
    setReg(ctx, 3, value);
    ret(ctx, dst);
}
} // namespace fn_001ff758

// ===== 0x1FF778 RegisterPlugin7FF (was 001ff778_RegisterPlugin7FF.cpp) =====
// 0x1FF778 RegisterPlugin7FF(): offset = 0x255E78(4, 0x7FF, ClearFieldAtOffset_5C0144, 0, CopyFieldAtOffset_5C0144)
// (a 4-byte plugin, id 0x7FF); the offset is kept at 0x5C0144. Returns 1 when it is not 0.
#include "ps2x_decomp.h"
namespace fn_001ff778 {
PS2X_DECOMP(0x1FF778, RegisterPlugin7FF, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t offset = call(rdram, ctx, runtime, 0x255E78u, {4u, 0x7FFu, 0x1FF740u, 0u, 0x1FF758u});
    st32(rdram, 0x5C0144u, offset);
    ret(ctx, offset != 0 ? 1u : 0u);
}
} // namespace fn_001ff778

// ===== 0x1FF7C0 SetFieldAtOffset_5C0144 (was 001ff7c0_SetFieldAtOffset_5C0144.cpp) =====
// 0x1FF7C0 SetFieldAtOffset_5C0144(obj, value): the word at obj + (offset held at 0x5C0144) = value. v0 is left
// holding 0x5C0000.
#include "ps2x_decomp.h"
namespace fn_001ff7c0 {
PS2X_DECOMP(0x1FF7C0, SetFieldAtOffset_5C0144, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t offset = ld32(rdram, 0x5C0144u);
    st32(rdram, arg(ctx, 0) + offset, arg(ctx, 1));
    setReg(ctx, 3, offset);
    ret(ctx, 0x5C0000u);
}
} // namespace fn_001ff7c0

// ===== 0x1FF7E0 StaticInit_1FF7E0 (was 001ff7e0_StaticInit_1FF7E0.cpp) =====
// 0x1FF7E0 StaticInit_1FF7E0(): 0x1FEE80(1, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)); the two instructions before it are dead. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_001ff7e0 {
PS2X_DECOMP(0x1FF7E0, StaticInit_1FF7E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x1FEE80u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_001ff7e0

// ===== 0x1FF800 StaticDestroy_1FEE80 (was 001ff800_StaticDestroy_1FEE80.cpp) =====
// 0x1FF800 StaticDestroy_1FEE80(): runs the file's static destructors: 0x1FEE80(0, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)).
#include "ps2x_decomp.h"
namespace fn_001ff800 {
PS2X_DECOMP(0x1FF800, StaticDestroy_1FEE80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FEE80u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001ff800

// ===== 0x1FF820 BroadcastMessageFromStream (was 001ff820_BroadcastMessageFromStream.cpp) =====
// 0x1FF820 BroadcastMessageFromStream(record, stream): reads the record's message name (size at +4) from the stream
// into a buffer from 0x2023C0(size, 2) (0x24D518 = read), makes a message ref on the stack (0x1FEF98 init,
// 0x1FE690(&ref, name, 0) look up); when the ref's handle is not the null one (word 0x701A70) and has listeners,
// 0x1FF460(&{handle, 0}) notifies them. Then 0x1FEB08(&ref), frees the buffer (0x2022E0) and destroys the ref
// (0x1FEFB0(&ref, 2)).
#include "ps2x_decomp.h"
namespace fn_001ff820 {
PS2X_DECOMP(0x1FF820, BroadcastMessageFromStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t record = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t ref = frame.at(0x0), notify = frame.at(0x10);
    const uint32_t name = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(record + 0x4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, name, g.ld32(record + 0x4u)});
    call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    call(rdram, ctx, runtime, 0x1FE690u, {ref, name, 0u});
    const uint32_t handle = ld32(rdram, ref);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        st32(rdram, notify + 0x0u, handle);
        st32(rdram, notify + 0x4u, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {notify});
    }
    call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    call(rdram, ctx, runtime, 0x2022E0u, {name});
    call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2u});
    retVoid(ctx);
}
} // namespace fn_001ff820

// ===== 0x1FF8D8 Call200148_712 (was 001ff8d8_Call200148_712.cpp) =====
// 0x1FF8D8 Call200148_712(): 0x200148(0x712, 0x1FF820).
#include "ps2x_decomp.h"
namespace fn_001ff8d8 {
PS2X_DECOMP(0x1FF8D8, Call200148_712, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x200148u, {0x712u, 0x1FF820u});
    retVoid(ctx);
}
} // namespace fn_001ff8d8

// ===== 0x1FF908 ResetPool_702C98 (was 001ff908_ResetPool_702C98.cpp) =====
// 0x1FF908 ResetPool_702C98(): pool = {+0 block, +4 count} at 0x702C98. When the count is set: 0x200258(pool, word block+4), then
// the block is emptied (block+8 = block, block+4 = 0, block+0xC = block; each with block read again) and the count
// cleared. Then block+0 = the list head at 0x338298 and the head = block. Returns 0x338290.
#include "ps2x_decomp.h"
namespace fn_001ff908 {
PS2X_DECOMP(0x1FF908, ResetPool_702C98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t pool = 0x702C98u;
    const uint32_t count = g.ld32(pool + 4u);
    setReg(ctx, 2, g.ld32(pool));
    if (count != 0)
    {
        call(rdram, ctx, runtime, 0x200258u, {pool, g.ld32(g.ld32(pool) + 4u)});
        uint32_t block = g.ld32(pool);
        g.st32(block + 8u, block);
        g.st32(g.ld32(pool) + 4u, 0);
        block = g.ld32(pool);
        g.st32(block + 0xCu, block);
        g.st32(pool + 4u, 0);
    }
    const uint32_t block = g.ld32(pool);
    const uint32_t head = g.ld32(0x338298u);
    g.st32(block, head);
    g.st32(0x338298u, block);
    setReg(ctx, 3, head);
    setReg(ctx, 4, block);
    ret(ctx, 0x338290u);
}
} // namespace fn_001ff908

// ===== 0x1FF980 ReadMapChunks_1FF980 (was 001ff980_ReadMapChunks_1FF980.cpp) =====
// 0x1FF980 ReadMapChunks(stream): reads chunks until the stream ends (StreamAtEnd). The chunk handler map at
// 0x702C98 is set up on first use (guard 0x702CB8; InitMapHeader, destructor 0x1FF908 registered with atexit). For
// each chunk its header goes in map+0xC (ReadChunkHeaderInfo); a pending ref at 0x702D10 that is not the empty ref
// 0x701A70 and is live is notified (NotifyAndRelease on a {ref, 0} pair); the chunk's handler is looked up
// (MapFind(&found, map, header)): found, its +0x14 callback(header, stream) reads it, else the chunk is skipped
// (StreamSkip24D880(stream, size +0x10)). Then 0x203F88(stream, 0) and FindAndClear8_203F88(stream). Returns the
// first of those.
#include "ps2x_decomp.h"
namespace fn_001ff980 {
PS2X_DECOMP(0x1FF980, ReadMapChunks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    constexpr uint32_t kMap = 0x702C98u, kGuard = 0x702CB8u, kPending = 0x702D10u, kEmptyRef = 0x701A70u;
    const Frame frame(ctx, 0x80);
    const uint32_t pair = frame.at(0), found = frame.at(0), end = frame.at(0x10);

    if (g.ld32(kGuard) == 0)
    {
        call(rdram, ctx, runtime, 0x2000B0u, {kMap}); // InitMapHeader
        g.st32(kGuard, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1FF908u}); // atexit
    }
    const uint32_t header = kMap + 0xCu;
    while (call(rdram, ctx, runtime, 0x206068u, {stream}) == 0) // StreamAtEnd
    {
        call(rdram, ctx, runtime, 0x249F48u, {stream, header}); // ReadChunkHeaderInfo
        const uint32_t pending = g.ld32(kPending);
        if (pending != g.ld32(kEmptyRef) && g.ld32(pending) != 0)
        {
            g.st32(pair, pending);
            g.st32(pair + 4u, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {pair}); // NotifyAndRelease
        }
        call(rdram, ctx, runtime, 0x1FFB50u, {found, kMap, header}); // MapFind
        const uint32_t mapEnd = g.ld32(kMap);
        const uint32_t handler = g.ld32(found);
        g.st32(end, mapEnd);
        if (handler != mapEnd)
        {
            const uint32_t fn = g.ld32(handler + 0x14u);
            setReg(ctx, 2, fn);
            setReg(ctx, 3, handler);
            call(rdram, ctx, runtime, fn, {header, stream});
        }
        else
            call(rdram, ctx, runtime, 0x24D880u, {stream, g.ld32(kMap + 0x10u)}); // StreamSkip24D880
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x203F88u, {stream, 0u});
    call(rdram, ctx, runtime, 0x204C98u, {stream}); // FindAndClear8_203F88
    ret(ctx, result);
}
} // namespace fn_001ff980

// ===== 0x1FFAA0 RegisterReader7FF (was 001ffaa0_RegisterReader7FF.cpp) =====
// 0x1FFAA0 RegisterReader7FF(): puts {0x7FF, 0x2001E8 (ReadIntoTempBuffer)} into the function-local static map at
// 0x702C98 (guard 0x702CB8; set up on first use with 0x2000B0, destructor 0x1FF908 via atexit 0x314EB8) unless
// key 0x7FF is already there (lookup 0x1FFB50, insert 0x1FFF48), like MapInsert_702C98. Returns the header when
// it was there, else the insert's result.
#include "ps2x_decomp.h"
namespace fn_001ffaa0 {
PS2X_DECOMP(0x1FFAA0, RegisterReader7FF, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kMap = 0x702C98u, kGuard = 0x702CB8u, kKey = 0x7FFu, kReader = 0x2001E8u;
    Frame frame(ctx, 0x90);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16); // s0
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    st32(rdram, frame.at(0x40), kKey);
    if (g.ld32(kGuard) == 0)
    {
        call(rdram, ctx, runtime, 0x2000B0u, {kMap});
        g.st32(kGuard, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1FF908u});
    }
    call(rdram, ctx, runtime, 0x1FFB50u, {frame.at(0x0), kMap, frame.at(0x40)});
    const uint32_t header = g.ld32(kMap);
    st32(rdram, frame.at(0x10), header);
    if (ld32(rdram, frame.at(0x0)) != header)
    {
        ret(ctx, header);
        return;
    }
    st32(rdram, frame.at(0x34), kReader);
    st32(rdram, frame.at(0x30), ld32(rdram, frame.at(0x40)));
    call(rdram, ctx, runtime, 0x1FFF48u, {frame.at(0x20), kMap, frame.at(0x30)});
    retVoid(ctx);
}
} // namespace fn_001ffaa0

// ===== 0x1FFB50 MapFind (was 001ffb50_MapFind.cpp) =====
// 0x1FFB50 MapFind(out, map, key): std::map<unsigned, ...>::find: the tree's header is *map (root at header->+4);
// nodes: left +8, right +0xC, key +0x10. *out = the node with key *key, or the header (end()). Returns out.
#include "ps2x_decomp.h"
namespace fn_001ffb50 {
PS2X_DECOMP(0x1FFB50, MapFind, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), map = arg(ctx, 1), keyp = arg(ctx, 2);
    uint32_t best = g.ld32(map); // lower bound so far: the header
    uint32_t n = g.ld32(best + 4);
    if (n != 0)
    {
        const uint32_t key = g.ld32(keyp);
        while (n != 0)
            if (g.ld32(n + 0x10) < key)
                n = g.ld32(n + 0xC);
            else
            {
                best = n;
                n = g.ld32(n + 8);
            }
    }
    const uint32_t end = g.ld32(map);
    g.st32(out, best != end && !(g.ld32(keyp) < g.ld32(best + 0x10)) ? best : end);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001ffb50

// ===== 0x1FFBB8 RbTreeInsertUint_1FFBB8 (was 001ffbb8_RbTreeInsertUint_1FFBB8.cpp) =====
// 0x1FFBB8 RbTreeInsertUint(result, tree, x, y, value): std::_Rb_tree<unsigned, ...>::_M_insert, the same as
// 0x1FD930 but for a map keyed by unsigned words (compared directly). The new node (24 bytes: colour, parent, left, right, the 8-byte
// value) comes from the node allocator's free list at 0x338290 + 8, else 0x1DA4D8. It goes left of y when y is the
// header, x is set or the key sorts before y's, else right, keeping the header's leftmost / rightmost up to date;
// then the red-black rebalance (_Rb_tree_rebalance, with both rotations) runs inline. The node count goes up and
// the result iterator points at the new node. Returns result.
#include "ps2x_decomp.h"
namespace fn_001ffbb8 {
PS2X_DECOMP(0x1FFBB8, RbTreeInsertUint, ps2x_decomp::Calls)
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
        insertLeft = g.ld32(value) < g.ld32(y + kValue); // key < key of y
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
} // namespace fn_001ffbb8

// ===== 0x1FFF48 InsertUnique_1FFF48 (was 001fff48_InsertUnique_1FFF48.cpp) =====
// 0x1FFF48 InsertUnique(result, tree, key): a red-black tree map's insert_unique by a 32-bit key (unsigned, node
// +0x10; header +0 colour, +4 root / parent, +8 leftmost / left, +0xC right). It finds the parent y for the key; if
// the node before the place (y, or y's predecessor when the key went left and y isn't the first node) has a smaller
// key, the key is new: inserted with 0x1FFBB8(&it, tree, 0, y, key), result = {it, 1}. Otherwise result = {that
// node, 0}. The iterator lives on the stack. Returns result.
#include "ps2x_decomp.h"
namespace fn_001fff48 {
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
} // namespace fn_001fff48

// ===== 0x2000B0 InitMapHeader (was 002000b0_InitMapHeader.cpp) =====
// 0x2000B0 InitMapHeader(map): map {+0 header, +4 size 0, +8 byte 0}; the 0x18-byte header node comes from the free
// list at 0x338290+8 (or 0x1DA4D8(0x18) when that is empty) and is set to {+0 0, +4 0, +8 itself, +0xC itself}.
// The header is re-read from the map for every store, as the game does. Returns map.
#include "ps2x_decomp.h"
namespace fn_002000b0 {
PS2X_DECOMP(0x2000B0, InitMapHeader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t map = arg(ctx, 0);
    constexpr uint32_t kNodePool = 0x338290u;
    g.st32(map + 0x0u, 0);
    uint32_t header = g.ld32(kNodePool + 0x8u);
    if (header == 0)
        header = call(rdram, ctx, runtime, 0x1DA4D8u, {0x18u, kNodePool}); // (a1 still holds the pool)
    else
        g.st32(kNodePool + 0x8u, g.ld32(header));
    g.st32(map + 0x0u, header);
    g.st8(map + 0x8u, 0);
    g.st32(map + 0x4u, 0);
    g.st32(header + 0x0u, 0);
    g.st32(g.ld32(map) + 0x4u, 0);
    const uint32_t h1 = g.ld32(map);
    g.st32(h1 + 0x8u, h1);
    const uint32_t h2 = g.ld32(map);
    g.st32(h2 + 0xCu, h2);
    ret(ctx, map);
}
} // namespace fn_002000b0

// ===== 0x200148 MapInsert_702C98 (was 00200148_MapInsert_702C98.cpp) =====
// 0x200148 MapInsert_702C98(key, value): the function-local static map at 0x702C98 (guard 0x702CB8) is set up on
// first use (0x2000B0, destructor 0x1FF908 registered with atexit 0x314EB8). Looks key up with
// 0x1FFB50(&it, map, &key); only when it is not there (iterator == header) the pair {key, value} is inserted with
// 0x1FFF48(&result, map, &pair), whose result is returned; otherwise returns the header.
#include "ps2x_decomp.h"
namespace fn_00200148 {
PS2X_DECOMP(0x200148, MapInsert_702C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t key = arg(ctx, 0), value = arg(ctx, 1);
    constexpr uint32_t kMap = 0x702C98u, kGuard = 0x702CB8u;
    Frame frame(ctx, 0x90);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16); // s0
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    g.st32(frame.at(0x40), key);
    if (g.ld32(kGuard) == 0)
    {
        call(rdram, ctx, runtime, 0x2000B0u, {kMap});
        g.st32(kGuard, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1FF908u});
    }
    call(rdram, ctx, runtime, 0x1FFB50u, {frame.at(0x0), kMap, frame.at(0x40)});
    const uint32_t header = g.ld32(kMap);
    g.st32(frame.at(0x10), header);
    if (g.ld32(frame.at(0x0)) != header)
    {
        ret(ctx, header);
        return;
    }
    g.st32(frame.at(0x34), value);
    g.st32(frame.at(0x30), g.ld32(frame.at(0x40)));
    call(rdram, ctx, runtime, 0x1FFF48u, {frame.at(0x20), kMap, frame.at(0x30)});
    retVoid(ctx);
}
} // namespace fn_00200148

// ===== 0x2001E8 ReadIntoTempBuffer (was 002001e8_ReadIntoTempBuffer.cpp) =====
// 0x2001E8 ReadIntoTempBuffer(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate the size kept at obj+4),
// 0x24D518(stream, buf, word obj+4), then operator delete(buf) (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_002001e8 {
PS2X_DECOMP(0x2001E8, ReadIntoTempBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {ld32(rdram, obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, ld32(rdram, obj + 4u)});
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
} // namespace fn_002001e8

// ===== 0x200258 FreeTreeTo338298b (was 00200258_FreeTreeTo338298b.cpp) =====
// 0x200258 FreeTreeTo338298b(ctxArg, node): the same code as 0x1FE238, recursing into itself.
#include "ps2x_decomp.h"
namespace fn_00200258 {
PS2X_DECOMP(0x200258, FreeTreeTo338298b, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    uint32_t n = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
        return retVoid(ctx);
    do
    {
        setReg64(ctx, 4, a0);
        call(rdram, ctx, runtime, 0x200258u, {static_cast<uint32_t>(a0), g.ld32(n + 0xCu)});
        const uint32_t head = g.ld32(0x338298u);
        const uint32_t next = g.ld32(n + 8u);
        g.st32(n, head);
        g.st32(0x338298u, n);
        setReg(ctx, 2, head);
        n = next;
    } while (n != 0);
    retVoid(ctx);
}
} // namespace fn_00200258

// ===== 0x2002C8 UpdateAll_702CC0 (was 002002c8_UpdateAll_702CC0.cpp) =====
// 0x2002C8 UpdateAll_702CC0(): runs 0x19C810() and 0x1D9CE0(), sets up the function-local static list at 0x702CC0
// (guard 0x702CD0; {+0 count, +4 head, +8 tail, +0xC vtable 0x6A3800}, destructor 0x200948 via atexit 0x314EB8) on
// first use, then calls every item's virtual function (vtable at item+0x14, entry +0x10 {int16 delta, function at
// +0x14}) along the links {+0 item, +4 next}. Returns the last call's result, or the list's address.
#include "ps2x_decomp.h"
namespace fn_002002c8 {
PS2X_DECOMP(0x2002C8, UpdateAll_702CC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    constexpr uint32_t kList = 0x702CC0u, kGuard = 0x702CD0u;
    call(rdram, ctx, runtime, 0x19C810u, {});
    call(rdram, ctx, runtime, 0x1D9CE0u, {});
    setReg(ctx, 6, 0x700000u); // the game keeps the guard's base in a2
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0xCu, 0x6A3800u);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x4u, 0);
        setReg(ctx, 3, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x200948u, kList});
    }
    uint32_t result = kList;
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(link + 0x4u))
    {
        const uint32_t item = g.ld32(link);
        const uint32_t vtable = g.ld32(item + 0x14u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x10u));
        result = call(rdram, ctx, runtime, g.ld32(vtable + 0x14u),
                      {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), item});
    }
    ret(ctx, result);
}
} // namespace fn_002002c8

// ===== 0x200368 FindHandler_702CC0 (was 00200368_FindHandler_702CC0.cpp) =====
// 0x200368 FindHandler_702CC0(key, id): sets up the function-local static list at 0x702CC0 (guard 0x702CD0;
// {+0 count, +4 head, +8 tail, +0xC vtable 0x6A3800}, destructor 0x200948 via atexit 0x314EB8) on first use, then
// returns the first item (links {+0 item, +4 next}) whose id (+0x10) is 0 or id and for which
// 0x200680(item, key, 0) finds a match; 0 when none does.
#include "ps2x_decomp.h"
namespace fn_00200368 {
PS2X_DECOMP(0x200368, FindHandler_702CC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), id = arg(ctx, 1);
    constexpr uint32_t kList = 0x702CC0u, kGuard = 0x702CD0u;
    setReg(ctx, 6, 0x700000u); // the game keeps the guard's base in a2
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0xCu, 0x6A3800u);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x4u, 0);
        setReg(ctx, 3, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x200948u, kList});
    }
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(link + 0x4u))
    {
        const uint32_t item = g.ld32(link);
        const uint32_t itemId = g.ld32(item + 0x10u);
        if (itemId != 0 && itemId != id)
            continue;
        if (call(rdram, ctx, runtime, 0x200680u, {item, key, 0u}) != 0)
        {
            ret(ctx, g.ld32(link));
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00200368

// ===== 0x200430 DestroyItemSet_200430 (was 00200430_DestroyItemSet_200430.cpp) =====
// 0x200430 DestroyItemSet(set, flags): a set's destructor. Sets its vtable (+0x14 = 0x6A3818), takes the set's
// link out of the static set list (0x702CC0: count, head, tail, vtable; set up on first use with atexit 0x200948,
// flag 0x702CD0), then for each link of its own list (+0: count, head, tail; links {item, next, prev}) destroys a
// live item (refs +4 non-zero; vtable +0x10, slot +8 / +0xC, flag 3) and unlinks and frees the first link holding
// it. With the list's vtable set (+0xC = 0x6A3848) whatever links are left are freed, and with flags & 1 the set
// itself (OperatorDelete 0x2022E0). Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_00200430 {
PS2X_DECOMP(0x200430, DestroyItemSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const int saves[4][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {19, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    // takes a link {value, next, prev} out of a list {count, head, tail}, frees it and drops the count
    const auto unlinkAndFree = [&](uint32_t list, uint32_t a) {
        const uint32_t prev = g.ld32(a + 8u);
        if (prev == 0)
            g.st32(list + 4u, g.ld32(a + 4u));
        else
            g.st32(prev + 4u, g.ld32(a + 4u));
        const uint32_t next = g.ld32(a + 4u);
        if (next == 0)
            g.st32(list + 8u, g.ld32(a + 8u));
        else
            g.st32(next + 8u, g.ld32(a + 8u));
        call(rdram, ctx, runtime, 0x2022E0u, {a}); // OperatorDelete
        g.st32(list, g.ld32(list) - 1u);
    };
    // the first link from the head whose value is v, or 0
    const auto find = [&](uint32_t list, uint32_t v) {
        uint32_t a = g.ld32(list + 4u);
        while (a != 0 && g.ld32(a) != v)
            a = g.ld32(a + 4u);
        return a;
    };

    g.st32(set + 0x14u, 0x6A3818u);
    g.st32(frame.at(0), set);
    const uint32_t statics = 0x702CC0u;
    if (g.ld32(0x702CD0u) == 0)
    {
        g.st32(0x702CD0u, 1u);
        g.st32(statics + 8u, 0u);
        g.st32(statics + 0xCu, 0x6A3800u); // the list's vtable
        g.st32(statics, 0u);
        g.st32(statics + 4u, 0u);
        setReg(ctx, 5, statics);
        call(rdram, ctx, runtime, 0x314EB8u, {0x200948u}); // atexit
    }
    if (const uint32_t a = find(statics, g.ld32(frame.at(0))))
        unlinkAndFree(statics, a);

    for (uint32_t link = g.ld32(set + 4u); link != 0;)
    {
        const uint32_t item = g.ld32(link);
        if (g.ld32(item + 4u) != 0 && item != 0)
        {
            const uint32_t vt = g.ld32(item + 0x10u);
            const uint32_t adj = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
            call(rdram, ctx, runtime, g.ld32(vt + 0xCu), {adj, 3u, item}); // virtual deleting destructor
        }
        const uint32_t next = g.ld32(link + 4u);
        if (const uint32_t a = find(set, g.ld32(link)))
            unlinkAndFree(set, a);
        link = next;
    }

    uint32_t v0 = 0x6A3848u;
    g.st32(set + 0xCu, 0x6A3848u);
    while (g.ld32(set + 4u) != 0)
    {
        unlinkAndFree(set, g.ld32(set + 4u));
        v0 = g.ld32(set + 4u);
    }
    if ((flags & 1u) != 0)
        v0 = call(rdram, ctx, runtime, 0x2022E0u, {set});
    ret(ctx, v0);
}
} // namespace fn_00200430

// ===== 0x200680 FindItemByNameAndValue (was 00200680_FindItemByNameAndValue.cpp) =====
// 0x200680 FindItemByNameAndValue(owner, name, value): walks owner's links (from owner+4: {+0 item, +4 next}); for
// each item its virtual name getter (vtable at item+0x10, entry +0x18 {int16 delta, function at +0x1C}) is asked;
// an item without a name, or one whose name matches (compare function at 0x7310B0, strcmp) when value is 0 or its
// virtual value getter (entry +0x20, function at +0x24) returns value, is returned. 0 when none is.
#include "ps2x_decomp.h"
namespace fn_00200680 {
PS2X_DECOMP(0x200680, FindItemByNameAndValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1), value = arg(ctx, 2);
    constexpr uint32_t kCompareFn = 0x7310B0u;
    auto virtualCall = [&](uint32_t item, uint32_t entry)
    {
        const uint32_t vtable = g.ld32(item + 0x10u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + entry));
        return call(rdram, ctx, runtime, g.ld32(vtable + entry + 0x4u),
                    {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), item});
    };
    for (uint32_t link = g.ld32(owner + 0x4u); link != 0; link = g.ld32(link + 0x4u))
    {
        const uint32_t itemName = virtualCall(g.ld32(link), 0x18u);
        if (itemName != 0)
        {
            if (call(rdram, ctx, runtime, g.ld32(kCompareFn), {itemName, name}) != 0)
                continue;
            if (value != 0 && virtualCall(g.ld32(link), 0x20u) != value)
                continue;
        }
        ret(ctx, g.ld32(link));
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_00200680

// ===== 0x200748 CloneModelFromChunk_200748 (was 00200748_CloneModelFromChunk_200748.cpp) =====
// 0x200748 CloneModelFromChunk(source, parentFrame): the model entry for the source (FindFree_1FC700, then
// FindByKey16(.., &kind, 0, 0)) is copied by its kind name (the compare at 0x73108C + 0x24, 0 = same): 0x6A3630
// an atomic clone (AtomicClone255558); 0x6A3640 a clump clone (RpClumpClone) whose single atomic is taken out
// (RpClumpForAllAtomics with 0x200DE8 into a stack word) before the clump is destroyed (0x2557E0; a clump of two
// or more atomics gives nothing). An atomic without a frame gets a new identity frame (NewImageObject,
// RwFrameSetIdentity, RpAtomicSetFrame); with a parent frame it is attached to it (SetFieldAtOffset_5C0144).
// Returns the atomic or 0.
#include "ps2x_decomp.h"
namespace fn_00200748 {
PS2X_DECOMP(0x200748, CloneModelFromChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), parent = arg(ctx, 1);
    constexpr uint32_t kStrings = 0x73108Cu;
    const Frame frame(ctx, 0x60);
    const uint32_t kind = frame.at(0), single = frame.at(4);

    const uint32_t chunk = call(rdram, ctx, runtime, 0x1FE2A8u, {source}); // FindFree_1FC700
    const uint32_t entry = call(rdram, ctx, runtime, 0x2018F0u, {chunk, kind, 0u, 0u}); // FindByKey16
    uint32_t atomic = 0;
    if (call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {0x6A3630u, g.ld32(kind)}) == 0)
        atomic = call(rdram, ctx, runtime, 0x255558u, {g.ld32(entry + 0x18u)}); // AtomicClone255558
    else if (call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {0x6A3640u, g.ld32(kind)}) == 0)
    {
        const uint32_t clump = call(rdram, ctx, runtime, 0x255658u, {g.ld32(entry + 0x18u)}); // RpClumpClone
        const int32_t atomics = static_cast<int32_t>(call(rdram, ctx, runtime, 0x255098u, {clump})); // RpClumpGetNumAtomics
        if (atomics < 2)
        {
            g.st32(single, 0);
            call(rdram, ctx, runtime, 0x255168u, {clump, 0x200DE8u, single}); // RpClumpForAllAtomics
            atomic = g.ld32(single);
        }
        else
            setReg(ctx, 5, 0x200000u);
        call(rdram, ctx, runtime, 0x2557E0u, {clump}); // destroys the clump
    }
    if (atomic == 0)
        return ret(ctx, 0);
    if (g.ld32(atomic + 4u) == 0)
    {
        const uint32_t f = call(rdram, ctx, runtime, 0x226248u, {}); // NewImageObject
        call(rdram, ctx, runtime, 0x226810u, {f}); // RwFrameSetIdentity
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, f}); // RpAtomicSetFrame
    }
    if (parent != 0)
        call(rdram, ctx, runtime, 0x1FF7C0u, {atomic, parent}); // SetFieldAtOffset_5C0144
    ret(ctx, atomic);
}
} // namespace fn_00200748

// ===== 0x200888 DoNothing_200888 (was 00200888_DoNothing_200888.cpp) =====
// 0x200888 DoNothing_200888(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_00200888 {
PS2X_DECOMP(0x200888, DoNothing_200888, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_00200888

// ===== 0x200890 DoNothing_200890 (was 00200890_DoNothing_200890.cpp) =====
// 0x200890 DoNothing_200890(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_00200890 {
PS2X_DECOMP(0x200890, DoNothing_200890, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_00200890
