// Hand-written game functions 0x102530 to 0x106928 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x102530 GetFloatOf198
//   0x102540 GetFloat4Of19C
//   0x102578 GetCurrentFloatC
//   0x102598 Forward_102598
//   0x1025B8 Forward_1025B8
//   0x1025D8 SetField210_1025D8
//   0x1025E0 StaticConstructors_1025E0
//   0x102600 AttachParts_102600
//   0x102890 RemovePairFromSlot
//   0x1029C8 ClearIds_1029C8
//   0x102B50 SyncStateSounds_102B50
//   0x102D98 NewPool_102D98
//   0x102E60 FreeListNode
//   0x102F10 FindInList8
//   0x102F40 GetPart40IfListed
//   0x102FA0 GetRecordOrIdentity
//   0x103090 GetScaledValueIfListed_103090
//   0x1030F0 UseIfListed_1030F0
//   0x103150 RemoveId274IfListed
//   0x1031B0 CheckListed338280
//   0x103208 IsListed338280
//   0x103250 Register_103250
//   0x103380 AddRecord60Item
//   0x103430 GetRecord60Word58
//   0x103448 GetRecord60Word28
//   0x103480 OrRecord60Half48
//   0x1034B0 RemoveRecord60Item
//   0x103540 RemoveAll_103540
//   0x1035B8 StopSounds_1035B8
//   0x1036D8 AddAll_1036D8
//   0x103750 RemoveAllIds_103750
//   0x1037E8 RemoveId274
//   0x103880 RemoveId21C
//   0x103918 PlaySound_103918
//   0x103A00 Destruct_103A00
//   0x103B68 Reset_103B68
//   0x103CB8 ReadRecords_103CB8
//   0x103E60 OnMessage_103E60
//   0x104148 FileStatics_104148
//   0x1041C8 DoNothing_1041C8
//   0x1041D0 New104218_1041D0
//   0x104218 Construct_104218
//   0x1042E0 InitFileStatics_1042E0
//   0x104300 StaticDestructors_104300
//   0x104320 Free_104320
//   0x104498 ApplyGroupMask
//   0x1045D0 AddAll_1045D0
//   0x104738 StretchLinks_104738
//   0x104D18 HandleContacts_104D18
//   0x105388 GetCapsule_105388
//   0x105560 DoNothing_105560
//   0x105568 ClearSix_RetObj
//   0x105588 InitTable_105588
//   0x1055F0 SetBuffer_1055F0
//   0x105650 AddItem_105650
//   0x105820 AdvanceField10By12
//   0x105838 ClearFields28And10
//   0x105848 SetHeld24_105848
//   0x1058A0 SetActive_1058A0
//   0x105900 ReleaseAll_105900
//   0x105A10 FindItemById60
//   0x105A80 Place_105A80
//   0x105B28 CallDoNothing_105B28
//   0x105B48 BlendMorphTargets_105B48
//   0x106178 StepEffect_106178
//   0x1062F0 ReleaseObjectData_1062F0
//   0x1063B8 Init10Slots
//   0x106448 ResetState4B4
//   0x106478 CallIfBit0_106478
//   0x1064A0 AddEntry_1064A0
//   0x106598 SplitName_106598
//   0x106690 FindEntry_106690
//   0x106760 FindEntry78ByName
//   0x106820 SelectByName_106820
//   0x106928 SetField4B4_106928

// ===== 0x102530 GetFloatOf198 (was 00102530_GetFloatOf198.cpp) =====
// 0x102530 GetFloatOf198(obj): the float at +4 of what obj's +0x198 points to (in f0).
#include "ps2x_decomp.h"
namespace fn_00102530 {
PS2X_DECOMP(0x102530, GetFloatOf198, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    fret(ctx, g.ldf(g.ld32(arg(ctx, 0) + 0x198) + 4));
}
} // namespace fn_00102530

// ===== 0x102540 GetFloat4Of19C (was 00102540_GetFloat4Of19C.cpp) =====
// 0x102540 GetFloat4Of19C(obj): the float +4 of obj->+0x19C (f0, returns obj->+0x19C) when obj+0xF0 and obj+0x2A4 are
// set, else 0.0 (returns 0).
#include "ps2x_decomp.h"
namespace fn_00102540 {
PS2X_DECOMP(0x102540, GetFloat4Of19C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0xF0) == 0 || g.ld32(obj + 0x2A4) == 0)
    {
        ctx->f[0] = 0.0f;
        return ret(ctx, 0);
    }
    const uint32_t p = g.ld32(obj + 0x19C);
    ctx->f[0] = g.ldf(p + 4);
    ret(ctx, p);
}
} // namespace fn_00102540

// ===== 0x102578 GetCurrentFloatC (was 00102578_GetCurrentFloatC.cpp) =====
// 0x102578 GetCurrentFloatC(obj): p = *(obj->+0x198); the float p->+0xC, or 0.0 when p is 0 (f0). Returns p.
#include "ps2x_decomp.h"
namespace fn_00102578 {
PS2X_DECOMP(0x102578, GetCurrentFloatC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(g.ld32(arg(ctx, 0) + 0x198));
    ctx->f[0] = p != 0 ? g.ldf(p + 0xC) : 0.0f;
    ret(ctx, p);
}
} // namespace fn_00102578

// ===== 0x102598 Forward_102598 (was 00102598_Forward_102598.cpp) =====
// 0x102598 Forward_102598(obj): returns func_275930 (0x275930)(obj->+0x198)
#include "ps2x_decomp.h"
namespace fn_00102598 {
PS2X_DECOMP(0x102598, Forward_102598, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x275930u, {g.ld32(arg(ctx, 0) + 0x198)});
    retVoid(ctx);
}
} // namespace fn_00102598

// ===== 0x1025B8 Forward_1025B8 (was 001025b8_Forward_1025B8.cpp) =====
// 0x1025B8 Forward_1025B8(obj): returns func_275740 (0x275740)(obj->+0x198)
#include "ps2x_decomp.h"
namespace fn_001025b8 {
PS2X_DECOMP(0x1025B8, Forward_1025B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x275740u, {g.ld32(arg(ctx, 0) + 0x198)});
    retVoid(ctx);
}
} // namespace fn_001025b8

// ===== 0x1025D8 SetField210_1025D8 (was 001025d8_SetField210_1025D8.cpp) =====
// 0x1025D8 SetField210_1025D8(obj, value): the word at +0x210 of the object = value.
#include "ps2x_decomp.h"
namespace fn_001025d8 {
PS2X_DECOMP(0x1025D8, SetField210_1025D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x210, value);
    retVoid(ctx);
}
} // namespace fn_001025d8

// ===== 0x1025E0 StaticConstructors_1025E0 (was 001025e0_StaticConstructors_1025E0.cpp) =====
// 0x1025E0 StaticConstructors_1025E0(): runs the static constructors of one source file: func_1016E0 (0x1016E0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001025e0 {
PS2X_DECOMP(0x1025E0, StaticConstructors_1025E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1016E0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001025e0

// ===== 0x102600 AttachParts_102600 (was 00102600_AttachParts_102600.cpp) =====
// 0x102600 AttachParts_102600(obj, rec): the name rec->+0x664 up to its '.' (func_3126DC (0x3126DC), else all of it,
// func_312AE0 (0x312AE0)) is looked for among the rec->+0x660 parts (0x44 bytes each: name, then id at +0x40) whose
// func_165748 (0x165748)(*0x338668, id, 0) is 3 (func_312DE0 (0x312DE0)(name, part, len) = 0); then every other part
// with an
// id is joined to it (func_1657E0 (0x1657E0)(*0x338668, id, found)); when func_165760 (0x165760) says the part is
// there,
// the method +0x34/+0xA8 fills a place, func_165AB8 (0x165AB8)(*0x338668, id, obj->+0xC, place, 5, 0) with +0xC =
// 0x103150 gives a list whose +0x20 entries go to obj+0x274[+0x28C++], and the part is done when func_1657A8
// (0x1657A8)
// matches that count; else, unless func_165748 says 4, the handle func_101BA0 (0x101BA0)(obj, func_313F10
// (0x313F10)(buf,
// 0x689590, part)) gets func_103380 (0x103380)(obj, handle, id, 0) when it is not -1; returns 0
#include "ps2x_decomp.h"
namespace fn_00102600 {
PS2X_DECOMP(0x102600, AttachParts_102600, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), rec = arg(ctx, 1);
    const Frame frame(ctx, 0x110);
    const uint32_t buf = frame.at(0), place = frame.at(0x40);
    const uint32_t finder = 0x338668u;
    uint32_t found = 0;
    const uint32_t dot = call(rdram, ctx, runtime, 0x3126DCu, {g.ld32(rec + 0x664), 0x2E});
    uint32_t len = 0;
    if (dot != 0)
        len = dot - g.ld32(rec + 0x664);
    else
        len = call(rdram, ctx, runtime, 0x312AE0u, {g.ld32(rec + 0x664)});
    for (uint32_t i = 0; i < g.ld32(rec + 0x660); ++i)
    {
        const uint32_t part = rec + 0x44 * i;
        if (call(rdram, ctx, runtime, 0x165748u, {g.ld32(finder), g.ld32(part + 0x40), 0}) != 3)
            continue;
        if (call(rdram, ctx, runtime, 0x312DE0u, {g.ld32(rec + 0x664), part, len}) == 0)
        {
            found = g.ld32(part + 0x40);
            break;
        }
    }
    if (g.ld32(rec + 0x660) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(0x60), obj + 4);
    for (uint32_t i = 0; i < g.ld32(rec + 0x660); ++i)
    {
        const uint32_t part = rec + 0x44 * i, id = g.ld32(part + 0x40);
        if (id == found || id == 0)
            continue;
        if (found != 0)
            call(rdram, ctx, runtime, 0x1657E0u, {g.ld32(finder), id, found});
        if (call(rdram, ctx, runtime, 0x165760u, {g.ld32(finder), id}) != 0)
        {
            const uint32_t vtable = g.ld32(obj + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
            const uint32_t method = g.ld32(vtable + 0xAC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {obj + delta, place});
            g.st32(frame.at(0x4C), 0x103150u);
            const uint32_t list = call(rdram, ctx, runtime, 0x165AB8u,
                                       {g.ld32(finder), id, g.ld32(g.ld32(frame.at(0x60)) + 8), place, 5, 0});
            for (uint32_t k = 0; k < g.ld32(list + 0x20); ++k)
            {
                const uint32_t n = g.ld32(obj + 0x28C);
                g.st32(obj + 0x274 + 4 * n, g.ld32(list + 4 * k));
                g.st32(obj + 0x28C, n + 1);
            }
            if (g.ld32(list + 0x20) == call(rdram, ctx, runtime, 0x1657A8u, {g.ld32(finder), id}))
                continue;
        }
        if (call(rdram, ctx, runtime, 0x165748u, {g.ld32(finder), id, 0}) == 4)
            continue;
        call(rdram, ctx, runtime, 0x313F10u, {buf, 0x689590u, part});
        const uint32_t handle = call(rdram, ctx, runtime, 0x101BA0u, {obj, buf});
        if (handle != 0xFFFFFFFFu)
            call(rdram, ctx, runtime, 0x103380u, {obj, handle, id, 0});
    }
    ret(ctx, 0);
}
} // namespace fn_00102600

// ===== 0x102890 RemovePairFromSlot (was 00102890_RemovePairFromSlot.cpp) =====
// 0x102890 RemovePairFromSlot(obj, i, j, slot): slot -1 means obj->+0x1A0; in entry slot of the array
// obj->+0xD8 (0x60 bytes each: words at +0x28, halfwords at +0x48, count at +0x58) removes index max(i, j) and then
// min(i, j) (unsigned) by moving the last one into its place (only when the count is 2 or more), the count going down
// by one each time either way; returns the count left
#include "ps2x_decomp.h"
namespace fn_00102890 {
PS2X_DECOMP(0x102890, RemovePairFromSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t i = reg64(ctx, 5), j = reg64(ctx, 6);
    const uint64_t kNone = sext(0xFFFFFFFFu);
    uint64_t slot = reg64(ctx, 7);
    if (slot == kNone)
        slot = sext(g.ld32(obj + 0x1A0));
    const uint32_t first = static_cast<uint32_t>(j < i ? i : j), second = static_cast<uint32_t>(j < i ? j : i);
    uint32_t count = 0;
    for (int pass = 0; pass < 2; ++pass)
    {
        if (pass == 1 && slot == kNone)
            slot = sext(g.ld32(obj + 0x1A0));
        const uint32_t at = pass == 0 ? first : second;
        const uint32_t off = static_cast<uint32_t>(slot) * 0x60u;
        const uint32_t e = g.ld32(obj + 0xD8) + off;
        const uint32_t n = g.ld32(e + 0x58);
        if (n >= 2)
        {
            g.st32(e + 0x28 + at * 4, g.ld32(e + 0x28 + (n - 1) * 4));
            const uint32_t e2 = g.ld32(obj + 0xD8) + off;
            g.st16(e2 + 0x48 + at * 2, g.ld16(e2 + 0x48 + (n - 1) * 2));
        }
        const uint32_t e3 = g.ld32(obj + 0xD8) + off;
        count = g.ld32(e3 + 0x58) - 1;
        g.st32(e3 + 0x58, count);
    }
    ret(ctx, count);
}
} // namespace fn_00102890

// ===== 0x1029C8 ClearIds_1029C8 (was 001029c8_ClearIds_1029C8.cpp) =====
// 0x1029C8 ClearIds_1029C8(obj): takes obj's +0x28C ids at +0x274 out of the list *0x338668 (Remove_164248) and
// zeroes that count and +0x290. Of its +0x25C ids at +0x21C, the ones active there (IsActiveFlag34_1657E8 or
// GetCurrentSlotByte6_165828) are removed from the list and, after the walk, from obj (RemoveId21C_103880, from a
// list
// on the stack); the rest are reset (ResetNode_165AF8) and then removed from obj too, until none are left.
// Returns 0 (the count left).
#include "ps2x_decomp.h"
namespace fn_001029c8 {
PS2X_DECOMP(0x1029C8, ClearIds_1029C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t taken = frame.at(0); // the ids removed in the walk
    auto list = [&] { return g.ld32(0x338668u); };
    if (g.ld32(obj + 0x28C) != 0)
    {
        uint32_t i = 0;
        do
        {
            const uint32_t id = g.ld32(obj + 0x274 + 4 * i);
            ++i;
            call(rdram, ctx, runtime, 0x164248u, {list(), id});
        } while (i < g.ld32(obj + 0x28C));
    }
    g.st32(obj + 0x28C, 0);
    g.st32(obj + 0x290, 0);
    uint32_t count = 0;
    for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
    {
        const uint32_t at = obj + 0x21C + 4 * i;
        if (call(rdram, ctx, runtime, 0x1657E8u, {list(), g.ld32(at)}) != 0 ||
            call(rdram, ctx, runtime, 0x165828u, {list(), g.ld32(at)}) != 0)
        {
            ++count;
            call(rdram, ctx, runtime, 0x164248u, {list(), g.ld32(at)});
            g.st32(taken + 4 * (count - 1), g.ld32(at));
        }
    }
    for (uint32_t j = 0; j < count; ++j)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(taken + 4 * j)});
    if (g.ld32(obj + 0x25C) != 0)
    {
        uint32_t i = 0;
        do
        {
            const uint32_t id = g.ld32(obj + 0x21C + 4 * i);
            ++i;
            call(rdram, ctx, runtime, 0x165AF8u, {list(), id});
        } while (i < g.ld32(obj + 0x25C));
    }
    while (g.ld32(obj + 0x25C) != 0)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(obj + 0x21C)});
    ret(ctx, 0);
}
} // namespace fn_001029c8

// ===== 0x102B50 SyncStateSounds_102B50 (was 00102b50_SyncStateSounds_102B50.cpp) =====
// 0x102B50 SyncStateSounds_102B50(obj): keeps the sounds of the current state in step. The state's time
// (GetFloatOf198_102530 (0x102530)) is kept in +0x268; nothing more happens without sounds on (+0x290), or when the
// state
// (+0x198's first word) is still +0x264 and its time has not gone back. Otherwise each held sound id (+0x21C, +0x25C
// of
// them) still active or playing (func_1657E8 (0x1657E8), func_165828 (0x165828) on the manager at 0x338668) is
// removed
// (func_164248 (0x164248)), then dropped from the list (RemoveId21C_103880 (0x103880)). The new state is noted
// (+0x264),
// its entry +0x260 is +0x1A4 (or +0x1A0 when that is -1), method 0xA8 of the vtable +0x34 fills a request on the
// stack,
// and each sound of the entry (+0xD8 + entry * 0x60: count +0x58, ids +0x28, kinds +0x48) is started while fewer than
// 16
// are held (func_165AB8 (0x165AB8)(manager, id, +0xC, request, kind, 0)); the ones that started are held. Returns the
// entry's address (or +0x290 / 0 on the early ways out).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00102b50 {
PS2X_DECOMP(0x102B50, SyncStateSounds_102B50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t list = frame.at(0);
    call(rdram, ctx, runtime, 0x102530u, {obj});
    const float time = ctx->f[0];
    const bool same = g.ld32(obj + 0x264) == g.ld32(g.ld32(obj + 0x198));
    bool back = false;
    if (same)
    {
        ctx->f[0] = g.ldf(obj + 0x268);
        back = setCC(ctx, FPU_C_OLT_S(time, ctx->f[0]));
    }
    ctx->f[1] = time;
    g.stf(obj + 0x268, time);
    const uint32_t on = g.ld32(obj + 0x290);
    if (on == 0 || (same && !back))
    {
        ret(ctx, on);
        return;
    }
    uint32_t removed = 0;
    for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
    {
        const uint32_t held = obj + 0x21C + 4 * i;
        if (call(rdram, ctx, runtime, 0x1657E8u, {g.ld32(0x338668u), g.ld32(held)}) == 0 &&
            call(rdram, ctx, runtime, 0x165828u, {g.ld32(0x338668u), g.ld32(held)}) == 0)
            continue;
        ++removed;
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), g.ld32(held)});
        g.st32(list + 4 * (removed - 1), g.ld32(held));
    }
    for (uint32_t j = 0; j < removed; ++j)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(list + 4 * j)});
    g.st32(obj + 0x264, g.ld32(g.ld32(obj + 0x198)));
    const uint32_t wanted = g.ld32(obj + 0x1A4);
    g.st32(obj + 0x260, wanted == 0xFFFFFFFFu ? g.ld32(obj + 0x1A0) : wanted);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta, list});
    auto entryOf = [&]() { return g.ld32(obj + 0x260) * 0x60 + g.ld32(obj + 0xD8); };
    uint32_t entry = entryOf();
    const uint32_t manager = g.ld32(0x338668u);
    for (uint32_t k = 0; k < g.ld32(entry + 0x58); ++k)
    {
        if (g.ld32(obj + 0x25C) < 0x10)
        {
            const uint32_t kind = g.ld16(entry + 0x48 + 2 * k);
            const uint32_t sound = call(rdram, ctx, runtime, 0x165AB8u,
                                        {manager, g.ld32(entry + 0x28 + 4 * k), g.ld32(obj + 0xC), list, kind, 0});
            if (g.ld32(sound + 0x20) != 0)
            {
                const uint32_t n = g.ld32(obj + 0x25C);
                g.st32(obj + 0x21C + 4 * n, g.ld32(sound));
                g.st32(obj + 0x25C, n + 1);
            }
        }
        entry = entryOf();
    }
    ret(ctx, entry);
}
} // namespace fn_00102b50

// ===== 0x102D98 NewPool_102D98 (was 00102d98_NewPool_102D98.cpp) =====
// 0x102D98 NewPool_102D98(): a new 0x18-byte pool (func_2023C0 (0x2023C0)(0x18, 2)) {head 0, count 0, 0, 0,
// capacity 0x20, 0x20} with 0x20 new 12-byte nodes (func_2023C0(12, 2)) pushed on the front of its doubly linked list
// (prev at +8, next at +4); *0x338280 = the pool
#include "ps2x_decomp.h"
namespace fn_00102d98 {
PS2X_DECOMP(0x102D98, NewPool_102D98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = call(rdram, ctx, runtime, 0x2023C0u, {0x18, 2});
    g.st32(pool, 0);
    g.st32(pool + 0x14, 0x20);
    g.st32(pool + 4, 0);
    g.st32(pool + 8, 0);
    g.st32(pool + 0xC, 0);
    g.st32(pool + 0x10, 0x20);
    uint32_t count = 0;
    for (uint32_t i = 0;;)
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {12, 2});
        const uint32_t head = g.ld32(pool);
        g.st32(node + 4, 0);
        g.st32(node + 8, 0);
        if (head != 0)
            g.st32(head + 8, node);
        count = g.ld32(pool + 4) + 1;
        ++i;
        const uint32_t first = g.ld32(pool), cap = g.ld32(pool + 0x10);
        g.st32(node + 4, first);
        g.st32(pool, node);
        g.st32(pool + 4, count);
        g.st32(node + 8, 0);
        if (i >= cap)
            break;
    }
    g.st32(0x338280u, pool);
    ret(ctx, count);
}
} // namespace fn_00102d98

// ===== 0x102E60 FreeListNode (was 00102e60_FreeListNode.cpp) =====
// 0x102E60 FreeListNode(pool, key): n = FindInList8 (0x102F10)(pool, key); if found, takes it out of the
// used list pool->+8 (nodes {next +4, prev +8}; pool->+0xC count down) and puts it at the front of the free list
// pool->+0 (pool->+4 and +0x14 counts up); returns the new +4 count, or 0 when not found
#include "ps2x_decomp.h"
namespace fn_00102e60 {
PS2X_DECOMP(0x102E60, FreeListNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x102F10u);
    const uint64_t nWhole = reg64(ctx, 2);
    if (nWhole == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t n = static_cast<uint32_t>(nWhole);
    const uint32_t prev = g.ld32(n + 8);
    if (prev != 0)
        g.st32(prev + 4, g.ld32(n + 4));
    const uint32_t next = g.ld32(n + 4);
    if (next != 0)
        g.st32(next + 8, g.ld32(n + 8));
    if (sext(g.ld32(pool + 8)) == nWhole)
        g.st32(pool + 8, g.ld32(n + 4));
    g.st32(pool + 0xC, g.ld32(pool + 0xC) - 1);
    const uint32_t head = g.ld32(pool);
    if (head != 0)
        g.st32(head + 8, n);
    const uint32_t free = g.ld32(pool);
    g.st32(n + 8, 0);
    g.st32(n + 4, free);
    g.st32(pool, n);
    const uint32_t c1 = g.ld32(pool + 4) + 1, c2 = g.ld32(pool + 0x14) + 1;
    g.st32(pool + 4, c1);
    g.st32(pool + 0x14, c2);
    ret(ctx, c1);
}
} // namespace fn_00102e60

// ===== 0x102F10 FindInList8 (was 00102f10_FindInList8.cpp) =====
// 0x102F10 FindInList8(obj, key): the first node of the list at obj+8 (next at +4) whose +0 is key (whole register
// compared), or 0.
#include "ps2x_decomp.h"
namespace fn_00102f10 {
PS2X_DECOMP(0x102F10, FindInList8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t n = g.ld32(arg(ctx, 0) + 8); n != 0; n = g.ld32(n + 4))
        if (sext(g.ld32(n)) == reg64(ctx, 5))
            return ret(ctx, n);
    ret(ctx, 0);
}
} // namespace fn_00102f10

// ===== 0x102F40 GetPart40IfListed (was 00102f40_GetPart40IfListed.cpp) =====
// 0x102F40 GetPart40IfListed(x, key): when key is in the list at (*0x338280)->+8 (entries {key +0, next +4}, compared
// as
// whole 64-bit registers) and is not 0: returns GetPart40Matrix10 (0x13C3F8)(key, x) (whole registers); else returns
// the entry
// found, or 0
#include "ps2x_decomp.h"
namespace fn_00102f40 {
PS2X_DECOMP(0x102F40, GetPart40IfListed, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t xWhole = reg64(ctx, 4), key = reg64(ctx, 5);
    uint32_t found = 0;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == key)
        {
            found = e;
            break;
        }
    }
    if (found == 0 || key == 0)
    {
        ret(ctx, found);
        return;
    }
    setReg64(ctx, 4, key);
    setReg64(ctx, 5, xWhole);
    setReg64(ctx, 6, xWhole);
    call(rdram, ctx, runtime, 0x13C3F8u);
    retVoid(ctx);
}
} // namespace fn_00102f40

// ===== 0x102FA0 GetRecordOrIdentity (was 00102fa0_GetRecordOrIdentity.cpp) =====
// 0x102FA0 GetRecordOrIdentity(x, m, key): when key is in the list at (*0x338280)->+8 (entries {key +0,
// next +4}, compared as whole 64-bit registers) and is not 0: i = CallFindIndex16_101A20 (0x101A20)(key, x); i == -1
// (all 64 bits): m (4x4 floats) = the identity with bits 0x20003 set in the flags word m->+0xC (returns 0x20003, f0
// = 0.0); else returns GetRecord64 (0x101AF0)(key, i, m); not listed: returns the entry found, or 0
#include "ps2x_decomp.h"
namespace fn_00102fa0 {
PS2X_DECOMP(0x102FA0, GetRecordOrIdentity, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t xWhole = reg64(ctx, 4), mWhole = reg64(ctx, 5), key = reg64(ctx, 6);
    const uint32_t m = arg(ctx, 1);
    uint32_t found = 0;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == key)
        {
            found = e;
            break;
        }
    }
    if (found == 0 || key == 0)
    {
        ret(ctx, found);
        return;
    }
    setReg64(ctx, 4, key);
    setReg64(ctx, 5, xWhole);
    call(rdram, ctx, runtime, 0x101A20u);
    const uint64_t i = reg64(ctx, 2);
    if (i != ~0ull)
    {
        setReg64(ctx, 4, key);
        setReg64(ctx, 5, i);
        setReg64(ctx, 6, mWhole);
        call(rdram, ctx, runtime, 0x101AF0u);
        retVoid(ctx);
        return;
    }
    const float one = 1.0f, zero = 0.0f;
    g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
    g.stf(m + 0x00, one);
    g.stf(m + 0x30, zero);
    g.stf(m + 0x28, one);
    g.stf(m + 0x14, one);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + off, zero);
    ctx->f[0] = zero;
    ret(ctx, 0x20003u);
}
} // namespace fn_00102fa0

// ===== 0x103090 GetScaledValueIfListed_103090 (was 00103090_GetScaledValueIfListed_103090.cpp) =====
// 0x103090 GetScaledValueIfListed_103090(out, obj): when obj is in the list *0x338280's +8 (nodes: +0 the
// object, +4 the next), writes obj's +0x1C0 x +0x300 to out. Returns obj when listed, else 0.PS2RECOMP-QUIRK: float
// results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00103090 {
PS2X_DECOMP(0x103090, GetScaledValueIfListed_103090, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    uint32_t node = g.ld32(g.ld32(0x338280u) + 8);
    bool found = false;
    while (node != 0)
    {
        if (g.ld32(node) == obj)
        {
            found = true;
            break;
        }
        node = g.ld32(node + 4);
    }
    setReg(ctx, 3, node);
    if (!found || obj == 0) // (a node holding 0 counts as not listed)
    {
        ret(ctx, 0);
        return;
    }
    const float scale = g.ldf(obj + 0x300);
    ctx->f[1] = scale;
    ctx->f[0] = FPU_MUL_S(g.ldf(obj + 0x1C0), scale);
    g.stf(out, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_00103090

// ===== 0x1030F0 UseIfListed_1030F0 (was 001030f0_UseIfListed_1030F0.cpp) =====
// 0x1030F0 UseIfListed_1030F0(obj, key): when key is in the list at the word 0x338280 ->+8 (node +0 key, +4
// next) and is not 0, func_103880 (0x103880)(key, obj); else returns the node found (or 0)
#include "ps2x_decomp.h"
namespace fn_001030f0 {
PS2X_DECOMP(0x1030F0, UseIfListed_1030F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), key = reg64(ctx, 5);
    uint32_t found = 0;
    for (uint32_t node = g.ld32(g.ld32(0x338280u) + 8); node != 0; node = g.ld32(node + 4))
    {
        if (sext(g.ld32(node)) == key)
        {
            found = node;
            break;
        }
    }
    setReg(ctx, 2, found);
    if (found != 0 && key != 0)
    {
        setReg64(ctx, 4, key);
        setReg64(ctx, 5, obj);
        call(rdram, ctx, runtime, 0x103880u);
    }
    retVoid(ctx);
}
} // namespace fn_001030f0

// ===== 0x103150 RemoveId274IfListed (was 00103150_RemoveId274IfListed.cpp) =====
// 0x103150 RemoveId274IfListed(x, key): when key is in the list at (*0x338280)->+8 (entries {key +0, next +4},
// compared as
// whole 64-bit registers) and is not 0: returns RemoveId274 (0x1037E8)(key, x) (whole registers); else returns the
// entry
// found, or 0
#include "ps2x_decomp.h"
namespace fn_00103150 {
PS2X_DECOMP(0x103150, RemoveId274IfListed, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t xWhole = reg64(ctx, 4), key = reg64(ctx, 5);
    uint32_t found = 0;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == key)
        {
            found = e;
            break;
        }
    }
    if (found == 0 || key == 0)
    {
        ret(ctx, found);
        return;
    }
    setReg64(ctx, 4, key);
    setReg64(ctx, 5, xWhole);
    setReg64(ctx, 6, xWhole);
    call(rdram, ctx, runtime, 0x1037E8u);
    retVoid(ctx);
}
} // namespace fn_00103150

// ===== 0x1031B0 CheckListed338280 (was 001031b0_CheckListed338280.cpp) =====
// 0x1031B0 CheckListed338280(out, obj): looks for obj in the list at (*0x338280)->+8 (entries {obj +0,
// next +4}, compared as whole 64-bit registers); *out = 1, except *out = 0 when it is there, obj is not 0 and
// obj->+0x294 is not 0; returns obj->+0x294 when it read it, else 1
#include "ps2x_decomp.h"
namespace fn_001031b0 {
PS2X_DECOMP(0x1031B0, CheckListed338280, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const uint64_t obj64 = reg64(ctx, 5);
    bool found = false;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == obj64)
        {
            found = true;
            break;
        }
    }
    g.st32(out, 1);
    if (!found || obj64 == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t flag = g.ld32(obj + 0x294);
    if (flag != 0)
        g.st32(out, 0);
    ret(ctx, flag);
}
} // namespace fn_001031b0

// ===== 0x103208 IsListed338280 (was 00103208_IsListed338280.cpp) =====
// 0x103208 IsListed338280(key): walks the list at (*0x338280)->+8 (entries {key +0, next +4}, 0-ended)
// for one whose key is key (compared as whole 64-bit registers); returns 1 if found and key is not 0, else 0
#include "ps2x_decomp.h"
namespace fn_00103208 {
PS2X_DECOMP(0x103208, IsListed338280, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 4);
    bool found = false;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == key)
        {
            found = true;
            break;
        }
    }
    ret(ctx, found && key != 0 ? 1u : 0u);
}
} // namespace fn_00103208

// ===== 0x103250 Register_103250 (was 00103250_Register_103250.cpp) =====
// 0x103250 Register_103250(obj, desc): desc gets the six handlers 0x102F40, 0x102FA0, 0x103090, 0x1030F0,
// 0x103208 and 0x1031B0 (+0x18), +0x14 = 0 and +0x1C = obj; unless func_102F10 (0x102F10)(pool, obj) (pool =
// *0x338280)
// already has it, the first free node n (pool->+0, linked through +4 next and +8 previous) moves to the head of the
// used
// list (pool->+8, count +0xC), the free count +0x14 goes down and n->+0 = obj; returns the used count (or 102F10's
// answer / 0)
#include "ps2x_decomp.h"
namespace fn_00103250 {
PS2X_DECOMP(0x103250, Register_103250, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), desc = arg(ctx, 1);
    g.st32(desc + 0, 0x102F40u);
    g.st32(desc + 4, 0x102FA0u);
    g.st32(desc + 8, 0x103090u);
    g.st32(desc + 0xC, 0x1030F0u);
    g.st32(desc + 0x10, 0x103208u);
    g.st32(desc + 0x18, 0x1031B0u);
    g.st32(desc + 0x1C, obj);
    g.st32(desc + 0x14, 0);
    const uint32_t pool = g.ld32(0x338280u);
    const uint32_t found = call(rdram, ctx, runtime, 0x102F10u, {pool, obj});
    if (found != 0)
    {
        ret(ctx, found);
        return;
    }
    const uint32_t node = g.ld32(pool);
    if (node == 0)
    {
        ret(ctx, 0);
        return;
    }
    // off the free list
    if (g.ld32(node + 8) != 0)
        g.st32(g.ld32(node + 8) + 4, g.ld32(node + 4));
    if (g.ld32(node + 4) != 0)
        g.st32(g.ld32(node + 4) + 8, g.ld32(node + 8));
    if (g.ld32(pool) == node)
        g.st32(pool, g.ld32(node + 4));
    g.st32(pool + 4, g.ld32(pool + 4) - 1);
    // onto the head of the used list
    const uint32_t head = g.ld32(pool + 8);
    if (head != 0)
        g.st32(head + 8, node);
    g.st32(node + 8, 0);
    g.st32(node + 4, g.ld32(pool + 8));
    g.st32(pool + 8, node);
    const uint32_t used = g.ld32(pool + 0xC) + 1;
    g.st32(pool + 0xC, used);
    g.st32(pool + 0x14, g.ld32(pool + 0x14) - 1);
    g.st32(node, obj);
    ret(ctx, used);
}
} // namespace fn_00103250

// ===== 0x103380 AddRecord60Item (was 00103380_AddRecord60Item.cpp) =====
// 0x103380 AddRecord60Item(obj, i, word, half): record i (0x60 bytes each) of the array at obj+0xD8 holds n = +0x58
// items (words at +0x28, halfwords at +0x48). Returns half if an item with both (word compared as a whole register)
// is there; else appends it and returns the new n.
#include "ps2x_decomp.h"
namespace fn_00103380 {
PS2X_DECOMP(0x103380, AddRecord60Item, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t off = arg(ctx, 1) * 0x60u;
    const uint32_t half = arg(ctx, 3) & 0xFFFFu;
    const uint32_t base = g.ld32(obj + 0xD8);
    const uint32_t n = g.ld32(off + base + 0x58);
    if (n != 0)
    {
        uint32_t w = off + base + 0x28, h = off + base + 0x48;
        for (uint64_t k = 0;; w += 4, h += 2)
        {
            const uint32_t word = g.ld32(w);
            ++k;
            if (reg64(ctx, 6) == sext(word) && g.ld16(h) == half)
                return ret(ctx, half);
            if (!(k < sext(n))) // the count compared unsigned as a 64-bit register
                break;
        }
    }
    const uint32_t rec = off + g.ld32(obj + 0xD8);
    const uint32_t m = g.ld32(rec + 0x58);
    g.st32(rec + (m << 2) + 0x28, arg(ctx, 2));
    g.st16(off + g.ld32(obj + 0xD8) + (m << 1) + 0x48, static_cast<uint16_t>(half));
    const uint32_t rec2 = off + g.ld32(obj + 0xD8);
    const uint32_t m2 = g.ld32(rec2 + 0x58) + 1;
    g.st32(rec2 + 0x58, m2);
    ret(ctx, m2);
}
} // namespace fn_00103380

// ===== 0x103430 GetRecord60Word58 (was 00103430_GetRecord60Word58.cpp) =====
// 0x103430 GetRecord60Word58(obj, value): the word at +0x58 of record value (0x60 bytes each) of the array at
// obj+0xD8.
#include "ps2x_decomp.h"
namespace fn_00103430 {
PS2X_DECOMP(0x103430, GetRecord60Word58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    ret(ctx, g.ld32((value * 96u) + g.ld32(obj + 0xD8) + 0x58));
}
} // namespace fn_00103430

// ===== 0x103448 GetRecord60Word28 (was 00103448_GetRecord60Word28.cpp) =====
// 0x103448 GetRecord60Word28(obj, j, i): word j at +0x28 of record i (0x60 bytes each) of the array at obj+0xD8; i =
// -1 (whole register) means the current one (obj+0x1A0).
#include "ps2x_decomp.h"
namespace fn_00103448 {
PS2X_DECOMP(0x103448, GetRecord60Word28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = reg64(ctx, 6) == sext(0xFFFFFFFFu) ? g.ld32(obj + 0x1A0) : arg(ctx, 2);
    ret(ctx, g.ld32(i * 0x60u + g.ld32(obj + 0xD8) + (arg(ctx, 1) << 2) + 0x28));
}
} // namespace fn_00103448

// ===== 0x103480 OrRecord60Half48 (was 00103480_OrRecord60Half48.cpp) =====
// 0x103480 OrRecord60Half48(obj, value, value2): ORs the 4th argument (whole register) into halfword value2 at +0x48
// of record value (0x60 bytes each) of the array at obj+0xD8; returns the 64-bit OR.
#include "ps2x_decomp.h"
namespace fn_00103480 {
PS2X_DECOMP(0x103480, OrRecord60Half48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2);
    const uint32_t t1 = g.ld32(obj + 0xD8);
    const uint64_t t2 = (static_cast<uint64_t>(g.ld16((value * 96u) + t1 + 0x48 + (value2 << 1))) | reg64(ctx, 7));
    g.st16((value * 96u) + t1 + 0x48 + (value2 << 1), static_cast<uint16_t>(static_cast<uint32_t>(t2)));
    setReg64(ctx, 2, t2);
    retVoid(ctx);
}
} // namespace fn_00103480

// ===== 0x1034B0 RemoveRecord60Item (was 001034b0_RemoveRecord60Item.cpp) =====
// 0x1034B0 RemoveRecord60Item(obj, j, i): record i (0x60 bytes each, -1 = the current one, obj+0x1A0) of the array at
// obj+0xD8 holds n = +0x58 items (words at +0x28, halfwords at +0x48). With n >= 2 item j becomes a copy of the last
// one. Then n goes down by one (returned).
#include "ps2x_decomp.h"
namespace fn_001034b0 {
PS2X_DECOMP(0x1034B0, RemoveRecord60Item, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), j = arg(ctx, 1);
    const uint32_t i = reg64(ctx, 6) == sext(0xFFFFFFFFu) ? g.ld32(obj + 0x1A0) : arg(ctx, 2);
    const uint32_t off = i * 0x60u;
    const uint32_t n = g.ld32(off + g.ld32(obj + 0xD8) + 0x58);
    if (n >= 2u)
    {
        const uint32_t words = g.ld32(obj + 0xD8) + off + 0x28;
        g.st32(words + (j << 2), g.ld32(words + ((n - 1) << 2)));
        const uint32_t halves = off + g.ld32(obj + 0xD8) + 0x48;
        g.st16(halves + (j << 1), g.ld16(halves + ((n - 1) << 1)));
    }
    const uint32_t rec = off + g.ld32(obj + 0xD8);
    const uint32_t left = g.ld32(rec + 0x58) - 1;
    g.st32(rec + 0x58, left);
    ret(ctx, left);
}
} // namespace fn_001034b0

// ===== 0x103540 RemoveAll_103540 (was 00103540_RemoveAll_103540.cpp) =====
// 0x103540 RemoveAll_103540(obj): for each of the obj->+0x28C words at obj + 0x274: func_164248 (0x164248)(*0x338668,
// word); then obj->+0x28C = 0
#include "ps2x_decomp.h"
namespace fn_00103540 {
PS2X_DECOMP(0x103540, RemoveAll_103540, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x28C));
    for (uint32_t i = 0; i < g.ld32(obj + 0x28C); ++i)
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), g.ld32(obj + 0x274 + i * 4)});
    g.st32(obj + 0x28C, 0);
    ret(ctx, 0); // v0 is the last loop test, which is 0
}
} // namespace fn_00103540

// ===== 0x1035B8 StopSounds_1035B8 (was 001035b8_StopSounds_1035B8.cpp) =====
// 0x1035B8 StopSounds_1035B8(obj, all): each of the obj->+0x25C sounds kept at +0x21C that is to stop (all
// set, or func_1657E8 (0x1657E8) or func_165828 (0x165828)(*0x338668, it) says so) is stopped with func_164248
// (0x164248)(*0x338668, it) and noted on the stack; then func_103880 (0x103880)(obj, it) for each noted one
#include "ps2x_decomp.h"
namespace fn_001035b8 {
PS2X_DECOMP(0x1035B8, StopSounds_1035B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), all = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    uint32_t stopped = 0;
    for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
    {
        const uint32_t slot = obj + 0x21C + i * 4;
        bool stop = all != 0;
        if (!stop)
            stop = call(rdram, ctx, runtime, 0x1657E8u, {g.ld32(0x338668u), g.ld32(slot)}) != 0;
        if (!stop)
            stop = call(rdram, ctx, runtime, 0x165828u, {g.ld32(0x338668u), g.ld32(slot)}) != 0;
        if (!stop)
            continue;
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), g.ld32(slot)});
        g.st32(frame.at(stopped * 4), g.ld32(slot));
        ++stopped;
    }
    for (uint32_t i = 0; i < stopped; ++i)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(frame.at(i * 4))});
    ret(ctx, 0);
}
} // namespace fn_001035b8

// ===== 0x1036D8 AddAll_1036D8 (was 001036d8_AddAll_1036D8.cpp) =====
// 0x1036D8 AddAll_1036D8(obj): for each of the obj->+0x25C words at obj + 0x21C: func_165BC0 (0x165BC0)(*0x338668,
// word)
#include "ps2x_decomp.h"
namespace fn_001036d8 {
PS2X_DECOMP(0x1036D8, AddAll_1036D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x25C));
    for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
        call(rdram, ctx, runtime, 0x165BC0u, {g.ld32(0x338668u), g.ld32(obj + 0x21C + i * 4)});
    ret(ctx, 0); // v0 is the last loop test, which is 0
}
} // namespace fn_001036d8

// ===== 0x103750 RemoveAllIds_103750 (was 00103750_RemoveAllIds_103750.cpp) =====
// 0x103750 RemoveAllIds_103750(obj): takes each of obj's +0x25C ids (+0x21C on) out of the list *0x338668
// (Remove_164248), then removes the first one (RemoveId21C_103880) until none are left. Returns 0 (the count left).
#include "ps2x_decomp.h"
namespace fn_00103750 {
PS2X_DECOMP(0x103750, RemoveAllIds_103750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    if (g.ld32(obj + 0x25C) != 0)
    {
        uint32_t i = 0;
        do
        {
            const uint32_t id = g.ld32(obj + 0x21C + 4 * i);
            ++i;
            call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), id});
        } while (i < g.ld32(obj + 0x25C));
    }
    while (g.ld32(obj + 0x25C) != 0)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(obj + 0x21C)});
    ret(ctx, 0);
}
} // namespace fn_00103750

// ===== 0x1037E8 RemoveId274 (was 001037e8_RemoveId274.cpp) =====
// 0x1037E8 RemoveId274(obj, id): removes the first of the obj+0x28C words at obj+0x274 equal to id (whole register
// compared): the last word is moved into its place and the count goes down by one (returned). Not found: returns
// count * 4 (0 for an empty list).
#include "ps2x_decomp.h"
namespace fn_001037e8 {
PS2X_DECOMP(0x1037E8, RemoveId274, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x28C) == 0)
        return ret(ctx, 0);
    uint64_t idx = 0;
    if (sext(g.ld32(obj + 0x274)) != reg64(ctx, 5))
        for (;;)
        {
            ++idx;
            if (!(idx < sext(g.ld32(obj + 0x28C)))) // the count is re-read each time, compared as a 64-bit register
                return ret(ctx, static_cast<uint32_t>(idx) << 2);
            if (sext(g.ld32(obj + 0x274 + (static_cast<uint32_t>(idx) << 2))) == reg64(ctx, 5))
                break;
        }
    const int32_t last = static_cast<int32_t>(g.ld32(obj + 0x28C) - 1);
    if (last > 0 && static_cast<int64_t>(idx) < last)
    {
        const uint32_t from = g.ld32(obj + 0x274 + (static_cast<uint32_t>(last) << 2));
        g.st32(obj + 0x274 + (static_cast<uint32_t>(idx) << 2), from);
    }
    const uint32_t n = g.ld32(obj + 0x28C) - 1;
    g.st32(obj + 0x28C, n);
    ret(ctx, n);
}
} // namespace fn_001037e8

// ===== 0x103880 RemoveId21C (was 00103880_RemoveId21C.cpp) =====
// 0x103880 RemoveId21C(obj, id): 0x1037E8 RemoveId274 for the list of obj+0x25C words at obj+0x21C.
#include "ps2x_decomp.h"
namespace fn_00103880 {
PS2X_DECOMP(0x103880, RemoveId21C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x25C) == 0)
        return ret(ctx, 0);
    uint64_t idx = 0;
    if (sext(g.ld32(obj + 0x21C)) != reg64(ctx, 5))
        for (;;)
        {
            ++idx;
            if (!(idx < sext(g.ld32(obj + 0x25C)))) // the count is re-read each time, compared as a 64-bit register
                return ret(ctx, static_cast<uint32_t>(idx) << 2);
            if (sext(g.ld32(obj + 0x21C + (static_cast<uint32_t>(idx) << 2))) == reg64(ctx, 5))
                break;
        }
    const int32_t last = static_cast<int32_t>(g.ld32(obj + 0x25C) - 1);
    if (last > 0 && static_cast<int64_t>(idx) < last)
    {
        const uint32_t from = g.ld32(obj + 0x21C + (static_cast<uint32_t>(last) << 2));
        g.st32(obj + 0x21C + (static_cast<uint32_t>(idx) << 2), from);
    }
    const uint32_t n = g.ld32(obj + 0x25C) - 1;
    g.st32(obj + 0x25C, n);
    ret(ctx, n);
}
} // namespace fn_00103880

// ===== 0x103918 PlaySound_103918 (was 00103918_PlaySound_103918.cpp) =====
// 0x103918 PlaySound_103918(obj, a, b, other): when +0x26C is set and fewer than 16 sounds are kept
// (+0x25C): fills a request on the stack (method 0xA8 of obj's vtable at +0x34), starts the sound +0x270 (other set)
// or +0x26C with func_164CA0 (0x164CA0)(*0x338668, it, obj->+0xC, request, a, b) and, when the result's +0x20 is set,
// keeps its +0 in the list at +0x21C (count +0x25C) and gives func_165718 (0x165718)(*0x338668, it, 0 when +0x298
// is set else 4, result)
#include "ps2x_decomp.h"
namespace fn_00103918 {
PS2X_DECOMP(0x103918, PlaySound_103918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), other = arg(ctx, 3);
    const Frame frame(ctx, 0x80);
    setReg(ctx, 2, g.ld32(obj + 0x26C));
    if (g.ld32(obj + 0x26C) == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0);
    if (g.ld32(obj + 0x25C) >= 0x10)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, frame.at(0)});
    const uint32_t sounds = g.ld32(0x338668u);
    const uint32_t sound = other != 0 ? g.ld32(obj + 0x270) : g.ld32(obj + 0x26C);
    const uint32_t r = call(rdram, ctx, runtime, 0x164CA0u, {sounds, sound, g.ld32(obj + 0xC), frame.at(0), a, b});
    setReg(ctx, 2, g.ld32(r + 0x20));
    if (g.ld32(r + 0x20) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t n = g.ld32(obj + 0x25C);
    g.st32(obj + 0x21C + n * 4, g.ld32(r));
    g.st32(obj + 0x25C, n + 1);
    const uint32_t mode = g.ld32(obj + 0x298) != 0 ? 0u : 4u;
    call(rdram, ctx, runtime, 0x165718u, {sounds, g.ld32(r), mode, r});
    retVoid(ctx);
}
} // namespace fn_00103918

// ===== 0x103A00 Destruct_103A00 (was 00103a00_Destruct_103A00.cpp) =====
// 0x103A00 Destruct_103A00(obj, x): the destructor body: the vtables 0x689738 (+0x3C), 0x689618 (+0x48), 0x6895D8
// (+0x84) and 0x689758 (+0x34) go back in, a child at +0xD8 is released (func_1081F0 (0x1081F0)(it, 3)) and cleared,
// with +0xFC set the listeners 0x6CBCF0 and 0x6CBCF8 are taken off the list +0x38 (func_1FEC30 (0x1FEC30)), the ids
// +0xDC/+0xE4/+0xEC/+0xF4 are taken off and freed (func_1FEB08 (0x1FEB08)), then func_1FEFB0 (0x1FEFB0)(id, 2) for
// them
// in reverse and the base destructor func_13B858 (0x13B858)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00103a00 {
PS2X_DECOMP(0x103A00, Destruct_103A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x689738u);
    const uint32_t child = g.ld32(obj + 0xD8);
    g.st32(obj + 0x48, 0x689618u);
    g.st32(obj + 0x84, 0x6895D8u);
    g.st32(obj + 0x34, 0x689758u);
    setReg(ctx, 7, child);
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x1081F0u, {child, 3});
        g.st32(obj + 0xD8, 0);
    }
    const uint32_t list = obj + 0x38;
    if (g.ld32(obj + 0xFC) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6CBCF0u});
        call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6CBCF8u});
    }
    const uint32_t ids[] = {0xDCu, 0xE4u, 0xECu, 0xF4u};
    for (const uint32_t off : ids)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (int i = 3; i >= 0; --i)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + ids[i], 2});
    call(rdram, ctx, runtime, 0x13B858u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_00103a00

// ===== 0x103B68 Reset_103B68 (was 00103b68_Reset_103B68.cpp) =====
// 0x103B68 Reset_103B68(obj): func_13B928 (0x13B928)(obj); the anim a = func_107B60 (0x107B60)(obj + 0x4C) is
// started (func_1DE578 (0x1DE578)) or, when +0x104 is 0, stopped (func_1DE5A0 (0x1DE5A0)); func_13BBC0
// (0x13BBC0)(obj,
// +0xC4, +0x104) when +0xC4 is set; func_107C30 (0x107C30)(obj + 0x4C, 0 or 2) with +0x80 = 0 or 1 by +0x10C; with
// +0x108
// set: when +0x100 is set the anim is started again and func_13BBC0(obj, +0xC4, 1), then func_107C40 (0x107C40)(obj +
// 0x4C); with +0xFC set func_1FF260 (0x1FF260)(obj + 0x38, id, 0x6895A0, 0x8000) for 0x6CBCF0 and 0x6CBCF8
#include "ps2x_decomp.h"
namespace fn_00103b68 {
PS2X_DECOMP(0x103B68, Reset_103B68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t anims = obj + 0x4C;
    call(rdram, ctx, runtime, 0x13B928u, {obj});
    const uint32_t on = g.ld32(obj + 0x104);
    const uint32_t anim = call(rdram, ctx, runtime, 0x107B60u, {anims});
    if (anim != 0)
    {
        if (on != 0)
            call(rdram, ctx, runtime, 0x1DE578u, {anim});
        else
            call(rdram, ctx, runtime, 0x1DE5A0u, {anim});
    }
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    if (g.ld32(obj + 0xC4) != 0)
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), on});
    if (g.ld32(obj + 0x10C) != 0)
    {
        call(rdram, ctx, runtime, 0x107C30u, {anims, 0});
        g.st32(anims + 0x34, 0);
    }
    else
    {
        call(rdram, ctx, runtime, 0x107C30u, {anims, 2});
        g.st32(anims + 0x34, 1);
    }
    if (g.ld32(obj + 0x108) != 0)
    {
        if (g.ld32(obj + 0x100) != 0)
        {
            const uint32_t again = call(rdram, ctx, runtime, 0x107B60u, {anims});
            if (again != 0)
                call(rdram, ctx, runtime, 0x1DE578u, {again});
            setReg(ctx, 5, g.ld32(obj + 0xC4));
            if (g.ld32(obj + 0xC4) != 0)
                call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 1});
        }
        call(rdram, ctx, runtime, 0x107C40u, {anims});
    }
    setReg(ctx, 2, g.ld32(obj + 0xFC));
    if (g.ld32(obj + 0xFC) != 0)
    {
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6CBCF0u, 0x6895A0u, 0x8000});
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6CBCF8u, 0x6895A0u, 0x8000});
    }
    retVoid(ctx);
}
} // namespace fn_00103b68

// ===== 0x103CB8 ReadRecords_103CB8 (was 00103cb8_ReadRecords_103CB8.cpp) =====
// 0x103CB8 ReadRecords_103CB8(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6B4208) after func_13B438 (0x13B438)(obj,
// x)):
// kinds 0-3 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0xDC / + 0xE4 / + 0xEC / + 0xF4, r + 8, 0), kinds 4-7 the
// flags +0x104, +0x108, +0x10C, +0x100 (r->+8 != 0), kind 8 +0xFC = r + 8, kind 9 the flag +0x110
#include "ps2x_decomp.h"
namespace fn_00103cb8 {
PS2X_DECOMP(0x103CB8, ReadRecords_103CB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4208u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x6895B0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xDC, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xE4, r + 8, 0});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xEC, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF4, r + 8, 0});
                break;
            case 4:
                g.st32(obj + 0x104, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 5:
                g.st32(obj + 0x108, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 6:
                g.st32(obj + 0x10C, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 7:
                g.st32(obj + 0x100, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 8:
                g.st32(obj + 0xFC, r + 8);
                break;
            case 9:
                g.st32(obj + 0x110, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            default:
                break;
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_00103cb8

// ===== 0x103E60 OnMessage_103E60 (was 00103e60_OnMessage_103E60.cpp) =====
// 0x103E60 OnMessage_103E60(obj, msg): after the base handler CallThenOnPart4C_13BA18 (0x13BA18) the message
// id (*msg) picks what the animated effect does (its level is +0x4C, its children +0xC4, ForEachChild_13BBC0
// (0x13BBC0)):
// the update id 0x6F8880 refreshes the bounds (UpdateBounds_107F58 (0x107F58)(+0xD8) when the sender's +0x18 is set)
// and,
// with +0x100, shows the effect again (as +0xF4 does) when the level's field 0x18 (GetField18_107C38 (0x107C38)) has
// gone
// to 0 and differs from +0x114. +0xDC (and 0x6CBCF0 naming this object, +0xFC, StrEqualNoCase_1971A0 (0x1971A0))
// hides it
// (with +0x100) and resets the level (Reset_107C40 (0x107C40)); +0xE4 (and 0x6CBCF8 naming it) starts it: with +0x10C
// the
// level's field 0x14 = 2 (SetField14_107C30 (0x107C30)) and +0x80 = 1, stopping there when +0x110 is set; otherwise
// shown
// (with +0x100) and updated (Update_107D20 (0x107D20)). +0xEC hides it. Showing and hiding go through the level's
// clump
// (GetField20_107B60 (0x107B60), func_1DE5A0 (0x1DE5A0) / func_1DE578 (0x1DE578)) and the children (flag 0 / 1).
#include "ps2x_decomp.h"
namespace fn_00103e60 {
PS2X_DECOMP(0x103E60, OnMessage_103E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13BA18u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    const uint32_t level = obj + 0x4C;
    // show (0) or hide (1): the clump, then the children; returns what the game leaves in v0
    auto showHide = [&](uint32_t hide) -> uint32_t {
        const uint32_t clump = call(rdram, ctx, runtime, 0x107B60u, {level});
        if (clump != 0)
            call(rdram, ctx, runtime, hide ? 0x1DE578u : 0x1DE5A0u, {clump});
        const uint32_t children = g.ld32(obj + 0xC4);
        if (children == 0)
            return 0;
        return call(rdram, ctx, runtime, 0x13BBC0u, {obj, children, hide});
    };
    auto hideAll = [&]() {
        if (g.ld32(obj + 0x100) != 0)
            showHide(1);
        return call(rdram, ctx, runtime, 0x107C40u, {level});
    };
    auto start = [&]() -> uint32_t {
        if (g.ld32(obj + 0x10C) != 0)
        {
            call(rdram, ctx, runtime, 0x107C30u, {level, 2});
            g.st32(level + 0x34, 1);
            const uint32_t held = g.ld32(obj + 0x110);
            if (held != 0)
                return held;
        }
        if (g.ld32(obj + 0x100) != 0)
            showHide(0);
        return call(rdram, ctx, runtime, 0x107D20u, {level});
    };
    // a named message: the sender's name (msg + 4, its +0) must be this object's (+0xFC)
    auto namesMe = [&](uint32_t &v0) -> bool {
        const uint32_t sender = g.ld32(msg + 4);
        if (sender == 0 || g.ld32(sender) == 0)
            return false;
        v0 = call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(sender), g.ld32(obj + 0xFC)});
        return v0 != 0;
    };
    uint32_t v0 = 0;
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t mesh = g.ld32(obj + 0xD8);
        setReg(ctx, 5, g.ld32(msg + 4)); // a1: set in the branch's delay slot
        if (mesh != 0 && g.ld32(g.ld32(msg + 4) + 0x18) != 0)
            call(rdram, ctx, runtime, 0x107F58u, {mesh});
        if (g.ld32(obj + 0x100) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t now = call(rdram, ctx, runtime, 0x107C38u, {level});
        v0 = g.ld32(obj + 0x114);
        if (v0 != now && now == 0)
            v0 = showHide(0);
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(obj + 0xDC))
    {
        ret(ctx, hideAll());
        return;
    }
    if (id == g.ld32(obj + 0xE4))
    {
        ret(ctx, start());
        return;
    }
    if (id == g.ld32(obj + 0xEC))
    {
        ret(ctx, showHide(1));
        return;
    }
    if (id == g.ld32(obj + 0xF4))
    {
        ret(ctx, showHide(0));
        return;
    }
    v0 = 0x6D0000u; // the lui of the ids' address, left in v0
    if (g.ld32(obj + 0xFC) == 0)
    {
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(0x6CBCF0u))
    {
        if (namesMe(v0))
            v0 = hideAll();
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(0x6CBCF8u) && namesMe(v0))
        v0 = start();
    ret(ctx, v0);
}
} // namespace fn_00103e60

// ===== 0x104148 FileStatics_104148 (was 00104148_FileStatics_104148.cpp) =====
// 0x104148 FileStatics_104148(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4208 = func_1FC9A8 (0x1FC9A8)(0x6897E0) and the
// pool
// at 0x6B4210 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6897E0, New104218_1041D0 (0x1041D0), 0x118));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00104148 {
PS2X_DECOMP(0x104148, FileStatics_104148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4208u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6897E0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4210u, 0x6897E0u, 0x1041D0u, 0x118});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4210u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00104148

// ===== 0x1041C8 DoNothing_1041C8 (was 001041c8_DoNothing_1041C8.cpp) =====
// 0x1041C8 DoNothing_1041C8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001041c8 {
PS2X_DECOMP(0x1041C8, DoNothing_1041C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001041c8

// ===== 0x1041D0 New104218_1041D0 (was 001041d0_New104218_1041D0.cpp) =====
// 0x1041D0 New104218_1041D0(owner): allocates 0x118 bytes (func_2023C0 (0x2023C0)(0x118, 2)),
// constructs it with func_104218 (0x104218)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001041d0 {
PS2X_DECOMP(0x1041D0, New104218_1041D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x118, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x104218u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001041d0

// ===== 0x104218 Construct_104218 (was 00104218_Construct_104218.cpp) =====
// 0x104218 Construct_104218(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), vtables
// +0x84 = 0x6895D8, +0x34 = 0x689758, +0x3C = 0x689738, +0x48 = 0x689618, the members at +0xDC, +0xE4, +0xEC, +0xF4
// set up (func_1FEF98 (0x1FEF98)), +0xFC, +0x100, +0x110, +0x114 = 0, +0x10C, +0x104, +0x108 = 1, then +0xD8 =
// func_108298 (0x108298)(func_107B60 (0x107B60)(obj + 0x4C)); returns obj
#include "ps2x_decomp.h"
namespace fn_00104218 {
PS2X_DECOMP(0x104218, Construct_104218, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x84, 0x6895D8u);
    g.st32(o + 0x34, 0x689758u);
    g.st32(o + 0x3C, 0x689738u);
    g.st32(o + 0x48, 0x689618u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xDC, 0x6895D8u, 0x689758u});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xE4});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xEC});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xF4});
    g.st32(o + 0xFC, 0);
    g.st32(o + 0x100, 0);
    g.st32(o + 0x110, 0);
    g.st32(o + 0x114, 0);
    g.st32(o + 0x10C, 1);
    g.st32(o + 0x104, 1);
    g.st32(o + 0x108, 1);
    const uint32_t r = call(rdram, ctx, runtime, 0x107B60u, {o + 0x4C});
    g.st32(o + 0xD8, call(rdram, ctx, runtime, 0x108298u, {r}));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00104218

// ===== 0x1042E0 InitFileStatics_1042E0 (was 001042e0_InitFileStatics_1042E0.cpp) =====
// 0x1042E0 InitFileStatics_1042E0(): a static initializer (in the list at 0x688C0C; funcs2 starts it 6 words early,
// dead tails): FileStatics_104148(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001042e0 {
PS2X_DECOMP(0x1042E0, InitFileStatics_1042E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x104148u, {1, 0xFFFF});
    retVoid(ctx);
}
} // namespace fn_001042e0

// ===== 0x104300 StaticDestructors_104300 (was 00104300_StaticDestructors_104300.cpp) =====
// 0x104300 StaticDestructors_104300(): runs the static destructors of one source file: func_104148 (0x104148)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00104300 {
PS2X_DECOMP(0x104300, StaticDestructors_104300, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x104148u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00104300

// ===== 0x104320 Free_104320 (was 00104320_Free_104320.cpp) =====
// 0x104320 Free_104320(obj, flags): a set models are first released (ReleaseAll_105900 when +0x24 is set), then
// for each of the obj->+4 groups (12 bytes each at obj->+8) and each of its items (0x80 bytes): func_2D7000
// (0x2D7000)
// (item->+0x60->+4), func_2D6E18 (0x2D6E18)(item->+0x60), func_2A9C08 (0x2A9C08)(item->+0x5C); each group's items and
// then
// the groups are freed with func_202350 (0x202350); with flags bit 0 obj itself goes too (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00104320 {
PS2X_DECOMP(0x104320, Free_104320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    setReg(ctx, 5, g.ld32(obj + 0x24));
    if (g.ld32(obj + 0x24) != 0)
        call(rdram, ctx, runtime, 0x105900u, {obj});
    const auto group = [&](uint32_t i) { return g.ld32(obj + 8) + i * 12; };
    for (uint32_t i = 0; i < g.ld32(obj + 4); ++i)
    {
        for (uint32_t j = 0; j < g.ld32(group(i)); ++j)
        {
            call(rdram, ctx, runtime, 0x2D7000u, {g.ld32(g.ld32(g.ld32(group(i) + 8) + j * 0x80 + 0x60) + 4)});
            call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(g.ld32(group(i) + 8) + j * 0x80 + 0x60)});
            call(rdram, ctx, runtime, 0x2A9C08u, {g.ld32(g.ld32(group(i) + 8) + j * 0x80 + 0x5C)});
        }
        const uint32_t items = g.ld32(group(i) + 8);
        if (items != 0)
            call(rdram, ctx, runtime, 0x202350u, {items});
    }
    setReg(ctx, 2, 0);
    if (g.ld32(obj + 8) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 8)});
    if ((flags & 1) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00104320

// ===== 0x104498 ApplyGroupMask (was 00104498_ApplyGroupMask.cpp) =====
// 0x104498 ApplyGroupMask(obj, mask): obj->+0x18 = mask; for each of the obj->+4 groups at obj->+8 (0xC
// bytes: +0 item count, +4 bits, +8 items of 0x80 bytes) whose bits now match the mask differently than they matched
// the old one: for each item, SetItemFlag2ACEE0 (0x2ACEE0)(t->+0x24, t, item->+0x74 when it now matches, else
// item->+0x78) with t = item->+0x60; returns 0
#include "ps2x_decomp.h"
namespace fn_00104498 {
PS2X_DECOMP(0x104498, ApplyGroupMask, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t old = g.ld32(obj + 0x18);
    g.st32(obj + 0x18, arg(ctx, 1));
    if (g.ld32(obj + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(obj + 4); ++i)
    {
        const uint32_t grp = g.ld32(obj + 8) + i * 0xC;
        const uint32_t bits = g.ld32(grp + 4);
        const bool now = (g.ld32(obj + 0x18) & bits) != 0, was = (old & bits) != 0;
        if (was == now || g.ld32(grp) == 0)
            continue;
        for (uint32_t j = 0; j < g.ld32(g.ld32(obj + 8) + i * 0xC); ++j)
        {
            const uint32_t item = g.ld32(g.ld32(obj + 8) + i * 0xC + 8) + (j << 7);
            const uint32_t t = g.ld32(item + 0x60);
            const uint32_t which = g.ld16(item + (now ? 0x74u : 0x78u));
            call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(t + 0x24), t, which});
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00104498

// ===== 0x1045D0 AddAll_1045D0 (was 001045d0_AddAll_1045D0.cpp) =====
// 0x1045D0 AddAll_1045D0(obj, x): the opposite of ReleaseAll_105900: unless +0x20 is set, for each of the
// obj->+4 groups (12 bytes each at obj->+8: {count, ?, items of 0x80 bytes}) and each of its items, the model m =
// item->+0x60 is added with func_199548 (0x199548)(*0x338BC4, x, m, -1, 3), func_2AD350 (0x2AD350)(m->+0x24, m),
// func_2AD0B8 (0x2AD0B8)(m->+0x24, m, 1) and func_2ACEE0 (0x2ACEE0)(m->+0x24, m, item->+0x78 (16 bits)); then +0x20 =
// 1
#include "ps2x_decomp.h"
namespace fn_001045d0 {
PS2X_DECOMP(0x1045D0, AddAll_1045D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (g.ld32(obj + 0x20) != 0)
    {
        ret(ctx, g.ld32(obj + 0x20));
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    const auto item = [&](uint32_t i, uint32_t j) { return g.ld32(g.ld32(obj + 8) + i * 12 + 8) + j * 0x80; };
    for (uint32_t i = 0; i < g.ld32(obj + 4); ++i)
    {
        for (uint32_t j = 0; j < g.ld32(g.ld32(obj + 8) + i * 12); ++j)
        {
            call(rdram, ctx, runtime, 0x199548u, {mgr, x, g.ld32(item(i, j) + 0x60), 0xFFFFFFFFu, 3});
            uint32_t model = g.ld32(item(i, j) + 0x60);
            call(rdram, ctx, runtime, 0x2AD350u, {g.ld32(model + 0x24), model});
            model = g.ld32(item(i, j) + 0x60);
            call(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(model + 0x24), model, 1});
            const uint32_t it = item(i, j);
            model = g.ld32(it + 0x60);
            call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(model + 0x24), model, g.ld16(it + 0x78)});
        }
    }
    g.st32(obj + 0x20, 1);
    ret(ctx, 1);
}
} // namespace fn_001045d0

// ===== 0x104738 StretchLinks_104738 (was 00104738_StretchLinks_104738.cpp) =====
// 0x104738 StretchLinks_104738(sys): stretches every link (a beam, a chain) between its two end objects. sys +4
// groups
// (+8, 12 bytes each: count, mask, links 0x80 apart; the one in hand kept at +0x10, the link at +0x14). A link whose
// group
// mask meets sys +0x18 first copies +0x40 to +0x64. The end points (+0 and +4, their position +0x30) go through sys
// +0xC
// (ModuleHook8_24EBA8 (0x24EBA8)) and are pushed apart by +0xC along the line (Vec3Normalize_24EA20 (0x24EA20);
// straight
// along z when they meet). The link's length (half the span, at least 0.001) goes to its model +0x5C
// (SetFloatField40_2A8BA0 (0x2A8BA0)) and its matrix (+0x10) is built round the line (side = up x line, or forward x
// line
// when the line is within about 45 degrees of up; identity when too short), placed at the middle moved by the offset
// +0x50
// (x negated) in that matrix; then ClearFlags20003_24B650 (0x24B650), CallEntryIfBitSet_2ABC18 (0x2ABC18, 0) and
// Register2AD1F8_2D6C00 (0x2D6C00) on its object +0x60.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00104738 {
PS2X_DECOMP(0x104738, StretchLinks_104738, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sys = arg(ctx, 0);
    const Frame frame(ctx, 0xD0);
    const uint32_t up = frame.at(0), forward = frame.at(0x10), from = frame.at(0x20), to = frame.at(0x30);
    const uint32_t span = frame.at(0x40), push = frame.at(0x50), middle = frame.at(0x60);
    ctx->f[0] = 1.0f; // f0: left
    g.stf(forward + 8, 1.0f);
    g.st32(up + 0, 0);
    g.stf(up + 4, 1.0f);
    g.st32(up + 8, 0);
    g.st32(forward + 0, 0);
    g.st32(forward + 4, 0);
    const bool anyGroups = g.ld32(sys + 4) != 0;
    for (uint32_t group = 0; group < g.ld32(sys + 4); ++group)
    {
        g.st32(sys + 0x10, g.ld32(sys + 8) + 12 * group);
        for (uint32_t k = 0; k < g.ld32(g.ld32(sys + 0x10)); ++k)
        {
            const uint32_t grp = g.ld32(sys + 0x10);
            const uint32_t link = g.ld32(grp + 8) + k * 0x80;
            g.st32(sys + 0x14, link);
            if ((g.ld32(sys + 0x18) & g.ld32(grp + 4)) != 0)
            {
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(link + 0x64 + o, g.ld32(link + 0x40 + o));
            }
            const uint32_t m = link + 0x10;
            call(rdram, ctx, runtime, 0x24EBA8u, {from, g.ld32(link + 0) + 0x30, g.ld32(sys + 0xC)});
            call(rdram, ctx, runtime, 0x24EBA8u, {to, g.ld32(link + 4) + 0x30, g.ld32(sys + 0xC)});
            // push the ends apart by +0xC
            const float dx = FPU_SUB_S(g.ldf(to + 0), g.ldf(from + 0));
            const float dy = FPU_SUB_S(g.ldf(to + 4), g.ldf(from + 4));
            const float dz = FPU_SUB_S(g.ldf(to + 8), g.ldf(from + 8));
            g.stf(push + 0, dx);
            g.stf(push + 4, dy);
            g.stf(push + 8, dz);
            const float lenSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
            if (setCC(ctx, FPU_C_LT_S(lenSq, asFloat(0x38D1B717u))))
            {
                g.stf(push + 4, 0.0f);
                g.stf(push + 0, 0.0f);
                g.st32(push + 8, g.ld32(link + 0xC));
            }
            else
            {
                call(rdram, ctx, runtime, 0x24EA20u, {push, push});
                const float by = g.ldf(link + 0xC);
                const float px = FPU_MUL_S(g.ldf(push + 0), by), py = FPU_MUL_S(g.ldf(push + 4), by);
                const float pz = FPU_MUL_S(g.ldf(push + 8), by);
                g.stf(push + 0, px);
                g.stf(push + 4, py);
                g.stf(push + 8, pz);
            }
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(from + o, FPU_SUB_S(g.ldf(from + o), g.ldf(push + o)));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(to + o, FPU_ADD_S(g.ldf(to + o), g.ldf(push + o)));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(span + o, FPU_SUB_S(g.ldf(to + o), g.ldf(from + o)));
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(middle + o, g.ld32(from + o));
            // half the span, from the near end: the middle
            const float hx = FPU_MUL_S(g.ldf(span + 0), 0.5f), hy = FPU_MUL_S(g.ldf(span + 4), 0.5f);
            const float hz = FPU_MUL_S(g.ldf(span + 8), 0.5f);
            g.stf(span + 0, hx);
            g.stf(span + 4, hy);
            g.stf(span + 8, hz);
            g.stf(middle + 0, FPU_ADD_S(g.ldf(middle + 0), hx));
            g.stf(middle + 4, FPU_ADD_S(g.ldf(middle + 4), hy));
            g.stf(middle + 8, FPU_ADD_S(g.ldf(middle + 8), hz));
            ctx->f[12] = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(hx, hx), FPU_MUL_S(hy, hy)), FPU_MUL_S(hz, hz)));
            if (setCC(ctx, FPU_C_LT_S(ctx->f[12], asFloat(0x3A83126Fu))))
            {
                // too short: an identity matrix
                ctx->f[12] = asFloat(0x3A83126Fu);
                call(rdram, ctx, runtime, 0x2A8BA0u, {g.ld32(link + 0x5C)});
                g.stf(m + 0x00, 1.0f);
                g.stf(m + 0x28, 1.0f);
                g.st32(m + 0x0C, g.ld32(m + 0x0C) | 0x20003u);
                g.stf(m + 0x14, 1.0f);
                for (uint32_t o : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
                    g.stf(m + o, 0.0f);
            }
            else
            {
                call(rdram, ctx, runtime, 0x2A8BA0u, {g.ld32(link + 0x5C)});
                call(rdram, ctx, runtime, 0x24EA20u, {span, span});
                const float ex = g.ldf(span + 0), ey = g.ldf(span + 4), ez = g.ldf(span + 8);
                if (setCC(ctx, FPU_C_LT_S(asFloat(0x3F333333u), FPU_ABS_S(ey))))
                {
                    // nearly upright: side = line x forward
                    const float fx = g.ldf(forward + 0), fy = g.ldf(forward + 4), fz = g.ldf(forward + 8);
                    g.stf(m + 0, FPU_SUB_S(FPU_MUL_S(ey, fz), FPU_MUL_S(ez, fy)));
                    g.stf(m + 4, FPU_SUB_S(FPU_MUL_S(ez, fx), FPU_MUL_S(ex, fz)));
                    g.stf(m + 8, FPU_SUB_S(FPU_MUL_S(ex, fy), FPU_MUL_S(ey, fx)));
                }
                else
                {
                    const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
                    g.stf(m + 0, FPU_SUB_S(FPU_MUL_S(uy, ez), FPU_MUL_S(uz, ey)));
                    g.stf(m + 4, FPU_SUB_S(FPU_MUL_S(uz, ex), FPU_MUL_S(ux, ez)));
                    g.stf(m + 8, FPU_SUB_S(FPU_MUL_S(ux, ey), FPU_MUL_S(uy, ex)));
                }
                call(rdram, ctx, runtime, 0x24EA20u, {m, m});
                // up = line x side, at = the line
                const float lx = g.ldf(span + 0), ly = g.ldf(span + 4), lz = g.ldf(span + 8);
                const float sx = g.ldf(m + 0), sy = g.ldf(m + 4), sz = g.ldf(m + 8);
                g.stf(m + 0x10, FPU_SUB_S(FPU_MUL_S(ly, sz), FPU_MUL_S(lz, sy)));
                g.stf(m + 0x14, FPU_SUB_S(FPU_MUL_S(lz, sx), FPU_MUL_S(lx, sz)));
                g.stf(m + 0x18, FPU_SUB_S(FPU_MUL_S(lx, sy), FPU_MUL_S(ly, sx)));
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(m + 0x20 + o, g.ld32(span + o));
            }
            // placed at the middle, moved by the offset +0x50 (x negated) in the matrix
            for (uint32_t row = 0; row < 3; ++row)
            {
                for (uint32_t o = 0; o < 12; o += 4)
                {
                    float by = g.ldf(link + 0x50 + 4 * row);
                    if (row == 0)
                        by = FPU_NEG_S(by);
                    g.stf(middle + o, FPU_ADD_S(g.ldf(middle + o), FPU_MUL_S(g.ldf(m + 0x10 * row + o), by)));
                }
            }
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(m + 0x30 + o, g.ld32(middle + o));
            setReg64(ctx, 5, g.ld64(middle)); // a1 / a2: left by the copy
            setReg(ctx, 6, g.ld32(middle + 8));
            call(rdram, ctx, runtime, 0x24B650u, {m});
            call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(sys + 0x14) + 0x60), 0});
            call(rdram, ctx, runtime, 0x2D6C00u, {g.ld32(g.ld32(sys + 0x14) + 0x60)});
        }
    }
    ret(ctx, anyGroups ? 0xCu : 0u); // v0: left (0xC from the last pass)
}
} // namespace fn_00104738

// ===== 0x104D18 HandleContacts_104D18 (was 00104d18_HandleContacts_104D18.cpp) =====
// 0x104D18 HandleContacts_104D18(world): finds the first contact between two different owners that can hit each
// other and handles it. Groups: +4 of them at +8 (0xC each, the current one kept at +0x10), only those whose mask +4
// has
// a bit of +0x18; records: group +0 of them at group +8 (0x80 each, kept at +0x14); a record whose shape (+0x60) has
// flag 0x40 lists contacts at shape +0x2C (next +0x10), each with a pair at +0xC whose two bodies (+0xB4, +0xBC) have
// owners (+0x28). The hitter is B's owner unless A's is the player's (*world + 0x44); it must be of type 1, 2 or 4
// (jump table 0x689870), and its methods 0x30, the other's 0x38 and its 0x48 must agree. Then (each a virtual call
// through the owner's +4, the this offset at the slot and the function 4 after it) an attack flag comes from 0x78,
// 0xF0,
// the other's 0x70 and 0x68 and the hitter's 0x60; the other's 0x28 names an item looked up in the hitter's body
// (FindItemById60_105A10); a type 1 hitter gets 0x108 (0x689860, 0.3, 0.125, 0.075); the strength is 0xA0 (times 3
// unless the other's 0xF8); 0xA8 is told. Unless the other's 0x50 and not the hitter's 0x60 (a push only), the
// other's
// 0xB8 gets the hit (flags 0x10 | 1 (0x60), 4 (0x80), 0x10 (attack), 8 (0x88), 0x200 (0x98), the record's +0x40 -
// +0x64
// way, the item, the strength); else its 0xD8 when 0x50. With the other's 0xE8 it is a push too. Place_105A80 places
// them (pair +0xC and +0 points); after a hit an effect (Global33861C_1586D8, _157820 with the strength as a whole
// number, the contact point and the way, or straight up if the other's 0xB0). Gives back 0xC (0 with no groups) when
// nothing was hit.PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU
// rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00104d18 {
PS2X_DECOMP(0x104D18, HandleContacts_104D18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0);
    const bool anyGroups = g.ld32(world + 4) != 0;
    const Frame frame(ctx, 0x130);
    const uint32_t at = frame.at(0x10), base = frame.at(0x20), way = frame.at(0x30), hit = frame.at(0x40);
    const uint32_t up = frame.at(0x50), fxAt = frame.at(0x60), fxWay = frame.at(0x70);
    // a virtual method of obj: the this offset at vtable + slot, the function 4 after it
    auto virt = [&](uint32_t obj, uint32_t slot) {
        const uint32_t vtable = g.ld32(obj + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {obj + delta});
    };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // sets or clears a bit of the hit's flags (+4)
    auto flag = [&](uint32_t bit, bool on) {
        const uint32_t flags = g.ld32(hit + 4);
        g.st32(hit + 4, on ? flags | bit : flags & ~bit);
    };

    for (uint32_t i = 0; i < g.ld32(world + 4); ++i)
    {
        const uint32_t group = g.ld32(world + 8) + i * 0xC;
        g.st32(world + 0x10, group);
        if ((g.ld32(world + 0x18) & g.ld32(group + 4)) == 0)
            continue;
        for (uint32_t j = 0; j < g.ld32(g.ld32(world + 0x10)); ++j)
        {
            const uint32_t record = g.ld32(g.ld32(world + 0x10) + 8) + j * 0x80;
            g.st32(world + 0x14, record);
            const uint32_t shape = g.ld32(record + 0x60);
            uint32_t contact = (g.ld32(shape + 8) & 0x40) ? g.ld32(shape + 0x2C) : 0;
            for (; contact != 0; contact = g.ld32(contact + 0x10))
            {
                const uint32_t pair = g.ld32(contact + 0xC);
                const uint32_t bodyA = g.ld32(pair + 0xB4), bodyB = g.ld32(pair + 0xBC);
                const uint32_t ownerA = g.ld32(bodyA + 0x28), ownerB = g.ld32(bodyB + 0x28);
                if (ownerA == ownerB || ownerA == 0 || ownerB == 0)
                    continue;
                // the hitter is B's owner unless A's is the player's
                const uint32_t player = g.ld32(world);
                const bool swap = player != 0 && ownerA == player + 0x44;
                const uint32_t hitter = swap ? ownerA : ownerB, other = swap ? ownerB : ownerA;
                uint32_t otherBody = swap ? bodyB : bodyA;
                const uint32_t type = g.ld32(hitter);
                if (!(type < 6 && (type == 1 || type == 2 || type == 4)))
                    continue;
                setReg(ctx, 5, other); // a1, a2: left from the checks
                setReg(ctx, 6, bodyA);
                if (virt(hitter, 0x30) == 0 || virt(other, 0x38) == 0 || virt(hitter, 0x48) == 0)
                    continue;

                // the attack flag
                bool attack = true;
                if (virt(hitter, 0x78) == 0 && virt(hitter, 0xF0) == 0)
                {
                    if (virt(other, 0x70) != 0)
                        attack = false;
                    else if (virt(other, 0x68) != 0)
                        attack = virt(hitter, 0x60) != 0;
                }
                const uint32_t itemId = virt(other, 0x28);
                setReg(ctx, 5, 0x690000u); // a1: the upper half of 0x689860, loaded either way
                if (g.ld32(hitter) == 1)
                {
                    setReg(ctx, 5, 0x689860u);
                    ctx->f[12] = asFloat(0x3E99999Au); // 0.3
                    ctx->f[13] = 0.125f;
                    ctx->f[14] = asFloat(0x3D99999Au); // 0.075
                    virt(hitter, 0x108);
                }
                const uint32_t item = itemId != 0 ? call(rdram, ctx, runtime, 0x105A10u, {itemId, otherBody}) : 0u;
                bool pushOnly = false;
                if (virt(other, 0x50) != 0)
                    pushOnly = virt(hitter, 0x60) == 0;
                virt(hitter, 0xA0);
                float strength = ctx->f[0];
                setReg(ctx, 5, g.ld32(other + 4)); // a1: left from finding the method
                if (virt(other, 0xF8) == 0)
                    strength = FPU_MUL_S(strength, 3.0f);
                setReg(ctx, 5, other);
                virt(hitter, 0xA8);
                copy3(at, pair + 0xC);
                copy3(base, pair);
                const uint32_t rec = g.ld32(world + 0x14);
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(way + o, FPU_SUB_S(g.ldf(rec + 0x40 + o), g.ldf(rec + 0x64 + o)));
                if (!pushOnly)
                {
                    g.st32(hit + 0, 0);
                    g.st32(hit + 4, 0x10);
                    flag(0x1, virt(hitter, 0x60) != 0);
                    flag(0x4, virt(hitter, 0x80) != 0);
                    flag(0x10, attack);
                    flag(0x8, virt(hitter, 0x88) != 0);
                    flag(0x200, virt(hitter, 0x98) != 0);
                    setReg(ctx, 5, hitter);
                    setReg(ctx, 6, hit);
                    setReg(ctx, 7, way);
                    setReg(ctx, 8, item);
                    ctx->f[12] = strength;
                    virt(other, 0xB8);
                }
                else if (virt(other, 0x50) != 0)
                {
                    setReg(ctx, 5, hitter);
                    virt(other, 0xD8);
                }
                if (virt(other, 0xE8) != 0)
                    pushOnly = true;
                const uint32_t placed =
                    call(rdram, ctx, runtime, 0x105A80u, {world, other, at, base, way, pushOnly ? 1u : 0u});
                if (pushOnly)
                {
                    setReg(ctx, 2, placed);
                    retVoid(ctx);
                    return;
                }
                // the hit effect: along the way, or straight up
                copy3(up, way);
                if (virt(other, 0xB0) != 0)
                {
                    g.stf(up + 0, 0.0f);
                    g.stf(up + 4, 1.0f);
                    g.stf(up + 8, 0.0f);
                }
                copy3(fxAt, at);
                copy3(fxWay, up);
                const uint32_t effects = call(rdram, ctx, runtime, 0x1586D8u);
                call(rdram, ctx, runtime, 0x157820u, {effects, static_cast<uint32_t>(cvtWS(strength)), fxAt, fxWay});
                retVoid(ctx);
                return;
            }
        }
    }
    setReg(ctx, 2, anyGroups ? 0xC : 0); // v0: 0xC is left from the loop's 12-byte step
    retVoid(ctx);
}
} // namespace fn_00104d18

// ===== 0x105388 GetCapsule_105388 (was 00105388_GetCapsule_105388.cpp) =====
// 0x105388 GetCapsule_105388(skeleton, bone, segment, out): for a bone below +4 and a segment below its count
// (+8 table, 12 bytes each: +0 count, +8 the segments, 0x80 each), out gets the segment's two end points (the points
// +0/+4 -> +0x30 turned by +0xC with func_24EBA8 (0x24EBA8)), each pulled in by the radius +0xC along the line (along
// z
// for a line shorter than 0.01), and the radius +8 at +0x20. Returns 1, or 0 when out of range.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00105388 {
PS2X_DECOMP(0x105388, GetCapsule_105388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t skeleton = arg(ctx, 0), bone = arg(ctx, 1), segment = arg(ctx, 2), out = arg(ctx, 3);
    const Frame frame(ctx, 0x80);
    const uint32_t d = frame.at(0x10);
    setReg(ctx, 8, bone); // t0: the game keeps the bone in t0
    uint32_t ok = static_cast<int32_t>(bone) >= 0 && bone < g.ld32(skeleton + 4) ? 1u : 0u;
    if (static_cast<int32_t>(segment) < 0)
        ok = 0;
    else
        ok &= segment < g.ld32(bone * 12 + g.ld32(skeleton + 8)) ? 1u : 0u;
    if (ok == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t seg = g.ld32(bone * 12 + g.ld32(skeleton + 8) + 8) + (segment << 7);
    setReg(ctx, 7, segment << 7); // a3: the segment offset, left in a3
    call(rdram, ctx, runtime, 0x24EBA8u, {out, g.ld32(seg + 0) + 0x30, g.ld32(skeleton + 0xC)});
    call(rdram, ctx, runtime, 0x24EBA8u, {out + 0x10, g.ld32(seg + 4) + 0x30, g.ld32(skeleton + 0xC)});
    ctx->f[0] = FPU_SUB_S(g.ldf(out + 0x10), g.ldf(out + 0));
    ctx->f[3] = FPU_SUB_S(g.ldf(out + 0x14), g.ldf(out + 4));
    ctx->f[1] = FPU_SUB_S(g.ldf(out + 0x18), g.ldf(out + 8));
    g.stf(d + 0, ctx->f[0]);
    g.stf(d + 4, ctx->f[3]);
    g.stf(d + 8, ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
    ctx->f[2] = asFloat(0x38D1B717u); // 1e-4
    ctx->f[3] = FPU_MUL_S(ctx->f[3], ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[3]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[2])))
    {
        ctx->f[1] = 0.0f;
        g.stf(d + 0, ctx->f[1]);
        g.stf(d + 4, ctx->f[1]);
        ctx->f[0] = g.ldf(seg + 0xC);
    }
    else
    {
        call(rdram, ctx, runtime, 0x24EA20u, {d, d});
        ctx->f[3] = g.ldf(seg + 0xC);
        ctx->f[1] = FPU_MUL_S(g.ldf(d + 0), ctx->f[3]);
        ctx->f[2] = FPU_MUL_S(g.ldf(d + 4), ctx->f[3]);
        ctx->f[0] = FPU_MUL_S(g.ldf(d + 8), ctx->f[3]);
        g.stf(d + 0, ctx->f[1]);
        g.stf(d + 4, ctx->f[2]);
    }
    g.stf(d + 8, ctx->f[0]);
    ctx->f[3] = g.ldf(d + 0);
    ctx->f[4] = g.ldf(d + 4);
    ctx->f[5] = g.ldf(d + 8);
    ctx->f[0] = FPU_SUB_S(g.ldf(out + 0), ctx->f[3]);
    ctx->f[1] = FPU_SUB_S(g.ldf(out + 4), ctx->f[4]);
    ctx->f[2] = FPU_SUB_S(g.ldf(out + 8), ctx->f[5]);
    g.stf(out + 0, ctx->f[0]);
    g.stf(out + 4, ctx->f[1]);
    g.stf(out + 8, ctx->f[2]);
    ctx->f[0] = FPU_ADD_S(g.ldf(out + 0x10), ctx->f[3]);
    g.stf(out + 0x10, ctx->f[0]);
    ctx->f[1] = FPU_ADD_S(g.ldf(out + 0x14), ctx->f[4]);
    ctx->f[0] = FPU_ADD_S(g.ldf(out + 0x18), ctx->f[5]);
    g.stf(out + 0x14, ctx->f[1]);
    g.stf(out + 0x18, ctx->f[0]);
    ctx->f[1] = g.ldf(seg + 8);
    g.stf(out + 0x20, ctx->f[1]);
    ret(ctx, 1);
}
} // namespace fn_00105388

// ===== 0x105560 DoNothing_105560 (was 00105560_DoNothing_105560.cpp) =====
// 0x105560 DoNothing_105560(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00105560 {
PS2X_DECOMP(0x105560, DoNothing_105560, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00105560

// ===== 0x105568 ClearSix_RetObj (was 00105568_ClearSix_RetObj.cpp) =====
// 0x105568 ClearSix_RetObj(obj): zeroes obj+0x28, +0x18, +0, +0x1C, +0x24, +0x20; returns obj.
#include "ps2x_decomp.h"
namespace fn_00105568 {
PS2X_DECOMP(0x105568, ClearSix_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x20, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00105568

// ===== 0x105588 InitTable_105588 (was 00105588_InitTable_105588.cpp) =====
// 0x105588 InitTable_105588(obj, n, x, y): obj->+4 = n, +0x28 = 1, +0xC = x, +0 = y, and +8 and +0x10 = a new
// buffer of n * 12 bytes (func_202490 (0x202490)(n * 12, 2)); returns the buffer
#include "ps2x_decomp.h"
namespace fn_00105588 {
PS2X_DECOMP(0x105588, InitTable_105588, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t x = arg(ctx, 2), y = arg(ctx, 3);
    g.st32(obj + 4, n);
    g.st32(obj + 0x28, 1);
    const uint32_t buf = call(rdram, ctx, runtime, 0x202490u, {n * 12, 2});
    g.st32(obj + 0xC, x);
    g.st32(obj, y);
    g.st32(obj + 0x10, buf);
    g.st32(obj + 8, buf);
    retVoid(ctx);
}
} // namespace fn_00105588

// ===== 0x1055F0 SetBuffer_1055F0 (was 001055f0_SetBuffer_1055F0.cpp) =====
// 0x1055F0 SetBuffer_1055F0(obj, n, x): the header at obj->+0x10 gets +0 = n, +4 = x and +8 = a new buffer of
// n * 0x80 bytes (func_202490 (0x202490)(n << 7, 2)); obj->+0x14 = that buffer; returns the header
#include "ps2x_decomp.h"
namespace fn_001055f0 {
PS2X_DECOMP(0x1055F0, SetBuffer_1055F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), n = arg(ctx, 1);
    g.st32(g.ld32(obj + 0x10), n);
    g.st32(g.ld32(obj + 0x10) + 4, arg(ctx, 2));
    const uint32_t head = g.ld32(obj + 0x10);
    const uint32_t buf = call(rdram, ctx, runtime, 0x202490u, {n << 7, 2});
    g.st32(head + 8, buf);
    g.st32(obj + 0x14, g.ld32(g.ld32(obj + 0x10) + 8));
    ret(ctx, g.ld32(obj + 0x10));
}
} // namespace fn_001055f0

// ===== 0x105650 AddItem_105650 (was 00105650_AddItem_105650.cpp) =====
// 0x105650 AddItem_105650(obj, a, b, pos, c, d, e, x f12, y f13): fills the next 0x80-byte item at the
// cursor +0x14: {a, b, x, y, .., the matrix +0xC (64 bytes) at +0x10, pos (12 bytes) at +0x50, model func_2A8AD8
// (0x2A8AD8) at +0x5C, func_2D6DC0 (0x2D6DC0)(func_2D6FB0 (0x2D6FB0)) at +0x60, the matrix's row +0x40 at +0x64, c,
// d, e
// at +0x70}; the model's +0x10->+0 = +0x5C and +0x10->+8 = the matrix (func_24B650 (0x24B650) on it first),
// func_2ABC18
// (0x2ABC18)(+0x60, 0) twice, +0x60->+8 |= 0x40 and +0x60->+0x28 = obj->+0 ? obj->+0 + 0x44 : 0; the cursor moves on
// by 0x80; returns that last value
#include "ps2x_decomp.h"
namespace fn_00105650 {
PS2X_DECOMP(0x105650, AddItem_105650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), pos = arg(ctx, 3);
    const uint32_t c = arg(ctx, 4), d = arg(ctx, 5), e = arg(ctx, 6);
    const float x = ctx->f[12];
    g.stf(g.ld32(obj + 0x14) + 0xC, ctx->f[13]);
    ctx->f[13] = 0.2f; // f13 is left as 0.2f, as in the game
    ctx->f[0] = x;
    g.stf(g.ld32(obj + 0x14) + 8, x);
    g.stu64(g.ld32(obj + 0x14) + 0x50, g.ldu64(pos));
    g.st32(g.ld32(obj + 0x14) + 0x58, g.ld32(pos + 8));
    setReg(ctx, 4, g.ld32(pos + 8)); // a0 still holds the last word copied: the callees below get it
    g.st32(g.ld32(obj + 0x14) + 0, a);
    g.st32(g.ld32(obj + 0x14) + 4, b);
    g.st32(g.ld32(obj + 0x14) + 0x70, c);
    g.st32(g.ld32(obj + 0x14) + 0x74, d);
    g.st32(g.ld32(obj + 0x14) + 0x78, e);
    const uint32_t model = call(rdram, ctx, runtime, 0x2A8AD8u);
    g.st32(g.ld32(obj + 0x14) + 0x5C, model);
    const uint32_t shape = call(rdram, ctx, runtime, 0x2D6FB0u);
    g.st32(g.ld32(obj + 0x14) + 0x60, call(rdram, ctx, runtime, 0x2D6DC0u, {shape}));
    const uint32_t item = g.ld32(obj + 0x14);
    g.st32(g.ld32(g.ld32(item + 0x60) + 0x10), g.ld32(item + 0x5C));
    const uint32_t to = g.ld32(obj + 0x14), from = g.ld32(obj + 0xC);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(to + 0x10 + i, g.ldu64(from + i));
    for (int k = 1; k < 4; ++k) // a1-a3 still hold the last words copied
        setReg64(ctx, 4 + k, g.ldu64(from + 0x20 + 8 * k));
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x14) + 0x10});
    const uint32_t it = g.ld32(obj + 0x14);
    setReg64(ctx, 11, g.ldu64(it + 0x40)); // t3 / t4 hold the copied row
    setReg(ctx, 12, g.ld32(it + 0x48));
    g.stu64(it + 0x64, g.ldu64(it + 0x40));
    g.st32(it + 0x6C, g.ld32(it + 0x48));
    g.st32(g.ld32(g.ld32(g.ld32(obj + 0x14) + 0x60) + 0x10) + 8, g.ld32(obj + 0x14) + 0x10);
    setReg(ctx, 6, g.ld32(obj + 0x14));
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0x14) + 0x60), 0});
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0x14) + 0x60), 0});
    const uint32_t node = g.ld32(g.ld32(obj + 0x14) + 0x60);
    g.st32(node + 8, g.ld32(node + 8) | 0x40);
    const uint32_t owner = g.ld32(obj);
    const uint32_t link = owner != 0 ? owner + 0x44 : 0u;
    g.st32(node + 0x28, link);
    g.st32(obj + 0x14, g.ld32(obj + 0x14) + 0x80);
    ret(ctx, link);
}
} // namespace fn_00105650

// ===== 0x105820 AdvanceField10By12 (was 00105820_AdvanceField10By12.cpp) =====
// 0x105820 AdvanceField10By12(obj): obj+0x14 = 0, obj+0x10 += 12; returns the new +0x10.
#include "ps2x_decomp.h"
namespace fn_00105820 {
PS2X_DECOMP(0x105820, AdvanceField10By12, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x10);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, t1 + 0xC);
    ret(ctx, t1 + 0xC);
}
} // namespace fn_00105820

// ===== 0x105838 ClearFields28And10 (was 00105838_ClearFields28And10.cpp) =====
// 0x105838 ClearFields28And10(obj): obj+0x28 = 0 and obj+0x10 = 0.
#include "ps2x_decomp.h"
namespace fn_00105838 {
PS2X_DECOMP(0x105838, ClearFields28And10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x10, 0);
    retVoid(ctx);
}
} // namespace fn_00105838

// ===== 0x105848 SetHeld24_105848 (was 00105848_SetHeld24_105848.cpp) =====
// 0x105848 SetHeld24_105848(obj, x): when obj->+0x24 is set, func_105900 (0x105900)(obj, it); obj->+0x24 = x;
// when x is set, func_1045D0 (0x1045D0)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00105848 {
PS2X_DECOMP(0x105848, SetHeld24_105848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    if (g.ld32(o + 0x24) != 0)
        call(rdram, ctx, runtime, 0x105900u, {o, g.ld32(o + 0x24)});
    g.st32(o + 0x24, static_cast<uint32_t>(x));
    if (x != 0)
    {
        setReg64(ctx, 4, obj);
        setReg64(ctx, 5, x);
        call(rdram, ctx, runtime, 0x1045D0u);
    }
    retVoid(ctx);
}
} // namespace fn_00105848

// ===== 0x1058A0 SetActive_1058A0 (was 001058a0_SetActive_1058A0.cpp) =====
// 0x1058A0 SetActive_1058A0(obj, on): obj->+0x1C = on; when on and +0x20 is 0, func_1045D0 (0x1045D0)(obj,
// obj->+0x24); when +0x1C ends up 0 and +0x20 is set, func_105900 (0x105900)(obj, obj->+0x24)
#include "ps2x_decomp.h"
namespace fn_001058a0 {
PS2X_DECOMP(0x1058A0, SetActive_1058A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), on = arg(ctx, 1);
    g.st32(obj + 0x1C, on);
    if (on != 0)
    {
        if (g.ld32(obj + 0x20) == 0)
            call(rdram, ctx, runtime, 0x1045D0u, {obj, g.ld32(obj + 0x24)});
        setReg(ctx, 2, g.ld32(obj + 0x1C));
        if (g.ld32(obj + 0x1C) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    setReg(ctx, 2, g.ld32(obj + 0x20));
    if (g.ld32(obj + 0x20) != 0)
        call(rdram, ctx, runtime, 0x105900u, {obj, g.ld32(obj + 0x24)});
    retVoid(ctx);
}
} // namespace fn_001058a0

// ===== 0x105900 ReleaseAll_105900 (was 00105900_ReleaseAll_105900.cpp) =====
// 0x105900 ReleaseAll_105900(obj): when +0x20 is set: for each of the obj->+4 groups (12 bytes each at
// obj->+8: {count, ?, items of 0x80 bytes}) and each of its items, the model item->+0x60 gets func_2AD448 (0x2AD448)
// (model->+0x24, model) and func_199668 (0x199668)(*0x338BC4, model); then +0x20 = 0
#include "ps2x_decomp.h"
namespace fn_00105900 {
PS2X_DECOMP(0x105900, ReleaseAll_105900, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u); // set in the branch delay slot, so also when +0x20 is 0
    if (g.ld32(obj + 0x20) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    for (uint32_t i = 0; i < g.ld32(obj + 4); ++i)
    {
        if (g.ld32(g.ld32(obj + 8) + i * 12) == 0)
            continue;
        for (uint32_t j = 0; j < g.ld32(g.ld32(obj + 8) + i * 12); ++j)
        {
            const uint32_t model = g.ld32(g.ld32(g.ld32(obj + 8) + i * 12 + 8) + j * 0x80 + 0x60);
            call(rdram, ctx, runtime, 0x2AD448u, {g.ld32(model + 0x24), model});
            call(rdram, ctx, runtime, 0x199668u, {mgr, g.ld32(g.ld32(g.ld32(obj + 8) + i * 12 + 8) + j * 0x80 + 0x60)});
        }
        setReg(ctx, 2, 0);
    }
    if (g.ld32(obj + 4) != 0)
        setReg(ctx, 2, 0);
    g.st32(obj + 0x20, 0);
    retVoid(ctx);
}
} // namespace fn_00105900

// ===== 0x105A10 FindItemById60 (was 00105a10_FindItemById60.cpp) =====
// 0x105A10 FindItemById60(obj, id): obj = {.., count +4, groups +8}; each 12-byte group = {n +0, .., items +8 (0x80
// bytes each)}: the +0x70 of the first item whose +0x60 is id (whole register compared), or 0.
#include "ps2x_decomp.h"
namespace fn_00105a10 {
PS2X_DECOMP(0x105A10, FindItemById60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t groups = g.ld32(obj + 4);
    if (groups == 0)
        return ret(ctx, 0);
    uint32_t grp = g.ld32(obj + 8);
    for (uint64_t gi = 0;;)
    {
        const uint32_t n = g.ld32(grp);
        if (n != 0)
        {
            uint32_t item = g.ld32(grp + 8);
            for (uint64_t i = 0;; item += 0x80)
            {
                const uint32_t id = g.ld32(item + 0x60);
                ++i;
                if (sext(id) == reg64(ctx, 5))
                    return ret(ctx, g.ld32(item + 0x70));
                if (!(i < sext(n))) // counts compared unsigned as 64-bit registers
                    break;
            }
        }
        ++gi;
        grp += 0xC;
        if (!(gi < sext(groups)))
            return ret(ctx, 0);
    }
}
} // namespace fn_00105a10

// ===== 0x105A80 Place_105A80 (was 00105a80_Place_105A80.cpp) =====
// 0x105A80 Place_105A80(?, obj, x, a3, pos, y): copies the 12 bytes at pos to the stack, replaced by
// (0, 1.0f, 0) when method 0xB0 of obj (vtable at +4) with (obj, x, a3, pos, y) returns nonzero; then method 0x100 of
// obj with (x, the stack vector, y)
#include "ps2x_decomp.h"
namespace fn_00105a80 {
PS2X_DECOMP(0x105A80, Place_105A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), x = arg(ctx, 2), a3 = arg(ctx, 3), pos = arg(ctx, 4), y = arg(ctx, 5);
    const Frame frame(ctx, 0x50);
    g.stu64(frame.at(0), g.ldu64(pos));
    g.st32(frame.at(8), g.ld32(pos + 8));
    const uint32_t vtable = g.ld32(obj + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, obj, x, a3, pos, y});
    if (reg(ctx, 2) != 0)
    {
        ctx->f[1] = 0.0f;
        ctx->f[0] = 1.0f;
        g.stf(frame.at(0), 0.0f);
        g.stf(frame.at(4), 1.0f);
        g.stf(frame.at(8), 0.0f);
    }
    const uint32_t vtable2 = g.ld32(obj + 0x4);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x100));
    const uint32_t method2 = g.ld32(vtable2 + 0x104);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2, x, frame.at(0), y});
    retVoid(ctx);
}
} // namespace fn_00105a80

// ===== 0x105B28 CallDoNothing_105B28 (was 00105b28_CallDoNothing_105B28.cpp) =====
// 0x105B28 CallDoNothing_105B28(): DoNothing_105560 (0x105560)(1, 0xFFFF); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00105b28 {
PS2X_DECOMP(0x105B28, CallDoNothing_105B28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x105560u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00105b28

// ===== 0x105B48 BlendMorphTargets_105B48 (was 00105b48_BlendMorphTargets_105B48.cpp) =====
// 0x105B48 BlendMorphTargets_105B48(obj): blends the morph targets of obj's geometry (+0x18). The plugin data at
// geometry + [0x6B3860] holds the target count, the target list (0x40 each) and the last weights; the new weights are
// at
// obj + [0x6B386C]. For each target whose weight changed it locks the geometry (RpGeometryLock_256620 with the
// target's
// lock flags) and adds (new - old) times the target's deltas: positions (flag 0x2), normals (0x10), RGBA bytes (0x8,
// taking off old * c and adding new * c, each cut to a whole number) and UVs (0x4). A run list (+0x10, length +0x14)
// says which vertices: a byte with the top bit applies the next (b & 0x7F) vertices, else skips that many. Then
// _256670 unlocks it and the weight is kept as the last one. Gives back obj.PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00105b48 {
PS2X_DECOMP(0x105B48, BlendMorphTargets_105B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xE0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t geo = g.ld32(obj + 0x18);
    const uint32_t morph = g.ld32(geo + g.ld32(0x6B3860u)); // count, targets, last weights
    const uint32_t weightsAt = obj + g.ld32(0x6B386Cu);
    if (morph == 0 || g.ld32(weightsAt) == 0)
    {
        setReg(ctx, 2, obj);
        retVoid(ctx);
        return;
    }
    const uint32_t keyFrame = g.ld32(geo + 0x5C);
    const uint32_t positions = g.ld32(keyFrame + 0x14), normals = g.ld32(keyFrame + 0x18);
    const uint32_t colors = g.ld32(geo + 0x30), uvs = g.ld32(geo + 0x34);

    // walks a target's run list, calling apply(vertex, n) for each changed vertex (n counts them from 0)
    struct Walk
    {
        bool any = false;  // the list was not empty
        uint32_t done = 0; // vertices changed
        uint32_t end = 0;  // the bytes read
        uint32_t last = 0; // how far the last byte's run got (0 after a skip)
    };
    auto walk = [&](uint32_t runs, auto &&apply) {
        Walk w;
        uint32_t count = g.ld32(runs + 4);
        if (count == 0)
            return w;
        w.any = true;
        uint32_t vertex = 0;
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint8_t b = g.ld8(g.ld32(runs) + i);
            w.last = 0;
            if ((b & 0x80) == 0)
            {
                vertex += b & 0x7F;
                continue;
            }
            if ((b & 0x7F) == 0)
                continue;
            do
            {
                apply(vertex, w.done);
                ++vertex;
                ++w.done;
                ++w.last;
            } while (w.last < (g.ld8(g.ld32(runs) + i) & 0x7Fu));
            count = g.ld32(runs + 4);
        }
        w.end = count;
        return w;
    };
    // the registers a walk leaves (the unlock call reads them)
    auto leftovers = [&](const Walk &w) {
        setReg(ctx, 9, w.any ? w.end : 0); // t1
        if (!w.any)
            return;
        setReg(ctx, 10, w.last); // t2
        setReg(ctx, 11, w.end);  // t3
    };
    // adds delta times a list of float vectors (size floats each) onto the vertices' ones
    auto addVectors = [&](uint32_t runs, uint32_t from, uint32_t onto, uint32_t size, float delta) {
        return walk(runs, [&](uint32_t vertex, uint32_t n) {
            const uint32_t src = from + n * size * 4, dst = onto + vertex * size * 4;
            for (uint32_t c = 0; c < size; ++c)
                g.stf(dst + 4 * c, FPU_ADD_S(g.ldf(dst + 4 * c), FPU_MUL_S(delta, g.ldf(src + 4 * c))));
        });
    };

    for (uint32_t k = 0; k < g.ld32(morph); ++k)
    {
        const float now = g.ldf(g.ld32(weightsAt) + 4 * k);
        const float was = g.ldf(g.ld32(morph + 8) + 4 * k);
        if (!setCC(ctx, FPU_C_EQ_S(now, was)))
        {
            const float delta = FPU_SUB_S(now, was);
            const uint32_t target = g.ld32(morph + 4) + k * 0x40;
            const uint32_t runs = target + 0x10;
            const uint32_t movePos = g.ld32(target + 0x20), moveNormal = g.ld32(target + 0x24);
            const uint32_t moveColor = g.ld32(target + 0x28), moveUv = g.ld32(target + 0x2C);
            setReg(ctx, 6, k + 1); // a2: left from the loop
            call(rdram, ctx, runtime, 0x256620u, {geo, g.ld32(target + 0xC)});
            if (g.ld32(target + 8) & 0x2)
            {
                const Walk w = addVectors(runs, movePos, positions, 3, delta);
                leftovers(w);
                if (w.any)
                {
                    setReg(ctx, 7, 0xC);          // a3
                    setReg(ctx, 6, w.done * 0xC); // a2
                }
            }
            if (g.ld32(target + 8) & 0x10)
            {
                const Walk w = addVectors(runs, moveNormal, normals, 3, delta);
                leftovers(w);
                if (w.any)
                {
                    setReg(ctx, 7, 0xC);
                    setReg(ctx, 6, w.done * 0xC);
                }
            }
            if (g.ld32(target + 8) & 0x8)
            {
                // each byte: take off the old weight's share and add the new one's, both cut to whole numbers
                int32_t lastBlue = 0;
                uint32_t lastDst = 0;
                const Walk w = walk(runs, [&](uint32_t vertex, uint32_t n) {
                    const uint32_t src = moveColor + 4 * n, dst = colors + 4 * vertex;
                    const float oldW = g.ldf(g.ld32(morph + 8) + 4 * k), newW = g.ldf(g.ld32(weightsAt) + 4 * k);
                    int32_t out[4];
                    for (int c = 3; c >= 0; --c)
                        out[c] = g.ld8(dst + c) - cvtWS(FPU_MUL_S(oldW, FPU_CVT_S_W(g.ld8(src + c))));
                    for (int c = 3; c >= 0; --c)
                    {
                        out[c] += cvtWS(FPU_MUL_S(newW, FPU_CVT_S_W(g.ld8(src + c))));
                        g.st8(dst + c, static_cast<uint8_t>(out[c]));
                    }
                    lastBlue = out[0];
                    lastDst = dst + 4;
                });
                leftovers(w);
                if (w.done != 0)
                {
                    setReg(ctx, 6, static_cast<uint32_t>(lastBlue)); // a2
                    setReg(ctx, 7, lastDst);                         // a3
                    setReg(ctx, 8, moveColor + 4 * w.done);          // t0
                }
            }
            if (g.ld32(target + 8) & 0x4)
                leftovers(addVectors(runs, moveUv, uvs, 2, delta));
            call(rdram, ctx, runtime, 0x256670u, {geo});
        }
        // keep the weight as the last one
        ctx->f[0] = g.ldf(g.ld32(weightsAt) + 4 * k);
        g.stf(g.ld32(morph + 8) + 4 * k, ctx->f[0]);
    }
    setReg(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00105b48

// ===== 0x106178 StepEffect_106178 (was 00106178_StepEffect_106178.cpp) =====
// 0x106178 StepEffect_106178(obj, f12): for the effect +0x4BC (not -1; entries 0x78 bytes, handle at +0x70) by
// the state +0x4B8: 1 moves to 2; 2 sets the speed func_27EE88 (0x27EE88)(handle, f12 times the float +0x4C0); 3
// stops
// it: func_27F1C0 (0x27F1C0)(h, 0, 0), func_27EBF0 (0x27EBF0)(h, 0), h->+0x48 = the word at h + *0x6B386C + 8 (which
// is
// cleared), the func_27E428 (0x27E428)(h->+0x18) words at func_27F108 (0x27F108)(h) are cleared and +0x18's +0x58 is
// freed (func_24CD58 (0x24CD58)), func_105B48 (0x105B48)(h) and +0x4B8 = 0. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00106178 {
PS2X_DECOMP(0x106178, StepEffect_106178, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = ctx->f[12];
    const uint32_t index = g.ld32(obj + 0x4BC);
    if (index == 0xFFFFFFFFu)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t state = g.ld32(obj + 0x4B8);
    const uint32_t entry = index * 0x78;
    const uint32_t handle = g.ld32(obj + entry + 0x70);
    if (state == 0 || handle == 0)
    {
        ret(ctx, 0x78);
        return;
    }
    if (state == 2)
    {
        ctx->f[12] = FPU_MUL_S(ctx->f[0], g.ldf(obj + 0x4C0));
        (static_cast<void>(call(rdram, ctx, runtime, 0x27EE88u, {handle})), retVoid(ctx));
        return;
    }
    if (static_cast<int32_t>(state) < 3)
    {
        if (state == 1)
            g.st32(obj + 0x4B8, 2);
        ret(ctx, 1);
        return;
    }
    if (state != 3)
    {
        ret(ctx, 3);
        return;
    }
    const uint32_t h = g.ld32(obj + entry + 4 + 0x6C);
    if (h == 0)
    {
        g.st32(obj + 0x4B8, 0);
        ret(ctx, obj + entry + 4);
        return;
    }
    call(rdram, ctx, runtime, 0x27F1C0u, {h, 0, 0});
    call(rdram, ctx, runtime, 0x27EBF0u, {h, 0});
    const uint32_t slot = h + g.ld32(0x6B386Cu);
    g.st32(h + 0x48, g.ld32(slot + 8));
    g.st32(slot + 8, 0);
    const uint32_t sub = g.ld32(h + 0x18);
    if (sub != 0)
    {
        const uint32_t n = call(rdram, ctx, runtime, 0x27E428u, {sub});
        const uint32_t words = call(rdram, ctx, runtime, 0x27F108u, {h});
        for (uint32_t i = 0; i < n; ++i)
            g.st32(words + 4 * i, 0);
        if (g.ld32(sub + 0x58) != 0)
        {
            call(rdram, ctx, runtime, 0x24CD58u, {g.ld32(sub + 0x58)});
            g.st32(sub + 0x58, 0);
        }
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x105B48u, {h});
    g.st32(obj + 0x4B8, 0);
    ret(ctx, v0);
}
} // namespace fn_00106178

// ===== 0x1062F0 ReleaseObjectData_1062F0 (was 001062f0_ReleaseObjectData_1062F0.cpp) =====
// 0x1062F0 ReleaseObjectData_1062F0(obj, owner): a callback (registered at 0x106990; funcs2 starts it 4 words early
// at
// 0x1062E0, a dead tail). For obj's data +0x18: clears its plugin array (GetOrCreatePluginArray_27F108, the count
// from GetPluginObjectFirstWord_27E428) and frees its resource +0x58 (ResourceEntryFree_24CD58). An owner not yet
// done (+0x4B4 clear) goes to state 3 (SetState4B8To3_106AC0). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001062f0 {
PS2X_DECOMP(0x1062F0, ReleaseObjectData_1062F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), owner = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    if (obj == 0)
    {
        ret(ctx, obj);
        return;
    }
    const uint32_t data = g.ld32(obj + 0x18);
    if (data != 0)
    {
        const uint32_t count = call(rdram, ctx, runtime, 0x27E428u, {data});
        const uint32_t words = call(rdram, ctx, runtime, 0x27F108u, {obj});
        uint32_t i = 0;
        setReg(ctx, 4, 0);
        for (; i < count; ++i)
            g.st32(words + 4 * i, 0);
        if (count != 0)
        {
            setReg(ctx, 4, i);
            setReg(ctx, 3, words + 4 * i);
            setReg(ctx, 2, 0);
        }
        const uint32_t resource = g.ld32(data + 0x58);
        if (resource != 0)
        {
            call(rdram, ctx, runtime, 0x24CD58u, {resource});
            g.st32(data + 0x58, 0);
        }
    }
    if (owner != 0 && g.ld32(owner + 0x4B4) == 0)
        call(rdram, ctx, runtime, 0x106AC0u, {owner});
    ret(ctx, obj);
}
} // namespace fn_001062f0

// ===== 0x1063B8 Init10Slots (was 001063b8_Init10Slots.cpp) =====
// 0x1063B8 Init10Slots(obj, x): 10 slots of 0x78 bytes from obj + 4: each memset (0x3124F4) to 0, then +0x68
// = 4 and +0x74 = -1; then 0x106448(obj, x); returns obj (all 64 bits)
#include "ps2x_decomp.h"
namespace fn_001063b8 {
PS2X_DECOMP(0x1063B8, Init10Slots, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t e = obj + 4 + i * 0x78;
        call(rdram, ctx, runtime, 0x3124F4u, {e, 0, 0x78});
        g.st32(e + 0x68, 4);
        g.st32(e + 0x74, 0xFFFFFFFFu);
    }
    call(rdram, ctx, runtime, 0x106448u, {obj, x});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_001063b8

// ===== 0x106448 ResetState4B4 (was 00106448_ResetState4B4.cpp) =====
// 0x106448 ResetState4B4(obj, value): obj+0x4C4 = value, the float +0x4C0 = 1.0, +0x4BC = -1, +0, +0x4B4, +0x4B8 = 0;
// returns -1.
#include "ps2x_decomp.h"
namespace fn_00106448 {
PS2X_DECOMP(0x106448, ResetState4B4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x4C4, value);
    g.stf(obj + 0x4C0, 1.0f);
    g.st32(obj + 0x4BC, 0xFFFFFFFFu);
    g.st32(obj, 0);
    g.st32(obj + 0x4B4, 0);
    g.st32(obj + 0x4B8, 0);
    ctx->f[0] = 1.0f;
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00106448

// ===== 0x106478 CallIfBit0_106478 (was 00106478_CallIfBit0_106478.cpp) =====
// 0x106478 CallIfBit0_106478(a0, flags): when bit 0 of flags is set, func_2022E0 (0x2022E0)(a0, 1); a1 is
// left as flags & 1 either way
#include "ps2x_decomp.h"
namespace fn_00106478 {
PS2X_DECOMP(0x106478, CallIfBit0_106478, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00106478

// ===== 0x1064A0 AddEntry_1064A0 (was 001064a0_AddEntry_1064A0.cpp) =====
// 0x1064A0 AddEntry_1064A0(obj, x): with fewer than 10 entries (obj->+0): when func_2018F0 (0x2018F0)(x, &a,
// 0, &b) finds r, func_197160 (0x197160)(0x6898B0, a) is set, b is set and func_106760 (0x106760)(obj, b) is -1 (not
// there yet): a new entry e at obj + 4 + count * 0x78 gets +0x70 = r->+0x18, the 0x30-byte name b (func_206E68
// (0x206E68)(e, b, 0x30)), +0x30 = func_197100 (0x197100)(e, 0x30), func_106598 (0x106598)(obj, e), and the count
// goes up; returns 1 when added, else 0
#include "ps2x_decomp.h"
namespace fn_001064a0 {
PS2X_DECOMP(0x1064A0, AddEntry_1064A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    if (g.ld32(obj) >= 10)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x2018F0u, {x, frame.at(0), 0, frame.at(4)});
    if (r == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x197160u, {0x6898B0u, g.ld32(frame.at(0))}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t b = g.ld32(frame.at(4));
    if (b == 0 || call(rdram, ctx, runtime, 0x106760u, {obj, b}) != 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t e = obj + g.ld32(obj) * 0x78 + 4;
    g.st32(e + 0x70, g.ld32(r + 0x18));
    call(rdram, ctx, runtime, 0x206E68u, {e, g.ld32(frame.at(4)), 0x30});
    g.st32(e + 0x30, call(rdram, ctx, runtime, 0x197100u, {e, 0x30}));
    call(rdram, ctx, runtime, 0x106598u, {obj, e});
    g.st32(obj, g.ld32(obj) + 1);
    ret(ctx, 1);
}
} // namespace fn_001064a0

// ===== 0x106598 SplitName_106598 (was 00106598_SplitName_106598.cpp) =====
// 0x106598 SplitName_106598(owner, rec): for a record of kind rec->+0x68 = 4, its name "a.b..." is split at
// the dots with the string helpers in the table at 0x73108C (strchr at +0x1C, strncpy at +0xC): the part before the
// first dot is copied to rec + 0x34, rec->+0x64 = func_197100 (0x197100)(that, its length), rec->+0x68 =
// func_195310 (0x195310)(the part after it, its length up to the next dot); then (every kind) rec->+0x6C =
// func_195160 (0x195160)(owner->+0x4C4, rec->+0x68)
#include "ps2x_decomp.h"
namespace fn_00106598 {
PS2X_DECOMP(0x106598, SplitName_106598, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), rec = arg(ctx, 1);
    if (g.ld32(rec + 0x68) == 4)
    {
        const uint32_t dot = call(rdram, ctx, runtime, g.ld32(0x7310A8u), {rec, '.'});
        const uint32_t rest = dot + 1;
        const uint32_t dot2 = call(rdram, ctx, runtime, g.ld32(0x7310A8u), {rest, '.'});
        const uint32_t len = dot - rec;
        const uint32_t len2 = dot2 - 1 - dot;
        call(rdram, ctx, runtime, g.ld32(0x731098u), {rec + 0x34, rec, len});
        g.st8(rec + 0x34 + len, 0);
        g.st32(rec + 0x64, call(rdram, ctx, runtime, 0x197100u, {rec + 0x34, len, len}));
        g.st32(rec + 0x68, call(rdram, ctx, runtime, 0x195310u, {rest, len2}));
    }
    g.st32(rec + 0x6C, call(rdram, ctx, runtime, 0x195160u, {g.ld32(owner + 0x4C4), g.ld32(rec + 0x68)}));
    retVoid(ctx);
}
} // namespace fn_00106598

// ===== 0x106690 FindEntry_106690 (was 00106690_FindEntry_106690.cpp) =====
// 0x106690 FindEntry_106690(obj, id): func_1069B8 (0x1069B8)(obj, id) first when +0x4B8 is set; returns 1
// when the entry id is found among the obj->+0 entries of 0x78 bytes at +0x78 (word +0 of each), trying the
// remembered
// index +0x4BC first and remembering a newly found one; an id of -1 is never looked for
#include "ps2x_decomp.h"
namespace fn_00106690 {
PS2X_DECOMP(0x106690, FindEntry_106690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), id = arg(ctx, 1);
    if (g.ld32(obj + 0x4B8) != 0)
        call(rdram, ctx, runtime, 0x1069B8u, {obj, id});
    const uint32_t last = g.ld32(obj + 0x4BC);
    if (last != 0xFFFFFFFFu && g.ld32(obj + last * 0x78 + 0x78) == id)
    {
        ret(ctx, 1);
        return;
    }
    if (id != 0xFFFFFFFFu)
    {
        const uint32_t count = g.ld32(obj);
        for (uint32_t i = 0; i < count; ++i)
        {
            if (g.ld32(obj + i * 0x78 + 0x78) == id)
            {
                g.st32(obj + 0x4BC, i);
                ret(ctx, 1);
                return;
            }
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00106690

// ===== 0x106760 FindEntry78ByName (was 00106760_FindEntry78ByName.cpp) =====
// 0x106760 FindEntry78ByName(tab, name): -1 for no name (all 64 bits) or an empty table; h = IdHash
// (0x197100)(name, 0x30); returns the index of the first of the tab->+0 entries at tab + 4 (0x78 bytes each, the
// name at +0, its hash at +0x30, compared as whole 64-bit registers) with that hash and StrEqualNoCase (0x1971A0)(
// entry, name) non-zero (all 64 bits); else -1
#include "ps2x_decomp.h"
namespace fn_00106760 {
PS2X_DECOMP(0x106760, FindEntry78ByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    const uint64_t nameWhole = reg64(ctx, 5);
    if (nameWhole == 0 || g.ld32(tab) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    setReg64(ctx, 4, nameWhole);
    setReg(ctx, 5, 0x30u);
    call(rdram, ctx, runtime, 0x197100u);
    const uint64_t h = reg64(ctx, 2);
    uint32_t e = tab + 4;
    for (uint32_t i = 0; i < g.ld32(tab); ++i, e += 0x78)
    {
        if (sext(g.ld32(e + 0x30)) != h)
            continue;
        setReg(ctx, 4, e);
        setReg64(ctx, 5, nameWhole);
        call(rdram, ctx, runtime, 0x1971A0u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00106760

// ===== 0x106820 SelectByName_106820 (was 00106820_SelectByName_106820.cpp) =====
// 0x106820 SelectByName_106820(obj, name): func_1069B8 (0x1069B8)(obj, name) first when +0x4B8 is set; then,
// with entries (obj->+0), +0x4B8 clear and name set: +0x4BC = -1, h = func_197100 (0x197100)(name, 0x30), and the
// first entry i (0x78 bytes from obj + 4) whose hash +0x64 is h and whose name +0x34 matches (func_1971A0 (0x1971A0))
// becomes +0x4BC and is started (func_106930 (0x106930)(obj)), returning 1; else 0
#include "ps2x_decomp.h"
namespace fn_00106820 {
PS2X_DECOMP(0x106820, SelectByName_106820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (g.ld32(obj + 0x4B8) != 0)
        call(rdram, ctx, runtime, 0x1069B8u, {obj, name});
    if (g.ld32(obj) == 0 || g.ld32(obj + 0x4B8) != 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0x4BC, 0xFFFFFFFFu);
    if (name == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t h = call(rdram, ctx, runtime, 0x197100u, {name, 0x30});
    for (uint32_t i = 0; i < g.ld32(obj); ++i)
    {
        const uint32_t entry = obj + 4 + i * 0x78;
        if (g.ld32(entry + 0x64) != h)
            continue;
        if (call(rdram, ctx, runtime, 0x1971A0u, {entry + 0x34, name}) == 0)
            continue;
        g.st32(obj + 0x4BC, i);
        call(rdram, ctx, runtime, 0x106930u, {obj});
        ret(ctx, 1);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_00106820

// ===== 0x106928 SetField4B4_106928 (was 00106928_SetField4B4_106928.cpp) =====
// 0x106928 SetField4B4_106928(obj, value): the word at +0x4B4 of the object = value.
#include "ps2x_decomp.h"
namespace fn_00106928 {
PS2X_DECOMP(0x106928, SetField4B4_106928, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x4B4, value);
    retVoid(ctx);
}
} // namespace fn_00106928
