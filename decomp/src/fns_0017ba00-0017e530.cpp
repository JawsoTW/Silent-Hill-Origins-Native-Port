// Hand-written game functions 0x17BA00 to 0x17E530 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x17BA00 FindThenApply_17BA00
//   0x17BA40 CallOnOwnerList_17BA40
//   0x17BA68 FindThenApply_17BA68
//   0x17BAA8 Call25E7F8OnItem
//   0x17BAD0 FindThenApply_17BAD0
//   0x17BB18 Call218558OnItem
//   0x17BB88 SetField2C
//   0x17BBA8 StaticConstructors_17BBA8
//   0x17BBC8 StaticDestructors_17BBC8
//   0x17BBE8 Construct_17BBE8
//   0x17BD18 Destruct_17BD18
//   0x17BFC0 ReadRecords_17BFC0
//   0x17C210 HandleMessage_17C210
//   0x17C4C8 Finish_17C4C8
//   0x17C5C0 FileStatics_17C5C0
//   0x17C638 New17BBE8_17C638
//   0x17C680 DoNothing_17C680
//   0x17C688 StaticConstructors_17C688
//   0x17C6A8 StaticDestructors_17C6A8
//   0x17C6C8 Construct_17C6C8
//   0x17C868 HandleMessage_17C868
//   0x17CCB0 ClearTable338760Once
//   0x17CD10 StaticRefs_17CD10
//   0x17CE68 CreateSingleton_17CE68
//   0x17CEA8 DestroyMessageUser_17CEA8
//   0x17CFC0 TakeField8
//   0x17CFD8 ClearTable338760
//   0x17D008 DoNothing_17D008
//   0x17D018 DestroyStatics_17D018
//   0x17D038 StaticDestructors_17D038
//   0x17D058 FileStatics_17D058
//   0x17D0D0 New17D138_17D0D0
//   0x17D120 SetGlobal338850To1
//   0x17D138 Construct_17D138
//   0x17D1F0 Destruct_17D1F0
//   0x17D298 CallThenOnPart44_17D298
//   0x17D2D8 CallThenOnPart44_17D2D8
//   0x17D318 StaticConstructors_17D318
//   0x17D338 StaticDestructors_17D338
//   0x17D358 ReadRecords_17D358
//   0x17D428 FileStatics_17D428
//   0x17D4D8 New17D520_17D4D8
//   0x17D520 Construct_17D520
//   0x17D5A8 Destruct_17D5A8
//   0x17D648 StopSoundOnMessage_17D648
//   0x17D6B8 StaticConstructors_17D6B8
//   0x17D6D8 StaticDestructors_17D6D8
//   0x17D6F8 ReadRecords_17D6F8
//   0x17D8B0 FileStatics_17D8B0
//   0x17D928 New17D970_17D928
//   0x17D970 Construct_17D970
//   0x17D9F0 Destruct_17D9F0
//   0x17DAE0 ForwardMessage_17DAE0
//   0x17DB70 StaticConstructors_17DB70
//   0x17DB90 StaticDestructors_17DB90
//   0x17DBB0 ReadRecords_17DBB0
//   0x17DC58 FileStatics_17DC58
//   0x17DCD0 New17DD18_17DCD0
//   0x17DD18 Construct_17DD18
//   0x17DD80 Destruct_17DD80
//   0x17DE08 StopSoundOnMessage_17DE08
//   0x17DE80 StaticConstructors_17DE80
//   0x17DEA0 StaticDestructors_17DEA0
//   0x17DEC0 ReadRecords_17DEC0
//   0x17E088 ReadRecords_17E088
//   0x17E220 FileStatics_17E220
//   0x17E2D8 NewObject_17E2D8
//   0x17E310 InitObject17E310
//   0x17E380 NewObject_17E380
//   0x17E3B8 InitObject697A18
//   0x17E428 GetFloat6BF9A0
//   0x17E440 SetFloat6BF9A0
//   0x17E458 ClearTable6BF9A0
//   0x17E488 ApplyTable_17E488
//   0x17E530 ApplyFloatTable_17E530

// ===== 0x17BA00 FindThenApply_17BA00 (was 0017ba00_FindThenApply_17BA00.cpp) =====
// 0x17BA00 FindThenApply_17BA00(unused, key): found = func_25E558 (0x25E558)(key); when found, func_25E4F8
// (0x25E4F8)(found, key) and returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_0017ba00 {
PS2X_DECOMP(0x17BA00, FindThenApply_17BA00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t key = reg64(ctx, 5);
    setReg64(ctx, 4, key);
    call(rdram, ctx, runtime, 0x25E558u);
    const uint64_t found = reg64(ctx, 2);
    setReg64(ctx, 4, found);
    if (found != 0)
    {
        setReg64(ctx, 5, key);
        call(rdram, ctx, runtime, 0x25E4F8u);
    }
    else
    {
        setReg64(ctx, 2, 0);
    }
    retVoid(ctx);
}
} // namespace fn_0017ba00

// ===== 0x17BA40 CallOnOwnerList_17BA40 (was 0017ba40_CallOnOwnerList_17BA40.cpp) =====
// 0x17BA40 CallOnOwnerList_17BA40(obj, a1, owner): owner defaults to obj->+0x8 when 0; func_25E578
// (0x25E578)(owner->+0x58, a1, owner); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017ba40 {
PS2X_DECOMP(0x17BA40, CallOnOwnerList_17BA40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 6) == 0)
        setReg(ctx, 6, g.ld32(arg(ctx, 0) + 8));
    setReg(ctx, 4, g.ld32(arg(ctx, 2) + 0x58));
    call(rdram, ctx, runtime, 0x25E578u);
    retVoid(ctx);
}
} // namespace fn_0017ba40

// ===== 0x17BA68 FindThenApply_17BA68 (was 0017ba68_FindThenApply_17BA68.cpp) =====
// 0x17BA68 FindThenApply_17BA68(unused, key): found = func_25E7D8 (0x25E7D8)(key); when found, func_25E668
// (0x25E668)(found, key) and returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_0017ba68 {
PS2X_DECOMP(0x17BA68, FindThenApply_17BA68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t key = reg64(ctx, 5);
    setReg64(ctx, 4, key);
    call(rdram, ctx, runtime, 0x25E7D8u);
    const uint64_t found = reg64(ctx, 2);
    setReg64(ctx, 4, found);
    if (found != 0)
    {
        setReg64(ctx, 5, key);
        call(rdram, ctx, runtime, 0x25E668u);
    }
    else
    {
        setReg64(ctx, 2, 0);
    }
    retVoid(ctx);
}
} // namespace fn_0017ba68

// ===== 0x17BAA8 Call25E7F8OnItem (was 0017baa8_Call25E7F8OnItem.cpp) =====
// 0x17BAA8 Call25E7F8OnItem(obj, x, item): item = obj->+8 when item is 0 (all 64 bits); then
// 0x25E7F8(item->+0x58, x, item); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017baa8 {
PS2X_DECOMP(0x17BAA8, Call25E7F8OnItem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 6) == 0)
        setReg(ctx, 6, g.ld32(obj + 8));
    const uint32_t item = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(item + 0x58)}); // x (a1) as it came
    retVoid(ctx);
}
} // namespace fn_0017baa8

// ===== 0x17BAD0 FindThenApply_17BAD0 (was 0017bad0_FindThenApply_17BAD0.cpp) =====
// 0x17BAD0 FindThenApply_17BAD0(unused, key): found = GetAtGpOffset_25E8F8 (0x25E8F8)(key); when found, func_25E898
// (0x25E898)(found, key) and returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_0017bad0 {
PS2X_DECOMP(0x17BAD0, FindThenApply_17BAD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t key = reg64(ctx, 5);
    setReg64(ctx, 4, key);
    call(rdram, ctx, runtime, 0x25E8F8u);
    const uint64_t found = reg64(ctx, 2);
    setReg64(ctx, 4, found);
    if (found != 0)
    {
        setReg64(ctx, 5, key);
        call(rdram, ctx, runtime, 0x25E898u);
    }
    else
    {
        setReg64(ctx, 2, 0);
    }
    retVoid(ctx);
}
} // namespace fn_0017bad0

// ===== 0x17BB18 Call218558OnItem (was 0017bb18_Call218558OnItem.cpp) =====
// 0x17BB18 Call218558OnItem(a, b, c, d): 0 when a is 0 (all 64 bits) or r = 0x178E58(the arguments as they
// came) is 0; else 1 when 0x218558(r, b, c, d) is non-zero (all 64 bits), else 0
#include "ps2x_decomp.h"
namespace fn_0017bb18 {
PS2X_DECOMP(0x17BB18, Call218558OnItem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x178E58u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x218558u, {r, b, c, d});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_0017bb18

// ===== 0x17BB88 SetField2C (was 0017bb88_SetField2C.cpp) =====
// 0x17BB88 SetField2C(obj, value): obj+0x2C = value; then value set: obj+0x30 = 1 and returns 1, value 0 (whole
// register): obj+0x28 = 0 (v0 left as it was).
#include "ps2x_decomp.h"
namespace fn_0017bb88 {
PS2X_DECOMP(0x17BB88, SetField2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x2C, arg(ctx, 1));
    if (reg64(ctx, 5) == 0)
    {
        g.st32(obj + 0x28, 0);
        return retVoid(ctx);
    }
    g.st32(obj + 0x30, 1);
    ret(ctx, 1);
}
} // namespace fn_0017bb88

// ===== 0x17BBA8 StaticConstructors_17BBA8 (was 0017bba8_StaticConstructors_17BBA8.cpp) =====
// 0x17BBA8 StaticConstructors_17BBA8(): runs the static constructors of one source file: func_17AE08 (0x17AE08)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017bba8 {
PS2X_DECOMP(0x17BBA8, StaticConstructors_17BBA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17AE08u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017bba8

// ===== 0x17BBC8 StaticDestructors_17BBC8 (was 0017bbc8_StaticDestructors_17BBC8.cpp) =====
// 0x17BBC8 StaticDestructors_17BBC8(): runs the static destructors of one source file: func_17AE08 (0x17AE08)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017bbc8 {
PS2X_DECOMP(0x17BBC8, StaticDestructors_17BBC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17AE08u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017bbc8

// ===== 0x17BBE8 Construct_17BBE8 (was 0017bbe8_Construct_17BBE8.cpp) =====
// 0x17BBE8 Construct_17BBE8(obj): base constructor ConstructWithVtables_171AD8 (0x171AD8), vtables 0x696FD8 (+0x34)
// / 0x696FB8 (+0x3C), clears the refs +0xF8 / +0x100 / +0x108 (ClearRef 0x1FEF98) and the fields, +0x11C = 1, then
// fills the free list at +0x120 {head +0, count +4, capacity +0x10 = 4, +0x14 = 4} with +0x130 nodes of 0x14 bytes
// (Alloc 0x2023C0 with 2; next +0xC, prev +0x10, pushed at the head), +0x138 = 1, +0x14C = 0, and registers the name
// 0x6BF8B0 on the list +0x38 (Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000). Returns obj.
#include "ps2x_decomp.h"
namespace fn_0017bbe8 {
PS2X_DECOMP(0x17BBE8, Construct_17BBE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t pool = obj + 0x120;
    call(rdram, ctx, runtime, 0x171AD8u);
    g.st32(obj + 0x34, 0x696FD8u);
    g.st32(obj + 0x3C, 0x696FB8u);
    setReg(ctx, 2, 0x696FB8u);
    setReg(ctx, 3, 0x696FD8u);
    for (uint32_t off : {0xF8u, 0x100u, 0x108u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    g.st32(obj + 0x110, 0);
    g.st32(obj + 0x114, 0);
    g.st32(pool, 0);
    g.st32(pool + 4, 0);
    g.st32(obj + 0x11C, 1);
    for (uint32_t off : {0x128u, 0x12Cu, 0x168u, 0x16Cu, 0xF0u, 0xF4u, 0x118u, 0x160u, 0x164u})
        g.st32(obj + off, 0);
    g.st32(pool + 0x14, 4);
    g.st32(pool + 0x10, 4);
    // the game's order of loads and stores is kept (a node may overlap the pool)
    uint32_t made = 0;
    bool more;
    do
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x14, 2});
        const uint32_t oldHead = g.ld32(pool);
        g.st32(node + 0xC, 0);
        g.st32(node + 0x10, 0);
        if (oldHead != 0)
            g.st32(oldHead + 0x10, node);
        const uint32_t head = g.ld32(pool);
        ++made;
        g.st32(node + 0x10, 0);
        g.st32(node + 0xC, head);
        g.st32(pool, node);
        const uint32_t count = g.ld32(pool + 4) + 1;
        more = made < g.ld32(pool + 0x10);
        g.st32(pool + 4, count);
    } while (more);
    g.st32(obj + 0x14C, 0);
    g.st32(obj + 0x138, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF8B0u, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_0017bbe8

// ===== 0x17BD18 Destruct_17BD18 (was 0017bd18_Destruct_17BD18.cpp) =====
// 0x17BD18 Destruct_17BD18(obj, flags): the destructor of the object HandleMessage_17C210 serves. Sets the vtables
// (+0x3C = 0x696FB8, +0x34 = 0x696FD8), clears +0xF0 / +0xF4 / +0x160 / +0x164, moves every used node (list
// obj+0x128) back to the free list obj+0x120 and resets the counts, drops the named object obj+0x16C (FindByName
// 0x204530, DecCountChain20 0x2049A0), releases the refs 0x6BF8B0 / +0xF8 / +0x100 held by obj+0x38 (ReleaseRef
// 0x1FEC30) and resets +0xF8 / +0x100 / +0x108 (0x1FEB08), then unlinks and frees every node of both lists (count,
// head; nodes link next +0xC / prev +0x10), frees any left, destroys the three refs (DeletingDtor_1FEFB0 (x, 2)) and
// ends in SetVtables_171B18 (0x171B18)(obj, flags), whose answer it returns.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0017bd18 {
PS2X_DECOMP(0x17BD18, Destruct_17BD18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t freeList = obj + 0x120, usedList = obj + 0x128;

    g.st32(obj + 0x3C, 0x696FB8u);
    g.st32(obj + 0x34, 0x696FD8u);
    g.st32(obj + 0xF0, 0);
    g.st32(obj + 0xF4, 0);
    g.st32(obj + 0x160, 0);
    g.st32(obj + 0x164, 0);
    // every used node goes back on the front of the free list
    for (uint32_t node = g.ld32(usedList); node != 0;)
    {
        const uint32_t next = g.ld32(node + 0xC);
        const uint32_t head = g.ld32(freeList);
        if (head != 0)
            g.st32(head + 0x10, node);
        g.st32(node + 0x10, 0);
        g.st32(node + 0xC, g.ld32(freeList));
        g.st32(freeList, node);
        g.st32(freeList + 4, g.ld32(freeList + 4) + 1);
        node = next;
    }
    const uint32_t capacity = g.ld32(obj + 0x130);
    g.st32(usedList, 0);
    g.st32(obj + 0x134, capacity);
    g.st32(usedList + 4, 0);

    setReg(ctx, 6, freeList); // a2 still holds the free list
    const uint32_t named = call(rdram, ctx, runtime, 0x204530u, {g.ld32(obj + 0x16C)});
    if (named != 0)
        call(rdram, ctx, runtime, 0x2049A0u, {named});
    const uint32_t holder = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6BF8B0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x108});

    // unlinks and frees the first node of a list {head, count} until it is empty
    const auto empty = [&](uint32_t list) {
        for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(list))
        {
            const uint32_t prev = g.ld32(node + 0x10);
            if (prev != 0)
                g.st32(prev + 0xC, g.ld32(node + 0xC));
            const uint32_t next = g.ld32(node + 0xC);
            if (next != 0)
                g.st32(next + 0x10, g.ld32(node + 0x10));
            if (g.ld32(list) == node)
                g.st32(list, g.ld32(node + 0xC));
            g.st32(list + 4, g.ld32(list + 4) - 1);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
        }
    };
    empty(freeList);
    empty(usedList);
    // frees whatever is still chained from a head
    const auto freeChain = [&](uint32_t node) {
        while (node != 0)
        {
            const uint32_t next = g.ld32(node + 0xC);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            node = next;
        }
    };
    const uint32_t usedLeft = g.ld32(usedList);
    g.st32(obj + 0x130, 0);
    g.st32(obj + 0x134, 0);
    freeChain(usedLeft);
    freeChain(g.ld32(freeList));
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x108, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x100, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xF8, 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x171B18u, {obj, flags})), retVoid(ctx));
}
} // namespace fn_0017bd18

// ===== 0x17BFC0 ReadRecords_17BFC0 (was 0017bfc0_ReadRecords_17BFC0.cpp) =====
// 0x17BFC0 ReadRecords_17BFC0(obj, src): the base Call170690_171B48 (0x171B48)(obj, src), then opens the chunk reader at
// the stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF8D8)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x696F70): types 0 / 1 / 11 / 12 / 13 point obj+0xF0 / +0xF4 / +0x160 / +0x164 / +0x168
// at the data string (0 for an empty one), type 15 points obj+0x16C at the data, types 2 / 3 assign the refs obj+0xF8 /
// +0x100 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)), type 4 names the ref obj+0x108 (Call1FEB08Then1FE690
// (0x1FF380)(ref, data, 0)), types 5 / 7 / 9 copy the data word to obj+0x11C / +0x150 / +0x13C, types 8 / 10 the data
// float to obj+0x154 / +0x140, and types 6 / 14 / 16 store "data word set" in obj+0x110 / +0x114 / +0x148. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
namespace fn_0017bfc0 {
PS2X_DECOMP(0x17BFC0, ReadRecords_17BFC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x171B48u);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF8D8u)});
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    // a string field points at the data, or holds 0 when the string is empty
    const auto setString = [&](uint32_t field, uint32_t data) {
        g.st32(obj + field, data);
        if (data != 0 && int8_t(g.ld8(data)) == 0)
            g.st32(obj + field, 0);
    };
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: setString(0xF0, data); break;
        case 1: setString(0xF4, data); break;
        case 11: setString(0x160, data); break;
        case 12: setString(0x164, data); break;
        case 13: setString(0x168, data); break;
        case 15: g.st32(obj + 0x16C, data); break;
        case 2: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF8, data, 0}); break;
        case 3: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x100, data, 0}); break;
        case 4: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x108, data, 0}); break;
        case 5: g.st32(obj + 0x11C, g.ld32(data)); break;
        case 7: g.st32(obj + 0x150, g.ld32(data)); break;
        case 9: g.st32(obj + 0x13C, g.ld32(data)); break;
        case 8:
            ctx->f[0] = g.ldf(data);
            g.stf(obj + 0x154, ctx->f[0]);
            break;
        case 10:
            ctx->f[0] = g.ldf(data);
            g.stf(obj + 0x140, ctx->f[0]);
            break;
        case 6: g.st32(obj + 0x110, g.ld32(data) != 0 ? 1 : 0); break;
        case 14: g.st32(obj + 0x114, g.ld32(data) != 0 ? 1 : 0); break;
        case 16: g.st32(obj + 0x148, g.ld32(data) != 0 ? 1 : 0); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0017bfc0

// ===== 0x17C210 HandleMessage_17C210 (was 0017c210_HandleMessage_17C210.cpp) =====
// 0x17C210 HandleMessage_17C210(obj, msg): does nothing while obj+0x118 is set (returns it). Otherwise it lets
// HandleMessage_170540 (0x170540) see the message first, then: the id in *(obj+0xEC) with data takes a node off the
// free list at obj+0x120 (head, count +0x124; nodes link next +0xC / prev +0x10), pushes it on the used list at
// obj+0x128 (count +0x12C), drops the free count +0x134 and copies the 12 bytes at data+4 into the node; the id in
// obj+0xF8 fires the vtable entry +0x58/+0x5C with obj+0x11C held at 1; the id in obj+0x100 with a weight above 0.2
// asks the vtable entry +0x40/+0x44 about each used node (firing +0x58/+0x5C for the ones it accepts and clearing the
// weight once obj+0x118 is set), then moves every used node back to the free list. The id in 0x6BF8B0 bumps the
// named object obj+0x16C (FindByName 0x204530, IncCountChain20 0x204970) or, when it is missing and the file
// exists (0x205E08), loads it (0x2052A8). Returns what the game leaves in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0017c210 {
PS2X_DECOMP(0x17C210, HandleMessage_17C210, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const uint32_t busy = g.ld32(obj + 0x118);
    if (busy != 0)
        return ret(ctx, busy);
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x170540u); // a0 / a1 still hold obj / msg

    // fires the vtable entry +0x58 / +0x5C (obj adjusted by +0x58, a1 = 0) with obj+0x11C held at 1
    const auto fire = [&]() {
        const uint32_t saved = g.ld32(obj + 0x11C);
        g.st32(obj + 0x11C, 1);
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int16_t adjust = int16_t(g.ld16(vtable + 0x58));
        const uint32_t answer =
            call(rdram, ctx, runtime, g.ld32(vtable + 0x5C), {obj + uint32_t(int32_t(adjust)), 0});
        g.st32(obj + 0x11C, saved);
        return answer;
    };
    const uint32_t freeList = obj + 0x120, usedList = obj + 0x128;
    // pushes a node on the front of a list {head, count}
    const auto push = [&](uint32_t list, uint32_t node) {
        const uint32_t head = g.ld32(list);
        if (head != 0)
            g.st32(head + 0x10, node);
        g.st32(node + 0x10, 0);
        g.st32(node + 0xC, g.ld32(list));
        g.st32(list, node);
        g.st32(list + 4, g.ld32(list + 4) + 1);
    };

    const uint32_t addTag = g.ld32(obj + 0xEC);
    if (addTag != 0 && g.ld32(msg) == g.ld32(addTag))
    {
        const uint32_t id = g.ld32(msg);
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, id);
        const uint32_t node = g.ld32(freeList);
        if (node == 0)
            return ret(ctx, id);
        // unlink it from the free list
        const uint32_t prev = g.ld32(node + 0x10);
        if (prev != 0)
            g.st32(prev + 0xC, g.ld32(node + 0xC));
        const uint32_t next = g.ld32(node + 0xC);
        if (next != 0)
            g.st32(next + 0x10, g.ld32(node + 0x10));
        if (g.ld32(freeList) == node)
            g.st32(freeList, g.ld32(node + 0xC));
        g.st32(freeList + 4, g.ld32(freeList + 4) - 1);
        push(usedList, node);
        g.st32(obj + 0x134, g.ld32(obj + 0x134) - 1);
        // the 12 bytes at data+4 (unaligned ldl / ldr); v0 keeps the first 8 of them
        const uint64_t first = g.ldu64(data + 4);
        const uint32_t last = g.ld32(data + 0xC);
        g.st64(node, first); // sdl / sdr: the node is word aligned, written low byte first
        g.st32(node + 8, last);
        setReg64(ctx, 2, first);
        return retVoid(ctx);
    }

    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0xF8))
        return ret(ctx, fire());
    if (id == g.ld32(obj + 0x100))
    {
        const uint32_t weight = msg + 4;
        ctx->f[0] = asFloat(0x3E4CCCCDu); // 0.2f
        ctx->f[1] = g.ldf(weight);
        // PS2RECOMP-QUIRK: c.lt.s goes through the recompiler's FPU compare.
        if (ps2x_decomp_fpu::lt_s(ctx->f[0], ctx->f[1]))
        {
            for (uint32_t node = g.ld32(usedList); node != 0; node = g.ld32(node + 0xC))
            {
                const uint32_t vtable = g.ld32(obj + 0x34);
                const int16_t adjust = int16_t(g.ld16(vtable + 0x40));
                if (call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {obj + uint32_t(int32_t(adjust)), node}) == 0)
                {
                    setReg(ctx, 5, 0);
                    continue;
                }
                setReg(ctx, 5, 0);
                fire();
                if (g.ld32(obj + 0x118) != 0)
                    g.st32(weight, 0);
            }
        }
        // every used node goes back on the free list
        for (uint32_t node = g.ld32(usedList); node != 0;)
        {
            const uint32_t next = g.ld32(node + 0xC);
            push(freeList, node);
            node = next;
        }
        const uint32_t capacity = g.ld32(obj + 0x130);
        g.st32(usedList, 0);
        g.st32(obj + 0x134, capacity);
        g.st32(usedList + 4, 0);
        return ret(ctx, capacity);
    }
    if (id != g.ld32(0x6BF8B0u))
        return ret(ctx, 0x6C0000u); // the lui left in v0
    const uint32_t name = g.ld32(obj + 0x16C);
    const uint32_t found = call(rdram, ctx, runtime, 0x204530u, {name});
    if (found != 0)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x204970u, {found})), retVoid(ctx));
    const uint32_t exists = call(rdram, ctx, runtime, 0x205E08u, {g.ld32(obj + 0x16C), 0, 0, 1});
    setReg(ctx, 5, 0);
    if (exists == 0)
        return ret(ctx, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x2052A8u, {g.ld32(obj + 0x16C), 0, 0})), retVoid(ctx));
}
} // namespace fn_0017c210

// ===== 0x17C4C8 Finish_17C4C8 (was 0017c4c8_Finish_17C4C8.cpp) =====
// 0x17C4C8 Finish_17C4C8(obj): for an obj that is set up (+0x11C), on (+0xE8) and active (+0xE4): without +0x114 it
// stops everything on 0x3382F0 (StopAll_10C278 (0x10C278)), stops its sound (StopSoundWith_10FA40 (0x10FA40)(+0x16C,
// GetPart40 (0x13C330)(obj))) and hands its results to the list at 0x33870C (func_179FF8 (0x179FF8)(list, +0xF0,
// +0xF4, +0x110, obj + 0x138, obj + 0x14C, obj + 0x160)); with it, func_17A538 (0x17A538)(list, 0). Then +0x168 (if
// set) goes to Send15_17B2F0 (0x17B2F0)(list, it), the sound handle +0x108 is stopped ({handle, 0} to NotifyAndRelease
// (0x1FF460) unless null or empty) and +0x118 = 1. Returns 1, or 0 when it did nothing.
#include "ps2x_decomp.h"
namespace fn_0017c4c8 {
PS2X_DECOMP(0x17C4C8, Finish_17C4C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 0x11C) == 0 || g.ld32(obj + 0xE8) == 0 || g.ld32(obj + 0xE4) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x114) == 0)
    {
        call(rdram, ctx, runtime, 0x10C278u, {g.ld32(0x3382F0u)});
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x13C330u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg(ctx, 4, g.ld32(obj + 0x16C));
        call(rdram, ctx, runtime, 0x10FA40u);
        call(rdram, ctx, runtime, 0x179FF8u,
             {g.ld32(0x33870Cu), g.ld32(obj + 0xF0), g.ld32(obj + 0xF4), g.ld32(obj + 0x110), obj + 0x138, obj + 0x14C,
              obj + 0x160});
    }
    else
    {
        call(rdram, ctx, runtime, 0x17A538u, {g.ld32(0x33870Cu), 0});
    }
    if (const uint32_t message = g.ld32(obj + 0x168); message != 0)
        call(rdram, ctx, runtime, 0x17B2F0u, {g.ld32(0x33870Cu), message});
    const uint32_t handle = g.ld32(obj + 0x108);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        const uint32_t pair = frame.at(0);
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    g.st32(obj + 0x118, 1);
    ret(ctx, 1u);
}
} // namespace fn_0017c4c8

// ===== 0x17C5C0 FileStatics_17C5C0 (was 0017c5c0_FileStatics_17C5C0.cpp) =====
// 0x17C5C0 FileStatics_17C5C0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF8D8 = func_1FC9A8 (0x1FC9A8)(0x697048) and the
// pool
// at 0x6BF8E0 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x697048, New17BBE8_17C638 (0x17C638), 0x170));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0017c5c0 {
PS2X_DECOMP(0x17C5C0, FileStatics_17C5C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF8D8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x697048u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF8E0u, 0x697048u, 0x17C638u, 0x170});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF8E0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0017c5c0

// ===== 0x17C638 New17BBE8_17C638 (was 0017c638_New17BBE8_17C638.cpp) =====
// 0x17C638 New17BBE8_17C638(owner): allocates 0x170 bytes (func_2023C0 (0x2023C0)(0x170, 2)),
// constructs it with func_17BBE8 (0x17BBE8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0017c638 {
PS2X_DECOMP(0x17C638, New17BBE8_17C638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x170, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17BBE8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0017c638

// ===== 0x17C680 DoNothing_17C680 (was 0017c680_DoNothing_17C680.cpp) =====
// 0x17C680 DoNothing_17C680(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0017c680 {
PS2X_DECOMP(0x17C680, DoNothing_17C680, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0017c680

// ===== 0x17C688 StaticConstructors_17C688 (was 0017c688_StaticConstructors_17C688.cpp) =====
// 0x17C688 StaticConstructors_17C688(): runs the static constructors of one source file: func_17C5C0 (0x17C5C0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017c688 {
PS2X_DECOMP(0x17C688, StaticConstructors_17C688, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17C5C0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017c688

// ===== 0x17C6A8 StaticDestructors_17C6A8 (was 0017c6a8_StaticDestructors_17C6A8.cpp) =====
// 0x17C6A8 StaticDestructors_17C6A8(): runs the static destructors of one source file: func_17C5C0 (0x17C5C0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017c6a8 {
PS2X_DECOMP(0x17C6A8, StaticDestructors_17C6A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17C5C0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017c6a8

// ===== 0x17C6C8 Construct_17C6C8 (was 0017c6c8_Construct_17C6C8.cpp) =====
// 0x17C6C8 Construct_17C6C8(obj): obj+0 = 1, +4 = the vtable 0x697358, +8 = 0, ClearTable338760 (0x17CFD8), then
// sets the ten static names 0x6BF8E8 ... 0x6BF930 (func_1FE690 (0x1FE690)(name, text, 0x697170); 0x6BF920 before
// 0x6BF918), takes the refs 0x6BF928, 0x6BF930 and 0x6BF880 into obj (Call1FECD8IfNot701A70 (0x1FF260)(obj, name, 0,
// 0x8000)) and ends with ClearTable338760Once (0x17CCB0)(obj). v0 = obj.
#include "ps2x_decomp.h"
namespace fn_0017c6c8 {
PS2X_DECOMP(0x17C6C8, Construct_17C6C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    static const uint32_t kNames[10][2] = {
        {0x6BF8E8u, 0x697158u}, {0x6BF8F0u, 0x697180u}, {0x6BF8F8u, 0x697198u}, {0x6BF900u, 0x6971B0u},
        {0x6BF908u, 0x6971D0u}, {0x6BF910u, 0x6971E8u}, {0x6BF920u, 0x697200u}, {0x6BF918u, 0x697218u},
        {0x6BF928u, 0x697230u}, {0x6BF930u, 0x697248u}};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 8, 0);
    g.st32(obj + 0, 1);
    g.st32(obj + 4, 0x697358u);
    setReg(ctx, 2, 0x697358u);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x17CFD8u);
    for (const auto &name : kNames)
        call(rdram, ctx, runtime, 0x1FE690u, {name[0], name[1], 0x697170u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF928u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF930u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x17CCB0u, {obj});
    ret(ctx, obj);
}
} // namespace fn_0017c6c8

// ===== 0x17C868 HandleMessage_17C868 (was 0017c868_HandleMessage_17C868.cpp) =====
// 0x17C868 HandleMessage_17C868(obj, msg): by the id *msg:
//  - 0x6BF880: for each of the ten slots at 0x338758 (0x18 bytes: +4 busy, +8 flag, +0xC -> ref) that is not busy,
//    notifies the ref (NotifyAndRelease) with the slot's flag as 0 / 1;
//  - 0x6BF928: adds 1 to setting 9 (GetFloat6BF9A0 / SetFloat6BF9A0);
//  - 0x6BF930: unlocks all fifteen map pages: sets each variable "map_Mp_Asylum1D" .. "map_Mp_Town" (0x697260, 16
//    bytes apart) to 1 (mode 1) in the shared group (FindOrCreate_6B4144) under the name 0x338740.
// Returns the value left in v0 (0x6C0000 from a lui in a delay slot for other ids).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0017c868 {
PS2X_DECOMP(0x17C868, HandleMessage_17C868, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t refPair = frame.at(0);
    const uint32_t id = g.ld32(msg);

    if (id == g.ld32(0x6BF880u))
    {
        uint32_t v0 = 0;
        for (uint32_t k = 0; k < 10; ++k)
        {
            const uint32_t slot = 0x338758u + 0x18 * k;
            if (const uint32_t busy = g.ld32(slot + 4); busy != 0)
            {
                v0 = busy;
                continue;
            }
            const uint32_t ref = g.ld32(g.ld32(slot + 0xC));
            v0 = g.ld32(slot + 8) != 0 ? 1u : 0u;
            g.st32(refPair + 4, v0);
            g.st32(refPair, ref);
            if (ref == g.ld32(0x701A70u))
                continue;
            if ((v0 = g.ld32(ref)) == 0)
                continue;
            v0 = call(rdram, ctx, runtime, 0x1FF460u, {refPair}); // NotifyAndRelease
        }
        return ret(ctx, v0);
    }
    if (id == g.ld32(0x6BF928u))
    {
        // PS2RECOMP-QUIRK: add.s goes through the recompiler's FPU helper.
        call(rdram, ctx, runtime, 0x17E428u, {9}); // GetFloat6BF9A0
        ctx->f[12] = add_s(ctx->f[0], fbits(0x3F800000u));
        return (static_cast<void>(call(rdram, ctx, runtime, 0x17E440u, {9})), retVoid(ctx)); // SetFloat6BF9A0
    }
    if (id != g.ld32(0x6BF930u))
        return ret(ctx, 0x6C0000u);
    uint32_t v0 = 0;
    for (uint32_t k = 0; k < 15; ++k)
    {
        const uint32_t groupName = g.ld32(0x338740u);
        const uint32_t group = v0 = call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144
        if (group == 0)
            continue;
        const uint32_t var = v0 = call(rdram, ctx, runtime, 0x1F4F58u, {group, groupName, 1}); // FindOrAddByName
        if (var == 0)
            continue;
        v0 = call(rdram, ctx, runtime, 0x1F4BB8u, {var, 0x697260u + 0x10 * k, 1}); // Call1F5080Mode1Ref
    }
    ret(ctx, v0);
}
} // namespace fn_0017c868

// ===== 0x17CCB0 ClearTable338760Once (was 0017ccb0_ClearTable338760Once.cpp) =====
// 0x17CCB0 ClearTable338760Once(obj): unless obj+8 is set (then returns 0x340000): word +0x14 of each of the ten
// 24-byte entries at 0x338758 is cleared when its +4 is 0 or 1; then obj+8 = 1, returns 1.
#include "ps2x_decomp.h"
namespace fn_0017ccb0 {
PS2X_DECOMP(0x17CCB0, ClearTable338760Once, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 8) != 0)
        return ret(ctx, 0x340000u);
    for (uint32_t at = 0x33876Cu, i = 0; i < 10; ++i, at += 0x18)
    {
        const uint32_t k = g.ld32(at - 0x10);
        if (k == 0 || k == 1)
            g.st32(at, 0);
    }
    g.st32(obj + 8, 1);
    ret(ctx, 1);
}
} // namespace fn_0017ccb0

// ===== 0x17CD10 StaticRefs_17CD10 (was 0017cd10_StaticRefs_17CD10.cpp) =====
// 0x17CD10 StaticRefs_17CD10(initialize, priority): the static init / destroy of the ten refs 0x6BF8E8..0x6BF930
// (8 bytes each). Only for priority 0xFFFF: initialize != 0 clears them (ClearRef 0x1FEF98, first to last), else
// deletes them (DeletingDtor_1FEFB0 0x1FEFB0 with 2, last to first).
#include "ps2x_decomp.h"
namespace fn_0017cd10 {
PS2X_DECOMP(0x17CD10, StaticRefs_17CD10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    const uint32_t initialize = arg(ctx, 0);
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
        return retVoid(ctx);
    if (initialize != 0)
    {
        for (uint32_t ref = 0x6BF8E8u; ref <= 0x6BF930u; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (uint32_t ref = 0x6BF930u; ref >= 0x6BF8E8u; ref -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0017cd10

// ===== 0x17CE68 CreateSingleton_17CE68 (was 0017ce68_CreateSingleton_17CE68.cpp) =====
// 0x17CE68 CreateSingleton_17CE68(): allocates 0xC bytes (func_2023C0 (0x2023C0)(0xC, 2)),
// constructs it (func_17C6C8 (0x17C6C8)) and keeps it in the word at 0x338754; returns it
#include "ps2x_decomp.h"
namespace fn_0017ce68 {
PS2X_DECOMP(0x17CE68, CreateSingleton_17CE68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xC, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x17C6C8u, {memory});
    g.st32(0x338754u, made);
    retVoid(ctx);
}
} // namespace fn_0017ce68

// ===== 0x17CEA8 DestroyMessageUser_17CEA8 (was 0017cea8_DestroyMessageUser_17CEA8.cpp) =====
// 0x17CEA8 DestroyMessageUser_17CEA8(obj, flags): destructor: sets the vtable +4 to 0x697358, hands back what +8
// holds (TakeField8_17CFC0), lets go of its references to the message words 0x6BF880, 0x6BF928 and 0x6BF930
// (ReleaseRef(obj, word)), clears the message words 0x6BF8E8..0x6BF930 (ClearRef_1FEB08, in the game's order),
// then DoNothing_17D008(obj) and the base destructor Dtor_6A35D0(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0017cea8 {
PS2X_DECOMP(0x17CEA8, DestroyMessageUser_17CEA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x697358u);
    setReg64(ctx, 16, objReg);
    setReg64(ctx, 19, flagsReg);
    g.st32(obj + 4u, 0x697358u);
    call(rdram, ctx, runtime, 0x17CFC0u, {}); // TakeField8_17CFC0(obj)
    setReg(ctx, 18, 0x6BF928u);
    setReg(ctx, 17, 0x6BF930u);
    for (uint32_t word : {0x6BF880u, 0x6BF928u, 0x6BF930u})
    {
        setReg64(ctx, 4, objReg);
        setReg(ctx, 5, word);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(obj, word)
    }
    for (uint32_t word : {0x6BF8E8u, 0x6BF8F0u, 0x6BF8F8u, 0x6BF900u, 0x6BF908u, 0x6BF910u, 0x6BF920u, 0x6BF918u, 0x6BF928u, 0x6BF930u})
    {
        setReg(ctx, 4, word);
        call(rdram, ctx, runtime, 0x1FEB08u, {}); // ClearRef_1FEB08(word)
    }
    setReg64(ctx, 4, objReg);
    call(rdram, ctx, runtime, 0x17D008u, {}); // DoNothing_17D008(obj)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x1FF188u, {}); // Dtor_6A35D0(obj, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0017cea8

// ===== 0x17CFC0 TakeField8 (was 0017cfc0_TakeField8.cpp) =====
// 0x17CFC0 TakeField8(obj): returns obj+8 and clears it.
#include "ps2x_decomp.h"
namespace fn_0017cfc0 {
PS2X_DECOMP(0x17CFC0, TakeField8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t old = g.ld32(obj + 8);
    if (old != 0)
        g.st32(obj + 8, 0);
    ret(ctx, old);
}
} // namespace fn_0017cfc0

// ===== 0x17CFD8 ClearTable338760 (was 0017cfd8_ClearTable338760.cpp) =====
// 0x17CFD8 ClearTable338760(): zeroes words +0 and +0xC of the ten 24-byte entries at 0x338760.
#include "ps2x_decomp.h"
namespace fn_0017cfd8 {
PS2X_DECOMP(0x17CFD8, ClearTable338760, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t at = 0x33876Cu;
    for (int i = 0; i < 10; ++i, at += 0x18)
    {
        g.st32(at - 0xC, 0);
        g.st32(at, 0);
    }
    ret(ctx, at);
}
} // namespace fn_0017cfd8

// ===== 0x17D008 DoNothing_17D008 (was 0017d008_DoNothing_17D008.cpp) =====
// 0x17D008 DoNothing_17D008(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0017d008 {
PS2X_DECOMP(0x17D008, DoNothing_17D008, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0017d008

// ===== 0x17D018 DestroyStatics_17D018 (was 0017d018_DestroyStatics_17D018.cpp) =====
// 0x17D018 DestroyStatics_17D018(): the file's static destructor (called from the .dtors list): StaticRefs_17CD10(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_0017d018 {
PS2X_DECOMP(0x17D018, DestroyStatics_17D018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x17CD10u, {}); // StaticRefs_17CD10(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0017d018

// ===== 0x17D038 StaticDestructors_17D038 (was 0017d038_StaticDestructors_17D038.cpp) =====
// 0x17D038 StaticDestructors_17D038(): runs the static destructors of one source file: func_17CD10 (0x17CD10)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017d038 {
PS2X_DECOMP(0x17D038, StaticDestructors_17D038, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17CD10u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017d038

// ===== 0x17D058 FileStatics_17D058 (was 0017d058_FileStatics_17D058.cpp) =====
// 0x17D058 FileStatics_17D058(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF938 = func_1FC9A8 (0x1FC9A8)(0x697420) and the
// pool
// at 0x6BF940 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x697420, New17D138_17D0D0 (0x17D0D0), 0x84));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0017d058 {
PS2X_DECOMP(0x17D058, FileStatics_17D058, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF938u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x697420u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF940u, 0x697420u, 0x17D0D0u, 0x84});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF940u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0017d058

// ===== 0x17D0D0 New17D138_17D0D0 (was 0017d0d0_New17D138_17D0D0.cpp) =====
// 0x17D0D0 New17D138_17D0D0(owner): allocates 0x84 bytes (func_2023C0 (0x2023C0)(0x84, 2)),
// constructs it with func_17D138 (0x17D138)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0017d0d0 {
PS2X_DECOMP(0x17D0D0, New17D138_17D0D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x84, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17D138u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0017d0d0

// ===== 0x17D120 SetGlobal338850To1 (was 0017d120_SetGlobal338850To1.cpp) =====
// 0x17D120 SetGlobal338850To1(): the word at 0x338850 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_0017d120 {
PS2X_DECOMP(0x17D120, SetGlobal338850To1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x338850u, 1);
    ret(ctx, 1);
}
} // namespace fn_0017d120

// ===== 0x17D138 Construct_17D138 (was 0017d138_Construct_17D138.cpp) =====
// 0x17D138 Construct_17D138(obj, x): base constructor func_13C168 (0x13C168)(obj), the member +0x44
// (InitObject689BB0 (0x107A68)) set up with func_107070 (0x107070)(obj + 0x44, x, 0x6973D8), +0x80 = GetField20
// (0x107B60)(member), Reset_107C40 (0x107C40)(member), vtables +0x3C = 0x6973B8, +0x34 = 0x6973D8, +0x7C = 0x697378;
// joins the per-frame list (func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000)); the word 0x338854 =
// obj->+0x80; returns obj
#include "ps2x_decomp.h"
namespace fn_0017d138 {
PS2X_DECOMP(0x17D138, Construct_17D138, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), member = obj + 0x44;
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x107A68u, {member});
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0x3C, 0x6973B8u);
    g.st32(obj + 0x34, 0x6973D8u);
    g.st32(obj + 0x7C, 0x697378u);
    setReg(ctx, 4, member);
    setReg64(ctx, 5, x);
    setReg(ctx, 6, 0x6973D8u);
    call(rdram, ctx, runtime, 0x107070u);
    call(rdram, ctx, runtime, 0x107B60u, {member});
    g.st32(obj + 0x80, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x107C40u, {member});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(0x338854u, g.ld32(obj + 0x80));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0017d138

// ===== 0x17D1F0 Destruct_17D1F0 (was 0017d1f0_Destruct_17D1F0.cpp) =====
// 0x17D1F0 Destruct_17D1F0(obj, flags): vtables +0x7C = 0x697378, +0x3C = 0x6973B8, +0x34 = 0x6973D8; clears the word
// 0x338854 when it holds obj->+0x80; destroys +0x80 (func_2557E0 (0x2557E0)) when set and clears it; leaves the
// per-frame list (func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880)), destroys the member +0x44 (Destroy_107AB8
// (0x107AB8)(obj + 0x44, 0)); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0017d1f0 {
PS2X_DECOMP(0x17D1F0, Destruct_17D1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x7C, 0x697378u);
    g.st32(obj + 0x3C, 0x6973B8u);
    g.st32(obj + 0x34, 0x6973D8u);
    if (g.ld32(obj + 0x80) == g.ld32(0x338854u))
        g.st32(0x338854u, 0);
    if (const uint32_t thing = g.ld32(obj + 0x80); thing != 0)
    {
        call(rdram, ctx, runtime, 0x2557E0u, {thing});
        g.st32(obj + 0x80, 0);
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x107AB8u, {obj + 0x44, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0017d1f0

// ===== 0x17D298 CallThenOnPart44_17D298 (was 0017d298_CallThenOnPart44_17D298.cpp) =====
// 0x17D298 CallThenOnPart44_17D298(obj, x): func_13C2F0 (0x13C2F0)(obj, x), then func_107B18
// (0x107B18)(obj + 0x44, x); returns what the second returns
#include "ps2x_decomp.h"
namespace fn_0017d298 {
PS2X_DECOMP(0x17D298, CallThenOnPart44_17D298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x13C2F0u);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x107B18u, {obj + 0x44u});
    retVoid(ctx);
}
} // namespace fn_0017d298

// ===== 0x17D2D8 CallThenOnPart44_17D2D8 (was 0017d2d8_CallThenOnPart44_17D2D8.cpp) =====
// 0x17D2D8 CallThenOnPart44_17D2D8(obj, x): func_13BF68 (0x13BF68)(obj, x), then func_107270
// (0x107270)(obj + 0x44, x); returns what the second returns
#include "ps2x_decomp.h"
namespace fn_0017d2d8 {
PS2X_DECOMP(0x17D2D8, CallThenOnPart44_17D2D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x107270u, {obj + 0x44u});
    retVoid(ctx);
}
} // namespace fn_0017d2d8

// ===== 0x17D318 StaticConstructors_17D318 (was 0017d318_StaticConstructors_17D318.cpp) =====
// 0x17D318 StaticConstructors_17D318(): runs the static constructors of one source file: func_17D058 (0x17D058)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017d318 {
PS2X_DECOMP(0x17D318, StaticConstructors_17D318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17D058u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017d318

// ===== 0x17D338 StaticDestructors_17D338 (was 0017d338_StaticDestructors_17D338.cpp) =====
// 0x17D338 StaticDestructors_17D338(): runs the static destructors of one source file: func_17D058 (0x17D058)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017d338 {
PS2X_DECOMP(0x17D338, StaticDestructors_17D338, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17D058u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017d338

// ===== 0x17D358 ReadRecords_17D358 (was 0017d358_ReadRecords_17D358.cpp) =====
// 0x17D358 ReadRecords_17D358(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF958)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x48, its data, 0); type 1 stores
// DuplicateString (0x206D58)(its data, 0) at obj+0x44. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0017d358 {
PS2X_DECOMP(0x17D358, ReadRecords_17D358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF958u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x48, record + 8, 0});
        else if (type == 1)
            g.st32(obj + 0x44, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0017d358

// ===== 0x17D428 FileStatics_17D428 (was 0017d428_FileStatics_17D428.cpp) =====
// 0x17D428 FileStatics_17D428(initialize, priority): only for priority 0xFFFF: initialize != 0 clears the refs
// 0x6BF948 and 0x6BF950 (ClearRef (0x1FEF98)), sets the word 0x6BF958 = func_1FC9A8 (0x1FC9A8)(0x6974D0) and makes
// the pool 0x6BF960 (func_1FE1A8 (0x1FE1A8)(0x6BF960, 0x6974D0, 0x17D4D8, 0x50)); initialize == 0 destroys them in
// reverse order (func_1FD730 (0x1FD730)(pool, 2), DeletingDtor (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"
namespace fn_0017d428 {
PS2X_DECOMP(0x17D428, FileStatics_17D428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF948u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF950u});
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x6974D0u});
        g.st32(0x6BF958u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF960u, 0x6974D0u, 0x17D4D8u, 0x50});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BF960u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF950u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF948u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0017d428

// ===== 0x17D4D8 New17D520_17D4D8 (was 0017d4d8_New17D520_17D4D8.cpp) =====
// 0x17D4D8 New17D520_17D4D8(owner): allocates 0x50 bytes (func_2023C0 (0x2023C0)(0x50, 2)),
// constructs it with func_17D520 (0x17D520)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0017d4d8 {
PS2X_DECOMP(0x17D4D8, New17D520_17D4D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x50, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17D520u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0017d4d8

// ===== 0x17D520 Construct_17D520 (was 0017d520_Construct_17D520.cpp) =====
// 0x17D520 Construct_17D520(obj): base constructor func_13C168 (0x13C168)(obj), +0x44 = 0, vtables +0x3C = 0x697468 and
// +0x34 = 0x697488, the ref at +0x48 cleared (ClearRef (0x1FEF98)), then func_1FE690 (0x1FE690)(0x6BF948, 0x697430,
// 0x697440) and func_1FE690(0x6BF950, 0x697448, 0x697458); returns obj
#include "ps2x_decomp.h"
namespace fn_0017d520 {
PS2X_DECOMP(0x17D520, Construct_17D520, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x697468u);
    g.st32(obj + 0x34, 0x697488u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF948u, 0x697430u, 0x697440u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF950u, 0x697448u, 0x697458u});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0017d520

// ===== 0x17D5A8 Destruct_17D5A8 (was 0017d5a8_Destruct_17D5A8.cpp) =====
// 0x17D5A8 Destruct_17D5A8(obj, flags): vtables +0x3C = 0x697468 and +0x34 = 0x697488; frees obj->+0x44
// (func_2022E0 (0x2022E0)); func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x48); func_1FEB08 (0x1FEB08) on obj + 0x48 and
// the globals 0x6BF948 and 0x6BF950; destroys the member +0x48 (DeletingDtor (0x1FEFB0)(obj + 0x48, 2)); then the
// base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0017d5a8 {
PS2X_DECOMP(0x17D5A8, Destruct_17D5A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x697468u);
    g.st32(obj + 0x34, 0x697488u);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF948u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF950u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x48, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0017d5a8

// ===== 0x17D648 StopSoundOnMessage_17D648 (was 0017d648_StopSoundOnMessage_17D648.cpp) =====
// 0x17D648 StopSoundOnMessage_17D648(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj); when msg->+0 is obj->+0x48,
// stops the sound handle at the word 0x6BF948 with func_1FF460 (0x1FF460)(&{handle, obj->+0x44}) (not for the
// "none" handle at 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"
namespace fn_0017d648 {
PS2X_DECOMP(0x17D648, StopSoundOnMessage_17D648, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(obj + 0x48);
    setReg(ctx, 2, id);
    if (g.ld32(msg) == id)
    {
        const uint32_t handle = g.ld32(0x6BF948u);
        const uint32_t value = g.ld32(obj + 0x44);
        setReg(ctx, 2, 0x6C0000u);
        if (handle != g.ld32(0x701A70u))
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
            {
                g.st32(frame.at(0), handle);
                g.st32(frame.at(4), value);
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            }
        }
    }
    retVoid(ctx);
}
} // namespace fn_0017d648

// ===== 0x17D6B8 StaticConstructors_17D6B8 (was 0017d6b8_StaticConstructors_17D6B8.cpp) =====
// 0x17D6B8 StaticConstructors_17D6B8(): runs the static constructors of one source file: func_17D428 (0x17D428)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017d6b8 {
PS2X_DECOMP(0x17D6B8, StaticConstructors_17D6B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17D428u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017d6b8

// ===== 0x17D6D8 StaticDestructors_17D6D8 (was 0017d6d8_StaticDestructors_17D6D8.cpp) =====
// 0x17D6D8 StaticDestructors_17D6D8(): runs the static destructors of one source file: func_17D428 (0x17D428)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017d6d8 {
PS2X_DECOMP(0x17D6D8, StaticDestructors_17D6D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17D428u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017d6d8

// ===== 0x17D6F8 ReadRecords_17D6F8 (was 0017d6f8_ReadRecords_17D6F8.cpp) =====
// 0x17D6F8 ReadRecords_17D6F8(obj, src): func_13BF68 (0x13BF68)(obj, src), then reads src twice with the chunk reader
// (InitPair_1FC320 (0x1FC700)(&reader, src, key); records {size, type, data...} until a size of 0, each step moving
// the cursor by the size and calling SkipToNextChunk (0x1FC320)(&reader, 1)):
// - with the key 0x6BF968, type 0 keeps the data word (a mode) in obj+0x54. Unless obj+0x58 is already set, modes 0
//   and 1 set it to 0x6B46A0 and mode 2 to 0; a set obj+0x58 is then taken as a ref into obj+0x38
//   (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, it, 0, 0x8000)).
// - with the key 0x701A68, type 0 appends a node {data address, next, prev} (func_202160 (0x202160)(12)) to the
//   list obj+0x44 {count, head, tail}.
// v0 = the last cursor of the second pass (0 without records).
#include "ps2x_decomp.h"
namespace fn_0017d6f8 {
PS2X_DECOMP(0x17D6F8, ReadRecords_17D6F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0), second = frame.at(0x10);
    const auto next = [&](uint32_t r) {
        const uint32_t at = g.ld32(r);
        g.st32(r, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {r, 1});
    };
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF968u));
    call(rdram, ctx, runtime, 0x1FC700u);
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
            g.st32(obj + 0x54, g.ld32(record + 8));
        next(reader);
    }
    if (g.ld32(obj + 0x58) == 0)
    {
        const int32_t mode = static_cast<int32_t>(g.ld32(obj + 0x54));
        if (mode == 0 || mode == 1)
            g.st32(obj + 0x58, 0x6B46A0u);
        else if (mode == 2)
            g.st32(obj + 0x58, 0);
        const uint32_t ref = g.ld32(obj + 0x58);
        if (ref != 0)
            call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, ref, 0, 0x8000});
    }
    setReg(ctx, 4, second);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {12});
            const uint32_t list = obj + 0x44;
            g.st32(node + 0, record + 8);
            const uint32_t tail = g.ld32(list + 8);
            g.st32(node + 4, 0);
            g.st32(node + 8, tail);
            const uint32_t last = g.ld32(list + 8);
            if (last != 0)
                g.st32(last + 4, node);
            if (g.ld32(list + 4) == 0)
                g.st32(list + 4, node);
            g.st32(list + 8, node);
            g.st32(obj + 0x44, g.ld32(obj + 0x44) + 1);
        }
        next(second);
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0017d6f8

// ===== 0x17D8B0 FileStatics_17D8B0 (was 0017d8b0_FileStatics_17D8B0.cpp) =====
// 0x17D8B0 FileStatics_17D8B0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF968 = func_1FC9A8 (0x1FC9A8)(0x6975B8) and the
// pool
// at 0x6BF970 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6975B8, New17D970_17D928 (0x17D928), 0x5C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0017d8b0 {
PS2X_DECOMP(0x17D8B0, FileStatics_17D8B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF968u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6975B8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF970u, 0x6975B8u, 0x17D928u, 0x5C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF970u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0017d8b0

// ===== 0x17D928 New17D970_17D928 (was 0017d928_New17D970_17D928.cpp) =====
// 0x17D928 New17D970_17D928(owner): allocates 0x5C bytes (func_2023C0 (0x2023C0)(0x5C, 2)),
// constructs it with func_17D970 (0x17D970)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0017d928 {
PS2X_DECOMP(0x17D928, New17D970_17D928, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x5C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17D970u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0017d928

// ===== 0x17D970 Construct_17D970 (was 0017d970_Construct_17D970.cpp) =====
// 0x17D970 Construct_17D970(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x34 = 0x697570 and
// +0x3C = 0x697550, +0x50 = 0x6899C0, +0x44 +0x48 +0x4C +0x54 +0x58 = 0, then func_1FE690 (0x1FE690)(0x6B46A0,
// 0x697540, 0); returns obj
#include "ps2x_decomp.h"
namespace fn_0017d970 {
PS2X_DECOMP(0x17D970, Construct_17D970, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x34, 0x697570u);
    g.st32(obj + 0x3C, 0x697550u);
    g.st32(obj + 0x50, 0x6899C0u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x4C, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x58, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46A0u, 0x697540u, 0});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0017d970

// ===== 0x17D9F0 Destruct_17D9F0 (was 0017d9f0_Destruct_17D9F0.cpp) =====
// 0x17D9F0 Destruct_17D9F0(obj, flags): puts back the vtables 0x697550 (+0x3C) and 0x697570 (+0x34), leaves the list
// +0x58 if any (ReleaseRef (0x1FEC30)(obj + 0x38, it)), unlinks 0x6B46A0 (func_1FEB08 (0x1FEB08)), and empties the
// list at obj+0x44 {count, head +4, tail +8, vtable 0x6899C0 +0xC; node {?, next +4, prev +8}} by unlinking and freeing
// (OperatorDelete (0x2022E0)) its head until none are left; ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0017d9f0 {
PS2X_DECOMP(0x17D9F0, Destruct_17D9F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), list = obj + 0x44;
    const Frame frame(ctx, 0x40);
    g.st32(obj + 0x3C, 0x697550u);
    g.st32(obj + 0x34, 0x697570u);
    if (const uint32_t other = g.ld32(obj + 0x58); other != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, other});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46A0u});
    g.st32(list + 0xC, 0x6899C0u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        const uint32_t prev = g.ld32(node + 8);
        g.st32(prev == 0 ? list + 4 : prev + 4, g.ld32(node + 4));
        const uint32_t next = g.ld32(node + 4);
        g.st32(next == 0 ? list + 8 : next + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0017d9f0

// ===== 0x17DAE0 ForwardMessage_17DAE0 (was 0017dae0_ForwardMessage_17DAE0.cpp) =====
// 0x17DAE0 ForwardMessage_17DAE0(obj, msg): after the base handler func_13C2F0 (0x13C2F0), when obj->+0x58 is set
// and msg->+0 equals its first word, every item of the list obj->+0x48 (nodes {item, next}) is handed to the
// target msg->+4 through its virtual method at vtable +0x34 slot 0x80 (int16 delta at +0x80, method at +0x84) as
// (target + delta, item); then the target's method at slot 0x90 (delta +0x90, method +0x94) runs with (target +
// delta)
#include "ps2x_decomp.h"
namespace fn_0017dae0 {
PS2X_DECOMP(0x17DAE0, ForwardMessage_17DAE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t filter = g.ld32(obj + 0x58);
    if (filter == 0)
        return retVoid(ctx);
    const uint32_t want = g.ld32(filter), id = g.ld32(msg);
    setReg(ctx, 3, want);
    setReg(ctx, 2, id);
    if (id != want)
        return retVoid(ctx);
    const uint32_t target = g.ld32(msg + 4);
    for (uint32_t node = g.ld32(obj + 0x48); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t vtable = g.ld32(target + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x80));
        const uint32_t method = g.ld32(vtable + 0x84);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 5, g.ld32(node));
        setReg(ctx, 4, target + delta);
        call(rdram, ctx, runtime, method);
    }
    const uint32_t vtable = g.ld32(target + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x90));
    const uint32_t method = g.ld32(vtable + 0x94);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, target + delta);
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
} // namespace fn_0017dae0

// ===== 0x17DB70 StaticConstructors_17DB70 (was 0017db70_StaticConstructors_17DB70.cpp) =====
// 0x17DB70 StaticConstructors_17DB70(): runs the static constructors of one source file: func_17D8B0 (0x17D8B0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017db70 {
PS2X_DECOMP(0x17DB70, StaticConstructors_17DB70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17D8B0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017db70

// ===== 0x17DB90 StaticDestructors_17DB90 (was 0017db90_StaticDestructors_17DB90.cpp) =====
// 0x17DB90 StaticDestructors_17DB90(): runs the static destructors of one source file: func_17D8B0 (0x17D8B0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017db90 {
PS2X_DECOMP(0x17DB90, StaticDestructors_17DB90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17D8B0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017db90

// ===== 0x17DBB0 ReadRecords_17DBB0 (was 0017dbb0_ReadRecords_17DBB0.cpp) =====
// 0x17DBB0 ReadRecords_17DBB0(obj, src): like ReadRecords_16F280 (0x16F280) with the reader's table at the word
// 0x6BF978: func_13BF68 (0x13BF68)(obj, src), InitPair_1FC320 (0x1FC700)(&reader, src, table), each type-0 record's
// data to func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44, data, 0), stepping with func_1FC320 (0x1FC320)(&reader, 1)
#include "ps2x_decomp.h"
namespace fn_0017dbb0 {
PS2X_DECOMP(0x17DBB0, ReadRecords_17DBB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF978u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0017dbb0

// ===== 0x17DC58 FileStatics_17DC58 (was 0017dc58_FileStatics_17DC58.cpp) =====
// 0x17DC58 FileStatics_17DC58(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF978 = func_1FC9A8 (0x1FC9A8)(0x697668) and the
// pool
// at 0x6BF980 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x697668, New17DD18_17DCD0 (0x17DCD0), 0x4C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0017dc58 {
PS2X_DECOMP(0x17DC58, FileStatics_17DC58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF978u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x697668u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF980u, 0x697668u, 0x17DCD0u, 0x4C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF980u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0017dc58

// ===== 0x17DCD0 New17DD18_17DCD0 (was 0017dcd0_New17DD18_17DCD0.cpp) =====
// 0x17DCD0 New17DD18_17DCD0(owner): allocates 0x4C bytes (func_2023C0 (0x2023C0)(0x4C, 2)),
// constructs it with func_17DD18 (0x17DD18)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0017dcd0 {
PS2X_DECOMP(0x17DCD0, New17DD18_17DCD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x4C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17DD18u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0017dcd0

// ===== 0x17DD18 Construct_17DD18 (was 0017dd18_Construct_17DD18.cpp) =====
// 0x17DD18 Construct_17DD18(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x697600 and +0x34 = 0x697620, the members at +0x44 set up (func_1FEF98 (0x1FEF98)); then
// func_1FE690 (0x1FE690)(0x6BF950, 0x6975E0, 0x6975F0); returns obj
#include "ps2x_decomp.h"
namespace fn_0017dd18 {
PS2X_DECOMP(0x17DD18, Construct_17DD18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x697600u);
    g.st32(o + 0x34, 0x697620u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF950u, 0x6975E0u, 0x6975F0u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0017dd18

// ===== 0x17DD80 Destruct_17DD80 (was 0017dd80_Destruct_17DD80.cpp) =====
// 0x17DD80 Destruct_17DD80(obj, flags): vtables +0x3C = 0x697600 and +0x34 = 0x697620; func_1FEB08 (0x1FEB08)(0x6BF950);
// func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x44); func_1FEB08(obj + 0x44); DeletingDtor_1FEFB0 (0x1FEFB0)(obj + 0x44, 2);
// then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0017dd80 {
PS2X_DECOMP(0x17DD80, Destruct_17DD80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t member = obj + 0x44;
    g.st32(obj + 0x3C, 0x697600u);
    g.st32(obj + 0x34, 0x697620u);
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF950u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, member});
    call(rdram, ctx, runtime, 0x1FEB08u, {member});
    call(rdram, ctx, runtime, 0x1FEFB0u, {member, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0017dd80

// ===== 0x17DE08 StopSoundOnMessage_17DE08 (was 0017de08_StopSoundOnMessage_17DE08.cpp) =====
// 0x17DE08 StopSoundOnMessage_17DE08(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj); when msg->+0 is obj->+0x44,
// stops the sound handle at the word 0x6BF950 with func_1FF460 (0x1FF460)(&{handle, obj->+0x40 + 0x10}) (not for
// the "none" handle at 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"
namespace fn_0017de08 {
PS2X_DECOMP(0x17DE08, StopSoundOnMessage_17DE08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(obj + 0x44);
    setReg(ctx, 2, id);
    if (g.ld32(msg) == id)
    {
        const uint32_t value = g.ld32(obj + 0x40) + 0x10;
        const uint32_t handle = g.ld32(0x6BF950u);
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 2, none);
        if (handle != none)
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
            {
                g.st32(frame.at(0), handle);
                g.st32(frame.at(4), value);
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            }
        }
    }
    retVoid(ctx);
}
} // namespace fn_0017de08

// ===== 0x17DE80 StaticConstructors_17DE80 (was 0017de80_StaticConstructors_17DE80.cpp) =====
// 0x17DE80 StaticConstructors_17DE80(): runs the static constructors of one source file: func_17DC58 (0x17DC58)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017de80 {
PS2X_DECOMP(0x17DE80, StaticConstructors_17DE80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17DC58u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017de80

// ===== 0x17DEA0 StaticDestructors_17DEA0 (was 0017dea0_StaticDestructors_17DEA0.cpp) =====
// 0x17DEA0 StaticDestructors_17DEA0(): runs the static destructors of one source file: func_17DC58 (0x17DC58)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017dea0 {
PS2X_DECOMP(0x17DEA0, StaticDestructors_17DEA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x17DC58u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0017dea0

// ===== 0x17DEC0 ReadRecords_17DEC0 (was 0017dec0_ReadRecords_17DEC0.cpp) =====
// 0x17DEC0 ReadRecords_17DEC0(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader,
// src, the word 0x6BF988)) and walks its records {size, type, data...} until a size of 0 (jump table 0x697880):
// types 0 / 1 keep the data word in obj+0x34 / +0x38, type 2 "data word set" in +0x3C, type 3 the data float in
// +0x40, types 4-7 DuplicateString (0x206D58)(data, 0) in +0x44 / +0x48 / +0x4C / +0x50, deleting an empty copy
// again (OperatorDelete (0x2022E0), field = 0). Each step moves the cursor by the size and calls SkipToNextChunk
// (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0017dec0 {
PS2X_DECOMP(0x17DEC0, ReadRecords_17DEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6BF988u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 0 || type == 1)
            g.st32(obj + 0x34 + type * 4, g.ld32(record + 8));
        else if (type == 2)
            g.st32(obj + 0x3C, g.ld32(record + 8) != 0 ? 1u : 0u);
        else if (type == 3)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x40, ctx->f[0]);
        }
        else if (type < 8)
        {
            const uint32_t field = obj + 0x44 + (type - 4) * 4;
            const uint32_t text = call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0});
            g.st32(field, text);
            if (text != 0 && g.ld8(text) == 0)
            {
                call(rdram, ctx, runtime, 0x2022E0u, {text});
                g.st32(field, 0);
            }
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0017dec0

// ===== 0x17E088 ReadRecords_17E088 (was 0017e088_ReadRecords_17E088.cpp) =====
// 0x17E088 ReadRecords_17E088(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader,
// src, the word 0x6BF994)) and walks its records {size, type, data...} until a size of 0 (jump table 0x697A00):
// types 0 / 1 copy the data word to obj+0x34 / +0x38, types 2-5 keep DuplicateString (0x206D58)(data, 0) in
// obj+0x3C + 4*(type-2), deleting (OperatorDelete (0x2022E0)) and clearing an empty copy. Each step moves the cursor
// by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0017e088 {
PS2X_DECOMP(0x17E088, ReadRecords_17E088, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6BF994u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        if (type < 2)
            g.st32(obj + 0x34 + type * 4, g.ld32(data));
        else if (type < 6)
        {
            const uint32_t slot = obj + 0x3C + (type - 2) * 4;
            const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {data, 0});
            g.st32(slot, copy);
            if (copy != 0 && g.ld8(copy) == 0)
            {
                call(rdram, ctx, runtime, 0x2022E0u, {copy});
                g.st32(slot, 0);
            }
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0017e088

// ===== 0x17E220 FileStatics_17E220 (was 0017e220_FileStatics_17E220.cpp) =====
// 0x17E220 FileStatics_17E220(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x697A98 -> 0x6BF988, pool
// 0x6BF990,
// NewObject_17E2D8 (0x17E2D8), 0x54; 0x697AA8 -> 0x6BF994, pool 0x6BF998, NewObject_17E380 (0x17E380), 0x4C; else
// both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0017e220 {
PS2X_DECOMP(0x17E220, FileStatics_17E220, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF988u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x697A98u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF990u, 0x697A98u, 0x17E2D8u, 0x54});
            g.st32(0x6BF994u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x697AA8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF998u, 0x697AA8u, 0x17E380u, 0x4C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF998u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF990u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0017e220

// ===== 0x17E2D8 NewObject_17E2D8 (was 0017e2d8_NewObject_17E2D8.cpp) =====
// 0x17E2D8 NewObject_17E2D8(owner): allocates 0x54 bytes (func_2023C0 (0x2023C0)(0x54, 2)) and
// constructs it: InitObject17E310_17E310 (0x17E310)(it, owner); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017e2d8 {
PS2X_DECOMP(0x17E2D8, NewObject_17E2D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x54, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17E310u, {memory});
    retVoid(ctx);
}
} // namespace fn_0017e2d8

// ===== 0x17E310 InitObject17E310 (was 0017e310_InitObject17E310.cpp) =====
// 0x17E310 InitObject17E310(obj): zeroes obj+0..+0x2C and +0x44..+0x50, +0x1C = 0x68F7A8, +0x30 = 0x6A32D0 then
// 0x697A58 (base then derived vtable); returns obj.
#include "ps2x_decomp.h"
namespace fn_0017e310 {
PS2X_DECOMP(0x17E310, InitObject17E310, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 0x30, 0x6A32D0u);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x1C, 0x68F7A8u);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x30, 0x697A58u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x4C, 0);
    g.st32(obj + 0x50, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0017e310

// ===== 0x17E380 NewObject_17E380 (was 0017e380_NewObject_17E380.cpp) =====
// 0x17E380 NewObject_17E380(owner): allocates 0x4C bytes (func_2023C0 (0x2023C0)(0x4C, 2)) and
// constructs it: InitObject697A18_17E3B8 (0x17E3B8)(it, owner); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0017e380 {
PS2X_DECOMP(0x17E380, NewObject_17E380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x4C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x17E3B8u, {memory});
    retVoid(ctx);
}
} // namespace fn_0017e380

// ===== 0x17E3B8 InitObject697A18 (was 0017e3b8_InitObject697A18.cpp) =====
// 0x17E3B8 InitObject697A18(obj): zeroes obj+0 to +0x48 except +0x1C = 0x68F7A8 and +0x30 = 0x697A18 (two tables of
// methods; +0x30 written twice); returns obj.
#include "ps2x_decomp.h"
namespace fn_0017e3b8 {
PS2X_DECOMP(0x17E3B8, InitObject697A18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 0x30, 0x6A32D0u);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x1C, 0x68F7A8u);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x30, 0x697A18u);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0017e3b8

// ===== 0x17E428 GetFloat6BF9A0 (was 0017e428_GetFloat6BF9A0.cpp) =====
// 0x17E428 GetFloat6BF9A0(i): float i of the table at 0x6BF9A0 (in f0). SetFloat6BF9A0 (0x17E440) writes it.
#include "ps2x_decomp.h"
namespace fn_0017e428 {
PS2X_DECOMP(0x17E428, GetFloat6BF9A0, ps2x_decomp::Leaf | ps2x_decomp::Void) // Void: the result is in f0
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    fret(ctx, g.ldf(0x6BF9A0u + arg(ctx, 0) * 4));
}
} // namespace fn_0017e428

// ===== 0x17E440 SetFloat6BF9A0 (was 0017e440_SetFloat6BF9A0.cpp) =====
// 0x17E440 SetFloat6BF9A0(i, value in f12): float i of the table at 0x6BF9A0 = value.
#include "ps2x_decomp.h"
namespace fn_0017e440 {
PS2X_DECOMP(0x17E440, SetFloat6BF9A0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x6BF9A0u + arg(ctx, 0) * 4, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_0017e440

// ===== 0x17E458 ClearTable6BF9A0 (was 0017e458_ClearTable6BF9A0.cpp) =====
// 0x17E458 ClearTable6BF9A0(): zeroes the 18 words at 0x6BF9A0 (last first).
#include "ps2x_decomp.h"
namespace fn_0017e458 {
PS2X_DECOMP(0x17E458, ClearTable6BF9A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t at = 0x6BF9E4u;
    for (int i = 0; i < 18; ++i, at -= 4)
        g.st32(at, 0);
    ret(ctx, at);
}
} // namespace fn_0017e458

// ===== 0x17E488 ApplyTable_17E488 (was 0017e488_ApplyTable_17E488.cpp) =====
// 0x17E488 ApplyTable_17E488(): for the 18 keys at 0x338870 and the value slots at 0x6BF9A0: a = FindOrCreate_6B4144
// (0x1F48D0)(), b = func_1F4F58 (0x1F4F58)(a, the word 0x338858, 0) and, when both are set, Call1F5340Kind5
// (0x1F4DA0)(b, key, &slot)
#include "ps2x_decomp.h"
namespace fn_0017e488 {
PS2X_DECOMP(0x17E488, ApplyTable_17E488, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 18; ++i)
    {
        const uint32_t key = g.ld32(0x338870u + 4 * i);
        const uint32_t table = g.ld32(0x338858u);
        call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 5, table);
        setReg(ctx, 6, 0);
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        call(rdram, ctx, runtime, 0x1F4F58u);
        setReg(ctx, 5, key);
        setReg(ctx, 6, 0x6BF9A0u + 4 * i);
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        call(rdram, ctx, runtime, 0x1F4DA0u);
    }
    retVoid(ctx);
}
} // namespace fn_0017e488

// ===== 0x17E530 ApplyFloatTable_17E530 (was 0017e530_ApplyFloatTable_17E530.cpp) =====
// 0x17E530 ApplyFloatTable_17E530(): for the 18 keys at 0x338870 and the floats at 0x6BF9A0: a = FindOrCreate_6B4144
// (0x1F48D0)(), b = func_1F4F58 (0x1F4F58)(a, the word 0x338858, 1) and, when both are set, Call1F5080Mode5Float
// (0x1F4C30)(b, key, value)
#include "ps2x_decomp.h"
namespace fn_0017e530 {
PS2X_DECOMP(0x17E530, ApplyFloatTable_17E530, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 18; ++i)
    {
        const uint32_t key = g.ld32(0x338870u + 4 * i);
        const uint32_t table = g.ld32(0x338858u);
        call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 5, table);
        setReg(ctx, 6, 1);
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        call(rdram, ctx, runtime, 0x1F4F58u);
        setReg(ctx, 5, key);
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        ctx->f[12] = g.ldf(0x6BF9A0u + 4 * i);
        call(rdram, ctx, runtime, 0x1F4C30u);
    }
    retVoid(ctx);
}
} // namespace fn_0017e530
