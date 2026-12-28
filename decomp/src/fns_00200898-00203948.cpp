// Hand-written game functions 0x200898 to 0x203948 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x200898 Dtor_6A3800
//   0x200948 DestroyList_702CC0
//   0x2009E8 Dtor_6A3848
//   0x200A98 Ctor_6A3848
//   0x200B78 AppendChild
//   0x200C08 FindInListById
//   0x200C70 LoadResource_200C70
//   0x200DE8 Detach2558B8
//   0x200E38 CloneModel_200E38
//   0x200F40 Find1FE338Then255658
//   0x200F70 Call1FE338_6A3640
//   0x200F90 Call1FE428_6A3640
//   0x200FB8 Find1FE338Then2D6DC0
//   0x201010 ReadHandlerItem_201010
//   0x2012A0 PurgeUnusedKeyObjects
//   0x201428 OpenKeyedFile_201428
//   0x2015C8 InitKeyObj_5C0168
//   0x201658 Dtor_6A3A00
//   0x2016F0 SetKey16_201770
//   0x201770 LinkIntoBucket
//   0x201798 UnlinkFromBucket
//   0x2017F8 Call2002C8
//   0x201820 Release_5C0168
//   0x201890 PopIfUnused
//   0x2018F0 FindByKey16
//   0x2019D0 Call201010Then19F0B8
//   0x201A08 LoadAndAttach201820
//   0x201A88 LoadAndRegisterBlock
//   0x201B70 ReadBlockAndRegister
//   0x201C60 Register70F715716
//   0x201CB0 Realloc_201CB0
//   0x201F58 Call3151C8_201F58
//   0x201F90 GetStatic_6B4158
//   0x201FE8 InitAllocators
//   0x2020B8 DeletingDtor_2020B8
//   0x2020E8 Call202118Align16
//   0x202118 ReturnZero_202118
//   0x202140 ReturnZero_202140
//   0x202160 OperatorNew_202160
//   0x202220 OperatorNewArray_202220
//   0x2022E0 OperatorDelete
//   0x202350 OperatorDeleteArray
//   0x2023C0 OperatorNewTagged_2023C0
//   0x202490 OperatorNewArrayTagged_202490
//   0x202570 OperatorNew_202570
//   0x202630 FreeMemory
//   0x2026A0 Call201CB0Mode2
//   0x2026C8 Calloc_2026C8
//   0x202730 Shutdown_5C0270
//   0x202790 FreePool_6B4158
//   0x2027B8 InitSmallAllocator_2027B8
//   0x202A28 CheckSmallPool
//   0x202AB0 TakeFromPool_202CB8
//   0x202B60 PagePoolFree
//   0x202C30 PagePoolBlockSize
//   0x202CB8 RefillPool_202D78
//   0x202D78 Nothing_202D78
//   0x202D80 MediumPoolAlloc
//   0x202F28 TouchLists_21BFD8
//   0x202FE0 InitHeap_21BD90
//   0x203108 AllocZeroed_202D80
//   0x203170 PoolFree
//   0x203278 PoolBlockSize
//   0x203300 AddNodes64x12
//   0x203360 FlushBuckets_21BED0
//   0x203420 CallHook7310D0_40000
//   0x203448 CallHook7310D4_203448
//   0x203470 Nothing_203470
//   0x203478 ReturnArg0_203478
//   0x203480 ReturnTrue
//   0x203488 ClipPolygonToPlane_203488
//   0x2036C0 CopyRecords12
//   0x203710 StrHashShiftXor
//   0x203758 DestroyHolder_203758
//   0x203948 RemoveChildByKey

// ===== 0x200898 Dtor_6A3800 (was 00200898_Dtor_6A3800.cpp) =====
// 0x200898 Dtor_6A3800(list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable
// to 0x6A3800, unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the head (the
// link's fields re-read for the second half of the unlink, as the game does), then frees the list itself when
// flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"
namespace fn_00200898 {
PS2X_DECOMP(0x200898, Dtor_6A3800, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(list + 0xCu, 0x6A3800u);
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
} // namespace fn_00200898

// ===== 0x200948 DestroyList_702CC0 (was 00200948_DestroyList_702CC0.cpp) =====
// 0x200948 DestroyList_702CC0(): destructor of the static list at 0x702CC0 {+0 count, +4 head, +8 tail, +0xC vtable}: sets
// the vtable to 0x6A3800, then unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the
// head, counting down. The link's fields are re-read for the second half of the unlink, as the game does.
#include "ps2x_decomp.h"
namespace fn_00200948 {
PS2X_DECOMP(0x200948, DestroyList_702CC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    constexpr uint32_t kList = 0x702CC0u;
    g.st32(kList + 0xCu, 0x6A3800u);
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
} // namespace fn_00200948

// ===== 0x2009E8 Dtor_6A3848 (was 002009e8_Dtor_6A3848.cpp) =====
// 0x2009E8 Dtor_6A3848(list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable
// to 0x6A3848, unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the head (the
// link's fields re-read for the second half of the unlink, as the game does), then frees the list itself when
// flags bit 0 is set. Returns 0 when it does not free. The game's code starts 8 bytes after the bounds in funcs2.json.
#include "ps2x_decomp.h"
namespace fn_002009e8 {
PS2X_DECOMP(0x2009E8, Dtor_6A3848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(list + 0xCu, 0x6A3848u);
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
} // namespace fn_002009e8

// ===== 0x200A98 Ctor_6A3848 (was 00200a98_Ctor_6A3848.cpp) =====
// 0x200A98 Ctor_6A3848(obj, value): constructor of the class with vtables 0x6A3818 (+0x14) and 0x6A3848 (+0xC):
// +0x10 = value, +0/+4/+8 = 0, and obj goes first in the static list at 0x702CC0 {count, head, tail, vtable
// 0x6A3800} (a new 12-byte link {item, next, prev} from 0x202160); the list is set up on first use (guard 0x702CD0,
// destructor 0x200948 DestroyList_702CC0 registered with 0x314EB8 = atexit). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00200a98 {
PS2X_DECOMP(0x200A98, Ctor_6A3848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    constexpr uint32_t kList = 0x702CC0u, kGuard = 0x702CD0u;
    g.st32(obj + 0x14u, 0x6A3818u);
    g.st32(obj + 0xCu, 0x6A3848u);
    g.st32(obj + 0x10u, value);
    g.st32(obj + 0x0u, 0);
    g.st32(obj + 0x4u, 0);
    g.st32(obj + 0x8u, 0);
    setReg(ctx, 6, 0x700000u); // the game's lui base for the guard stays in a2
    if (g.ld32(kGuard) == 0)
    {
        g.st32(kGuard, 1);
        g.st32(kList + 0x8u, 0);
        g.st32(kList + 0xCu, 0x6A3800u);
        g.st32(kList + 0x0u, 0);
        g.st32(kList + 0x4u, 0);
        call(rdram, ctx, runtime, 0x314EB8u, {0x200948u, kList});
    }
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t head = g.ld32(kList + 0x4u);
    g.st32(link + 0x0u, obj);
    g.st32(link + 0x8u, 0);
    g.st32(link + 0x4u, head);
    if (head != 0)
        g.st32(head + 0x8u, link);
    if (g.ld32(kList + 0x8u) == 0)
        g.st32(kList + 0x8u, link);
    g.st32(kList + 0x4u, link);
    g.st32(kList + 0x0u, g.ld32(kList + 0x0u) + 1u);
    ret(ctx, obj);
}
} // namespace fn_00200a98

// ===== 0x200B78 AppendChild (was 00200b78_AppendChild.cpp) =====
// 0x200B78 AppendChild(list, child, data): child {+0 list, +4 data}; a new 12-byte link {+0 child, +4 next, +8 prev}
// from 0x202160 goes on the end of list {+0 count, +4 head, +8 tail}; then the child's virtual function (vtable at
// +0x10, entry +0x18 {int16 delta, function at +0x1C}) is called on it. Returns child.
#include "ps2x_decomp.h"
namespace fn_00200b78 {
PS2X_DECOMP(0x200B78, AppendChild, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t list = arg(ctx, 0), child = arg(ctx, 1);
    g.st32(child + 0x0u, list);
    g.st32(child + 0x4u, arg(ctx, 2));
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    const uint32_t tail = g.ld32(list + 0x8u);
    g.st32(link + 0x0u, child);
    g.st32(link + 0x8u, tail);
    g.st32(link + 0x4u, 0);
    if (tail != 0)
        g.st32(tail + 0x4u, link);
    if (g.ld32(list + 0x4u) == 0)
        g.st32(list + 0x4u, link);
    g.st32(list + 0x8u, link);
    g.st32(list + 0x0u, g.ld32(list + 0x0u) + 1u);
    const uint32_t vtable = g.ld32(child + 0x10u);
    const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x18u));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x1Cu), {child + static_cast<uint32_t>(static_cast<int32_t>(delta))});
    ret(ctx, child);
}
} // namespace fn_00200b78

// ===== 0x200C08 FindInListById (was 00200c08_FindInListById.cpp) =====
// 0x200C08 FindInListById(list, id): walks the nodes at list+4 (node {+0 item, +4 next}) and returns the first item
// whose virtual id function (vtable at item+0x10, entry +0x20: {delta (int16), function at +0x24}) returns id
// (compared as whole registers); 0 when none does.
#include "ps2x_decomp.h"
namespace fn_00200c08 {
PS2X_DECOMP(0x200C08, FindInListById, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t id = reg64(ctx, 5);
    for (uint32_t node = ld32(rdram, arg(ctx, 0) + 4u); node != 0; node = ld32(rdram, node + 4u))
    {
        const uint32_t item = ld32(rdram, node);
        const uint32_t vtable = ld32(rdram, item + 0x10u);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 0x20u));
        const uint32_t fn = ld32(rdram, vtable + 0x24u);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), item});
        if (reg64(ctx, 2) == id)
        {
            ret(ctx, ld32(rdram, node));
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00200c08

// ===== 0x200C70 LoadResource_200C70 (was 00200c70_LoadResource_200C70.cpp) =====
// 0x200C70 LoadResource_200C70(manager, a1, name, owner, source, flags, out): makes a resource from a file name.
// Unless flags (t1) are set it needs the name to be known (0x19F090(name)). With an owner it is first touched
// (0x2273A0). The loader object comes from 0x200680(manager, name, data): the data is 0 when the name is known or is
// the hook *0x7310B0's special name (compared with 0x6A3770), else what 0x249F48(source, &data) gives. Then the
// loader's method +0x2C (this adjusted by the short +0x28) makes the resource (with the stack buffer, a1, source,
// flags); the resource gets the loader at +0x38 and the bytes the load took (the growth of *0x5C0278, at least 0) at
// +0x24, added to the loader's +0xC and the total *0x5C0160; *out = flags. Returns the resource, or 0.
#include "ps2x_decomp.h"
namespace fn_00200c70 {
PS2X_DECOMP(0x200C70, LoadResource_200C70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0); // the data / buffer at +0, out kept at +0x20
    const uint32_t manager = arg(ctx, 0), a1 = arg(ctx, 1), name = arg(ctx, 2), owner = arg(ctx, 3);
    const uint32_t source = arg(ctx, 4), flags = arg(ctx, 5), out = arg(ctx, 6);
    g.st32(frame.at(0x20u), out);
    const uint32_t known = call(rdram, ctx, runtime, 0x19F090u, {name});
    const bool special = call(rdram, ctx, runtime, g.ld32(0x7310B0u), {name, 0x6A3770u}) == 0;
    if (flags == 0 && known == 0)
        return ret(ctx, 0);
    if (owner != 0)
        call(rdram, ctx, runtime, 0x2273A0u, {owner});
    uint32_t loader;
    if (special || known != 0)
        loader = call(rdram, ctx, runtime, 0x200680u, {manager, name, 0u});
    else
    {
        call(rdram, ctx, runtime, 0x249F48u, {source, frame.at(0)});
        loader = call(rdram, ctx, runtime, 0x200680u, {manager, name, g.ld32(frame.at(0))});
    }
    if (loader == 0)
        return ret(ctx, 0);
    constexpr uint32_t kLoadBytes = 0x5C0278u, kTotal = 0x5C0160u;
    const uint32_t vt = g.ld32(loader + 0x10u);
    const uint32_t before = g.ld32(kLoadBytes);
    g.st32(loader + 8u, flags);
    const uint32_t resource = call(rdram, ctx, runtime, g.ld32(vt + 0x2Cu),
                                   {loader + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x28u))),
                                    frame.at(0), a1, source, flags});
    g.st32(resource + 0x38u, loader);
    int32_t took = static_cast<int32_t>(g.ld32(kLoadBytes) - before);
    if (!(took > -1))
        took = 0;
    g.st32(loader + 0xCu, g.ld32(loader + 0xCu) + static_cast<uint32_t>(took));
    g.st32(kTotal, g.ld32(kTotal) + static_cast<uint32_t>(took));
    g.st32(resource + 0x24u, static_cast<uint32_t>(took));
    g.st32(g.ld32(frame.at(0x20u)), flags);
    ret(ctx, resource);
}
} // namespace fn_00200c70

// ===== 0x200DE8 Detach2558B8 (was 00200de8_Detach2558B8.cpp) =====
// 0x200DE8 Detach2558B8(obj, out): with s = word obj+0x3C: 0x2558B8(s, obj), s+4 = 0, *out = obj; returns 0.
#include "ps2x_decomp.h"
namespace fn_00200de8 {
PS2X_DECOMP(0x200DE8, Detach2558B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t owner = ld32(rdram, obj + 0x3Cu);
    call(rdram, ctx, runtime, 0x2558B8u, {owner, obj});
    st32(rdram, owner + 4u, 0);
    st32(rdram, out, obj);
    ret(ctx, 0);
}
} // namespace fn_00200de8

// ===== 0x200E38 CloneModel_200E38 (was 00200e38_CloneModel_200E38.cpp) =====
// 0x200E38 CloneModel(model, kind): a copy of the model's RenderWare object (+0x18) for the kind name. The names
// are compared through the function at 0x73108C + 0x24 (a strcmp: 0 = same). Kind 0x6A3630: a new clump-like holder
// (NewWorldSectorLists) gets a clone of the atomic (AtomicClone255558) on a new identity frame (NewImageObject,
// RwFrameSetIdentity, RpAtomicSetFrame), linked in (LinkNode40), the frame kept at +4. Kind 0x6A3640: a clump clone
// (RpClumpClone). Any other kind: 0. A copy without a frame (+4) gets a new identity frame. Returns the copy.
#include "ps2x_decomp.h"
namespace fn_00200e38 {
PS2X_DECOMP(0x200E38, CloneModel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t model = arg(ctx, 0), kind = arg(ctx, 1);
    constexpr uint32_t kStrings = 0x73108Cu;
    const Frame frame(ctx, 0x50);
    const auto newFrame = [&] {
        const uint32_t f = call(rdram, ctx, runtime, 0x226248u, {}); // NewImageObject
        call(rdram, ctx, runtime, 0x226810u, {f}); // RwFrameSetIdentity
        return f;
    };

    uint32_t copy = 0;
    if (call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {0x6A3630u, kind}) == 0)
    {
        copy = call(rdram, ctx, runtime, 0x255728u, {}); // NewWorldSectorLists
        const uint32_t atomic = call(rdram, ctx, runtime, 0x255558u, {g.ld32(model + 0x18u)}); // AtomicClone255558
        const uint32_t f = newFrame();
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, f}); // RpAtomicSetFrame
        call(rdram, ctx, runtime, 0x255888u, {copy, atomic}); // LinkNode40
        g.st32(copy + 4u, f);
    }
    else if (call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {0x6A3640u, kind}) == 0)
    {
        copy = call(rdram, ctx, runtime, 0x255658u, {g.ld32(model + 0x18u)}); // RpClumpClone
    }
    if (copy != 0 && g.ld32(copy + 4u) == 0)
        g.st32(copy + 4u, newFrame());
    ret(ctx, copy);
}
} // namespace fn_00200e38

// ===== 0x200F40 Find1FE338Then255658 (was 00200f40_Find1FE338Then255658.cpp) =====
// 0x200F40 Find1FE338Then255658(a): p = 0x1FE338(a, 0x6A3640); when p is not 0, returns 0x255658(p); else 0.
#include "ps2x_decomp.h"
namespace fn_00200f40 {
PS2X_DECOMP(0x200F40, Find1FE338Then255658, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE338u, {arg(ctx, 0), 0x6A3640u});
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x255658u);
    }
    retVoid(ctx);
}
} // namespace fn_00200f40

// ===== 0x200F70 Call1FE338_6A3640 (was 00200f70_Call1FE338_6A3640.cpp) =====
// 0x200F70 Call1FE338_6A3640(a): 0x1FE338(a, 0x6A3640).
#include "ps2x_decomp.h"
namespace fn_00200f70 {
PS2X_DECOMP(0x200F70, Call1FE338_6A3640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE338u, {arg(ctx, 0), 0x6A3640u});
    retVoid(ctx);
}
} // namespace fn_00200f70

// ===== 0x200F90 Call1FE428_6A3640 (was 00200f90_Call1FE428_6A3640.cpp) =====
// 0x200F90 Call1FE428_6A3640(a, b): 0x1FE428(b, 0x6A3640, a).
#include "ps2x_decomp.h"
namespace fn_00200f90 {
PS2X_DECOMP(0x200F90, Call1FE428_6A3640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 6, reg64(ctx, 4));
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 5, 0x6A3640u);
    call(rdram, ctx, runtime, 0x1FE428u);
    retVoid(ctx);
}
} // namespace fn_00200f90

// ===== 0x200FB8 Find1FE338Then2D6DC0 (was 00200fb8_Find1FE338Then2D6DC0.cpp) =====
// 0x200FB8 Find1FE338Then2D6DC0(a): r = 0x1FE338(a, 0x6A36B8); 0 when r is 0, else 0x2D6DC0(r).
#include "ps2x_decomp.h"
namespace fn_00200fb8 {
PS2X_DECOMP(0x200FB8, Find1FE338Then2D6DC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t found = call(rdram, ctx, runtime, 0x1FE338u, {arg(ctx, 0), 0x6A36B8u});
    if (found == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x2D6DC0u, {found});
    ret(ctx, result);
}
} // namespace fn_00200fb8

// ===== 0x201010 ReadHandlerItem_201010 (was 00201010_ReadHandlerItem_201010.cpp) =====
// 0x201010 ReadHandlerItem(name, key, kind, extra, stream, length): loads one item of a stream. Unless 0x19F0B8
// answers something that 0x19F090(kind) does not clear, or FindByKey16 already knows the 16-byte key, the
// handler for (kind, stream) (0x200368) creates the item through its method +0x24 (this adjusted by +0x20; name,
// kind, extra, stream, length, a word it may fill); the item then gets copies of the name (+0x10) and the kind
// (+0x14), the key (+0x28, rehashed into bucket +0xC) and the filled word (+0x1C). A kind of 0x6A39B0's text goes
// to CopyClumpData 0x165588. An item skipped or found has its data (length bytes) read and dropped. The item found or made
// is added to the stream's target (0x204BE8) and its count +0x20 goes up. Returns the item.
#include "ps2x_decomp.h"
namespace fn_00201010 {
PS2X_DECOMP(0x201010, ReadHandlerItem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), key = arg(ctx, 1), kind = arg(ctx, 2), extra = arg(ctx, 3);
    const uint32_t stream = arg(ctx, 4), length = arg(ctx, 5);
    const Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t strFns = 0x73108Cu; // +8 strcpy, +0x24 strcmp, +0x30 strlen
    const auto strFn = [&](uint32_t off) { return g.ld32(strFns + off); };

    // a fresh copy of text (or 0) at item + off
    const auto copyText = [&](uint32_t item, uint32_t off, uint32_t text) {
        if (text == 0)
        {
            g.st32(item + off, 0);
            return;
        }
        call(rdram, ctx, runtime, strFn(0x30), {text});
        if (reg64(ctx, 2) == 0)
        {
            g.st32(item + off, 0);
            return;
        }
        call(rdram, ctx, runtime, strFn(0x30), {text});
        call(rdram, ctx, runtime, 0x2023C0u, {static_cast<uint32_t>(reg64(ctx, 2)) + 1u, 2u});
        const uint32_t copy = static_cast<uint32_t>(reg64(ctx, 2));
        g.st32(item + off, copy);
        call(rdram, ctx, runtime, strFn(0x8), {copy, text});
    };

    call(rdram, ctx, runtime, 0x19F0B8u);
    uint32_t skip = static_cast<uint32_t>(reg64(ctx, 2));
    setReg(ctx, 4, key);
    if (skip != 0)
    {
        call(rdram, ctx, runtime, 0x19F090u, {kind});
        if (reg64(ctx, 2) != 0)
            skip = 0;
    }
    call(rdram, ctx, runtime, 0x2018F0u, {key, 0u, 0u, 0u});
    uint32_t item = static_cast<uint32_t>(reg64(ctx, 2));

    bool readData = true;
    if (skip == 0 && item == 0)
    {
        const uint32_t filled = frame.at(0);
        g.st32(filled, 0);
        call(rdram, ctx, runtime, 0x200368u, {kind, stream});
        const uint32_t handler = static_cast<uint32_t>(reg64(ctx, 2));
        const uint32_t vt = g.ld32(handler + 0x14u);
        setReg(ctx, 11, vt);
        setReg(ctx, 10, filled);
        call(rdram, ctx, runtime, g.ld32(vt + 0x24u),
             {handler + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x20u)))), name,
              kind, extra, stream, length});
        item = static_cast<uint32_t>(reg64(ctx, 2));

        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(item + 0x10u)});
        copyText(item, 0x10u, name);
        call(rdram, ctx, runtime, 0x201798u, {item}); // UnlinkFromBucket
        const uint64_t k0 = g.ldu64(key), k1 = g.ldu64(key + 8u);
        g.stu64(item + 0x28u, k0);
        g.stu64(item + 0x30u, k1);
        const uint32_t w1 = g.ld32(item + 0x2Cu), w2 = g.ld32(item + 0x30u), w3 = g.ld32(item + 0x34u);
        g.st32(item + 0xCu, (g.ld32(item + 0x28u) + w1 + w2 + w3) & 0x3Fu);
        setReg(ctx, 5, w3);
        setReg(ctx, 6, w1);
        setReg(ctx, 7, w2);
        call(rdram, ctx, runtime, 0x201770u, {item}); // LinkIntoBucket
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(item + 0x14u)});
        copyText(item, 0x14u, kind);
        g.st32(item + 0x1Cu, g.ld32(filled));
        call(rdram, ctx, runtime, strFn(0x24), {kind, 0x6A39B0u});
        if (reg64(ctx, 2) == 0)
            call(rdram, ctx, runtime, 0x165588u, {g.ld32(0x338668u), item}); // CopyClumpData
        readData = false;
    }
    if (readData && length != 0)
    {
        call(rdram, ctx, runtime, 0x202490u, {length, 2u});
        const uint32_t buf = static_cast<uint32_t>(reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x24D518u, {stream, buf, length}); // RwStreamRead
        call(rdram, ctx, runtime, 0x2022E0u, {buf});
    }
    if (item != 0)
    {
        call(rdram, ctx, runtime, 0x204BE8u, {stream, item}); // AddHandlerToTarget
        g.st32(item + 0x20u, g.ld32(item + 0x20u) + 1u);
    }
    ret(ctx, item);
}
} // namespace fn_00201010

// ===== 0x2012A0 PurgeUnusedKeyObjects (was 002012a0_PurgeUnusedKeyObjects.cpp) =====
// 0x2012A0 PurgeUnusedKeyObjects(): frees the unused objects (use count +0x20 == 0) of the key-object list at
// *0x5C0168 (next at +0, name at +0x14, vtable at +0x3C whose +0x8 short adjusts this and +0xC is the deleting
// destructor, called with 3). The hook *0x7310B0(name, 0x6A38E0) compares each name with a special one (0 = same).
// First the objects with other names go, over and over until a whole pass frees nothing (freeing one can free
// another's use); then the special-name objects go in one pass. The walk takes the next link before freeing.
// Returns 0.
#include "ps2x_decomp.h"
namespace fn_002012a0 {
PS2X_DECOMP(0x2012A0, PurgeUnusedKeyObjects, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    constexpr uint32_t kList = 0x5C0168u, kCompareHook = 0x7310B0u, kSpecialName = 0x6A38E0u;
    auto destroy = [&](uint32_t object) {
        const uint32_t vt = g.ld32(object + 0x3Cu);
        call(rdram, ctx, runtime, g.ld32(vt + 0xCu),
             {object + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 8u))), 3u});
    };
    bool freed;
    do
    {
        freed = false;
        for (uint32_t object = g.ld32(kList); object != 0;)
        {
            const uint32_t next = g.ld32(object);
            const bool special =
                call(rdram, ctx, runtime, g.ld32(kCompareHook), {g.ld32(object + 0x14u), kSpecialName}) == 0;
            if (!special && g.ld32(object + 0x20u) == 0)
            {
                destroy(object);
                freed = true;
            }
            object = next;
        }
    } while (freed);
    for (uint32_t object = g.ld32(kList); object != 0;)
    {
        const uint32_t next = g.ld32(object);
        const bool special =
            call(rdram, ctx, runtime, g.ld32(kCompareHook), {g.ld32(object + 0x14u), kSpecialName}) == 0;
        if (special && g.ld32(object + 0x20u) == 0)
            destroy(object);
        object = next;
    }
    ret(ctx, 0);
}
} // namespace fn_002012a0

// ===== 0x201428 OpenKeyedFile_201428 (was 00201428_OpenKeyedFile_201428.cpp) =====
// 0x201428 OpenKeyedFile(a, key, c, path, name): looks the 16-byte key up in the 64-bucket table at 0x5C0170
// (bucket = sum of its words & 0x3F, nodes linked by +8, key at +0x28). Found: 0x201010(a, key, c, buffer, 0, 0).
// Not found: copies name and path into two stack buffers (string hook 0x73108C +8), turns backslashes into
// slashes, looks up the path's file id (FindFileId 0x205ED0), opens it (OpenFile 0x205110(path, 0, 1)) and calls
// 0x201010(a, key, c, nameBuffer, file, id); an opened file is registered (0x205F98). Returns 0x201010's answer.
#include "ps2x_decomp.h"
namespace fn_00201428 {
PS2X_DECOMP(0x201428, OpenKeyedFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), key = arg(ctx, 1), c = arg(ctx, 2), path = arg(ctx, 3), name = arg(ctx, 4);
    const Frame frame(ctx, 0x270);
    const int saves[6][2] = {{16, 0x260}, {17, 0x250}, {18, 0x240}, {19, 0x230}, {20, 0x220}, {21, 0x210}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x200), reg64(ctx, 31));

    const uint32_t k0 = g.ld32(key), k1 = g.ld32(key + 4u), k2 = g.ld32(key + 8u), k3 = g.ld32(key + 0xCu);
    uint32_t node = g.ld32(0x5C0170u + (((k0 + k1 + k2 + k3) & 0x3Fu) << 2));
    uint32_t found = 0;
    if (node != 0)
    {
        setReg(ctx, 7, k0); // the walk leaves the first key word in a3 and 0 in a2
        setReg(ctx, 6, 0u);
        for (; node != 0; node = g.ld32(node + 8u))
            if (g.ld32(node + 0x28u) == k0 && g.ld32(node + 0x2Cu) == k1 && g.ld32(node + 0x30u) == k2 &&
                g.ld32(node + 0x34u) == k3)
            {
                found = node;
                setReg(ctx, 6, 1u);
                break;
            }
    }
    setReg(ctx, 9, 0u);

    const uint32_t nameBuf = frame.at(0), pathBuf = frame.at(0x100);
    uint32_t file = 0, id = 0;
    if (found == 0)
    {
        call(rdram, ctx, runtime, g.ld32(0x731094u), {nameBuf, name}); // string copy hook (0x73108C +8)
        call(rdram, ctx, runtime, g.ld32(0x731094u), {pathBuf, path});
        call(rdram, ctx, runtime, 0x205DC8u, {nameBuf}); // BackslashToSlash
        call(rdram, ctx, runtime, 0x205DC8u, {pathBuf});
        id = call(rdram, ctx, runtime, 0x205ED0u, {pathBuf}); // FindFileId
        file = call(rdram, ctx, runtime, 0x205110u, {pathBuf, 0u, 1u}); // OpenFile_205110
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x201010u, {a, key, c, nameBuf, file, id});
    if (file != 0)
        call(rdram, ctx, runtime, 0x205F98u, {file}); // RegisterAndRefresh
    ret(ctx, result);
}
} // namespace fn_00201428

// ===== 0x2015C8 InitKeyObj_5C0168 (was 002015c8_InitKeyObj_5C0168.cpp) =====
// 0x2015C8 InitKeyObj_5C0168(obj): clears the fields, obj+0x3C = 0x6A3A00, obj+0xC = obj+0x28 & 0x3F; pushes obj on
// the front of the list at 0x5C0168 (obj+0 = old head, old head+4 = obj); 0x201770(obj); returns obj.
#include "ps2x_decomp.h"
namespace fn_002015c8 {
PS2X_DECOMP(0x2015C8, InitKeyObj_5C0168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    g.st32(o + 0x28u, 0);
    g.st32(o + 0x3Cu, 0x6A3A00u);
    g.st32(o, 0);
    g.st32(o + 4u, 0);
    g.st32(o + 0x10u, 0);
    g.st32(o + 0x14u, 0);
    g.st32(o + 0x20u, 0);
    g.st32(o + 0x34u, 0);
    g.st32(o + 0x2Cu, 0);
    g.st32(o + 0x30u, 0);
    g.st32(o + 0xCu, g.ld32(o + 0x28u) & 0x3Fu);
    const uint32_t head = g.ld32(0x5C0168u);
    if (head != 0)
    {
        g.st32(o, head);
        g.st32(g.ld32(0x5C0168u) + 4u, o);
    }
    g.st32(0x5C0168u, o);
    setReg64(ctx, 4, a0);
    call(rdram, ctx, runtime, 0x201770u);
    setReg64(ctx, 2, a0);
    retVoid(ctx);
}
} // namespace fn_002015c8

// ===== 0x201658 Dtor_6A3A00 (was 00201658_Dtor_6A3A00.cpp) =====
// 0x201658 Dtor_6A3A00(obj, flags): sets the vtable at +0x3C to 0x6A3A00 and clears +0x18, frees the buffers at
// +0x10 and +0x14 (0x2022E0), unlinks obj from the global list {obj+0 next, obj+4 prev; first at 0x5C0168},
// runs 0x201798(obj), and frees obj when flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"
namespace fn_00201658 {
PS2X_DECOMP(0x201658, Dtor_6A3A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    constexpr uint32_t kListFirst = 0x5C0168u;
    g.st32(obj + 0x18u, 0);
    const uint32_t buffer = g.ld32(obj + 0x10u);
    g.st32(obj + 0x3Cu, 0x6A3A00u);
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x14u)});
    const uint32_t prev = g.ld32(obj + 0x4u), next = g.ld32(obj + 0x0u);
    g.st32(prev != 0 ? prev + 0x0u : kListFirst, next);
    if (next != 0)
        g.st32(next + 0x4u, g.ld32(obj + 0x4u));
    call(rdram, ctx, runtime, 0x201798u, {obj});
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
} // namespace fn_00201658

// ===== 0x2016F0 SetKey16_201770 (was 002016f0_SetKey16_201770.cpp) =====
// 0x2016F0 SetKey16_201770(obj, key): 0x201798(obj, key); copies the 16 bytes at key to obj+0x28; obj+0xC = (sum
// of the four words) & 0x3F; returns 0x201770(obj, word3, word1, word2).
#include "ps2x_decomp.h"
namespace fn_002016f0 {
PS2X_DECOMP(0x2016F0, SetKey16_201770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    const uint32_t k = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x201798u);
    uint8_t b[16];
    for (uint32_t i = 0; i < 16; ++i)
        b[i] = g.ld8(k + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(o + 0x28u + i, b[i]);
    const uint32_t w1 = g.ld32(o + 0x2Cu);
    const uint32_t w0 = g.ld32(o + 0x28u);
    const uint32_t w2 = g.ld32(o + 0x30u);
    const uint32_t w3 = g.ld32(o + 0x34u);
    g.st32(o + 0xCu, (w0 + w1 + w2 + w3) & 0x3Fu);
    setReg64(ctx, 4, a0);
    setReg(ctx, 5, w3);
    setReg(ctx, 6, w1);
    setReg(ctx, 7, w2);
    call(rdram, ctx, runtime, 0x201770u);
    retVoid(ctx);
}
} // namespace fn_002016f0

// ===== 0x201770 LinkIntoBucket (was 00201770_LinkIntoBucket.cpp) =====
// 0x201770 LinkIntoBucket(obj): pushes obj onto the bucket list (obj+0xC) of the table at 0x5C0170 (the other half of
// UnlinkFromBucket); returns the bucket.
#include "ps2x_decomp.h"
namespace fn_00201770 {
PS2X_DECOMP(0x201770, LinkIntoBucket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = 0x5C0170u + (g.ld32(obj + 0xC) << 2);
    const uint32_t t2 = g.ld32(t1);
    g.st32(obj + 8, t2);
    g.st32(t1, obj);
    ret(ctx, t1);
}
} // namespace fn_00201770

// ===== 0x201798 UnlinkFromBucket (was 00201798_UnlinkFromBucket.cpp) =====
// 0x201798 UnlinkFromBucket(obj): removes obj from its chain in the bucket table at 0x5C0170 (bucket obj->+0xC,
// next at +8) and clears obj->+8. Returns obj->+8's old value if obj was first, obj if found further on, else 0
// (then the old next is written to address 8, as the original does).
#include "ps2x_decomp.h"
namespace fn_00201798 {
PS2X_DECOMP(0x201798, UnlinkFromBucket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t bucket = 0x5C0170u + g.ld32(obj + 0xC) * 4;
    uint32_t at = g.ld32(bucket);
    if (at == obj)
    {
        const uint32_t next = g.ld32(obj + 8);
        g.st32(bucket, next);
        g.st32(obj + 8, 0);
        return ret(ctx, next);
    }
    const uint32_t next = g.ld32(obj + 8);
    uint32_t v0 = at;
    while (at != 0)
    {
        v0 = g.ld32(at + 8);
        if (v0 == obj)
            break;
        at = v0;
    }
    g.st32(at + 8, next);
    g.st32(obj + 8, 0);
    ret(ctx, v0);
}
} // namespace fn_00201798

// ===== 0x2017F8 Call2002C8 (was 002017f8_Call2002C8.cpp) =====
// 0x2017F8 Call2002C8(...): passes its arguments on to 0x2002C8.
#include "ps2x_decomp.h"
namespace fn_002017f8 {
PS2X_DECOMP(0x2017F8, Call2002C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2002C8u);
    retVoid(ctx);
}
} // namespace fn_002017f8

// ===== 0x201820 Release_5C0168 (was 00201820_Release_5C0168.cpp) =====
// 0x201820 Release_5C0168(h, now): looks for h in the list at (word at 0x5C0168) (linked by +0); when found, its
// count (+0x20) goes down unless it is 0, and with now not 0, 0x201890(&cursor) runs (the cursor, holding h, is
// on the stack: 0x20-byte frame, return address at +0x10). Returns count - 1 when found without now, 0 when not
// found, 0x5C0000 for an empty list, as in the game.
#include "ps2x_decomp.h"
namespace fn_00201820 {
PS2X_DECOMP(0x201820, Release_5C0168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint64_t h = reg64(ctx, 4);
    uint32_t node = g.ld32(0x5C0168u);
    g.st32(f.at(0), node);
    if (node == 0)
    {
        ret(ctx, 0x5C0000u);
        return;
    }
    setReg(ctx, 6, 1);
    while (true)
    {
        node = g.ld32(f.at(0));
        if (sext(node) == h)
        {
            const uint32_t count = g.ld32(node + 0x20u);
            if (count != 0)
                g.st32(node + 0x20u, count - 1u);
            if (reg64(ctx, 5) == 0)
            {
                ret(ctx, count - 1u);
                return;
            }
            setReg(ctx, 4, f.at(0));
            call(rdram, ctx, runtime, 0x201890u);
            retVoid(ctx);
            return;
        }
        const uint32_t next = g.ld32(node);
        g.st32(f.at(0), next);
        if (next == 0)
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_00201820

// ===== 0x201890 PopIfUnused (was 00201890_PopIfUnused.cpp) =====
// 0x201890 PopIfUnused(holder): with top = word holder+0: 0 when top+0x20 is set (in use); otherwise, when top is
// not 0, holder+0 = top+0 (its next) and top's virtual deleting destructor runs (vtable at top+0x3C, entry +8:
// {delta (int16), function at +0xC}, called with (top + delta, 3)). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00201890 {
PS2X_DECOMP(0x201890, PopIfUnused, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t holder = arg(ctx, 0);
    const uint32_t top = ld32(rdram, holder);
    setReg(ctx, 6, top);
    if (ld32(rdram, top + 0x20u) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (top != 0)
    {
        const uint32_t vtable = ld32(rdram, top + 0x3Cu);
        const uint32_t next = ld32(rdram, top);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 8u));
        const uint32_t fn = ld32(rdram, vtable + 0xCu);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {top + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
        st32(rdram, holder, next);
    }
    ret(ctx, 1);
}
} // namespace fn_00201890

// ===== 0x2018F0 FindByKey16 (was 002018f0_FindByKey16.cpp) =====
// 0x2018F0 FindByKey16(key, out14, out1C, out10): looks up a 16-byte key (4 words) in the 64-bucket hash table at
// 0x5C0170 (bucket = sum of the words & 63; entries chained by +8, key at +0x28). Found: the entry's words +0x14,
// +0x1C, +0x10 go to whichever out pointers aren't 0, and the entry is returned; else 0. (Name is a guess.)
#include "ps2x_decomp.h"
namespace fn_002018f0 {
PS2X_DECOMP(0x2018F0, FindByKey16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), out14 = arg(ctx, 1), out1C = arg(ctx, 2), out10 = arg(ctx, 3);
    const uint32_t k[4] = {g.ld32(key), g.ld32(key + 4), g.ld32(key + 8), g.ld32(key + 12)};
    const uint32_t bucket = (k[0] + k[1] + k[2] + k[3]) & 63u;
    for (uint32_t e = g.ld32(0x5C0170u + bucket * 4); e != 0; e = g.ld32(e + 8))
    {
        if (g.ld32(e + 0x28) != k[0] || g.ld32(e + 0x2C) != k[1] || g.ld32(e + 0x30) != k[2] ||
            g.ld32(e + 0x34) != k[3])
            continue;
        if (out14)
            g.st32(out14, g.ld32(e + 0x14));
        if (out10)
            g.st32(out10, g.ld32(e + 0x10));
        if (out1C)
            g.st32(out1C, g.ld32(e + 0x1C));
        return ret(ctx, e);
    }
    ret(ctx, 0);
}
} // namespace fn_002018f0

// ===== 0x2019D0 Call201010Then19F0B8 (was 002019d0_Call201010Then19F0B8.cpp) =====
// 0x2019D0 Call201010Then19F0B8(a, b, c): r = 0x201010(a, b, c, 0x6A39F8), then 0x19F0B8() (registers as the first
// call left them); returns r.
#include "ps2x_decomp.h"
namespace fn_002019d0 {
PS2X_DECOMP(0x2019D0, Call201010Then19F0B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 7, 0x6A39F8u);
    const uint32_t result = call(rdram, ctx, runtime, 0x201010u);
    call(rdram, ctx, runtime, 0x19F0B8u);
    ret(ctx, result);
}
} // namespace fn_002019d0

// ===== 0x201A08 LoadAndAttach201820 (was 00201a08_LoadAndAttach201820.cpp) =====
// 0x201A08 LoadAndAttach201820(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf, word
// obj+4) (read); r = 0x2018F0(buf, &out, 0, 0) (stack slot); when r is not 0, 0x201820(r, 1); then operator
// delete(buf) (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_00201a08 {
PS2X_DECOMP(0x201A08, LoadAndAttach201820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(obj + 4u)});
    const uint32_t loaded = call(rdram, ctx, runtime, 0x2018F0u, {buffer, frame.at(0), 0u, 0u});
    if (loaded != 0)
        call(rdram, ctx, runtime, 0x201820u, {loaded, 1u});
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
} // namespace fn_00201a08

// ===== 0x201A88 LoadAndRegisterBlock (was 00201a88_LoadAndRegisterBlock.cpp) =====
// 0x201A88 LoadAndRegisterBlock(desc, source): reads desc's block (size at desc+4) into a new buffer (0x2023C0(size,
// 2), then 0x24D518(source, buffer, size)); the buffer holds five sections, each after the previous one's size word
// (buffer + 4 + [buffer], then +0x14 + [+0x10], ...). When 0x2018F0(second section, 0, 0, 0) finds nothing, they go
// to 0x201428 (all five) and the result's count (+0x20) goes up. The buffer is freed (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_00201a88 {
PS2X_DECOMP(0x201A88, LoadAndRegisterBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0), source = arg(ctx, 1);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(desc + 0x4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {source, buffer, g.ld32(desc + 0x4u)});
    const uint32_t first = buffer + 0x4u;
    const uint32_t second = first + g.ld32(buffer);
    const uint32_t third = second + 0x14u;
    const uint32_t fourthSize = third + g.ld32(second + 0x10u);
    const uint32_t fourth = fourthSize + 0x4u;
    const uint32_t fifth = fourth + g.ld32(fourthSize) + 0x4u;
    if (call(rdram, ctx, runtime, 0x2018F0u, {second, 0u, 0u, 0u}) == 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x201428u, {first, second, third, fourth, fifth});
        if (made != 0)
            g.st32(made + 0x20u, g.ld32(made + 0x20u) + 1u);
    }
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
} // namespace fn_00201a88

// ===== 0x201B70 ReadBlockAndRegister (was 00201b70_ReadBlockAndRegister.cpp) =====
// 0x201B70 ReadBlockAndRegister(desc, stream): reads a size word, a block of that size (into a new buffer from
// 0x2023C0(size, 2)) and a second word from stream (0x24D518 reads), hands the block's sections (as in
// LoadAndRegisterBlock: first, second, third, fifth) with the stream and the second word to 0x2019D0, runs 0x19F0B8,
// skips the rest of desc's length (+4, less both words, the block and 8) by reading it onto the stack, and frees
// the buffer (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_00201b70 {
PS2X_DECOMP(0x201B70, ReadBlockAndRegister, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t size = frame.at(0x10), word = frame.at(0x14);
    g.st32(size, 0);
    call(rdram, ctx, runtime, 0x24D518u, {stream, size, 4u});
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(size), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(size)});
    g.st32(word, 0);
    call(rdram, ctx, runtime, 0x24D518u, {stream, word, 4u});
    const uint32_t first = buffer + 0x4u;
    const uint32_t second = first + g.ld32(buffer);
    const uint32_t third = second + 0x14u;
    const uint32_t fourthSize = third + g.ld32(second + 0x10u);
    const uint32_t fifth = fourthSize + 0x4u + g.ld32(fourthSize) + 0x4u;
    call(rdram, ctx, runtime, 0x2019D0u, {first, second, third, fifth, stream, g.ld32(word)});
    call(rdram, ctx, runtime, 0x19F0B8u, {});
    const uint32_t rest = g.ld32(desc + 0x4u) - g.ld32(word) - g.ld32(size) - 8u;
    setReg(ctx, 6, rest);
    if (static_cast<int32_t>(rest) > 0)
        call(rdram, ctx, runtime, 0x24D518u, {stream, frame.at(0x0)});
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x30)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    retVoid(ctx);
}
} // namespace fn_00201b70

// ===== 0x201C60 Register70F715716 (was 00201c60_Register70F715716.cpp) =====
// 0x201C60 Register70F715716(): 0x200148(0x70F, 0x201A08), (0x715, 0x201A88) and (0x716, 0x201B70) (three handlers).
#include "ps2x_decomp.h"
namespace fn_00201c60 {
PS2X_DECOMP(0x201C60, Register70F715716, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x200148u, {0x70Fu, 0x201A08u});
    call(rdram, ctx, runtime, 0x200148u, {0x715u, 0x201A88u});
    call(rdram, ctx, runtime, 0x200148u, {0x716u, 0x201B70u});
    retVoid(ctx);
}
} // namespace fn_00201c60

// ===== 0x201CB0 Realloc_201CB0 (was 00201cb0_Realloc_201CB0.cpp) =====
// 0x201CB0 Realloc_201CB0(ptr, size, file, -, line): realloc over the game's two pools and the C heap. A block of
// the small pool (*0x5C0270, block size 0x202C30, free 0x202B60) or else of the medium pool (*0x5C0274, 0x203278 /
// free 0x203170): size 0 frees it and returns 0; a size that fits the block (not bigger, signed) returns the block;
// otherwise a new block is taken - the small pool for up to 0x40 bytes, the medium pool for up to 0x400, else
// malloc 0x3151C8(size + header 0x2020E8(), after 0x201F90()), which prints the out-of-memory message 0x6A3C18 with
// size, file, line when it fails - and the old bytes are copied (memcpy 0x1D7F70, the smaller of the two sizes) and
// the old block freed. When no new block can be had the old block is returned as it is. A pointer in neither pool
// goes to the C realloc 0x316060 (with the header added to a size that is not 0).
// The no-argument calls (0x201F90, 0x2020E8) see a0 as the game leaves it, so the pool loads go through a0 too.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00201cb0 {
PS2X_DECOMP(0x201CB0, Realloc_201CB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t ptr = arg(ctx, 0), size = arg(ctx, 1), file = arg(ctx, 2), line = reg(ctx, 8);
    constexpr uint32_t kSmallPool = 0x5C0270u, kMediumPool = 0x5C0274u, kOutOfMemory = 0x6A3C18u;
    auto loadA0 = [&](uint32_t global) {
        const uint32_t v = g.ld32(global);
        setReg(ctx, 4, v);
        return v;
    };
    // a new block of size bytes, or 0
    auto allocate = [&]() -> uint32_t {
        const uint32_t small = loadA0(kSmallPool);
        if (small != 0 && size < 0x41u)
            if (const uint32_t block = call(rdram, ctx, runtime, 0x202AB0u, {small, size}))
                return block;
        const uint32_t medium = loadA0(kMediumPool);
        if (medium != 0 && size < 0x401u)
            if (const uint32_t block = call(rdram, ctx, runtime, 0x202D80u, {medium, size}))
                return block;
        call(rdram, ctx, runtime, 0x201F90u, {});
        const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u, {});
        const uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {size + header});
        if (block == 0)
            call(rdram, ctx, runtime, 0x313C28u, {kOutOfMemory, size, file, line});
        return block;
    };
    // the block is in this pool (its size known): resize it there
    auto resize = [&](uint32_t pool, uint32_t blockSize, uint32_t freeFn) -> uint32_t {
        if (size == 0)
        {
            call(rdram, ctx, runtime, freeFn, {g.ld32(pool), ptr});
            return 0;
        }
        if (!(static_cast<int32_t>(blockSize) < static_cast<int32_t>(size)))
            return ptr;
        const uint32_t block = allocate();
        if (block == 0)
            return ptr;
        call(rdram, ctx, runtime, 0x1D7F70u,
             {block, ptr, static_cast<int32_t>(size) < static_cast<int32_t>(blockSize) ? size : blockSize});
        call(rdram, ctx, runtime, freeFn, {g.ld32(pool), ptr});
        return block;
    };

    if (const uint32_t small = loadA0(kSmallPool))
        if (const uint32_t blockSize = call(rdram, ctx, runtime, 0x202C30u, {small, ptr}))
            return ret(ctx, resize(kSmallPool, blockSize, 0x202B60u));
    if (const uint32_t medium = loadA0(kMediumPool))
        if (const uint32_t blockSize = call(rdram, ctx, runtime, 0x203278u, {medium, ptr}))
            return ret(ctx, resize(kMediumPool, blockSize, 0x203170u));
    if (size == 0)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x316060u, {ptr, 0u})), retVoid(ctx));
    call(rdram, ctx, runtime, 0x201F90u, {ptr});
    const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u, {});
    (static_cast<void>(call(rdram, ctx, runtime, 0x316060u, {ptr, size + header})), retVoid(ctx));
}
} // namespace fn_00201cb0

// ===== 0x201F58 Call3151C8_201F58 (was 00201f58_Call3151C8_201F58.cpp) =====
// 0x201F58 Call3151C8_201F58(...): calls 0x3151C8 (Malloc) with the arguments as they are and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_00201f58 {
PS2X_DECOMP(0x201F58, Call3151C8_201F58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x3151C8u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_00201f58

// ===== 0x201F90 GetStatic_6B4158 (was 00201f90_GetStatic_6B4158.cpp) =====
// 0x201F90 GetStatic_6B4158(): a function-local static: the first time (guard word 0x702CD8 still 0) it is built
// with 0x201FE8(0x6B4158), the guard set to 1 and its destructor 0x202790 registered with atexit (0x314EB8).
// Returns 0x6B4158.
#include "ps2x_decomp.h"
namespace fn_00201f90 {
PS2X_DECOMP(0x201F90, GetStatic_6B4158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (ld32(rdram, 0x702CD8u) == 0)
    {
        call(rdram, ctx, runtime, 0x201FE8u, {0x6B4158u});
        st32(rdram, 0x702CD8u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x202790u});
    }
    ret(ctx, 0x6B4158u);
}
} // namespace fn_00201f90

// ===== 0x201FE8 InitAllocators (was 00201fe8_InitAllocators.cpp) =====
// 0x201FE8 InitAllocators(result): result+0 = 0; unless already busy (word 0x5C027C), sets busy and creates the two
// allocators that are still missing: the small one (word 0x5C0270) = 0x2027B8(0x202160(0x24), 0x201F58(0xC0000, 0),
// 0xC0000) and the large one (word 0x5C0274) = 0x202FE0(0x202160(0x130), 0x1F5F18(), 0x280000); then clears busy.
// Returns result.
#include "ps2x_decomp.h"
namespace fn_00201fe8 {
PS2X_DECOMP(0x201FE8, InitAllocators, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t result = arg(ctx, 0);
    constexpr uint32_t kSmall = 0x5C0270u, kLarge = 0x5C0274u, kBusy = 0x5C027Cu;
    g.st32(result, 0);
    if (g.ld32(kBusy) != 0)
    {
        ret(ctx, result);
        return;
    }
    g.st32(kBusy, 1);
    if (g.ld32(kSmall) == 0)
    {
        const uint32_t memory = call(rdram, ctx, runtime, 0x201F58u, {0xC0000u, 0u});
        const uint32_t heap = call(rdram, ctx, runtime, 0x202160u, {0x24u});
        g.st32(kSmall, call(rdram, ctx, runtime, 0x2027B8u, {heap, memory, 0xC0000u}));
    }
    if (g.ld32(kLarge) == 0)
    {
        const uint32_t memory = call(rdram, ctx, runtime, 0x1F5F18u, {});
        const uint32_t heap = call(rdram, ctx, runtime, 0x202160u, {0x130u});
        g.st32(kLarge, call(rdram, ctx, runtime, 0x202FE0u, {heap, memory, 0x280000u}));
    }
    g.st32(kBusy, 0);
    ret(ctx, result);
}
} // namespace fn_00201fe8

// ===== 0x2020B8 DeletingDtor_2020B8 (was 002020b8_DeletingDtor_2020B8.cpp) =====
// 0x2020B8 DeletingDtor_2020B8(obj, flags): frees obj (0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_002020b8 {
PS2X_DECOMP(0x2020B8, DeletingDtor_2020B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_002020b8

// ===== 0x2020E8 Call202118Align16 (was 002020e8_Call202118Align16.cpp) =====
// 0x2020E8 Call202118Align16(...): 0x202118(...) rounded up to a multiple of 16.
#include "ps2x_decomp.h"
namespace fn_002020e8 {
PS2X_DECOMP(0x2020E8, Call202118Align16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x202118u);
    ret(ctx, (reg(ctx, 2) + 15u) & ~15u);
}
} // namespace fn_002020e8

// ===== 0x202118 ReturnZero_202118 (was 00202118_ReturnZero_202118.cpp) =====
// 0x202118 ReturnZero_202118(): returns 0.
#include "ps2x_decomp.h"
namespace fn_00202118 {
PS2X_DECOMP(0x202118, ReturnZero_202118, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00202118

// ===== 0x202140 ReturnZero_202140 (was 00202140_ReturnZero_202140.cpp) =====
// 0x202140 ReturnZero_202140(): returns 0.
#include "ps2x_decomp.h"
namespace fn_00202140 {
PS2X_DECOMP(0x202140, ReturnZero_202140, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00202140

// ===== 0x202160 OperatorNew_202160 (was 00202160_OperatorNew_202160.cpp) =====
// 0x202160 OperatorNew_202160(size): operator new(size). Small blocks (up to 64 bytes) come from the small pool *0x5C0270
// (0x202AB0) and up to 1 KB from the medium pool *0x5C0274 (0x202D80) when those exist; else, or when the pool is
// full, malloc (0x3151C8) of the size plus the header size 0x2020E8() (after 0x201F90). A failure is reported to
// 0x313C28("...", size, 0, 1) and returns 0.
#include "ps2x_decomp.h"
namespace fn_00202160 {
PS2X_DECOMP(0x202160, OperatorNew_202160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t size = arg(ctx, 0);
    constexpr uint32_t kSmallPool = 0x5C0270u, kMediumPool = 0x5C0274u;
    if (const uint32_t pool = g.ld32(kSmallPool); pool != 0 && size < 0x41u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202AB0u, {pool, size}))
            return ret(ctx, block);
    const uint32_t medium = g.ld32(kMediumPool);
    setReg(ctx, 4, medium); // a0 (the calls below see it)
    if (medium != 0 && size < 0x401u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202D80u, {medium, size}))
            return ret(ctx, block);
    call(rdram, ctx, runtime, 0x201F90u);
    const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u);
    if (const uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {size + header})) // malloc
        return ret(ctx, block);
    call(rdram, ctx, runtime, 0x313C28u, {0x6A3C18u, size, 0u, 1u}); // report the failure
    ret(ctx, 0);
}
} // namespace fn_00202160

// ===== 0x202220 OperatorNewArray_202220 (was 00202220_OperatorNewArray_202220.cpp) =====
// 0x202220 OperatorNewArray_202220(size): operator new[](size) (the same code as 0x202160). Small blocks (up to 64 bytes) come from the small pool *0x5C0270
// (0x202AB0) and up to 1 KB from the medium pool *0x5C0274 (0x202D80) when those exist; else, or when the pool is
// full, malloc (0x3151C8) of the size plus the header size 0x2020E8() (after 0x201F90). A failure is reported to
// 0x313C28("...", size, 0, 1) and returns 0.
#include "ps2x_decomp.h"
namespace fn_00202220 {
PS2X_DECOMP(0x202220, OperatorNewArray_202220, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t size = arg(ctx, 0);
    constexpr uint32_t kSmallPool = 0x5C0270u, kMediumPool = 0x5C0274u;
    if (const uint32_t pool = g.ld32(kSmallPool); pool != 0 && size < 0x41u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202AB0u, {pool, size}))
            return ret(ctx, block);
    const uint32_t medium = g.ld32(kMediumPool);
    setReg(ctx, 4, medium); // a0 (the calls below see it)
    if (medium != 0 && size < 0x401u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202D80u, {medium, size}))
            return ret(ctx, block);
    call(rdram, ctx, runtime, 0x201F90u);
    const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u);
    if (const uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {size + header})) // malloc
        return ret(ctx, block);
    call(rdram, ctx, runtime, 0x313C28u, {0x6A3C18u, size, 0u, 1u}); // report the failure
    ret(ctx, 0);
}
} // namespace fn_00202220

// ===== 0x2022E0 OperatorDelete (was 002022e0_OperatorDelete.cpp) =====
// 0x2022E0 OperatorDelete(p): nothing for 0; p goes back to the first pool that owns it (0x202B60(word 0x5C0270, p), then
// 0x203170(word 0x5C0274, p), each only when that pool exists, stopping at the first non-zero answer), else to
// free (0x315218).
#include "ps2x_decomp.h"
namespace fn_002022e0 {
PS2X_DECOMP(0x2022E0, OperatorDelete, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    if (p == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t smallPool = ld32(rdram, 0x5C0270u);
    setReg(ctx, 2, 0x5C0000u);
    if (smallPool != 0 && call(rdram, ctx, runtime, 0x202B60u, {smallPool, p}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bigPool = ld32(rdram, 0x5C0274u);
    setReg(ctx, 2, 0x5C0000u);
    if (bigPool != 0 && call(rdram, ctx, runtime, 0x203170u, {bigPool, p}) != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x315218u, {p});
    retVoid(ctx);
}
} // namespace fn_002022e0

// ===== 0x202350 OperatorDeleteArray (was 00202350_OperatorDeleteArray.cpp) =====
// 0x202350 OperatorDeleteArray(p): nothing for 0; p goes back to the first pool that owns it (0x202B60(word 0x5C0270, p), then
// 0x203170(word 0x5C0274, p), each only when that pool exists, stopping at the first non-zero answer), else to
// free (0x315218).
#include "ps2x_decomp.h"
namespace fn_00202350 {
PS2X_DECOMP(0x202350, OperatorDeleteArray, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    if (p == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t smallPool = ld32(rdram, 0x5C0270u);
    setReg(ctx, 2, 0x5C0000u);
    if (smallPool != 0 && call(rdram, ctx, runtime, 0x202B60u, {smallPool, p}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bigPool = ld32(rdram, 0x5C0274u);
    setReg(ctx, 2, 0x5C0000u);
    if (bigPool != 0 && call(rdram, ctx, runtime, 0x203170u, {bigPool, p}) != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x315218u, {p});
    retVoid(ctx);
}
} // namespace fn_00202350

// ===== 0x2023C0 OperatorNewTagged_2023C0 (was 002023c0_OperatorNewTagged_2023C0.cpp) =====
// 0x2023C0 OperatorNewTagged_2023C0(size, tag): operator new(size, tag). Small blocks (up to 64 bytes) come from the small pool *0x5C0270
// (0x202AB0) and up to 1 KB from the medium pool *0x5C0274 (0x202D80) when those exist; else, or when the pool is
// full, malloc (0x3151C8) of the size plus the header size 0x2020E8() (after 0x201F90). A failure is reported to
// 0x313C28("...", size, 1, tag) and returns 0.
#include "ps2x_decomp.h"

extern "C" void ps2xAlloc12401Game(uint32_t size, uint32_t ra, int from); // port 12401 (native/ps2x_allocs_12401.c): counted, log only

PS2X_DECOMP(0x2023C0, OperatorNewTagged_2023C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t size = arg(ctx, 0);
    const uint32_t tag = arg(ctx, 1);
    const uint32_t ra12401 = reg(ctx, 31); // port 12401: the game function that asked
    constexpr uint32_t kSmallPool = 0x5C0270u, kMediumPool = 0x5C0274u;
    if (const uint32_t pool = g.ld32(kSmallPool); pool != 0 && size < 0x41u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202AB0u, {pool, size}))
            return ps2xAlloc12401Game(size, ra12401, 0), ret(ctx, block);
    const uint32_t medium = g.ld32(kMediumPool);
    setReg(ctx, 4, medium); // a0 (the calls below see it)
    if (medium != 0 && size < 0x401u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202D80u, {medium, size}))
            return ps2xAlloc12401Game(size, ra12401, 1), ret(ctx, block);
    call(rdram, ctx, runtime, 0x201F90u);
    const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u);
    if (const uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {size + header})) // malloc
        return ps2xAlloc12401Game(size, ra12401, 2), ret(ctx, block);
    ps2xAlloc12401Game(size, ra12401, 3); // port 12401
    call(rdram, ctx, runtime, 0x313C28u, {0x6A3C18u, size, 1u, tag}); // report the failure
    ret(ctx, 0);
}

// ===== 0x202490 OperatorNewArrayTagged_202490 (was 00202490_OperatorNewArrayTagged_202490.cpp) =====
// 0x202490 OperatorNewArrayTagged_202490(size, tag): operator new[](size, tag) (the same code as 0x2023C0). Small blocks (up to 64 bytes) come from the small pool *0x5C0270
// (0x202AB0) and up to 1 KB from the medium pool *0x5C0274 (0x202D80) when those exist; else, or when the pool is
// full, malloc (0x3151C8) of the size plus the header size 0x2020E8() (after 0x201F90). A failure is reported to
// 0x313C28("...", size, 1, tag) and returns 0.
#include "ps2x_decomp.h"
namespace fn_00202490 {
PS2X_DECOMP(0x202490, OperatorNewArrayTagged_202490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t size = arg(ctx, 0);
    const uint32_t tag = arg(ctx, 1);
    constexpr uint32_t kSmallPool = 0x5C0270u, kMediumPool = 0x5C0274u;
    if (const uint32_t pool = g.ld32(kSmallPool); pool != 0 && size < 0x41u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202AB0u, {pool, size}))
            return ret(ctx, block);
    const uint32_t medium = g.ld32(kMediumPool);
    setReg(ctx, 4, medium); // a0 (the calls below see it)
    if (medium != 0 && size < 0x401u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202D80u, {medium, size}))
            return ret(ctx, block);
    call(rdram, ctx, runtime, 0x201F90u);
    const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u);
    if (const uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {size + header})) // malloc
        return ret(ctx, block);
    call(rdram, ctx, runtime, 0x313C28u, {0x6A3C18u, size, 1u, tag}); // report the failure
    ret(ctx, 0);
}
} // namespace fn_00202490

// ===== 0x202570 OperatorNew_202570 (was 00202570_OperatorNew_202570.cpp) =====
// 0x202570 OperatorNew_202570(size): an operator new(size) variant (failure report kind 2). Small blocks (up to 64 bytes) come from the small pool *0x5C0270
// (0x202AB0) and up to 1 KB from the medium pool *0x5C0274 (0x202D80) when those exist; else, or when the pool is
// full, malloc (0x3151C8) of the size plus the header size 0x2020E8() (after 0x201F90). A failure is reported to
// 0x313C28("...", size, 2, 0) and returns 0.
#include "ps2x_decomp.h"
namespace fn_00202570 {
PS2X_DECOMP(0x202570, OperatorNew_202570, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t size = arg(ctx, 0);
    constexpr uint32_t kSmallPool = 0x5C0270u, kMediumPool = 0x5C0274u;
    if (const uint32_t pool = g.ld32(kSmallPool); pool != 0 && size < 0x41u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202AB0u, {pool, size}))
            return ret(ctx, block);
    const uint32_t medium = g.ld32(kMediumPool);
    setReg(ctx, 4, medium); // a0 (the calls below see it)
    if (medium != 0 && size < 0x401u)
        if (const uint32_t block = call(rdram, ctx, runtime, 0x202D80u, {medium, size}))
            return ret(ctx, block);
    call(rdram, ctx, runtime, 0x201F90u);
    const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u);
    if (const uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {size + header})) // malloc
        return ret(ctx, block);
    call(rdram, ctx, runtime, 0x313C28u, {0x6A3C18u, size, 2u, 0u}); // report the failure
    ret(ctx, 0);
}
} // namespace fn_00202570

// ===== 0x202630 FreeMemory (was 00202630_FreeMemory.cpp) =====
// 0x202630 FreeMemory(p): nothing for 0; p goes back to the first pool that owns it (0x202B60(word 0x5C0270, p), then
// 0x203170(word 0x5C0274, p), each only when that pool exists, stopping at the first non-zero answer), else to
// free (0x315218).
#include "ps2x_decomp.h"
namespace fn_00202630 {
PS2X_DECOMP(0x202630, FreeMemory, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    if (p == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t smallPool = ld32(rdram, 0x5C0270u);
    setReg(ctx, 2, 0x5C0000u);
    if (smallPool != 0 && call(rdram, ctx, runtime, 0x202B60u, {smallPool, p}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bigPool = ld32(rdram, 0x5C0274u);
    setReg(ctx, 2, 0x5C0000u);
    if (bigPool != 0 && call(rdram, ctx, runtime, 0x203170u, {bigPool, p}) != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x315218u, {p});
    retVoid(ctx);
}
} // namespace fn_00202630

// ===== 0x2026A0 Call201CB0Mode2 (was 002026a0_Call201CB0Mode2.cpp) =====
// 0x2026A0 Call201CB0Mode2(a, b): 0x201CB0(a, b, 2, 0x40000, 0); returns what it returns.
#include "ps2x_decomp.h"
namespace fn_002026a0 {
PS2X_DECOMP(0x2026A0, Call201CB0Mode2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x201CB0u, {arg(ctx, 0), arg(ctx, 1), 2u, 0x40000u, 0u});
    retVoid(ctx);
}
} // namespace fn_002026a0

// ===== 0x2026C8 Calloc_2026C8 (was 002026c8_Calloc_2026C8.cpp) =====
// 0x2026C8 Calloc_2026C8(count, size): when the pool at 0x5C0274 exists and count * size (EE mult, low 32 bits) is
// at most 0x400, tries 0x203108(pool, bytes) first; otherwise (or when that gives 0) 0x314FA0(count, size).
#include "ps2x_decomp.h"
namespace fn_002026c8 {
PS2X_DECOMP(0x2026C8, Calloc_2026C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t count = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t pool = ld32(rdram, 0x5C0274u);
    setReg(ctx, 2, 0x5C0000u);
    if (pool != 0)
    {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(size)) * static_cast<int64_t>(static_cast<int32_t>(count));
        const uint32_t bytes = static_cast<uint32_t>(product);
        ctx->lo = sext(bytes);
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        setReg(ctx, 2, bytes < 0x401u ? 1u : 0u);
        if (bytes < 0x401u && call(rdram, ctx, runtime, 0x203108u, {pool, bytes}) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x314FA0u, {count, size});
    retVoid(ctx);
}
} // namespace fn_002026c8

// ===== 0x202730 Shutdown_5C0270 (was 00202730_Shutdown_5C0270.cpp) =====
// 0x202730 Shutdown_5C0270(...): 0x24C9C8(...), then 0x202A28(p) for p = word at 0x5C0270 and 0x202F28(q) for q =
// word at 0x5C0274, each when not 0. v0 is left as 0x5C0000 when the last is skipped, as in the game.
#include "ps2x_decomp.h"
namespace fn_00202730 {
PS2X_DECOMP(0x202730, Shutdown_5C0270, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24C9C8u);
    const uint32_t p = g.ld32(0x5C0270u);
    setReg(ctx, 4, p);
    if (p != 0)
        call(rdram, ctx, runtime, 0x202A28u);
    const uint32_t q = g.ld32(0x5C0274u);
    setReg(ctx, 4, q);
    setReg(ctx, 2, 0x5C0000u);
    if (q != 0)
        call(rdram, ctx, runtime, 0x202F28u);
    retVoid(ctx);
}
} // namespace fn_00202730

// ===== 0x202790 FreePool_6B4158 (was 00202790_FreePool_6B4158.cpp) =====
// 0x202790 FreePool_6B4158(): 0x2020B8(0x6B4158, 2) for the static pool object at 0x6B4158 (its atexit destructor).
// The game's code starts 8 bytes after the bounds in funcs2.json.
#include "ps2x_decomp.h"
namespace fn_00202790 {
PS2X_DECOMP(0x202790, FreePool_6B4158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2020B8u, {0x6B4158u, 2u});
    retVoid(ctx);
}
} // namespace fn_00202790

// ===== 0x2027B8 InitSmallAllocator_2027B8 (was 002027b8_InitSmallAllocator_2027B8.cpp) =====
// 0x2027B8 InitSmallAllocator(pool, base, size): sets up a small-block pool over [base, base + size) through a heap
// kept on the stack (InitHeapBlock 0x21BD90, HeapAllocLast 0x21BE38, HeapAllocFirst 0x21BDA8, HeapTotal 0x21BFA8).
// Sizes 0-64 fall in classes (rounded up to 4, past 16 up to 16): +0x14 maps each size to its class record
// (+0x10, 0x1C bytes: two links, the largest size, 0x200 / that size, three zero words), +0x1C counts the classes.
// The rest of the heap goes in 0x208-byte pages: +0x20 page records (+0xC, 8 bytes each), and those whose
// 0x200-byte block came from the heap are linked from +0x18. Returns the pool.
#include "ps2x_decomp.h"
namespace fn_002027b8 {
PS2X_DECOMP(0x2027B8, InitSmallAllocator, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), base = arg(ctx, 1), size = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t heap = frame.at(0);
    const auto sizeClass = [](uint32_t n) {
        uint32_t c = (n + 3u) & ~3u;
        if (static_cast<int32_t>(c) >= 0x11)
            c = (c + 0xFu) & ~0xFu;
        return c;
    };
    const auto setLoHi = [&](int64_t product) {
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    };
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first.
    const auto divide = [&](int32_t a, int32_t b) {
        int32_t q, r;
        if (b == 0)
            q = a < 0 ? 1 : -1, r = a;
        else if (b == -1 && a == INT32_MIN)
            q = a, r = 0;
        else
            q = a / b, r = a % b;
        ctx->lo = sext(static_cast<uint32_t>(q));
        ctx->hi = sext(static_cast<uint32_t>(r));
        if (b == 0)
            runtime->handleBreak(rdram, ctx);
        return q;
    };

    call(rdram, ctx, runtime, 0x21BD90u, {heap, base, size});
    g.st32(pool + 8u, size);
    g.st32(pool + 0u, base);
    g.st32(pool + 4u, base + size);
    call(rdram, ctx, runtime, 0x21BE38u, {heap, 0x104u});
    g.st32(pool + 0x14u, static_cast<uint32_t>(reg64(ctx, 2)));

    // count the classes
    g.st32(pool + 0x1Cu, 0);
    uint32_t prev = 0, cls = 0;
    for (uint32_t n = 0; n <= 64; ++n)
    {
        cls = sizeClass(n);
        if (cls != prev)
            g.st32(pool + 0x1Cu, g.ld32(pool + 0x1Cu) + 1u);
        prev = cls;
    }
    const int64_t bytes = static_cast<int64_t>(static_cast<int32_t>(g.ld32(pool + 0x1Cu))) * 0x1C;
    setLoHi(bytes);
    setReg64(ctx, 6, ~uint64_t{3}); // a2 = -4
    setReg(ctx, 7, cls);            // a3: the last class
    call(rdram, ctx, runtime, 0x21BE38u, {heap, static_cast<uint32_t>(bytes)});
    g.st32(pool + 0x10u, static_cast<uint32_t>(reg64(ctx, 2)));

    // map each size to its class record (the record before the first for size 0); the record keeps the largest size
    g.st32(pool + 0x1Cu, 0);
    prev = 0;
    uint32_t slot = 0;
    for (uint32_t n = 0; n <= 64; ++n)
    {
        cls = sizeClass(n);
        if (cls != prev)
            g.st32(pool + 0x1Cu, g.ld32(pool + 0x1Cu) + 1u);
        const int64_t off = static_cast<int64_t>(static_cast<int32_t>(g.ld32(pool + 0x1Cu))) * 0x1C;
        setLoHi(off);
        g.st32(g.ld32(pool + 0x14u) + n * 4u, g.ld32(pool + 0x10u) + static_cast<uint32_t>(off) - 0x1Cu);
        slot = n * 4u + g.ld32(pool + 0x14u);
        g.st32(g.ld32(slot) + 8u, n);
        prev = cls;
    }
    setReg64(ctx, 8, 0x1C);
    setReg64(ctx, 9, ~uint64_t{15});
    setReg64(ctx, 10, ~uint64_t{3});
    setReg(ctx, 4, slot);
    setReg(ctx, 5, slot);
    setReg(ctx, 6, cls);
    setReg(ctx, 7, cls);

    // the class records
    if (static_cast<int32_t>(g.ld32(pool + 0x1Cu)) > 0)
    {
        uint32_t off = 0, k = 0;
        int32_t q = 0;
        do
        {
            ++k;
            const uint32_t rec = g.ld32(pool + 0x10u) + off;
            g.st32(rec, 0);
            g.st32(g.ld32(pool + 0x10u) + off + 4u, 0);
            const uint32_t r = g.ld32(pool + 0x10u) + off;
            q = divide(0x200, static_cast<int32_t>(g.ld32(r + 8u)));
            g.st32(r + 0xCu, static_cast<uint32_t>(q));
            g.st32(g.ld32(pool + 0x10u) + off + 0x10u, 0);
            g.st32(g.ld32(pool + 0x10u) + off + 0x14u, 0);
            g.st32(g.ld32(pool + 0x10u) + off + 0x18u, 0);
            off += 0x1Cu;
        } while (static_cast<int32_t>(k) < static_cast<int32_t>(g.ld32(pool + 0x1Cu)));
        setReg(ctx, 4, static_cast<uint32_t>(q));
        setReg(ctx, 5, off);
        setReg(ctx, 6, 0x200);
        setReg(ctx, 7, 0);
    }

    // the pages
    call(rdram, ctx, runtime, 0x21BFA8u, {heap});
    const int32_t pages = divide(static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)) - 0xFu), 0x208);
    g.st32(pool + 0x20u, static_cast<uint32_t>(pages));
    call(rdram, ctx, runtime, 0x21BE38u, {heap, static_cast<uint32_t>(pages) << 3});
    uint32_t page = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(pool + 0xCu, page);
    g.st32(pool + 0x18u, 0);
    if (static_cast<int32_t>(g.ld32(pool + 0x20u)) > 0)
    {
        int32_t k = 0;
        do
        {
            g.st32(page, 0);
            g.st32(page + 4u, 0);
            call(rdram, ctx, runtime, 0x21BDA8u, {heap, 0x200u});
            if (reg64(ctx, 2) != 0)
            {
                g.st32(page, g.ld32(pool + 0x18u));
                g.st32(pool + 0x18u, page);
            }
            ++k;
            page += 8u;
        } while (k < static_cast<int32_t>(g.ld32(pool + 0x20u)));
    }
    ret(ctx, pool);
}
} // namespace fn_002027b8

// ===== 0x202A28 CheckSmallPool (was 00202a28_CheckSmallPool.cpp) =====
// 0x202A28 CheckSmallPool(pool): a debug pass over a pool: a busy-wait of +0x1C rounds, a walk to the end of the list
// +0x18, then a check of the +0x1C chunk records (0x1C bytes each, from +0x10) that each one's word +0xC is set: a 0
// runs break 7. Returns the last word checked (0 when nothing was).
#include "ps2x_decomp.h"
namespace fn_00202a28 {
PS2X_DECOMP(0x202A28, CheckSmallPool, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    // (the game's delay loop: +0x1C rounds of nops)
    uint32_t node = g.ld32(pool + 0x18u);
    if (node != 0)
        while ((node = g.ld32(node)) != 0)
            ;
    uint32_t last = 0;
    const int32_t chunks = static_cast<int32_t>(g.ld32(pool + 0x1Cu));
    uint32_t record = g.ld32(pool + 0x10u) + 0xCu;
    for (int32_t left = chunks; left > 0; --left, record += 0x1Cu)
    {
        last = g.ld32(record);
        if (last == 0)
            // PS2RECOMP-QUIRK: PS2Recomp's break goes to the runtime and the loop goes on; the EE traps here
            runtime->handleBreak(rdram, ctx);
    }
    ret(ctx, last);
}
} // namespace fn_00202a28

// ===== 0x202AB0 TakeFromPool_202CB8 (was 00202ab0_TakeFromPool_202CB8.cpp) =====
// 0x202AB0 TakeFromPool_202CB8(mgr, i): 0 unless 1 <= i <= 64 (whole register); pool = (mgr+0x14)[i]; when its free
// list (+4) is empty, 0x202CB8(mgr, pool) refills it (still empty -> 0). Takes the first free item: +0x18 (free) -1,
// +0x14 (used) +1, +0x10 = max(+0x10, used), the global used size at 0x5C0280 += item size (+8). Returns the item.
#include "ps2x_decomp.h"
namespace fn_00202ab0 {
PS2X_DECOMP(0x202AB0, TakeFromPool_202CB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t i = static_cast<int64_t>(reg64(ctx, 5));
    if (i <= 0)
        return ret(ctx, 0);
    if (!(i < 0x41))
        return ret(ctx, 0);
    const uint32_t pool = g.ld32((static_cast<uint32_t>(i) << 2) + g.ld32(arg(ctx, 0) + 0x14u));
    if (g.ld32(pool + 4u) == 0)
    {
        setReg64(ctx, 5, pool);
        call(rdram, ctx, runtime, 0x202CB8u);
        if (g.ld32(pool + 4u) == 0)
            return ret(ctx, 0);
    }
    const uint32_t freeN = g.ld32(pool + 0x18u);
    const uint32_t used = g.ld32(pool + 0x14u);
    const uint32_t item = g.ld32(pool + 4u);
    g.st32(pool + 0x18u, freeN - 1u);
    const uint32_t u = used + 1u;
    const int32_t hi = static_cast<int32_t>(g.ld32(pool + 0x10u));
    const uint32_t next = g.ld32(item);
    g.st32(pool + 0x14u, u);
    g.st32(pool + 4u, next);
    if (hi < static_cast<int32_t>(u))
        g.st32(pool + 0x10u, u);
    const uint32_t size = g.ld32(pool + 8u);
    g.st32(0x5C0280u, g.ld32(0x5C0280u) + size);
    ret(ctx, item);
}
} // namespace fn_00202ab0

// ===== 0x202B60 PagePoolFree (was 00202b60_PagePoolFree.cpp) =====
// 0x202B60 PagePoolFree(pool, addr): frees a block of the page pool. Blocks in [pool->+0, pool->+4) are in 512-byte
// pages; page entries (8 bytes each, array at pool->+0xC, count at pool->+0x20) point at +4 to the chunk that owns
// the page. The block goes onto the chunk's free list (chunk->+4), the chunk's free count (+0x18) goes up and its
// used count (+0x14) down, and the in-use byte count at 0x5C0280 goes down by the chunk's block size (+8).
// Returns 1, or 0 if addr isn't the pool's.
#include "ps2x_decomp.h"
namespace fn_00202b60 {
PS2X_DECOMP(0x202B60, PagePoolFree, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), addr = arg(ctx, 1);
    const uint32_t lo = g.ld32(pool);
    if (addr < lo || !(addr < g.ld32(pool + 4)))
        return ret(ctx, 0);
    const int32_t page = static_cast<int32_t>(addr - lo) / 0x200;
    if (page < 0 || !(page < static_cast<int32_t>(g.ld32(pool + 0x20))))
        return ret(ctx, 0);
    const uint32_t entry = g.ld32(pool + 0xC) + static_cast<uint32_t>(page) * 8;
    if (g.ld32(entry + 4) == 0)
        return ret(ctx, 0);
    g.st32(addr, g.ld32(g.ld32(entry + 4) + 4));
    g.st32(g.ld32(entry + 4) + 4, addr);
    uint32_t c = g.ld32(entry + 4);
    g.st32(c + 0x18, g.ld32(c + 0x18) + 1);
    c = g.ld32(entry + 4);
    g.st32(c + 0x14, g.ld32(c + 0x14) - 1);
    c = g.ld32(entry + 4);
    const uint32_t used = g.ld32(0x5C0280u);
    g.st32(0x5C0280u, used - g.ld32(c + 8));
    ret(ctx, 1);
}
} // namespace fn_00202b60

// ===== 0x202C30 PagePoolBlockSize (was 00202c30_PagePoolBlockSize.cpp) =====
// 0x202C30 PagePoolBlockSize(pool, addr): the block size (chunk->+8) of the page-pool block at addr (see
// PagePoolFree), or 0 if addr is not in the pool.
#include "ps2x_decomp.h"
namespace fn_00202c30 {
PS2X_DECOMP(0x202C30, PagePoolBlockSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), addr = arg(ctx, 1);
    const uint32_t lo = g.ld32(pool);
    if (addr < lo || !(addr < g.ld32(pool + 4)))
        return ret(ctx, 0);
    const int32_t page = static_cast<int32_t>(addr - lo) / 0x200;
    if (page < 0 || !(page < static_cast<int32_t>(g.ld32(pool + 0x20))))
        return ret(ctx, 0);
    const uint32_t entry = g.ld32(pool + 0xC) + static_cast<uint32_t>(page) * 8;
    if (g.ld32(entry + 4) == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(g.ld32(entry + 4) + 8));
}
} // namespace fn_00202c30

// ===== 0x202CB8 RefillPool_202D78 (was 00202cb8_RefillPool_202D78.cpp) =====
// 0x202CB8 RefillPool_202D78(mgr, pool): takes a free 512-byte-per-8 block from mgr+0x18 (0x202D78(mgr, pool) first
// when there is none; 0 if still none), notes the pool in it (+4), cuts the block's memory (mgr+0 + index * 512)
// into the pool's count (+0xC) items of size (+8) pushed on the pool's free list (+4), links the block into the
// pool's blocks (+0) and adds count to the pool's free total (+0x18). Returns the block.
#include "ps2x_decomp.h"
namespace fn_00202cb8 {
PS2X_DECOMP(0x202CB8, RefillPool_202D78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kMgrBase = 0x0, kMgrBlocks = 0xC, kMgrFree = 0x18;
    constexpr uint32_t kPoolBlocks = 0x0, kPoolFreeList = 0x4, kPoolItemSize = 0x8, kPoolCount = 0xC, kPoolFreeN = 0x18;
    const uint32_t mgr = arg(ctx, 0), pool = arg(ctx, 1);
    if (g.ld32(mgr + kMgrFree) == 0)
    {
        call(rdram, ctx, runtime, 0x202D78u);
        if (g.ld32(mgr + kMgrFree) == 0)
            return ret(ctx, 0);
    }
    const uint32_t block = g.ld32(mgr + kMgrFree);
    const uint32_t first = g.ld32(mgr + kMgrBlocks);
    g.st32(mgr + kMgrFree, g.ld32(block));
    const uint32_t offset = ((block - first) >> 3) << 9;
    g.st32(block + 4u, pool);
    uint32_t item = g.ld32(mgr + kMgrBase) + offset;
    int32_t n = static_cast<int32_t>(g.ld32(pool + kPoolCount));
    const uint32_t size = g.ld32(pool + kPoolItemSize);
    while (n > 0)
    {
        g.st32(item, g.ld32(pool + kPoolFreeList));
        --n;
        g.st32(pool + kPoolFreeList, item);
        item += size;
    }
    g.st32(block, g.ld32(pool + kPoolBlocks));
    g.st32(pool + kPoolBlocks, block);
    g.st32(pool + kPoolFreeN, g.ld32(pool + kPoolFreeN) + g.ld32(pool + kPoolCount));
    ret(ctx, block);
}
} // namespace fn_00202cb8

// ===== 0x202D78 Nothing_202D78 (was 00202d78_Nothing_202D78.cpp) =====
// 0x202D78 Nothing_202D78(): does nothing.
#include "ps2x_decomp.h"
namespace fn_00202d78 {
PS2X_DECOMP(0x202D78, Nothing_202D78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00202d78

// ===== 0x202D80 MediumPoolAlloc (was 00202d80_MediumPoolAlloc.cpp) =====
// 0x202D80 MediumPoolAlloc(pool, size): a block of 1-1024 bytes (rounded up to 16) from the medium pool, else 0.
// Each allocation gets a 12-byte record {next, size, block} from the pool's free records +0xC (refilled by 0x203300
// when empty). The block is the first free one in the size's bucket (pool + 0x18 + size / 4), else a new one from
// the pool's arena +0x120 (0x21BDA8; when that fails and over 100 chunks exist (+0x11C), 0x203360 frees some and it
// is tried again; failing, the record goes back). The record goes into the hash table +0x10 by the block's 8 KB page
// from the pool's base +0, and the bytes in use *0x5C0284 go up by the size.
#include "ps2x_decomp.h"
namespace fn_00202d80 {
PS2X_DECOMP(0x202D80, MediumPoolAlloc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t pool = arg(ctx, 0);
    const int32_t size = static_cast<int32_t>(arg(ctx, 1));
    constexpr uint32_t kInUse = 0x5C0284u;
    if (size <= 0 || !(size < 0x401))
        return ret(ctx, 0);
    const uint32_t rounded = static_cast<uint32_t>(size + 15) & ~15u;
    const uint32_t bucket = pool + static_cast<uint32_t>(static_cast<int32_t>(rounded) >> 2) + 0x18u;
    uint32_t record = g.ld32(pool + 0xCu);
    if (record == 0)
    {
        call(rdram, ctx, runtime, 0x203300u, {pool}); // more records
        record = g.ld32(pool + 0xCu);
        if (record == 0)
            return ret(ctx, 0);
    }
    g.st32(pool + 0xCu, g.ld32(record));
    // files the record in the hash table by the block's page
    auto file = [&](uint32_t block) {
        const int32_t offset = static_cast<int32_t>(block - g.ld32(pool));
        const uint32_t slot = g.ld32(pool + 0x10u) + static_cast<uint32_t>(offset / 0x2000) * 4u;
        g.st32(record, g.ld32(slot));
        g.st32(slot, record);
        g.st32(kInUse, g.ld32(kInUse) + rounded);
    };
    if (const uint32_t block = g.ld32(bucket))
    {
        g.st32(bucket, g.ld32(block));
        g.st32(record + 8u, block);
        g.st32(record + 4u, rounded);
        file(block);
        return ret(ctx, g.ld32(record + 8u));
    }
    setReg(ctx, 7, 0); // a3: the empty bucket's 0, as the game leaves it (the arena call sees it)
    const uint32_t arena = pool + 0x120u;
    uint32_t block = call(rdram, ctx, runtime, 0x21BDA8u, {arena, rounded});
    if (block == 0 && !(static_cast<int32_t>(g.ld32(pool + 0x11Cu)) < 0x65))
    {
        call(rdram, ctx, runtime, 0x203360u, {pool}); // free some chunks
        block = call(rdram, ctx, runtime, 0x21BDA8u, {arena, rounded});
    }
    if (block == 0)
    {
        g.st32(record, g.ld32(pool + 0xCu)); // the record goes back
        g.st32(pool + 0xCu, record);
        return ret(ctx, 0);
    }
    g.st32(record + 8u, block);
    g.st32(record + 4u, rounded);
    file(block);
    ret(ctx, block);
}
} // namespace fn_00202d80

// ===== 0x202F28 TouchLists_21BFD8 (was 00202f28_TouchLists_21BFD8.cpp) =====
// 0x202F28 TouchLists_21BFD8(mgr): walks (and does nothing with) the 65 chains at mgr+0x18 and the mgr+0x14 chains
// at (mgr+0x10), each linked by its first word; then 0x21BFD8(mgr+0x120) and 0x21BFA8(mgr+0x120).
#include "ps2x_decomp.h"
namespace fn_00202f28 {
PS2X_DECOMP(0x202F28, TouchLists_21BFD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const uint32_t n = g.ld32(o + 0x14u);
    setReg(ctx, 6, n);
    setReg(ctx, 5, o + 0x18u);
    for (uint32_t k = 0; k < 0x41; ++k)
        for (uint32_t p = g.ld32(o + 0x18u + k * 4u); p != 0; p = g.ld32(p))
            ;
    if (static_cast<int32_t>(n) > 0)
    {
        const uint32_t t = g.ld32(o + 0x10u);
        setReg(ctx, 5, n);
        for (uint32_t k = 0; static_cast<int32_t>(k) < static_cast<int32_t>(n); ++k)
            for (uint32_t p = g.ld32(t + k * 4u); p != 0; p = g.ld32(p))
                ;
    }
    setReg(ctx, 4, o + 0x120u);
    call(rdram, ctx, runtime, 0x21BFD8u);
    setReg(ctx, 4, o + 0x120u);
    call(rdram, ctx, runtime, 0x21BFA8u);
    retVoid(ctx);
}
} // namespace fn_00202f28

// ===== 0x202FE0 InitHeap_21BD90 (was 00202fe0_InitHeap_21BD90.cpp) =====
// 0x202FE0 InitHeap_21BD90(mgr, base, size): 0x21BD90(mgr+0x120); mgr {+0 base, +4 base + size, +8 size, +0x11C 0};
// a pool of 2048 12-byte free nodes from 0x21BE38(mgr+0x120, 0x6000) linked at mgr+0xC (each +8 = 0, +0 = next);
// a table of size / 8192 + 1 words (rounded toward 0) from 0x21BDA8(mgr+0x120, n * 4) at mgr+0x10 (count +0x14),
// cleared; the 65 buckets at mgr+0x18 cleared. Returns mgr.
#include "ps2x_decomp.h"
namespace fn_00202fe0 {
PS2X_DECOMP(0x202FE0, InitHeap_21BD90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mgr64 = reg64(ctx, 4);
    const uint32_t mgr = static_cast<uint32_t>(mgr64), base = arg(ctx, 1);
    const uint64_t size64 = reg64(ctx, 6);
    const uint32_t size = static_cast<uint32_t>(size64);
    const uint32_t sub = mgr + 0x120u;
    setReg(ctx, 4, sub);
    call(rdram, ctx, runtime, 0x21BD90u);
    g.st32(mgr, base);
    g.st32(mgr + 8u, size);
    g.st32(mgr + 0x11Cu, 0);
    g.st32(mgr + 4u, base + size);
    setReg(ctx, 4, sub);
    setReg(ctx, 5, 0x6000);
    call(rdram, ctx, runtime, 0x21BE38u);
    g.st32(mgr + 0xCu, 0);
    uint32_t node = reg(ctx, 2);
    for (int k = 0; k < 0x800; ++k, node += 0xCu)
    {
        g.st32(node + 8u, 0);
        g.st32(node, g.ld32(mgr + 0xCu));
        g.st32(mgr + 0xCu, node);
    }
    const uint32_t rounded = static_cast<int64_t>(size64) > -1 ? size : size + 0x1FFFu;
    const uint32_t n = static_cast<uint32_t>(static_cast<int32_t>(rounded) >> 13) + 1u;
    g.st32(mgr + 0x14u, n);
    setReg(ctx, 4, sub);
    setReg(ctx, 5, n << 2);
    call(rdram, ctx, runtime, 0x21BDA8u);
    g.st32(mgr + 0x10u, reg(ctx, 2));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(mgr + 0x14u)); ++i)
        g.st32(g.ld32(mgr + 0x10u) + (static_cast<uint32_t>(i) << 2), 0);
    for (int k = 0x40; k >= 0; --k)
        g.st32(mgr + 0x18u + static_cast<uint32_t>(k) * 4u, 0);
    setReg64(ctx, 2, mgr64);
    retVoid(ctx);
}
} // namespace fn_00202fe0

// ===== 0x203108 AllocZeroed_202D80 (was 00203108_AllocZeroed_202D80.cpp) =====
// 0x203108 AllocZeroed_202D80(a, n): p = 0x202D80(a, n); if p is non-null its n / 4 words (n / 4 rounded toward 0,
// n as the whole register for the sign) are set to 0. Returns p.
#include "ps2x_decomp.h"
namespace fn_00203108 {
PS2X_DECOMP(0x203108, AllocZeroed_202D80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t n = static_cast<int64_t>(reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x202D80u);
    const uint64_t p64 = reg64(ctx, 2);
    if (p64 == 0)
        return ret(ctx, 0);
    const uint32_t t = n > -1 ? static_cast<uint32_t>(n) : static_cast<uint32_t>(n) + 3u;
    uint32_t p = static_cast<uint32_t>(p64);
    for (int32_t k = static_cast<int32_t>(t) >> 2; k > 0; --k, p += 4u)
        g.st32(p, 0);
    setReg64(ctx, 2, p64);
    retVoid(ctx);
}
} // namespace fn_00203108

// ===== 0x203170 PoolFree (was 00203170_PoolFree.cpp) =====
// 0x203170 PoolFree(pool, addr): frees a block of the small-block pool. Blocks in [pool->+0, pool->+4) are found
// through hash buckets of 8 KB (array at pool->+0x10; entries: next +0, size +4, address +8). The entry is unlinked,
// the block goes onto the free list for its size (pool + 0x18 + size / 16 * 4) and the entry onto the spare list at
// pool->+0xC; the in-use byte count at 0x5C0284 goes down. pool->+0x11C counts calls. Returns 1, or 0 if not found.
#include "ps2x_decomp.h"
namespace fn_00203170 {
PS2X_DECOMP(0x203170, PoolFree, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), addr = arg(ctx, 1);
    const uint32_t lo = g.ld32(pool);
    if (addr < lo || !(addr < g.ld32(pool + 4)))
        return ret(ctx, 0);
    const int32_t off = static_cast<int32_t>(addr - lo);
    const uint32_t calls = g.ld32(pool + 0x11C) + 1;
    const uint32_t buckets = g.ld32(pool + 0x10);
    g.st32(pool + 0x11C, calls);
    const uint32_t bucket = buckets + static_cast<uint32_t>(off / 0x2000) * 4;
    uint32_t prev = 0;
    for (uint32_t e = g.ld32(bucket); e != 0; prev = e, e = g.ld32(e))
    {
        if (g.ld32(e + 8) != addr)
            continue;
        const int32_t size = static_cast<int32_t>(g.ld32(e + 4));
        const uint32_t freeList = pool + static_cast<uint32_t>(size / 16) * 4 + 0x18;
        if (prev != 0)
            g.st32(prev, g.ld32(g.ld32(prev)));
        else
            g.st32(bucket, g.ld32(g.ld32(bucket)));
        const uint32_t oldFree = g.ld32(freeList);
        const uint32_t block = g.ld32(e + 8);
        g.st32(block, oldFree);
        g.st32(freeList, block);
        g.st32(e, g.ld32(pool + 0xC));
        g.st32(pool + 0xC, e);
        const uint32_t sz = g.ld32(e + 4);
        g.st32(0x5C0284u, g.ld32(0x5C0284u) - sz);
        return ret(ctx, 1);
    }
    ret(ctx, 0);
}
} // namespace fn_00203170

// ===== 0x203278 PoolBlockSize (was 00203278_PoolBlockSize.cpp) =====
// 0x203278 PoolBlockSize(pool, addr): the size of the small-pool block at addr (see PoolFree: hash buckets of 8 KB,
// entries {next +0, size +4, address +8}), or 0 if addr is not a block of the pool.
#include "ps2x_decomp.h"
namespace fn_00203278 {
PS2X_DECOMP(0x203278, PoolBlockSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), addr = arg(ctx, 1);
    const uint32_t lo = g.ld32(pool);
    if (addr < lo || !(addr < g.ld32(pool + 4)))
        return ret(ctx, 0);
    const int32_t off = static_cast<int32_t>(addr - lo);
    for (uint32_t e = g.ld32(g.ld32(pool + 0x10) + static_cast<uint32_t>(off / 0x2000) * 4); e != 0; e = g.ld32(e))
        if (g.ld32(e + 8) == addr)
            return ret(ctx, g.ld32(e + 4));
    ret(ctx, 0);
}
} // namespace fn_00203278

// ===== 0x203300 AddNodes64x12 (was 00203300_AddNodes64x12.cpp) =====
// 0x203300 AddNodes64x12(obj): p = 0x21BE38(obj + 0x120, 0x300); if it is non-null its 64 nodes of 12 bytes are
// pushed on the free list at obj+0xC (node+8 = 0, node+0 = old head). Returns the last old head read (or p's 0).
#include "ps2x_decomp.h"
namespace fn_00203300 {
PS2X_DECOMP(0x203300, AddNodes64x12, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x21BE38u, {obj + 0x120u, 0x300u});
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    uint32_t n = reg(ctx, 2);
    uint32_t head = 0;
    for (int k = 0; k < 64; ++k, n += 12u)
    {
        g.st32(n + 8u, 0);
        head = g.ld32(obj + 0xCu);
        g.st32(n, head);
        g.st32(obj + 0xCu, n);
    }
    ret(ctx, head);
}
} // namespace fn_00203300

// ===== 0x203360 FlushBuckets_21BED0 (was 00203360_FlushBuckets_21BED0.cpp) =====
// 0x203360 FlushBuckets_21BED0(mgr): only when mgr+0x11C reaches 100 (then reset to 0): 0x21BFD8(mgr+0x120), then
// every node of the 65 buckets at mgr+0x18 (last bucket first, each emptied, nodes linked by their first word) goes
// to 0x21BED0(mgr+0x120, node, bucket * 16), then 0x21BFD8(mgr+0x120) again.
#include "ps2x_decomp.h"
namespace fn_00203360 {
PS2X_DECOMP(0x203360, FlushBuckets_21BED0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kBuckets = 0x18, kCounter = 0x11C, kSub = 0x120;
    const uint32_t mgr = arg(ctx, 0);
    if (static_cast<int32_t>(g.ld32(mgr + kCounter)) < 100)
        return ret(ctx, 1);
    const uint32_t sub = mgr + kSub;
    g.st32(mgr + kCounter, 0);
    setReg(ctx, 4, sub);
    call(rdram, ctx, runtime, 0x21BFD8u);
    for (int32_t b = 0x40; b >= 0; --b)
    {
        const uint32_t slot = mgr + kBuckets + static_cast<uint32_t>(b) * 4u;
        uint32_t node = g.ld32(slot);
        g.st32(slot, 0);
        while (node != 0)
        {
            const uint32_t next = g.ld32(node);
            setReg(ctx, 4, sub);
            setReg(ctx, 5, node);
            setReg(ctx, 6, static_cast<uint32_t>(b) << 4);
            call(rdram, ctx, runtime, 0x21BED0u);
            node = next;
            setReg(ctx, 5, node);
        }
        setReg(ctx, 6, static_cast<uint32_t>(b - 1));
    }
    setReg(ctx, 4, sub);
    call(rdram, ctx, runtime, 0x21BFD8u);
    retVoid(ctx);
}
} // namespace fn_00203360

// ===== 0x203420 CallHook7310D0_40000 (was 00203420_CallHook7310D0_40000.cpp) =====
// 0x203420 CallHook7310D0_40000(a): calls the function pointer at 0x7310D0 with (a, 0x40000).
#include "ps2x_decomp.h"
namespace fn_00203420 {
PS2X_DECOMP(0x203420, CallHook7310D0_40000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310D0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 5, 0x40000u);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_00203420

// ===== 0x203448 CallHook7310D4_203448 (was 00203448_CallHook7310D4_203448.cpp) =====
// 0x203448 CallHook7310D4_203448(...): calls the function pointer at 0x7310D4, arguments passed on.
#include "ps2x_decomp.h"
namespace fn_00203448 {
PS2X_DECOMP(0x203448, CallHook7310D4_203448, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_00203448

// ===== 0x203470 Nothing_203470 (was 00203470_Nothing_203470.cpp) =====
// 0x203470 Nothing_203470(): does nothing.
#include "ps2x_decomp.h"
namespace fn_00203470 {
PS2X_DECOMP(0x203470, Nothing_203470, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00203470

// ===== 0x203478 ReturnArg0_203478 (was 00203478_ReturnArg0_203478.cpp) =====
// 0x203478 ReturnArg0_203478(): returns its argument 0 unchanged.
#include "ps2x_decomp.h"
namespace fn_00203478 {
PS2X_DECOMP(0x203478, ReturnArg0_203478, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
} // namespace fn_00203478

// ===== 0x203480 ReturnTrue (was 00203480_ReturnTrue.cpp) =====
// 0x203480 ReturnTrue(): returns 1 (a stub kept by the compiler; 6 call sites).
#include "ps2x_decomp.h"
namespace fn_00203480 {
PS2X_DECOMP(0x203480, ReturnTrue, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00203480

// ===== 0x203488 ClipPolygonToPlane_203488 (was 00203488_ClipPolygonToPlane_203488.cpp) =====
// 0x203488 ClipPolygonToPlane(poly, plane): keeps the part of a polygon (up to 16 points of 12 bytes, count +0xC0)
// in front of a plane (normal, distance +0xC). Returns 1 when no point is behind (unchanged) and 0 with the count
// cleared when none is in front; otherwise walks the edges of a copy on the stack, keeping points in front and
// adding the crossing point of each edge that goes through the plane (lerp by d0 / (d0 - d1)), and returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00203488 {
PS2X_DECOMP(0x203488, ClipPolygonToPlane, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), plane = arg(ctx, 1);
    const Frame frame(ctx, 0x110);
    std::memcpy(mem(rdram, frame.at(0x100)), &ctx->r[16], 16);
    const uint32_t dist = frame.at(0), copies = frame.at(0x40);

    // PS2RECOMP-QUIRK: float math (mul.s / add.s / sub.s / div.s) and compares (c.lt.s) follow host IEEE rules here;
    // the EE FPU chops and has no NaN / infinity / denormals
    uint32_t front = 0, behind = 0;
    const int32_t count = static_cast<int32_t>(g.ld32(poly + 0xC0u));
    if (count > 0)
    {
        const float nd = g.ldf(plane + 0xCu), nx = g.ldf(plane), ny = g.ldf(plane + 4u), nz = g.ldf(plane + 8u);
        for (int32_t i = 0; i < count; ++i)
        {
            const uint32_t v = poly + static_cast<uint32_t>(i) * 12u;
            const float d = add_s(add_s(add_s(mul_s(nx, g.ldf(v)), mul_s(ny, g.ldf(v + 4u))), mul_s(nz, g.ldf(v + 8u))), nd);
            ctx->f[0] = d;
            g.stf(dist + static_cast<uint32_t>(i) * 4u, d);
            if (lt_s(0.0f, d))
                ++front;
            else
                ++behind;
        }
    }
    if (behind == 0)
    {
        ret(ctx, 1u);
        return;
    }
    if (front == 0)
    {
        g.st32(poly + 0xC0u, 0u);
        ret(ctx, 0u);
        return;
    }

    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t from = poly + static_cast<uint32_t>(i) * 12u, to = copies + static_cast<uint32_t>(i) * 12u;
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    }
    ctx->f[0] = g.ldf(dist);
    bool inFront = lt_s(0.0f, ctx->f[0]);
    uint32_t out = poly;
    const int32_t points = static_cast<int32_t>(g.ld32(poly + 0xC0u));
    g.st32(poly + 0xC0u, 0u);
    const auto setLo = [ctx](uint32_t v) {
        ctx->lo = sext(v);
        ctx->hi = 0;
    };
    for (int32_t i = 0; i < points; ++i)
    {
        const int32_t next = i + 1 != points ? i + 1 : 0;
        const float dNext = g.ldf(dist + static_cast<uint32_t>(next) * 4u);
        ctx->f[0] = dNext;
        const bool nextFront = lt_s(0.0f, dNext);
        setLo(static_cast<uint32_t>(i) * 12u);
        if (inFront)
        {
            const uint32_t from = copies + static_cast<uint32_t>(i) * 12u;
            const uint64_t xy = g.ldu64(from);
            const uint32_t z = g.ld32(from + 8u);
            g.stu64(out, xy);
            g.st32(out + 8u, z);
            out += 12u;
            g.st32(poly + 0xC0u, g.ld32(poly + 0xC0u) + 1u);
        }
        setLo(static_cast<uint32_t>(next) * 12u);
        if (inFront != nextFront)
        {
            const uint32_t nv = copies + static_cast<uint32_t>(next) * 12u, cv = copies + static_cast<uint32_t>(i) * 12u;
            setLo(static_cast<uint32_t>(i) * 12u);
            const float d0 = g.ldf(dist + static_cast<uint32_t>(i) * 4u);
            const float t = div_s(d0, sub_s(d0, dNext));
            const float z = add_s(g.ldf(cv + 8u), mul_s(sub_s(g.ldf(nv + 8u), g.ldf(cv + 8u)), t));
            const float x = add_s(g.ldf(cv), mul_s(sub_s(g.ldf(nv), g.ldf(cv)), t));
            const float dy = mul_s(sub_s(g.ldf(nv + 4u), g.ldf(cv + 4u)), t);
            const float y = add_s(g.ldf(cv + 4u), dy);
            g.stf(out + 8u, z);
            g.stf(out, x);
            g.stf(out + 4u, y);
            ctx->f[0] = dy;
            out += 12u;
            g.st32(poly + 0xC0u, g.ld32(poly + 0xC0u) + 1u);
        }
        inFront = nextFront;
    }
    ret(ctx, 1u);
}
} // namespace fn_00203488

// ===== 0x2036C0 CopyRecords12 (was 002036c0_CopyRecords12.cpp) =====
// 0x2036C0 CopyRecords12(obj, out): copies the obj+0xC0 (count, read again after each one) 12-byte records from obj
// to out; returns the count.
#include "ps2x_decomp.h"
namespace fn_002036c0 {
PS2X_DECOMP(0x2036C0, CopyRecords12, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t out = arg(ctx, 1);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xC0u)); ++i, out += 12u)
    {
        const uint32_t src = obj + static_cast<uint32_t>(i) * 12u;
        uint8_t first8[8];
        for (uint32_t k = 0; k < 8; ++k)
            first8[k] = g.ld8(src + k);
        const uint32_t last = g.ld32(src + 8u);
        for (uint32_t k = 0; k < 8; ++k)
            g.st8(out + k, first8[k]);
        g.st32(out + 8u, last);
    }
    ret(ctx, g.ld32(obj + 0xC0u));
}
} // namespace fn_002036c0

// ===== 0x203710 StrHashShiftXor (was 00203710_StrHashShiftXor.cpp) =====
// 0x203710 StrHashShiftXor(s): 0 for a null s (whole register tested); else h = 0, and for each char (signed)
// h = (h << 1) ^ c.
#include "ps2x_decomp.h"
namespace fn_00203710 {
PS2X_DECOMP(0x203710, StrHashShiftXor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    uint32_t h = 0;
    for (uint32_t p = arg(ctx, 0);; ++p)
    {
        const int8_t c = static_cast<int8_t>(g.ld8(p));
        if (c == 0)
            break;
        h = (h << 1) ^ static_cast<uint32_t>(static_cast<int32_t>(c));
    }
    ret(ctx, h);
}
} // namespace fn_00203710

// ===== 0x203758 DestroyHolder_203758 (was 00203758_DestroyHolder_203758.cpp) =====
// 0x203758 DestroyHolder(holder): a holder's destructor. From the tail of its record list (+0xC: count, head, tail;
// records {object, next, prev}), each record's object is looked up from the head, that record unlinked and freed,
// and the object (if any) destroyed through its vtable (slot +8 / +0xC, deleting). Then the holder's own link is
// taken out of the static holder list (0x702CE0, set up on first use with atexit 0x2047D0, flag 0x702CF0) and
// freed. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_00203758 {
PS2X_DECOMP(0x203758, DestroyHolder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t holder = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const int saves[8][2] = {{21, 0x40}, {20, 0x50}, {22, 0x30}, {23, 0x20}, {16, 0x90}, {18, 0x70}, {19, 0x60}, {17, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    // takes a link {value, next, prev} out of a list {count, head, tail}
    const auto unlink = [&](uint32_t list, uint32_t a) {
        const uint32_t prev = g.ld32(a + 8u), next = g.ld32(a + 4u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(a + 4u), prev2 = g.ld32(a + 8u);
        if (next2 == 0)
            g.st32(list + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
    };

    const uint32_t records = holder + 0xCu, objAt = frame.at(0);
    for (uint32_t r = g.ld32(records + 8u); r != 0;)
    {
        g.st32(objAt, g.ld32(r));
        r = g.ld32(r + 8u); // prev
        uint32_t link = g.ld32(records + 4u);
        while (link != 0 && g.ld32(link) != g.ld32(objAt))
            link = g.ld32(link + 4u);
        setReg(ctx, 6, g.ld32(objAt));
        if (link != 0)
        {
            unlink(records, link);
            call(rdram, ctx, runtime, 0x2022E0u, {link}); // OperatorDelete
            g.st32(records, g.ld32(records) - 1u);
        }
        const uint32_t obj = g.ld32(objAt);
        setReg(ctx, 5, 3u);
        setReg(ctx, 6, obj);
        if (obj != 0)
        {
            const uint32_t vt = g.ld32(obj);
            const uint32_t adj = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
            call(rdram, ctx, runtime, g.ld32(vt + 0xCu), {adj, 3u, obj}); // virtual deleting destructor
        }
    }

    g.st32(frame.at(4), holder);
    const uint32_t list = 0x702CE0u;
    uint32_t v0 = g.ld32(0x702CF0u);
    if (v0 == 0)
    {
        g.st32(0x702CF0u, 1u);
        g.st32(list + 8u, 0u);
        g.st32(list + 0xCu, 0x696A30u); // the list's vtable
        g.st32(list, 0u);
        g.st32(list + 4u, 0u);
        setReg(ctx, 5, list);
        v0 = call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u}); // atexit
    }
    // the first link (from the head) holding the holder; v0 keeps the last value compared
    uint32_t a = g.ld32(list + 4u);
    if (a == 0)
        return ret(ctx, v0);
    for (;;)
    {
        v0 = g.ld32(a);
        if (v0 == g.ld32(frame.at(4)))
            break;
        a = g.ld32(a + 4u);
        if (a == 0)
            return ret(ctx, v0);
    }
    unlink(list, a);
    call(rdram, ctx, runtime, 0x2022E0u, {a});
    const uint32_t count = g.ld32(list) - 1u;
    g.st32(list, count);
    ret(ctx, count);
}
} // namespace fn_00203758

// ===== 0x203948 RemoveChildByKey (was 00203948_RemoveChildByKey.cpp) =====
// 0x203948 RemoveChildByKey(obj, key): walks obj's child list (obj+0xC {count, head, tail}, links {item, next,
// prev}): the first item whose virtual key method (vtable +0x1C, this adjusted by the short at +0x18) returns key
// (all 64 bits compared) has its link taken out and freed (0x2022E0, the count going down) and is returned; 0 when
// none matches.
#include "ps2x_decomp.h"
namespace fn_00203948 {
PS2X_DECOMP(0x203948, RemoveChildByKey, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5);
    const uint32_t list = obj + 0xCu;
    for (uint32_t link = g.ld32(obj + 0x10u); link != 0; link = g.ld32(link + 0x4u))
    {
        const uint32_t item = g.ld32(link);
        const uint32_t vtable = g.ld32(item);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x1Cu),
             {item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x18u))), item});
        if (reg64(ctx, 2) != key)
            continue;
        const uint32_t wanted = g.ld32(link);
        uint32_t other = g.ld32(list + 0x4u);
        while (other != 0 && g.ld32(other) != wanted)
            other = g.ld32(other + 0x4u);
        if (other != 0)
        {
            const uint32_t prev = g.ld32(other + 0x8u), next = g.ld32(other + 0x4u);
            g.st32(prev != 0 ? prev + 0x4u : list + 0x4u, next);
            const uint32_t next2 = g.ld32(other + 0x4u), prev2 = g.ld32(other + 0x8u);
            g.st32(next2 != 0 ? next2 + 0x8u : list + 0x8u, prev2);
            setReg(ctx, 4, other);
            call(rdram, ctx, runtime, 0x2022E0u, {});
            g.st32(list, g.ld32(list) - 1u);
        }
        ret(ctx, g.ld32(link));
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_00203948
