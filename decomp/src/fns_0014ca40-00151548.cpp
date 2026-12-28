// Hand-written game functions 0x14CA40 to 0x151548 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x14CA40 Attach_14CA40
//   0x14CB50 ApplyTintToModel
//   0x14CD08 CallMemset_14CD08
//   0x14CD28 AddPairAndCopyMatrices
//   0x14CF08 AddNext_14CF08
//   0x14CF78 SetFlag4ReturnFirst_14CF78
//   0x14CFC0 Destroy_14CFC0
//   0x14D098 CallOnField8_14D098
//   0x14D0C8 Finish_14D0C8
//   0x14D140 GetPartOf8
//   0x14D160 GetPart20Data
//   0x14D180 SetMatrix_14D180
//   0x14D290 SetVec140Flags
//   0x14D2C0 PrepareAndApply_14D2C0
//   0x14D308 Flush_14D308
//   0x14D390 AddByte62Flags_14D390
//   0x14D3D0 DropTarget_14D3D0
//   0x14D428 HandleMessage_14D428
//   0x14D4A8 InitObject14D4A8
//   0x14D5F0 SetFacing14D5F0
//   0x14D788 UpdateFlyCamera_14D788
//   0x14DEE8 SetLookBasis
//   0x14E050 Start_14E050
//   0x14E2B8 Finish_14E2B8
//   0x14E4B0 HitTest_14E4B0
//   0x14EDA0 FileStatics_14EDA0
//   0x14EE08 GetPositionAndW_14EE08
//   0x14EE38 CopyMatrix140_14EE38
//   0x14EEC0 SetIdentity14EEC0
//   0x14EF18 Destroy_14EF18
//   0x14EFA0 InitCamera14EFA0
//   0x14F080 Call24BCD0Ex_14F080
//   0x14F130 SetFieldBC_14F130
//   0x14F138 SetFieldA0AndRate
//   0x14F150 CallReturn0Ex_14F150
//   0x14F1D0 ReleaseFieldD8_14F1D0
//   0x14F208 ClearFieldD8IfMatch
//   0x14F220 CopyFloatTo94
//   0x14F230 GetFieldE8_14F230
//   0x14F238 DoNothing_14F238
//   0x14F240 SetFieldE0_14F240
//   0x14F248 AddVec7CSave88
//   0x14F298 StaticConstructors_14F298
//   0x14F2B8 Construct_14F2B8
//   0x14F418 ClearLists_14F418
//   0x14F540 Destruct_14F540
//   0x14F790 OnMessage_14F790
//   0x14F938 StartCamera_14F938
//   0x150018 FileStatics_150018
//   0x1500B0 InitObject1500B0
//   0x150158 Destroy_150158
//   0x150190 FillPool_150190
//   0x150228 CreateSingletonAndStart_150228
//   0x150270 CallSwapped_150270
//   0x150298 SetIdentity_150298
//   0x1502F0 ClearFieldD8IfSet_1502F0
//   0x150318 ForEachChild180
//   0x150368 FreeAll_150368
//   0x150448 UpdateAll_150448
//   0x150540 StaticConstructors_150540
//   0x150560 StaticDestructors_150560
//   0x150580 Overlaps_150580
//   0x150648 CanTouch_150648
//   0x150790 ShapesOverlap
//   0x150A60 Construct_150A60
//   0x150B78 DestroyObject692318_150B78
//   0x150D68 AddSlot_150D68
//   0x150F20 UpdateTouchObjects_150F20
//   0x151100 StepTimedMotion
//   0x151268 FileStatics_151268
//   0x1512A8 CreatePool_1512A8
//   0x151360 TakeFreeNode2
//   0x1513F8 ReleaseNode2894
//   0x1514A8 HandleMessage_1514A8
//   0x151548 ReleaseAll_151548

// ===== 0x14CA40 Attach_14CA40 (was 0014ca40_Attach_14CA40.cpp) =====
// 0x14CA40 Attach_14CA40(obj, part, on): for part->+0 set, a = func_25E7D8 (0x25E7D8)(it) != 0: with on set
// and not yet attached: func_17BA40 (0x17BA40)(*0x33870C, part->+0, (*0x33870C)->+0xC), func_1058A0 (0x1058A0)
// (part->+0xC, 1) when set, the sound {*0x6B4778, part->+0} sent (func_1FF460 (0x1FF460)), and obj->+0x150 = 0;
// with on 0 and attached: func_17BA68 (0x17BA68)(*0x33870C, part->+0), func_1058A0(part->+0xC, 0) when set, the
// sound {*0x6B4780, part->+0} sent; each send skipped when the handle is the "none" handle *0x701A70 or its word +0
// is 0
#include "ps2x_decomp.h"
namespace fn_0014ca40 {
PS2X_DECOMP(0x14CA40, Attach_14CA40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), part = arg(ctx, 1), on = arg(ctx, 2);
    const Frame frame(ctx, 0x50);
    if (g.ld32(part) == 0)
    {
        retVoid(ctx);
        return;
    }
    const bool attached = call(rdram, ctx, runtime, 0x25E7D8u, {g.ld32(part)}) != 0;
    setReg(ctx, 2, attached ? 1u : 0u);
    if (on != 0 ? attached : !attached)
    {
        if (on == 0)
            setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t player = g.ld32(0x33870Cu);
    if (on != 0)
        call(rdram, ctx, runtime, 0x17BA40u, {player, g.ld32(part), g.ld32(player + 0xC)});
    else
        call(rdram, ctx, runtime, 0x17BA68u, {player, g.ld32(part)});
    if (g.ld32(part + 0xC) != 0)
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(part + 0xC), on != 0 ? 1u : 0u});
    setReg(ctx, 2, 0x6B0000u);
    const uint32_t handle = g.ld32(on != 0 ? 0x6B4778u : 0x6B4780u);
    const uint32_t item = g.ld32(part);
    setReg(ctx, 4, g.ld32(0x701A70u));
    setReg(ctx, 5, item);
    setReg(ctx, 6, handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        setReg(ctx, 4, frame.at(0));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), item);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), item, handle});
        }
    }
    if (on != 0)
        g.st32(obj + 0x150, 0);
    retVoid(ctx);
}
} // namespace fn_0014ca40

// ===== 0x14CB50 ApplyTintToModel (was 0014cb50_ApplyTintToModel.cpp) =====
// 0x14CB50 ApplyTintToModel(obj): with a model obj->+0x120 that GetAtGpOffset (0x25E8F8) says is ready (0)
// and an owner obj->+0x20: the colour bytes at 0x6B4128 become floats 0..1 at obj->+0x124 (r, g, b, a); then
// Reparent (0x22B5A8)(model, owner->+4), SetFloat14AndLink (0x2570E8)(model, *0x735060), SetRangeAllSame
// (0x257128)(model, obj + 0x124) and Call25E7F8OnItem (0x17BAA8)(*0x33870C, model, (*0x33870C)->+0xC); returns
// what the last call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014cb50 {
PS2X_DECOMP(0x14CB50, ApplyTintToModel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    if (g.ld32(obj + 0x120) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x120)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t owner = g.ld32(obj + 0x20);
    if (owner == 0)
    {
        retVoid(ctx);
        return;
    }
    // the game copies the 4 colour bytes through two stack words byte by byte
    const uint32_t colour = g.ld32(0x6B4128u);
    g.st32(frame.at(0x10), colour);
    g.st32(frame.at(0), colour);
    const float level = g.ldf(0x735060u);
    const uint32_t model = g.ld32(obj + 0x120);
    auto unit = [&](uint32_t byte) { return FPU_DIV_S(FPU_CVT_S_W(g.ld8(frame.at(byte))), asFloat(0x437F0000u)); };
    const float c1 = unit(1), c3 = unit(3), c0 = unit(0), c2 = unit(2);
    g.stf(obj + 0x128, c1);
    g.stf(obj + 0x130, c3);
    g.stf(obj + 0x124, c0);
    g.stf(obj + 0x12C, c2);
    call(rdram, ctx, runtime, 0x22B5A8u, {model, g.ld32(owner + 4)});
    ctx->f[12] = level;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x120), obj + 0x124});
    const uint32_t scene = g.ld32(0x33870Cu);
    call(rdram, ctx, runtime, 0x17BAA8u, {scene, g.ld32(obj + 0x120), g.ld32(scene + 0xC)});
    retVoid(ctx);
}
} // namespace fn_0014cb50

// ===== 0x14CD08 CallMemset_14CD08 (was 0014cd08_CallMemset_14CD08.cpp) =====
// 0x14CD08 CallMemset_14CD08(): memset (0x3124F4)(a0 as it came, 0, 24); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014cd08 {
PS2X_DECOMP(0x14CD08, CallMemset_14CD08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 24u);
    call(rdram, ctx, runtime, 0x3124F4u);
    retVoid(ctx);
}
} // namespace fn_0014cd08

// ===== 0x14CD28 AddPairAndCopyMatrices (was 0014cd28_AddPairAndCopyMatrices.cpp) =====
// 0x14CD28 AddPairAndCopyMatrices(obj, list): with both and fewer than 8 entries in list->+0: list->+8[n] =
// obj->+4; 0x255FC0(obj passed on, list->+4[n]); the 0x40 bytes at +0x10 of list->+8[n] go to +0x10 of list->+4[n],
// then the 0x40 bytes of 0x226528(list->+8[n]) go to 0x226528(list->+4[n]); the count goes up; returns obj
#include "ps2x_decomp.h"
namespace fn_0014cd28 {
PS2X_DECOMP(0x14CD28, AddPairAndCopyMatrices, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0), list = arg(ctx, 1);
    // 0x20 bytes, read in full before any is written (as the game's four 64-bit loads and stores)
    auto copy20 = [&](uint32_t dst, uint32_t src) {
        uint64_t w[4];
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ldu64(src + i * 8);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + i * 8, w[i]);
    };
    auto entry = [&](uint32_t table) { return g.ld32(g.ld32(list + table) + g.ld32(list) * 4); };
    if (obj == 0 || list == 0 || !(static_cast<int32_t>(g.ld32(list)) < 8))
    {
        setReg64(ctx, 2, objWhole);
        retVoid(ctx);
        return;
    }
    g.st32(g.ld32(list) * 4 + g.ld32(list + 8), g.ld32(obj + 4));
    setReg(ctx, 5, entry(4));
    call(rdram, ctx, runtime, 0x255FC0u);
    {
        const uint32_t to = entry(4), from = entry(8);
        copy20(to + 0x10, from + 0x10);
        copy20(to + 0x30, from + 0x30);
    }
    const uint32_t to = call(rdram, ctx, runtime, 0x226528u, {entry(4)});
    const uint32_t from = call(rdram, ctx, runtime, 0x226528u, {entry(8)});
    copy20(to + 0, from + 0);
    copy20(to + 0x20, from + 0x20);
    g.st32(list, g.ld32(list) + 1);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0014cd28

// ===== 0x14CF08 AddNext_14CF08 (was 0014cf08_AddNext_14CF08.cpp) =====
// 0x14CF08 AddNext_14CF08(obj, list): when both are set and list's count (+0) is below 8, func_255FC0
// (0x255FC0)(obj, entry count of the table at list->+8) and the count goes up; returns obj
#include "ps2x_decomp.h"
namespace fn_0014cf08 {
PS2X_DECOMP(0x14CF08, AddNext_14CF08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t list = arg(ctx, 1);
    if (obj != 0 && list != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(list));
        if (n < 8)
        {
            call(rdram, ctx, runtime, 0x255FC0u, {static_cast<uint32_t>(obj), g.ld32((n << 2) + g.ld32(list + 8))});
            g.st32(list, g.ld32(list) + 1);
        }
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0014cf08

// ===== 0x14CF78 SetFlag4ReturnFirst_14CF78 (was 0014cf78_SetFlag4ReturnFirst_14CF78.cpp) =====
// 0x14CF78 SetFlag4ReturnFirst_14CF78(obj, on): SetFlag4At2_1DA868 (0x1DA868)(obj, on != 0); returns obj
#include "ps2x_decomp.h"
namespace fn_0014cf78 {
PS2X_DECOMP(0x14CF78, SetFlag4ReturnFirst_14CF78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 5, reg64(ctx, 5) != 0 ? 1 : 0);
    call(rdram, ctx, runtime, 0x1DA868u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0014cf78

// ===== 0x14CFC0 Destroy_14CFC0 (was 0014cfc0_Destroy_14CFC0.cpp) =====
// 0x14CFC0 Destroy_14CFC0(obj, flags): a destructor: vtable +4 = 0x691E48, func_14D3D0 (0x14D3D0)(obj),
// func_2577D0 (0x2577D0)(obj->+0x120), the message 0x6F8908 unregistered from obj (func_1FEC30 (0x1FEC30)),
// func_14C950 (0x14C950)(obj, part) for the parts at +8, +0x20, +0x38, each of the obj->+0x158 items at +0x15C
// released (func_104320 (0x104320)(item, 3) when set) and cleared, +0x158 = 0, then the base destructor func_1FF188
// (0x1FF188)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0014cfc0 {
PS2X_DECOMP(0x14CFC0, Destroy_14CFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 4, 0x691E48u);
    call(rdram, ctx, runtime, 0x14D3D0u, {obj});
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8908u});
    for (const uint32_t at : {8u, 0x20u, 0x38u})
        call(rdram, ctx, runtime, 0x14C950u, {obj, obj + at});
    setReg(ctx, 2, g.ld32(obj + 0x158));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x158)); ++i)
    {
        const uint32_t slot = obj + 0x15C + static_cast<uint32_t>(i) * 4;
        if (g.ld32(slot) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(slot), 3});
        g.st32(slot, 0);
        setReg(ctx, 2, 0);
    }
    g.st32(obj + 0x158, 0);
    call(rdram, ctx, runtime, 0x1FF188u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0014cfc0

// ===== 0x14D098 CallOnField8_14D098 (was 0014d098_CallOnField8_14D098.cpp) =====
// 0x14D098 CallOnField8_14D098(obj, on): when obj->+0x8 is set, func_255168 (0x255168)(it, 0x14CF78, on
// != 0); returns what that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"
namespace fn_0014d098 {
PS2X_DECOMP(0x14D098, CallOnField8_14D098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t target = g.ld32(arg(ctx, 0) + 8);
    const uint64_t on = reg64(ctx, 5);
    setReg(ctx, 4, target);
    setReg64(ctx, 6, on);
    if (target != 0)
        call(rdram, ctx, runtime, 0x255168u, {target, 0x14CF78u, on != 0 ? 1u : 0u});
    retVoid(ctx);
}
} // namespace fn_0014d098

// ===== 0x14D0C8 Finish_14D0C8 (was 0014d0c8_Finish_14D0C8.cpp) =====
// 0x14D0C8 Finish_14D0C8(obj, a1, x): func_14D180 (0x14D180)(obj, a1, x); with s = 2 when obj->+0x150 is
// set, else x: when obj->+0x14 is set func_104498 (0x104498)(it, s) and func_104D18 (0x104D18)(it); then
// func_14C950 (0x14C950)(obj, obj + 0x38) and the 0x18 bytes at obj + 0x38 cleared (memset 0x3124F4)
#include "ps2x_decomp.h"
namespace fn_0014d0c8 {
PS2X_DECOMP(0x14D0C8, Finish_14D0C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a1 = arg(ctx, 1), x = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x14D180u, {obj, a1, x});
    const uint32_t s = g.ld32(obj + 0x150) != 0 ? 2u : x;
    if (g.ld32(obj + 0x14) != 0)
    {
        call(rdram, ctx, runtime, 0x104498u, {g.ld32(obj + 0x14), s});
        call(rdram, ctx, runtime, 0x104D18u, {g.ld32(obj + 0x14)});
    }
    call(rdram, ctx, runtime, 0x14C950u, {obj, obj + 0x38});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x38, 0, 0x18});
    retVoid(ctx);
}
} // namespace fn_0014d0c8

// ===== 0x14D140 GetPartOf8 (was 0014d140_GetPartOf8.cpp) =====
// 0x14D140 GetPartOf8(obj): the pointer at +4 of what obj's +8 points to, plus 0x10; 0 when +8 is 0.
#include "ps2x_decomp.h"
namespace fn_0014d140 {
PS2X_DECOMP(0x14D140, GetPartOf8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 8);
    ret(ctx, p ? g.ld32(p + 4) + 0x10 : 0u);
}
} // namespace fn_0014d140

// ===== 0x14D160 GetPart20Data (was 0014d160_GetPart20Data.cpp) =====
// 0x14D160 GetPart20Data(obj): (obj->+0x20->+4) + 0x10, or 0 when +0x20 is 0.
#include "ps2x_decomp.h"
namespace fn_0014d160 {
PS2X_DECOMP(0x14D160, GetPart20Data, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x20);
    if (p == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(p + 4) + 0x10);
}
} // namespace fn_0014d160

// ===== 0x14D180 SetMatrix_14D180 (was 0014d180_SetMatrix_14D180.cpp) =====
// 0x14D180 SetMatrix_14D180(obj, m): when the model +8 is set and +0x150 is 0: the 0x40-byte matrix m is
// copied to +0x10 of the model's frame (obj->+8->+4), func_24B528 (0x24B528)(that) and func_2264B8 (0x2264B8)(frame),
// then {*0x6B4788, obj->+8} on the stack is sent to func_1FF460 (0x1FF460) unless the handle is the "none" handle
// *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"
namespace fn_0014d180 {
PS2X_DECOMP(0x14D180, SetMatrix_14D180, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), m = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 8) == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x150));
    if (g.ld32(obj + 0x150) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t node = g.ld32(g.ld32(obj + 8) + 4);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(node + 0x10 + i, g.ldu64(m + i));
    setReg64(ctx, 7, g.ldu64(m + 0x30));
    setReg64(ctx, 8, g.ldu64(m + 0x38));
    call(rdram, ctx, runtime, 0x24B528u, {node + 0x10, 0, m});
    call(rdram, ctx, runtime, 0x2264B8u, {node});
    const uint32_t handle = g.ld32(0x6B4788u);
    const uint32_t model = g.ld32(obj + 8);
    setReg(ctx, 5, model);
    setReg(ctx, 2, g.ld32(0x701A70u));
    if (handle == g.ld32(0x701A70u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(handle));
    if (g.ld32(handle) != 0)
    {
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), model);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), model});
    }
    retVoid(ctx);
}
} // namespace fn_0014d180

// ===== 0x14D290 SetVec140Flags (was 0014d290_SetVec140Flags.cpp) =====
// 0x14D290 SetVec140Flags(obj, p): obj+0x154 = obj+0x150 = 1, then copies the 12 bytes at p to obj+0x140.
#include "ps2x_decomp.h"
namespace fn_0014d290 {
PS2X_DECOMP(0x14D290, SetVec140Flags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    g.st32(obj + 0x154, 1);
    g.st32(obj + 0x150, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint32_t t2 = g.ld32(p + 8);
    g.stu64(obj + 0x140, t1);
    g.st32(obj + 0x148, t2);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_0014d290

// ===== 0x14D2C0 PrepareAndApply_14D2C0 (was 0014d2c0_PrepareAndApply_14D2C0.cpp) =====
// 0x14D2C0 PrepareAndApply_14D2C0(obj, x, a2): func_14C510 (0x14C510)(obj, obj + 8, a2, x), then func_14CA40
// (0x14CA40)(obj, obj + 8, 1); returns what the second returns
#include "ps2x_decomp.h"
namespace fn_0014d2c0 {
PS2X_DECOMP(0x14D2C0, PrepareAndApply_14D2C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t part = static_cast<uint32_t>(obj) + 8;
    setReg64(ctx, 7, reg64(ctx, 5));
    setReg(ctx, 5, part);
    call(rdram, ctx, runtime, 0x14C510u);
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, part);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x14CA40u);
    retVoid(ctx);
}
} // namespace fn_0014d2c0

// ===== 0x14D308 Flush_14D308 (was 0014d308_Flush_14D308.cpp) =====
// 0x14D308 Flush_14D308(obj): unless the object at *0x339168 has +0x150 == 0x1B (then the 24 bytes at
// obj + 8 are copied to obj + 0x38), func_14C950 (0x14C950)(obj, obj + 8); either way the 0x18 bytes at obj + 8 are
// cleared (memset 0x3124F4)
#include "ps2x_decomp.h"
namespace fn_0014d308 {
PS2X_DECOMP(0x14D308, Flush_14D308, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(g.ld32(0x339168u) + 0x150) != 0x1B)
        call(rdram, ctx, runtime, 0x14C950u, {obj, obj + 8});
    else
    {
        const uint64_t a = g.ldu64(obj + 8), b = g.ldu64(obj + 0x10), c = g.ldu64(obj + 0x18);
        g.stu64(obj + 0x38, a);
        g.stu64(obj + 0x40, b);
        g.stu64(obj + 0x48, c);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x18});
    retVoid(ctx);
}
} // namespace fn_0014d308

// ===== 0x14D390 AddByte62Flags_14D390 (was 0014d390_AddByte62Flags_14D390.cpp) =====
// 0x14D390 AddByte62Flags_14D390(obj, bits): func_25EC78 (0x25EC78)(obj, GetByte62_25EC98 (0x25EC98)(obj, bits)
// | bits); returns obj
#include "ps2x_decomp.h"
namespace fn_0014d390 {
PS2X_DECOMP(0x14D390, AddByte62Flags_14D390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4), bits = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x25EC98u);
    setReg64(ctx, 5, reg64(ctx, 2) | bits);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x25EC78u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0014d390

// ===== 0x14D3D0 DropTarget_14D3D0 (was 0014d3d0_DropTarget_14D3D0.cpp) =====
// 0x14D3D0 DropTarget_14D3D0(obj): when t = obj->+0x120 is set and func_25E8F8 (0x25E8F8)(t) says so,
// func_17BAD0 (0x17BAD0)(the object at 0x33870C, t) and func_22B5A8 (0x22B5A8)(t, 0)
#include "ps2x_decomp.h"
namespace fn_0014d3d0 {
PS2X_DECOMP(0x14D3D0, DropTarget_14D3D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t = g.ld32(obj + 0x120);
    if (t == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t yes = call(rdram, ctx, runtime, 0x25E8F8u, {t});
    setReg(ctx, 2, 0x340000u);
    if (yes != 0)
    {
        call(rdram, ctx, runtime, 0x17BAD0u, {g.ld32(0x33870Cu), g.ld32(obj + 0x120)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x120), 0});
    }
    retVoid(ctx);
}
} // namespace fn_0014d3d0

// ===== 0x14D428 HandleMessage_14D428 (was 0014d428_HandleMessage_14D428.cpp) =====
// 0x14D428 HandleMessage_14D428(obj, msg): for the message at *0x6F8908: each set item of the obj->+0x158 at
// obj + 0x15C gets func_104320 (0x104320)(item, 3) and is cleared, then obj->+0x158 = 0
#include "ps2x_decomp.h"
namespace fn_0014d428 {
PS2X_DECOMP(0x14D428, HandleMessage_14D428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 6, g.ld32(msg)); // a2 holds the message id at the calls
    if (g.ld32(msg) != g.ld32(0x6F8908u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x158));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x158)); ++i)
    {
        const uint32_t at = obj + 0x15C + static_cast<uint32_t>(i) * 4;
        if (g.ld32(at) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(at), 3});
        g.st32(at, 0);
        setReg(ctx, 2, 0);
    }
    g.st32(obj + 0x158, 0);
    retVoid(ctx);
}
} // namespace fn_0014d428

// ===== 0x14D4A8 InitObject14D4A8 (was 0014d4a8_InitObject14D4A8.cpp) =====
// 0x14D4A8 InitObject14D4A8(obj): sets up obj: +0 = 0 then 3, +4 = 0x68F600 then 0x691F20, InitVtable68A2D0
// (0x10F140)(obj + 8), +0xC = 0x691F08, +0x14 = -1.0, +0x20 = 10001.0, +0x138 = 0.01, +0x98 / +0x94 = 1.0, +0xD0 =
// 2.0, +0xBC = -1, and the rest of its fields 0 (the zero floats copied from +0x18 after it is cleared, as the game
// does); returns obj (the whole register; f0 = 0.0 as read back)
#include "ps2x_decomp.h"
namespace fn_0014d4a8 {
PS2X_DECOMP(0x14D4A8, InitObject14D4A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj, 0);
    g.st32(obj + 4, 0x68F600u);
    call(rdram, ctx, runtime, 0x10F140u, {obj + 8});
    g.st32(obj + 0xC, 0x691F08u);
    g.st32(obj + 4, 0x691F20u);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0xC0, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xC4, 0);
    g.st32(obj + 0x18, 0);
    const float t1 = g.ldf(obj + 0x18);
    g.stf(obj + 0x14, -1.0f);
    g.stf(obj + 0x20, 10001.0f);
    g.stf(obj + 0x138, 0.01f);
    g.stf(obj + 0x2C, t1);
    g.stf(obj + 0x28, t1);
    g.stf(obj + 0x24, t1);
    g.stf(obj + 0x70, t1);
    g.stf(obj + 0x74, t1);
    g.stf(obj + 0x78, t1);
    g.stf(obj + 0x98, 1.0f);
    g.stf(obj + 0xAC, t1);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0xE0, 0);
    g.st32(obj + 0xE4, 0);
    g.st32(obj + 0xE8, 0);
    g.st32(obj + 0xD4, 0);
    g.st32(obj + 0xD8, 0);
    g.st32(obj + 0xDC, 0);
    g.st32(obj + 0x9C, 0);
    g.st32(obj + 0xA4, 0);
    g.st32(obj + 0xA8, 0);
    g.st32(obj + 0xB0, 0);
    g.st32(obj + 0xB4, 0);
    g.st32(obj + 0xA0, 0);
    g.st32(obj + 0xB8, 0);
    g.st32(obj + 0xBC, 0xFFFFFFFFu);
    g.stf(obj + 0xD0, 2.0f);
    g.stf(obj + 0x94, 1.0f);
    g.st32(obj, 3);
    g.stf(obj + 0x130, t1);
    g.stf(obj + 0xEC, t1);
    g.stf(obj + 0xF0, t1);
    g.stf(obj + 0xF4, t1);
    g.stf(obj + 0xF8, t1);
    g.stf(obj + 0xFC, t1);
    g.st32(obj + 0x100, 0);
    g.st32(obj + 0x104, 0);
    g.st32(obj + 0x108, 0);
    g.st32(obj + 0x10C, 0);
    g.st32(obj + 0x110, 0);
    ctx->f[0] = t1;
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0014d4a8

// ===== 0x14D5F0 SetFacing14D5F0 (was 0014d5f0_SetFacing14D5F0.cpp) =====
// 0x14D5F0 SetFacing14D5F0(obj, dir): obj->+0x24 = dir; side = dir x (0, 0, 1) when |dir.y| is over 0.7,
// else dir x (0, 1, 0), except that the game reads 0 for every part of the reference axis (its x), so side is just
// the cross terms against 0; side is normalised (Vec3Normalize (0x24EA20)) on the stack, then the basis rows go to
// obj->+0x30 (side), +0x40 (dir x side), +0x50 (dir) and +0x60 = (0, 0, 0); returns obj + 0x60 (f0 = 0)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014d5f0 {
PS2X_DECOMP(0x14D5F0, SetFacing14D5F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    g.stu64(obj + 0x24, g.ldu64(dir));
    g.st32(obj + 0x2C, g.ld32(dir + 8));
    const float dy = g.ldf(dir + 4);
    // the two reference axes the game builds; only the word at +0 (0.0) is ever read
    g.st32(frame.at(0), 0);
    g.stf(frame.at(0x14), 1.0f);
    g.st32(frame.at(4), 0);
    g.stf(frame.at(8), 1.0f);
    g.st32(frame.at(0x10), 0);
    g.st32(frame.at(0x18), 0);
    const uint32_t side = frame.at(0x20);
    if (setCC(ctx, FPU_C_LT_S(asFloat(0x3F333333u), FPU_ABS_S(dy))))
    {
        const float dz = g.ldf(dir + 8), r = g.ldf(frame.at(0)), dx = g.ldf(dir + 0);
        const float a = FPU_MUL_S(dz, r), b = FPU_MUL_S(dx, r), c = FPU_MUL_S(dy, r);
        g.stf(side + 4, FPU_SUB_S(a, dx));
        g.stf(side + 0, FPU_SUB_S(dy, a));
        g.stf(side + 8, FPU_SUB_S(b, c));
    }
    else
    {
        const float dz = g.ldf(dir + 8), r = g.ldf(frame.at(0)), dx = g.ldf(dir + 0);
        const float a = FPU_MUL_S(dy, r), b = FPU_MUL_S(dz, r), c = FPU_MUL_S(dx, r);
        g.stf(side + 8, FPU_SUB_S(a, dx));
        g.stf(side + 0, FPU_SUB_S(dz, a));
        g.stf(side + 4, FPU_SUB_S(c, b));
    }
    call(rdram, ctx, runtime, 0x24EA20u, {side, side});
    const float dy2 = g.ldf(dir + 4), dz = g.ldf(dir + 8), sy = g.ldf(side + 4), dx = g.ldf(dir + 0);
    const float sz = g.ldf(side + 8), sx = g.ldf(side + 0);
    const uint32_t up = frame.at(0x30);
    g.stf(up + 0, FPU_SUB_S(FPU_MUL_S(dy2, sz), FPU_MUL_S(dz, sy)));
    g.stf(up + 8, FPU_SUB_S(FPU_MUL_S(dx, sy), FPU_MUL_S(dy2, sx)));
    g.stf(up + 4, FPU_SUB_S(FPU_MUL_S(dz, sx), FPU_MUL_S(dx, sz)));
    for (uint32_t row : {0x50u, 0x40u, 0x30u})
    {
        const uint32_t from = row == 0x50u ? dir : row == 0x40u ? up : side;
        g.stu64(obj + row, g.ldu64(from));
        g.st32(obj + row + 8, g.ld32(from + 8));
    }
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x60, 0);
    ctx->f[0] = 0.0f;
    ret(ctx, obj + 0x60);
}
} // namespace fn_0014d5f0

// ===== 0x14D788 UpdateFlyCamera_14D788 (was 0014d788_UpdateFlyCamera_14D788.cpp) =====
// 0x14D788 UpdateFlyCamera_14D788(cam, f12 = dt): moves a flying camera (one thrown along a path). Its time +0x14
// counts up by dt (nothing when that does not change it); past +0x1C it ends (Finish_14E2B8, 0), past +0x18 (when
// that
// is at least 0.01) or when GetFieldE8_14F230 says so it ends hit (1). CallOnMain3_10F248 is told (+0xB4, +0x7C), the
// old position kept at +0x88; with +0xA8 it also ends when within +0xAC of its target's point +1 up (GetPart40Vec40
// _13C308 of +0xB8, Vec3Length_24EAA0). It moves by +0x130 * dt along +0x24 (the velocity kept at +0x120, with the
// fall speed +0x74 when +0x9C). With homing (+0xA0) the lock time +0xD0 runs down while it has no target (or the
// target +0xBC is -1), and when it runs out (or ReturnZero_1A4F58 says the target is gone) CallReturn0Ex_14F150 (500)
// looks for another, ending it (0) with none; while it tracks a target (+0xB8's point and twice its method 0x1A0
// velocity, or the point at +0xC0 and twice its change) +1 up, the heading turns toward it by 1 - +0x138^dt
// (Powf26CFB0;
// +0x138 scaled down when that is nearer than a step). With +0x9C it falls (9.81). The sound +0xD8 is told
// (OrHalf34_165878, 2). With no end time (+0x18 < 0.01) and a world (*0x33870C +0xC) it hits at +0x20 along the path
// when that is under 10000 and has passed, else where the segment from the old position hits the BSP
// (GetField80_178E58, QuerySegmentBsp_218558); a hit puts it there, sets its look (SetLookBasis_14DEE8 with +0xEC > 0
// and +0xDC), ends it (1) and lets go of +0xD8 (ReleaseFieldD8_14F1D0); else _14E4B0 (dt).PS2RECOMP-QUIRK: the
// compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014d788 {
PS2X_DECOMP(0x14D788, UpdateFlyCamera_14D788, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xE0);
    const uint32_t point = frame.at(0), off = frame.at(0x10), zero = frame.at(0x20), aim = frame.at(0x30);
    const uint32_t gravity = frame.at(0x40), hitAt = frame.at(0x50), turn = frame.at(0x60);
    const uint32_t pos = cam + 0x7C, dir = cam + 0x24;
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    auto finish = [&](uint32_t hit) { call(rdram, ctx, runtime, 0x14E2B8u, {cam, hit}); };

    const float before = g.ldf(cam + 0x14);
    const float time = FPU_ADD_S(before, dt);
    g.stf(cam + 0x14, time);
    if (setCC(ctx, FPU_C_EQ_S(time, dt)))
    {
        ctx->f[0] = before;
        retVoid(ctx);
        return;
    }
    if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x1C), time)))
    {
        finish(0);
        retVoid(ctx);
        return;
    }
    const float endTime = g.ldf(cam + 0x18);
    if (setCC(ctx, FPU_C_LE_S(asFloat(0x3C23D70Au), endTime)) && setCC(ctx, FPU_C_LT_S(endTime, time)))
    {
        finish(1);
        retVoid(ctx);
        return;
    }
    if (call(rdram, ctx, runtime, 0x14F230u, {cam}) != 0)
    {
        finish(1);
        retVoid(ctx);
        return;
    }
    if (g.ld32(cam + 0xB4) != 0)
        call(rdram, ctx, runtime, 0x10F248u, {cam + 8, g.ld32(cam + 0xB4), pos});
    copy3(cam + 0x88, pos);
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(point + o, 0);
    if (g.ld32(cam + 0xA8) != 0)
    {
        // near enough to the target's point (1 up)
        if (g.ld32(cam + 0xB8) != 0)
            call(rdram, ctx, runtime, 0x13C308u, {g.ld32(cam + 0xB8), point});
        g.stf(point + 4, FPU_ADD_S(g.ldf(point + 4), 1.0f));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(off + o, FPU_SUB_S(g.ldf(point + o), g.ldf(pos + o)));
        call(rdram, ctx, runtime, 0x24EAA0u, {off});
        if (setCC(ctx, FPU_C_LE_S(ctx->f[0], g.ldf(cam + 0xAC))))
        {
            finish(1);
            retVoid(ctx);
            return;
        }
    }

    // move along the heading
    const float speed = g.ldf(cam + 0x130);
    const float step = FPU_MUL_S(speed, dt);
    const float dx = g.ldf(dir + 0), dy = g.ldf(dir + 4), dz = g.ldf(dir + 8);
    g.stf(pos + 0, FPU_ADD_S(g.ldf(pos + 0), FPU_MUL_S(dx, step)));
    g.stf(pos + 4, FPU_ADD_S(g.ldf(pos + 4), FPU_MUL_S(dy, step)));
    g.stf(pos + 8, FPU_ADD_S(g.ldf(pos + 8), FPU_MUL_S(dz, step)));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(zero + o, 0);
    g.stf(off + 0, FPU_MUL_S(dx, speed));
    g.stf(off + 8, FPU_MUL_S(dz, speed));
    g.stf(off + 4, FPU_MUL_S(dy, speed));
    if (g.ld32(cam + 0x9C) != 0)
    {
        // plus the fall speed (up is (0, 1, 0); the game takes the zero vector's z for the other two)
        g.st32(aim + 0, 0);
        g.stf(aim + 4, 1.0f);
        g.st32(aim + 8, 0);
        const float fall = g.ldf(cam + 0x74);
        const float side = FPU_MUL_S(fall, g.ldf(zero + 8));
        g.stf(off + 4, FPU_ADD_S(g.ldf(off + 4), fall));
        g.stf(off + 8, FPU_ADD_S(g.ldf(off + 8), side));
        g.stf(off + 0, FPU_ADD_S(g.ldf(off + 0), side));
    }
    copy3(cam + 0x120, off);
    g.st32(gravity + 0, 0);
    g.stf(gravity + 4, 10.0f);
    g.st32(gravity + 8, 0);
    g.stf(off + 0, FPU_ADD_S(g.ldf(off + 0), FPU_MUL_S(g.ldf(gravity + 0), dt)));
    g.stf(off + 4, FPU_ADD_S(g.ldf(off + 4), FPU_MUL_S(10.0f, dt)));
    g.stf(off + 8, FPU_ADD_S(g.ldf(off + 8), FPU_MUL_S(dt, g.ldf(gravity + 8))));

    if (g.ld32(cam + 0xA0) != 0)
    {
        // homing: the lock time runs down while there is no target to follow
        if (g.ld32(cam + 0x10) != 0 ? g.ld32(cam + 0xBC) == 0xFFFFFFFFu : g.ld32(cam + 0xB8) == 0)
            g.stf(cam + 0xD0, FPU_SUB_S(g.ldf(cam + 0xD0), dt));
        bool lost;
        if (g.ld32(cam + 0x10) != 0 || g.ld32(cam + 0xB8) == 0)
            lost = setCC(ctx, FPU_C_LE_S(g.ldf(cam + 0xD0), 0.0f));
        else
            lost = call(rdram, ctx, runtime, 0x1A4F58u) == 0 || setCC(ctx, FPU_C_LE_S(g.ldf(cam + 0xD0), 0.0f));
        if (lost && g.ld32(cam + 0x10) == 0)
        {
            ctx->f[12] = 500.0f;
            call(rdram, ctx, runtime, 0x14F150u, {cam});
            if (g.ld32(cam + 0x10) == 0 && g.ld32(cam + 0xB8) == 0)
            {
                finish(0);
                retVoid(ctx);
                return;
            }
        }
        const bool track = g.ld32(cam + 0x10) != 0 ? g.ld32(cam + 0xBC) != 0xFFFFFFFFu : g.ld32(cam + 0xB8) != 0;
        if (track)
        {
            copy3(hitAt, pos);
            float vx, vy, vz;
            if (g.ld32(cam + 0x10) == 0)
            {
                // the target's point and velocity (its method 0x1A0)
                const uint32_t target = g.ld32(cam + 0xB8);
                call(rdram, ctx, runtime, 0x13C308u, {target, point});
                const uint32_t vtable = g.ld32(target + 0x34);
                setReg(ctx, 6, target); // a2: left from finding the method
                call(rdram, ctx, runtime, g.ld32(vtable + 0x1A4),
                     {target + static_cast<int16_t>(g.ld16(vtable + 0x1A0)), turn});
                vx = g.ldf(turn + 0);
                vy = g.ldf(turn + 4);
                vz = g.ldf(turn + 8);
            }
            else
            {
                // the point's change since last time (kept at +0xC0)
                const uint32_t change = frame.at(0x80), copy = frame.at(0x70);
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(change + o, FPU_SUB_S(g.ldf(point + o), g.ldf(cam + 0xC0 + o)));
                copy3(copy, change);
                copy3(cam + 0xC0, point);
                vx = g.ldf(copy + 0);
                vy = g.ldf(copy + 4);
                vz = g.ldf(copy + 8);
            }
            g.stf(point + 0, FPU_ADD_S(g.ldf(point + 0), FPU_ADD_S(vx, vx)));
            g.stf(point + 4, FPU_ADD_S(g.ldf(point + 4), FPU_ADD_S(vy, vy)));
            g.stf(point + 8, FPU_ADD_S(g.ldf(point + 8), FPU_ADD_S(vz, vz)));
            g.stf(point + 4, FPU_ADD_S(g.ldf(point + 4), 1.0f));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(aim + o, FPU_SUB_S(g.ldf(point + o), g.ldf(hitAt + o)));
            call(rdram, ctx, runtime, 0x24EAA0u, {aim});
            const float length = ctx->f[0];
            if (length == 0.0f)
                ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
            const float inverse = FPU_DIV_S(1.0f, length);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(aim + o, FPU_MUL_S(g.ldf(aim + o), inverse));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(turn + o, FPU_SUB_S(g.ldf(aim + o), g.ldf(dir + o)));
            if (setCC(ctx, FPU_C_LT_S(length, step)))
            {
                if (step == 0.0f)
                    ctx->fcr31 |= 0x100000u;
                g.stf(cam + 0x138, FPU_MUL_S(g.ldf(cam + 0x138), FPU_DIV_S(length, step)));
            }
            ctx->f[12] = g.ldf(cam + 0x138);
            ctx->f[13] = dt;
            call(rdram, ctx, runtime, 0x26CFB0u);
            const float k = FPU_SUB_S(1.0f, ctx->f[0]);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(dir + o, FPU_ADD_S(g.ldf(dir + o), FPU_MUL_S(g.ldf(turn + o), k)));
        }
    }

    // falling
    if (g.ld32(cam + 0x9C) != 0)
    {
        const float fall = FPU_SUB_S(g.ldf(cam + 0x74), FPU_MUL_S(dt, asFloat(0x411CF5C3u))); // 9.81
        g.stf(cam + 0x74, fall);
        g.stf(cam + 0x80, FPU_ADD_S(g.ldf(cam + 0x80), FPU_MUL_S(fall, dt)));
    }
    if (g.ld32(cam + 0xD8) != 0)
        call(rdram, ctx, runtime, 0x165878u, {g.ld32(0x338668u), g.ld32(cam + 0xD8), 2u});

    // does it hit something?
    uint32_t hit = 0;
    if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x18), asFloat(0x3C23D70Au))))
    {
        const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC);
        if (world != 0)
        {
            const float at = g.ldf(cam + 0x20);
            if (setCC(ctx, FPU_C_LT_S(at, 10000.0f)))
            {
                // a set point along the path, once passed
                const float now = g.ldf(cam + 0x14);
                if (setCC(ctx, FPU_C_LE_S(at, now)))
                {
                    copy3(hitAt, pos);
                    const float back = FPU_MUL_S(g.ldf(cam + 0x130), FPU_SUB_S(at, now));
                    g.stf(hitAt + 8, FPU_ADD_S(g.ldf(hitAt + 8), FPU_MUL_S(g.ldf(dir + 8), back)));
                    g.stf(hitAt + 0, FPU_ADD_S(g.ldf(hitAt + 0), FPU_MUL_S(g.ldf(dir + 0), back)));
                    g.stf(hitAt + 4, FPU_ADD_S(g.ldf(hitAt + 4), FPU_MUL_S(g.ldf(dir + 4), back)));
                    hit = 1;
                }
            }
            else
            {
                const uint32_t bsp = call(rdram, ctx, runtime, 0x178E58u, {world});
                if (bsp != 0)
                    hit = call(rdram, ctx, runtime, 0x218558u, {bsp, cam + 0x88, pos, hitAt});
            }
        }
    }
    if (hit != 0)
    {
        copy3(pos, hitAt);
        if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(cam + 0xEC))) && g.ld32(cam + 0xDC) != 0)
            call(rdram, ctx, runtime, 0x14DEE8u, {cam, turn});
        finish(1);
        call(rdram, ctx, runtime, 0x14F1D0u, {cam});
    }
    else
    {
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, 0x14E4B0u, {cam});
    }
    retVoid(ctx);
}
} // namespace fn_0014d788

// ===== 0x14DEE8 SetLookBasis (was 0014dee8_SetLookBasis.cpp) =====
// 0x14DEE8 SetLookBasis(obj, dir): obj->+0x170 = obj->+0x7C (12 bytes); forward obj->+0x160 = -dir, made
// unit length (Vec3Normalize (0x24EA20)); up obj->+0x150 = (0, 1, 0), or (0, 0, 1) when |forward.y| is 0.7 or more;
// right obj->+0x140 = up x forward, normalised, then up = forward x right, normalised; returns what the last
// Vec3Normalize returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014dee8 {
PS2X_DECOMP(0x14DEE8, SetLookBasis, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const uint64_t pos = g.ldu64(obj + 0x7C);
    const uint32_t posZ = g.ld32(obj + 0x84);
    g.stu64(obj + 0x170, pos);
    g.st32(obj + 0x178, posZ);
    for (uint32_t k = 0; k < 12; k += 4)
        g.stf(obj + 0x160 + k, FPU_NEG_S(g.ldf(dir + k)));
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x160, obj + 0x160});
    const float fy = FPU_ABS_S(g.ldf(obj + 0x164));
    g.st32(obj + 0x150, 0);
    if (setCC(ctx, FPU_C_LT_S(fy, asFloat(0x3F333333u))))
    {
        g.stf(obj + 0x154, 1.0f);
        g.st32(obj + 0x158, 0);
    }
    else
    {
        g.stf(obj + 0x158, 1.0f);
        g.st32(obj + 0x154, 0);
    }
    // out = a x b for the vectors at obj + a and obj + b, stored x, z, y as the game does
    auto cross = [&](uint32_t out, uint32_t a, uint32_t b) {
        const float ax = g.ldf(obj + a), ay = g.ldf(obj + a + 4), az = g.ldf(obj + a + 8);
        const float bx = g.ldf(obj + b), by = g.ldf(obj + b + 4), bz = g.ldf(obj + b + 8);
        const float x = FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by));
        const float z = FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx));
        const float y = FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz));
        g.stf(obj + out, x);
        g.stf(obj + out + 8, z);
        g.stf(obj + out + 4, y);
    };
    cross(0x140, 0x150, 0x160);
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x140, obj + 0x140});
    cross(0x150, 0x160, 0x140);
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x150, obj + 0x150});
    retVoid(ctx);
}
} // namespace fn_0014dee8

// ===== 0x14E050 Start_14E050 (was 0014e050_Start_14E050.cpp) =====
// 0x14E050 Start_14E050(obj): starts the effect: +0xD4 = 1, +0x14 = +0xE8 = 0, the position +0x7C is kept in
// +0x88. With +0xA8 the player (func_1D8030 (0x1D8030) +0x14, kept in +0xB8) gives a range (method 0x2B0 of its
// vtable
// +0x34); the time +0xAC is a random point in it (func_281D28 (0x281D28) / 2^31, unsigned) times +0xEC. With +0xA0,
// and
// neither +0xB8 nor +0x10, func_14F150 (0x14F150)(obj, 500). With neither +0xA0 nor +0x9C and a world (0x33870C +0xC,
// func_178E58 (0x178E58)), the segment from +0x7C along the direction +0x24 by +0x1C * +0x130 is tested
// (func_218558 (0x218558)); +0x20 is the distance to the hit (Vec3Length_24EAA0 (0x24EAA0)) / +0x130, or 9999 with no
// hit. Then func_10F1F0 (0x10F1F0)(obj + 8, +0xB4, obj + 0x7C) when +0xB4 is set.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014e050 {
PS2X_DECOMP(0x14E050, Start_14E050, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t hit = frame.at(0), end = frame.at(0x30), delta = frame.at(0x40), range = frame.at(0x50);
    g.st32(obj + 0xD4, 1);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0xE8, 0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x88 + i, g.ld32(obj + 0x7C + i));
    if (g.ld32(obj + 0xA8) != 0)
    {
        const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        g.st32(obj + 0xB8, player);
        const uint32_t vtable = g.ld32(player + 0x34);
        const int32_t offset = static_cast<int16_t>(g.ld16(vtable + 0x2B0));
        const uint32_t method = g.ld32(vtable + 0x2B4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, static_cast<uint32_t>(offset));
        setReg(ctx, 7, method);
        call(rdram, ctx, runtime, method, {player + offset, range, range + 4});
        const float lo = g.ldf(range), hi = g.ldf(range + 4);
        ctx->f[1] = lo;
        ctx->f[0] = hi;
        if (setCC(ctx, FPU_C_EQ_S(lo, hi)))
        {
            ctx->f[0] = FPU_MUL_S(lo, g.ldf(obj + 0xEC));
        }
        else
        {
            const uint32_t r = call(rdram, ctx, runtime, 0x281D28u);
            float rf;
            if (static_cast<int32_t>(r) >= 0)
                rf = FPU_CVT_S_W(static_cast<int32_t>(r));
            else
            {
                // unsigned to float: halve keeping the low bit, convert, double
                rf = FPU_CVT_S_W(static_cast<int32_t>((r >> 1) | (r & 1)));
                rf = FPU_ADD_S(rf, rf);
            }
            const float lo2 = g.ldf(range), hi2 = g.ldf(range + 4);
            ctx->f[0] = FPU_MUL_S(rf, asFloat(0x30000000u)); // 2^-31
            ctx->f[0] = FPU_MUL_S(ctx->f[0], FPU_SUB_S(hi2, lo2));
            ctx->f[0] = FPU_ADD_S(ctx->f[0], lo2);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], g.ldf(obj + 0xEC));
        }
        g.stf(obj + 0xAC, ctx->f[0]);
    }
    uint32_t v0 = g.ld32(obj + 0xA0);
    if (v0 != 0)
    {
        if (g.ld32(obj + 0xB8) == 0 && g.ld32(obj + 0x10) == 0)
        {
            ctx->f[12] = 500.0f;
            call(rdram, ctx, runtime, 0x14F150u, {obj});
        }
        v0 = g.ld32(obj + 0xA0);
    }
    if (v0 == 0)
        v0 = g.ld32(obj + 0x9C);
    if (v0 == 0)
    {
        v0 = 0x340000u; // the lui of the world's address, left in v0
        const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC);
        setReg(ctx, 4, world);
        if (world != 0)
        {
            v0 = call(rdram, ctx, runtime, 0x178E58u, {world});
            if (v0 != 0)
            {
                for (uint32_t i = 0; i < 0xC; i += 4)
                    g.st32(end + i, g.ld32(obj + 0x7C + i));
                const float reach = FPU_MUL_S(g.ldf(obj + 0x1C), g.ldf(obj + 0x130));
                const float dz = FPU_MUL_S(g.ldf(obj + 0x2C), reach);
                const float dx = FPU_MUL_S(g.ldf(obj + 0x24), reach);
                const float dy = FPU_MUL_S(g.ldf(obj + 0x28), reach);
                g.stf(end + 8, FPU_ADD_S(g.ldf(end + 8), dz));
                g.stf(end + 0, FPU_ADD_S(g.ldf(end + 0), dx));
                g.stf(end + 4, FPU_ADD_S(g.ldf(end + 4), dy));
                v0 = call(rdram, ctx, runtime, 0x218558u, {v0, obj + 0x7C, end, hit});
                if (v0 != 0)
                {
                    for (uint32_t i = 0; i < 0xC; i += 4)
                        g.stf(delta + i, FPU_SUB_S(g.ldf(hit + i), g.ldf(obj + 0x7C + i)));
                    v0 = call(rdram, ctx, runtime, 0x24EAA0u, {delta});
                    const float scale = g.ldf(obj + 0x130);
                    if (scale == 0.0f)
                        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
                    ctx->f[0] = FPU_DIV_S(ctx->f[0], scale);
                    g.stf(obj + 0x20, ctx->f[0]);
                }
                else
                {
                    ctx->f[0] = asFloat(0x461C3C00u); // 9999
                    g.stf(obj + 0x20, ctx->f[0]);
                }
            }
        }
    }
    const uint32_t owner = g.ld32(obj + 0xB4);
    setReg(ctx, 5, owner);
    if (owner != 0)
        v0 = call(rdram, ctx, runtime, 0x10F1F0u, {obj + 8, owner, obj + 0x7C});
    ret(ctx, v0);
}
} // namespace fn_0014e050

// ===== 0x14E2B8 Finish_14E2B8 (was 0014e2b8_Finish_14E2B8.cpp) =====
// 0x14E2B8 Finish_14E2B8(obj, effects): tells the handle *0x6BEFC8 ({handle, obj} to func_1FF460 (0x1FF460),
// unless it is the "none" handle *0x701A70 or its +0 is 0), drops the table entry +0xB4 (func_10F220 (0x10F220)(obj +
// 8, ..)). With effects: func_10C500 (0x10C500)(*0x3382F0, +0xB0, obj + 8, &position +0x7C); for a radius +0xEC above
// 0
// a blast record (radius, -1 / +0xF0 and +0xF4 when +0xF4 is above 0, +0xF8, +0xFC, +0x100, +0x104, the position)
// goes to
// func_150D68 (0x150D68)(*0x3384FC, ..), and with +0xDC a callback block (0x14EE38, 0x14EEC0, obj) to func_165AB8
// (0x165AB8)(*0x338668, +0xDC, +0xE4, .., 8, 0) whose first word goes to func_165AF8 (0x165AF8). Then +0xD4 = 0,
// +0x14 =
// -1 and func_14F1D0 (0x14F1D0)(obj).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014e2b8 {
PS2X_DECOMP(0x14E2B8, Finish_14E2B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), effects = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t msg = frame.at(0), blast = frame.at(0x10), block = frame.at(0x60);
    const uint32_t handle = g.ld32(0x6BEFC8u);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(msg + 0, handle);
        g.st32(msg + 4, obj);
        call(rdram, ctx, runtime, 0x1FF460u, {msg, effects, handle});
    }
    const uint32_t entry = g.ld32(obj + 0xB4);
    if (entry != 0)
    {
        call(rdram, ctx, runtime, 0x10F220u, {obj + 8, entry});
        g.st32(obj + 0xB4, 0);
    }
    if (effects != 0)
    {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(msg + i, g.ld32(obj + 0x7C + i));
        call(rdram, ctx, runtime, 0x10C500u, {g.ld32(0x3382F0u), g.ld32(obj + 0xB0), obj + 8, msg});
        ctx->f[2] = g.ldf(obj + 0xEC);
        ctx->f[1] = 0.0f;
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[2])))
        {
            ctx->f[3] = g.ldf(obj + 0xF4);
            ctx->f[0] = -1.0f;
            g.stf(blast + 0xC, ctx->f[1]);
            g.stf(blast + 0x10, ctx->f[0]);
            g.stf(blast + 0xC, ctx->f[2]);
            for (uint32_t at = 0x14; at < 0x2C; at += 4)
                g.stf(blast + at, ctx->f[1]);
            g.st32(blast + 0x2C, 0);
            g.st32(blast + 0x30, 0);
            g.st32(blast + 0x40, 0);
            g.st32(blast + 0x44, 0);
            g.st32(blast + 0x48, 0);
            if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[3])))
            {
                ctx->f[0] = g.ldf(obj + 0xF0);
                g.stf(blast + 0x14, ctx->f[3]);
                g.stf(blast + 0x10, ctx->f[0]);
                g.st32(blast + 0x40, 1);
            }
            else
                g.st32(blast + 0x40, 0);
            ctx->f[0] = g.ldf(obj + 0xF8);
            g.stf(blast + 0x28, ctx->f[0]);
            ctx->f[1] = g.ldf(obj + 0xFC);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(blast + i, g.ld32(obj + 0x7C + i));
            g.st32(blast + 0x44, g.ld32(obj + 0x100));
            g.stf(blast + 0x20, ctx->f[1]);
            g.st32(blast + 0x30, g.ld32(obj + 0x104));
            // a2 / a3: left by the loads and the copy
            setReg(ctx, 6, g.ld32(obj + 0x100));
            setReg(ctx, 7, g.ld32(obj + 0x84));
            call(rdram, ctx, runtime, 0x150D68u, {g.ld32(0x3384FCu), blast});
            const uint32_t user = g.ld32(obj + 0xDC);
            if (user != 0)
            {
                call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0x20});
                g.st32(block + 0, 0x14EE38u);
                g.st32(block + 4, 0x14EEC0u);
                g.st32(block + 0x1C, obj);
                const uint32_t list = call(rdram, ctx, runtime, 0x165AB8u,
                                           {g.ld32(0x338668u), g.ld32(obj + 0xDC), g.ld32(obj + 0xE4), block, 8, 0});
                call(rdram, ctx, runtime, 0x165AF8u, {g.ld32(0x338668u), g.ld32(list)});
            }
        }
    }
    ctx->f[0] = -1.0f;
    g.st32(obj + 0xD4, 0);
    g.stf(obj + 0x14, ctx->f[0]);
    call(rdram, ctx, runtime, 0x14F1D0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0014e2b8

// ===== 0x14E4B0 HitTest_14E4B0 (was 0014e4b0_HitTest_14E4B0.cpp) =====
// 0x14E4B0 HitTest_14E4B0(shot, f12 = dt): while a shot is still flying (+0x18 below 0.01) it is tested for what it
// hits. Its
// sphere is the centre +0x7C with radius +0x94 + +0x130 * dt. A shot of the enemies (+0xA4 not 0) is tested
// against the player (*0x6F8948's +0x14, when func_1A4760 says so) and the list func_1A47B0 gives: each target's
// sphere (methods +0xD8 / +0xE0 of the vtable +0x34) must touch it (SpheresTouch_197250) and meet it as it moves
// by +0x120 * dt (MovingSpheresMeet_196F48); a hit sets +0xE8 (unless +0x108) and, for a hittable kind (1, 2, 4
// at the target's +0x44) whose method +0x38 agrees, gives the method +0xC0 the shot, a hit record (flag 0x10
// unless its methods +0x70 or +0x68 say no) and the damage +0x98; it stops at the first hit. A player's shot
// is tested against the target *0x6F8948's +0x14: its sphere (radius 1, 1 up from GetPart40Vec40_13C308), then
// each capsule (GetCapsule_105388 over the groups its method +0x28 lists) within +0x94 of the shot's centre;
// a hit sets +0xE8 and is given as above. A shot that hit with +0xEC above 0 and +0xDC set then turns to face
// along +0x88 - +0x7C (Vec3Normalize_24EA20, SetLookBasis_14DEE8).PS2RECOMP-QUIRK: the compares follow IEEE rules as
// PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014e4b0 {
PS2X_DECOMP(0x14E4B0, HitTest_14E4B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shot = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1B0);
    const uint32_t sphere = frame.at(0), other = frame.at(0x30), list = frame.at(0x60), items = frame.at(0x68);
    const uint32_t mover = frame.at(0x90), still = frame.at(0xC0);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t to, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(to, first);
        g.st32(to + 8, last);
    };
    auto length3 = [&](float x, float y, float z) {
        return FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
    };
    auto method = [&](uint32_t vtable, uint32_t slot, uint32_t base, bool methodInV0) {
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4);
        setReg(ctx, methodInV0 ? 3 : 2, vtable);
        setReg(ctx, methodInV0 ? 2 : 3, fn);
        return call(rdram, ctx, runtime, fn, {base + delta});
    };
    // the kinds that take hits (the jump tables 0x691ED0 / 0x691EF0)
    auto hittable = [&](uint32_t kind) { return kind == 1 || kind == 2 || kind == 4; };
    // the hit given to a target: its method +0xC0 (shot, record, f12 = damage), if its method +0x38 agrees
    auto giveHit = [&](uint32_t target, uint32_t vtableAt, uint32_t record) {
        if (method(g.ld32(vtableAt), 0x38, target, true) == 0)
            return;
        bool full = true;
        if (method(g.ld32(vtableAt), 0x70, target, true) != 0)
            full = false;
        else if (method(g.ld32(vtableAt), 0x68, target, true) != 0)
            full = false;
        g.st32(record, 0);
        g.st32(record + 4, 0x10);
        g.st32(record + 4, full ? g.ld32(record + 4) | 0x10 : g.ld32(record + 4) & ~0x10u);
        setReg(ctx, 5, shot);
        setReg(ctx, 6, record);
        ctx->f[12] = g.ldf(shot + 0x98);
        method(g.ld32(vtableAt), 0xC0, target, false);
    };

    ctx->f[0] = g.ldf(shot + 0x18);
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], asFloat(0x3C23D70Au)))) // 0.01: landed
    {
        retVoid(ctx);
        return;
    }
    const float radius = FPU_ADD_S(g.ldf(shot + 0x94), FPU_MUL_S(g.ldf(shot + 0x130), dt));
    copy3(sphere, shot + 0x7C, 3, 4);
    g.stf(sphere + 0x20, radius);

    if (g.ld32(shot + 0xA4) != 0)
    {
        // an enemies' shot: the player and the list of targets, up to the first hit
        call(rdram, ctx, runtime, 0x3124F4u, {list, 0, 0x2C});
        if (call(rdram, ctx, runtime, 0x1A4760u, {}) != 0)
        {
            const uint32_t from = call(rdram, ctx, runtime, 0x1A47B0u, {});
            g.st32(list + 4, g.ld32(from + 8));
            for (uint32_t i = 0; i < g.ld32(list + 4); ++i)
                g.st32(items + 4 * i, g.ld32(from + 0xC + 4 * i));
            uint32_t holder = call(rdram, ctx, runtime, 0x1D8030u, {});
            if ((holder != 0 ? g.ld32(holder + 0x14) : 0) != 0)
            {
                holder = call(rdram, ctx, runtime, 0x1D8030u, {});
                const uint32_t player = holder != 0 ? g.ld32(holder + 0x14) : 0;
                const uint32_t n = g.ld32(list + 4);
                g.st32(items + 4 * n, player);
                g.st32(list + 4, n + 1);
            }
        }
        if (g.ld32(list) != g.ld32(list + 4) && g.ld32(shot + 0xE8) == 0)
        {
            do
            {
                auto item = [&] { return g.ld32(items + 4 * g.ld32(list)); };
                uint32_t target = item();
                setReg(ctx, 5, other);
                setReg(ctx, 6, target);
                method(g.ld32(target + 0x34), 0xD8, target, false);
                target = item();
                setReg(ctx, 5, target);
                method(g.ld32(target + 0x34), 0xE0, target, true);
                g.stf(other + 0x20, ctx->f[0]);
                if (call(rdram, ctx, runtime, 0x197250u, {sphere, other}) != 0)
                {
                    copy3(mover, shot + 0x7C, 2, 3);
                    g.stf(mover + 0x20, g.ldf(shot + 0x94));
                    copy3(mover + 0x10, shot + 0x120, 6, 2);
                    for (uint32_t o = 0; o < 12; o += 4)
                        g.stf(mover + 0x10 + o, FPU_MUL_S(g.ldf(mover + 0x10 + o), dt));
                    target = item();
                    {
                        const uint32_t vtable = g.ld32(target + 0x34);
                        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xD8));
                        const uint32_t fn = g.ld32(vtable + 0xDC);
                        setReg(ctx, 3, vtable);
                        setReg(ctx, 6, fn);
                        setReg(ctx, 7, target);
                        call(rdram, ctx, runtime, fn, {target + delta, still});
                    }
                    target = item();
                    setReg(ctx, 5, target);
                    method(g.ld32(target + 0x34), 0xE0, target, true);
                    g.stf(still + 0x20, ctx->f[0]);
                    g.st32(still + 0x18, 0);
                    g.st32(still + 0x14, 0);
                    g.st32(still + 0x10, 0);
                    if (call(rdram, ctx, runtime, 0x196F48u, {still, mover}) != 0)
                    {
                        if (g.ld32(shot + 0x108) == 0)
                            g.st32(shot + 0xE8, 1);
                        target = item();
                        const uint32_t body = target != 0 ? target + 0x44 : 0;
                        if (hittable(g.ld32(body)))
                            giveHit(body, body + 4, frame.at(0xF0));
                    }
                }
                if (g.ld32(list) < g.ld32(list + 4))
                    g.st32(list, g.ld32(list) + 1);
            } while (g.ld32(list) != g.ld32(list + 4) && g.ld32(shot + 0xE8) == 0);
        }
    }
    else
    {
        // a player's shot: the target's sphere, then its capsules
        const uint32_t target = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14);
        call(rdram, ctx, runtime, 0x13C308u, {target, other});
        g.stf(other + 0x20, 1.0f);
        g.stf(other + 4, FPU_ADD_S(g.ldf(other + 4), 1.0f));
        if (call(rdram, ctx, runtime, 0x197250u, {other, sphere}) != 0)
        {
            const uint32_t body = target + 0x44;
            setReg(ctx, 5, body);
            const uint32_t capsules = method(g.ld32(target + 0x48), 0x28, body, true);
            if (capsules != 0)
            {
                bool hit = false;
                const int32_t groups = static_cast<int32_t>(g.ld32(capsules + 4));
                for (int32_t group = 0; group < groups && !hit; ++group)
                {
                    int32_t count = 0;
                    if (group >= 0 && static_cast<uint32_t>(group) < g.ld32(capsules + 4))
                        count = static_cast<int32_t>(g.ld32(g.ld32(capsules + 8) + 12 * group));
                    for (int32_t k = 0; k < count && !hit; ++k)
                    {
                        // the capsule: ends +0x60 and +0x70, radius +0x80
                        const uint32_t cap = list, axis = mover, near = still, gap = frame.at(0xD0);
                        const uint32_t centre = frame.at(0xA0), rel = frame.at(0xB0);
                        if (call(rdram, ctx, runtime, 0x105388u, {capsules, static_cast<uint32_t>(group),
                                                                  static_cast<uint32_t>(k), cap}) == 0)
                            continue;
                        const float reach = FPU_ADD_S(g.ldf(cap + 0x20), g.ldf(shot + 0x94));
                        copy3(axis, cap + 0x10, 5, 6);
                        for (uint32_t o = 0; o < 12; o += 4)
                            g.stf(axis + o, FPU_SUB_S(g.ldf(axis + o), g.ldf(cap + o)));
                        const float ax = g.ldf(axis), ay = g.ldf(axis + 4), az = g.ldf(axis + 8);
                        const float length = length3(ax, ay, az);
                        const float inverse = FPU_DIV_S(1.0f, length);
                        g.stf(axis, FPU_MUL_S(ax, inverse));
                        g.stf(axis + 8, FPU_MUL_S(az, inverse));
                        g.stf(axis + 4, FPU_MUL_S(ay, inverse));
                        copy3(centre, shot + 0x7C, 4, 5);
                        copy3(rel, centre, 3, 4);
                        for (uint32_t o = 0; o < 12; o += 4)
                            g.stf(rel + o, FPU_SUB_S(g.ldf(rel + o), g.ldf(cap + o)));
                        const float x = FPU_MUL_S(g.ldf(axis), g.ldf(rel));
                        const float y = FPU_MUL_S(g.ldf(axis + 4), g.ldf(rel + 4));
                        const float along = FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(axis + 8), g.ldf(rel + 8)));
                        uint32_t off; // the shot's centre from the nearest point of the capsule's axis
                        if (!setCC(ctx, FPU_C_LT_S(0.0f, along)))
                            off = rel; // before the first end
                        else if (setCC(ctx, FPU_C_LT_S(length, along)))
                        {
                            copy3(near, centre, 2, 3); // past the second end
                            for (uint32_t o = 0; o < 12; o += 4)
                                g.stf(near + o, FPU_SUB_S(g.ldf(near + o), g.ldf(cap + 0x10 + o)));
                            off = near;
                        }
                        else
                        {
                            g.stf(axis + 8, FPU_MUL_S(g.ldf(axis + 8), along));
                            g.stf(axis, FPU_MUL_S(g.ldf(axis), along));
                            g.stf(axis + 4, FPU_MUL_S(g.ldf(axis + 4), along));
                            copy3(near, cap, 6, 2);
                            for (uint32_t o = 0; o < 12; o += 4)
                                g.stf(near + o, FPU_ADD_S(g.ldf(near + o), g.ldf(axis + o)));
                            copy3(gap, centre, 5, 6);
                            for (uint32_t o = 0; o < 12; o += 4)
                                g.stf(gap + o, FPU_SUB_S(g.ldf(gap + o), g.ldf(near + o)));
                            off = gap;
                        }
                        const float ox = g.ldf(off), oy = g.ldf(off + 4), oz = g.ldf(off + 8);
                        const float distance = length3(ox, oy, oz);
                        ctx->f[0] = distance;
                        if (setCC(ctx, FPU_C_LE_S(distance, reach)))
                            hit = true;
                    }
                }
                if (hit)
                {
                    g.st32(shot + 0xE8, 1);
                    if (hittable(g.ld32(target + 0x44)))
                        giveHit(body, target + 0x48, mover);
                }
            }
        }
    }

    // a shot that hit turns to face along its path (v0 and f0 as the game leaves them on the way out)
    setReg(ctx, 2, g.ld32(shot + 0xE8));
    if (reg(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = 0.0f;
    if (!setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(shot + 0xEC))))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(shot + 0xDC));
    if (reg(ctx, 2) != 0)
    {
        const uint32_t dir = list;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dir + o, FPU_SUB_S(g.ldf(shot + 0x88 + o), g.ldf(shot + 0x7C + o)));
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        call(rdram, ctx, runtime, 0x14DEE8u, {shot, dir});
    }
    retVoid(ctx);
}
} // namespace fn_0014e4b0

// ===== 0x14EDA0 FileStatics_14EDA0 (was 0014eda0_FileStatics_14EDA0.cpp) =====
// 0x14EDA0 FileStatics_14EDA0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6BEFA0 = func_1FC9A8 (0x1FC9A8)(0x692160); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_0014eda0 {
PS2X_DECOMP(0x14EDA0, FileStatics_14EDA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x692160u});
        g.st32(0x6BEFA0u, made);
    }
    retVoid(ctx);
}
} // namespace fn_0014eda0

// ===== 0x14EE08 GetPositionAndW_14EE08 (was 0014ee08_GetPositionAndW_14EE08.cpp) =====
// 0x14EE08 GetPositionAndW_14EE08(obj, out): a method (vtable 0x691F44; funcs2 starts it 10 words early at 0x14EDE0,
// dead tails): out = the vector +0x7C with +0x94 as its 4th word. Leaves +0x94 in f0 as the game does.
#include "ps2x_decomp.h"
namespace fn_0014ee08 {
PS2X_DECOMP(0x14EE08, GetPositionAndW_14EE08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint64_t first = g.ldu64(obj + 0x7C);
    const uint32_t last = g.ld32(obj + 0x84);
    g.stu64(out, first);
    g.st32(out + 8, last);
    setReg64(ctx, 2, first);
    setReg(ctx, 3, last);
    ctx->f[0] = g.ldf(obj + 0x94);
    g.stf(out + 0xC, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_0014ee08

// ===== 0x14EE38 CopyMatrix140_14EE38 (was 0014ee38_CopyMatrix140_14EE38.cpp) =====
// 0x14EE38 CopyMatrix140_14EE38(dst, src): copies src's matrix +0x140 (0x40 bytes) to dst. Reached through a pointer
// (addiu at 0x14E444; funcs2 starts it 2 words early at 0x14EE30, a dead tail). The game copies by doublewords in v0,
// v1, a2, a3 and leaves the last four there.
#include "ps2x_decomp.h"
namespace fn_0014ee38 {
PS2X_DECOMP(0x14EE38, CopyMatrix140_14EE38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        const uint64_t a = g.ldu64(src + 0x140 + half), b = g.ldu64(src + 0x148 + half);
        const uint64_t c = g.ldu64(src + 0x150 + half), d = g.ldu64(src + 0x158 + half);
        g.stu64(dst + half, a);
        g.stu64(dst + half + 8, b);
        g.stu64(dst + half + 0x10, c);
        g.stu64(dst + half + 0x18, d);
        setReg64(ctx, 2, a);
        setReg64(ctx, 3, b);
        setReg64(ctx, 6, c);
        setReg64(ctx, 7, d);
    }
    retVoid(ctx);
}
} // namespace fn_0014ee38

// ===== 0x14EEC0 SetIdentity14EEC0 (was 0014eec0_SetIdentity14EEC0.cpp) =====
// 0x14EEC0 SetIdentity14EEC0(unused, m): m (4x4 floats) = the identity, and the flags word at m->+0xC gets bits
// 0x20003
// (it is the 4th float of the first row); leaves 0x20003 in v0 and 0.0 in f0
#include "ps2x_decomp.h"
namespace fn_0014eec0 {
PS2X_DECOMP(0x14EEC0, SetIdentity14EEC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    const float one = 1.0f, zero = 0.0f;
    g.stf(m + 0x00, one);
    g.stf(m + 0x30, zero);
    g.st32(m + 0x0C, g.ld32(m + 0x0C) | 0x20003u);
    g.stf(m + 0x28, one);
    g.stf(m + 0x14, one);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + off, zero);
    ctx->f[0] = zero;
    ret(ctx, 0x20003u);
}
} // namespace fn_0014eec0

// ===== 0x14EF18 Destroy_14EF18 (was 0014ef18_Destroy_14EF18.cpp) =====
// 0x14EF18 Destroy_14EF18(obj, flags): a destructor: vtables +0xC = 0x691F08 and +4 = 0x691F20; when
// obj->+0xD4 is set func_14E2B8 (0x14E2B8)(obj, 0) and func_14F1D0 (0x14F1D0)(obj); the member destructor func_10F158
// (0x10F158)(obj + 8, 0), +4 = the base vtable 0x68F600, and frees obj (func_2022E0 (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"
namespace fn_0014ef18 {
PS2X_DECOMP(0x14EF18, Destroy_14EF18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t d4 = g.ld32(obj + 0xD4);
    g.st32(obj + 0xC, 0x691F08u);
    g.st32(obj + 4, 0x691F20u);
    if (d4 != 0)
    {
        call(rdram, ctx, runtime, 0x14E2B8u, {obj, 0});
        call(rdram, ctx, runtime, 0x14F1D0u, {obj});
    }
    call(rdram, ctx, runtime, 0x10F158u, {obj + 8, 0});
    g.st32(obj + 4, 0x68F600u);
    setReg(ctx, 2, 0x68F600u);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0014ef18

// ===== 0x14EFA0 InitCamera14EFA0 (was 0014efa0_InitCamera14EFA0.cpp) =====
// 0x14EFA0 InitCamera14EFA0(obj): resets about 40 fields of obj (state 3, rate 0.01, -1.0 / 1.0 / 2.0 / 10001.0
// floats, the rest 0); returns -1.
#include "ps2x_decomp.h"
namespace fn_0014efa0 {
PS2X_DECOMP(0x14EFA0, InitCamera14EFA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC0, 0);
    const float t1 = g.ldf(obj + 0xC0);
    g.stf(obj + 0x138, 0.01f);
    g.stf(obj + 0x14, -1.0f);
    g.stf(obj + 0x98, 1.0f);
    g.st32(obj + 0xBC, 0xFFFFFFFFu);
    g.stf(obj + 0xD0, 2.0f);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0xC4, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x1C, 0);
    g.stf(obj + 0x2C, t1);
    g.stf(obj + 0x28, t1);
    g.stf(obj + 0x24, t1);
    g.stf(obj + 0x70, t1);
    g.stf(obj + 0x74, t1);
    g.stf(obj + 0x78, t1);
    g.st32(obj + 0xE0, 0);
    g.st32(obj + 0xE4, 0);
    g.st32(obj + 0xE8, 0);
    g.st32(obj + 0xD4, 0);
    g.st32(obj + 0xD8, 0);
    g.st32(obj + 0xDC, 0);
    g.st32(obj + 0x9C, 0);
    g.st32(obj + 0xA4, 0);
    g.st32(obj + 0xA8, 0);
    g.stf(obj + 0xAC, t1);
    g.st32(obj + 0xB0, 0);
    g.st32(obj + 0xB4, 0);
    g.st32(obj + 0xA0, 0);
    g.st32(obj + 0xB8, 0);
    g.stf(obj + 0xEC, t1);
    g.stf(obj + 0xF0, t1);
    g.stf(obj + 0x130, t1);
    g.stf(obj + 0x20, 10001.0f);
    g.st32(obj, 3);
    g.stf(obj + 0xF4, t1);
    g.stf(obj + 0xF8, t1);
    g.stf(obj + 0xFC, t1);
    g.st32(obj + 0x100, 0);
    ctx->f[0] = t1;
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_0014efa0

// ===== 0x14F080 Call24BCD0Ex_14F080 (was 0014f080_Call24BCD0Ex_14F080.cpp) =====
// 0x14F080 Call24BCD0Ex_14F080(obj, p): *p (64-bit) = obj->+0x30 (8 bytes), then p->+8 (64-bit) = obj->+0x38 (8
// bytes), then p->+0x10 (64-bit) = obj->+0x40 (8 bytes), then p->+0x18 (64-bit) = obj->+0x48 (8 bytes), then p->+0x20
// (64-bit) = obj->+0x50 (8 bytes), then p->+0x28 (64-bit) = obj->+0x58 (8 bytes), then p->+0x30 (64-bit) = obj->+0x60
// (8 bytes), then p->+0x38 (64-bit) = obj->+0x68 (8 bytes), then 0x24BCD0(p, obj + 0x7C, 2, obj->+0x50 (8 bytes),
// obj->+0x58 (8 bytes), obj->+0x60 (8 bytes), obj->+0x68 (8 bytes), t3 as it came); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014f080 {
PS2X_DECOMP(0x14F080, Call24BCD0Ex_14F080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t pWhole = reg64(ctx, 5); // a1, all 64 bits
    const uint64_t t1 = g.ldu64(obj + 0x30);
    const uint64_t t2 = g.ldu64(obj + 0x38);
    const uint64_t t3 = g.ldu64(obj + 0x40);
    const uint64_t t4 = g.ldu64(obj + 0x48);
    g.stu64(p, t1);
    g.stu64(p + 8, t2);
    g.stu64(p + 0x10, t3);
    g.stu64(p + 0x18, t4);
    const uint64_t t5 = g.ldu64(obj + 0x50);
    const uint64_t t6 = g.ldu64(obj + 0x58);
    const uint64_t t7 = g.ldu64(obj + 0x60);
    const uint64_t t8 = g.ldu64(obj + 0x68);
    g.stu64(p + 0x20, t5);
    g.stu64(p + 0x28, t6);
    g.stu64(p + 0x30, t7);
    g.stu64(p + 0x38, t8);
    setReg64(ctx, 4, pWhole);
    setReg(ctx, 5, obj + 0x7C);
    setReg(ctx, 6, 2);
    setReg64(ctx, 7, t5);
    setReg64(ctx, 8, t6);
    setReg64(ctx, 9, t7);
    setReg64(ctx, 10, t8);
    call(rdram, ctx, runtime, 0x24BCD0u);
    retVoid(ctx);
}
} // namespace fn_0014f080

// ===== 0x14F130 SetFieldBC_14F130 (was 0014f130_SetFieldBC_14F130.cpp) =====
// 0x14F130 SetFieldBC_14F130(obj, value): the word at +0xBC of the object = value.
#include "ps2x_decomp.h"
namespace fn_0014f130 {
PS2X_DECOMP(0x14F130, SetFieldBC_14F130, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0xBC, value);
    retVoid(ctx);
}
} // namespace fn_0014f130

// ===== 0x14F138 SetFieldA0AndRate (was 0014f138_SetFieldA0AndRate.cpp) =====
// 0x14F138 SetFieldA0AndRate(obj, value): obj+0xA0 = value, the float obj+0x138 = 0.01.
#include "ps2x_decomp.h"
namespace fn_0014f138 {
PS2X_DECOMP(0x14F138, SetFieldA0AndRate, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0xA0, value);
    g.stf(obj + 0x138, 0.01f);
    ctx->f[0] = 0.01f;
    retVoid(ctx);
}
} // namespace fn_0014f138

// ===== 0x14F150 CallReturn0Ex_14F150 (was 0014f150_CallReturn0Ex_14F150.cpp) =====
// 0x14F150 CallReturn0Ex_14F150(obj): *buf (64-bit) = obj->+0x7C (8 bytes), then buf->+8 = obj->+0x84, then
// buf->+0x10 (64-bit) = obj->+0x24 (8 bytes), then buf->+0x18 = obj->+0x2C, then f13 = 30.0f, then f14 = 0.0f, then
// res = Return0_1A4F50 (0x1A4F50)(buf, buf + 0x10, buf + 0x20, 0, obj->+0x24 (8 bytes), obj->+0x2C), then obj->+0xB8
// = res, then obj->+0xD0 (float) = 2.0f, then f0 (returned) = 2.0f; v0 stays what that call returned
#include "ps2x_decomp.h"
namespace fn_0014f150 {
PS2X_DECOMP(0x14F150, CallReturn0Ex_14F150, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50); // its stack frame (buffers the callees fill)
    const uint64_t t1 = g.ldu64(obj + 0x7C);
    const uint32_t t2 = g.ld32(obj + 0x84);
    g.stu64(frame.at(0), t1);
    g.st32(frame.at(8), t2);
    const uint64_t t3 = g.ldu64(obj + 0x24);
    const uint32_t t4 = g.ld32(obj + 0x2C);
    g.stu64(frame.at(0x10), t3);
    g.st32(frame.at(0x18), t4);
    setReg64(ctx, 8, t3);
    setReg(ctx, 9, t4);
    ctx->f[13] = 30.0f;
    ctx->f[14] = 0.0f;
    const uint32_t res = call(rdram, ctx, runtime, 0x1A4F50u, {frame.at(0), frame.at(0x10), frame.at(0x20), 0});
    g.st32(obj + 0xB8, res);
    g.stf(obj + 0xD0, 2.0f);
    ctx->f[0] = 2.0f;
    retVoid(ctx);
}
} // namespace fn_0014f150

// ===== 0x14F1D0 ReleaseFieldD8_14F1D0 (was 0014f1d0_ReleaseFieldD8_14F1D0.cpp) =====
// 0x14F1D0 ReleaseFieldD8_14F1D0(obj): when obj->+0xD8 is set, func_164248 (0x164248)(the object at
// 0x338668, it) and obj->+0xD8 = 0; returns what the call returned
#include "ps2x_decomp.h"
namespace fn_0014f1d0 {
PS2X_DECOMP(0x14F1D0, ReleaseFieldD8_14F1D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0xD8);
    setReg(ctx, 5, held);
    setReg(ctx, 2, 0x340000u);
    if (held != 0)
    {
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u)});
        g.st32(obj + 0xD8, 0);
    }
    retVoid(ctx);
}
} // namespace fn_0014f1d0

// ===== 0x14F208 ClearFieldD8IfMatch (was 0014f208_ClearFieldD8IfMatch.cpp) =====
// 0x14F208 ClearFieldD8IfMatch(obj, value): obj+0xD8 = 0 if it is value (whole register compared); returns the old
// +0xD8.
#include "ps2x_decomp.h"
namespace fn_0014f208 {
PS2X_DECOMP(0x14F208, ClearFieldD8IfMatch, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t old = g.ld32(obj + 0xD8);
    if (sext(old) == reg64(ctx, 5))
        g.st32(obj + 0xD8, 0);
    ret(ctx, old);
}
} // namespace fn_0014f208

// ===== 0x14F220 CopyFloatTo94 (was 0014f220_CopyFloatTo94.cpp) =====
// 0x14F220 CopyFloatTo94(obj, p): copies the float at p to obj+0x94; returns it in f0.
#include "ps2x_decomp.h"
namespace fn_0014f220 {
PS2X_DECOMP(0x14F220, CopyFloatTo94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float t1 = g.ldf(p);
    g.stf(obj + 0x94, t1);
    ctx->f[0] = t1;
    retVoid(ctx);
}
} // namespace fn_0014f220

// ===== 0x14F230 GetFieldE8_14F230 (was 0014f230_GetFieldE8_14F230.cpp) =====
// 0x14F230 GetFieldE8_14F230(obj): the word at +0xE8 of the object.
#include "ps2x_decomp.h"
namespace fn_0014f230 {
PS2X_DECOMP(0x14F230, GetFieldE8_14F230, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xE8));
}
} // namespace fn_0014f230

// ===== 0x14F238 DoNothing_14F238 (was 0014f238_DoNothing_14F238.cpp) =====
// 0x14F238 DoNothing_14F238(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0014f238 {
PS2X_DECOMP(0x14F238, DoNothing_14F238, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0014f238

// ===== 0x14F240 SetFieldE0_14F240 (was 0014f240_SetFieldE0_14F240.cpp) =====
// 0x14F240 SetFieldE0_14F240(obj, value): the word at +0xE0 of the object = value.
#include "ps2x_decomp.h"
namespace fn_0014f240 {
PS2X_DECOMP(0x14F240, SetFieldE0_14F240, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0xE0, value);
    retVoid(ctx);
}
} // namespace fn_0014f240

// ===== 0x14F248 AddVec7CSave88 (was 0014f248_AddVec7CSave88.cpp) =====
// 0x14F248 AddVec7CSave88(obj, p): obj+0x7C..+0x84 += the 3 floats at p (each added as the original does), then
// copies the result to obj+0x88.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014f248 {
PS2X_DECOMP(0x14F248, AddVec7CSave88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float t1 = g.ldf(obj + 0x7C);
    const float t2 = g.ldf(p);
    const float t3 = g.ldf(obj + 0x80);
    const float t4 = FPU_ADD_S(t1, t2);
    const float t5 = g.ldf(obj + 0x84);
    g.stf(obj + 0x7C, t4);
    const float t6 = g.ldf(p + 4);
    const float t7 = FPU_ADD_S(t3, t6);
    g.stf(obj + 0x80, t7);
    const float t8 = g.ldf(p + 8);
    const float t9 = FPU_ADD_S(t5, t8);
    g.stf(obj + 0x84, t9);
    const uint64_t t10 = g.ldu64(obj + 0x7C);
    const uint32_t t11 = g.ld32(obj + 0x84);
    g.stu64(obj + 0x88, t10);
    g.st32(obj + 0x90, t11);
    ctx->f[0] = t8;
    setReg64(ctx, 2, t10);
    retVoid(ctx);
}
} // namespace fn_0014f248

// ===== 0x14F298 StaticConstructors_14F298 (was 0014f298_StaticConstructors_14F298.cpp) =====
// 0x14F298 StaticConstructors_14F298(): runs the static constructors of one source file: func_14EDA0 (0x14EDA0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0014f298 {
PS2X_DECOMP(0x14F298, StaticConstructors_14F298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x14EDA0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0014f298

// ===== 0x14F2B8 Construct_14F2B8 (was 0014f2b8_Construct_14F2B8.cpp) =====
// 0x14F2B8 Construct_14F2B8(obj): +0 = 1, the vtable 0x692268 (+4), +0x8 to +0x14 = 0 and the floats +0x20 to
// +0x28 = 0.0f; the classes 0x6BEFC0, 0x6BEFC8 and 0x6BEFB8 are registered (func_1FE690 (0x1FE690)), obj listens for
// 0x6BEFB8, 0x6B44C8, 0x6F8880, 0x6BF888, 0x6BF890 and 0x6BF8D0 (func_1FF260 (0x1FF260)(obj, id, handler, 0x8000)),
// then func_150190 (0x150190)(obj); returns obj
#include "ps2x_decomp.h"
namespace fn_0014f2b8 {
PS2X_DECOMP(0x14F2B8, Construct_14F2B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = 0.0f;
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0, 1);
    g.st32(obj + 4, 0x692268u);
    g.stf(obj + 0x20, ctx->f[0]);
    g.stf(obj + 0x28, ctx->f[0]);
    g.stf(obj + 0x24, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFC0u, 0x6921E0u, 0x6921F8u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFC8u, 0x692210u, 0x6921F8u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFB8u, 0x692228u, 0x692240u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BEFB8u, 0x692240u, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6B44C8u, 0x692250u, 0x8000});
    const uint32_t ids[] = {0x6F8880u, 0x6BF888u, 0x6BF890u, 0x6BF8D0u};
    for (const uint32_t id : ids)
        call(rdram, ctx, runtime, 0x1FF260u, {obj, id, 0, 0x8000});
    call(rdram, ctx, runtime, 0x150190u, {obj});
    ret(ctx, obj);
}
} // namespace fn_0014f2b8

// ===== 0x14F418 ClearLists_14F418 (was 0014f418_ClearLists_14F418.cpp) =====
// 0x14F418 ClearLists_14F418(obj): both lists (head and count at +8/+0xC and +0x10/+0x14, nodes linked through
// +0x180 next and +0x184 previous) are emptied from the head: each node is unlinked, func_14EF18 (0x14EF18)(node, 2)
// and
// func_2022E0 (0x2022E0)(node); then +0x18 and +0x1C = 0
#include "ps2x_decomp.h"
namespace fn_0014f418 {
PS2X_DECOMP(0x14F418, ClearLists_14F418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const auto clear = [&](uint32_t list)
    {
        for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(list))
        {
            const uint32_t prev = g.ld32(node + 0x184);
            if (prev != 0)
                g.st32(prev + 0x180, g.ld32(node + 0x180));
            const uint32_t next = g.ld32(node + 0x180);
            if (next != 0)
                g.st32(next + 0x184, g.ld32(node + 0x184));
            if (g.ld32(list) == node)
                g.st32(list, g.ld32(node + 0x180));
            g.st32(list + 4, g.ld32(list + 4) - 1);
            call(rdram, ctx, runtime, 0x14EF18u, {node, 2});
            call(rdram, ctx, runtime, 0x2022E0u, {node});
        }
    };
    clear(obj + 8);
    clear(obj + 0x10);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x18, 0);
    retVoid(ctx);
}
} // namespace fn_0014f418

// ===== 0x14F540 Destruct_14F540 (was 0014f540_Destruct_14F540.cpp) =====
// 0x14F540 Destruct_14F540(obj, flags): +4 = 0x692268; obj leaves the messages 0x6BF890, 0x6BF888, 0x6F8880,
// 0x6BEFB8, 0x6B44C8 and 0x6BF8D0 (func_1FEC30 (0x1FEC30)), the handles 0x6BEFB8..0x6BEFC8 are reset (func_1FEB08
// (0x1FEB08)) and func_14F418 (0x14F418)(obj) runs; the two lists +8 and +0x10 (count at +0xC / +0x14, nodes linked
// by
// +0x180 next and +0x184 back) are emptied from the head, each node unlinked and freed (func_14EF18 (0x14EF18)(node,
// 2),
// func_2022E0 (0x2022E0)); +0x18 = +0x1C = 0, whatever is still on the lists is freed too, and func_1FF188
// (0x1FF188)(obj,
// flags) finishes
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0014f540 {
PS2X_DECOMP(0x14F540, Destruct_14F540, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t lists = obj + 8;
    g.st32(obj + 4, 0x692268u);
    for (const uint32_t m : {0x6BF890u, 0x6BF888u, 0x6F8880u, 0x6BEFB8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, m});
    for (const uint32_t h : {0x6BEFB8u, 0x6BEFC0u, 0x6BEFC8u})
        call(rdram, ctx, runtime, 0x1FEB08u, {h});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6B44C8u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6BF8D0u});
    call(rdram, ctx, runtime, 0x14F418u, {obj});
    auto freeNode = [&](uint32_t node)
    {
        if (node == 0)
            return;
        call(rdram, ctx, runtime, 0x14EF18u, {node, 2});
        call(rdram, ctx, runtime, 0x2022E0u, {node});
    };
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t head = lists + 8 * k, count = head + 4;
        for (uint32_t node = g.ld32(head); node != 0; node = g.ld32(head))
        {
            const uint32_t back = g.ld32(node + 0x184);
            if (back != 0)
                g.st32(back + 0x180, g.ld32(node + 0x180));
            const uint32_t next = g.ld32(node + 0x180);
            if (next != 0)
                g.st32(next + 0x184, g.ld32(node + 0x184));
            if (g.ld32(head) == node)
                g.st32(head, g.ld32(node + 0x180));
            g.st32(count, g.ld32(count) - 1);
            freeNode(node);
        }
    }
    uint32_t rest = g.ld32(lists + 8);
    g.st32(lists + 0x10, 0);
    g.st32(lists + 0x14, 0);
    while (rest != 0)
    {
        const uint32_t node = rest;
        rest = g.ld32(rest + 0x180);
        freeNode(node);
    }
    rest = g.ld32(lists);
    while (rest != 0)
    {
        const uint32_t node = rest;
        rest = g.ld32(rest + 0x180);
        freeNode(node);
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF188u, {obj, flags})), retVoid(ctx));
}
} // namespace fn_0014f540

// ===== 0x14F790 OnMessage_14F790 (was 0014f790_OnMessage_14F790.cpp) =====
// 0x14F790 OnMessage_14F790(obj, msg): by the message type: *0x6F8880 runs func_150448 (0x150448)(obj, f12 =
// msg->+4->+8); *0x6B44C8 copies the position msg->+4 (12 bytes) to +0x20 and adds 1 to the float +0x24; *0x6BEFB8
// runs
// func_14F938 (0x14F938)(obj, msg->+4); *0x6BF888 / *0x6BF890 run func_150368 (0x150368)(obj); *0x6BF880 sets the
// pool
// size +0x18 = +0x1C = 15, makes that many nodes (func_2023C0 (0x2023C0)(0x190, 2), func_14D4A8 (0x14D4A8)) pushed on
// the
// list +8 (count +0xC; +0x180 next, +0x184 back) and func_1FF260 (0x1FF260)(obj, 0x6F8880, 0, 0x8000); *0x6BF8D0 runs
// func_150318 (0x150318)(obj, msg->+4). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014f790 {
PS2X_DECOMP(0x14F790, OnMessage_14F790, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t type = g.ld32(msg);
    if (type == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        (static_cast<void>(call(rdram, ctx, runtime, 0x150448u, {obj, msg, type})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B44C8u))
    {
        const uint32_t pos = g.ld32(msg + 4);
        ctx->f[1] = 1.0f;
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(obj + 0x20 + i, g.ld32(pos + i));
        ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x24), ctx->f[1]);
        g.stf(obj + 0x24, ctx->f[0]);
        ret(ctx, pos);
        return;
    }
    if (type == g.ld32(0x6BEFB8u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x14F938u, {obj, g.ld32(msg + 4), type})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6BF888u) || type == g.ld32(0x6BF890u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x150368u, {obj, msg, type})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6BF880u))
    {
        const uint32_t list = obj + 8;
        g.st32(list + 0x14, 0xF);
        g.st32(list + 0x10, 0xF);
        uint32_t i = 0;
        do
        {
            const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x190, 2});
            call(rdram, ctx, runtime, 0x14D4A8u, {node});
            const uint32_t head = g.ld32(list);
            g.st32(node + 0x180, 0);
            g.st32(node + 0x184, 0);
            if (head != 0)
                g.st32(head + 0x184, node);
            ++i;
            g.st32(node + 0x184, 0);
            g.st32(node + 0x180, g.ld32(list));
            g.st32(list, node);
            g.st32(list + 4, g.ld32(list + 4) + 1);
        } while (i < g.ld32(list + 0x10));
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8880u, 0, 0x8000})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6BF8D0u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x150318u, {obj, g.ld32(msg + 4), type})), retVoid(ctx));
        return;
    }
    ret(ctx, 0x6C0000u);
}
} // namespace fn_0014f790

// ===== 0x14F938 StartCamera_14F938 (was 0014f938_StartCamera_14F938.cpp) =====
// 0x14F938 StartCamera_14F938(pool, params): starts a camera from params. It takes the pool's first free one
// (+8 list, +0xC count; next/prev at +0x180/+0x184) onto the active list (+0x10, +0x14; +0x1C counts down), or with
// none
// free reuses the active one with the largest +0x14 (Finish_14E2B8). Then InitCamera14EFA0_14EFA0, a list request for
// params +0 and +0x70 with the three callbacks 0x150270, 0x150298, 0x1502F0 (StartOrGetList_165AB8 on *0x338668, 3)
// and its frame (GetField4IfField0_165850); it copies the settings (+0xE4, +0x7C point, +0x18, +0x104 .. +0x110,
// +0x134,
// +0x1C (10 when 0)). With an angle limit (+0x84 and +0x44, or +0x48) it aims up at asin(9.81 * +0x40 / +0x3C^2) / 2
// held
// to +0x44 .. +0x48 degrees (Asinf26CD80, Cosf26C3A0, Sinf26C590) at distance +0x3C along the flat of +0x20; else it
// faces +0x20 normalised (Dot3_1190B0, sqrt), with +0x8C held below the pitch *0x3384F8 (its cosine cached at
// *0x6BEFA8 / *0x6BEFAC; TanF_26C680, Vec3Normalize_24EA20) (SetFacing14D5F0_14D5F0). Then the rate (+0x88:
// SetFieldA0AndRate_14F138, SetFieldBC_14F130 with +0x80 or +0xB8 = +0x7C), its matrix (Call24BCD0Ex_14F080,
// RwFrameTransform_2267A0), more settings, the mode +0x100 / +0xA8 from +0x74, +0xA4, SetFieldE0_14F240, +0xB0,
// +0xB4,
// Start_14E050, CopyFloatTo94_14F220 (+0x4C), and the sound handle *0x6BEFC0 is told (NotifyAndRelease_1FF460 with
// {handle, camera}, unless it is *0x701A70 or empty). Gives back what the code leaves in v0.PS2RECOMP-QUIRK: the
// compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0014f938 {
PS2X_DECOMP(0x14F938, StartCamera_14F938, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), params = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    const uint32_t request = frame.at(0), facing = frame.at(0x20), flat = frame.at(0x30), matrix = frame.at(0x40);
    const float deg = asFloat(0x3C8EFA35u); // pi / 180
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };

    // a free camera onto the active list
    uint32_t cam = g.ld32(pool + 8);
    if (cam != 0)
    {
        const uint32_t prev = g.ld32(cam + 0x184);
        if (prev != 0)
            g.st32(prev + 0x180, g.ld32(cam + 0x180));
        const uint32_t next = g.ld32(cam + 0x180);
        if (next != 0)
            g.st32(next + 0x184, g.ld32(cam + 0x184));
        if (g.ld32(pool + 8) == cam)
            g.st32(pool + 8, g.ld32(cam + 0x180));
        g.st32(pool + 0xC, g.ld32(pool + 0xC) - 1);
        if (g.ld32(pool + 0x10) != 0)
            g.st32(g.ld32(pool + 0x10) + 0x184, cam);
        g.st32(cam + 0x184, 0);
        g.st32(cam + 0x180, g.ld32(pool + 0x10));
        g.st32(pool + 0x10, cam);
        g.st32(pool + 0x14, g.ld32(pool + 0x14) + 1);
        g.st32(pool + 0x1C, g.ld32(pool + 0x1C) - 1);
    }
    else
    {
        // none free: the active one with the largest +0x14
        float most = 0.0f;
        uint32_t oldest = 0;
        for (uint32_t c = g.ld32(pool + 0x10); c != 0; c = g.ld32(c + 0x180))
        {
            ctx->f[0] = g.ldf(c + 0x14);
            if (setCC(ctx, FPU_C_LT_S(most, ctx->f[0])))
            {
                most = ctx->f[0];
                oldest = c;
            }
        }
        if (oldest == 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x14E2B8u, {oldest, 0u});
        cam = oldest;
    }
    call(rdram, ctx, runtime, 0x14EFA0u, {cam});
    if (g.ld32(params + 0x80) != 0)
        g.st32(cam + 0x10, 1);

    // its frame, from a list request
    call(rdram, ctx, runtime, 0x3124F4u, {request, 0u, 0x20u});
    const uint32_t lists = g.ld32(0x338668u);
    g.st32(request + 4, 0x150298u);
    g.st32(request + 0, 0x150270u);
    g.st32(request + 0xC, 0x1502F0u);
    g.st32(request + 0x1C, cam);
    const uint32_t found =
        call(rdram, ctx, runtime, 0x165AB8u, {lists, g.ld32(params + 0), g.ld32(params + 0x70), request, 3u, 0u});
    if (g.ld32(found + 0x20) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t entry = g.ld32(found + 0);
    const uint32_t frameObj = call(rdram, ctx, runtime, 0x165850u, {lists, entry});
    g.st32(cam + 0xD8, entry);
    if (frameObj == 0)
    {
        retVoid(ctx);
        return;
    }

    // the settings
    g.st32(cam + 0xE4, g.ld32(params + 0x70));
    g.stu64(cam + 0x7C, g.ldu64(params + 0x10));
    g.st32(cam + 0x84, g.ld32(params + 0x18));
    g.stf(cam + 0x18, g.ldf(params + 0x38));
    g.st32(cam + 0x104, g.ld32(params + 0x94));
    g.st32(cam + 0x108, g.ld32(params + 0x98));
    g.st32(cam + 0x10C, g.ld32(params + 0x9C));
    g.st32(cam + 0x110, g.ld32(params + 0xA0));
    g.st32(cam + 0x134, g.ld32(params + 0x78));
    const float wide = g.ldf(params + 0x30);
    g.stf(cam + 0x1C, setCC(ctx, FPU_C_EQ_S(wide, 0.0f)) ? 10.0f : wide);

    bool aimUp;
    if (g.ld32(params + 0x84) != 0 && !setCC(ctx, FPU_C_EQ_S(g.ldf(params + 0x44), 0.0f)))
        aimUp = true;
    else
        aimUp = !setCC(ctx, FPU_C_EQ_S(g.ldf(params + 0x48), 0.0f));
    if (aimUp)
    {
        // aim up as a throw would: asin(g * height / distance^2) / 2, held to the angle limits
        const float dist = g.ldf(params + 0x3C);
        const float square = FPU_MUL_S(dist, dist);
        if (square == 0.0f)
            ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
        const float ratio = FPU_DIV_S(FPU_MUL_S(g.ldf(params + 0x40), asFloat(0x411CF5C3u)), square); // 9.81
        g.stf(frame.at(0x80), -1.0f);
        g.stf(frame.at(0x88), 1.0f);
        g.stf(frame.at(0x84), ratio);
        float s = setCC(ctx, FPU_C_LT_S(-1.0f, ratio)) ? ratio : -1.0f;
        s = setCC(ctx, FPU_C_LT_S(s, 1.0f)) ? s : 1.0f;
        ctx->f[12] = s;
        call(rdram, ctx, runtime, 0x26CD80u);
        const float lowest = FPU_MUL_S(g.ldf(params + 0x44), deg);
        const float half = FPU_MUL_S(ctx->f[0], 0.5f);
        g.stf(frame.at(0x90), lowest);
        g.stf(frame.at(0x8C), half);
        float angle = setCC(ctx, FPU_C_LT_S(half, lowest)) ? lowest : half;
        g.stf(frame.at(0x8C), angle);
        const float highest = FPU_MUL_S(g.ldf(params + 0x48), deg);
        g.stf(frame.at(0x94), highest);
        if (setCC(ctx, FPU_C_LT_S(highest, angle)))
            angle = highest;
        g.stf(frame.at(0x8C), angle);
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u);
        const float across = FPU_MUL_S(dist, ctx->f[0]);
        ctx->f[12] = g.ldf(frame.at(0x8C));
        call(rdram, ctx, runtime, 0x26C590u);
        const float height = FPU_MUL_S(dist, ctx->f[0]);
        copy3(facing, params + 0x20);
        g.st32(facing + 4, 0);
        call(rdram, ctx, runtime, 0x14D5F0u, {cam, facing});
        g.stf(cam + 0x74, height);
        g.stf(cam + 0x130, across);
        g.st32(cam + 0x9C, 1);
        g.st32(cam + 0x70, 0);
        g.stf(cam + 0x78, across);
    }
    else
    {
        // face +0x20, normalised (zero stays zero)
        copy3(facing, params + 0x20);
        call(rdram, ctx, runtime, 0x1190B0u, {facing, facing});
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(facing + o, FPU_MUL_S(g.ldf(facing + o), scale));
        if (g.ld32(params + 0x8C) != 0)
        {
            // not steeper than the pitch limit
            copy3(flat, facing);
            g.st32(flat + 4, 0);
            call(rdram, ctx, runtime, 0x24EA20u, {flat, flat});
            const float fx = FPU_MUL_S(g.ldf(flat + 0), g.ldf(facing + 0));
            const float fy = FPU_MUL_S(g.ldf(flat + 4), g.ldf(facing + 4));
            const float level = FPU_ADD_S(FPU_ADD_S(fx, fy), FPU_MUL_S(g.ldf(flat + 8), g.ldf(facing + 8)));
            if (g.ld32(0x6BEFACu) == 0)
            {
                ctx->f[12] = g.ldf(0x3384F8u);
                call(rdram, ctx, runtime, 0x26C3A0u);
                g.stf(0x6BEFA8u, ctx->f[0]);
                g.st32(0x6BEFACu, 1);
            }
            if (setCC(ctx, FPU_C_LT_S(level, g.ldf(0x6BEFA8u))))
            {
                const bool upward = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(params + 0x24)));
                ctx->f[12] = g.ldf(0x3384F8u);
                call(rdram, ctx, runtime, 0x26C680u);
                g.stf(flat + 4, upward ? ctx->f[0] : FPU_NEG_S(ctx->f[0]));
                call(rdram, ctx, runtime, 0x24EA20u, {facing, flat});
            }
        }
        call(rdram, ctx, runtime, 0x14D5F0u, {cam, facing});
        const float dist = g.ldf(params + 0x3C);
        g.st32(cam + 0x70, 0);
        g.stf(cam + 0x130, dist);
        g.st32(cam + 0x74, 0);
        g.stf(cam + 0x78, dist);
        g.st32(cam + 0x9C, 0);
    }

    // the rate and its matrix
    if (g.ld32(params + 0x88) != 0)
    {
        call(rdram, ctx, runtime, 0x14F138u, {cam, 1u});
        if (g.ld32(params + 0x80) != 0)
            call(rdram, ctx, runtime, 0x14F130u, {cam, g.ld32(params + 0x7C)});
        else
            g.st32(cam + 0xB8, g.ld32(params + 0x7C));
    }
    const uint32_t rwFrame = g.ld32(frameObj + 4);
    call(rdram, ctx, runtime, 0x14F080u, {cam, matrix});
    call(rdram, ctx, runtime, 0x2267A0u, {rwFrame, matrix, 0u});
    g.stf(cam + 0x98, g.ldf(params + 0x5C));
    g.st32(cam + 0xDC, g.ld32(params + 4));
    g.stf(cam + 0xEC, g.ldf(params + 0x50));
    g.stf(cam + 0xF0, g.ldf(params + 0x54));
    g.stf(cam + 0xF4, g.ldf(params + 0x58));
    g.stf(cam + 0xF8, g.ldf(params + 0x34));
    g.stf(cam + 0xFC, g.ldf(params + 0x60));
    // the mode: +0x74 below 3 as it is, else 0 (and +0xA8 when +0xEC is above 0)
    if (g.ld32(params + 0x80) != 0 && g.ld32(params + 0x88) == 0)
        g.st32(cam + 0xA8, 0);
    else
    {
        const uint32_t mode = g.ld32(params + 0x74);
        if (mode < 3)
        {
            g.st32(cam + 0x100, mode);
            g.st32(cam + 0xA8, 0);
        }
        else
        {
            g.st32(cam + 0x100, 0);
            g.st32(cam + 0xA8, setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(cam + 0xEC))) ? 1u : 0u);
        }
    }
    g.st32(cam + 0xA4, g.ld32(params + 0x90));
    call(rdram, ctx, runtime, 0x14F240u, {cam, g.ld32(params + 0x6C)});
    g.st32(cam + 0xB0, g.ld32(params + 0x64));
    g.st32(cam + 0xB4, g.ld32(params + 0x68));
    call(rdram, ctx, runtime, 0x14E050u, {cam});
    call(rdram, ctx, runtime, 0x14F220u, {cam, params + 0x4C});

    // tell the sound handle
    const uint32_t handle = g.ld32(0x6BEFC0u);
    if (handle == g.ld32(0x701A70u))
        setReg(ctx, 2, handle);
    else if (g.ld32(handle) == 0)
        setReg(ctx, 2, 0);
    else
    {
        g.st32(facing + 0, handle);
        g.st32(facing + 4, cam);
        call(rdram, ctx, runtime, 0x1FF460u, {facing});
    }
    retVoid(ctx);
}
} // namespace fn_0014f938

// ===== 0x150018 FileStatics_150018 (was 00150018_FileStatics_150018.cpp) =====
// 0x150018 FileStatics_150018(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the word 0x6BEFB0 = func_1FC9A8 (0x1FC9A8)(0x692288), then the refs 0x6BEFB8, 0x6BEFC0, 0x6BEFC8 cleared
// (ClearRef (0x1FEF98)). Teardown: DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2) for them in the other order.
#include "ps2x_decomp.h"
namespace fn_00150018 {
PS2X_DECOMP(0x150018, FileStatics_150018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (initialize != 0)
    {
        g.st32(0x6BEFB0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x692288u}));
        for (const uint32_t ref : {0x6BEFB8u, 0x6BEFC0u, 0x6BEFC8u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (const uint32_t ref : {0x6BEFC8u, 0x6BEFC0u, 0x6BEFB8u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_00150018

// ===== 0x1500B0 InitObject1500B0 (was 001500b0_InitObject1500B0.cpp) =====
// 0x1500B0 InitObject1500B0(obj): zeroes obj+0 to +0xA0 and puts the marker 0xDEADFACE in +0x6C, +0x70, +0x7C;
// returns obj.
#include "ps2x_decomp.h"
namespace fn_001500b0 {
PS2X_DECOMP(0x1500B0, InitObject1500B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x4C, 0);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x58, 0);
    g.st32(obj + 0x5C, 0);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x74, 0);
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0x84, 0);
    g.st32(obj + 0x88, 0);
    g.st32(obj + 0x8C, 0);
    g.st32(obj + 0x90, 0);
    g.st32(obj + 0x98, 0);
    g.st32(obj + 0x9C, 0);
    g.st32(obj + 0xA0, 0);
    g.st32(obj + 0x6C, 0xDEADFACEu);
    g.st32(obj + 0x70, 0xDEADFACEu);
    g.st32(obj + 0x7C, 0xDEADFACEu);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001500b0

// ===== 0x150158 Destroy_150158 (was 00150158_Destroy_150158.cpp) =====
// 0x150158 Destroy_150158(obj, flags): a deleting destructor: obj->+0x7C, +0x6C and +0x70 =
// 0xDEADFACE (poisoned), then func_2022E0 (0x2022E0)(obj, 1) (frees it) when bit 0 of flags is set; returns
// 0xDEADFACE when not
#include "ps2x_decomp.h"
namespace fn_00150158 {
PS2X_DECOMP(0x150158, Destroy_150158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0xDEADFACEu);
    setReg64(ctx, 5, reg64(ctx, 5) & 1);
    g.st32(obj + 0x7C, 0xDEADFACEu);
    g.st32(obj + 0x6C, 0xDEADFACEu);
    g.st32(obj + 0x70, 0xDEADFACEu);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00150158

// ===== 0x150190 FillPool_150190 (was 00150190_FillPool_150190.cpp) =====
// 0x150190 FillPool_150190(obj): the pool at obj + 8 {head, count, ?, ?, capacity +0x10, +0x14}: both sizes = 15,
// then capacity times a 0x190-byte object is allocated (func_2023C0 (0x2023C0)(0x190, 2)), set up
// (InitObject14D4A8 (0x14D4A8)) and pushed in front of the doubly linked list (next +0x180, prev +0x184); count goes
// up each time. Returns the last count.
#include "ps2x_decomp.h"
namespace fn_00150190 {
PS2X_DECOMP(0x150190, FillPool_150190, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0) + 8;
    g.st32(pool + 0x14, 15);
    g.st32(pool + 0x10, 15);
    uint32_t count = 0;
    uint64_t made = 0;
    do
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0x190, 2});
        ++made;
        const uint64_t itemWhole = reg64(ctx, 2);
        const uint32_t item = static_cast<uint32_t>(itemWhole);
        setReg64(ctx, 4, itemWhole);
        call(rdram, ctx, runtime, 0x14D4A8u);
        g.st32(item + 0x180, 0);
        g.st32(item + 0x184, 0);
        if (const uint32_t head = g.ld32(pool); head != 0)
            g.st32(head + 0x184, item);
        const uint32_t head = g.ld32(pool);
        g.st32(item + 0x184, 0);
        g.st32(item + 0x180, head);
        g.st32(pool, item);
        count = g.ld32(pool + 4) + 1;
        g.st32(pool + 4, count);
    } while (made < sext(g.ld32(pool + 0x10)));
    ret(ctx, count);
}
} // namespace fn_00150190

// ===== 0x150228 CreateSingletonAndStart_150228 (was 00150228_CreateSingletonAndStart_150228.cpp) =====
// 0x150228 CreateSingletonAndStart_150228(): allocates 0x2C bytes (func_2023C0 (0x2023C0)(0x2C, 2)), constructs
// it (func_14F2B8 (0x14F2B8)), keeps it in the word at 0x3384F4, then func_1512A8 (0x1512A8); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00150228 {
PS2X_DECOMP(0x150228, CreateSingletonAndStart_150228, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x2C, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x14F2B8u, {memory});
    g.st32(0x3384F4u, made);
    call(rdram, ctx, runtime, 0x1512A8u);
    retVoid(ctx);
}
} // namespace fn_00150228

// ===== 0x150270 CallSwapped_150270 (was 00150270_CallSwapped_150270.cpp) =====
// 0x150270 CallSwapped_150270(a, b): Call24BCD0Ex_14F080(b, a), its two arguments the other way round; returns its
// result.
#include "ps2x_decomp.h"
namespace fn_00150270 {
PS2X_DECOMP(0x150270, CallSwapped_150270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 2, a);
    const Frame frame(ctx, 0x10);
    setReg64(ctx, 4, b);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x14F080u, {}); // Call24BCD0Ex_14F080(b, a)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_00150270

// ===== 0x150298 SetIdentity_150298 (was 00150298_SetIdentity_150298.cpp) =====
// 0x150298 SetIdentity_150298(unused, m): makes the 4x4 float matrix m the identity on its upper 3x4
// (1.0 on the diagonal at +0, +0x14, +0x28; 0 at +4, +8, +0x10, +0x18, +0x20, +0x24, +0x30, +0x34, +0x38) and sets
// bits
// 0x20003 in its flags word at +0xC
#include "ps2x_decomp.h"
namespace fn_00150298 {
PS2X_DECOMP(0x150298, SetIdentity_150298, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    const uint32_t one = 0x3F800000u; // 1.0f
    for (uint32_t at : {0x0u, 0x14u, 0x28u})
        g.st32(m + at, one);
    for (uint32_t at : {0x4u, 0x8u, 0x10u, 0x18u, 0x20u, 0x24u, 0x30u, 0x34u, 0x38u})
        g.st32(m + at, 0);
    const uint32_t flags = g.ld32(m + 0xC) | 0x20003u;
    g.st32(m + 0xC, flags);
    setReg(ctx, 2, 0x20003u);
    setReg(ctx, 3, flags);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    retVoid(ctx);
}
} // namespace fn_00150298

// ===== 0x1502F0 ClearFieldD8IfSet_1502F0 (was 001502f0_ClearFieldD8IfSet_1502F0.cpp) =====
// 0x1502F0 ClearFieldD8IfSet_1502F0(x, obj): ClearFieldD8IfMatch_14F208 (0x14F208)(obj, x) when obj is set,
// returning what that returns; else returns x
#include "ps2x_decomp.h"
namespace fn_001502f0 {
PS2X_DECOMP(0x1502F0, ClearFieldD8IfSet_1502F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4), obj = reg64(ctx, 5);
    setReg64(ctx, 2, x);
    setReg64(ctx, 4, obj);
    if (obj != 0)
    {
        setReg64(ctx, 5, x);
        call(rdram, ctx, runtime, 0x14F208u);
    }
    retVoid(ctx);
}
} // namespace fn_001502f0

// ===== 0x150318 ForEachChild180 (was 00150318_ForEachChild180.cpp) =====
// 0x150318 ForEachChild180(obj, x): for each e in the list obj->+0x10 (next at +0x180): 0x14F248(e, x);
// v0 is the last call's (as it came with no entries)
#include "ps2x_decomp.h"
namespace fn_00150318 {
PS2X_DECOMP(0x150318, ForEachChild180, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    for (uint32_t e = g.ld32(obj + 0x10); e != 0; e = g.ld32(e + 0x180))
        call(rdram, ctx, runtime, 0x14F248u, {e, x});
    retVoid(ctx);
}
} // namespace fn_00150318

// ===== 0x150368 FreeAll_150368 (was 00150368_FreeAll_150368.cpp) =====
// 0x150368 FreeAll_150368(pool): moves every node of the pool's used list (head +0x10, count +0x14; node links next
// +0x180, prev +0x184) to the front of its free list (head +8, counts +0xC and +0x1C), after shutting it down
// (func_14E2B8 (0x14E2B8)(node, 0) when its +0xD4 is set, then ReleaseFieldD8_14F1D0 (0x14F1D0)(node)). Returns the
// last free count.
#include "ps2x_decomp.h"
namespace fn_00150368 {
PS2X_DECOMP(0x150368, FreeAll_150368, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    while (const uint32_t node = g.ld32(pool + 0x10))
    {
        if (g.ld32(node + 0xD4) != 0)
            call(rdram, ctx, runtime, 0x14E2B8u, {node, 0});
        call(rdram, ctx, runtime, 0x14F1D0u, {node});
        // Unlink it from the used list.
        if (const uint32_t prev = g.ld32(node + 0x184); prev != 0)
            g.st32(prev + 0x180, g.ld32(node + 0x180));
        if (const uint32_t next = g.ld32(node + 0x180); next != 0)
            g.st32(next + 0x184, g.ld32(node + 0x184));
        if (g.ld32(pool + 0x10) == node)
            g.st32(pool + 0x10, g.ld32(node + 0x180));
        g.st32(pool + 0x14, g.ld32(pool + 0x14) - 1);
        // Push it on the free list.
        if (const uint32_t head = g.ld32(pool + 8); head != 0)
            g.st32(head + 0x184, node);
        const uint32_t head = g.ld32(pool + 8);
        g.st32(node + 0x184, 0);
        g.st32(node + 0x180, head);
        g.st32(pool + 8, node);
        const uint32_t freeCount = g.ld32(pool + 0xC) + 1, total = g.ld32(pool + 0x1C) + 1;
        g.st32(pool + 0xC, freeCount);
        g.st32(pool + 0x1C, total);
        setReg(ctx, 2, freeCount);
    }
    retVoid(ctx);
}
} // namespace fn_00150368

// ===== 0x150448 UpdateAll_150448 (was 00150448_UpdateAll_150448.cpp) =====
// 0x150448 UpdateAll_150448(pool, dt f12): goes through the pool's used list (head +0x10, count +0x14; node links
// next +0x180, prev +0x184): a running node (+0xD4 set) is updated with func_14D788 (0x14D788)(node, dt); a finished
// one is shut down (ReleaseFieldD8_14F1D0 (0x14F1D0)(node)) and moved to the front of the free list (head +8, counts
// +0xC and +0x1C). v0 is the last free count or what the last update returned.
#include "ps2x_decomp.h"
namespace fn_00150448 {
PS2X_DECOMP(0x150448, UpdateAll_150448, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x50);
    for (uint32_t node = g.ld32(pool + 0x10); node != 0;)
    {
        const uint32_t following = g.ld32(node + 0x180);
        if (g.ld32(node + 0xD4) != 0)
        {
            setReg(ctx, 4, node);
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x14D788u);
            node = following;
            continue;
        }
        call(rdram, ctx, runtime, 0x14F1D0u, {node});
        // Unlink it from the used list.
        if (const uint32_t prev = g.ld32(node + 0x184); prev != 0)
            g.st32(prev + 0x180, g.ld32(node + 0x180));
        if (const uint32_t next = g.ld32(node + 0x180); next != 0)
            g.st32(next + 0x184, g.ld32(node + 0x184));
        if (g.ld32(pool + 0x10) == node)
            g.st32(pool + 0x10, g.ld32(node + 0x180));
        g.st32(pool + 0x14, g.ld32(pool + 0x14) - 1);
        // Push it on the free list.
        if (const uint32_t head = g.ld32(pool + 8); head != 0)
            g.st32(head + 0x184, node);
        const uint32_t head = g.ld32(pool + 8);
        g.st32(node + 0x184, 0);
        g.st32(node + 0x180, head);
        g.st32(pool + 8, node);
        const uint32_t freeCount = g.ld32(pool + 0xC) + 1, total = g.ld32(pool + 0x1C) + 1;
        g.st32(pool + 0xC, freeCount);
        g.st32(pool + 0x1C, total);
        setReg(ctx, 2, freeCount);
        node = following;
    }
    retVoid(ctx);
}
} // namespace fn_00150448

// ===== 0x150540 StaticConstructors_150540 (was 00150540_StaticConstructors_150540.cpp) =====
// 0x150540 StaticConstructors_150540(): runs the static constructors of one source file: func_150018 (0x150018)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00150540 {
PS2X_DECOMP(0x150540, StaticConstructors_150540, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x150018u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00150540

// ===== 0x150560 StaticDestructors_150560 (was 00150560_StaticDestructors_150560.cpp) =====
// 0x150560 StaticDestructors_150560(): runs the static destructors of one source file: func_150018 (0x150018)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00150560 {
PS2X_DECOMP(0x150560, StaticDestructors_150560, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x150018u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00150560

// ===== 0x150580 Overlaps_150580 (was 00150580_Overlaps_150580.cpp) =====
// 0x150580 Overlaps_150580(obj, other): 0 unless other is set, of kind 1 (other->+0), obj->+0x44 is 0, other's
// virtual method at vtable +0x4 slot 0x50 (int16 delta at +0x50, method at +0x54) says yes, and other is not in obj's
// ignore list (+0x50, count +0xD0). Then other's shape goes to the stack (method slot 0x20 / +0x24, (other + delta,
// &shape)) and the result is ShapesOverlap (0x150790)(obj, &shape) != 0
#include "ps2x_decomp.h"
namespace fn_00150580 {
PS2X_DECOMP(0x150580, Overlaps_150580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), otherWhole = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), other = static_cast<uint32_t>(otherWhole);
    const Frame frame(ctx, 0x40);
    if (otherWhole == 0 || g.ld32(other) != 1 || g.ld32(obj + 0x44) != 0)
        return ret(ctx, 0);
    {
        const uint32_t vtable = g.ld32(other + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x50));
        const uint32_t method = g.ld32(vtable + 0x54);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        setReg(ctx, 4, other + delta);
        call(rdram, ctx, runtime, method);
    }
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(obj + 0xD0);
    setReg(ctx, 4, 0);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (sext(g.ld32(obj + 0x50 + 4 * i)) == otherWhole)
            return ret(ctx, 0);
    }
    const uint32_t vtable = g.ld32(other + 4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x20));
    const uint32_t method = g.ld32(vtable + 0x24);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 5, frame.at(0));
    setReg(ctx, 4, other + delta);
    call(rdram, ctx, runtime, method);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, frame.at(0));
    call(rdram, ctx, runtime, 0x150790u);
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_00150580

// ===== 0x150648 CanTouch_150648 (was 00150648_CanTouch_150648.cpp) =====
// 0x150648 CanTouch_150648(trigger, other): 1 when other (an actor; virtual calls through other->+4, each entry a
// this-offset halfword and a function) is active (+0x110/+0x114) and solid (+0x38/+0x3C), of a kind the trigger takes
// (other->+0: with trigger->+0x44 0: 1 or 4; 1: 2 or 4; else 1, 2 or 4), is not ruled out by the check +0x50/+0x54 (unless
// the trigger has flag +0x48 bit 0), is not in the trigger's ignore list (+0xD0 words at +0x50) and its shape (+0x20/+0x24 into a
// stack buffer) overlaps the trigger's (ShapesOverlap 0x150790). Else 0.
#include "ps2x_decomp.h"
namespace fn_00150648 {
PS2X_DECOMP(0x150648, CanTouch_150648, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t trigger = arg(ctx, 0), other = arg(ctx, 1);
    const uint64_t other64 = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t shape = frame.at(0);
    // other's virtual function at slot `entry`: this = other + the halfword at +entry, the function at +entry + 4
    const auto virtualCall = [&](uint32_t entry, bool withShape) {
        const uint32_t vtable = g.ld32(other + 4);
        const uint32_t self = other + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + entry))));
        const uint32_t fn = g.ld32(vtable + entry + 4);
        setReg(ctx, 3, vtable);
        if (withShape)
            call(rdram, ctx, runtime, fn, {self, shape});
        else
            call(rdram, ctx, runtime, fn, {self});
        return reg64(ctx, 2);
    };
    if (other64 == 0)
        return ret(ctx, 0u);
    if (virtualCall(0x110, false) == 0)
        return ret(ctx, 0u);
    if (virtualCall(0x38, false) == 0)
        return ret(ctx, 0u);
    const uint32_t mode = g.ld32(trigger + 0x44);
    const int32_t kind = static_cast<int32_t>(g.ld32(other));
    setReg(ctx, 3, static_cast<uint32_t>(kind));
    bool takes;
    if (mode == 0)
        takes = kind == 1 || kind == 4;
    else if (mode == 1)
        takes = kind == 2 || kind == 4;
    else
        takes = (kind > 0 && kind < 3) || kind == 4;
    if (!takes)
        return ret(ctx, 0u);
    // the check +0x50/+0x54 rules other out, unless the trigger has flag +0x48 bit 0
    if (virtualCall(0x50, false) != 0 && (g.ld32(trigger + 0x48) & 1u) == 0)
        return ret(ctx, 0u);
    const uint32_t count = g.ld32(trigger + 0xD0);
    setReg(ctx, 4, 0);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(trigger + 0x50 + i * 4))) == static_cast<int64_t>(other64))
            return ret(ctx, 0u);
    }
    virtualCall(0x20, true);
    call(rdram, ctx, runtime, 0x150790u, {trigger, shape});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_00150648

// ===== 0x150790 ShapesOverlap (was 00150790_ShapesOverlap.cpp) =====
// 0x150790 ShapesOverlap(a, b): whether sphere b (centre +0, radius +0xC) touches shape a by its kind
// a->+0x40: 2 = an upright band (height +0x1C around a.y; b's centre must be within it and within a.r + b.r of a,
// and then it counts only when b reaches out past the radius a->+0x18); 3 = a slab whose normal is a->+0x34 (the
// distance is measured across the axis normal x the up vector at 0x692308, both normalised with Vec3Normalize
// (0x24EA20)); others = two spheres; returns 1 / 0 (f0 = the last value the game worked out)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00150790 {
PS2X_DECOMP(0x150790, ShapesOverlap, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t kind = g.ld32(a + 0x40);
    if (kind == 2)
    {
        const float ay = g.ldf(a + 4), h = g.ldf(a + 0x1C), by = g.ldf(b + 4);
        ctx->f[0] = FPU_ADD_S(ay, h);
        if (setCC(ctx, FPU_C_LT_S(ctx->f[0], by)))
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = FPU_SUB_S(ay, h);
        if (setCC(ctx, FPU_C_LT_S(by, ctx->f[0])))
        {
            ret(ctx, 0);
            return;
        }
        const float dy = FPU_SUB_S(by, ay);
        const float dx = FPU_SUB_S(g.ldf(b + 0), g.ldf(a + 0));
        const float dz = FPU_SUB_S(g.ldf(b + 8), g.ldf(a + 8));
        g.stf(frame.at(4), dy);
        g.stf(frame.at(0), dx);
        g.stf(frame.at(8), dz);
        const float br = g.ldf(b + 0xC), ar = g.ldf(a + 0xC);
        const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
        ctx->f[0] = FPU_ADD_S(FPU_MUL_S(br, br), FPU_MUL_S(ar, ar));
        if (setCC(ctx, FPU_C_LT_S(ctx->f[0], d2)))
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = FPU_ADD_S(FPU_SQRT_S(d2), br);
        ret(ctx, setCC(ctx, FPU_C_LT_S(ctx->f[0], g.ldf(a + 0x18))) ? 0u : 1u);
        return;
    }
    if (kind == 3)
    {
        const uint32_t n = frame.at(0), up = frame.at(0x10), side = frame.at(0x20);
        g.stu64(n, g.ldu64(a + 0x34));
        g.st32(n + 8, g.ld32(a + 0x3C));
        call(rdram, ctx, runtime, 0x24EA20u, {n, n});
        g.stu64(up, g.ldu64(0x692308u));
        g.st32(up + 8, g.ld32(0x692310u));
        const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        const float nx = g.ldf(n + 0), ny = g.ldf(n + 4), nz = g.ldf(n + 8);
        g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(uy, nz), FPU_MUL_S(uz, ny)));
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, ny), FPU_MUL_S(uy, nx)));
        g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(uz, nx), FPU_MUL_S(ux, nz)));
        call(rdram, ctx, runtime, 0x24EA20u, {side, side});
        const float bx = g.ldf(b + 0), ax = g.ldf(a + 0), by = g.ldf(b + 4), ay = g.ldf(a + 4);
        const float bz = g.ldf(b + 8), az = g.ldf(a + 8);
        const float sx = g.ldf(side + 0), sy = g.ldf(side + 4), sz = g.ldf(side + 8);
        const float proj = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(sx, FPU_SUB_S(bx, ax)), FPU_MUL_S(sy, FPU_SUB_S(by, ay))),
                                     FPU_MUL_S(sz, FPU_SUB_S(bz, az)));
        const float px = FPU_MUL_S(sx, proj), pz = FPU_MUL_S(sz, proj), py = FPU_MUL_S(sy, proj);
        g.stf(side + 0, px);
        g.stf(side + 8, pz);
        g.stf(side + 4, py);
        const float qx = FPU_ADD_S(ax, px), qy = FPU_ADD_S(ay, py), qz = FPU_ADD_S(az, pz);
        g.stf(frame.at(0x40), qx);
        g.stf(frame.at(0x44), qy);
        g.stf(frame.at(0x48), qz);
        const float ex = FPU_SUB_S(qx, bx), ey = FPU_SUB_S(qy, by), ez = FPU_SUB_S(qz, bz);
        g.stf(frame.at(0x30), ex);
        g.stf(frame.at(0x34), ey);
        g.stf(frame.at(0x38), ez);
        const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ex, ex), FPU_MUL_S(ey, ey)), FPU_MUL_S(ez, ez));
        const float r = FPU_ADD_S(g.ldf(a + 0xC), g.ldf(b + 0xC));
        ctx->f[0] = FPU_MUL_S(r, r);
        ret(ctx, setCC(ctx, FPU_C_LT_S(ctx->f[0], d2)) ? 0u : 1u);
        return;
    }
    const float dx = FPU_SUB_S(g.ldf(b + 0), g.ldf(a + 0));
    const float dy = FPU_SUB_S(g.ldf(b + 4), g.ldf(a + 4));
    const float dz = FPU_SUB_S(g.ldf(b + 8), g.ldf(a + 8));
    g.stf(frame.at(0), dx);
    g.stf(frame.at(4), dy);
    g.stf(frame.at(8), dz);
    const float br = g.ldf(b + 0xC), ar = g.ldf(a + 0xC);
    const float rr = FPU_ADD_S(FPU_MUL_S(br, br), FPU_MUL_S(ar, ar));
    ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    ret(ctx, setCC(ctx, FPU_C_LT_S(rr, ctx->f[0])) ? 0u : 1u);
}
} // namespace fn_00150790

// ===== 0x150A60 Construct_150A60 (was 00150a60_Construct_150A60.cpp) =====
// 0x150A60 Construct_150A60(obj): vtable 0x692318 at +4, +0 = 1, resets its 48 entries of 0xD8 bytes at +8 (+0x10 =
// -1.0, the rest 0) and then clears them all (memset 0x3124F4, 0x2880 bytes) and +0x288C..+0x2898, releases what it
// holds (ReleaseAll_151548 0x151548), sets +0x2888 = 1.0 and registers for 0x6F8880, 0x6BF888 and 0x6BF8E8
// (Call1FECD8IfNot701A70 (0x1FF260)(obj, id, 0, 0x8000)). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00150a60 {
PS2X_DECOMP(0x150A60, Construct_150A60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    g.st32(obj + 4, 0x692318u);
    g.st32(obj + 0, 1);
    ctx->f[0] = -1.0f;
    for (uint32_t k = 0; k < 48; ++k)
    {
        const uint32_t e = obj + 8 + k * 0xD8;
        g.st32(e + 0xC, 0);
        g.stf(e + 0x10, -1.0f);
        for (uint32_t off : {0x14u, 0x18u, 0x1Cu, 0x20u, 0x24u, 0x28u, 0x2Cu, 0x30u, 0x40u, 0x44u, 0x48u, 0x4Cu, 0xD0u,
                             0xD4u})
            g.st32(e + off, 0);
    }
    setReg(ctx, 3, 0xFFFFFFFFu);
    setReg(ctx, 2, obj + 8 + 48 * 0xD8);
    g.st32(obj + 0x288C, 0);
    g.st32(obj + 0x2890, 0);
    g.st32(obj + 0x2894, 0);
    g.st32(obj + 0x2898, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x2880});
    call(rdram, ctx, runtime, 0x151548u, {obj});
    ctx->f[0] = 1.0f;
    g.stf(obj + 0x2888, 1.0f);
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF888u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF8E8u, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_00150a60

// ===== 0x150B78 DestroyObject692318_150B78 (was 00150b78_DestroyObject692318_150B78.cpp) =====
// 0x150B78 DestroyObject692318_150B78(self, flags): destructor. Sets the vtable 0x692318, lets go of the three
// message ids (ReleaseRef(self, 0x6F8880 / 0x6BF888 / 0x6BF8E8)), then empties the two node lists at self+0x288C
// and self+0x2894 ({head, count}; nodes {+4 next, +8 prev}) by unlinking and deleting their heads, clears
// +0x289C / +0x28A0, deletes whatever is still chained from the heads (nothing, once both lists are empty), runs the
// (empty) destructors of the 48 entries of 0xD8 bytes at self+8 and ends in the base destructor
// Dtor_6A35D0(self, flags).
#include "ps2x_decomp.h"
namespace fn_00150b78 {
namespace
{
// Unlinks the list's head node and deletes it, the way the inlined list code does it.
void removeHead_150B78(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list,
                uint32_t node)
{
    using namespace ps2x_decomp;
    const uint32_t prev = g.ld32(node + 8u);
    if (prev != 0)
        g.st32(prev + 4u, g.ld32(node + 4u));
    const uint32_t next = g.ld32(node + 4u);
    if (next != 0)
        g.st32(next + 8u, g.ld32(node + 8u));
    if (g.ld32(list) == node)
        g.st32(list, g.ld32(node + 4u));
    g.st32(list + 4u, g.ld32(list + 4u) - 1u);
    setReg(ctx, 4, node);
    call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
}

// Deletes every node chained by +4 from first.
void deleteChain_150B78(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t first)
{
    using namespace ps2x_decomp;
    for (uint32_t node = first; node != 0;)
    {
        const uint32_t next = g.ld32(node + 4u);
        setReg(ctx, 16, next);
        setReg(ctx, 4, node);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
        node = next;
        setReg(ctx, 4, node);
    }
}
} // namespace

PS2X_DECOMP(0x150B78, DestroyObject692318_150B78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{20, 0x10}, {18, 0x30}, {17, 0x40}, {16, 0x50}, {19, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 20, flagsReg);
    setReg64(ctx, 18, selfReg);
    g.st32(self + 4u, 0x692318u);

    const uint32_t ids[] = {0x6F8880u, 0x6BF888u, 0x6BF8E8u};
    for (uint32_t id : ids)
    {
        setReg64(ctx, 4, selfReg);
        setReg(ctx, 5, id);
        setReg(ctx, 17, self + 0x288Cu);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(self, id)
    }

    const uint32_t lists = self + 0x288Cu;
    for (uint32_t node = g.ld32(lists); node != 0; node = g.ld32(lists))
        removeHead_150B78(g, rdram, ctx, runtime, lists, node);
    setReg(ctx, 19, self + 8u);
    setReg(ctx, 16, lists + 8u);
    for (uint32_t node = g.ld32(lists + 8u); node != 0; node = g.ld32(lists + 8u))
        removeHead_150B78(g, rdram, ctx, runtime, lists + 8u, node);

    const uint32_t chain2 = g.ld32(lists + 8u);
    setReg(ctx, 16, chain2);
    g.st32(lists + 0x10u, 0u);
    g.st32(lists + 0x14u, 0u);
    deleteChain_150B78(g, rdram, ctx, runtime, chain2);
    const uint32_t chain1 = g.ld32(lists);
    setReg(ctx, 16, chain1);
    setReg(ctx, 4, chain1);
    deleteChain_150B78(g, rdram, ctx, runtime, chain1);

    // The 48 entries' destructors are empty: only the pointer walks down from the end.
    const uint64_t first = sext(self + 8u);
    uint64_t at = sext(self + 0x2888u);
    if (first != 0)
    {
        setReg64(ctx, 3, first);
        if (first != at)
        {
            do
                at = static_cast<uint64_t>(sext(static_cast<uint32_t>(at) - 0xD8u));
            while (first != at);
            at = static_cast<uint64_t>(sext(static_cast<uint32_t>(at) - 0xD8u));
        }
    }
    setReg64(ctx, 2, at);
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x1FF188u, {}); // Dtor_6A35D0(self, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_00150b78

// ===== 0x150D68 AddSlot_150D68 (was 00150d68_AddSlot_150D68.cpp) =====
// 0x150D68 AddSlot_150D68(table, desc): finds a free slot (FindFreeSlotD8 (0x1515A8)(table, desc); v0 = -1 when
// none), copies the 0x4C-byte desc to the slot table+8+0xD8*i (0x40 bytes in 32-byte steps, then 12), clears its
// 0x80 bytes at +0x50 (memset (0x3124F4)) and its word +0xD0, marks it used (table+0x54+0xD8*i = 1) and, when the
// desc's +0x30 is set, gives it a helper in table+0xDC+0xD8*i (New18_1EECF8 (0x1EF340)(1); 0 when that fails)
// set up with Call226760Field4 (0x1EF3A0)(helper, desc), SetFloat10_1EF3C0 (0x1EF3C0)(helper, 4.0) and
// SetFloat14_1EF3C8 (0x1EF3C8)(helper, 2.0); else that word is 0. v0 = i.
#include "ps2x_decomp.h"
namespace fn_00150d68 {
PS2X_DECOMP(0x150D68, AddSlot_150D68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), desc = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t index = call(rdram, ctx, runtime, 0x1515A8u);
    if (index == 0xFFFFFFFFu)
        return ret(ctx, index);
    // EE mult: the low 32 bits of the product (sign-extended) in lo, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t offset = mult(index, 0xD8);
    const uint32_t slot = table + offset + 8;
    const bool aligned = ((desc | slot) & 7) == 0;
    for (uint32_t k = 0; k < 0x40; k += 0x20)
    {
        const uint64_t w0 = g.ldu64(desc + k), w1 = g.ldu64(desc + k + 8);
        const uint64_t w2 = g.ldu64(desc + k + 0x10), w3 = g.ldu64(desc + k + 0x18);
        g.stu64(slot + k, w0);
        g.stu64(slot + k + 8, w1);
        g.stu64(slot + k + 0x10, w2);
        g.stu64(slot + k + 0x18, w3);
        if (aligned)
            setReg64(ctx, 9, w0); // t1: the aligned copy keeps the first dword of each step there
    }
    const uint64_t tail = g.ldu64(desc + 0x40);
    const uint32_t last = g.ld32(desc + 0x48);
    g.stu64(slot + 0x40, tail);
    g.st32(slot + 0x48, last);
    setReg64(ctx, 7, tail);
    setReg(ctx, 8, last);
    call(rdram, ctx, runtime, 0x3124F4u, {slot + 0x50, 0, 0x80});
    mult(index, 0xD8);
    g.st32(slot + 0xD0, 0);
    g.st32(table + 0x54 + offset, 1);
    const uint32_t helperAt = table + 0xDC + offset;
    if (g.ld32(desc + 0x30) == 0)
    {
        g.st32(helperAt, 0);
        return ret(ctx, index);
    }
    const uint32_t helper = call(rdram, ctx, runtime, 0x1EF340u, {1});
    g.st32(helperAt, helper);
    if (helper == 0)
        return ret(ctx, index);
    call(rdram, ctx, runtime, 0x1EF3A0u, {helper, desc});
    ctx->f[12] = 4.0f;
    call(rdram, ctx, runtime, 0x1EF3C0u, {g.ld32(helperAt)});
    ctx->f[12] = 2.0f;
    call(rdram, ctx, runtime, 0x1EF3C8u, {g.ld32(helperAt)});
    ret(ctx, index);
}
} // namespace fn_00150d68

// ===== 0x150F20 UpdateTouchObjects_150F20 (was 00150f20_UpdateTouchObjects_150F20.cpp) =====
// 0x150F20 UpdateTouchObjects(world, dt f12): for each of the 48 objects (0xD8 bytes from world+8): steps its timed
// motion (StepTimedMotion 0x151100) and its effect (+0xD4, Advance0C_1EF368; once that ends the effect is destroyed,
// DtorSlotOwner 3, and cleared). An active object (+0x4C) with a positive radius (+0x28) is then checked against
// every actor in the list at world+0x2894 (item at +0, next at +4): one it can touch (CanTouch_150648) gets the
// touch call of its vtable (+0xC8 this adjust, +0xCC) with the object, whose strength +0x24 is first set to +0x20
// (times dt when +0x2C is set; times world+0x2888 when +0x44 is 1); one it only overlaps (Overlaps_150580) gets
// the vtable's +0xE0 / +0xE4 call. Both, except a timed touch, add the actor to the object's list of up to 32 at
// +0x50 (count +0xD0). Leaves lo / hi from the last index mult, v0 = 0 and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00150f20 {
PS2X_DECOMP(0x150F20, UpdateTouchObjects, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t world = reg64(ctx, 4);
    const uint32_t w = static_cast<uint32_t>(world);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{17, 0x60}, {19, 0x40}, {16, 0x70}, {18, 0x50}, {20, 0x30}, {21, 0x20}, {22, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x80), ctx->f[20]);
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    // one of the actor's vtable calls: this adjusted by the half-word at +adjust, the function at +adjust + 4
    const auto actorCall = [&](uint32_t actor, uint32_t adjust, uint32_t obj) {
        const uint32_t vt = g.ld32(actor + 4u);
        const uint32_t self = actor + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + adjust))));
        callWith(g.ld32(vt + adjust + 4u), sext(self), sext(obj));
    };

    for (uint32_t i = 0; i < 48; ++i)
    {
        const uint32_t obj = w + 8u + i * 0xD8u;
        ctx->f[12] = dt;
        callWith(0x151100u, world, sext(obj)); // StepTimedMotion
        if (g.ld32(obj + 0xD4u) != 0)
        {
            setReg64(ctx, 4, sext(g.ld32(obj + 0xD4u)));
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x1EF368u, {}); // Advance0C_1EF368
            if (static_cast<uint32_t>(reg64(ctx, 2)) == 0) // the effect is over
            {
                if (g.ld32(obj + 0xD4u) != 0)
                    callWith(0x1EF2D8u, sext(g.ld32(obj + 0xD4u)), 3u); // DtorSlotOwner
                g.st32(obj + 0xD4u, 0u);
            }
        }
        if (g.ld32(obj + 0x4Cu) == 0)
            continue;
        ctx->f[0] = 0.0f;
        // PS2RECOMP-QUIRK: mul.s / c.lt.s with host float rules
        if (!lt_s(0.0f, g.ldf(obj + 0x28u)))
            continue;
        for (uint32_t node = g.ld32(w + 0x2894u); node != 0; node = g.ld32(node + 4u))
        {
            const uint32_t actor = g.ld32(node);
            if (callWith(0x150648u, sext(obj), sext(actor)) != 0) // CanTouch_150648
            {
                const bool timed = g.ld32(obj + 0x2Cu) != 0;
                float strength;
                if (timed)
                {
                    ctx->f[0] = g.ldf(obj + 0x20u);
                    strength = mul_s(ctx->f[0], dt);
                }
                else
                    strength = g.ldf(obj + 0x20u);
                g.stf(obj + 0x24u, strength);
                if (g.ld32(obj + 0x44u) == 1)
                {
                    ctx->f[0] = mul_s(strength, g.ldf(w + 0x2888u));
                    g.stf(obj + 0x24u, ctx->f[0]);
                }
                actorCall(actor, 0xC8u, obj);
                if (timed)
                    continue;
            }
            else
            {
                if (callWith(0x150580u, sext(obj), sext(actor)) == 0) // Overlaps_150580
                    continue;
                actorCall(actor, 0xE0u, obj);
            }
            const uint32_t count = g.ld32(obj + 0xD0u);
            if (count < 0x20u)
            {
                g.st32(obj + 0x50u + count * 4u, actor);
                g.st32(obj + 0xD0u, count + 1u);
            }
        }
    }
    ctx->lo = sext(47u * 0xD8u);
    ctx->hi = 0;

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ctx->f[20] = g.ldf(frame.at(0x80));
    ret(ctx, 0u);
}
} // namespace fn_00150f20

// ===== 0x151100 StepTimedMotion (was 00151100_StepTimedMotion.cpp) =====
// 0x151100 StepTimedMotion(unused, m, dt f12): only while m->+0x4C is set and the timer m->+0x28 is above
// 0, by mode m->+0x40: 1: value +0xC += rate +0x14 * dt; 2: unless the value is already at or past the limit +0x10
// (when the limit is above 0), value and total +0x18 both += rate * dt; 3: position +0/+4/+8 += velocity
// +0x34/+0x38/+0x3C * dt; then the value is held at the limit (when that is above 0); in every case the timer goes
// down by dt, and when it drops below 0, m->+0x4C is cleared unless m->+0xD4 is set; returns 1 for modes below 3, 3
// for
// the others, 2 when the timer was not running, or m->+0xD4 when it read it

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00151100 {
PS2X_DECOMP(0x151100, StepTimedMotion, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    const float dt = farg(ctx, 0);
    const uint32_t on = g.ld32(m + 0x4C);
    if (on == 0)
    {
        ret(ctx, on);
        return;
    }
    uint32_t v0 = 2;
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(m + 0x28))))
    {
        const int32_t mode = static_cast<int32_t>(g.ld32(m + 0x40));
        v0 = mode < 3 ? 1u : 3u;
        if (mode == 1)
        {
            g.stf(m + 0xC, FPU_ADD_S(g.ldf(m + 0xC), FPU_MUL_S(g.ldf(m + 0x14), dt)));
        }
        else if (mode == 2)
        {
            const float limit = g.ldf(m + 0x10);
            bool move = setCC(ctx, FPU_C_LE_S(limit, 0.0f));
            if (!move)
                move = setCC(ctx, FPU_C_LT_S(g.ldf(m + 0xC), limit));
            if (move)
            {
                const float step = FPU_MUL_S(g.ldf(m + 0x14), dt);
                const float total = FPU_ADD_S(g.ldf(m + 0x18), step);
                const float value = FPU_ADD_S(g.ldf(m + 0xC), step);
                g.stf(m + 0x18, total);
                g.stf(m + 0xC, value);
            }
        }
        else if (mode == 3)
        {
            const float vx = FPU_MUL_S(g.ldf(m + 0x34), dt);
            const float vy = FPU_MUL_S(g.ldf(m + 0x38), dt);
            const float vz = FPU_MUL_S(g.ldf(m + 0x3C), dt);
            const float x = FPU_ADD_S(g.ldf(m + 0), vx);
            const float y = FPU_ADD_S(g.ldf(m + 4), vy);
            const float z = FPU_ADD_S(g.ldf(m + 8), vz);
            g.stf(m + 0, x);
            g.stf(m + 4, y);
            g.stf(m + 8, z);
        }
        const float limit = g.ldf(m + 0x10);
        if (setCC(ctx, FPU_C_LT_S(0.0f, limit)))
        {
            if (setCC(ctx, FPU_C_LT_S(limit, g.ldf(m + 0xC))))
                g.stf(m + 0xC, limit);
        }
    }
    const float timer = FPU_SUB_S(g.ldf(m + 0x28), dt);
    const bool over = setCC(ctx, FPU_C_LT_S(timer, 0.0f));
    g.stf(m + 0x28, timer);
    if (over)
    {
        v0 = g.ld32(m + 0xD4);
        if (v0 == 0)
            g.st32(m + 0x4C, 0);
    }
    ctx->f[0] = timer;
    ret(ctx, v0);
}
} // namespace fn_00151100

// ===== 0x151268 FileStatics_151268 (was 00151268_FileStatics_151268.cpp) =====
// 0x151268 FileStatics_151268(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6BEFD0 = func_1FC9A8 (0x1FC9A8)(0x692338); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_00151268 {
PS2X_DECOMP(0x151268, FileStatics_151268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x692338u});
        g.st32(0x6BEFD0u, made);
    }
    retVoid(ctx);
}
} // namespace fn_00151268

// ===== 0x1512A8 CreatePool_1512A8 (was 001512a8_CreatePool_1512A8.cpp) =====
// 0x1512A8 CreatePool_1512A8(): once (the word 0x3384FC holds it): a 0x28A4-byte object (func_2023C0 (0x2023C0)(0x28A4,
// 2)) set up by func_150A60 (0x150A60); its free list at +0x288C {head, count, ?, ?, capacity +0x10, +0x14} gets 32
// 12-byte nodes {?, next +4, prev +8} pushed in front. Returns the count (or the existing object).
#include "ps2x_decomp.h"
namespace fn_001512a8 {
PS2X_DECOMP(0x1512A8, CreatePool_1512A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // The game keeps s0-s2 and ra in its 0x40-byte frame and reloads them at the end; done the same way here, so a
    // callee that writes into that frame has the same effect.
    const Frame frame(ctx, 0x40);
    const struct { int reg; uint32_t off; } kSaved[] = {{18, 0x10}, {16, 0x30}, {17, 0x20}};
    for (const auto &saved : kSaved)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved.reg], 16);
        g.st64(frame.at(saved.off), q[0]);
        g.st64(frame.at(saved.off + 8), q[1]);
    }
    g.st64(frame.at(0), reg64(ctx, 31));
    const auto restore = [&] {
        for (const auto &saved : kSaved)
        {
            const uint64_t q[2] = {g.ld64(frame.at(saved.off)), g.ld64(frame.at(saved.off + 8))};
            std::memcpy(&ctx->r[saved.reg], q, 16);
        }
    };
    if (const uint32_t existing = g.ld32(0x3384FCu); existing != 0)
    {
        restore();
        return ret(ctx, existing);
    }
    call(rdram, ctx, runtime, 0x2023C0u, {0x28A4, 2});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x150A60u);
    const uint32_t pool = reg(ctx, 2), list = pool + 0x288C;
    g.st32(0x3384FCu, pool);
    g.st32(list + 0x14, 32);
    g.st32(list + 0x10, 32);
    uint64_t made = 0;
    uint32_t count;
    do
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0xC, 2});
        const uint32_t node = reg(ctx, 2);
        g.st32(node + 4, 0);
        g.st32(node + 8, 0);
        if (const uint32_t head = g.ld32(list); head != 0)
            g.st32(head + 8, node);
        const uint32_t head = g.ld32(list);
        ++made;
        g.st32(node + 8, 0);
        g.st32(node + 4, head);
        g.st32(list, node);
        count = g.ld32(list + 4) + 1;
        g.st32(list + 4, count);
    } while (made < sext(g.ld32(list + 0x10)));
    restore();
    ret(ctx, count);
}
} // namespace fn_001512a8

// ===== 0x151360 TakeFreeNode2 (was 00151360_TakeFreeNode2.cpp) =====
// 0x151360 TakeFreeNode2(obj, value): takes the first node of obj's free list (+0x288C head, +0x2890 count; links:
// next +4, prev +8), puts it at the front of the used list (+0x2894 head, +0x2898 count), counts +0x28A0 down and
// stores value at the node's +0. Returns the new used count. An empty free list: value goes to address 0 and v0 is
// left as it was.
#include "ps2x_decomp.h"
namespace fn_00151360 {
PS2X_DECOMP(0x151360, TakeFreeNode2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t n = g.ld32(obj + 0x288C);
    if (n == 0)
    {
        g.st32(0, value);
        return retVoid(ctx);
    }
    const uint32_t prev = g.ld32(n + 8);
    if (prev != 0)
        g.st32(prev + 4, g.ld32(n + 4));
    const uint32_t next = g.ld32(n + 4);
    if (next != 0)
        g.st32(next + 8, g.ld32(n + 8));
    if (g.ld32(obj + 0x288C) == n)
        g.st32(obj + 0x288C, g.ld32(n + 4));
    g.st32(obj + 0x2890, g.ld32(obj + 0x2890) - 1);
    const uint32_t used = g.ld32(obj + 0x2894);
    if (used != 0)
        g.st32(used + 8, n);
    const uint32_t head = g.ld32(obj + 0x2894);
    g.st32(n + 8, 0);
    g.st32(n + 4, head);
    g.st32(obj + 0x2894, n);
    const uint32_t count = g.ld32(obj + 0x2898) + 1;
    g.st32(obj + 0x2898, count);
    g.st32(obj + 0x28A0, g.ld32(obj + 0x28A0) - 1);
    g.st32(n, value);
    ret(ctx, count);
}
} // namespace fn_00151360

// ===== 0x1513F8 ReleaseNode2894 (was 001513f8_ReleaseNode2894.cpp) =====
// 0x1513F8 ReleaseNode2894(obj, key): finds the node with +0 = key (whole register compared) in the in-use list at
// obj+0x2894 (nodes {key, next +4, prev +8}), unlinks it (count +0x2898 - 1) and pushes it on the free list at
// obj+0x288C (count +0x2890 + 1, returned); +0x28A0 + 1 too. Not found: returns the last key looked at (v0 left as it
// was for an empty list).
#include "ps2x_decomp.h"
namespace fn_001513f8 {
PS2X_DECOMP(0x1513F8, ReleaseNode2894, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t n = g.ld32(obj + 0x2894);
    if (n == 0)
        return retVoid(ctx);
    for (;;)
    {
        const uint32_t key = g.ld32(n);
        if (sext(key) == reg64(ctx, 5))
            break;
        n = g.ld32(n + 4);
        if (n == 0)
            return ret(ctx, key);
    }
    const uint32_t prev = g.ld32(n + 8);
    if (prev != 0)
        g.st32(prev + 4, g.ld32(n + 4));
    const uint32_t next = g.ld32(n + 4);
    if (next != 0)
        g.st32(next + 8, g.ld32(n + 8));
    if (g.ld32(obj + 0x2894) == n)
        g.st32(obj + 0x2894, g.ld32(n + 4));
    g.st32(obj + 0x2898, g.ld32(obj + 0x2898) - 1);
    const uint32_t head = g.ld32(obj + 0x288C);
    if (head != 0)
        g.st32(head + 8, n);
    const uint32_t head2 = g.ld32(obj + 0x288C);
    g.st32(n + 8, 0);
    g.st32(n + 4, head2);
    g.st32(obj + 0x288C, n);
    const uint32_t freeCount = g.ld32(obj + 0x2890) + 1, total = g.ld32(obj + 0x28A0) + 1;
    g.st32(obj + 0x2890, freeCount);
    g.st32(obj + 0x28A0, total);
    ret(ctx, freeCount);
}
} // namespace fn_001513f8

// ===== 0x1514A8 HandleMessage_1514A8 (was 001514a8_HandleMessage_1514A8.cpp) =====
// 0x1514A8 HandleMessage_1514A8(obj, msg): by the id msg->+0: the word 0x6F8880 -> func_150F20 (0x150F20)(obj, msg, id,
// msg->+4->+8 as a float); 0x6BF888 -> ReleaseAll_151548 (0x151548)(obj, msg, id); 0x6BF8E8 -> obj->+0x2888 = 1.0f when
// msg->+4 is 0, else 10000.0f
#include "ps2x_decomp.h"
namespace fn_001514a8 {
PS2X_DECOMP(0x1514A8, HandleMessage_1514A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t data = g.ld32(msg + 4);
        setReg(ctx, 2, data);
        ctx->f[12] = g.ldf(data + 8);
        call(rdram, ctx, runtime, 0x150F20u); // a0 a1 as they came
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x6C0000u);
    if (id == g.ld32(0x6BF888u))
    {
        call(rdram, ctx, runtime, 0x151548u);
        retVoid(ctx);
        return;
    }
    if (id != g.ld32(0x6BF8E8u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t value = g.ld32(msg + 4);
    setReg(ctx, 2, value);
    ctx->f[0] = asFloat(value == 0 ? 0x3F800000u : 0x461C4000u); // 1.0f or 10000.0f
    g.stf(obj + 0x2888, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_001514a8

// ===== 0x151548 ReleaseAll_151548 (was 00151548_ReleaseAll_151548.cpp) =====
// 0x151548 ReleaseAll_151548(obj): for each of the 48 entries of 0xD8 bytes from obj + 0x54: its +0 = 0, and its
// handle at +0x88 is released (func_1EF2D8 (0x1EF2D8)(handle, 3)) when set and cleared
#include "ps2x_decomp.h"
namespace fn_00151548 {
PS2X_DECOMP(0x151548, ReleaseAll_151548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < 48; ++i)
    {
        const uint32_t handle = obj + 0xDC + 0xD8 * i;
        g.st32(handle - 0x88, 0);
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x1EF2D8u, {g.ld32(handle), 3});
            g.st32(handle, 0);
        }
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_00151548
