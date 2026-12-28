// Hand-written game functions 0x1A9DA0 to 0x1AC388 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1A9DA0 FreeAllNodes10
//   0x1A9E00 PushFrontList
//   0x1A9E38 ListUnlink_1A54A0
//   0x1A9ED0 Get14_1A9ED0
//   0x1A9ED8 FindNth_1A9ED8
//   0x1A9F10 GetSingleton_1A9F10
//   0x1A9F68 Init69B5D0
//   0x1A9FA8 Destroy_1A9FA8
//   0x1AA000 Release_1AA000
//   0x1AA030 Init1A9600At_D0
//   0x1AA058 Call1A96D8At_D0
//   0x1AA078 PopAll_1AA078
//   0x1AA128 AppendLimited50
//   0x1AA160 Remove_1AA160
//   0x1AA240 AddItem_1A96F8
//   0x1AA2B8 StepAll_1AA2B8
//   0x1AA358 DestroyGlobal6F8420_1AA358
//   0x1AA380 ClearFieldC8_RetObj
//   0x1AA390 AddTrack_1AA390
//   0x1AA4A0 GetSingleton_1AA4A0
//   0x1AA4F8 Construct_1AA4F8
//   0x1AA5B0 Destroy_1AA5B0
//   0x1AA650 Call1AA670
//   0x1AA670 Call1A53B8
//   0x1AA690 Detach_1AA690
//   0x1AA770 Find_1AA770
//   0x1AA7B8 DestroyGlobal6F8518_1AA7B8
//   0x1AA7E0 ClearFieldC8_RetObj_1AA7E0
//   0x1AA7F0 SetPathPlane_1AA7F0
//   0x1AA9E8 DeletingDtor_69B588_1AA9E8
//   0x1AAA18 Nothing_1AAA18
//   0x1AAA20 Nothing_1AAA20
//   0x1AAA28 Return190_1AAA28
//   0x1AAA38 CallFreeAllNodes_1AAA38
//   0x1AAA70 SetPlaneAt_1AAA70
//   0x1AAB18 StartPath_1AAB18
//   0x1AACE8 UpdatePath_1AACE8
//   0x1AAEA0 Nothing_1AAEA0
//   0x1AAEA8 Init69B648
//   0x1AAF10 Construct_1AAF10
//   0x1AAF70 Call1AAFD0
//   0x1AAF90 Clear20Then1AAFD0
//   0x1AAFD0 Flush_1AAFD0
//   0x1AB098 FindIndex_1AB098
//   0x1AB178 AddLinkPair_1AB178
//   0x1AB288 SteerToTarget_1AB288
//   0x1AB5B8 Nothing_1AB5B8
//   0x1AB5C0 Nothing_1AB5C0
//   0x1AB5C8 SetFloat20_1AB5C8
//   0x1AB5D0 PushRecord12
//   0x1AB688 SumVec3s_1AB688
//   0x1AB718 Init69B690
//   0x1AB768 Destroy_1AB768
//   0x1AB798 SetTarget_1AB798
//   0x1AB7C0 DeletingDtor_69B6D8_1AB7C0
//   0x1AB7F0 CallVirtual28_1AB7F0
//   0x1AB820 Delay_ClearField80
//   0x1AB858 Set4_1AB858
//   0x1AB860 Set8_1AB860
//   0x1AB868 Init69B710
//   0x1AB8B0 DeletingDtor_69B6D8
//   0x1AB8E0 Return0_1AB8E0
//   0x1AB8E8 Clear3_1AB8E8
//   0x1AB908 ClearField40_RetObj
//   0x1AB918 FollowPath_1AB918
//   0x1ABCA8 NearestOnPath_1ABCA8
//   0x1ABFC8 Index16_1ABFC8
//   0x1ABFE0 GetFloat107C_1ABFE0
//   0x1ABFE8 Init69B760
//   0x1AC038 Dtor_69B760
//   0x1AC060 ResetPath_1AC060
//   0x1AC118 NearestOnPath_1AC118
//   0x1AC150 RefillPoints_1AC150
//   0x1AC208 NearestOnPath_1AC208
//   0x1AC388 SteerAround_1AC388

// ===== 0x1A9DA0 FreeAllNodes10 (was 001a9da0_FreeAllNodes10.cpp) =====
// 0x1A9DA0 FreeAllNodes10(obj): every node of the list at obj+0x10 (next at +8, read before freeing) is given back
// with 0x1A54A0(pool = word at obj+8, node); then obj+0xC, +0x14, +0x10 = 0.
#include "ps2x_decomp.h"
namespace fn_001a9da0 {
PS2X_DECOMP(0x1A9DA0, FreeAllNodes10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t n = g.ld32(obj + 0x10u);
    while (n != 0)
    {
        const uint32_t pool = g.ld32(obj + 8u);
        const uint32_t next = g.ld32(n + 8u);
        call(rdram, ctx, runtime, 0x1A54A0u, {pool, n});
        n = next;
    }
    g.st32(obj + 0xCu, 0);
    g.st32(obj + 0x14u, 0);
    g.st32(obj + 0x10u, 0);
    retVoid(ctx);
}
} // namespace fn_001a9da0

// ===== 0x1A9E00 PushFrontList (was 001a9e00_PushFrontList.cpp) =====
// 0x1A9E00 PushFrontList(list, node): puts node first in the list (head +0xC, tail +0x10, count +0x14; node links +4
// next, +8 previous); returns the new count.
#include "ps2x_decomp.h"
namespace fn_001a9e00 {
PS2X_DECOMP(0x1A9E00, PushFrontList, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t head = g.ld32(list + 0xC);
    if (head != 0)
    {
        g.st32(head + 8, node);
        g.st32(node + 4, g.ld32(list + 0xC));
    }
    if (g.ld32(list + 0x10) == 0)
        g.st32(list + 0x10, node);
    const uint32_t n = g.ld32(list + 0x14) + 1;
    g.st32(list + 0xC, node);
    g.st32(list + 0x14, n);
    ret(ctx, n);
}
} // namespace fn_001a9e00

// ===== 0x1A9E38 ListUnlink_1A54A0 (was 001a9e38_ListUnlink_1A54A0.cpp) =====
// 0x1A9E38 ListUnlink_1A54A0(list, node): unlinks node from the list {+8 owner, +0xC head, +0x10 tail, +0x14 count;
// node +4 prev, +8 next}: count -= 1, and at 0 head = tail = 0 and nothing else; otherwise prev / next are joined
// (head moves to prev when node is the head, tail to next when it is the tail) and 0x1A54A0(list+8 owner, node,
// list) gets the node. Nodes are compared with the whole register as the game does.
#include "ps2x_decomp.h"
namespace fn_001a9e38 {
PS2X_DECOMP(0x1A9E38, ListUnlink_1A54A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kOwner = 0x8, kHead = 0xC, kTail = 0x10, kCount = 0x14, kPrev = 0x4, kNext = 0x8;
    const uint64_t list64 = reg64(ctx, 4), node = reg64(ctx, 5);
    const uint32_t list = static_cast<uint32_t>(list64), n = static_cast<uint32_t>(node);
    const uint32_t count = g.ld32(list + kCount) - 1u;
    g.st32(list + kCount, count);
    if (count == 0)
    {
        g.st32(list + kHead, 0);
        g.st32(list + kTail, 0);
        return ret(ctx, 0);
    }
    if (node != sext(g.ld32(list + kTail)))
        g.st32(g.ld32(n + kPrev) + kNext, g.ld32(n + kNext));
    if (node == sext(g.ld32(list + kHead)))
        g.st32(list + kHead, g.ld32(n + kPrev));
    else
    {
        g.st32(g.ld32(n + kNext) + kPrev, g.ld32(n + kPrev));
        if (node == sext(g.ld32(list + kHead)))
            g.st32(list + kHead, g.ld32(n + kPrev));
    }
    if (node == sext(g.ld32(list + kTail)))
        g.st32(list + kTail, g.ld32(n + kNext));
    setReg64(ctx, 6, list64);
    setReg(ctx, 4, g.ld32(list + kOwner));
    call(rdram, ctx, runtime, 0x1A54A0u);
    retVoid(ctx);
}
} // namespace fn_001a9e38

// ===== 0x1A9ED0 Get14_1A9ED0 (was 001a9ed0_Get14_1A9ED0.cpp) =====
// 0x1A9ED0 Get14_1A9ED0(obj): returns the word at obj +0x14.
#include "ps2x_decomp.h"
namespace fn_001a9ed0 {
PS2X_DECOMP(0x1A9ED0, Get14_1A9ED0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x14u));
}
} // namespace fn_001a9ed0

// ===== 0x1A9ED8 FindNth_1A9ED8 (was 001a9ed8_FindNth_1A9ED8.cpp) =====
// 0x1A9ED8 FindNth_1A9ED8(list, n): walks the nodes from list +0xC (next at +4) looking for the n-th. The game's
// loop is odd and copied as it is: the counter starts at (head == 0) and only goes up once the walk has reached
// the end (a null node, whose "next" is then read from address 4). Returns the node it stops on, or 0 once the
// counter passes n.
#include "ps2x_decomp.h"
namespace fn_001a9ed8 {
PS2X_DECOMP(0x1A9ED8, FindNth_1A9ED8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 1);
    uint32_t node = g.ld32(arg(ctx, 0) + 0xCu);
    uint32_t count = node == 0u ? 1u : 0u;
    for (;;)
    {
        if (count == n)
        {
            setReg(ctx, 4, node);
            setReg(ctx, 3, count);
            return ret(ctx, node);
        }
        node = g.ld32(node + 4u);
        if (node != 0u)
            continue;
        const bool past = n < count;
        ++count;
        if (past)
        {
            setReg(ctx, 4, node);
            setReg(ctx, 3, count);
            return ret(ctx, 0u);
        }
    }
}
} // namespace fn_001a9ed8

// ===== 0x1A9F10 GetSingleton_1A9F10 (was 001a9f10_GetSingleton_1A9F10.cpp) =====
// 0x1A9F10 GetSingleton_1A9F10(): the object at 0x6F8420, built by 0x1A9F68 on first use (flag at 0x6F8510), with
// its destructor 0x1AA358 registered by 0x314EB8.
#include "ps2x_decomp.h"
namespace fn_001a9f10 {
PS2X_DECOMP(0x1A9F10, GetSingleton_1A9F10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6F8510u) == 0)
    {
        call(rdram, ctx, runtime, 0x1A9F68u, {0x6F8420u});
        g.st32(0x6F8510u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1AA358u});
    }
    ret(ctx, 0x6F8420u);
}
} // namespace fn_001a9f10

// ===== 0x1A9F68 Init69B5D0 (was 001a9f68_Init69B5D0.cpp) =====
// 0x1A9F68 Init69B5D0(obj): obj+0xEC = 0x69B5D0, 0x1AA380(obj), 0x1A95C8(obj + 0xD0); returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001a9f68 {
PS2X_DECOMP(0x1A9F68, Init69B5D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(arg(ctx, 0) + 0xECu, 0x69B5D0u);
    call(rdram, ctx, runtime, 0x1AA380u);
    call(rdram, ctx, runtime, 0x1A95C8u, {static_cast<uint32_t>(obj) + 0xD0u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001a9f68

// ===== 0x1A9FA8 Destroy_1A9FA8 (was 001a9fa8_Destroy_1A9FA8.cpp) =====
// 0x1A9FA8 Destroy_1A9FA8(obj, flags): sets the vtable at obj+0xEC to 0x69B5D0, 0x1A95D8(obj + 0xD0, 2), and frees
// obj (0x2022E0) when flags bit 0 is set.
#include "ps2x_decomp.h"
namespace fn_001a9fa8 {
PS2X_DECOMP(0x1A9FA8, Destroy_1A9FA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0xECu, 0x69B5D0u);
    call(rdram, ctx, runtime, 0x1A95D8u, {obj + 0xD0u, 2});
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a9fa8

// ===== 0x1AA000 Release_1AA000 (was 001aa000_Release_1AA000.cpp) =====
// 0x1AA000 Release_1AA000(obj): 0x1AA078(obj), then 0x1A96A0(obj + 0xD0).
#include "ps2x_decomp.h"
namespace fn_001aa000 {
PS2X_DECOMP(0x1AA000, Release_1AA000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AA078u, {obj});
    call(rdram, ctx, runtime, 0x1A96A0u, {obj + 0xD0u});
    retVoid(ctx);
}
} // namespace fn_001aa000

// ===== 0x1AA030 Init1A9600At_D0 (was 001aa030_Init1A9600At_D0.cpp) =====
// 0x1AA030 Init1A9600At_D0(obj): 0x1A9600(obj + 0xD0, 0x20, 0x40, 0x40).
#include "ps2x_decomp.h"
namespace fn_001aa030 {
PS2X_DECOMP(0x1AA030, Init1A9600At_D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1A9600u, {arg(ctx, 0) + 0xD0u, 0x20u, 0x40u, 0x40u});
    retVoid(ctx);
}
} // namespace fn_001aa030

// ===== 0x1AA058 Call1A96D8At_D0 (was 001aa058_Call1A96D8At_D0.cpp) =====
// 0x1AA058 Call1A96D8At_D0(obj, ...): 0x1A96D8(obj + 0xD0, ...).
#include "ps2x_decomp.h"
namespace fn_001aa058 {
PS2X_DECOMP(0x1AA058, Call1A96D8At_D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1A96D8u, {arg(ctx, 0) + 0xD0u});
    retVoid(ctx);
}
} // namespace fn_001aa058

// ===== 0x1AA078 PopAll_1AA078 (was 001aa078_PopAll_1AA078.cpp) =====
// 0x1AA078 PopAll_1AA078(stack): while the count at +0xC8 is not 0, the top entry (entries at +0, top = count - 1)
// gets its method 0x1C (vtable at +0x50) with itself, the word at the count is cleared (when below 50) and the count
// drops; then any words up to a non-zero count are cleared and the count is 0.
#include "ps2x_decomp.h"
namespace fn_001aa078 {
PS2X_DECOMP(0x1AA078, PopAll_1AA078, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t st = arg(ctx, 0);
    if (g.ld32(st + 0xC8u) != 0)
    {
        uint32_t n;
        do
        {
            const uint32_t e = g.ld32(st + (g.ld32(st + 0xC8u) << 2) - 4u);
            const uint32_t vt = g.ld32(e + 0x50u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
                 {e + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u)))), e});
            const uint32_t top = g.ld32(st + 0xC8u);
            if (top < 50u)
                g.st32(st + (top << 2), 0);
            n = g.ld32(st + 0xC8u) - 1u;
            g.st32(st + 0xC8u, n);
        } while (n != 0);
        for (uint32_t i = 0; i < g.ld32(st + 0xC8u); ++i)
            g.st32(st + i * 4u, 0);
    }
    setReg(ctx, 4, 0);
    g.st32(st + 0xC8u, 0);
    ret(ctx, 0);
}
} // namespace fn_001aa078

// ===== 0x1AA128 AppendLimited50 (was 001aa128_AppendLimited50.cpp) =====
// 0x1AA128 AppendLimited50(obj, value): adds value to the array at obj+0 (count at +0xC8) while it has fewer than 50;
// returns 1, or 0 when full.
#include "ps2x_decomp.h"
namespace fn_001aa128 {
PS2X_DECOMP(0x1AA128, AppendLimited50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0xC8);
    if (n >= 50)
        return ret(ctx, 0);
    g.st32(obj + (n << 2), arg(ctx, 1));
    g.st32(obj + 0xC8, n + 1);
    ret(ctx, 1);
}
} // namespace fn_001aa128

// ===== 0x1AA160 Remove_1AA160 (was 001aa160_Remove_1AA160.cpp) =====
// 0x1AA160 Remove_1AA160(obj, item): the first slot holding item among the n at obj (n at +0xC8): 0x1A97D8(obj+0xD0,
// item) and item's method 0x1C (vtable at +0x50) run, the later slots move down one, the last is cleared and n drops.
#include "ps2x_decomp.h"
namespace fn_001aa160 {
PS2X_DECOMP(0x1AA160, Remove_1AA160, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t item64 = reg64(ctx, 5);
    const uint32_t n = g.ld32(obj + 0xC8u);
    setReg(ctx, 2, n);
    if (n == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t at = obj;
    setReg(ctx, 2, obj + (n << 2));
    if (at == obj + (n << 2))
    {
        retVoid(ctx);
        return;
    }
    for (;;)
    {
        if (sext(g.ld32(at)) == item64)
        {
            call(rdram, ctx, runtime, 0x1A97D8u, {obj + 0xD0u, item});
            const uint32_t vt = g.ld32(item + 0x50u);
            const uint32_t fn = g.ld32(vt + 0x1Cu);
            setReg(ctx, 2, vt);
            setReg(ctx, 3, fn);
            call(rdram, ctx, runtime, fn,
                 {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))))});
            const uint32_t end = obj + (g.ld32(obj + 0xC8u) << 2);
            uint32_t p = at + 4u;
            while (p != end)
            {
                g.st32(p - 4u, g.ld32(p));
                p += 4u;
            }
            g.st32(p - 4u, 0);
            setReg(ctx, 3, p);
            setReg(ctx, 4, end);
            setReg(ctx, 2, g.ld32(obj + 0xC8u) - 1u);
            g.st32(obj + 0xC8u, g.ld32(obj + 0xC8u) - 1u);
            retVoid(ctx);
            return;
        }
        at += 4u;
        const uint32_t end = obj + (g.ld32(obj + 0xC8u) << 2);
        setReg(ctx, 2, end);
        if (at == end)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_001aa160

// ===== 0x1AA240 AddItem_1A96F8 (was 001aa240_AddItem_1A96F8.cpp) =====
// 0x1AA240 AddItem_1A96F8(obj, a, b, key): p = 0x1A96F8(obj + 0xD0, key, b, key); if p: p+8 = 0, p+0 = a, p+4 = b,
// float p+0xC = float p+8 (the 0 just stored), p+0x1C = -1, p+0x10, +0x14, +0x18 = 0. Returns p.
#include "ps2x_decomp.h"
namespace fn_001aa240 {
PS2X_DECOMP(0x1AA240, AddItem_1A96F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    setReg64(ctx, 5, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x1A96F8u, {arg(ctx, 0) + 0xD0u});
    const uint64_t p64 = reg64(ctx, 2);
    if (p64 == 0)
        return retVoid(ctx);
    const uint32_t p = static_cast<uint32_t>(p64);
    g.st32(p + 8u, 0);
    g.st32(p, a);
    const float z = g.ldf(p + 8u);
    ctx->f[0] = z;
    g.st32(p + 4u, b);
    g.stf(p + 0xCu, z);
    g.st32(p + 0x1Cu, 0xFFFFFFFFu);
    g.st32(p + 0x14u, 0);
    g.st32(p + 0x10u, 0);
    g.st32(p + 0x18u, 0);
    setReg64(ctx, 2, p64);
    retVoid(ctx);
}
} // namespace fn_001aa240

// ===== 0x1AA2B8 StepAll_1AA2B8 (was 001aa2b8_StepAll_1AA2B8.cpp) =====
// 0x1AA2B8 StepAll_1AA2B8(obj): the n items at obj (n at +0xC8) each get method 0x2C (vtable at +0x50) with the step
// 100 / n (at least 1), when the item is set and its +0x28 is set.
#include "ps2x_decomp.h"
namespace fn_001aa2b8 {
PS2X_DECOMP(0x1AA2B8, StepAll_1AA2B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0xC8u);
    setReg(ctx, 2, 0x64);
    if (n == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t step = 100u / n != 0 ? 100u / n : 1u;
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t item = g.ld32(obj + i * 4u);
        setReg(ctx, 6, item);
        if (item == 0)
            continue;
        setReg(ctx, 2, g.ld32(item + 0x28u));
        setReg(ctx, 5, step);
        if (g.ld32(item + 0x28u) == 0)
            continue;
        const uint32_t vt = g.ld32(item + 0x50u);
        const uint32_t fn = g.ld32(vt + 0x2Cu);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn,
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x28u)))), step});
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_001aa2b8

// ===== 0x1AA358 DestroyGlobal6F8420_1AA358 (was 001aa358_DestroyGlobal6F8420_1AA358.cpp) =====
// 0x1AA358 DestroyGlobal6F8420_1AA358(): Destroy_1A9FA8(the global object at 0x6F8420, 2). Reached only through the destructor table.
#include "ps2x_decomp.h"
namespace fn_001aa358 {
PS2X_DECOMP(0x1AA358, DestroyGlobal6F8420_1AA358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A9FA8u, {0x6F8420u, 2u});
    retVoid(ctx);
}
} // namespace fn_001aa358

// ===== 0x1AA380 ClearFieldC8_RetObj (was 001aa380_ClearFieldC8_RetObj.cpp) =====
// 0x1AA380 ClearFieldC8_RetObj(obj): obj+0xC8 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001aa380 {
PS2X_DECOMP(0x1AA380, ClearFieldC8_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC8, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001aa380

// ===== 0x1AA390 AddTrack_1AA390 (was 001aa390_AddTrack_1AA390.cpp) =====
// 0x1AA390 AddTrack_1AA390(obj, kind): kind 0 makes a 0x20-byte track (vtable 0x69B380, owner obj at +8), kind 2 a
// 0xE0-byte one (vtable 0x69B600, kind at +0, +0x40 and +0x90 with the words after them cleared) (0x2023C0(size,
// 2)); it gets method 0x14 (vtable at +0x18) and is appended to obj's list at +0x1C (count at +0xE4). Returns it, or 0
// for other kinds.
#include "ps2x_decomp.h"
namespace fn_001aa390 {
PS2X_DECOMP(0x1AA390, AddTrack_1AA390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), kind = arg(ctx, 1);
    const uint64_t kind64 = reg64(ctx, 5);
    uint32_t t = 0;
    if (kind64 == 0)
    {
        t = call(rdram, ctx, runtime, 0x2023C0u, {0x20u, 2});
        setReg(ctx, 3, 0x69B380u);
        g.st32(t, 0);
        g.st32(t + 0x18u, 0x69B380u);
        g.st32(t + 8u, obj);
        g.st32(t + 0x10u, 0);
        g.st32(t + 0xCu, 0);
        g.st32(t + 0x14u, 0);
        g.st16(t + 0x1Cu, 0);
    }
    else if (kind64 == 2)
    {
        t = call(rdram, ctx, runtime, 0x2023C0u, {0xE0u, 2});
        g.st32(t, kind);
        g.st32(t + 8u, 0);
        g.st32(t + 0x18u, 0x69B600u);
        g.st32(t + 0x10u, 0);
        g.st32(t + 0xCu, 0);
        g.st32(t + 0x14u, 0);
        g.st32(t + 0x40u, kind);
        g.st32(t + 0x48u, 0);
        g.st32(t + 0x44u, 0);
        g.st32(t + 0x90u, kind);
        g.st32(t + 0x98u, 0);
        g.st32(t + 0x94u, 0);
        g.st32(t + 0x1Cu, 0);
        setReg(ctx, 4, t + 0x40u);
        setReg(ctx, 3, t + 0x90u);
    }
    else
    {
        setReg(ctx, 2, 2);
        setReg(ctx, 4, 0xE0u);
    }
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t vt = g.ld32(t + 0x18u);
    const uint32_t fn = g.ld32(vt + 0x14u);
    setReg(ctx, 2, vt);
    setReg(ctx, 5, fn);
    call(rdram, ctx, runtime, fn,
         {t + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))))});
    const uint32_t n = g.ld32(obj + 0xE4u);
    g.st32(obj + (n << 2) + 0x1Cu, t);
    setReg(ctx, 3, n + 1u);
    g.st32(obj + 0xE4u, n + 1u);
    ret(ctx, t);
}
} // namespace fn_001aa390

// ===== 0x1AA4A0 GetSingleton_1AA4A0 (was 001aa4a0_GetSingleton_1AA4A0.cpp) =====
// 0x1AA4A0 GetSingleton_1AA4A0(): the object at 0x6F8518, built by 0x1AA4F8 on first use (flag at 0x6F8608), with
// its destructor 0x1AA7B8 registered by 0x314EB8.
#include "ps2x_decomp.h"
namespace fn_001aa4a0 {
PS2X_DECOMP(0x1AA4A0, GetSingleton_1AA4A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6F8608u) == 0)
    {
        call(rdram, ctx, runtime, 0x1AA4F8u, {0x6F8518u});
        g.st32(0x6F8608u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1AA7B8u});
    }
    ret(ctx, 0x6F8518u);
}
} // namespace fn_001aa4a0

// ===== 0x1AA4F8 Construct_1AA4F8 (was 001aa4f8_Construct_1AA4F8.cpp) =====
// 0x1AA4F8 Construct_1AA4F8(obj): base 0x1A5398(obj) with the vtable 0x69B5E8 at +0xEC, 0x1AA7E0(obj + 0x1C), an array
// of 500 0x30-byte elements (count word first, 0x202490(0x5DD0, 2)) each built with 0x1A70F0, stored at +0x18 and
// registered with 0x1A5408(obj, 0x30, 500, array). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001aa4f8 {
PS2X_DECOMP(0x1AA4F8, Construct_1AA4F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xECu, 0x69B5E8u);
    call(rdram, ctx, runtime, 0x1A5398u, {obj});
    call(rdram, ctx, runtime, 0x1AA7E0u, {obj + 0x1Cu});
    const uint32_t mem = call(rdram, ctx, runtime, 0x202490u, {0x5DD0u, 2});
    g.st32(mem, 500);
    const uint32_t arr = mem + 0x10u;
    for (uint32_t i = 0; i < 500u; ++i)
        call(rdram, ctx, runtime, 0x1A70F0u, {arr + i * 0x30u});
    g.st32(obj + 0x18u, arr);
    call(rdram, ctx, runtime, 0x1A5408u, {obj, 0x30u, 500u, arr});
    ret(ctx, obj);
}
} // namespace fn_001aa4f8

// ===== 0x1AA5B0 Destroy_1AA5B0 (was 001aa5b0_Destroy_1AA5B0.cpp) =====
// 0x1AA5B0 Destroy_1AA5B0(obj, flags): vtable 0x69B5E8 at +0xEC; the array at +0x18 (count at -0x10, 0x30-byte
// elements) is destroyed from the back (0x1A7110(e, 0)) and freed (0x202350); obj itself is freed (0x2022E0) for
// flags bit 0.
#include "ps2x_decomp.h"
namespace fn_001aa5b0 {
PS2X_DECOMP(0x1AA5B0, Destroy_1AA5B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0xECu, 0x69B5E8u);
    const uint32_t arr = g.ld32(obj + 0x18u);
    setReg(ctx, 6, arr);
    if (arr != 0)
    {
        const uint32_t n = g.ld32(arr - 0x10u);
        uint32_t e = n * 0x30u + arr;
        setReg(ctx, 3, n);
        setReg(ctx, 4, n * 0x30u);
        if (arr != e)
        {
            do
            {
                e -= 0x30u;
                call(rdram, ctx, runtime, 0x1A7110u, {e, 0});
            } while (g.ld32(obj + 0x18u) != e);
        }
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 0x18u) - 0x10u});
    }
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001aa5b0

// ===== 0x1AA650 Call1AA670 (was 001aa650_Call1AA670.cpp) =====
// 0x1AA650 Call1AA670(...): passes its arguments on to 0x1AA670.
#include "ps2x_decomp.h"
namespace fn_001aa650 {
PS2X_DECOMP(0x1AA650, Call1AA670, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1AA670u);
    retVoid(ctx);
}
} // namespace fn_001aa650

// ===== 0x1AA670 Call1A53B8 (was 001aa670_Call1A53B8.cpp) =====
// 0x1AA670 Call1A53B8(pool): passes its arguments on to 0x1A53B8 (InitFreeList_1A53B8).
#include "ps2x_decomp.h"
namespace fn_001aa670 {
PS2X_DECOMP(0x1AA670, Call1A53B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1A53B8u);
    retVoid(ctx);
}
} // namespace fn_001aa670

// ===== 0x1AA690 Detach_1AA690 (was 001aa690_Detach_1AA690.cpp) =====
// 0x1AA690 Detach_1AA690(obj, item): the first slot holding item among the n at obj+0x1C (n at +0xE4) is removed (the
// later slots move down one, the last is cleared, n drops); then item's methods 0x1C and, for a non-zero item, 0xC
// with 3 run (vtable at +0x18).
#include "ps2x_decomp.h"
namespace fn_001aa690 {
PS2X_DECOMP(0x1AA690, Detach_1AA690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t item64 = reg64(ctx, 5);
    const uint32_t base = obj + 0x1Cu;
    uint32_t at = base;
    setReg(ctx, 3, base);
    setReg(ctx, 2, base + (g.ld32(base + 0xC8u) << 2));
    if (at == base + (g.ld32(base + 0xC8u) << 2))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, base);
    for (;;)
    {
        if (sext(g.ld32(at)) == item64)
            break;
        at += 4u;
        const uint32_t end = base + (g.ld32(base + 0xC8u) << 2);
        setReg(ctx, 3, at);
        setReg(ctx, 2, end);
        if (at == end)
        {
            retVoid(ctx);
            return;
        }
    }
    const uint32_t end = base + (g.ld32(base + 0xC8u) << 2);
    uint32_t p = at + 4u;
    while (p != end)
    {
        g.st32(p - 4u, g.ld32(p));
        p += 4u;
    }
    g.st32(p - 4u, 0);
    g.st32(base + 0xC8u, g.ld32(base + 0xC8u) - 1u);
    setReg(ctx, 5, end);
    uint32_t vt = g.ld32(item + 0x18u);
    setReg(ctx, 3, vt);
    call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
         {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))))});
    if (item64 == 0)
    {
        retVoid(ctx);
        return;
    }
    vt = g.ld32(item + 0x18u);
    setReg(ctx, 2, vt);
    call(rdram, ctx, runtime, g.ld32(vt + 0xCu),
         {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u)))), 3});
    retVoid(ctx);
}
} // namespace fn_001aa690

// ===== 0x1AA770 Find_1AA770 (was 001aa770_Find_1AA770.cpp) =====
// 0x1AA770 Find_1AA770(a0, skip): 0 when skip is set; otherwise h = 0x1A5470(a0, 0) and, when found, 0x1A70F0(h).
#include "ps2x_decomp.h"
namespace fn_001aa770 {
PS2X_DECOMP(0x1AA770, Find_1AA770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 5) != 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1A5470u, {arg(ctx, 0), arg(ctx, 1)});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1A70F0u, {reg(ctx, 2)});
    retVoid(ctx);
}
} // namespace fn_001aa770

// ===== 0x1AA7B8 DestroyGlobal6F8518_1AA7B8 (was 001aa7b8_DestroyGlobal6F8518_1AA7B8.cpp) =====
// 0x1AA7B8 DestroyGlobal6F8518_1AA7B8(): Destroy_1AA5B0(the global object at 0x6F8518, 2). Reached only through the destructor table.
#include "ps2x_decomp.h"
namespace fn_001aa7b8 {
PS2X_DECOMP(0x1AA7B8, DestroyGlobal6F8518_1AA7B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1AA5B0u, {0x6F8518u, 2u});
    retVoid(ctx);
}
} // namespace fn_001aa7b8

// ===== 0x1AA7E0 ClearFieldC8_RetObj_1AA7E0 (was 001aa7e0_ClearFieldC8_RetObj_1AA7E0.cpp) =====
// 0x1AA7E0 ClearFieldC8_RetObj_1AA7E0(obj): obj+0xC8 = 0; returns obj (the same as 0x1AA380).
#include "ps2x_decomp.h"
namespace fn_001aa7e0 {
PS2X_DECOMP(0x1AA7E0, ClearFieldC8_RetObj_1AA7E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC8, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001aa7e0

// ===== 0x1AA7F0 SetPathPlane_1AA7F0 (was 001aa7f0_SetPathPlane_1AA7F0.cpp) =====
// 0x1AA7F0 SetPathPlane_1AA7F0(obj, t): clamps t to 0.001 .. 0.999, takes the point and direction at t on the path
// +0x1C (0x2859C0(path, 10, point, dir)), flattens the direction (y = 0) and normalizes it (0x24EA20), flips it when
// +0x2C is negative, and stores the plane: direction at +0x30 and +0xB0, point at +0xA0, distance -(dir . point) at
// +0xC0 and t at +0xD0. Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The vectors pass through stack temporaries on the way, as the game does.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001aa7f0 {
PS2X_DECOMP(0x1AA7F0, SetPathPlane_1AA7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    float t = ctx->f[12];
    Frame f(ctx, 0xB0);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x80u), q[0]);
        g.st64(f.at(0x88u), q[1]);
        g.st64(f.at(0x70u), q[2]);
        g.st64(f.at(0x78u), q[3]);
        g.st64(f.at(0x60u), reg64(ctx, 31));
        g.stf(f.at(0x98u), ctx->f[21]);
        g.stf(f.at(0x90u), ctx->f[20]);
        g.stf(f.at(0xA0u), ctx->f[22]);
    }
    if (setCC(ctx, FPU_C_LE_S(t, 0.0f)))
        t = asFloat(0x3A83126Fu); // 0.001
    if (setCC(ctx, FPU_C_LE_S(1.0f, t)))
        t = asFloat(0x3F7FBE77u); // 0.999
    const uint32_t point = f.at(0), dir = f.at(0x10u);
    ctx->f[12] = t;
    call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(obj + 0x1Cu), 10, point, dir});
    g.stf(dir + 4u, 0.0f);
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const float sign = setCC(ctx, FPU_C_LT_S(g.ldf(obj + 0x2Cu), 0.0f)) ? -1.0f : 1.0f;
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(dir + k * 4u, FPU_MUL_S(g.ldf(dir + k * 4u), sign));
    auto copy3 = [&](uint32_t to, uint32_t from) { for (uint32_t k = 0; k < 12; k += 4) g.st32(to + k, g.ld32(from + k)); };
    copy3(f.at(0x20u), dir);
    copy3(obj + 0x30u, f.at(0x20u));
    copy3(f.at(0x20u), point);
    copy3(obj + 0xA0u, f.at(0x20u));
    copy3(f.at(0x20u), dir);
    copy3(f.at(0x50u), point);
    copy3(f.at(0x30u), f.at(0x20u));
    const float dot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(f.at(0x20u)), g.ldf(f.at(0x50u))),
                                          FPU_MUL_S(g.ldf(f.at(0x24u)), g.ldf(f.at(0x54u)))),
                                FPU_MUL_S(g.ldf(f.at(0x28u)), g.ldf(f.at(0x58u))));
    const float distance = -dot;
    g.stf(f.at(0x40u), distance);
    copy3(obj + 0xB0u, f.at(0x30u));
    g.stf(obj + 0xD0u, t);
    g.stf(obj + 0xC0u, distance);
    ctx->f[0] = distance;
    ret(ctx, 1);
}
} // namespace fn_001aa7f0

// ===== 0x1AA9E8 DeletingDtor_69B588_1AA9E8 (was 001aa9e8_DeletingDtor_69B588_1AA9E8.cpp) =====
// 0x1AA9E8 DeletingDtor_69B588_1AA9E8(obj, flags): sets obj +0x18 (a vtable) to 0x69B588, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable. (funcs2 starts it 2 words early; the same code as 0x1A70B8.)
#include "ps2x_decomp.h"
namespace fn_001aa9e8 {
PS2X_DECOMP(0x1AA9E8, DeletingDtor_69B588_1AA9E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B588u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj + 0x18u, 0x69B588u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001aa9e8

// ===== 0x1AAA18 Nothing_1AAA18 (was 001aaa18_Nothing_1AAA18.cpp) =====
// 0x1AAA18 Nothing_1AAA18(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aaa18 {
PS2X_DECOMP(0x1AAA18, Nothing_1AAA18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aaa18

// ===== 0x1AAA20 Nothing_1AAA20 (was 001aaa20_Nothing_1AAA20.cpp) =====
// 0x1AAA20 Nothing_1AAA20(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aaa20 {
PS2X_DECOMP(0x1AAA20, Nothing_1AAA20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aaa20

// ===== 0x1AAA28 Return190_1AAA28 (was 001aaa28_Return190_1AAA28.cpp) =====
// 0x1AAA28 Return190_1AAA28(): returns 0x190 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aaa28 {
PS2X_DECOMP(0x1AAA28, Return190_1AAA28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x190u);
}
} // namespace fn_001aaa28

// ===== 0x1AAA38 CallFreeAllNodes_1AAA38 (was 001aaa38_CallFreeAllNodes_1AAA38.cpp) =====
// 0x1AAA38 CallFreeAllNodes_1AAA38(obj): FreeAllNodes10_1A9DA0(obj) (the other registers passed on as they are). (funcs2 starts it 2 words
// early, a dead tail.)
#include "ps2x_decomp.h"
namespace fn_001aaa38 {
PS2X_DECOMP(0x1AAA38, CallFreeAllNodes_1AAA38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A9DA0u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    retVoid(ctx);
}
} // namespace fn_001aaa38

// ===== 0x1AAA70 SetPlaneAt_1AAA70 (was 001aaa70_SetPlaneAt_1AAA70.cpp) =====
// 0x1AAA70 SetPlaneAt_1AAA70(self, step): for step 0..400 sets the plane at self +0x90 from self with step / 400
// (SetPathPlane_1AA7F0) and returns self +0x90 when that succeeds, else 0; returns 0 for a step over 400.
// (funcs2 starts it 6 words early, dead tails.)
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001aaa70 {
PS2X_DECOMP(0x1AAA70, SetPlaneAt_1AAA70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const uint32_t self = arg(ctx, 0);
    const uint32_t step = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    if (!(step < 0x191u))
        return ret(ctx, 0u);
    setReg(ctx, 3, step >> 1);
    // PS2RECOMP-QUIRK: cvt.s.w, add.s and div.s go through the PS2 float helpers
    if (static_cast<int32_t>(step) < 0)
    {
        // unsigned to float: halve (keeping the low bit), convert, double; not reached for steps up to 400
        setReg(ctx, 2, (step & 1u) | (step >> 1));
        ctx->f[0] = cvtsw(static_cast<int32_t>(reg(ctx, 2)));
        ctx->f[0] = add_s(ctx->f[0], ctx->f[0]);
    }
    else
    {
        setReg(ctx, 2, 1u);
        ctx->f[0] = cvtsw(static_cast<int32_t>(step));
    }
    ctx->f[12] = div_s(ctx->f[0], 400.0f);
    const uint32_t plane = self + 0x90u;
    call(rdram, ctx, runtime, 0x1AA7F0u, {self, plane});
    ret(ctx, reg(ctx, 2) != 0u ? plane : 0u);
}
} // namespace fn_001aaa70

// ===== 0x1AAB18 StartPath_1AAB18 (was 001aab18_StartPath_1AAB18.cpp) =====
// 0x1AAB18 StartPath_1AAB18(walker, from, to, onSearch): stops the walk (+0x174 / +0x11E8 = 0), frees an old
// result (+0x160, 0x1AA690(0x1AA4A0(), r)), cancels a pending search at +0xD0 (taking and freeing its result when
// nothing was freed yet, then 0x1AA160(0x1A9F10(), search)) and clears the flags. When a direct route exists
// (0x1AB098(walker, from, to, &node)) it is built (0x1AB178(walker, from, from's node +0x44, to, node)) and walked
// (+0x24 = 1, 0x1AC060(+0x170, +0x160)). Else it starts a search: 0x1AA128(0x1A9F10(), search), 0x1A7028(search,
// 0x6F81B0), mode 2 with 4.0 at +0x80/+0x84, the onSearch callback, and 0x1A5BB8(search, from's node (or none past
// the table's count), to); +0x1200 = 1 marks it pending and the result is 1.
#include "ps2x_decomp.h"
namespace fn_001aab18 {
PS2X_DECOMP(0x1AAB18, StartPath_1AAB18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t walker = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), onSearch = arg(ctx, 3);
    Frame f(ctx, 0x90);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t path = walker + 0x170u, search = walker + 0xD0u;
    g.st32(path + 4u, 0);
    g.st32(path + 0x1078u, 0);
    bool freed = false;
    if (g.ld32(walker + 0x160u) != 0)
    {
        const uint32_t pool = call(rdram, ctx, runtime, 0x1AA4A0u, {});
        call(rdram, ctx, runtime, 0x1AA690u, {pool, g.ld32(walker + 0x160u)});
        freed = true;
    }
    if (g.ld32(walker + 0x1200u) != 0)
    {
        if (!freed)
        {
            const uint32_t result = call(rdram, ctx, runtime, 0x1A92D0u, {search});
            if (result != 0)
            {
                const uint32_t pool = call(rdram, ctx, runtime, 0x1AA4A0u, {});
                call(rdram, ctx, runtime, 0x1AA690u, {pool, result});
            }
        }
        const uint32_t pool = call(rdram, ctx, runtime, 0x1A9F10u, {});
        call(rdram, ctx, runtime, 0x1AA160u, {pool, search});
    }
    g.st32(walker + 0x24u, 0);
    g.st32(walker + 0x1200u, 0);
    g.st32(walker + 0x160u, 0);
    g.st32(walker + 0x1204u, 0);
    const uint32_t node = f.at(0);
    if (call(rdram, ctx, runtime, 0x1AB098u, {walker, from, to, node}) != 0)
    {
        call(rdram, ctx, runtime, 0x1AB178u, {walker, from, g.ld16(from + 0x44u), to, g.ld16(node)});
        g.st32(walker + 0x1204u, 0);
        g.st32(walker + 0x1200u, 0);
        g.st32(walker + 0x24u, 1);
        call(rdram, ctx, runtime, 0x1AC060u, {path, g.ld32(walker + 0x160u)});
        retVoid(ctx); // v0 keeps 0x1AC060's value
        return;
    }
    setReg(ctx, 5, from);
    const uint32_t pool = call(rdram, ctx, runtime, 0x1A9F10u, {});
    call(rdram, ctx, runtime, 0x1AA128u, {pool, search});
    const uint32_t table = 0x6F81B0u;
    call(rdram, ctx, runtime, 0x1A7028u, {search, table});
    g.st16(search + 0x80u, 2);
    g.stf(search + 0x84u, 4.0f);
    ctx->f[0] = 4.0f;
    if (onSearch != 0)
        call(rdram, ctx, runtime, onSearch, {search});
    const uint32_t entries = g.ld32(table + 8u);
    const uint32_t index = g.ld16(from + 0x44u);
    const uint32_t entry = entries != 0 && index < g.ld32(table + 4u) ? index * 0x30u + entries : 0u;
    call(rdram, ctx, runtime, 0x1A5BB8u, {search, entry, to});
    g.st32(walker + 0x24u, 0);
    g.st32(walker + 0x1200u, 1);
    ret(ctx, 1);
}
} // namespace fn_001aab18

// ===== 0x1AACE8 UpdatePath_1AACE8 (was 001aace8_UpdatePath_1AACE8.cpp) =====
// 0x1AACE8 UpdatePath_1AACE8(walker, out): clears out's step (+0x20, 3 words). While a path request is pending
// (+0x1200) it waits for the search at +0xD0 (0x1A92C8), takes its result (0x1A92D0) into +0x160 and either
// starts walking it (+0x24 = 1, 0x1AC060(+0x170)) or marks it failed (+0x1204 = 1), then hands the search back
// (0x1AA160(0x1A9F10(), +0xD0)). While walking it steps the path (0x1AB918(+0x170, out)); at the end it stops,
// clears the point list at +0x30 (count +0xB0, 16 bytes each) and frees the result (0x1AA690(0x1AA4A0(), +0x160)).
// Otherwise the callback at +0x28 (out, &zero) and 0x1AB5D0 / 0x1AB688 give the step for out. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001aace8 {
PS2X_DECOMP(0x1AACE8, UpdatePath_1AACE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t walker = arg(ctx, 0), out = arg(ctx, 1);
    Frame f(ctx, 0x70);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x60u, 0x50u, 0x40u, 0x30u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    const uint32_t step = f.at(0); // a zero vector on the stack
    g.st32(step, 0);
    g.st32(step + 4u, 0);
    g.st32(step + 8u, 0);
    auto copy12 = [&](uint32_t to, uint32_t from)
    {
        g.st32(to, g.ld32(from));
        g.st32(to + 4u, g.ld32(from + 4u));
        g.st32(to + 8u, g.ld32(from + 8u));
    };
    copy12(out + 0x20u, step);
    const uint32_t search = walker + 0xD0u, path = walker + 0x170u, points = walker + 0x30u;
    if (g.ld32(walker + 0x1200u) != 0)
    {
        if (call(rdram, ctx, runtime, 0x1A92C8u, {search}) == 0)
        {
            ret(ctx, 1);
            return;
        }
        const uint32_t result = call(rdram, ctx, runtime, 0x1A92D0u, {search});
        g.st32(walker + 0x160u, result);
        if (result != 0)
        {
            g.st32(walker + 0x1204u, 0);
            g.st32(walker + 0x1200u, 0);
            g.st32(walker + 0x24u, 1);
            call(rdram, ctx, runtime, 0x1AC060u, {path, result});
        }
        else
        {
            g.st32(walker + 0x24u, 0);
            g.st32(walker + 0x1204u, 1);
            g.st32(walker + 0x1200u, 0);
            setReg(ctx, 5, 0);
        }
        const uint32_t pool = call(rdram, ctx, runtime, 0x1A9F10u, {});
        call(rdram, ctx, runtime, 0x1AA160u, {pool, search});
        ret(ctx, 1);
        return;
    }
    if (g.ld32(walker + 0x24u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    if (call(rdram, ctx, runtime, 0x1AB918u, {path, out}) != 0)
    {
        g.st32(path + 4u, 0);
        g.st32(path + 0x1078u, 0);
        g.st32(walker + 0x24u, 0);
        uint32_t k = 0;
        while (k < g.ld32(points + 0x80u)) // re-read each time: the clearing can reach the count itself
        {
            copy12(points + k * 0x10u, step);
            ++k;
            setReg(ctx, 6, 0);
            setReg(ctx, 7, 0);
        }
        g.st32(points + 0x80u, 0);
        setReg(ctx, 4, k);
        const uint32_t pool = call(rdram, ctx, runtime, 0x1AA4A0u, {k, points});
        call(rdram, ctx, runtime, 0x1AA690u, {pool, g.ld32(walker + 0x160u)});
        g.st32(walker + 0x160u, 0);
        ret(ctx, 1);
        return;
    }
    const uint32_t callback = g.ld32(walker + 0x28u);
    setReg(ctx, 5, f.at(0x10u));
    if (callback == 0)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(f.at(0x10u), 0);
    call(rdram, ctx, runtime, callback, {out, f.at(0x10u)});
    call(rdram, ctx, runtime, 0x1AB5D0u, {points, out + 0x20u});
    call(rdram, ctx, runtime, 0x1AB688u, {step, points});
    copy12(out + 0x20u, step);
    setReg(ctx, 4, g.ld32(step + 8u));
    ret(ctx, 1);
}
} // namespace fn_001aace8

// ===== 0x1AAEA0 Nothing_1AAEA0 (was 001aaea0_Nothing_1AAEA0.cpp) =====
// 0x1AAEA0 Nothing_1AAEA0(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aaea0 {
PS2X_DECOMP(0x1AAEA0, Nothing_1AAEA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aaea0

// ===== 0x1AAEA8 Init69B648 (was 001aaea8_Init69B648.cpp) =====
// 0x1AAEA8 Init69B648(obj): 0x1AB718(obj) (base init), obj+0 = 0x69B648 (vtable), obj+0x120 = 0x69B328, u16 obj+0x150,
// obj+0xD4, obj+0xF8 = 0, 0x1ABFE8(obj + 0x170), then obj+0x24, +0x1200, +0x160, +0x1204 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001aaea8 {
PS2X_DECOMP(0x1AAEA8, Init69B648, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x1AB718u);
    setReg(ctx, 3, 0x69B648u);
    setReg(ctx, 2, o + 0xD0u);
    g.st32(o, 0x69B648u);
    g.st32(o + 0x120u, 0x69B328u);
    g.st16(o + 0x150u, 0);
    g.st32(o + 0xD4u, 0);
    g.st32(o + 0xF8u, 0);
    call(rdram, ctx, runtime, 0x1ABFE8u, {o + 0x170u});
    g.st32(o + 0x24u, 0);
    g.st32(o + 0x1200u, 0);
    g.st32(o + 0x160u, 0);
    g.st32(o + 0x1204u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001aaea8

// ===== 0x1AAF10 Construct_1AAF10 (was 001aaf10_Construct_1AAF10.cpp) =====
// 0x1AAF10 Construct_1AAF10(obj, arg): vtables 0x69B648 at +0 and 0x69B490 at +0x120, 0x1AC038(obj + 0x170, 2),
// then 0x1AB768(obj, arg).
#include "ps2x_decomp.h"
namespace fn_001aaf10 {
PS2X_DECOMP(0x1AAF10, Construct_1AAF10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1);
    g.st32(obj, 0x69B648u);
    call(rdram, ctx, runtime, 0x1AC038u, {obj + 0x170u, 2});
    g.st32(obj + 0x120u, 0x69B490u);
    call(rdram, ctx, runtime, 0x1AB768u, {obj, a});
    retVoid(ctx);
}
} // namespace fn_001aaf10

// ===== 0x1AAF70 Call1AAFD0 (was 001aaf70_Call1AAFD0.cpp) =====
// 0x1AAF70 Call1AAFD0(...): passes its arguments on to 0x1AAFD0.
#include "ps2x_decomp.h"
namespace fn_001aaf70 {
PS2X_DECOMP(0x1AAF70, Call1AAFD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1AAFD0u);
    retVoid(ctx);
}
} // namespace fn_001aaf70

// ===== 0x1AAF90 Clear20Then1AAFD0 (was 001aaf90_Clear20Then1AAFD0.cpp) =====
// 0x1AAF90 Clear20Then1AAFD0(a, b, ...): 12 zero bytes (built on the stack) go to b+0x20, then 0x1AAFD0(a, b, ...).
// (0x20-byte frame: the zeros at +0, the return address at +0x10.)
#include "ps2x_decomp.h"
namespace fn_001aaf90 {
PS2X_DECOMP(0x1AAF90, Clear20Then1AAFD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), 0);
    g.st32(f.at(4), 0);
    g.st32(f.at(8), 0);
    const uint32_t b = arg(ctx, 1);
    g.st32(b + 0x20u, 0);
    g.st32(b + 0x24u, 0);
    g.st32(b + 0x28u, 0);
    call(rdram, ctx, runtime, 0x1AAFD0u);
    retVoid(ctx);
}
} // namespace fn_001aaf90

// ===== 0x1AAFD0 Flush_1AAFD0 (was 001aafd0_Flush_1AAFD0.cpp) =====
// 0x1AAFD0 Flush_1AAFD0(obj): clears +0x174 and +0x11E8; a pending +0x160 goes to 0x1AA690(0x1AA4A0(0), it). With
// +0x1200 set: unless that ran, 0x1A92D0(obj+0xD0) is also passed on the same way when set; then 0x1AA160(0x1A9F10(),
// obj+0xD0). Ends with +0x1204, +0x24, +0x1200 and +0x160 cleared.
#include "ps2x_decomp.h"
namespace fn_001aafd0 {
PS2X_DECOMP(0x1AAFD0, Flush_1AAFD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, obj + 0x170u);
    g.st32(obj + 0x174u, 0);
    g.st32(obj + 0x11E8u, 0);
    setReg(ctx, 4, 0);
    bool sent = false;
    if (g.ld32(obj + 0x160u) != 0)
    {
        const uint32_t q = call(rdram, ctx, runtime, 0x1AA4A0u, {0});
        call(rdram, ctx, runtime, 0x1AA690u, {q, g.ld32(obj + 0x160u)});
        setReg(ctx, 4, 1);
        sent = true;
    }
    setReg(ctx, 2, g.ld32(obj + 0x1200u));
    if (g.ld32(obj + 0x1200u) != 0)
    {
        const uint32_t list = obj + 0xD0u;
        if (!sent)
        {
            const uint32_t item = call(rdram, ctx, runtime, 0x1A92D0u, {list});
            if (item != 0)
            {
                const uint32_t q = call(rdram, ctx, runtime, 0x1AA4A0u, {});
                call(rdram, ctx, runtime, 0x1AA690u, {q, item});
            }
        }
        const uint32_t q = call(rdram, ctx, runtime, 0x1A9F10u, {});
        call(rdram, ctx, runtime, 0x1AA160u, {q, list});
    }
    g.st32(obj + 0x1204u, 0);
    g.st32(obj + 0x24u, 0);
    g.st32(obj + 0x1200u, 0);
    g.st32(obj + 0x160u, 0);
    retVoid(ctx);
}
} // namespace fn_001aafd0

// ===== 0x1AB098 FindIndex_1AB098 (was 001ab098_FindIndex_1AB098.cpp) =====
// 0x1AB098 FindIndex_1AB098(_, item, key, out): the table at 0x6F81B0 {+4 count, +8 entries (0x30 bytes)}; entry
// item+0x44 (or none when out of range) is searched by 0x1A8198(table, item, entry, key, &found); without a match 0,
// otherwise *out (u16) = the found entry's index, or 0xFFFF when it has none or is out of range, and 1.
#include "ps2x_decomp.h"
namespace fn_001ab098 {
PS2X_DECOMP(0x1AB098, FindIndex_1AB098, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x6F81B0u;
    const uint32_t item = arg(ctx, 1), key = arg(ctx, 2), out = arg(ctx, 3);
    Frame f(ctx, 0x40);
    uint64_t q[4];
    std::memcpy(q, &ctx->r[16], 32);
    g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x1A8198 sees next to &found
    g.st64(f.at(0x38u), q[1]);
    g.st64(f.at(0x20u), q[2]);
    g.st64(f.at(0x28u), q[3]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t entries = g.ld32(kTable + 8u);
    const uint32_t index = g.ld16(item + 0x44u);
    setReg(ctx, 3, entries);
    uint32_t entry = 0;
    if (entries != 0 && index < g.ld32(kTable + 4u))
    {
        setReg(ctx, 7, index * 0x30u);
        entry = index * 0x30u + entries;
    }
    setReg(ctx, 2, kTable);
    if (entries != 0)
        setReg(ctx, 2, 0x30u);
    if (entry == 0)
    {
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 6, 0);
        setReg(ctx, 8, key);
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x1A8198u, {kTable, item, entry, key, f.at(0)}) == 0)
    {
        setReg(ctx, 3, g.ld32(f.at(0)));
        ret(ctx, 0);
        return;
    }
    const uint32_t found = g.ld32(f.at(0));
    setReg(ctx, 3, found);
    uint32_t v = 0xFFFFu;
    if (found != 0 && g.ld32(kTable + 8u) != 0)
    {
        const uint32_t i = (found - g.ld32(kTable + 8u)) / 0x30u;
        setReg(ctx, 5, i);
        setReg(ctx, 3, 0x30u);
        if (static_cast<int32_t>(i) >= 0 && i < g.ld32(kTable + 4u))
            v = i;
    }
    g.st16(out, static_cast<uint16_t>(v));
    ret(ctx, 1);
}
} // namespace fn_001ab098

// ===== 0x1AB178 AddLinkPair_1AB178 (was 001ab178_AddLinkPair_1AB178.cpp) =====
// 0x1AB178 AddLinkPair_1AB178(obj, posA, idA, posB, idB): creates the link list 0x1AA390(0x1AA4A0(), 0, 0) into
// +0x160 and adds two nodes from 0x1AA770(0x1AA4A0(), 0): first idB (16 bits at +0x20) at posB, then idA at posA
// (12 bytes at +0x10), each with +0x22 = 0xFFFF, through the list's virtual add (table *(list +0x18), this offset
// +0x20, function +0x24) with (node, list). The function list runs this entry on into the next functions; only
// this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001ab178 {
PS2X_DECOMP(0x1AB178, AddLinkPair_1AB178, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), posA = arg(ctx, 1), posB = arg(ctx, 3);
    const uint32_t idA = arg(ctx, 2) & 0xFFFFu, idB = arg(ctx, 4) & 0xFFFFu;
    Frame f(ctx, 0x70);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t offs[6] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const uint32_t pool = call(rdram, ctx, runtime, 0x1AA4A0u, {});
    g.st32(obj + 0x160u, call(rdram, ctx, runtime, 0x1AA390u, {pool, 0, 0}));
    auto add = [&](uint32_t id, uint32_t pos)
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x1AA770u, {call(rdram, ctx, runtime, 0x1AA4A0u, {}), 0});
        g.st16(node + 0x20u, static_cast<uint16_t>(id));
        g.st64(node + 0x10u, g.ld64(pos));
        g.st32(node + 0x18u, g.ld32(pos + 8u));
        g.st16(node + 0x22u, 0xFFFFu);
        const uint32_t list = g.ld32(obj + 0x160u);
        const uint32_t table = g.ld32(list + 0x18u);
        const uint32_t self = list + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x20u))));
        call(rdram, ctx, runtime, g.ld32(table + 0x24u), {self, node, list});
    };
    add(idB, posB);
    add(idA, posA);
    retVoid(ctx);
}
} // namespace fn_001ab178

// ===== 0x1AB288 SteerToTarget_1AB288 (was 001ab288_SteerToTarget_1AB288.cpp) =====
// 0x1AB288 SteerToTarget_1AB288(self, agent): steers agent (+0 position, +0x20 steering) toward self's target
// (+0x10). The direction is target - position, normalised (Dot3 and sqrt). Within the arrival radius (+0x20) the
// steering is zero, self+0x24 is cleared and the history (self+0x30: 8 vectors of 16 bytes, +0x80 count, +0x90
// cursor) is wiped; otherwise the steering is the direction. Then, when there is a callback (+0x28), it is called
// with (agent, &{0}), the steering is pushed into the history (dropping the oldest when it is full; the vector put in
// the last slot before the push is the unnormalised offset, or zero after arriving) and the steering becomes the sum
// of the history. Returns self+0x24.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001ab288 {
PS2X_DECOMP(0x1AB288, SteerToTarget_1AB288, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x70u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[31], 8);
    g.stf(frame.at(0x80u), ctx->f[20]);
    const uint32_t sp = frame.at(0u);
    const uint64_t selfReg = reg64(ctx, 4), agentReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), agent = arg(ctx, 1);
    setReg64(ctx, 18, selfReg);
    setReg64(ctx, 17, agentReg);
    // A 12-byte vector copy the way the game does it: an unaligned 8-byte load / store and a word, through two
    // registers.
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo, xy);
        setReg(ctx, hi, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const uint32_t offset = sp + 0x10u, dir = sp;

    // The offset to the target and its length.
    setReg(ctx, 2, self + 0x10u);
    ctx->f[0] = g.ldf(agent);
    ctx->f[2] = g.ldf(agent + 4u);
    ctx->f[1] = sub_s(g.ldf(self + 0x10u), ctx->f[0]);
    ctx->f[3] = g.ldf(agent + 8u);
    g.stf(offset, ctx->f[1]);
    ctx->f[0] = sub_s(g.ldf(self + 0x14u), ctx->f[2]);
    g.stf(offset + 4u, ctx->f[0]);
    ctx->f[1] = sub_s(g.ldf(self + 0x18u), ctx->f[3]);
    g.stf(offset + 8u, ctx->f[1]);
    copy12(dir, offset, 2, 3);
    ctx->f[0] = mul_s(g.ldf(dir), g.ldf(dir));
    ctx->f[2] = mul_s(g.ldf(dir + 4u), g.ldf(dir + 4u));
    ctx->f[1] = mul_s(g.ldf(dir + 8u), g.ldf(dir + 8u));
    ctx->f[0] = add_s(add_s(ctx->f[0], ctx->f[2]), ctx->f[1]);
    const float distance = sqrt_s(ctx->f[0]);
    ctx->f[20] = distance;

    // Normalise the direction (scaled by its length when that is not above 0).
    setReg(ctx, 16, dir);
    setReg(ctx, 4, dir);
    setReg(ctx, 5, dir);
    call(rdram, ctx, runtime, 0x1190B0u, {}); // Dot3(dir, dir)
    ctx->f[1] = sqrt_s(ctx->f[0]);
    ctx->f[0] = 0.0f;
    ctx->f[3] = ctx->f[1];
    if (lt_s(ctx->f[0], ctx->f[1]))
    {
        ctx->f[0] = fbits(0x3F800000u); // 1.0
        ctx->f[3] = div_s(ctx->f[0], ctx->f[1]);
    }
    ctx->f[0] = mul_s(g.ldf(dir), ctx->f[3]);
    ctx->f[1] = mul_s(g.ldf(dir + 4u), ctx->f[3]);
    ctx->f[2] = mul_s(g.ldf(dir + 8u), ctx->f[3]);
    g.stf(dir, ctx->f[0]);
    g.stf(dir + 4u, ctx->f[1]);
    g.stf(dir + 8u, ctx->f[2]);

    const uint32_t history = self + 0x30u; // {+0 vectors[8], +0x80 count, +0x90 cursor}
    ctx->f[0] = g.ldf(self + 0x20u);
    setReg(ctx, 5, history);
    if (lt_s(distance, ctx->f[0]))
    {
        // Arrived: no steering, wipe the history.
        g.st32(offset, 0u);
        g.st32(offset + 4u, 0u);
        g.st32(offset + 8u, 0u);
        copy12(agent + 0x20u, offset, 6, 7);
        g.st32(self + 0x24u, 0u);
        setReg(ctx, 2, g.ld32(history + 0x80u));
        setReg(ctx, 4, 0u);
        if (g.ld32(history + 0x80u) != 0)
        {
            uint32_t at = history;
            setReg(ctx, 3, at);
            for (uint32_t i = 0;;)
            {
                copy12(at, offset, 10, 2);
                ++i;
                setReg(ctx, 4, i);
                const bool more = i < g.ld32(history + 0x80u);
                setReg(ctx, 2, more ? 1u : 0u);
                at += 0x10u;
                setReg(ctx, 3, at);
                if (!more)
                    break;
            }
        }
        g.st32(history + 0x80u, 0u);
    }
    else
    {
        copy12(agent + 0x20u, dir, 8, 9);
    }

    const uint32_t callback = g.ld32(self + 0x28u);
    setReg(ctx, 2, callback);
    setReg64(ctx, 4, agentReg);
    if (callback != 0)
    {
        setReg(ctx, 5, sp + 0x30u);
        g.st32(sp + 0x30u, 0u);
        call(rdram, ctx, runtime, callback, {}); // callback(agent, &{0})

        // Push the steering into the history, dropping the oldest when it is full.
        const uint32_t steering = agent + 0x20u;
        setReg(ctx, 4, history);
        setReg(ctx, 6, steering);
        setReg(ctx, 3, g.ld32(history + 0x80u));
        setReg(ctx, 2, 8u);
        setReg(ctx, 5, history);
        if (g.ld32(history + 0x80u) == 8u)
        {
            const uint32_t end = self + 0xB0u;
            setReg(ctx, 3, end);
            g.st32(history + 0x90u, history);
            uint32_t at = self + 0x40u;
            for (; at != end; at += 0x10u)
                copy12(at - 0x10u, at, 7, 8);
            setReg(ctx, 2, at);
            copy12(at - 0x10u, offset, 3, 7);
            g.st32(history + 0x80u, g.ld32(history + 0x80u) - 1u);
            setReg(ctx, 2, g.ld32(history + 0x80u));
        }
        copy12(offset, steering, 10, 2);
        const uint32_t count = g.ld32(history + 0x80u);
        const uint32_t slot = (count << 4) + history;
        setReg(ctx, 3, slot);
        setReg(ctx, 2, count + 1u);
        g.st32(history + 0x80u, count + 1u);
        copy12(slot, offset, 8, 9);

        // The steering is the sum of the history.
        const uint32_t sum = sp + 0x20u;
        g.st32(sum + 8u, 0u);
        g.st32(sum + 4u, 0u);
        g.st32(sum, 0u);
        const uint32_t end = history + (g.ld32(history + 0x80u) << 4);
        setReg(ctx, 2, end);
        g.st32(history + 0x90u, history);
        if (history != end)
        {
            setReg(ctx, 4, end);
            setReg(ctx, 3, sum);
            for (;;)
            {
                const uint32_t cur = g.ld32(history + 0x90u);
                ctx->f[0] = add_s(g.ldf(sum), g.ldf(cur));
                g.stf(sum, ctx->f[0]);
                ctx->f[1] = g.ldf(cur + 4u);
                ctx->f[2] = g.ldf(sum + 8u);
                ctx->f[0] = add_s(g.ldf(sum + 4u), ctx->f[1]);
                g.stf(sum + 4u, ctx->f[0]);
                ctx->f[1] = g.ldf(cur + 8u);
                ctx->f[2] = add_s(ctx->f[2], ctx->f[1]);
                g.stf(sum + 8u, ctx->f[2]);
                setReg(ctx, 2, cur + 0x10u);
                g.st32(history + 0x90u, cur + 0x10u);
                if (cur + 0x10u == end)
                    break;
            }
        }
        copy12(offset, sum, 3, 4);
        copy12(steering, offset, 7, 8);
    }
    setReg(ctx, 2, g.ld32(self + 0x24u));
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x70u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x60u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x50u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x40u)), 8);
    ctx->f[20] = g.ldf(frame.at(0x80u));
    retVoid(ctx);
}
} // namespace fn_001ab288

// ===== 0x1AB5B8 Nothing_1AB5B8 (was 001ab5b8_Nothing_1AB5B8.cpp) =====
// 0x1AB5B8 Nothing_1AB5B8(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001ab5b8 {
PS2X_DECOMP(0x1AB5B8, Nothing_1AB5B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001ab5b8

// ===== 0x1AB5C0 Nothing_1AB5C0 (was 001ab5c0_Nothing_1AB5C0.cpp) =====
// 0x1AB5C0 Nothing_1AB5C0(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001ab5c0 {
PS2X_DECOMP(0x1AB5C0, Nothing_1AB5C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001ab5c0

// ===== 0x1AB5C8 SetFloat20_1AB5C8 (was 001ab5c8_SetFloat20_1AB5C8.cpp) =====
// 0x1AB5C8 SetFloat20_1AB5C8(obj, f12): stores f12 at obj +0x20.
#include "ps2x_decomp.h"
namespace fn_001ab5c8 {
PS2X_DECOMP(0x1AB5C8, SetFloat20_1AB5C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(arg(ctx, 0) + 0x20u, ctx->f[12]);
    retVoid(ctx);
}
} // namespace fn_001ab5c8

// ===== 0x1AB5D0 PushRecord12 (was 001ab5d0_PushRecord12.cpp) =====
// 0x1AB5D0 PushRecord12(queue, rec): appends the 12-byte record rec to queue (8 slots of 16 bytes, count at +0x80).
// When full, +0x90 = queue and the oldest record is dropped (the others move down one slot). Returns the new count.
// The original copies through a 16-byte frame on the guest stack (when full, slot 7 briefly gets what that frame
// held); this does the same there.
#include "ps2x_decomp.h"
namespace fn_001ab5d0 {
PS2X_DECOMP(0x1AB5D0, PushRecord12, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), rec = arg(ctx, 1);
    const Frame f(ctx, 0x10);
    const uint32_t sp = f.base;
    auto copy12 = [&](uint32_t to, uint32_t from) // 12 bytes read, then written
    {
        uint8_t b[12];
        for (uint32_t i = 0; i < 12; ++i)
            b[i] = g.ld8(from + i);
        for (uint32_t i = 0; i < 12; ++i)
            g.st8(to + i, b[i]);
    };
    if (g.ld32(q + 0x80) == 8)
    {
        g.st32(q + 0x90, q);
        for (uint32_t p = q + 0x10; p != q + 0x80; p += 0x10)
            copy12(p - 0x10, p);
        copy12(q + 0x70, sp);
        g.st32(q + 0x80, g.ld32(q + 0x80) - 1);
    }
    const uint32_t n = g.ld32(q + 0x80);
    copy12(sp, rec);
    g.st32(q + 0x80, n + 1);
    copy12(q + n * 16, sp);
    ret(ctx, n + 1);
}
} // namespace fn_001ab5d0

// ===== 0x1AB688 SumVec3s_1AB688 (was 001ab688_SumVec3s_1AB688.cpp) =====
// 0x1AB688 SumVec3s_1AB688(out, obj): sums the vec3s of obj's 16-byte entries (count at obj+0x80, from obj+0; obj+0x90
// is the cursor, left at the end) and writes x, y, z to out (8 bytes unaligned + a word). Returns out (whole
// register); f0 is left as the last z read.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ab688 {
PS2X_DECOMP(0x1AB688, SumVec3s_1AB688, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t end = obj + (g.ld32(obj + 0x80u) << 4);
    float x = 0.0f, y = 0.0f, z = 0.0f;
    g.st32(obj + 0x90u, obj);
    if (reg64(ctx, 5) != sext(end))
    {
        uint32_t p;
        do
        {
            p = g.ld32(obj + 0x90u);
            x = FPU_ADD_S(x, g.ldf(p));
            y = FPU_ADD_S(y, g.ldf(p + 4u));
            const float lz = g.ldf(p + 8u);
            z = FPU_ADD_S(z, lz);
            ctx->f[0] = lz;
            p += 0x10u;
            g.st32(obj + 0x90u, p);
        } while (p != end);
    }
    uint32_t bx, by, bz;
    std::memcpy(&bx, &x, 4);
    std::memcpy(&by, &y, 4);
    std::memcpy(&bz, &z, 4);
    g.stu64(out, (static_cast<uint64_t>(by) << 32) | bx);
    g.st32(out + 8u, bz);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001ab688

// ===== 0x1AB718 Init69B690 (was 001ab718_Init69B690.cpp) =====
// 0x1AB718 Init69B690(obj): obj+0x24 = obj+0x28 = 0, float obj+0x20 = 0.2, obj+0 = 0x69B690 (vtable),
// 0x1AB820(obj + 0x30); returns obj.
#include "ps2x_decomp.h"
namespace fn_001ab718 {
PS2X_DECOMP(0x1AB718, Init69B690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    ctx->f[0] = 0.2f;
    g.st32(o + 0x24u, 0);
    g.st32(o + 0x28u, 0);
    g.stf(o + 0x20u, 0.2f);
    g.st32(o, 0x69B690u);
    call(rdram, ctx, runtime, 0x1AB820u, {o + 0x30u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001ab718

// ===== 0x1AB768 Destroy_1AB768 (was 001ab768_Destroy_1AB768.cpp) =====
// 0x1AB768 Destroy_1AB768(obj, flags): vtable 0x69B6D8 at +0, and obj is freed (0x2022E0) for flags bit 0.
#include "ps2x_decomp.h"
namespace fn_001ab768 {
PS2X_DECOMP(0x1AB768, Destroy_1AB768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1) & 1u;
    setReg(ctx, 5, flags);
    g.st32(obj, 0x69B6D8u);
    setReg(ctx, 2, 0x69B6D8u);
    if (flags)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001ab768

// ===== 0x1AB798 SetTarget_1AB798 (was 001ab798_SetTarget_1AB798.cpp) =====
// 0x1AB798 SetTarget_1AB798(self, unused, point): copies the 12-byte point to self +0x10 and sets self +0x24 to 1. Leaves the
// point's third word in a1.
#include "ps2x_decomp.h"
namespace fn_001ab798 {
PS2X_DECOMP(0x1AB798, SetTarget_1AB798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), point = arg(ctx, 2);
    const uint64_t xy = g.ldu64(point);
    setReg64(ctx, 3, xy);
    setReg(ctx, 5, g.ld32(point + 8u));
    g.stu64(self + 0x10u, xy);
    g.st32(self + 0x18u, g.ld32(point + 8u));
    g.st32(self + 0x24u, 1u);
    ret(ctx, 1u);
}
} // namespace fn_001ab798

// ===== 0x1AB7C0 DeletingDtor_69B6D8_1AB7C0 (was 001ab7c0_DeletingDtor_69B6D8_1AB7C0.cpp) =====
// 0x1AB7C0 DeletingDtor_69B6D8_1AB7C0(obj, flags): sets obj +0 (a vtable) to 0x69B6D8, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable.
#include "ps2x_decomp.h"
namespace fn_001ab7c0 {
PS2X_DECOMP(0x1AB7C0, DeletingDtor_69B6D8_1AB7C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B6D8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj, 0x69B6D8u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001ab7c0

// ===== 0x1AB7F0 CallVirtual28_1AB7F0 (was 001ab7f0_CallVirtual28_1AB7F0.cpp) =====
// 0x1AB7F0 CallVirtual28_1AB7F0(obj, a1): calls obj's virtual function at vtable slot +0x28 (this = obj + the
// halfword at +0x28, the function at +0x2C) with a1 passed on, and returns 1.
#include "ps2x_decomp.h"
namespace fn_001ab7f0 {
PS2X_DECOMP(0x1AB7F0, CallVirtual28_1AB7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vtable = g.ld32(obj);
    setReg(ctx, 2, vtable);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x28u));
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    const uint32_t fn = g.ld32(vtable + 0x2Cu);
    setReg(ctx, 6, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn, {}); // obj->virtual +0x28(a1)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg(ctx, 2, 1u);
    retVoid(ctx);
}
} // namespace fn_001ab7f0

// ===== 0x1AB820 Delay_ClearField80 (was 001ab820_Delay_ClearField80.cpp) =====
// 0x1AB820 Delay_ClearField80(obj): a short busy-wait loop (8 rounds of nops), then obj+0x80 = 0; returns obj (the
// whole register).
#include "ps2x_decomp.h"
namespace fn_001ab820 {
PS2X_DECOMP(0x1AB820, Delay_ClearField80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x80u, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001ab820

// ===== 0x1AB858 Set4_1AB858 (was 001ab858_Set4_1AB858.cpp) =====
// 0x1AB858 Set4_1AB858(obj, value): stores value at obj +4.
#include "ps2x_decomp.h"
namespace fn_001ab858 {
PS2X_DECOMP(0x1AB858, Set4_1AB858, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 4u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001ab858

// ===== 0x1AB860 Set8_1AB860 (was 001ab860_Set8_1AB860.cpp) =====
// 0x1AB860 Set8_1AB860(obj, value): stores value at obj +8.
#include "ps2x_decomp.h"
namespace fn_001ab860 {
PS2X_DECOMP(0x1AB860, Set8_1AB860, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 8u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001ab860

// ===== 0x1AB868 Init69B710 (was 001ab868_Init69B710.cpp) =====
// 0x1AB868 Init69B710(obj): obj+4 = 0, obj+8 = 1, obj+0 = 0x69B710 (vtable), 0x1AB908(obj + 0xC), obj+0x54 = 0;
// returns obj.
#include "ps2x_decomp.h"
namespace fn_001ab868 {
PS2X_DECOMP(0x1AB868, Init69B710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 4u, 0);
    g.st32(o + 8u, 1);
    g.st32(o, 0x69B710u);
    call(rdram, ctx, runtime, 0x1AB908u, {o + 0xCu});
    g.st32(o + 0x54u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001ab868

// ===== 0x1AB8B0 DeletingDtor_69B6D8 (was 001ab8b0_DeletingDtor_69B6D8.cpp) =====
// 0x1AB8B0 DeletingDtor_69B6D8(obj, flags): obj's vtable (+0) = 0x69B6D8, then frees obj (0x2022E0) when bit 0 of
// flags is set.
#include "ps2x_decomp.h"
namespace fn_001ab8b0 {
PS2X_DECOMP(0x1AB8B0, DeletingDtor_69B6D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), 0x69B6D8u);
    setReg(ctx, 2, 0x69B6D8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001ab8b0

// ===== 0x1AB8E0 Return0_1AB8E0 (was 001ab8e0_Return0_1AB8E0.cpp) =====
// 0x1AB8E0 Return0_1AB8E0(): returns 0 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001ab8e0 {
PS2X_DECOMP(0x1AB8E0, Return0_1AB8E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0u);
}
} // namespace fn_001ab8e0

// ===== 0x1AB8E8 Clear3_1AB8E8 (was 001ab8e8_Clear3_1AB8E8.cpp) =====
// 0x1AB8E8 Clear3_1AB8E8(obj): clears the words at obj +0, +4 and +8 and returns obj.
#include "ps2x_decomp.h"
namespace fn_001ab8e8 {
PS2X_DECOMP(0x1AB8E8, Clear3_1AB8E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0u);
    g.st32(obj + 4u, 0u);
    g.st32(obj + 8u, 0u);
    ret(ctx, obj);
}
} // namespace fn_001ab8e8

// ===== 0x1AB908 ClearField40_RetObj (was 001ab908_ClearField40_RetObj.cpp) =====
// 0x1AB908 ClearField40_RetObj(obj): obj+0x40 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001ab908 {
PS2X_DECOMP(0x1AB908, ClearField40_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x40, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001ab908

// ===== 0x1AB918 FollowPath_1AB918 (was 001ab918_FollowPath_1AB918.cpp) =====
// 0x1AB918 FollowPath_1AB918(obj, mover): steers the mover along the object's path (+0x60, point count at +0x1060,
// next point +0x1080, active flag +0x1078). With no active path or no points it zeroes the mover's direction
// (+0x20) and returns 1. Past the last point it aims at the last one (0x1ABFC8) and returns 1 once within 1.0 of it,
// else 0. Otherwise it moves on to the next point when the mover's +0x54 is 1 or it has reached the current one
// (0x1A4F68 with radius 0.5), aims at the point before +0x1080 and returns 0. Aiming writes point - position to +0x20
// and normalises it (0x1190B0 dot product, square root; a zero length leaves it scaled by that length).
// The function list runs this entry on into the next functions; only this first function is written here.
// to - position into out, copied through the temporary into the direction; a3 / t0 keep the copied words
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ab918 {
PS2X_DECOMP(0x1AB918, FollowPath_1AB918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), mover = arg(ctx, 1);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0xA0u), q[0]);
        g.st64(f.at(0xA8u), q[1]);
        g.st64(f.at(0x90u), q[2]);
        g.st64(f.at(0x98u), q[3]);
        g.st64(f.at(0x80u), q[4]);
        g.st64(f.at(0x88u), q[5]);
        g.st64(f.at(0x70u), reg64(ctx, 31));
    }
    const uint32_t point = f.at(0x0u), work = f.at(0x10u), diff = f.at(0x20u), diff2 = f.at(0x30u);
    const uint32_t dir = mover + 0x20u, path = obj + 0x60u;
    auto copy3 = [&](uint32_t to, uint32_t from)
    {
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(to + k, g.ld32(from + k));
    };
    auto stop = [&]()
    {
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(point + k, 0);
        copy3(dir, point);
        ret(ctx, 1);
    };
    auto aimFrom = [&](uint32_t target, uint32_t out, uint32_t temp)
    {
        g.stf(out + 0u, FPU_SUB_S(g.ldf(target + 0u), g.ldf(mover + 0u)));
        g.stf(out + 4u, FPU_SUB_S(g.ldf(target + 4u), g.ldf(mover + 4u)));
        g.stf(out + 8u, FPU_SUB_S(g.ldf(target + 8u), g.ldf(mover + 8u)));
        copy3(temp, out);
        copy3(dir, temp);
        setReg64(ctx, 7, (static_cast<uint64_t>(g.ld32(temp + 4u)) << 32) | g.ld32(temp + 0u));
        setReg(ctx, 8, g.ld32(temp + 8u));
    };
    auto normalise = [&]()
    {
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        const float length = FPU_SQRT_S(ctx->f[0]);
        float scale = length;
        if (setCC(ctx, FPU_C_LT_S(0.0f, length)))
            scale = FPU_DIV_S(1.0f, length);
        const float x = FPU_MUL_S(g.ldf(dir + 0u), scale);
        const float y = FPU_MUL_S(g.ldf(dir + 4u), scale);
        const float z = FPU_MUL_S(g.ldf(dir + 8u), scale);
        g.stf(dir + 0u, x);
        g.stf(dir + 4u, y);
        g.stf(dir + 8u, z);
        ctx->f[0] = x;
    };
    if (g.ld32(obj + 0x1078u) == 0)
    {
        stop();
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(path + 0x1000u));
    if (count <= 0)
    {
        stop();
        return;
    }
    const int32_t index = static_cast<int32_t>(g.ld32(obj + 0x1080u));
    if (!(index < count))
    {
        copy3(point, call(rdram, ctx, runtime, 0x1ABFC8u, {path, static_cast<uint32_t>(count - 1)}));
        aimFrom(point, diff, work);
        normalise();
        copy3(work, point);
        g.stf(work + 0u, FPU_SUB_S(g.ldf(work + 0u), g.ldf(mover + 0u)));
        g.stf(work + 4u, FPU_SUB_S(g.ldf(work + 4u), g.ldf(mover + 4u)));
        g.stf(work + 8u, FPU_SUB_S(g.ldf(work + 8u), g.ldf(mover + 8u)));
        const float x = g.ldf(work + 0u), y = g.ldf(work + 4u), z = g.ldf(work + 8u);
        ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        ret(ctx, setCC(ctx, FPU_C_LT_S(ctx->f[0], 1.0f)) ? 1u : 0u);
        return;
    }
    copy3(point, call(rdram, ctx, runtime, 0x1ABFC8u, {path, static_cast<uint32_t>(index)}));
    setReg(ctx, 6, g.ld32(point + 8u)); // a2 keeps the point's last word
    bool advance = true;
    if (g.ld32(mover + 0x54u) != 1)
    {
        ctx->f[12] = 0.5f;
        advance = call(rdram, ctx, runtime, 0x1A4F68u, {mover, point}) != 0;
    }
    if (advance)
        g.st32(obj + 0x1080u, g.ld32(obj + 0x1080u) + 1u);
    copy3(work, call(rdram, ctx, runtime, 0x1ABFC8u, {path, g.ld32(obj + 0x1080u) - 1u}));
    aimFrom(work, diff2, diff);
    normalise();
    ret(ctx, 0);
}
} // namespace fn_001ab918

// ===== 0x1ABCA8 NearestOnPath_1ABCA8 (was 001abca8_NearestOnPath_1ABCA8.cpp) =====
// 0x1ABCA8 NearestOnPath_1ABCA8(out, obj, point, index, t0 = best*, t1 = near*): returns (in out) the point on the
// path segment from point index-1 to point index (0x1ABFC8 on the path at obj +0x60; only when index-1 is a real
// segment, i.e. index >= 1 and index-1 < count-1) nearest to the given point, else (0, 0, 0). The segment parameter
// is clamped to 0 .. 1 and never goes below *best, which it updates; *near is set to 1 when it reaches 0.85 (it is
// cleared first). The vectors are built through stack temporaries as the original does.
// The function list runs this entry on into the next functions; only this first function is written here.
// dst = a op b, component by component
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001abca8 {
PS2X_DECOMP(0x1ABCA8, NearestOnPath_1ABCA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1), point = arg(ctx, 2), index = arg(ctx, 3);
    const uint32_t best = static_cast<uint32_t>(reg64(ctx, 8)), nearFlag = static_cast<uint32_t>(reg64(ctx, 9));
    Frame f(ctx, 0x100);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t slots[8] = {0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x70u), reg64(ctx, 31));
    }
    const uint32_t result = f.at(0x0u), from = f.at(0x10u), to = f.at(0x20u), along = f.at(0x30u);
    const uint32_t t40 = f.at(0x40u), t50 = f.at(0x50u), t60 = f.at(0x60u);
    auto copy3 = [&](uint32_t dst, uint32_t src)
    {
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(dst + k, g.ld32(src + k));
    };
    auto sub3 = [&](uint32_t dst, uint32_t a, uint32_t b)
    {
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(dst + k, FPU_SUB_S(g.ldf(a + k), g.ldf(b + k)));
    };
    g.st32(result + 0x8u, 0);
    g.st32(result + 0x4u, 0);
    g.st32(result + 0x0u, 0);
    g.st32(nearFlag, 0);
    const uint32_t path = obj + 0x60u;
    uint32_t segment = index - 1u;
    while (segment < index && segment < g.ld32(path + 0x1000u) - 1u)
    {
        copy3(from, call(rdram, ctx, runtime, 0x1ABFC8u, {path, segment}));
        ++segment;
        setReg(ctx, 6, g.ld32(from + 8u)); // a2 keeps the first point's last word
        copy3(to, call(rdram, ctx, runtime, 0x1ABFC8u, {path, segment}));
        sub3(t40, to, from);
        copy3(along, t40);
        sub3(t50, point, from);
        copy3(t40, t50);
        const float dx = g.ldf(along + 0u), dy = g.ldf(along + 4u), dz = g.ldf(along + 8u);
        const float ex = g.ldf(t40 + 0u), ey = g.ldf(t40 + 4u), ez = g.ldf(t40 + 8u);
        const float length2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
        const float dot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ex, dx), FPU_MUL_S(ey, dy)), FPU_MUL_S(ez, dz));
        float t = FPU_DIV_S(dot, length2);
        if (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
            t = 0.0f;
        else if (setCC(ctx, FPU_C_LT_S(1.0f, t)))
            t = 1.0f;
        if (setCC(ctx, FPU_C_LT_S(g.ldf(best), t)))
            g.stf(best, t);
        else
            t = g.ldf(best);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t60 + k, FPU_MUL_S(g.ldf(along + k), t));
        copy3(t50, t60);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t60 + k, FPU_ADD_S(g.ldf(from + k), g.ldf(t50 + k)));
        copy3(t40, t60);
        ctx->f[0] = 0.85f;
        copy3(result, t40);
        if (setCC(ctx, FPU_C_LE_S(asFloat(0x3F59999Au), t)))
            g.st32(nearFlag, 1);
    }
    copy3(out, result);
    ret(ctx, out);
}
} // namespace fn_001abca8

// ===== 0x1ABFC8 Index16_1ABFC8 (was 001abfc8_Index16_1ABFC8.cpp) =====
// 0x1ABFC8 Index16_1ABFC8(base, i): base + i * 16.
#include "ps2x_decomp.h"
namespace fn_001abfc8 {
PS2X_DECOMP(0x1ABFC8, Index16_1ABFC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, arg(ctx, 0) + (arg(ctx, 1) << 4));
}
} // namespace fn_001abfc8

// ===== 0x1ABFE0 GetFloat107C_1ABFE0 (was 001abfe0_GetFloat107C_1ABFE0.cpp) =====
// 0x1ABFE0 GetFloat107C_1ABFE0(obj): returns the float at obj +0x107C in f0. (funcs2 starts it 2 words early, a dead tail.)
#include "ps2x_decomp.h"
namespace fn_001abfe0 {
PS2X_DECOMP(0x1ABFE0, GetFloat107C_1ABFE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = g.ldf(arg(ctx, 0) + 0x107Cu);
    retVoid(ctx);
}
} // namespace fn_001abfe0

// ===== 0x1ABFE8 Init69B760 (was 001abfe8_Init69B760.cpp) =====
// 0x1ABFE8 Init69B760(obj): 0x1AB868(obj), obj+0 = 0x69B760 (vtable), 0x1A7320(obj + 0x60), then obj+0x1070, +0x1078,
// +0x107C, +0x1080 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001abfe8 {
PS2X_DECOMP(0x1ABFE8, Init69B760, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x1AB868u);
    g.st32(o, 0x69B760u);
    call(rdram, ctx, runtime, 0x1A7320u, {o + 0x60u});
    g.st32(o + 0x1070u, 0);
    g.st32(o + 0x1078u, 0);
    g.st32(o + 0x107Cu, 0);
    g.st32(o + 0x1080u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001abfe8

// ===== 0x1AC038 Dtor_69B760 (was 001ac038_Dtor_69B760.cpp) =====
// 0x1AC038 Dtor_69B760(obj): obj's vtable (+0) = 0x69B760, then 0x1AB8B0(obj) (the base destructor).
#include "ps2x_decomp.h"
namespace fn_001ac038 {
PS2X_DECOMP(0x1AC038, Dtor_69B760, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), 0x69B760u);
    call(rdram, ctx, runtime, 0x1AB8B0u);
    retVoid(ctx);
}
} // namespace fn_001ac038

// ===== 0x1AC060 ResetPath_1AC060 (was 001ac060_ResetPath_1AC060.cpp) =====
// 0x1AC060 ResetPath_1AC060(path, owner): +4 = owner, its method +0x50/+0x54, +0x1070/+0x107C = 0 and
// +0x1074/+0x1078/+0x1080 = 1; empties the float list at +0xC (count +0x4C) and fills it with sixteen 1.0s.
#include "ps2x_decomp.h"
namespace fn_001ac060 {
PS2X_DECOMP(0x1AC060, ResetPath_1AC060, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    g.st32(path + 4u, arg(ctx, 1));
    const uint32_t vt = g.ld32(path);
    call(rdram, ctx, runtime, g.ld32(vt + 0x54u), {path + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u)))});
    g.st32(path + 0x1070u, 0);
    g.st32(path + 0x1078u, 1);
    g.st32(path + 0x1080u, 1);
    g.st32(path + 0x1074u, 1);
    g.st32(path + 0x107Cu, 0);
    const uint32_t list = path + 0xCu;
    for (uint32_t i = 0; i < g.ld32(list + 0x40u); ++i)
        g.st32(list + i * 4u, 0);
    g.st32(list + 0x40u, 0);
    uint32_t slot = 0;
    for (uint32_t k = 0; k < 16; ++k)
    {
        const uint32_t n = g.ld32(path + 0x4Cu);
        slot = list + n * 4u;
        g.stf(slot, 1.0f);
        g.st32(path + 0x4Cu, n + 1u);
        setReg(ctx, 3, n + 1u);
    }
    ctx->f[0] = 1.0f;
    setReg(ctx, 4, 0xFFFFFFFFu);
    setReg(ctx, 5, list);
    ret(ctx, slot);
}
} // namespace fn_001ac060

// ===== 0x1AC118 NearestOnPath_1AC118 (was 001ac118_NearestOnPath_1AC118.cpp) =====
// 0x1AC118 NearestOnPath_1AC118(out, path, point): NearestOnPath_1AC208(out, path, point, path+0x1074, path+0x1070,
// a scratch area on the stack) and returns out.
#include "ps2x_decomp.h"
namespace fn_001ac118 {
PS2X_DECOMP(0x1AC118, NearestOnPath_1AC118, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint64_t out = reg64(ctx, 4);
    const uint32_t path = arg(ctx, 1);
    setReg(ctx, 7, path + 0x1074u);
    setReg(ctx, 8, path + 0x1070u);
    setReg64(ctx, 16, out);
    setReg(ctx, 9, frame.at(0u));
    call(rdram, ctx, runtime, 0x1AC208u, {}); // NearestOnPath_1AC208(out, path, point, path+0x1074, path+0x1070, sp)
    setReg64(ctx, 2, out);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    retVoid(ctx);
}
} // namespace fn_001ac118

// ===== 0x1AC150 RefillPoints_1AC150 (was 001ac150_RefillPoints_1AC150.cpp) =====
// 0x1AC150 RefillPoints_1AC150(self): the point list at self +0x60 (16-byte slots, count at self +0x1060) is first
// overwritten slot by slot with the 12 bytes that happen to be at the bottom of its stack frame (the game copies
// an uninitialised local), and emptied; then every node of the list at [self +4] +0xC (next at +4) adds its
// point (node +0x10, 12 bytes) as a new slot.
#include "ps2x_decomp.h"
namespace fn_001ac150 {
PS2X_DECOMP(0x1AC150, RefillPoints_1AC150, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const uint32_t points = self + 0x60u;
    const uint32_t countAt = self + 0x1060u;
    const Frame frame(ctx, 0x10);
    const uint32_t local = frame.at(0u);
    setReg(ctx, 6, points);
    setReg(ctx, 2, g.ld32(countAt));
    uint32_t i = 0;
    if (g.ld32(countAt) != 0u)
    {
        do
        {
            const uint64_t xy = g.ldu64(local);
            const uint32_t z = g.ld32(local + 8u);
            setReg(ctx, 7, z);
            g.stu64(points + 16u * i, xy);
            ++i;
            g.st32(points + 16u * i - 8u, z);
        } while (i < g.ld32(countAt));
        setReg(ctx, 2, 0u);
    }
    setReg(ctx, 5, i);
    g.st32(countAt, 0u);
    setReg(ctx, 2, g.ld32(self + 4u));
    uint32_t node = g.ld32(g.ld32(self + 4u) + 0xCu);
    setReg(ctx, 5, node);
    if (node == 0u)
        return retVoid(ctx);
    setReg(ctx, 6, points);
    do
    {
        const uint32_t count = g.ld32(countAt);
        g.stu64(local, g.ldu64(node + 0x10u));
        g.st32(local + 8u, g.ld32(node + 0x18u));
        const uint32_t slot = (count << 4) + points;
        setReg(ctx, 3, slot);
        g.st32(countAt, count + 1u);
        const uint64_t xy = g.ldu64(local);
        const uint32_t z = g.ld32(local + 8u);
        setReg64(ctx, 2, xy);
        setReg(ctx, 7, z);
        g.stu64(slot, xy);
        g.st32(slot + 8u, z);
        node = g.ld32(node + 4u);
        setReg(ctx, 5, node);
    } while (node != 0u);
    retVoid(ctx);
}
} // namespace fn_001ac150

// ===== 0x1AC208 NearestOnPath_1AC208 (was 001ac208_NearestOnPath_1AC208.cpp) =====
// 0x1AC208 NearestOnPath_1AC208(out, path, pos): for each segment 1 .. count-1 (count at +0x1060) asks
// 0x1ABCA8(&point, path, pos, i, &t, &u) for the point nearest to pos and keeps the closest (squared distance
// below 1e9). Copies the kept point (12 bytes; left as the stack had it when none was kept) to out and returns out.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ac208 {
PS2X_DECOMP(0x1AC208, NearestOnPath_1AC208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), path = arg(ctx, 1), pos = arg(ctx, 2);
    Frame f(ctx, 0xC0);
    g.st64(f.at(0x50u), reg64(ctx, 31)); // the prologue's saves, which 0x1ABCA8 sees next to t and u
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t at[5] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    g.stf(f.at(0xB0u), ctx->f[20]);
    const uint32_t best = f.at(0), point = f.at(0x10u), diff = f.at(0x30u), copy = f.at(0x20u);
    float bestDist = asFloat(0x4E6E6B28u);
    if (g.ld32(path + 0x1060u) - 1u != 0)
    {
        uint32_t i = 1;
        do
        {
            g.st32(f.at(0x40u), 0);
            call(rdram, ctx, runtime, 0x1ABCA8u, {point, path, pos, i, f.at(0x40u), f.at(0x44u)});
            g.stf(diff, FPU_SUB_S(g.ldf(point), g.ldf(pos)));
            g.stf(diff + 4u, FPU_SUB_S(g.ldf(point + 4u), g.ldf(pos + 4u)));
            g.stf(diff + 8u, FPU_SUB_S(g.ldf(point + 8u), g.ldf(pos + 8u)));
            g.st64(copy, g.ld64(diff));
            g.st32(copy + 8u, g.ld32(diff + 8u));
            const float dx = g.ldf(copy), dy = g.ldf(copy + 4u), dz = g.ldf(copy + 8u);
            const float dz2 = FPU_MUL_S(dz, dz);
            const float dist = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), dz2);
            ctx->f[0] = dz2;
            ctx->f[1] = dist;
            if (FPU_C_OLT_S(dist, bestDist))
            {
                g.st64(best, g.ld64(point));
                g.st32(best + 8u, g.ld32(point + 8u));
                bestDist = dist;
            }
            ++i;
        } while (!(g.ld32(path + 0x1060u) - 1u < i));
    }
    g.st64(out, g.ld64(best));
    g.st32(out + 8u, g.ld32(best + 8u));
    ret(ctx, out);
}
} // namespace fn_001ac208

// ===== 0x1AC388 SteerAround_1AC388 (was 001ac388_SteerAround_1AC388.cpp) =====
// 0x1AC388 SteerAround_1AC388(self, other, out, f12 speed, f13 radius): steering away from other's position:
// out = the flat way from other to self (+0..+8), normalized. Farther than 1.5 x radius: returns 0. Else returns 1
// with out scaled by 0.3, unless speed is below 0.0001 and self faces (+0x20, normalized) against out (dot below
// -0.5): then out is the way round, one of out's two flat perpendiculars (right when the cross of self's +0x30
// with out has y below 0, else left); both side points (other + perpendicular x radius) are walked to from other's
// spot in self's cell (+0x44, WalkCells_1A8198 through the cell table at 0x6F81B0) but the answers are not used.
// f0 is left as the game leaves it.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ac388 {
PS2X_DECOMP(0x1AC388, SteerAround_1AC388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), other = arg(ctx, 1), out = arg(ctx, 2);
    const float speed = ctx->f[12], radius = ctx->f[13];
    const Frame frame(ctx, 0x120);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(dst + o, g.ld32(src + o));
    };
    // v / |v| (by Dot3), or v x |v| when the length is 0
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), k));
    };
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(at(0x10) + o, FPU_SUB_S(g.ldf(self + o), g.ldf(other + o)));
    copy3(at(0), at(0x10));
    copy3(out, at(0));
    g.st32(out + 4, 0);
    const float x = g.ldf(out), z = g.ldf(out + 8);
    const float flatDist = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), g.ldf(out + 4)), FPU_MUL_S(z, z)));
    normalize(out);
    const float reach = FPU_MUL_S(radius, 1.5f);
    if (!setCC(ctx, FPU_C_LT_S(flatDist, reach)))
    {
        ctx->f[0] = reach;
        ret(ctx, 0);
        return;
    }
    const uint32_t facing = at(0);
    copy3(facing, self + 0x20);
    normalize(facing);
    auto backOff = [&]() {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(out + o, FPU_MUL_S(g.ldf(out + o), asFloat(0x3E99999Au))); // 0.3
        ctx->f[0] = g.ldf(out + 8);
        ret(ctx, 1);
    };
    if (!setCC(ctx, FPU_C_LT_S(speed, asFloat(0x38D1B717u)))) // 0.0001
    {
        backOff();
        return;
    }
    const float ox = g.ldf(out), oy = g.ldf(out + 4), oz = g.ldf(out + 8);
    const float facingDot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(facing), ox), FPU_MUL_S(g.ldf(facing + 4), oy)),
                                      FPU_MUL_S(g.ldf(facing + 8), oz));
    if (!setCC(ctx, FPU_C_LT_S(facingDot, -0.5f)))
    {
        backOff();
        return;
    }
    const uint32_t right = at(0x10), left = at(0x20), up = at(0x30), cross = at(0x40);
    g.stf(right, oz);
    g.stf(right + 4, oy);
    g.stf(right + 8, -ox);
    g.stf(left, -oz);
    g.stf(left + 4, oy);
    g.stf(left + 8, ox);
    copy3(up, self + 0x30);
    const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
    g.stf(cross + 8, FPU_SUB_S(FPU_MUL_S(ux, oy), FPU_MUL_S(uy, ox)));
    g.stf(cross + 4, FPU_SUB_S(FPU_MUL_S(uz, ox), FPU_MUL_S(ux, oz)));
    g.stf(cross, FPU_SUB_S(FPU_MUL_S(uy, oz), FPU_MUL_S(uz, oy)));
    // the two side points, other + each perpendicular x radius
    const uint32_t sideR = at(0x50), sideL = at(0x60), t70 = at(0x70), t80 = at(0x80);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(t70 + o, FPU_MUL_S(g.ldf(right + o), radius));
    copy3(sideL, t70);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(t70 + o, FPU_ADD_S(g.ldf(other + o), g.ldf(sideL + o)));
    copy3(sideR, t70);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(t80 + o, FPU_MUL_S(g.ldf(left + o), radius));
    copy3(t70, t80);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(t80 + o, FPU_ADD_S(g.ldf(other + o), g.ldf(t70 + o)));
    copy3(sideL, t80);
    const uint32_t table = 0x6F81B0u, index = g.ld16(self + 0x44);
    copy3(t70, other);
    const uint32_t cells = g.ld32(table + 8);
    const uint32_t cell = cells != 0 && index < g.ld32(table + 4) ? cells + index * 0x30 : 0u;
    call(rdram, ctx, runtime, 0x1A8198u, {table, t70, cell, sideR, at(0x90)});
    call(rdram, ctx, runtime, 0x1A8198u, {table, t70, cell, sideL, at(0x90)});
    ctx->f[0] = 0.0f;
    copy3(out, setCC(ctx, FPU_C_LT_S(g.ldf(cross + 4), 0.0f)) ? right : left);
    ret(ctx, 1);
}
} // namespace fn_001ac388
