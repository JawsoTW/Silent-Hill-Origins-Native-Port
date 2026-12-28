// Hand-written game functions 0x203A40 to 0x2065F8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x203A40 CloneHolder_203A40
//   0x203C68 RemoveNamedItems_203C68
//   0x203DD0 FindChildByName
//   0x203EA8 FindChildByName10
//   0x203F88 FindOrAddHolder_203F88
//   0x204108 PurgeHolders_204108
//   0x2042F0 AddOnce_702CF8
//   0x2043B0 DestroyHolders_2043B0
//   0x204530 FindByName_702CE0
//   0x2045F0 StaticInitDestroy_702CF8
//   0x2046B0 Dtor_6A3C48
//   0x204708 ReturnZero_204708
//   0x204710 GetWord4_204710
//   0x204718 Check13BE90ThenLoad
//   0x204780 ReleaseBuffersAndChild
//   0x2047D0 DestroyList_702CE0
//   0x204868 ReplaceBuffer206D58
//   0x2048C0 AddHandler_6A3C80
//   0x204970 IncCountChain20
//   0x2049A0 DecCountChain20
//   0x2049D0 NewTrackedEntry_2049D0
//   0x204AD0 Nothing_204AD0
//   0x204AD8 AttachObject_204AD8
//   0x204BE8 AddHandlerToTarget
//   0x204C98 FindAndClear8_203F88
//   0x204CC0 Release1FE170AndNext
//   0x204D00 ReturnZero_204D00
//   0x204D08 Dtor_204D08
//   0x204D38 Dtor_6A3C80
//   0x204D90 ReturnOne_204D90
//   0x204D98 GetWord4_204D98
//   0x204DA0 ReturnZero_204DA0
//   0x204DA8 Call201820On4
//   0x204DD0 StaticInit_2045F0
//   0x204DF0 StaticDestroy_2045F0
//   0x204E10 InitStreamItem_204E10
//   0x204FC8 FindNamedEntry_204FC8
//   0x205110 OpenFile_205110
//   0x2052A8 LoadFile_2052A8
//   0x2053E8 LoadFileToBuffer
//   0x2054D8 ProcessPendingEntry_702D18
//   0x2055D0 StaticInitDestroy_702D18
//   0x2056C8 GetStatic_735570
//   0x205728 SetHandler28To6A3EB8
//   0x205740 DestroyStreamItem_205740
//   0x205870 FindItemByName
//   0x2058F8 Reset702D28_1FE690
//   0x205950 FindOrLoadPackage
//   0x205A10 LoadNamedItem_205A10
//   0x205B10 CreateNamedEntry_6A3F00
//   0x205BF8 DestroyEntryByName
//   0x205CE0 SetString_5C028C
//   0x205D50 SetTable702D28
//   0x205D68 GetOrDefault_702D28
//   0x205D98 Call313F10_6A3EA8
//   0x205DC8 BackslashToSlash
//   0x205E08 FileExists
//   0x205ED0 FindFileId
//   0x205F68 Call24D518Product
//   0x205F98 RegisterAndRefresh
//   0x206020 Global5C0294_206020
//   0x206030 Call2052A8With1
//   0x206058 Global5C0290_206058
//   0x206068 StreamAtEnd
//   0x206100 GetValueByKind
//   0x206178 AddNamedEntry_702D18
//   0x206238 DestroyList_735570
//   0x2062D0 SetVtable28AndCall205740
//   0x2062F8 Dtor_6A3F00
//   0x206358 Dtor_6A3EE8
//   0x206408 Dtor_6A3ED0
//   0x2064B8 StaticInit_2055D0
//   0x2064D8 StaticDestroy_2055D0
//   0x2064F8 OpenBufferStream_2064F8
//   0x2065F8 GetWord2014Of1C

// ===== 0x203A40 CloneHolder_203A40 (was 00203a40_CloneHolder_203A40.cpp) =====
// 0x203A40 CloneHolder(src, filter, arg, kind, callback, data): a new tracked holder (NewTrackedEntry 0x2049D0)
// copying src's name (+4) and taking kind (+0) and src (+0x20). The filter is kept only if the global check at
// 0x7310BC passes it. Each item linked from src +0x10 that its own test (vtable +0x10 / +0x14) does not skip is
// cloned (vtable +0x20 / +0x24, with the filter and the kind); a clone gets the item's 16 bytes at +0x20 of what
// vtable +0x18 / +0x1C answers, a 12-byte record (vtable 0x6A3C48) linked at the end of the holder's list (+0xC),
// the holder (+4), then arg through its own vtable (+0x30: +0x18 / +0x1C), the callback, and +0x10 / +0x14. The
// holder's count chain is bumped (0x204970). Returns the holder.
#include "ps2x_decomp.h"
namespace fn_00203a40 {
PS2X_DECOMP(0x203A40, CloneHolder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), arg2 = arg(ctx, 2), kind = arg(ctx, 3);
    const uint32_t callback = arg(ctx, 4), data = arg(ctx, 5);
    uint32_t filter = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{17, 0x80}, {18, 0x70}, {21, 0x40}, {22, 0x30}, {23, 0x20},
                             {30, 0x10}, {16, 0x90}, {19, 0x60}, {20, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // a virtual call: the object's vtable at vtOff, this adjusted by the slot's halfword, the function after it
    const auto vcall = [&](uint32_t obj, uint32_t vtOff, uint32_t slot, std::initializer_list<uint32_t> rest) {
        const uint32_t vt = g.ld32(obj + vtOff);
        const uint32_t adj = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + slot))));
        setReg(ctx, 4, adj);
        int n = 5;
        for (uint32_t a : rest)
            setReg(ctx, n++, a);
        return call(rdram, ctx, runtime, g.ld32(vt + slot + 4u), {});
    };

    const uint32_t h = call(rdram, ctx, runtime, 0x2049D0u, {0u}); // NewTrackedEntry
    const uint32_t name = g.ld32(src + 4u);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(h + 4u)}); // OperatorDelete
    g.st32(h + 4u, 0u);
    if (name != 0)
        g.st32(h + 4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0u})); // DuplicateString
    g.st32(h, kind);
    g.st32(h + 0x20u, src);
    uint32_t link = g.ld32(src + 0x10u);
    if (filter != 0 && call(rdram, ctx, runtime, g.ld32(0x7310BCu), {filter}) == 0)
        filter = 0;
    const uint32_t records = h + 0xCu; // count, head, tail
    for (; link != 0; link = g.ld32(link + 4u))
    {
        const uint32_t item = g.ld32(link);
        if (vcall(item, 0, 0x10u, {item}) != 0) // skipped
            continue;
        const uint32_t clone = vcall(g.ld32(link), 0, 0x20u, {filter, g.ld32(h), g.ld32(link)});
        if (clone == 0)
            continue;
        const uint32_t from = vcall(g.ld32(link), 0, 0x18u, {g.ld32(link)});
        const uint64_t w0 = g.ldu64(from + 0x20u), w1 = g.ldu64(from + 0x28u);
        g.stu64(clone + 0x20u, w0);
        g.stu64(clone + 0x28u, w1);
        setReg64(ctx, 6, w1); // the second copy word is still in a2
        const uint32_t rec = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
        g.st32(rec + 4u, clone);
        g.st32(rec + 8u, 0u);
        g.st32(rec, 0x6A3C48u); // the record's vtable
        g.st32(clone + 4u, h);
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        g.st32(node, rec);
        const uint32_t tail = g.ld32(records + 8u);
        g.st32(node + 4u, 0u);
        g.st32(node + 8u, tail);
        if (g.ld32(records + 8u) != 0)
            g.st32(g.ld32(records + 8u) + 4u, node);
        if (g.ld32(records + 4u) == 0)
            g.st32(records + 4u, node);
        g.st32(records + 8u, node);
        g.st32(h + 0xCu, g.ld32(h + 0xCu) + 1u);
        if (arg2 != 0)
            vcall(clone, 0x30u, 0x18u, {arg2});
        if (callback != 0)
            call(rdram, ctx, runtime, callback, {clone, data});
        vcall(clone, 0x30u, 0x10u, {arg2});
    }
    call(rdram, ctx, runtime, 0x204970u, {h}); // IncCountChain20
    ret(ctx, h);
}
} // namespace fn_00203a40

// ===== 0x203C68 RemoveNamedItems_203C68 (was 00203c68_RemoveNamedItems_203C68.cpp) =====
// 0x203C68 RemoveNamedItems(obj, name): goes through obj's item list (+0xC: {+0 count, +4 first, +8 last}, nodes
// {+0 item, +4 next, +8 prev}). An item whose first virtual (+0x10 / +0x14) answers 0 and whose second (+0x18 /
// +0x1C) gives something with a name (+0xC) that the compare at 0x7310B8 says differs from name (non-zero) is
// taken out: the first node holding it is unlinked and freed (count - 1), and the item gets its deleting
// destructor (+8 / +0xC, flags 3). The virtuals are called on the item moved by the vtable's 16-bit offset.
// Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_00203c68 {
PS2X_DECOMP(0x203C68, RemoveNamedItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{20, 0x20}, {16, 0x60}, {17, 0x50}, {18, 0x40}, {19, 0x30}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    if (name == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t list = obj + 0xCu;
    uint32_t v0 = list;
    // a virtual call: vtable +off holds the 16-bit this adjustment, +off+4 the function
    const auto virt = [&](uint32_t item, uint32_t off, std::initializer_list<uint32_t> more) {
        const uint32_t vt = g.ld32(item);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + off)));
        const uint32_t fn = g.ld32(vt + off + 4u);
        setReg(ctx, 3, vt);
        if (more.size() == 0)
            return call(rdram, ctx, runtime, fn, {self});
        return call(rdram, ctx, runtime, fn, {self, *more.begin()});
    };

    for (uint32_t node = g.ld32(list + 4u); node != 0;)
    {
        const uint32_t item = g.ld32(node);
        v0 = virt(item, 0x10u, {});
        if (v0 != 0)
        {
            node = g.ld32(node + 4u);
            continue;
        }
        v0 = virt(item, 0x18u, {});
        const uint32_t itemName = g.ld32(v0 + 0xCu);
        setReg(ctx, 5, itemName);
        if (itemName == 0)
        {
            node = g.ld32(node + 4u);
            continue;
        }
        v0 = call(rdram, ctx, runtime, g.ld32(0x7310B8u), {name, itemName});
        if (v0 == 0)
        {
            node = g.ld32(node + 4u);
            continue;
        }

        const uint32_t next = g.ld32(node + 4u);
        uint32_t found = g.ld32(list + 4u);
        if (found != 0)
        {
            const uint32_t want = g.ld32(node);
            setReg(ctx, 3, want);
            for (;;)
            {
                v0 = g.ld32(found);
                if (v0 == want)
                    break;
                found = g.ld32(found + 4u);
                if (found == 0)
                    break;
            }
        }
        if (found != 0)
        {
            const uint32_t prev = g.ld32(found + 8u), after = g.ld32(found + 4u);
            if (prev == 0)
                g.st32(list + 4u, after);
            else
                g.st32(prev + 4u, after);
            const uint32_t after2 = g.ld32(found + 4u), prev2 = g.ld32(found + 8u);
            if (after2 == 0)
                g.st32(list + 8u, prev2);
            else
                g.st32(after2 + 8u, prev2);
            call(rdram, ctx, runtime, 0x2022E0u, {found}); // OperatorDelete
            v0 = g.ld32(list) - 1u;
            g.st32(list, v0);
        }
        if (item != 0)
        {
            setReg(ctx, 5, 3u);
            v0 = virt(item, 8u, {3u}); // deleting destructor
        }
        node = next;
    }
    ret(ctx, v0);
}
} // namespace fn_00203c68

// ===== 0x203DD0 FindChildByName (was 00203dd0_FindChildByName.cpp) =====
// 0x203DD0 FindChildByName(node, name): searches node's first child (+0x20) recursively, then node's own list of
// links {item, next} at +0x10: an item whose virtual method at vtable +0x14 (this adjusted by the short at +0x10)
// returns 1 is asked for its entry through vtable +0x1C (adjust +0x18), and an entry whose name (+0x14) equals name
// (0x317258 = strcmp) is the result. Returns the entry or 0.
#include "ps2x_decomp.h"
namespace fn_00203dd0 {
PS2X_DECOMP(0x203DD0, FindChildByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), name = arg(ctx, 1);
    uint32_t found = 0;
    const uint32_t child = g.ld32(node + 0x20u);
    if (child != 0)
        found = call(rdram, ctx, runtime, 0x203DD0u, {child});
    if (found == 0)
    {
        for (uint32_t link = g.ld32(node + 0x10u); link != 0; link = g.ld32(link + 0x4u))
        {
            const uint32_t item = g.ld32(link);
            const uint32_t vtable = g.ld32(item);
            const uint32_t isEntry = call(rdram, ctx, runtime, g.ld32(vtable + 0x14u),
                                          {item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x10u))), item});
            if (isEntry == 1)
            {
                const uint32_t again = g.ld32(link); // the game reads the link's item again
                const uint32_t vt = g.ld32(again);
                const uint32_t entry = call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
                                            {again + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))), again});
                if (entry != 0 && call(rdram, ctx, runtime, 0x317258u, {g.ld32(entry + 0x14u), name}) == 0)
                    found = entry;
            }
            if (found != 0)
                break;
        }
    }
    ret(ctx, found);
}
} // namespace fn_00203dd0

// ===== 0x203EA8 FindChildByName10 (was 00203ea8_FindChildByName10.cpp) =====
// 0x203EA8 FindChildByName10(node, name): searches node's first child (+0x20) recursively, then node's own list of
// links {item, next} at +0x10: an item whose virtual method at vtable +0x14 (this adjusted by the short at +0x10)
// returns 1 is asked for its entry through vtable +0x1C (adjust +0x18), and an entry whose name (+0x10) is set and equals name
// (0x317258 = strcmp) is the result. Returns the entry or 0.
#include "ps2x_decomp.h"
namespace fn_00203ea8 {
PS2X_DECOMP(0x203EA8, FindChildByName10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), name = arg(ctx, 1);
    uint32_t found = 0;
    const uint32_t child = g.ld32(node + 0x20u);
    if (child != 0)
        found = call(rdram, ctx, runtime, 0x203EA8u, {child});
    if (found == 0)
    {
        for (uint32_t link = g.ld32(node + 0x10u); link != 0; link = g.ld32(link + 0x4u))
        {
            const uint32_t item = g.ld32(link);
            const uint32_t vtable = g.ld32(item);
            const uint32_t isEntry = call(rdram, ctx, runtime, g.ld32(vtable + 0x14u),
                                          {item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x10u))), item});
            if (isEntry == 1)
            {
                const uint32_t again = g.ld32(link); // the game reads the link's item again
                const uint32_t vt = g.ld32(again);
                const uint32_t entry = call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
                                            {again + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))), again});
                if (entry != 0 && g.ld32(entry + 0x10u) != 0 &&
                    call(rdram, ctx, runtime, 0x317258u, {g.ld32(entry + 0x10u), name}) == 0)
                    found = entry;
            }
            if (found != 0)
                break;
        }
    }
    ret(ctx, found);
}
} // namespace fn_00203ea8

// ===== 0x203F88 FindOrAddHolder_203F88 (was 00203f88_FindOrAddHolder_203F88.cpp) =====
// 0x203F88 FindOrAddHolder(key, create): the holder for key in the global holder list (0x702CE0: {+0 count, +4
// first, +8 last, +0xC vtable 0x696A30}, nodes {+0 holder, +4 next, +8 prev}; set up once, flag 0x702CF0, with
// atexit(0x2047D0)). Not found and create set: a new 0x28-byte holder (0x2023C0(0x28, 2): +8 key, an empty list at
// +0xC with vtable 0x696A48, the rest 0) goes at the front of the list (node 0x202160(0xC)). Returns the holder or 0.
#include "ps2x_decomp.h"
namespace fn_00203f88 {
PS2X_DECOMP(0x203F88, FindOrAddHolder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), create = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t list = 0x702CE0u, ready = 0x702CF0u;
    const auto setUp = [&] {
        if (g.ld32(ready) != 0)
            return;
        g.st32(list + 8u, 0u);
        g.st32(list + 0xCu, 0x696A30u);
        g.st32(ready, 1u);
        g.st32(list, 0u);
        g.st32(list + 4u, 0u);
        call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u, 1u}); // atexit
    };

    setUp();
    for (uint32_t node = g.ld32(list + 4u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t holder = g.ld32(node);
        if (g.ld32(holder + 8u) == key)
            return ret(ctx, holder);
    }
    if (create == 0)
        return ret(ctx, 0u);

    const uint32_t holder = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
    g.st32(holder + 8u, key);
    g.st32(holder, 0u);
    g.st32(holder + 4u, 0u);
    g.st32(holder + 0x18u, 0x696A48u);
    g.st32(holder + 0xCu, 0u);
    g.st32(holder + 0x14u, 0u);
    g.st32(holder + 0x10u, 0u);
    g.st32(holder + 0x1Cu, 0u);
    g.st32(holder + 0x20u, 0u);
    g.st32(holder + 0x24u, 0u);
    setUp();
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t first = g.ld32(list + 4u);
    g.st32(node, holder);
    g.st32(node + 8u, 0u);
    g.st32(node + 4u, first);
    if (first != 0)
        g.st32(first + 8u, node);
    if (g.ld32(list + 8u) == 0)
        g.st32(list + 8u, node);
    g.st32(list + 4u, node);
    g.st32(list, g.ld32(list) + 1u);
    ret(ctx, holder);
}
} // namespace fn_00203f88

// ===== 0x204108 PurgeHolders_204108 (was 00204108_PurgeHolders_204108.cpp) =====
// 0x204108 PurgeHolders(force): after DestroyHolders, frees every holder in the static holder list (0x702CE0:
// count, head, tail, list vtable; set up on first use with atexit 0x2047D0, flag 0x702CF0) that is not kept (+0x24)
// and, unless forced, has no users (+0x1C): its destructor 0x203758, its buffer (+4), every record of its own list
// (+0xC, unlinked one by one from the head) and the holder itself. Passes repeat until one frees nothing. Then
// walks the list to its end. Returns 0.
#include "ps2x_decomp.h"
namespace fn_00204108 {
PS2X_DECOMP(0x204108, PurgeHolders, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t force = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{21, 0x40}, {30, 0x10}, {20, 0x50}, {23, 0x20}, {16, 0x90},
                             {17, 0x80}, {18, 0x70}, {19, 0x60}, {22, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t list = 0x702CE0u, ready = 0x702CF0u;
    const auto setUp = [&]() {
        g.st32(list + 0xCu, 0x696A30u); // the list's vtable
        g.st32(ready, 1u);
        g.st32(list, 0u);
        g.st32(list + 4u, 0u);
        g.st32(list + 8u, 0u);
        call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u}); // atexit
    };
    call(rdram, ctx, runtime, 0x2043B0u, {force}); // DestroyHolders
    bool freed;
    do
    {
        freed = false;
        if (g.ld32(ready) == 0)
            setUp();
        for (uint32_t link = g.ld32(list + 4u); link != 0;)
        {
            const uint32_t holder = g.ld32(link);
            link = g.ld32(link + 4u);
            if (g.ld32(holder + 0x24u) != 0) // kept
                continue;
            if (force == 0 && static_cast<int32_t>(g.ld32(holder + 0x1Cu)) > 0) // in use
                continue;
            freed = true;
            if (holder == 0)
                continue;
            call(rdram, ctx, runtime, 0x203758u, {holder});
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(holder + 4u)}); // OperatorDelete
            const uint32_t records = holder + 0xCu; // count, head, tail, vtable
            g.st32(records + 0xCu, 0x696A48u);
            while (g.ld32(records + 4u) != 0)
            {
                const uint32_t r = g.ld32(records + 4u);
                const uint32_t prev = g.ld32(r + 8u), next = g.ld32(r + 4u);
                if (prev == 0)
                    g.st32(records + 4u, next);
                else
                    g.st32(prev + 4u, next);
                const uint32_t next2 = g.ld32(r + 4u), prev2 = g.ld32(r + 8u);
                if (next2 == 0)
                    g.st32(records + 8u, prev2);
                else
                    g.st32(next2 + 8u, prev2);
                call(rdram, ctx, runtime, 0x2022E0u, {r});
                g.st32(records, g.ld32(records) - 1u);
            }
            call(rdram, ctx, runtime, 0x2022E0u, {holder});
        }
    } while (freed);
    if (g.ld32(ready) == 0)
    {
        setReg(ctx, 5, list);
        setUp();
    }
    for (uint32_t at = g.ld32(list + 4u); at != 0;)
        at = g.ld32(at + 4u);
    ret(ctx, 0u);
}
} // namespace fn_00204108

// ===== 0x2042F0 AddOnce_702CF8 (was 002042f0_AddOnce_702CF8.cpp) =====
// 0x2042F0 AddOnce_702CF8(owner): item = owner+4's object; when that object's +0x24 is set, returns it. Otherwise
// adds item to the list at 0x702CF8 {+0 count, +4 head, +8 tail} (12-byte links {+0 item, +4 next, +8 prev} from
// 0x202160) unless it is already there; returns item when it was, else the new count.
#include "ps2x_decomp.h"
namespace fn_002042f0 {
PS2X_DECOMP(0x2042F0, AddOnce_702CF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x702CF8u;
    const uint32_t item = g.ld32(arg(ctx, 0) + 0x4u);
    if (const uint32_t busy = g.ld32(item + 0x24u))
    {
        ret(ctx, busy);
        return;
    }
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(link + 0x4u))
        if (g.ld32(link) == item)
        {
            ret(ctx, item);
            return;
        }
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t tail = g.ld32(kList + 0x8u);
    g.st32(link + 0x0u, item);
    g.st32(link + 0x8u, tail);
    g.st32(link + 0x4u, 0);
    if (tail != 0)
        g.st32(tail + 0x4u, link);
    if (g.ld32(kList + 0x4u) == 0)
        g.st32(kList + 0x4u, link);
    g.st32(kList + 0x8u, link);
    const uint32_t count = g.ld32(kList + 0x0u) + 1u;
    g.st32(kList + 0x0u, count);
    ret(ctx, count);
}
} // namespace fn_002042f0

// ===== 0x2043B0 DestroyHolders_2043B0 (was 002043b0_DestroyHolders_2043B0.cpp) =====
// 0x2043B0 DestroyHolders(): for each holder in the global list at 0x702CF8 ({+0 count, +4 first, +8 last}, nodes
// {+0 holder, +4 next, +8 prev}): its use count (+0x1C) drops, its object (+0x20) loses a count
// (DecCountChain20_2049A0), and the holder is torn down (0x203758, its +4 block freed, its list at +0xC gets the
// vtable 0x696A48 and is emptied node by node) and freed. Then the global list is emptied the same way. Returns 0.
#include "ps2x_decomp.h"
namespace fn_002043b0 {
PS2X_DECOMP(0x2043B0, DestroyHolders, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);

    // unlinks and frees the first node of a {count, first, last} list until it is empty
    const auto empty = [&](uint32_t list) {
        while (g.ld32(list + 4u) != 0)
        {
            const uint32_t node = g.ld32(list + 4u);
            const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
            if (prev == 0)
                g.st32(list + 4u, next);
            else
                g.st32(prev + 4u, next);
            const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
            if (next2 == 0)
                g.st32(list + 8u, prev2);
            else
                g.st32(next2 + 8u, prev2);
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
            g.st32(list, g.ld32(list) - 1u);
        }
    };

    const uint32_t holders = 0x702CF8u;
    for (uint32_t node = g.ld32(holders + 4u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t h = g.ld32(node);
        g.st32(h + 0x1Cu, g.ld32(h + 0x1Cu) - 1u);
        const uint32_t object = g.ld32(h + 0x20u);
        if (object != 0)
            call(rdram, ctx, runtime, 0x2049A0u, {object}); // DecCountChain20_2049A0
        const uint32_t holder = g.ld32(node);
        if (holder == 0)
            continue;
        call(rdram, ctx, runtime, 0x203758u, {holder});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(holder + 4u)}); // OperatorDelete
        g.st32(holder + 0x18u, 0x696A48u);
        empty(holder + 0xCu);
        call(rdram, ctx, runtime, 0x2022E0u, {holder});
    }
    empty(holders);
    ret(ctx, 0u);
}
} // namespace fn_002043b0

// ===== 0x204530 FindByName_702CE0 (was 00204530_FindByName_702CE0.cpp) =====
// 0x204530 FindByName_702CE0(name): sets up the function-local static list at 0x702CE0 (guard 0x702CF0;
// {+0 count, +4 head, +8 tail, +0xC vtable 0x696A30}, destructor 0x2047D0 via atexit 0x314EB8) on first use, then
// returns the first item (links {+0 item, +4 next}) whose name (item+4, when set) compares equal with
// 0x317258(name, itemName) (strcmp); 0 when none does.
#include "ps2x_decomp.h"
namespace fn_00204530 {
PS2X_DECOMP(0x204530, FindByName_702CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    constexpr uint32_t kList = 0x702CE0u, kGuard = 0x702CF0u;
    setReg(ctx, 6, 0x700000u); // the game keeps the guard's base in a2
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0xCu, 0x696A30u);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x4u, 0);
        setReg(ctx, 3, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u, kList});
    }
    uint32_t found = 0;
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0 && found == 0;)
    {
        const uint32_t itemName = g.ld32(g.ld32(link) + 0x4u);
        if (itemName != 0 && call(rdram, ctx, runtime, 0x317258u, {name, itemName}) == 0)
            found = g.ld32(link);
        link = g.ld32(link + 0x4u);
    }
    ret(ctx, found);
}
} // namespace fn_00204530

// ===== 0x2045F0 StaticInitDestroy_702CF8 (was 002045f0_StaticInitDestroy_702CF8.cpp) =====
// 0x2045F0 StaticInitDestroy_702CF8(initialize, priority): gcc's __static_initialization_and_destruction_0 for the
// static list at 0x702CF8 {+0 count, +4 head, +8 tail, +0xC vtable 0x696A30}: only for priority 0xFFFF; it either
// sets the list up empty or destroys it (unlinks and frees, with 0x2022E0, every 12-byte link {+0 item, +4 next,
// +8 prev}, the link's fields re-read for the second half, as in DestroyList_702CE0). v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_002045f0 {
PS2X_DECOMP(0x2045F0, StaticInitDestroy_702CF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x702CF8u, kVtable = 0x696A30u;
    if (arg(ctx, 1) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (arg(ctx, 0) != 0)
    {
        g.st32(kList + 0xCu, kVtable);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0x4u, 0);
        ret(ctx, 0x700000u);
        return;
    }
    g.st32(kList + 0xCu, kVtable);
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(kList + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList + 0x0u, g.ld32(kList + 0x0u) - 1u);
    }
    ret(ctx, 0);
}
} // namespace fn_002045f0

// ===== 0x2046B0 Dtor_6A3C48 (was 002046b0_Dtor_6A3C48.cpp) =====
// 0x2046B0 Dtor_6A3C48(obj, flags): destructor: vtable (word at obj) = 0x6A3C48, ReleaseBuffersAndChild(obj)
// (0x204780), then the base vtable 0x6A3CB8; obj is freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_002046b0 {
PS2X_DECOMP(0x2046B0, Dtor_6A3C48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const bool freeIt = (arg(ctx, 1) & 1u) != 0;
    st32(rdram, obj, 0x6A3C48u);
    call(rdram, ctx, runtime, 0x204780u, {obj});
    st32(rdram, obj, 0x6A3CB8u);
    setReg(ctx, 2, 0x6A3CB8u);
    if (freeIt)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_002046b0

// ===== 0x204708 ReturnZero_204708 (was 00204708_ReturnZero_204708.cpp) =====
// 0x204708 ReturnZero_204708(): returns 0.
#include "ps2x_decomp.h"
namespace fn_00204708 {
PS2X_DECOMP(0x204708, ReturnZero_204708, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
} // namespace fn_00204708

// ===== 0x204710 GetWord4_204710 (was 00204710_GetWord4_204710.cpp) =====
// 0x204710 GetWord4_204710(obj): the word at obj+4.
#include "ps2x_decomp.h"
namespace fn_00204710 {
PS2X_DECOMP(0x204710, GetWord4_204710, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, ld32(rdram, arg(ctx, 0) + 4u));
}
} // namespace fn_00204710

// ===== 0x204718 Check13BE90ThenLoad (was 00204718_Check13BE90ThenLoad.cpp) =====
// 0x204718 Check13BE90ThenLoad(obj, a, b): 0 when 0x13BE90(a, word obj+8) is non-zero; otherwise
// 0x1FDE98(b, word (word obj+4)+0, word obj+8).
#include "ps2x_decomp.h"
namespace fn_00204718 {
PS2X_DECOMP(0x204718, Check13BE90ThenLoad, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const Guest g{rdram, ctx, runtime}; // obj+4 may point at a special address (the game reads those as the runtime does)
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (a callee's pointer may land in it)
    st<uint64_t>(rdram, frame.at(0x0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16); // s2, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0
    if (call(rdram, ctx, runtime, 0x13BE90u, {a, g.ld32(obj + 8u)}) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x1FDE98u,
                                 {b, g.ld32(g.ld32(obj + 4u)), g.ld32(obj + 8u)});
    ret(ctx, result);
}
} // namespace fn_00204718

// ===== 0x204780 ReleaseBuffersAndChild (was 00204780_ReleaseBuffersAndChild.cpp) =====
// 0x204780 ReleaseBuffersAndChild(obj): operator delete(word obj+8) (0x2022E0), obj+8 = 0; when obj+4 holds a child,
// its virtual deleting destructor runs (vtable at child+0x30, entry +8: {delta (int16), function at +0xC}, called
// with (child + delta, 3)); obj+4 = 0.
#include "ps2x_decomp.h"
namespace fn_00204780 {
PS2X_DECOMP(0x204780, ReleaseBuffersAndChild, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {ld32(rdram, obj + 8u)});
    const uint32_t child = ld32(rdram, obj + 4u);
    st32(rdram, obj + 8u, 0);
    setReg(ctx, 6, child);
    if (child != 0)
    {
        const uint32_t vtable = ld32(rdram, child + 0x30u);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 8u));
        const uint32_t fn = ld32(rdram, vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {child + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
    }
    st32(rdram, obj + 4u, 0);
    retVoid(ctx);
}
} // namespace fn_00204780

// ===== 0x2047D0 DestroyList_702CE0 (was 002047d0_DestroyList_702CE0.cpp) =====
// 0x2047D0 DestroyList_702CE0(): destructor of the static list at 0x702CE0 {+0 count, +4 head, +8 tail, +0xC vtable}: sets
// the vtable to 0x696A30, then unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the
// head, counting down. The link's fields are re-read for the second half of the unlink, as the game does.
#include "ps2x_decomp.h"
namespace fn_002047d0 {
PS2X_DECOMP(0x2047D0, DestroyList_702CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    constexpr uint32_t kList = 0x702CE0u;
    g.st32(kList + 0xCu, 0x696A30u);
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(kList + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList + 0x0u, g.ld32(kList + 0x0u) - 1u);
    }
    ret(ctx, 0);
}
} // namespace fn_002047d0

// ===== 0x204868 ReplaceBuffer206D58 (was 00204868_ReplaceBuffer206D58.cpp) =====
// 0x204868 ReplaceBuffer206D58(obj, source): operator delete(word obj+4) (0x2022E0), obj+4 = 0; when source is not
// 0, obj+4 = 0x206D58(source, 0).
#include "ps2x_decomp.h"
namespace fn_00204868 {
PS2X_DECOMP(0x204868, ReplaceBuffer206D58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), source = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x2022E0u, {ld32(rdram, obj + 4u)});
    st32(rdram, obj + 4u, 0);
    if (source != 0)
        st32(rdram, obj + 4u, call(rdram, ctx, runtime, 0x206D58u, {source, 0u}));
    retVoid(ctx);
}
} // namespace fn_00204868

// ===== 0x2048C0 AddHandler_6A3C80 (was 002048c0_AddHandler_6A3C80.cpp) =====
// 0x2048C0 AddHandler_6A3C80(owner, data): a new 8-byte handler {+0 vtable 0x6A3C80, +4 data} from 0x2023C0(8, 2)
// is appended, in a new 12-byte link {+0 handler, +4 next, +8 prev} from 0x202160, to the list at owner+0xC
// {+0 count, +4 head, +8 tail}. Returns the new count.
#include "ps2x_decomp.h"
namespace fn_002048c0 {
PS2X_DECOMP(0x2048C0, AddHandler_6A3C80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t owner = arg(ctx, 0), data = arg(ctx, 1);
    const uint32_t list = owner + 0xCu;
    const uint32_t handler = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    g.st32(handler + 0x4u, data);
    g.st32(handler + 0x0u, 0x6A3C80u);
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link + 0x0u, handler);
    const uint32_t tail = g.ld32(list + 0x8u);
    g.st32(link + 0x4u, 0);
    g.st32(link + 0x8u, tail);
    if (const uint32_t last = g.ld32(list + 0x8u))
        g.st32(last + 0x4u, link);
    if (g.ld32(list + 0x4u) == 0)
        g.st32(list + 0x4u, link);
    g.st32(list + 0x8u, link);
    const uint32_t count = g.ld32(owner + 0xCu) + 1u;
    g.st32(owner + 0xCu, count);
    ret(ctx, count);
}
} // namespace fn_002048c0

// ===== 0x204970 IncCountChain20 (was 00204970_IncCountChain20.cpp) =====
// 0x204970 IncCountChain20(obj): obj+0x1C += 1, then the same for the object at obj+0x20 (recursively) if set.
// Returns the last count written.
#include "ps2x_decomp.h"
namespace fn_00204970 {
PS2X_DECOMP(0x204970, IncCountChain20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0x1Cu) + 1u;
    const uint32_t next = g.ld32(obj + 0x20u);
    g.st32(obj + 0x1Cu, n);
    setReg(ctx, 2, n);
    if (next != 0)
        call(rdram, ctx, runtime, 0x204970u, {next});
    retVoid(ctx);
}
} // namespace fn_00204970

// ===== 0x2049A0 DecCountChain20 (was 002049a0_DecCountChain20.cpp) =====
// 0x2049A0 DecCountChain20(obj): obj+0x1C -= 1, then the same for the object at obj+0x20 (recursively) if set.
#include "ps2x_decomp.h"
namespace fn_002049a0 {
PS2X_DECOMP(0x2049A0, DecCountChain20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0x1Cu) - 1u;
    const uint32_t next = g.ld32(obj + 0x20u);
    g.st32(obj + 0x1Cu, n);
    setReg(ctx, 2, n);
    if (next != 0)
        call(rdram, ctx, runtime, 0x2049A0u, {next});
    retVoid(ctx);
}
} // namespace fn_002049a0

// ===== 0x2049D0 NewTrackedEntry_2049D0 (was 002049d0_NewTrackedEntry_2049D0.cpp) =====
// 0x2049D0 NewTrackedEntry(owner): a new 0x28-byte entry {+8 owner, +0x18 vtable 0x696A48, the rest 0}
// (0x2023C0(0x28, 2)) put at the front of the global entry list at 0x702CE0 {+0 count, +4 first, +8 last, +0xC
// vtable} through a 0x202160(0xC) link {+0 entry, +4 next, +8 prev}. The list is set up on first use (guard
// 0x702CF0; vtable 0x696A30; its destructor 0x2047D0 registered with atexit). Returns the entry.
#include "ps2x_decomp.h"
namespace fn_002049d0 {
PS2X_DECOMP(0x2049D0, NewTrackedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    constexpr uint32_t kList = 0x702CE0u, kGuard = 0x702CF0u;
    const Frame frame(ctx, 0x40);

    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
    g.st32(entry + 0x8u, owner);
    g.st32(entry + 0x0u, 0);
    g.st32(entry + 0x4u, 0);
    g.st32(entry + 0x18u, 0x696A48u);
    g.st32(entry + 0xCu, 0);
    g.st32(entry + 0x14u, 0);
    g.st32(entry + 0x10u, 0);
    g.st32(entry + 0x1Cu, 0);
    g.st32(entry + 0x20u, 0);
    g.st32(entry + 0x24u, 0);
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 8u, 0);
        g.st32(kList + 0xCu, 0x696A30u);
        g.st32(kList + 0u, 0);
        setReg(ctx, 2, 0x696A30u);
        setReg(ctx, 3, 1);
        setReg(ctx, 6, 0x700000u);
        call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u, kList}); // atexit
        g.st32(kList + 4u, 0);
    }
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t first = g.ld32(kList + 4u);
    g.st32(link + 0u, entry);
    g.st32(link + 8u, 0);
    g.st32(link + 4u, first);
    if (first != 0)
        g.st32(first + 8u, link);
    if (g.ld32(kList + 8u) == 0)
        g.st32(kList + 8u, link);
    g.st32(kList + 4u, link);
    g.st32(kList, g.ld32(kList) + 1u);
    ret(ctx, entry);
}
} // namespace fn_002049d0

// ===== 0x204AD0 Nothing_204AD0 (was 00204ad0_Nothing_204AD0.cpp) =====
// 0x204AD0 Nothing_204AD0(): does nothing.
#include "ps2x_decomp.h"
namespace fn_00204ad0 {
PS2X_DECOMP(0x204AD0, Nothing_204AD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00204ad0

// ===== 0x204AD8 AttachObject_204AD8 (was 00204ad8_AttachObject_204AD8.cpp) =====
// 0x204AD8 AttachObject(owner, object, chunks, header16): gives the object a holder (0x203F88(owner, 1), kept at
// object+4), copies the 16-byte header to object+0x20, and adds to the holder's list (+0xC {count, first, last};
// 0x202160(0xC) link at the end) a new 0xC-byte record {vtable 0x6A3C48, object, DuplicateChunks(chunks) or 0}.
// Then the object's own +0x30 vtable's +0x14 callback(object + delta (+0x10), chunks). Returns the holder.
#include "ps2x_decomp.h"
namespace fn_00204ad8 {
PS2X_DECOMP(0x204AD8, AttachObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), object = arg(ctx, 1), chunks = arg(ctx, 2), header = arg(ctx, 3);
    const Frame frame(ctx, 0x60);

    const uint32_t holder = call(rdram, ctx, runtime, 0x203F88u, {owner, 1u});
    g.stu64(object + 0x20u, g.ldu64(header));
    g.stu64(object + 0x28u, g.ldu64(header + 8u));
    const uint32_t record = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    g.st32(record + 4u, object);
    g.st32(record + 8u, 0);
    g.st32(record + 0u, 0x6A3C48u);
    g.st32(object + 4u, holder);
    if (chunks != 0)
        g.st32(record + 8u, call(rdram, ctx, runtime, 0x1FC3C8u, {chunks})); // DuplicateChunks
    const uint32_t list = holder + 0xCu;
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link + 0u, record);
    g.st32(link + 4u, 0);
    g.st32(link + 8u, g.ld32(list + 8u));
    if (g.ld32(list + 8u) != 0)
        g.st32(g.ld32(list + 8u) + 4u, link);
    if (g.ld32(list + 4u) == 0)
        g.st32(list + 4u, link);
    g.st32(list + 8u, link);
    g.st32(holder + 0xCu, g.ld32(holder + 0xCu) + 1u);
    const uint32_t vtable = g.ld32(object + 0x30u);
    const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x10u));
    const uint32_t fn = g.ld32(vtable + 0x14u);
    setReg(ctx, 2, fn);
    setReg(ctx, 3, vtable);
    call(rdram, ctx, runtime, fn, {object + static_cast<uint32_t>(static_cast<int32_t>(delta)), chunks});
    ret(ctx, holder);
}
} // namespace fn_00204ad8

// ===== 0x204BE8 AddHandlerToTarget (was 00204be8_AddHandlerToTarget.cpp) =====
// 0x204BE8 AddHandlerToTarget(key, data): target = 0x203F88(key, 1) (find or create); a new 8-byte handler
// {+0 vtable 0x6A3C80, +4 data} from 0x2023C0(8, 2) is appended, in a new 12-byte link {+0 handler, +4 next,
// +8 prev} from 0x202160, to the target's list at +0xC {+0 count, +4 head, +8 tail}. Returns the target.
#include "ps2x_decomp.h"
namespace fn_00204be8 {
PS2X_DECOMP(0x204BE8, AddHandlerToTarget, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t data = arg(ctx, 1);
    const uint32_t target = call(rdram, ctx, runtime, 0x203F88u, {arg(ctx, 0), 1u});
    const uint32_t list = target + 0xCu;
    const uint32_t handler = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    g.st32(handler + 0x4u, data);
    g.st32(handler + 0x0u, 0x6A3C80u);
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link + 0x0u, handler);
    const uint32_t tail = g.ld32(list + 0x8u);
    g.st32(link + 0x4u, 0);
    g.st32(link + 0x8u, tail);
    if (const uint32_t last = g.ld32(list + 0x8u))
        g.st32(last + 0x4u, link);
    if (g.ld32(list + 0x4u) == 0)
        g.st32(list + 0x4u, link);
    g.st32(list + 0x8u, link);
    g.st32(target + 0xCu, g.ld32(target + 0xCu) + 1u);
    ret(ctx, target);
}
} // namespace fn_00204be8

// ===== 0x204C98 FindAndClear8_203F88 (was 00204c98_FindAndClear8_203F88.cpp) =====
// 0x204C98 FindAndClear8_203F88(a): e = 0x203F88(a, 0); when e is not 0, e+8 = 0. Returns e.
#include "ps2x_decomp.h"
namespace fn_00204c98 {
PS2X_DECOMP(0x204C98, FindAndClear8_203F88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x203F88u);
    const uint32_t e = reg(ctx, 2);
    if (reg64(ctx, 2) != 0)
        g.st32(e + 8u, 0);
    retVoid(ctx);
}
} // namespace fn_00204c98

// ===== 0x204CC0 Release1FE170AndNext (was 00204cc0_Release1FE170AndNext.cpp) =====
// 0x204CC0 Release1FE170AndNext(obj): 0x1FE170(word obj+0); then, when obj+4 is set, 0x203948(word obj+4, obj).
#include "ps2x_decomp.h"
namespace fn_00204cc0 {
PS2X_DECOMP(0x204CC0, Release1FE170AndNext, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FE170u, {ld32(rdram, obj)});
    const uint32_t next = ld32(rdram, obj + 4u);
    setReg(ctx, 4, next);
    if (next != 0)
        call(rdram, ctx, runtime, 0x203948u, {next, obj});
    retVoid(ctx);
}
} // namespace fn_00204cc0

// ===== 0x204D00 ReturnZero_204D00 (was 00204d00_ReturnZero_204D00.cpp) =====
// 0x204D00 ReturnZero_204D00(): returns 0.
#include "ps2x_decomp.h"
namespace fn_00204d00 {
PS2X_DECOMP(0x204D00, ReturnZero_204D00, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
} // namespace fn_00204d00

// ===== 0x204D08 Dtor_204D08 (was 00204d08_Dtor_204D08.cpp) =====
// 0x204D08 Dtor_204D08(obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A3CB8; obj is
// freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_00204d08 {
PS2X_DECOMP(0x204D08, Dtor_204D08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0), 0x6A3CB8u);
    setReg(ctx, 2, 0x6A3CB8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00204d08

// ===== 0x204D38 Dtor_6A3C80 (was 00204d38_Dtor_6A3C80.cpp) =====
// 0x204D38 Dtor_6A3C80(obj, flags): destructor: vtable (word at obj) = 0x6A3C80, 0x204DA8(obj), then the base vtable
// 0x6A3CB8; obj is freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_00204d38 {
PS2X_DECOMP(0x204D38, Dtor_6A3C80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const bool freeIt = (arg(ctx, 1) & 1u) != 0;
    st32(rdram, obj, 0x6A3C80u);
    call(rdram, ctx, runtime, 0x204DA8u, {obj});
    st32(rdram, obj, 0x6A3CB8u);
    setReg(ctx, 2, 0x6A3CB8u);
    if (freeIt)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00204d38

// ===== 0x204D90 ReturnOne_204D90 (was 00204d90_ReturnOne_204D90.cpp) =====
// 0x204D90 ReturnOne_204D90(): returns 1.
#include "ps2x_decomp.h"
namespace fn_00204d90 {
PS2X_DECOMP(0x204D90, ReturnOne_204D90, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 1);
}
} // namespace fn_00204d90

// ===== 0x204D98 GetWord4_204D98 (was 00204d98_GetWord4_204D98.cpp) =====
// 0x204D98 GetWord4_204D98(obj): the word at obj+4.
#include "ps2x_decomp.h"
namespace fn_00204d98 {
PS2X_DECOMP(0x204D98, GetWord4_204D98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, ld32(rdram, arg(ctx, 0) + 4u));
}
} // namespace fn_00204d98

// ===== 0x204DA0 ReturnZero_204DA0 (was 00204da0_ReturnZero_204DA0.cpp) =====
// 0x204DA0 ReturnZero_204DA0(): returns 0.
#include "ps2x_decomp.h"
namespace fn_00204da0 {
PS2X_DECOMP(0x204DA0, ReturnZero_204DA0, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
} // namespace fn_00204da0

// ===== 0x204DA8 Call201820On4 (was 00204da8_Call201820On4.cpp) =====
// 0x204DA8 Call201820On4(obj): 0x201820(obj+4, 0) when obj+4 is not 0.
#include "ps2x_decomp.h"
namespace fn_00204da8 {
PS2X_DECOMP(0x204DA8, Call201820On4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 4u);
    setReg(ctx, 4, p);
    if (p != 0)
        call(rdram, ctx, runtime, 0x201820u, {p, 0u});
    retVoid(ctx);
}
} // namespace fn_00204da8

// ===== 0x204DD0 StaticInit_2045F0 (was 00204dd0_StaticInit_2045F0.cpp) =====
// 0x204DD0 StaticInit_2045F0(): runs the file's static constructors: 0x2045F0(1, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)).
#include "ps2x_decomp.h"
namespace fn_00204dd0 {
PS2X_DECOMP(0x204DD0, StaticInit_2045F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2045F0u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00204dd0

// ===== 0x204DF0 StaticDestroy_2045F0 (was 00204df0_StaticDestroy_2045F0.cpp) =====
// 0x204DF0 StaticDestroy_2045F0(): runs the file's static destructors: 0x2045F0(0, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)).
#include "ps2x_decomp.h"
namespace fn_00204df0 {
PS2X_DECOMP(0x204DF0, StaticDestroy_2045F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2045F0u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00204df0

// ===== 0x204E10 InitStreamItem_204E10 (was 00204e10_InitStreamItem_204E10.cpp) =====
// 0x204E10 InitStreamItem(item, name, stream): sets up a stream item: its stream (+0x20), a copy of its name
// (+0x1C), and with a stream, its 0x14-byte header, the 16-byte entries (+4 of them, into +0x14) and the data block
// (+0x10 bytes, into +0x18) read in. Stream kinds 1 and 2 read through Call24D518Product and skip from the inner
// stream's (+0xC) position (+0x10), keeping its +0 in +0x24; kind 3 reads straight (RwStreamRead 0x24D518) and
// skips from its own position (+0xC), keeping its +0x10. Then the item is linked at the head of the static item
// list (GetStatic_735570). Returns the list's new count, or the name copy with no stream.
#include "ps2x_decomp.h"
namespace fn_00204e10 {
PS2X_DECOMP(0x204E10, InitStreamItem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), name = arg(ctx, 1), stream = arg(ctx, 2);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    g.st32(item + 0x20u, stream);
    const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {name, 0u}); // DuplicateString
    g.st32(item + 0x1Cu, copy);
    g.st32(item + 0x14u, 0u);
    g.st32(item + 0x18u, 0u);
    if (g.ld32(item + 0x20u) == 0)
        return ret(ctx, copy);

    const uint32_t s = g.ld32(item + 0x20u);
    const int32_t kind = static_cast<int32_t>(g.ld32(s));
    if (kind == 1 || kind == 2)
    {
        const uint32_t inner = g.ld32(s + 0xCu);
        call(rdram, ctx, runtime, 0x205F68u, {s, item, 0x14u, 1u}); // the header
        const uint32_t entries = call(rdram, ctx, runtime, 0x202490u, {g.ld32(item + 4u) << 4, 2u});
        g.st32(item + 0x14u, entries);
        call(rdram, ctx, runtime, 0x205F68u, {g.ld32(item + 0x20u), entries, 0x10u, g.ld32(item + 4u)});
        g.st32(item + 0x18u, call(rdram, ctx, runtime, 0x202490u, {g.ld32(item + 0x10u), 2u}));
        call(rdram, ctx, runtime, 0x24D880u, {g.ld32(item + 0x20u), g.ld32(item + 0xCu) - g.ld32(inner + 0x10u)}); // StreamSkip
        call(rdram, ctx, runtime, 0x205F68u, {g.ld32(item + 0x20u), g.ld32(item + 0x18u), g.ld32(item + 0x10u), 1u});
        g.st32(item + 0x24u, g.ld32(inner));
    }
    else if (kind == 3)
    {
        call(rdram, ctx, runtime, 0x24D518u, {s, item, 0x14u}); // RwStreamRead: the header
        const uint32_t entries = call(rdram, ctx, runtime, 0x202490u, {g.ld32(item + 4u) << 4, 2u});
        g.st32(item + 0x14u, entries);
        call(rdram, ctx, runtime, 0x24D518u, {g.ld32(item + 0x20u), entries, g.ld32(item + 4u) << 4});
        g.st32(item + 0x18u, call(rdram, ctx, runtime, 0x202490u, {g.ld32(item + 0x10u), 2u}));
        const uint32_t s2 = g.ld32(item + 0x20u);
        call(rdram, ctx, runtime, 0x24D880u, {s2, g.ld32(item + 0xCu) - g.ld32(s2 + 0xCu)});
        call(rdram, ctx, runtime, 0x205F68u, {g.ld32(item + 0x20u), g.ld32(item + 0x18u), g.ld32(item + 0x10u), 1u});
        g.st32(item + 0x24u, g.ld32(g.ld32(item + 0x20u) + 0x10u));
    }

    // a link at the head of the static item list: {item, next, prev}
    const uint32_t list = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link, item);
    g.st32(link + 8u, 0u);
    g.st32(link + 4u, g.ld32(list + 4u));
    if (g.ld32(list + 4u) != 0)
        g.st32(g.ld32(list + 4u) + 8u, link);
    if (g.ld32(list + 8u) == 0)
        g.st32(list + 8u, link);
    g.st32(list + 4u, link);
    const uint32_t count = g.ld32(list) + 1u;
    g.st32(list, count);
    ret(ctx, count);
}
} // namespace fn_00204e10

// ===== 0x204FC8 FindNamedEntry_204FC8 (was 00204fc8_FindNamedEntry_204FC8.cpp) =====
// 0x204FC8 FindNamedEntry(set, path, outDir): the file name part of path (after its last '\' or '/') is looked for
// in each directory of set's list (+4: links {+0 directory, +4 next}). A directory {+4 count, +0x14 0x10-byte
// entries, +0x18 name pool} names each entry at pool + entry +0; names are compared through the compare function
// at 0x7310B8 (answering 0 on a match). The first match gives its directory (at outDir, if given) and returns the
// entry; no match returns 0.
#include "ps2x_decomp.h"
namespace fn_00204fc8 {
PS2X_DECOMP(0x204FC8, FindNamedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0), path = arg(ctx, 1), outDir = arg(ctx, 2);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{20, 0x50}, {23, 0x20}, {16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {22, 0x30}, {30, 0x10}, {21, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    uint32_t result = 0;
    for (uint32_t link = g.ld32(set + 4u); link != 0;)
    {
        const uint32_t dir = g.ld32(link);
        uint32_t name = path + call(rdram, ctx, runtime, 0x312AE0u, {path}); // strlen
        while (name != path)
        {
            const int8_t c = static_cast<int8_t>(g.ld8(name - 1u));
            if (c == '\\' || c == '/')
                break;
            --name;
        }
        result = 0;
        for (uint32_t i = 0; i < g.ld32(dir + 4u); ++i)
        {
            const uint32_t entry = i * 0x10u + g.ld32(dir + 0x14u);
            const uint32_t pool = g.ld32(dir + 0x18u);
            const uint32_t compare = g.ld32(0x7310B8u);
            setReg(ctx, 3, entry);
            if (call(rdram, ctx, runtime, compare, {name, pool + g.ld32(entry), pool}) == 0)
            {
                if (outDir != 0)
                    g.st32(outDir, dir);
                result = g.ld32(dir + 0x14u) + i * 0x10u;
                break;
            }
        }
        link = g.ld32(link + 4u);
        if (result != 0)
            break;
    }
    ret(ctx, result);
}
} // namespace fn_00204fc8

// ===== 0x205110 OpenFile_205110 (was 00205110_OpenFile_205110.cpp) =====
// 0x205110 OpenFile(name, outSize, _): with the loose-file folder on (0x5C0288) the name is put after the folder
// (sprintf(buf, 0x6A3EA8, [0x5C028C], name)) and, if that file exists (FileExists_205E08(name, buf, 1, 0)), opened
// as a file stream (0x24DAB8(2, 1, buf); outSize gets its size, stream +0xC's +0). Otherwise the name is looked up
// in the archives (FindNamedEntry_204FC8 over GetStatic_735570): the archive's stream (directory +0x20) is pointed
// at the entry {+4 offset, +8 size, +0xC packed size} by its type (1 / 2: a file, seek and limit set; 3: memory,
// position and end set) and a packed entry is opened through OpenBufferStream_2064F8. outSize gets the packed size
// if any, else the size. Returns the stream or 0.
#include "ps2x_decomp.h"
namespace fn_00205110 {
PS2X_DECOMP(0x205110, OpenFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), outSize = arg(ctx, 1);
    const Frame frame(ctx, 0x160);
    std::memcpy(mem(rdram, frame.at(0x150)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x140)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x130)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x110), reg64(ctx, 31));
    const uint32_t path = frame.at(0), dirSlot = frame.at(0x100);

    uint32_t stream = 0;
    if (g.ld32(0x5C0288u) != 0)
    {
        call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A3EA8u, g.ld32(0x5C028Cu), name}); // sprintf
        if (call(rdram, ctx, runtime, 0x205E08u, {name, path, 1u, 0u}) != 0)          // FileExists_205E08
        {
            stream = call(rdram, ctx, runtime, 0x24DAB8u, {2u, 1u, path}); // NewStreamObject24DAB8
            if (stream != 0 && outSize != 0)
                g.st32(outSize, g.ld32(g.ld32(stream + 0xCu)));
        }
    }
    if (stream != 0)
        return ret(ctx, stream);

    const uint32_t archives = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
    const uint32_t entry = call(rdram, ctx, runtime, 0x204FC8u, {archives, name, dirSlot}); // FindNamedEntry_204FC8
    if (entry == 0)
        return ret(ctx, 0u);
    const uint32_t dir = g.ld32(dirSlot);
    const uint32_t base = g.ld32(dir + 0x20u);
    const int32_t type = static_cast<int32_t>(g.ld32(base));
    if (type > 0)
    {
        if (type < 3)
        {
            const uint32_t file = g.ld32(base + 0xCu);
            g.st64(file, static_cast<uint64_t>(g.ld32(dir + 0x24u)));
            setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(entry + 4u)));
            setReg(ctx, 6, 0u);
            call(rdram, ctx, runtime, 0x273388u, {g.ld32(base + 0xCu)}); // FileSeek273388(file, offset, 0)
            g.st64(file, static_cast<uint64_t>(g.ld32(entry + 4u) + g.ld32(entry + 8u)));
        }
        else if (type == 3)
        {
            g.st32(base + 0xCu, g.ld32(entry + 4u));
            g.st32(g.ld32(dir + 0x20u) + 0x10u, g.ld32(entry + 4u) + g.ld32(entry + 8u));
        }
    }
    stream = base;
    const uint32_t packed = g.ld32(entry + 0xCu);
    if (packed != 0)
        stream = call(rdram, ctx, runtime, 0x2064F8u, {base, g.ld32(entry + 8u), packed}); // OpenBufferStream_2064F8
    if (outSize != 0)
    {
        g.st32(outSize, g.ld32(entry + 8u));
        if (g.ld32(entry + 0xCu) != 0)
            g.st32(outSize, g.ld32(entry + 0xCu));
    }
    ret(ctx, stream);
}
} // namespace fn_00205110

// ===== 0x2052A8 LoadFile_2052A8 (was 002052a8_LoadFile_2052A8.cpp) =====
// 0x2052A8 LoadFile(name, out, keep): opens the file (0x205110(name, 0, 1)); while it is read the lower-case copy
// of its name is kept at 0x5C0294 and keep at 0x5C0290. out (if given) gets the stream at +8. The chunks are read
// through ReadMapChunks_1FF980; a result gets the name (ReplaceBuffer206D58_204868) and, unless keep is set, one
// more count (IncCountChain20_204970). The stream is closed (0x24D9A8(stream, 0)) unless an item in the static item
// list (GetStatic_735570) already uses it (item +0x20's +0xC). Then ReportAndReset_19F0D0 and
// ProcessPendingEntry_2054D8, and the name copy is freed. Returns the result.
// When the file can't be opened nothing else happens and out itself is returned (the game's s0 still holds it).
#include "ps2x_decomp.h"
namespace fn_002052a8 {
PS2X_DECOMP(0x2052A8, LoadFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), out = arg(ctx, 1), keep = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t stream = call(rdram, ctx, runtime, 0x205110u, {name, 0u, 1u});
    setReg(ctx, 4, name);
    if (stream == 0)
    {
        ret(ctx, out);
        return;
    }
    const uint32_t globals = 0x5C0000u;
    uint32_t result;
    {
        const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {name, 0u}); // DuplicateString
        g.st32(globals + 0x294u, copy);
        setReg(ctx, 3, globals);
        call(rdram, ctx, runtime, 0x3172D8u, {copy}); // strlwr
        if (out != 0)
            g.st32(out + 8u, stream);
        g.st32(globals + 0x290u, keep);
        result = call(rdram, ctx, runtime, 0x1FF980u, {stream}); // ReadMapChunks_1FF980
        g.st32(globals + 0x290u, 0u);
        setReg(ctx, 5, name);
        if (result != 0)
        {
            call(rdram, ctx, runtime, 0x204868u, {result, name}); // ReplaceBuffer206D58_204868
            if (keep == 0)
                call(rdram, ctx, runtime, 0x204970u, {result}); // IncCountChain20_204970
        }

        // is the stream still used by an item in the static list?
        const uint32_t list = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
        const uint32_t id = g.ld32(stream + 0xCu);
        setReg(ctx, 6, id);
        uint32_t found = 0;
        for (uint32_t link = g.ld32(list + 4u); link != 0; link = g.ld32(link + 4u))
        {
            const uint32_t item = g.ld32(link);
            setReg(ctx, 5, item);
            setReg(ctx, 3, g.ld32(g.ld32(item + 0x20u) + 0xCu));
            if (id == g.ld32(g.ld32(item + 0x20u) + 0xCu))
            {
                found = item;
                break;
            }
        }
        setReg(ctx, 4, stream);
        if (found == 0)
            call(rdram, ctx, runtime, 0x24D9A8u, {stream, 0u});
        call(rdram, ctx, runtime, 0x19F0D0u, {}); // ReportAndReset_19F0D0
    }
    call(rdram, ctx, runtime, 0x2054D8u, {}); // ProcessPendingEntry_2054D8
    const uint32_t copy = g.ld32(globals + 0x294u);
    if (copy != 0)
        call(rdram, ctx, runtime, 0x202350u, {copy}); // OperatorDeleteArray
    g.st32(globals + 0x294u, 0u);
    ret(ctx, result);
}
} // namespace fn_002052a8

// ===== 0x2053E8 LoadFileToBuffer (was 002053e8_LoadFileToBuffer.cpp) =====
// 0x2053E8 LoadFileToBuffer(name, &size, extra): opens name (0x205110(name, &size, 1)); when it opens, the size goes
// to *size (if given), a buffer of size + extra bytes comes from 0x202490(.., 2) and the file is read into it
// (0x24D518(file, buffer, size)). The file is closed (0x24D9A8(file, 0)) unless an entry in the registry's list
// (0x2056C8 +4, links {item, next}) has a stream (+0x20) with the file's id (+0xC); then 0x19F0D0 and 0x2054D8 run.
// Returns the buffer, or 0 when nothing opened.
#include "ps2x_decomp.h"
namespace fn_002053e8 {
PS2X_DECOMP(0x2053E8, LoadFileToBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), sizeOut = arg(ctx, 1), extra = arg(ctx, 2);
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (0x205110 is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t size = frame.at(0x0);
    g.st32(size, 0);
    const uint32_t file = call(rdram, ctx, runtime, 0x205110u, {name, size, 1u});
    uint32_t buffer = 0;
    if (file != 0)
    {
        if (sizeOut != 0)
            g.st32(sizeOut, g.ld32(size));
        buffer = call(rdram, ctx, runtime, 0x202490u, {g.ld32(size) + extra, 2u});
        call(rdram, ctx, runtime, 0x24D518u, {file, buffer, g.ld32(size)});
        const uint32_t registry = call(rdram, ctx, runtime, 0x2056C8u, {});
        const uint32_t id = g.ld32(file + 0xCu);
        setReg(ctx, 6, id); // a delay slot loads it into a2, where the callees below still see it
        uint32_t found = 0;
        for (uint32_t link = g.ld32(registry + 0x4u); link != 0; link = g.ld32(link + 0x4u))
        {
            const uint32_t item = g.ld32(link);
            if (g.ld32(g.ld32(item + 0x20u) + 0xCu) == id)
            {
                found = item;
                break;
            }
        }
        if (found == 0)
            call(rdram, ctx, runtime, 0x24D9A8u, {file, 0u});
        else
        {
            setReg(ctx, 4, file); // what the game leaves in a0-a2 for 0x19F0D0
            setReg(ctx, 5, found);
        }
        call(rdram, ctx, runtime, 0x19F0D0u, {});
        call(rdram, ctx, runtime, 0x2054D8u, {});
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x30)), 16);
    std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x20)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    ret(ctx, buffer);
}
} // namespace fn_002053e8

// ===== 0x2054D8 ProcessPendingEntry_702D18 (was 002054d8_ProcessPendingEntry_702D18.cpp) =====
// 0x2054D8 ProcessPendingEntry_702D18(): takes the first pending entry {name, owner, loader} off the static list at
// 0x702D18 {count, head, tail} (its link {item, next, prev} unlinked and freed with 0x2022E0, the count going down),
// runs its loader(name); a result is attached to the owner (0x2048C0(owner, result)) and its use count (+0x20) goes
// up. The name and the entry are freed. Nothing happens when the list is empty (v0 is then the head).
#include "ps2x_decomp.h"
namespace fn_002054d8 {
PS2X_DECOMP(0x2054D8, ProcessPendingEntry_702D18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x702D18u;
    if (g.ld32(kList) == 0)
    {
        ret(ctx, g.ld32(kList + 0x4u));
        return;
    }
    const uint32_t head = g.ld32(kList + 0x4u);
    const uint32_t entry = g.ld32(head);
    uint32_t link = head;
    while (link != 0 && g.ld32(link) != entry)
        link = g.ld32(link + 0x4u);
    if (link != 0)
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        setReg(ctx, 4, link);
        call(rdram, ctx, runtime, 0x2022E0u, {});
        g.st32(kList, g.ld32(kList) - 1u);
    }
    const uint32_t result = call(rdram, ctx, runtime, g.ld32(entry + 0x8u), {g.ld32(entry)});
    if (result != 0)
    {
        call(rdram, ctx, runtime, 0x2048C0u, {g.ld32(entry + 0x4u), result});
        g.st32(result + 0x20u, g.ld32(result + 0x20u) + 1u);
    }
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(entry)});
    call(rdram, ctx, runtime, 0x2022E0u, {entry});
    retVoid(ctx);
}
} // namespace fn_002054d8

// ===== 0x2055D0 StaticInitDestroy_702D18 (was 002055d0_StaticInitDestroy_702D18.cpp) =====
// 0x2055D0 StaticInitDestroy_702D18(initialize, priority): gcc's __static_initialization_and_destruction_0 for the
// reference at 0x702D10 and the static list at 0x702D18 {+0 count, +4 head, +8 tail, +0xC vtable 0x6A3ED0}: only for
// priority 0xFFFF; it either clears the reference (0x1FEF98) and sets the list up empty, or destroys the list
// (unlinks and frees, with 0x2022E0, every 12-byte link {+0 item, +4 next, +8 prev}, the link's fields re-read for
// the second half) and then the reference (0x1FEFB0(ref, 2)). v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_002055d0 {
PS2X_DECOMP(0x2055D0, StaticInitDestroy_702D18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRef = 0x702D10u, kList = 0x702D18u, kVtable = 0x6A3ED0u;
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {kRef});
        g.st32(kList + 0xCu, kVtable);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0x4u, 0);
        ret(ctx, kVtable);
        return;
    }
    g.st32(kList + 0xCu, kVtable);
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(kList + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList + 0x0u, g.ld32(kList + 0x0u) - 1u);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {kRef, 2u});
    retVoid(ctx);
}
} // namespace fn_002055d0

// ===== 0x2056C8 GetStatic_735570 (was 002056c8_GetStatic_735570.cpp) =====
// 0x2056C8 GetStatic_735570(): a function-local static: the first time (guard word 0x702D08 still 0) the guard is
// set to 1, the object at 0x735570 becomes {+0 0, +4 0, +8 0, +0xC vtable 0x6A3EE8} and its destructor 0x206238
// is registered with atexit (0x314EB8). Returns 0x735570.
#include "ps2x_decomp.h"
namespace fn_002056c8 {
PS2X_DECOMP(0x2056C8, GetStatic_735570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = 0x735570u;
    setReg(ctx, 6, 0x700000u); // the game keeps the guard's base in a2 (seen by the atexit call)
    if (ld32(rdram, 0x702D08u) == 0)
    {
        st32(rdram, 0x702D08u, 1);
        st32(rdram, obj + 8u, 0);
        st32(rdram, obj + 0xCu, 0x6A3EE8u);
        st32(rdram, obj, 0);
        st32(rdram, obj + 4u, 0);
        setReg(ctx, 3, 1);
        setReg(ctx, 5, obj);
        call(rdram, ctx, runtime, 0x314EB8u, {0x206238u});
    }
    ret(ctx, obj);
}
} // namespace fn_002056c8

// ===== 0x205728 SetHandler28To6A3EB8 (was 00205728_SetHandler28To6A3EB8.cpp) =====
// 0x205728 SetHandler28To6A3EB8(obj): obj+0x28 = 0x6A3EB8 (a table of methods); returns obj.
#include "ps2x_decomp.h"
namespace fn_00205728 {
PS2X_DECOMP(0x205728, SetHandler28To6A3EB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x28, 0x6A3EB8u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00205728

// ===== 0x205740 DestroyStreamItem_205740 (was 00205740_DestroyStreamItem_205740.cpp) =====
// 0x205740 DestroyStreamItem(item, flags): the destructor of a stream item (LoadNamedItem's). Sets its vtable
// (+0x28 = 0x6A3EB8), takes it out of the static item list (GetStatic_735570: {count, first, last}, links {item,
// next, prev}; the link freed, the count lowered), closes its stream (+0x20, 0x24D9A8(stream, 0)), frees +0x14,
// +0x18 and +0x1C, and with flags bit 0 frees the item. Returns what the last free answers, else 0.
#include "ps2x_decomp.h"
namespace fn_00205740 {
PS2X_DECOMP(0x205740, DestroyStreamItem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const auto freeMem = [&](uint32_t p) { return call(rdram, ctx, runtime, 0x2022E0u, {p}); }; // OperatorDelete

    g.st32(item + 0x28u, 0x6A3EB8u);
    g.st32(frame.at(0), item);
    const uint32_t list = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
    uint32_t link = g.ld32(list + 4u);
    while (link != 0 && g.ld32(link) != g.ld32(frame.at(0)))
        link = g.ld32(link + 4u);
    if (link != 0)
    {
        const uint32_t prev = g.ld32(link + 8u), next = g.ld32(link + 4u);
        g.st32(prev == 0 ? list + 4u : prev + 4u, next);
        g.st32(next == 0 ? list + 8u : next + 8u, prev);
        freeMem(link);
        g.st32(list, g.ld32(list) - 1u);
    }
    const uint32_t stream = g.ld32(item + 0x20u);
    if (stream != 0)
        call(rdram, ctx, runtime, 0x24D9A8u, {stream, 0u});
    freeMem(g.ld32(item + 0x14u));
    freeMem(g.ld32(item + 0x18u));
    freeMem(g.ld32(item + 0x1Cu));
    ret(ctx, (flags & 1u) ? freeMem(item) : 0u);
}
} // namespace fn_00205740

// ===== 0x205870 FindItemByName (was 00205870_FindItemByName.cpp) =====
// 0x205870 FindItemByName(list, name): walks the nodes at list+4 (node {+0 item, +4 next}) and returns the first item
// for which the compare function at 0x7310B8 gives 0 for (name, word item+0x1C); 0 when none does.
#include "ps2x_decomp.h"
namespace fn_00205870 {
PS2X_DECOMP(0x205870, FindItemByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t name = arg(ctx, 1);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 4u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        const uint32_t compare = g.ld32(0x7310B8u);
        setReg(ctx, 3, item);
        setReg(ctx, 2, compare);
        if (call(rdram, ctx, runtime, compare, {name, g.ld32(item + 0x1Cu)}) == 0)
        {
            ret(ctx, g.ld32(node));
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00205870

// ===== 0x2058F8 Reset702D28_1FE690 (was 002058f8_Reset702D28_1FE690.cpp) =====
// 0x2058F8 Reset702D28_1FE690(): clears the words at 0x702D2C and 0x702D28, then 0x1FE690(0x702D10, 0x6A3E98, 0).
#include "ps2x_decomp.h"
namespace fn_002058f8 {
PS2X_DECOMP(0x2058F8, Reset702D28_1FE690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x702D2Cu, 0);
    g.st32(0x702D28u, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x702D10u, 0x6A3E98u, 0u});
    retVoid(ctx);
}
} // namespace fn_002058f8

// ===== 0x205950 FindOrLoadPackage (was 00205950_FindOrLoadPackage.cpp) =====
// 0x205950 FindOrLoadPackage(name): returns the package already in the table (0x205870(0x2056C8(), name)).
// Otherwise makes a 0x2C-byte one (0x2023C0, constructor 0x205728, vtable 0x6A3F18 at +0x28), builds the file
// path in a 0x100-byte stack buffer (0x205D98(name, path)), opens it (0x24DAB8(2, 1, path)) and loads it with
// 0x204E10(package, name, stream). When nothing got loaded (+0x20 still 0) the package deletes itself (virtual
// deleting destructor, vtable entry +8 {int16 delta, function at +0xC}, with 3). Returns the last result: the
// found package, +0x20, or the destructor's.
#include "ps2x_decomp.h"
namespace fn_00205950 {
PS2X_DECOMP(0x205950, FindOrLoadPackage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    Frame frame(ctx, 0x130);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x110)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[16], 16); // s0
    st<uint64_t>(rdram, frame.at(0x100), reg64(ctx, 31));
    const uint32_t table = call(rdram, ctx, runtime, 0x2056C8u, {});
    if (call(rdram, ctx, runtime, 0x205870u, {table, name}) != 0)
    {
        retVoid(ctx); // v0 holds the package
        return;
    }
    const uint32_t package = call(rdram, ctx, runtime, 0x2023C0u, {0x2Cu, 2u});
    call(rdram, ctx, runtime, 0x205728u, {package});
    const uint32_t path = frame.at(0x0);
    g.st32(package + 0x28u, 0x6A3F18u);
    call(rdram, ctx, runtime, 0x205D98u, {name, path});
    const uint32_t stream = call(rdram, ctx, runtime, 0x24DAB8u, {2u, 1u, path});
    call(rdram, ctx, runtime, 0x204E10u, {package, name, stream});
    if (package != 0)
    {
        const uint32_t loaded = g.ld32(package + 0x20u);
        if (loaded != 0)
        {
            ret(ctx, loaded);
            return;
        }
        const uint32_t vtable = g.ld32(package + 0x28u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x8u));
        call(rdram, ctx, runtime, g.ld32(vtable + 0xCu), {package + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
    }
    retVoid(ctx);
}
} // namespace fn_00205950

// ===== 0x205A10 LoadNamedItem_205A10 (was 00205a10_LoadNamedItem_205A10.cpp) =====
// 0x205A10 LoadNamedItem(name): the item of that name in the static item set (GetStatic_735570, FindItemByName);
// when there is none the file is read whole (LoadFileToBuffer(name, &size, 0)) and, when that worked, a new 0x40-byte
// stream item is made (0x2023C0(0x40, 2), SetHandler28To6A3EB8; vtable +0x28 = 0x6A3F00, +0x34 = 1, the buffer at
// +0x2C / +0x38, its size at +0x30 / +0x3C), a memory stream opened on it (NewStreamObject24DAB8(3, 1, item+0x38))
// and the item read from it (0x204E10(item, name, stream)). An item left without a result (+0x20 = 0) is
// destroyed (virtual deleting destructor: vtable +8 delta, +0xC function, (item + delta, 3)). Returns what the last
// call or load leaves (the found item, 0 when the file was not read).
#include "ps2x_decomp.h"
namespace fn_00205a10 {
PS2X_DECOMP(0x205A10, LoadNamedItem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t sizeWord = frame.at(0);

    const uint32_t items = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
    const uint32_t found = call(rdram, ctx, runtime, 0x205870u, {items, name}); // FindItemByName
    if (found != 0)
        return ret(ctx, found);
    g.st32(sizeWord, 0);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2053E8u, {name, sizeWord, 0u}); // LoadFileToBuffer
    if (buffer == 0)
        return ret(ctx, 0);
    const uint32_t item = call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2u});
    const uint32_t size = g.ld32(sizeWord);
    call(rdram, ctx, runtime, 0x205728u, {item}); // SetHandler28To6A3EB8
    g.st32(item + 0x34u, 1);
    g.st32(item + 0x38u, buffer);
    g.st32(item + 0x28u, 0x6A3F00u);
    g.st32(item + 0x3Cu, size);
    g.st32(item + 0x2Cu, buffer);
    setReg(ctx, 3, 0x6A3F00u);
    g.st32(item + 0x30u, size);
    const uint32_t stream = call(rdram, ctx, runtime, 0x24DAB8u, {3u, 1u, item + 0x38u}); // NewStreamObject24DAB8
    uint32_t result = call(rdram, ctx, runtime, 0x204E10u, {item, name, stream});
    if (item != 0)
    {
        result = g.ld32(item + 0x20u);
        if (result == 0)
        {
            const uint32_t vtable = g.ld32(item + 0x28u);
            const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 8u));
            const uint32_t fn = g.ld32(vtable + 0xCu);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, fn);
            result = call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
        }
    }
    ret(ctx, result);
}
} // namespace fn_00205a10

// ===== 0x205B10 CreateNamedEntry_6A3F00 (was 00205b10_CreateNamedEntry_6A3F00.cpp) =====
// 0x205B10 CreateNamedEntry_6A3F00(name, a, b, c): unless name is in the registry already (0x2056C8, 0x205870 gives
// the entry found, which is returned), makes a 0x40-byte entry (0x2023C0(0x40, 2), base constructor 0x205728) with
// vtable 0x6A3F00 at +0x28, a at +0x2C and +0x38, b at +0x30 and +0x3C, c at +0x34, registers it under name with
// 0x204E10(entry, name, 0x24DAB8(3, 1, entry + 0x38)), and when it is not in use (+0x20 = 0) deletes it again
// through its virtual method at vtable +0xC (this adjusted by the short at +8, argument 3).
#include "ps2x_decomp.h"
namespace fn_00205b10 {
PS2X_DECOMP(0x205B10, CreateNamedEntry_6A3F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3);
    const uint32_t registry = call(rdram, ctx, runtime, 0x2056C8u, {});
    const uint32_t existing = call(rdram, ctx, runtime, 0x205870u, {registry, name});
    if (existing != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2u});
    call(rdram, ctx, runtime, 0x205728u, {entry});
    g.st32(entry + 0x34u, c);
    g.st32(entry + 0x38u, a);
    g.st32(entry + 0x28u, 0x6A3F00u);
    g.st32(entry + 0x3Cu, b);
    g.st32(entry + 0x2Cu, a);
    g.st32(entry + 0x30u, b);
    const uint32_t hash = call(rdram, ctx, runtime, 0x24DAB8u, {3u, 1u, entry + 0x38u});
    call(rdram, ctx, runtime, 0x204E10u, {entry, name, hash});
    if (entry == 0)
    {
        retVoid(ctx); // v0: 0x204E10's result
        return;
    }
    const uint32_t users = g.ld32(entry + 0x20u);
    if (users != 0)
    {
        ret(ctx, users);
        return;
    }
    {
        const uint32_t vtable = g.ld32(entry + 0x28u);
        setReg(ctx, 5, 3u);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xCu),
             {entry + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x8u)))});
    }
    retVoid(ctx);
}
} // namespace fn_00205b10

// ===== 0x205BF8 DestroyEntryByName (was 00205bf8_DestroyEntryByName.cpp) =====
// 0x205BF8 DestroyEntryByName(name): looks name up in the registry (0x2056C8, then 0x205870(registry, name)); a found
// entry's link {item, next, prev} is taken out of the registry's list {count, head, tail} and freed (0x2022E0, the
// count going down; the entry stays when no link holds it), then the entry is deleted through its virtual method at
// vtable (+0x28) +0xC (this adjusted by the short at +8, argument 3).
#include "ps2x_decomp.h"
namespace fn_00205bf8 {
PS2X_DECOMP(0x205BF8, DestroyEntryByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    const uint32_t registry = call(rdram, ctx, runtime, 0x2056C8u, {});
    const uint32_t entry = call(rdram, ctx, runtime, 0x205870u, {registry, name});
    if (entry == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 6, entry); // a delay slot loads it into a2 already (0x2022E0 sees it there)
    uint32_t link = g.ld32(registry + 0x4u);
    while (link != 0 && g.ld32(link) != entry)
        link = g.ld32(link + 0x4u);
    if (link != 0)
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : registry + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : registry + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(registry, g.ld32(registry) - 1u);
    }
    const uint32_t vtable = g.ld32(entry + 0x28u);
    setReg(ctx, 6, entry);
    call(rdram, ctx, runtime, g.ld32(vtable + 0xCu),
         {entry + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x8u))), 3u});
    retVoid(ctx);
}
} // namespace fn_00205bf8

// ===== 0x205CE0 SetString_5C028C (was 00205ce0_SetString_5C028C.cpp) =====
// 0x205CE0 SetString_5C028C(text): the string kept at 0x5C028C is replaced by a copy of text: the old one is freed
// (0x202350) when there is one, a new buffer of strlen(text) + 1 bytes comes from 0x202490(size, 2), and text is
// copied in (strcpy, 0x3129C8).
#include "ps2x_decomp.h"
namespace fn_00205ce0 {
PS2X_DECOMP(0x205CE0, SetString_5C028C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t text = arg(ctx, 0);
    const uint32_t old = ld32(rdram, 0x5C028Cu);
    if (old != 0)
        call(rdram, ctx, runtime, 0x202350u, {old});
    const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {text});
    const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {length + 1u, 2u});
    st32(rdram, 0x5C028Cu, copy);
    call(rdram, ctx, runtime, 0x3129C8u, {copy, text});
    retVoid(ctx);
}
} // namespace fn_00205ce0

// ===== 0x205D50 SetTable702D28 (was 00205d50_SetTable702D28.cpp) =====
// 0x205D50 SetTable702D28(value, value2): the index-th word of the table at 0x702D28 = value (v0 = the table
// address).
#include "ps2x_decomp.h"
namespace fn_00205d50 {
PS2X_DECOMP(0x205D50, SetTable702D28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    g.st32(0x702D28u + (value << 2), value2);
    ret(ctx, 0x702D28u);
}
} // namespace fn_00205d50

// ===== 0x205D68 GetOrDefault_702D28 (was 00205d68_GetOrDefault_702D28.cpp) =====
// 0x205D68 GetOrDefault_702D28(i): the word i of the table at 0x702D28, or 0x6A3EA0 when that is 0.
#include "ps2x_decomp.h"
namespace fn_00205d68 {
PS2X_DECOMP(0x205D68, GetOrDefault_702D28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = g.ld32((arg(ctx, 0) << 2) + 0x702D28u);
    ret(ctx, v != 0 ? v : 0x6A3EA0u);
}
} // namespace fn_00205d68

// ===== 0x205D98 Call313F10_6A3EA8 (was 00205d98_Call313F10_6A3EA8.cpp) =====
// 0x205D98 Call313F10_6A3EA8(a, b): 0x313F10(b, 0x6A3EA8, word at 0x5C028C, a).
#include "ps2x_decomp.h"
namespace fn_00205d98 {
PS2X_DECOMP(0x205D98, Call313F10_6A3EA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 7, reg64(ctx, 4));
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 6, g.ld32(0x5C028Cu));
    setReg(ctx, 5, 0x6A3EA8u);
    call(rdram, ctx, runtime, 0x313F10u);
    retVoid(ctx);
}
} // namespace fn_00205d98

// ===== 0x205DC8 BackslashToSlash (was 00205dc8_BackslashToSlash.cpp) =====
// 0x205DC8 BackslashToSlash(s): every '\' in the string s becomes '/'; returns 0.
#include "ps2x_decomp.h"
namespace fn_00205dc8 {
PS2X_DECOMP(0x205DC8, BackslashToSlash, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t p = arg(ctx, 0); g.ld8(p) != 0; ++p)
        if (g.ld8(p) == '\\')
            g.st8(p, '/');
    ret(ctx, 0);
}
} // namespace fn_00205dc8

// ===== 0x205E08 FileExists (was 00205e08_FileExists.cpp) =====
// 0x205E08 FileExists(name, path, tryFile, tryTable): when the word at 0x5C0288 is set or tryFile is, tries to
// open (0x2731A0 "rb") path, or, without a path, "<base><name>" built in a 0x100-byte stack buffer (0x313F10 =
// sprintf "%s%s", base = word 0x5C028C); an open file is closed (0x273290) and counts. Otherwise, with tryTable,
// looks name up with 0x204FC8(0x2056C8(), name, 0). Returns 1 when found, else 0.
#include "ps2x_decomp.h"
namespace fn_00205e08 {
PS2X_DECOMP(0x205E08, FileExists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // the tests and the pass-through arguments use the whole 64-bit registers, as the game's daddu / beqz do
    const uint64_t name = reg64(ctx, 4), path = reg64(ctx, 5), tryFile = reg64(ctx, 6), tryTable = reg64(ctx, 7);
    constexpr uint32_t kModeRb = 0x6A3EB0u;
    Frame frame(ctx, 0x140);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x130)), &ctx->r[16], 16); // s0
    std::memcpy(mem(rdram, frame.at(0x110)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x100), reg64(ctx, 31));
    setReg64(ctx, 4, path); // the prologue moves path into a0 already (0x2056C8 sees it there when no file is tried)
    uint32_t found = 0;
    if (g.ld32(0x5C0288u) != 0 || tryFile != 0)
    {
        uint32_t file;
        if (path != 0)
        {
            setReg(ctx, 5, kModeRb);
            file = call(rdram, ctx, runtime, 0x2731A0u, {});
        }
        else
        {
            const uint32_t built = frame.at(0x0);
            setReg64(ctx, 7, name);
            call(rdram, ctx, runtime, 0x313F10u, {built, 0x6A3EA8u /* "%s%s" */, g.ld32(0x5C028Cu)});
            file = call(rdram, ctx, runtime, 0x2731A0u, {built, kModeRb});
        }
        setReg64(ctx, 4, reg64(ctx, 2)); // the branch's delay slot moves the result into a0 either way
        if (file != 0)
        {
            call(rdram, ctx, runtime, 0x273290u, {file});
            found = 1;
        }
    }
    if (found == 0 && tryTable != 0)
    {
        const uint32_t table = call(rdram, ctx, runtime, 0x2056C8u, {});
        setReg(ctx, 4, table);
        setReg64(ctx, 5, name);
        setReg(ctx, 6, 0);
        found = call(rdram, ctx, runtime, 0x204FC8u, {}) != 0 ? 1u : 0u;
    }
    // the epilogue reloads what the prologue saved
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x120)), 16);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x130)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x110)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x100)));
    ret(ctx, found);
}
} // namespace fn_00205e08

// ===== 0x205ED0 FindFileId (was 00205ed0_FindFileId.cpp) =====
// 0x205ED0 FindFileId(name): when the word at 0x5C0288 is set, tries 0x2731A0(name, "rb") (open); an open file's
// first word (read as the low half of a 64-bit load) is the id and the file is closed with 0x273290. Without a
// non-zero id there, looks the name up with 0x204FC8(0x2056C8(), name, 0) and returns the entry's +8, else -1.
#include "ps2x_decomp.h"
namespace fn_00205ed0 {
PS2X_DECOMP(0x205ED0, FindFileId, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t name = arg(ctx, 0);
    constexpr uint32_t kOpenFilesFirst = 0x5C0288u, kModeRb = 0x6A3EB0u;
    int32_t id = 0;
    if (g.ld32(kOpenFilesFirst) != 0)
    {
        const uint32_t file = call(rdram, ctx, runtime, 0x2731A0u, {name, kModeRb});
        if (file != 0)
        {
            id = static_cast<int32_t>(g.ld32(file));
            call(rdram, ctx, runtime, 0x273290u, {file});
        }
    }
    if (id != 0)
    {
        ret(ctx, static_cast<uint32_t>(id));
        return;
    }
    const uint32_t table = call(rdram, ctx, runtime, 0x2056C8u, {});
    const uint32_t entry = call(rdram, ctx, runtime, 0x204FC8u, {table, name, 0u});
    ret(ctx, entry != 0 ? g.ld32(entry + 0x8u) : 0xFFFFFFFFu);
}
} // namespace fn_00205ed0

// ===== 0x205F68 Call24D518Product (was 00205f68_Call24D518Product.cpp) =====
// 0x205F68 Call24D518Product(a, b, size, count): 0x24D518(a, b, size * count, count) (EE mult, low 32 bits of the
// signed product); returns size * count.
#include "ps2x_decomp.h"
namespace fn_00205f68 {
PS2X_DECOMP(0x205F68, Call24D518Product, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 2))) *
                            static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 3)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    ctx->lo = sext(bytes);
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    setReg(ctx, 6, bytes);
    call(rdram, ctx, runtime, 0x24D518u);
    ret(ctx, bytes);
}
} // namespace fn_00205f68

// ===== 0x205F98 RegisterAndRefresh (was 00205f98_RegisterAndRefresh.cpp) =====
// 0x205F98 RegisterAndRefresh(obj): when obj is given and no item in the list of GetStatic_735570() (0x2056C8; nodes
// {+0 item, +4 next} at +4) has the key word obj+0xC (item+0x20 points at {.., +0xC key}), 0x24D9A8(obj, 0). Then
// 0x19F0D0() and 0x2054D8(), which take no arguments.
#include "ps2x_decomp.h"
namespace fn_00205f98 {
PS2X_DECOMP(0x205F98, RegisterAndRefresh, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0);
    if (obj != 0)
    {
        const uint32_t registry = call(rdram, ctx, runtime, 0x2056C8u);
        const uint32_t key = g.ld32(obj + 0xCu);
        uint32_t found = 0;
        for (uint32_t node = g.ld32(registry + 4u); node != 0; node = g.ld32(node + 4u))
        {
            const uint32_t item = g.ld32(node);
            const uint32_t info = g.ld32(item + 0x20u);
            setReg(ctx, 2, info);
            setReg(ctx, 3, g.ld32(info + 0xCu));
            if (g.ld32(info + 0xCu) == key)
            {
                found = item;
                break;
            }
        }
        setReg(ctx, 2, found);
        setReg(ctx, 6, key);
        if (found == 0)
            call(rdram, ctx, runtime, 0x24D9A8u, {obj, 0u});
        else
        {
            setReg(ctx, 4, obj); // a0 = obj and a1 = the item are still there for the next call
            setReg(ctx, 5, found);
        }
    }
    // 0x19F0D0 takes no arguments: a0 is whatever is left there (obj, or what 0x24D9A8 left)
    call(rdram, ctx, runtime, 0x19F0D0u, {});
    call(rdram, ctx, runtime, 0x2054D8u);
    retVoid(ctx);
}
} // namespace fn_00205f98

// ===== 0x206020 Global5C0294_206020 (was 00206020_Global5C0294_206020.cpp) =====
// 0x206020 Global5C0294_206020(): the word at 0x5C0294.
#include "ps2x_decomp.h"
namespace fn_00206020 {
PS2X_DECOMP(0x206020, Global5C0294_206020, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x5C0294u));
}
} // namespace fn_00206020

// ===== 0x206030 Call2052A8With1 (was 00206030_Call2052A8With1.cpp) =====
// 0x206030 Call2052A8With1(a, b): 0x2052A8(a, b, 1).
#include "ps2x_decomp.h"
namespace fn_00206030 {
PS2X_DECOMP(0x206030, Call2052A8With1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x2052A8u);
    retVoid(ctx);
}
} // namespace fn_00206030

// ===== 0x206058 Global5C0290_206058 (was 00206058_Global5C0290_206058.cpp) =====
// 0x206058 Global5C0290_206058(): the word at 0x5C0290.
#include "ps2x_decomp.h"
namespace fn_00206058 {
PS2X_DECOMP(0x206058, Global5C0290_206058, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x5C0290u));
}
} // namespace fn_00206058

// ===== 0x206068 StreamAtEnd (was 00206068_StreamAtEnd.cpp) =====
// 0x206068 StreamAtEnd(stream): by kind (+0): 1-2 = file, at end when 0x273460(file at +0xC) (feof) is non-zero;
// 3 = memory, at end when the position (+0x10) has reached the end (+0xC); 4 = callback, at end when the function
// at +0x10 returns 0 for (+0x1C, 0, 0). Returns 1 at the end, else 0 (also 0 for other kinds).
#include "ps2x_decomp.h"
namespace fn_00206068 {
PS2X_DECOMP(0x206068, StreamAtEnd, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t stream = arg(ctx, 0);
    setReg(ctx, 6, stream); // the game keeps the stream in a2
    const int32_t kind = static_cast<int32_t>(g.ld32(stream + 0x0u));
    uint32_t atEnd = 0;
    if (kind == 3)
        atEnd = g.ld32(stream + 0x10u) == g.ld32(stream + 0xCu) ? 1u : 0u;
    else if (kind == 1 || kind == 2)
        atEnd = call(rdram, ctx, runtime, 0x273460u, {g.ld32(stream + 0xCu)}) != 0 ? 1u : 0u;
    else if (kind == 4)
        atEnd = call(rdram, ctx, runtime, g.ld32(stream + 0x10u), {g.ld32(stream + 0x1Cu), 0u, 0u}) == 0 ? 1u : 0u;
    ret(ctx, atEnd);
}
} // namespace fn_00206068

// ===== 0x206100 GetValueByKind (was 00206100_GetValueByKind.cpp) =====
// 0x206100 GetValueByKind(obj): by the kind at obj+0: 1 or 2 -> the word at (obj+0xC)+0x10; 3 -> obj+0xC;
// 4 -> 0x2065F8(obj); anything else -> 0.
#include "ps2x_decomp.h"
namespace fn_00206100 {
PS2X_DECOMP(0x206100, GetValueByKind, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t kind = static_cast<int32_t>(g.ld32(obj));
    setReg(ctx, 5, static_cast<uint32_t>(kind));
    if (kind == 3)
    {
        ret(ctx, g.ld32(obj + 0xCu));
        return;
    }
    if (kind == 1 || kind == 2)
    {
        ret(ctx, g.ld32(g.ld32(obj + 0xCu) + 0x10u));
        return;
    }
    if (kind == 4)
    {
        call(rdram, ctx, runtime, 0x2065F8u);
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_00206100

// ===== 0x206178 AddNamedEntry_702D18 (was 00206178_AddNamedEntry_702D18.cpp) =====
// 0x206178 AddNamedEntry_702D18(name, a, b): a new 12-byte entry {+0 copy of name (0x206D58(name, 0)), +4 a, +8 b}
// from 0x2023C0(0xC, 2) is appended, in a new 12-byte link {+0 entry, +4 next, +8 prev} from 0x202160, to the list
// at 0x702D18 {+0 count, +4 head, +8 tail}. Returns the new count.
#include "ps2x_decomp.h"
namespace fn_00206178 {
PS2X_DECOMP(0x206178, AddNamedEntry_702D18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    constexpr uint32_t kList = 0x702D18u;
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    g.st32(entry + 0x0u, call(rdram, ctx, runtime, 0x206D58u, {name, 0u}));
    g.st32(entry + 0x8u, b);
    g.st32(entry + 0x4u, a);
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t tail = g.ld32(kList + 0x8u);
    g.st32(link + 0x0u, entry);
    g.st32(link + 0x8u, tail);
    g.st32(link + 0x4u, 0);
    if (tail != 0)
        g.st32(tail + 0x4u, link);
    if (g.ld32(kList + 0x4u) == 0)
        g.st32(kList + 0x4u, link);
    g.st32(kList + 0x8u, link);
    const uint32_t count = g.ld32(kList + 0x0u) + 1u;
    g.st32(kList + 0x0u, count);
    ret(ctx, count);
}
} // namespace fn_00206178

// ===== 0x206238 DestroyList_735570 (was 00206238_DestroyList_735570.cpp) =====
// 0x206238 DestroyList_735570(): destructor of the static list at 0x735570 {+0 count, +4 head, +8 tail, +0xC vtable}: sets
// the vtable to 0x6A3EE8, then unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the
// head, counting down. The link's fields are re-read for the second half of the unlink, as the game does.
#include "ps2x_decomp.h"
namespace fn_00206238 {
PS2X_DECOMP(0x206238, DestroyList_735570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    constexpr uint32_t kList = 0x735570u;
    g.st32(kList + 0xCu, 0x6A3EE8u);
    for (uint32_t link = g.ld32(kList + 0x4u); link != 0; link = g.ld32(kList + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : kList + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : kList + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(kList + 0x0u, g.ld32(kList + 0x0u) - 1u);
    }
    ret(ctx, 0);
}
} // namespace fn_00206238

// ===== 0x2062D0 SetVtable28AndCall205740 (was 002062d0_SetVtable28AndCall205740.cpp) =====
// 0x2062D0 SetVtable28AndCall205740(obj): the word at obj+0x28 = 0x6A3F18, then 0x205740(obj) (tail).
#include "ps2x_decomp.h"
namespace fn_002062d0 {
PS2X_DECOMP(0x2062D0, SetVtable28AndCall205740, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x28u, 0x6A3F18u);
    setReg(ctx, 2, 0x6A3F18u);
    setReg(ctx, 3, arg(ctx, 0));
    call(rdram, ctx, runtime, 0x205740u);
    retVoid(ctx);
}
} // namespace fn_002062d0

// ===== 0x2062F8 Dtor_6A3F00 (was 002062f8_Dtor_6A3F00.cpp) =====
// 0x2062F8 Dtor_6A3F00(obj, flags): obj+0x28 = vtable 0x6A3F00; when obj+0x34 is set and obj+0x2C holds something,
// 0x202350(word obj+0x2C); then 0x205740(obj, flags) (the base destructor).
#include "ps2x_decomp.h"
namespace fn_002062f8 {
PS2X_DECOMP(0x2062F8, Dtor_6A3F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    st32(rdram, obj + 0x28u, 0x6A3F00u);
    setReg(ctx, 2, 0x6A3F00u);
    if (ld32(rdram, obj + 0x34u) != 0)
    {
        const uint32_t owned = ld32(rdram, obj + 0x2Cu);
        if (owned != 0)
            call(rdram, ctx, runtime, 0x202350u, {owned});
    }
    call(rdram, ctx, runtime, 0x205740u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_002062f8

// ===== 0x206358 Dtor_6A3EE8 (was 00206358_Dtor_6A3EE8.cpp) =====
// 0x206358 Dtor_6A3EE8(list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable
// to 0x6A3EE8, unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the head (the
// link's fields re-read for the second half of the unlink, as the game does), then frees the list itself when
// flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"
namespace fn_00206358 {
PS2X_DECOMP(0x206358, Dtor_6A3EE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(list + 0xCu, 0x6A3EE8u);
    for (uint32_t link = g.ld32(list + 0x4u); link != 0; link = g.ld32(list + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : list + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : list + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(list + 0x0u, g.ld32(list + 0x0u) - 1u);
    }
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
} // namespace fn_00206358

// ===== 0x206408 Dtor_6A3ED0 (was 00206408_Dtor_6A3ED0.cpp) =====
// 0x206408 Dtor_6A3ED0(list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable
// to 0x6A3ED0, unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the head (the
// link's fields re-read for the second half of the unlink, as the game does), then frees the list itself when
// flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"
namespace fn_00206408 {
PS2X_DECOMP(0x206408, Dtor_6A3ED0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(list + 0xCu, 0x6A3ED0u);
    for (uint32_t link = g.ld32(list + 0x4u); link != 0; link = g.ld32(list + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : list + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : list + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(list + 0x0u, g.ld32(list + 0x0u) - 1u);
    }
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
} // namespace fn_00206408

// ===== 0x2064B8 StaticInit_2055D0 (was 002064b8_StaticInit_2055D0.cpp) =====
// 0x2064B8 StaticInit_2055D0(): runs the file's static constructors: 0x2055D0(1, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)).
#include "ps2x_decomp.h"
namespace fn_002064b8 {
PS2X_DECOMP(0x2064B8, StaticInit_2055D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2055D0u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_002064b8

// ===== 0x2064D8 StaticDestroy_2055D0 (was 002064d8_StaticDestroy_2055D0.cpp) =====
// 0x2064D8 StaticDestroy_2055D0(): runs the file's static destructors: 0x2055D0(0, 0xFFFF) (__static_initialization_and_destruction_0(initialize, priority)).
#include "ps2x_decomp.h"
namespace fn_002064d8 {
PS2X_DECOMP(0x2064D8, StaticDestroy_2055D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2055D0u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_002064d8

// ===== 0x2064F8 OpenBufferStream_2064F8 (was 002064f8_OpenBufferStream_2064F8.cpp) =====
// 0x2064F8 OpenBufferStream(source, sink, user): with all three given, a 0x2060-byte stream state (0x2023C0(0x2060,
// 2)) {+0 source, +4 sink, +0x2010 user, +0x2040 / +0x2044 the callbacks 0x206608 / 0x206628, the rest it uses 0}
// whose +0x2018 block is set up by Call212570Mode15(state+0x2018, 0x6A3F30, 0x48), then a custom RenderWare stream
// (NewStreamObject24DAB8(4, 1, table)) over the stack table {0x206648, 0x206680, 0x206868, 0x206870, state}.
// Returns the stream, or 0 when an argument is 0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_002064f8 {
PS2X_DECOMP(0x2064F8, OpenBufferStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), sink = arg(ctx, 1), user = arg(ctx, 2);
    const Frame frame(ctx, 0x70);

    if (source == 0 || sink == 0 || user == 0)
        return ret(ctx, 0);
    const uint32_t state = call(rdram, ctx, runtime, 0x2023C0u, {0x2060u, 2u});
    g.st32(state + 0x2040u, 0x206608u);
    g.st32(state + 0x2044u, 0x206628u);
    g.st32(state + 0x0u, source);
    g.st32(state + 0x4u, sink);
    g.st32(state + 0x2010u, user);
    g.st32(state + 0x2008u, 0);
    g.st32(state + 0x200Cu, 0);
    g.st32(state + 0x2014u, 0);
    g.st32(state + 0x2048u, 0);
    g.st32(state + 0x201Cu, 0);
    g.st32(state + 0x2018u, 0);
    setReg(ctx, 3, 0x206608u);
    setReg(ctx, 7, 0x206628u);
    call(rdram, ctx, runtime, 0x214348u, {state + 0x2018u, 0x6A3F30u, 0x48u}); // Call212570Mode15
    const uint32_t table = frame.at(0);
    g.st32(table + 0x8u, 0x206868u);
    g.st32(table + 0x0u, 0x206648u);
    g.st32(table + 0x4u, 0x206680u);
    g.st32(table + 0xCu, 0x206870u);
    g.st32(table + 0x10u, state);
    setReg(ctx, 2, 0x206680u);
    setReg(ctx, 3, 0x206648u);
    setReg(ctx, 7, 0x206870u);
    (static_cast<void>(call(rdram, ctx, runtime, 0x24DAB8u, {4u, 1u, table})), retVoid(ctx)); // NewStreamObject24DAB8
}
} // namespace fn_002064f8

// ===== 0x2065F8 GetWord2014Of1C (was 002065f8_GetWord2014Of1C.cpp) =====
// 0x2065F8 GetWord2014Of1C(obj): the word at (word obj+0x1C)+0x2014.
#include "ps2x_decomp.h"
namespace fn_002065f8 {
PS2X_DECOMP(0x2065F8, GetWord2014Of1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t inner = ld32(rdram, arg(ctx, 0) + 0x1Cu);
    setReg(ctx, 3, inner);
    ret(ctx, ld32(rdram, inner + 0x2014u));
}
} // namespace fn_002065f8
