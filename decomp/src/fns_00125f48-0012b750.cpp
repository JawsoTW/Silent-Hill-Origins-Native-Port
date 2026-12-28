// Hand-written game functions 0x125F48 to 0x12B750 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x125F48 Call19FF28x2_125F48
//   0x125FA0 Reset_125FA0
//   0x126010 UpdateFlag_126010
//   0x126098 Aim_126098
//   0x126100 CallCurEntry98Plus4Then19FF28_126100
//   0x126170 Call19FF28Then19FF28_126170
//   0x126248 ClearFields_126248
//   0x126278 PushEA8
//   0x1262A0 NotInListEA8
//   0x1262D8 CallWithPosition_1262D8
//   0x126330 FaceTowardFlat
//   0x126438 TrySet_126438
//   0x1264B0 Check_1264B0
//   0x126518 Start_126518
//   0x1265C8 Push_1265C8
//   0x126718 FacesDirection
//   0x126770 SideOfAxes
//   0x126838 GetTable338338
//   0x126850 SetVectorE70
//   0x126878 TakeResult_126878
//   0x1268F8 Burn_1268F8
//   0x1269C0 NextStep_1269C0
//   0x126A20 SetFieldF58_126A20
//   0x126A28 CallOnPart310IfSet_126A28
//   0x126A70 UpdateState_126A70
//   0x126B48 Release_126B48
//   0x126B98 CallOnPart310_126B98
//   0x126BD8 Call19FF28Then1A00B8_126BD8
//   0x126C50 DoNothing_126C50
//   0x126C58 Attach_126C58
//   0x126D00 Release_126D00
//   0x126D98 Check1A0A00IfBit6
//   0x126E10 SetNames_126E10
//   0x126E90 GetPairF70
//   0x126EA8 SetField1454
//   0x126EB8 SetFieldCDC_126EB8
//   0x126EF8 AddFloatBDCUpToBD8
//   0x126F20 CallGetPart40Vec40Ex_126F20
//   0x126F90 CallVirtual38_126F90
//   0x126FB8 Scaled1A0AB8
//   0x127010 GetF6CField4
//   0x127030 StartJump_127030
//   0x1270E0 Settle_1270E0
//   0x127150 StaticConstructors_127150
//   0x127170 StaticDestructors_127170
//   0x127190 FindTargetInRange_127190
//   0x1272E0 AimAtPart_1272E0
//   0x127638 Link_127638
//   0x127718 Construct_127718
//   0x127D80 Destruct_127D80
//   0x128148 LoadSavedState_128148
//   0x128428 SavePlayer_128428
//   0x1285A8 ReadPlayerSettings_1285A8
//   0x128FE8 SetHome_128FE8
//   0x1291D0 OnMessage_1291D0
//   0x1296B8 SetPose_1296B8
//   0x129880 SetPosition_129880
//   0x1299E8 GetFlatDirection_1299E8
//   0x129B70 UpdateTurnOnSpot_129B70
//   0x12A490 UpdatePlayer_12A490
//   0x12AEB8 TakeDamage_12AEB8
//   0x12B1C8 Update_12B1C8
//   0x12B3F0 FadeByDistance_12B3F0
//   0x12B580 StaticInit_12B580
//   0x12B610 CallMemset_12B610
//   0x12B630 New127718_12B630
//   0x12B678 Return2_12B678
//   0x12B680 IsBusy_12B680
//   0x12B6E0 GetField2BC4_12B6E0
//   0x12B6E8 GetField2BCC_12B6E8
//   0x12B6F0 GetVec2D00
//   0x12B718 IsStateAtLeast2_12B718
//   0x12B730 GetPair2D6C_12B730
//   0x12B748 Return1_12B748
//   0x12B750 Call1D8030Ex_12B750

// ===== 0x125F48 Call19FF28x2_125F48 (was 00125f48_Call19FF28x2_125F48.cpp) =====
// 0x125F48 Call19FF28x2_125F48(obj): 0x19FF28(obj + 0x320, obj + 0xDC4, 1), then 0x19FF28(obj + 0x320, obj + 0xDCC,
// 0), then obj->+0xC94 = 0, then obj->+0xBC8 = 0; returns what the last call returns
#include "ps2x_decomp.h"
namespace fn_00125f48 {
PS2X_DECOMP(0x125F48, Call19FF28x2_125F48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDC4, 1});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDCC, 0});
    g.st32(obj + 0xC94, 0);
    g.st32(obj + 0xBC8, 0);
    retVoid(ctx);
}
} // namespace fn_00125f48

// ===== 0x125FA0 Reset_125FA0 (was 00125fa0_Reset_125FA0.cpp) =====
// 0x125FA0 Reset_125FA0(obj, f): obj->+0xE30, +0xE34, +0xE38 = 0, then func_1A00B8 (0x1A00B8)(obj + 0x320,
// obj + 0xD24) with f12 = the float at +0xE30, then method 0x290 of obj's vtable at +0x34 with (0, f), then
// func_2264B8 (0x2264B8)(obj->+0x40)
#include "ps2x_decomp.h"
namespace fn_00125fa0 {
PS2X_DECOMP(0x125FA0, Reset_125FA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float f = ctx->f[12];
    g.st32(obj + 0xE34, 0);
    g.st32(obj + 0xE38, 0);
    g.st32(obj + 0xE30, 0);
    ctx->f[12] = g.ldf(obj + 0xE30);
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD24});
    ctx->f[12] = f;
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x290));
    const uint32_t method = g.ld32(vtable + 0x294);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, 0});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
} // namespace fn_00125fa0

// ===== 0x126010 UpdateFlag_126010 (was 00126010_UpdateFlag_126010.cpp) =====
// 0x126010 UpdateFlag_126010(obj, ?, p): obj->+0xCD4 = 0 unless obj->+0xDF0 and p are set and obj->+0xC94
// is 0; then it is 1, and when q = p->+0x1C is set with *q == 2, it goes back to 0 when method 0xF8 of the object q -
// 0x44 (vtable at +0x34) returns nonzero
#include "ps2x_decomp.h"
namespace fn_00126010 {
PS2X_DECOMP(0x126010, UpdateFlag_126010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t p = reg64(ctx, 6);
    setReg(ctx, 2, g.ld32(obj + 0xDF0));
    if (g.ld32(obj + 0xDF0) == 0 || p == 0)
    {
        g.st32(obj + 0xCD4, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0xC94));
    if (g.ld32(obj + 0xC94) != 0)
    {
        g.st32(obj + 0xCD4, 0);
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0xCD4, 1);
    const uint32_t q = g.ld32(static_cast<uint32_t>(p) + 0x1C);
    setReg(ctx, 2, 2);
    if (q == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, g.ld32(q));
    if (g.ld32(q) != 2)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t other = q - 0x44;
    const uint32_t vtable = g.ld32(other + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xF8));
    const uint32_t method = g.ld32(vtable + 0xFC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {other + delta, other});
    if (reg(ctx, 2) != 0)
        g.st32(obj + 0xCD4, 0);
    retVoid(ctx);
}
} // namespace fn_00126010

// ===== 0x126098 Aim_126098 (was 00126098_Aim_126098.cpp) =====
// 0x126098 Aim_126098(obj, x): when obj->+0xEAC is set: the vector func_24B670 (0x24B670)(&v, func_101A60
// (0x101A60)(obj, obj->+0x210), obj->+0x40 + 0x10) goes to func_166828 (0x166828)(obj->+0xEAC, &v) with x, and
// obj->+0xEB0 = 1
#include "ps2x_decomp.h"
namespace fn_00126098 {
PS2X_DECOMP(0x126098, Aim_126098, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0);
    if (g.ld32(obj + 0xEAC) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x70);
    const uint32_t r = call(rdram, ctx, runtime, 0x101A60u, {obj, g.ld32(obj + 0x210)});
    call(rdram, ctx, runtime, 0x24B670u, {frame.at(0), r, g.ld32(obj + 0x40) + 0x10});
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x166828u, {g.ld32(obj + 0xEAC), frame.at(0)});
    g.st32(obj + 0xEB0, 1);
    ret(ctx, 1);
}
} // namespace fn_00126098

// ===== 0x126100 CallCurEntry98Plus4Then19FF28_126100 (was 00126100_CallCurEntry98Plus4Then19FF28_126100.cpp) =====
// 0x126100 CallCurEntry98Plus4Then19FF28_126100(obj): res1 = CurEntry98Plus4 (0x1A0860)(obj + 0x320), then res2 =
// strncasecmp (0x317358)(res1, 0x68BE58, 7), then obj->+0xC7C = res2 == 0 ? 1 : 0, then 0x19FF28(obj + 0x320, obj +
// 0xDC4, 0), then 0x19FF28(obj + 0x320, obj + 0xDCC, 0); returns what the last call returns
#include "ps2x_decomp.h"
namespace fn_00126100 {
PS2X_DECOMP(0x126100, CallCurEntry98Plus4Then19FF28_126100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t res1 = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    const uint32_t res2 = call(rdram, ctx, runtime, 0x317358u, {res1, 0x68BE58u, 7});
    g.st32(obj + 0xC7C, res2 == 0 ? 1u : 0u);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDC4, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDCC, 0});
    retVoid(ctx);
}
} // namespace fn_00126100

// ===== 0x126170 Call19FF28Then19FF28_126170 (was 00126170_Call19FF28Then19FF28_126170.cpp) =====
// 0x126170 Call19FF28Then19FF28_126170(obj): 0x19FF28(obj + 0x320, obj + 0xD2C, 0), then 0x19FF28(obj + 0x320, obj +
// 0xD34, 0), then 0x19FF28(obj + 0x320, obj + 0xD3C, 0), then 0x19FF28(obj + 0x320, obj + 0xD44, 0), then f12 =
// obj->+0xB30 (float), then 0x1A00B8(obj + 0x320, obj + 0xD4C), then f12 = 0.0f, then 0x1A00B8(obj + 0x320, obj +
// 0xD54), then f12 = 0.0f, then 0x1A00B8(obj + 0x320, obj + 0xD5C), then 0x19FF28(obj + 0x320, obj + 0xD7C, 0), then
// 0x19FF28(obj + 0x320, obj + 0xD84, 0), then 0x19FF28(obj + 0x320, obj + 0xDB4, obj->+0xDEC); returns what the last
// call returns
#include "ps2x_decomp.h"
namespace fn_00126170 {
PS2X_DECOMP(0x126170, Call19FF28Then19FF28_126170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD2C, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD34, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD3C, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD44, 0});
    const float t1 = g.ldf(obj + 0xB30);
    ctx->f[12] = t1;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD4C});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD54});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD5C});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD7C, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD84, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDB4, g.ld32(obj + 0xDEC)});
    retVoid(ctx);
}
} // namespace fn_00126170

// ===== 0x126248 ClearFields_126248 (was 00126248_ClearFields_126248.cpp) =====
// 0x126248 ClearFields_126248(obj): obj->+0xEA8 = 0, then memset (0x3124F4)(obj + 0xE88, 0, 32); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00126248 {
PS2X_DECOMP(0x126248, ClearFields_126248, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xEA8, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xE88, 0, 32u});
    retVoid(ctx);
}
} // namespace fn_00126248

// ===== 0x126278 PushEA8 (was 00126278_PushEA8.cpp) =====
// 0x126278 PushEA8(obj, value): appends value to the 8-word list at obj+0xE88 (count at +0xEA8) unless it is full.
// Returns the slot address, or count * 4 when full.
#include "ps2x_decomp.h"
namespace fn_00126278 {
PS2X_DECOMP(0x126278, PushEA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0xEA8);
    if (n >= 8u)
        return ret(ctx, n << 2);
    g.st32(obj + 0xEA8, n + 1);
    g.st32(obj + (n << 2) + 0xE88, arg(ctx, 1));
    ret(ctx, obj + (n << 2));
}
} // namespace fn_00126278

// ===== 0x1262A0 NotInListEA8 (was 001262a0_NotInListEA8.cpp) =====
// 0x1262A0 NotInListEA8(obj, value): 0 if value (whole register compared) is one of the obj+0xEA8 words at obj+0xE88,
// else 1.
#include "ps2x_decomp.h"
namespace fn_001262a0 {
PS2X_DECOMP(0x1262A0, NotInListEA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0xEA8);
    if (n == 0)
        return ret(ctx, 1);
    for (uint64_t i = 0;;)
    {
        const uint32_t w = g.ld32(obj + 0xE88 + static_cast<uint32_t>(i) * 4);
        ++i;
        if (sext(w) == reg64(ctx, 5))
            return ret(ctx, 0);
        if (!(i < sext(n))) // the count compared unsigned as a 64-bit register
            return ret(ctx, 1);
    }
}
} // namespace fn_001262a0

// ===== 0x1262D8 CallWithPosition_1262D8 (was 001262d8_CallWithPosition_1262D8.cpp) =====
// 0x1262D8 CallWithPosition_1262D8(obj, x): calls the method at obj->+0x48 +0xE4 on obj + 0x44 (adjusted by the
// half-word at +0xE0) with the position from GetPart40_13C330 (0x13C330)(x ? x - 0x44 : 0)
#include "ps2x_decomp.h"
namespace fn_001262d8 {
PS2X_DECOMP(0x1262D8, CallWithPosition_1262D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t table = g.ld32(obj + 0x48) + 0xE0;
    const uint32_t self = obj + 0x44 + static_cast<int16_t>(g.ld16(table));
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {x != 0 ? x - 0x44 : 0u});
    const uint32_t method = g.ld32(table + 4);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {self, pos});
    retVoid(ctx);
}
} // namespace fn_001262d8

// ===== 0x126330 FaceTowardFlat (was 00126330_FaceTowardFlat.cpp) =====
// 0x126330 FaceTowardFlat(obj, target): obj->+0xC80 = 1; with a target (all 64 bits): d = target -
// GetPart40 (0x13C330)(obj) (called for each of x, y, z) on its stack, d.y = 0, d scaled by 1 / sqrt(Dot3
// (0x1190B0)(d,
// d)) when that is above 0, then SetVectorE70 (0x126850)(obj, &d) and returns what that returns; else returns 1

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00126330 {
PS2X_DECOMP(0x126330, FaceTowardFlat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), target = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    g.st32(obj + 0xC80, 1);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t d = frame.at(0);
    for (uint32_t k = 0; k < 12; k += 4)
    {
        setReg64(ctx, 4, objWhole);
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u);
        g.stf(d + k, FPU_SUB_S(g.ldf(target + k), g.ldf(part + k)));
    }
    g.st32(d + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {d, d});
    const float len = FPU_SQRT_S(ctx->f[0]);
    float scale = len;
    if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
        scale = FPU_DIV_S(1.0f, len);
    const float x = FPU_MUL_S(g.ldf(d + 0), scale);
    const float y = FPU_MUL_S(g.ldf(d + 4), scale);
    const float z = FPU_MUL_S(g.ldf(d + 8), scale);
    g.stf(d + 0, x);
    g.stf(d + 4, y);
    g.stf(d + 8, z);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x126850u, {obj, d});
    retVoid(ctx);
}
} // namespace fn_00126330

// ===== 0x126438 TrySet_126438 (was 00126438_TrySet_126438.cpp) =====
// 0x126438 TrySet_126438(obj, x): when func_317258 (0x317258)(func_1A0860 (0x1A0860)(obj + 0x320), x) is
// nonzero: method 0xB0 of obj's vtable at +0x34 with (x), obj->+0xC94 = 1, func_141000 (0x141000)(obj->+0xF6C, 0);
// otherwise returns 0
#include "ps2x_decomp.h"
namespace fn_00126438 {
PS2X_DECOMP(0x126438, TrySet_126438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t h = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    if (call(rdram, ctx, runtime, 0x317258u, {h, x}) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, x});
    g.st32(obj + 0xC94, 1);
    call(rdram, ctx, runtime, 0x141000u, {g.ld32(obj + 0xF6C), 0});
    retVoid(ctx);
}
} // namespace fn_00126438

// ===== 0x1264B0 Check_1264B0 (was 001264b0_Check_1264B0.cpp) =====
// 0x1264B0 Check_1264B0(obj): obj->+0xC94 = 0; asks obj's virtual method at vtable (+0x34) +0xB0 about
// 0x68BE60, and when that says no, about 0x68BE50
#include "ps2x_decomp.h"
namespace fn_001264b0 {
PS2X_DECOMP(0x1264B0, Check_1264B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC94, 0);
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
        const uint32_t method = g.ld32(vtable + 0xB4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0x68BE60u});
    }
    if (reg(ctx, 2) == 0)
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
        const uint32_t method = g.ld32(vtable + 0xB4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0x68BE50u});
    }
    retVoid(ctx);
}
} // namespace fn_001264b0

// ===== 0x126518 Start_126518 (was 00126518_Start_126518.cpp) =====
// 0x126518 Start_126518(obj, other, a, pos, t, f): func_13C308 (0x13C308)(other - 0x44 (0 for none), a
// stack buffer), obj->+0xE10 = t, the 12 bytes at pos go to obj + 0xE00, then method 0xD0 of obj's vtable at +0x34
// with (other - 0x44, the buffer, a, 0) and f
#include "ps2x_decomp.h"
namespace fn_00126518 {
PS2X_DECOMP(0x126518, Start_126518, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1), a = arg(ctx, 2), pos = arg(ctx, 3), t = arg(ctx, 4);
    const float f = ctx->f[12];
    const Frame frame(ctx, 0x80);
    const uint32_t base = other != 0 ? other - 0x44 : 0u;
    call(rdram, ctx, runtime, 0x13C308u, {base, frame.at(0), a, pos, t});
    g.st32(obj + 0xE10, t);
    g.stu64(obj + 0xE00, g.ldu64(pos));
    g.st32(obj + 0xE08, g.ld32(pos + 8));
    ctx->f[12] = f;
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xD0));
    const uint32_t method = g.ld32(vtable + 0xD4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, base, frame.at(0), a, 0});
    retVoid(ctx);
}
} // namespace fn_00126518

// ===== 0x1265C8 Push_1265C8 (was 001265c8_Push_1265C8.cpp) =====
// 0x1265C8 Push_1265C8(obj, hit, a2, f12): only for an amount f12 of at least 0.001: the hit's point (+0x7C) and
// direction (+0x24) are taken (the direction also to +0xE00); when the body obj + 0x44 says no to its method +0x50,
// the
// method obj+0x34/+0xD0 (obj, 0, &point, a2, 0, f12) runs, else the body's +0xE0 (&point); then the body's +0x100
// (&point,
// &direction, its +0x50 again) and its result is returned (the hit when the amount is too small).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001265c8 {
PS2X_DECOMP(0x1265C8, Push_1265C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), hit = arg(ctx, 1), a2 = arg(ctx, 2);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0x80);
    const uint32_t point = frame.at(0), dir = frame.at(0x10);
    ctx->f[0] = asFloat(0x3A83126Fu); // 0.001
    if (setCC(ctx, FPU_C_OLT_S(amount, ctx->f[0])))
    {
        ret(ctx, hit);
        return;
    }
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(point + i, g.ld32(hit + 0x7C + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(dir + i, g.ld32(hit + 0x24 + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0xE00 + i, g.ld32(dir + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(hit + 0x28)) << 32 | g.ld32(hit + 0x24)); // left by the 64-bit copy
    const uint32_t body = obj + 0x44;
    const uint32_t vtableAsk = g.ld32(body + 0x4);
    const int32_t deltaAsk = static_cast<int16_t>(g.ld16(vtableAsk + 0x50));
    const uint32_t methodAsk = g.ld32(vtableAsk + 0x54);
    setReg(ctx, 3, vtableAsk);
    setReg(ctx, 2, methodAsk);
    call(rdram, ctx, runtime, methodAsk, {body + deltaAsk, body});
    if (reg(ctx, 2) == 0)
    {
        ctx->f[12] = amount;
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xD0));
        const uint32_t method = g.ld32(vtable + 0xD4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0, point, a2, 0});
    }
    else
    {
        const uint32_t vtable = g.ld32(body + 0x4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xE0));
        const uint32_t method = g.ld32(vtable + 0xE4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {body + delta, point});
    }
    const uint32_t vt = g.ld32(body + 4);
    const uint32_t target = body + static_cast<int16_t>(g.ld16(vt + 0x100));
    const uint32_t vtableLen = g.ld32(body + 0x4);
    const int32_t deltaLen = static_cast<int16_t>(g.ld16(vtableLen + 0x50));
    const uint32_t methodLen = g.ld32(vtableLen + 0x54);
    setReg(ctx, 3, vtableLen);
    setReg(ctx, 2, methodLen);
    call(rdram, ctx, runtime, methodLen, {body + deltaLen});
    const uint32_t len = reg(ctx, 2);
    const uint32_t push = g.ld32(vt + 0x104);
    setReg(ctx, 3, push);
    (static_cast<void>(call(rdram, ctx, runtime, push, {target, point, dir, len})), retVoid(ctx));
}
} // namespace fn_001265c8

// ===== 0x126718 FacesDirection (was 00126718_FacesDirection.cpp) =====
// 0x126718 FacesDirection(obj, v): 1 if the dot product of the 3 floats at v and those at +0x30 of obj->+0x40 is 0 or
// more, else 0 (f0 = the dot product).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00126718 {
PS2X_DECOMP(0x126718, FacesDirection, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = g.ld32(arg(ctx, 0) + 0x40), v = arg(ctx, 1);
    ctx->f[0] = g.ldf(v);
    ctx->f[3] = g.ldf(m + 0x30);
    ctx->f[4] = g.ldf(m + 0x34);
    ctx->f[2] = g.ldf(v + 4);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[3]);
    ctx->f[1] = g.ldf(v + 8);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[4]);
    ctx->f[3] = g.ldf(m + 0x38);
    ctx->f[4] = 0.0f;
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[3]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    ret(ctx, setCC(ctx, FPU_C_LE_S(ctx->f[4], ctx->f[0])) ? 1 : 0);
}
} // namespace fn_00126718

// ===== 0x126770 SideOfAxes (was 00126770_SideOfAxes.cpp) =====
// 0x126770 SideOfAxes(obj, v): with m = obj->+0x40 and v a vector of 3 floats: a = 2 * (v . m row at
// +0x10) and b = 0.5 * (v . m row at +0x30); returns, when |a| < |b|: 1 if 0 <= b else 0; otherwise 2 if 0 <= a
// else 3 (f0 = 0.0)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00126770 {
PS2X_DECOMP(0x126770, SideOfAxes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    const uint32_t m = g.ld32(obj + 0x40);
    const float x = g.ldf(v + 0), y = g.ldf(v + 4), z = g.ldf(v + 8);
    const float dotA = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, g.ldf(m + 0x10)), FPU_MUL_S(y, g.ldf(m + 0x14))),
                                 FPU_MUL_S(z, g.ldf(m + 0x18)));
    const float dotB = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, g.ldf(m + 0x30)), FPU_MUL_S(y, g.ldf(m + 0x34))),
                                 FPU_MUL_S(z, g.ldf(m + 0x38)));
    const float a = FPU_ADD_S(dotA, dotA);
    const float b = FPU_MUL_S(dotB, 0.5f);
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(a), FPU_ABS_S(b))))
    {
        ret(ctx, setCC(ctx, FPU_C_LE_S(0.0f, b)) ? 1u : 0u);
        return;
    }
    ret(ctx, setCC(ctx, FPU_C_LE_S(0.0f, a)) ? 2u : 3u);
}
} // namespace fn_00126770

// ===== 0x126838 GetTable338338 (was 00126838_GetTable338338.cpp) =====
// 0x126838 GetTable338338(value): the index-th word of the table at 0x338338 (index = the third argument).
#include "ps2x_decomp.h"
namespace fn_00126838 {
PS2X_DECOMP(0x126838, GetTable338338, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 2);
    ret(ctx, g.ld32(0x338338u + (value << 2)));
}
} // namespace fn_00126838

// ===== 0x126850 SetVectorE70 (was 00126850_SetVectorE70.cpp) =====
// 0x126850 SetVectorE70(obj, p): copies 12 bytes (any alignment) from p to obj+0xE70, obj+0xE60 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_00126850 {
PS2X_DECOMP(0x126850, SetVectorE70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint32_t t2 = g.ld32(p + 8);
    g.stu64(obj + 0xE70, t1);
    g.st32(obj + 0xE78, t2);
    g.st32(obj + 0xE60, 1);
    ret(ctx, 1);
}
} // namespace fn_00126850

// ===== 0x126878 TakeResult_126878 (was 00126878_TakeResult_126878.cpp) =====
// 0x126878 TakeResult_126878(obj, out): when obj->+0xE60 is set: it is cleared, and when method 0xB0 of
// the member at obj + 0x44 (vtable at +0x48) with (the member) returns 0, the 12 bytes at +0xE70 go to out and it
// returns 1; otherwise returns 0
#include "ps2x_decomp.h"
namespace fn_00126878 {
PS2X_DECOMP(0x126878, TakeResult_126878, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    if (g.ld32(obj + 0xE60) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0xE60, 0);
    const uint32_t m = obj + 0x44;
    const uint32_t vtable = g.ld32(m + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {m + delta, m});
    if (reg(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    g.stu64(out, g.ldu64(obj + 0xE70));
    g.st32(out + 8, g.ld32(obj + 0xE78));
    ret(ctx, 1);
}
} // namespace fn_00126878

// ===== 0x1268F8 Burn_1268F8 (was 001268f8_Burn_1268F8.cpp) =====
// 0x1268F8 Burn_1268F8(obj, f12): unless +0xF64 is set, while the float +0xBDC is above 0 it loses f12 times
// +0xF60 (that step goes to +0xBE0); when it reaches 0 or less it is set to 0 and, with the halfword +0xBF6 above 0,
// the
// message +0xBF0 (obj) is sent (func_1FF460 (0x1FF460)); otherwise, with +0xC98 set, func_140FF8 (0x140FF8)(+0xF6C,
// f12 =
// 0.1) when +0xF6C is set. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001268f8 {
PS2X_DECOMP(0x1268F8, Burn_1268F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t msg = frame.at(0);
    const uint32_t off = g.ld32(obj + 0xF64);
    if (off != 0)
    {
        ret(ctx, off);
        return;
    }
    ctx->f[1] = g.ldf(obj + 0xBDC);
    ctx->f[2] = 0.0f;
    if (!setCC(ctx, FPU_C_OLT_S(ctx->f[2], ctx->f[1])))
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = FPU_MUL_S(ctx->f[12], g.ldf(obj + 0xF60));
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
    g.stf(obj + 0xBE0, ctx->f[0]);
    const bool out = setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[2]));
    g.stf(obj + 0xBDC, ctx->f[1]);
    if (!out)
    {
        const uint32_t lit = g.ld32(obj + 0xC98);
        if (lit == 0 || g.ld32(obj + 0xF6C) == 0)
        {
            ret(ctx, lit);
            return;
        }
        ctx->f[12] = asFloat(0x3DCCCCCDu); // 0.1
        (static_cast<void>(call(rdram, ctx, runtime, 0x140FF8u, {g.ld32(obj + 0xF6C)})), retVoid(ctx));
        return;
    }
    const int32_t count = static_cast<int16_t>(g.ld16(obj + 0xBF6));
    g.stf(obj + 0xBDC, ctx->f[2]);
    if (count <= 0)
    {
        ret(ctx, static_cast<uint32_t>(count));
        return;
    }
    const uint32_t to = g.ld32(obj + 0xBF0);
    g.st32(msg + 4, obj);
    g.st32(msg, to);
    if (to == g.ld32(0x701A70u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    if (g.ld32(to) == 0)
    {
        ret(ctx, 0);
        return;
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {msg, to})), retVoid(ctx));
}
} // namespace fn_001268f8

// ===== 0x1269C0 NextStep_1269C0 (was 001269c0_NextStep_1269C0.cpp) =====
// 0x1269C0 NextStep_1269C0(obj): the step +0xF54 picks the next one (a switch through the jump table at
// 0x68C4C0): steps 0-3 set +0xF58 = step + 1 and return it; step 4 and anything else leave it
#include "ps2x_decomp.h"
namespace fn_001269c0 {
PS2X_DECOMP(0x1269C0, NextStep_1269C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t step = g.ld32(obj + 0xF54);
    switch (step)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        g.st32(obj + 0xF58, step + 1);
        ret(ctx, step + 1);
        return;
    case 4:
        ret(ctx, 0x68C4C0u); // v0 still holds the table address
        return;
    default:
        ret(ctx, 0x690000u); // the table's upper half, loaded in the branch delay slot
        return;
    }
}
} // namespace fn_001269c0

// ===== 0x126A20 SetFieldF58_126A20 (was 00126a20_SetFieldF58_126A20.cpp) =====
// 0x126A20 SetFieldF58_126A20(obj, value): the word at +0xF58 of the object = value.
#include "ps2x_decomp.h"
namespace fn_00126a20 {
PS2X_DECOMP(0x126A20, SetFieldF58_126A20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0xF58, value);
    retVoid(ctx);
}
} // namespace fn_00126a20

// ===== 0x126A28 CallOnPart310IfSet_126A28 (was 00126a28_CallOnPart310IfSet_126A28.cpp) =====
// 0x126A28 CallOnPart310IfSet_126A28(obj, on): when on is set: part = GetPart40_13C330 (0x13C330)(obj, on), then
// CallOnMain3_10F1F0 (0x10F1F0)(obj + 0x310, obj->+0xEC0, part); returns what that returns (v0 is left as it was when
// on is 0)
#include "ps2x_decomp.h"
namespace fn_00126a28 {
PS2X_DECOMP(0x126A28, CallOnPart310IfSet_126A28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        call(rdram, ctx, runtime, 0x13C330u);
        const uint64_t part = reg64(ctx, 2);
        setReg(ctx, 5, g.ld32(obj + 0xEC0));
        setReg(ctx, 4, obj + 0x310);
        setReg64(ctx, 6, part);
        call(rdram, ctx, runtime, 0x10F1F0u);
    }
    retVoid(ctx);
}
} // namespace fn_00126a28

// ===== 0x126A70 UpdateState_126A70 (was 00126a70_UpdateState_126A70.cpp) =====
// 0x126A70 UpdateState_126A70(obj): when the item +0xC00 is set: func_2AD0B8 (0x2AD0B8)(m->+0x24, m, 1) for
// m = item->+0x54 when m->+0x24 is set, then for the model item->+0x54->+0x10->+4 (when set) func_2AE0E0 (0x2AE0E0)
// with 200.0f if method 0x90 of the vtable at +0x48 (the part at obj + 0x44) says so; then the game's switch on the
// state +0xF54 (a jump table at 0x68C4E0): states 0 .. 3 set +0xF58 = state + 1, others leave it
#include "ps2x_decomp.h"
namespace fn_00126a70 {
PS2X_DECOMP(0x126A70, UpdateState_126A70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t item = g.ld32(obj + 0xC00);
    if (item != 0)
    {
        const uint32_t m = g.ld32(item + 0x54);
        if (g.ld32(m + 0x24) != 0)
            call(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(m + 0x24), m, 1});
        const uint32_t model = g.ld32(g.ld32(g.ld32(g.ld32(obj + 0xC00) + 0x54) + 0x10) + 4);
        if (model != 0)
        {
            setReg(ctx, 5, obj + 0x44); // a1: the part, left there by the game
            const uint32_t vtable = g.ld32(obj + 0x48);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x90));
            const uint32_t method = g.ld32(vtable + 0x94);
            setReg(ctx, 3, vtable);
            setReg(ctx, 2, method);
            call(rdram, ctx, runtime, method, {(obj + 0x44) + delta});
            if (reg(ctx, 2) != 0)
            {
                ctx->f[12] = 200.0f;
                call(rdram, ctx, runtime, 0x2AE0E0u, {model});
            }
        }
    }
    const uint32_t state = g.ld32(obj + 0xF54);
    setReg(ctx, 3, state);
    if (state >= 5)
    {
        setReg(ctx, 2, 0x690000u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, state * 4 + 0x68C4E0u);
    if (state == 4)
    {
        setReg(ctx, 2, 0x68C4E0u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, state + 1);
    g.st32(obj + 0xF58, state + 1);
    retVoid(ctx);
}
} // namespace fn_00126a70

// ===== 0x126B48 Release_126B48 (was 00126b48_Release_126B48.cpp) =====
// 0x126B48 Release_126B48(obj): when obj->+0xC70 is set, func_1058A0 (0x1058A0)(it, 1); then func_1FF260
// (0x1FF260)(obj + 0x38, 0x6F8888, 0, 0x8000)
#include "ps2x_decomp.h"
namespace fn_00126b48 {
PS2X_DECOMP(0x126B48, Release_126B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0xC70);
    if (held == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1058A0u, {held, 1});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8888u, 0, 0x8000});
    retVoid(ctx);
}
} // namespace fn_00126b48

// ===== 0x126B98 CallOnPart310_126B98 (was 00126b98_CallOnPart310_126B98.cpp) =====
// 0x126B98 CallOnPart310_126B98(obj): part = GetPart40_13C330 (0x13C330)(obj); then CallOnMain3_10F1F0
// (0x10F1F0)(obj + 0x310, obj->+0xEC4, part); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00126b98 {
PS2X_DECOMP(0x126B98, CallOnPart310_126B98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C330u);
    const uint64_t part = reg64(ctx, 2);
    setReg(ctx, 5, g.ld32(obj + 0xEC4));
    setReg(ctx, 4, obj + 0x310);
    setReg64(ctx, 6, part);
    call(rdram, ctx, runtime, 0x10F1F0u);
    retVoid(ctx);
}
} // namespace fn_00126b98

// ===== 0x126BD8 Call19FF28Then1A00B8_126BD8 (was 00126bd8_Call19FF28Then1A00B8_126BD8.cpp) =====
// 0x126BD8 Call19FF28Then1A00B8_126BD8(obj): 0x19FF28(obj + 0x320, obj + 0xD2C, obj->+0x1C8 == 0 ? 1 : 0), then f12 =
// obj->+0xB30 (float), then 0x1A00B8(obj + 0x320, obj + 0xD4C), then GetFloatOf198 (0x102530)(obj), then f12 = call
// 3's float result, then 0x1A00B8(obj + 0x320, obj + 0xD54); returns what the last call returns
#include "ps2x_decomp.h"
namespace fn_00126bd8 {
PS2X_DECOMP(0x126BD8, Call19FF28Then1A00B8_126BD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD2C, g.ld32(obj + 0x1C8) == 0 ? 1u : 0u});
    const float t1 = g.ldf(obj + 0xB30);
    ctx->f[12] = t1;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD4C});
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x102530u);
    const float fres3 = ctx->f[0];
    ctx->f[12] = fres3;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD54});
    retVoid(ctx);
}
} // namespace fn_00126bd8

// ===== 0x126C50 DoNothing_126C50 (was 00126c50_DoNothing_126C50.cpp) =====
// 0x126C50 DoNothing_126C50(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00126c50 {
PS2X_DECOMP(0x126C50, DoNothing_126C50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00126c50

// ===== 0x126C58 Attach_126C58 (was 00126c58_Attach_126C58.cpp) =====
// 0x126C58 Attach_126C58(obj, x): when x is set: method 0x38 of obj->+0xC00 (vtable at +0x34) with (the word
// at x->+0x7C when that pointer is set, else 0; 0) when +0xC00 is set; func_105848 (0x105848)(obj->+0xC70, the word
// +4
// at x->+0x7C, or 0) when +0xC70 is set; func_1671D0 (0x1671D0)(obj->+0xEAC, x) when +0xEAC is set
#include "ps2x_decomp.h"
namespace fn_00126c58 {
PS2X_DECOMP(0x126C58, Attach_126C58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x64 = reg64(ctx, 5);
    if (x64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t x = static_cast<uint32_t>(x64);
    const uint32_t c = g.ld32(obj + 0xC00);
    if (c != 0)
    {
        const uint32_t vt = g.ld32(c + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x38));
        const uint32_t named = g.ld32(x + 0x7C);
        setReg(ctx, 3, vt);
        setReg(ctx, 2, g.ld32(vt + 0x3C));
        call(rdram, ctx, runtime, g.ld32(vt + 0x3C), {c + delta, named != 0 ? g.ld32(named) : 0u, 0});
    }
    setReg(ctx, 2, g.ld32(obj + 0xC70));
    if (g.ld32(obj + 0xC70) != 0)
    {
        const uint32_t named = g.ld32(x + 0x7C);
        call(rdram, ctx, runtime, 0x105848u, {g.ld32(obj + 0xC70), named != 0 ? g.ld32(named + 4) : 0u});
    }
    if (g.ld32(obj + 0xEAC) != 0)
        call(rdram, ctx, runtime, 0x1671D0u, {g.ld32(obj + 0xEAC), x});
    retVoid(ctx);
}
} // namespace fn_00126c58

// ===== 0x126D00 Release_126D00 (was 00126d00_Release_126D00.cpp) =====
// 0x126D00 Release_126D00(obj, x): when c = obj->+0xC00 is set: method 0x40 of c (vtable at +0x34) with (the
// word at x->+0x7C when that pointer is set, else 0); func_105848 (0x105848)(obj->+0xC70, 0) when that is set, and
// func_167260 (0x167260)(obj->+0xEAC, x) when that is set
#include "ps2x_decomp.h"
namespace fn_00126d00 {
PS2X_DECOMP(0x126D00, Release_126D00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t c = g.ld32(obj + 0xC00);
    if (c != 0)
    {
        const uint32_t vt = g.ld32(c + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x40));
        const uint32_t named = g.ld32(x + 0x7C);
        setReg(ctx, 3, vt);
        setReg(ctx, 2, g.ld32(vt + 0x44));
        call(rdram, ctx, runtime, g.ld32(vt + 0x44), {c + delta, named != 0 ? g.ld32(named) : 0u, vt + 0x40});
    }
    if (g.ld32(obj + 0xC70) != 0)
        call(rdram, ctx, runtime, 0x105848u, {g.ld32(obj + 0xC70), 0});
    if (g.ld32(obj + 0xEAC) != 0)
        call(rdram, ctx, runtime, 0x167260u, {g.ld32(obj + 0xEAC), x});
    retVoid(ctx);
}
} // namespace fn_00126d00

// ===== 0x126D98 Check1A0A00IfBit6 (was 00126d98_Check1A0A00IfBit6.cpp) =====
// 0x126D98 Check1A0A00IfBit6(obj): 0 unless bit 6 of obj->+0xB5C is set; x = 0x102540(obj) when
// obj->+0x2A4 is set, else 0x102530(obj) (their float result); then 1 when 0x1A0A00(obj + 0x320, f12 = x) is
// non-zero (all 64 bits), else 0
#include "ps2x_decomp.h"
namespace fn_00126d98 {
PS2X_DECOMP(0x126D98, Check1A0A00IfBit6, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (((g.ld32(obj + 0xB5C) >> 6) & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0x2A4) != 0)
        call(rdram, ctx, runtime, 0x102540u); // obj (a0) as it came
    else
        call(rdram, ctx, runtime, 0x102530u, {obj});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x1A0A00u, {obj + 0x320});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_00126d98

// ===== 0x126E10 SetNames_126E10 (was 00126e10_SetNames_126E10.cpp) =====
// 0x126E10 SetNames_126E10(obj, p, q): frees obj->+0xF70 (func_2022E0 (0x2022E0)) and sets it to a copy of
// the string *p (func_206D58 (0x206D58)(*p, 0)) when *p is set, else 0; the same for +0xF74 with *q
#include "ps2x_decomp.h"
namespace fn_00126e10 {
PS2X_DECOMP(0x126E10, SetNames_126E10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xF70)});
    g.st32(obj + 0xF70, 0);
    if (g.ld32(p) != 0)
        g.st32(obj + 0xF70, call(rdram, ctx, runtime, 0x206D58u, {g.ld32(p), 0}));
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xF74)});
    g.st32(obj + 0xF74, 0);
    if (g.ld32(q) != 0)
        g.st32(obj + 0xF74, call(rdram, ctx, runtime, 0x206D58u, {g.ld32(q), 0}));
    retVoid(ctx);
}
} // namespace fn_00126e10

// ===== 0x126E90 GetPairF70 (was 00126e90_GetPairF70.cpp) =====
// 0x126E90 GetPairF70(obj, p, q): *a = obj+0xF70, *b = obj+0xF74; returns the first.
#include "ps2x_decomp.h"
namespace fn_00126e90 {
PS2X_DECOMP(0x126E90, GetPairF70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const uint32_t t1 = g.ld32(obj + 0xF70);
    g.st32(p, t1);
    const uint32_t t2 = g.ld32(obj + 0xF74);
    g.st32(q, t2);
    ret(ctx, t1);
}
} // namespace fn_00126e90

// ===== 0x126EA8 SetField1454 (was 00126ea8_SetField1454.cpp) =====
// 0x126EA8 SetField1454(obj, value): obj+0x1454 = value and obj+0x1450 = 1 (set); returns 1.
#include "ps2x_decomp.h"
namespace fn_00126ea8 {
PS2X_DECOMP(0x126EA8, SetField1454, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x1454, value);
    g.st32(obj + 0x1450, 1);
    ret(ctx, 1);
}
} // namespace fn_00126ea8

// ===== 0x126EB8 SetFieldCDC_126EB8 (was 00126eb8_SetFieldCDC_126EB8.cpp) =====
// 0x126EB8 SetFieldCDC_126EB8(obj, value): func_147438 (0x147438)(obj->+0xC00) when that is set; then
// obj->+0xCDC = value; returns what the call returned (v0 is left as it was when there was no call)
#include "ps2x_decomp.h"
namespace fn_00126eb8 {
PS2X_DECOMP(0x126EB8, SetFieldCDC_126EB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t target = g.ld32(obj + 0xC00);
    setReg(ctx, 4, target);
    if (target != 0)
        call(rdram, ctx, runtime, 0x147438u);
    g.st32(obj + 0xCDC, value);
    retVoid(ctx);
}
} // namespace fn_00126eb8

// ===== 0x126EF8 AddFloatBDCUpToBD8 (was 00126ef8_AddFloatBDCUpToBD8.cpp) =====
// 0x126EF8 AddFloatBDCUpToBD8(obj, f12): the float obj+0xBDC += f12, at most obj+0xBD8 (f0 = the sum before the
// limit).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00126ef8 {
PS2X_DECOMP(0x126EF8, AddFloatBDCUpToBD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0xBDC), ctx->f[12]);
    ctx->f[1] = g.ldf(obj + 0xBD8);
    g.stf(obj + 0xBDC, ctx->f[0]);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        g.stf(obj + 0xBDC, ctx->f[1]);
    retVoid(ctx);
}
} // namespace fn_00126ef8

// ===== 0x126F20 CallGetPart40Vec40Ex_126F20 (was 00126f20_CallGetPart40Vec40Ex_126F20.cpp) =====
// 0x126F20 CallGetPart40Vec40Ex_126F20(obj): GetPart40Vec40 (0x13C308)(a0 as it came, buf), then *buf (float) = (*buf
// (float) - *obj (float)), then buf->+4 (float) = (buf->+4 (float) - obj->+4 (float)), then buf->+8 (float) =
// (buf->+8 (float) - obj->+8 (float)), then f0 (returned) = (*buf (float) - *obj (float)) * (*buf (float) - *obj
// (float)) + (buf->+4 (float) - obj->+4 (float)) * (buf->+4 (float) - obj->+4 (float)) + (buf->+8 (float) - obj->+8
// (float)) * (buf->+8 (float) - obj->+8 (float)); v0 stays what that call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00126f20 {
PS2X_DECOMP(0x126F20, CallGetPart40Vec40Ex_126F20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const Frame frame(ctx, 0x30); // its stack frame (buffers the callees fill)
    setReg(ctx, 5, frame.at(0));
    call(rdram, ctx, runtime, 0x13C308u);
    const float t1 = g.ldf(frame.at(0));
    const float t2 = g.ldf(obj + 8);
    const float t3 = g.ldf(obj);
    const float t4 = g.ldf(obj + 4);
    const float t5 = g.ldf(frame.at(4));
    const float t6 = FPU_SUB_S(t1, t3);
    const float t7 = g.ldf(frame.at(8));
    const float t8 = FPU_SUB_S(t5, t4);
    const float t9 = FPU_SUB_S(t7, t2);
    g.stf(frame.at(0), t6);
    g.stf(frame.at(4), t8);
    g.stf(frame.at(8), t9);
    const float t10 = FPU_MUL_S(t6, t6);
    const float t11 = FPU_MUL_S(t8, t8);
    const float t12 = FPU_MUL_S(t9, t9);
    const float t13 = FPU_ADD_S(t10, t11);
    const float t14 = FPU_ADD_S(t13, t12);
    ctx->f[0] = t14;
    retVoid(ctx);
}
} // namespace fn_00126f20

// ===== 0x126F90 CallVirtual38_126F90 (was 00126f90_CallVirtual38_126F90.cpp) =====
// 0x126F90 CallVirtual38_126F90(obj): the virtual call at slot +0x38 of obj's vtable (obj->+0x34): the
// method (vtable->+0x3C) gets obj + the slot's this-adjustment (vtable->+0x38, 16 bits); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00126f90 {
PS2X_DECOMP(0x126F90, CallVirtual38_126F90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const uint32_t method = g.ld32(vtable + 0x3C);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, static_cast<uint32_t>(delta));
    setReg(ctx, 6, method);
    setReg(ctx, 4, obj + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
} // namespace fn_00126f90

// ===== 0x126FB8 Scaled1A0AB8 (was 00126fb8_Scaled1A0AB8.cpp) =====
// 0x126FB8 Scaled1A0AB8(obj): x = 0x102540(obj) when obj->+0x2A4 is set, else 0x102530(obj) (their float
// result); 0x1A0AB8(obj + 0x320, f12 = x); f0 = its float result times obj->+0xF5C (float)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00126fb8 {
PS2X_DECOMP(0x126FB8, Scaled1A0AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x2A4) != 0)
        call(rdram, ctx, runtime, 0x102540u); // obj (a0) as it came
    else
        call(rdram, ctx, runtime, 0x102530u, {obj});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x1A0AB8u, {obj + 0x320});
    ctx->f[0] = FPU_MUL_S(ctx->f[0], g.ldf(obj + 0xF5C));
    retVoid(ctx);
}
} // namespace fn_00126fb8

// ===== 0x127010 GetF6CField4 (was 00127010_GetF6CField4.cpp) =====
// 0x127010 GetF6CField4(obj): obj->+0xF6C->+4, or 0 when +0xF6C is 0.
#include "ps2x_decomp.h"
namespace fn_00127010 {
PS2X_DECOMP(0x127010, GetF6CField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0xF6C);
    ret(ctx, p == 0 ? 0 : g.ld32(p + 4));
}
} // namespace fn_00127010

// ===== 0x127030 StartJump_127030 (was 00127030_StartJump_127030.cpp) =====
// 0x127030 StartJump_127030(obj, target, f12, f13): unless the body obj + 0x44 says yes to its method +0xB0
// (target): the jump time +0xECC = f13, gravity +0xEC8 = -5, the start speed +0xED0 = (f12 - (-2.5 * f13) * f13) /
// f13 and
// the target point (12 bytes) goes to +0xEE0; returns the target's first 8 bytes as the code leaves them in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00127030 {
PS2X_DECOMP(0x127030, StartJump_127030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), target = arg(ctx, 1);
    const float height = ctx->f[12], time = ctx->f[13];
    const uint32_t body = obj + 0x44;
    const uint32_t vtable = g.ld32(body + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {body + delta, target, body});
    if (reg(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = asFloat(0xC0200000u); // -2.5
    ctx->f[1] = asFloat(0xC0A00000u); // -5
    ctx->f[0] = FPU_MUL_S(time, ctx->f[0]);
    g.stf(obj + 0xECC, time);
    g.stf(obj + 0xEC8, ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], time);
    ctx->f[0] = FPU_SUB_S(height, ctx->f[0]);
    if (time == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    ctx->f[0] = FPU_DIV_S(ctx->f[0], time);
    g.stf(obj + 0xED0, ctx->f[0]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0xEE0 + i, g.ld32(target + i));
    setReg64(ctx, 2, static_cast<uint64_t>(g.ld32(target + 4)) << 32 | g.ld32(target)); // ldl / ldr
    retVoid(ctx);
}
} // namespace fn_00127030

// ===== 0x1270E0 Settle_1270E0 (was 001270e0_Settle_1270E0.cpp) =====
// 0x1270E0 Settle_1270E0(obj): func_102530 (0x102530)(obj); when its float result is 0.3 or less,
// Forward_102598 (0x102598)(obj), else Forward_1025B8 (0x1025B8)(obj); then func_1024F8 (0x1024F8)(obj), +0x2AC = 1;
// returns 1
#include "ps2x_decomp.h"
namespace fn_001270e0 {
PS2X_DECOMP(0x1270E0, Settle_1270E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x102530u);
    ctx->f[12] = asFloat(0x3E99999Au); // 0.3f
    if (setCC(ctx, ctx->f[0] <= ctx->f[12]))
        call(rdram, ctx, runtime, 0x102598u, {obj});
    else
        call(rdram, ctx, runtime, 0x1025B8u, {obj});
    call(rdram, ctx, runtime, 0x1024F8u, {obj});
    g.st32(obj + 0x2AC, 1);
    ret(ctx, 1);
}
} // namespace fn_001270e0

// ===== 0x127150 StaticConstructors_127150 (was 00127150_StaticConstructors_127150.cpp) =====
// 0x127150 StaticConstructors_127150(): runs the static constructors of one source file: func_1250F0 (0x1250F0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00127150 {
PS2X_DECOMP(0x127150, StaticConstructors_127150, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1250F0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00127150

// ===== 0x127170 StaticDestructors_127170 (was 00127170_StaticDestructors_127170.cpp) =====
// 0x127170 StaticDestructors_127170(): runs the static destructors of one source file: func_1250F0 (0x1250F0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00127170 {
PS2X_DECOMP(0x127170, StaticDestructors_127170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1250F0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00127170

// ===== 0x127190 FindTargetInRange_127190 (was 00127190_FindTargetInRange_127190.cpp) =====
// 0x127190 FindTargetInRange_127190(obj, f12 range): the player's target (func_1D8030 (0x1D8030)()->+0x14) is
// returned when its methods +0x34/+0x100 (alive) and +0x48/+0x38 (on +0x44) say yes, +0x34/+0x160 says yes, +0xF68 is
// not 1, +0x48/+0x48 says no, and it lies within range of obj on the ground plane (func_13C308 (0x13C308)(obj, &at)
// less
// func_13C330 (0x13C330)(target), y dropped); else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00127190 {
PS2X_DECOMP(0x127190, FindTargetInRange_127190, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float range = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t at = frame.at(0);
    const uint32_t target = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
    const uint32_t vtable = g.ld32(target + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x100));
    const uint32_t method = g.ld32(vtable + 0x104);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {target + delta});
    if (reg(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t body = target + 0x44;
    const uint32_t vtable2 = g.ld32(body + 0x4);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x38));
    const uint32_t method2 = g.ld32(vtable2 + 0x3C);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {body + delta2});
    if (reg(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t vtable3 = g.ld32(target + 0x34);
    const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x160));
    const uint32_t method3 = g.ld32(vtable3 + 0x164);
    setReg(ctx, 3, vtable3);
    setReg(ctx, 2, method3);
    call(rdram, ctx, runtime, method3, {target + delta3});
    if (reg(ctx, 2) == 0 || g.ld32(target + 0xF68) == 1)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t vtable4 = g.ld32(body + 0x4);
    const int32_t delta4 = static_cast<int16_t>(g.ld16(vtable4 + 0x48));
    const uint32_t method4 = g.ld32(vtable4 + 0x4C);
    setReg(ctx, 3, vtable4);
    setReg(ctx, 2, method4);
    call(rdram, ctx, runtime, method4, {body + delta4});
    if (reg(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x13C308u, {obj, at});
    const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {target});
    ctx->f[2] = FPU_SUB_S(g.ldf(at + 0), g.ldf(where + 0));
    g.stf(at + 0, ctx->f[2]);
    ctx->f[1] = FPU_SUB_S(g.ldf(at + 4), g.ldf(where + 4));
    g.stf(at + 4, ctx->f[1]);
    ctx->f[3] = FPU_SUB_S(g.ldf(at + 8), g.ldf(where + 8));
    g.stf(at + 8, ctx->f[3]);
    g.st32(at + 4, 0);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[2]);
    ctx->f[0] = g.ldf(at + 4);
    ctx->f[3] = FPU_MUL_S(ctx->f[3], ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(range, range);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[0]);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[3]);
    const bool outside = setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[2]));
    ret(ctx, outside ? 0 : target);
}
} // namespace fn_00127190

// ===== 0x1272E0 AimAtPart_1272E0 (was 001272e0_AimAtPart_1272E0.cpp) =====
// 0x1272E0 AimAtPart_1272E0(obj): when obj has a linked part (+0xBC8), turns the part to face obj and places obj
// next to it. The flat direction from the part's matrix position to obj's point (GetPart40Vec40_13C308 (0x13C308);
// GetPart40Matrix10_13C3F8 (0x13C3F8)) is normalised (or, when under 0.0001 long, the part's own direction from
// GetPart40Vec30_13C3D0 (0x13C3D0)), crossed with the matrix's first row into the third row, and the matrix goes to
// ClearFlags20003_24B650 (0x24B650) and the part's method +0x1C0. Then obj's entry 0x4D point (CallFindIndex16_101A20
// (0x101A20), Entry64AtEC_101A60 (0x101A60)) goes through obj's method +0x138 and is turned by obj's frame
// (ModuleHook8_24EBA8 (0x24EBA8)); obj's matrix is moved by the part's position less that point (flat), set with
// obj's
// method +0x38, and both +0xCD8 flags are set. Returns 1 (0 with no part).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001272e0 {
PS2X_DECOMP(0x1272E0, AimAtPart_1272E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t part = g.ld32(obj + 0xBC8);
    if (part == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x150);
    const uint32_t m = frame.at(0), dir = frame.at(0x20), point = frame.at(0x40);
    call(rdram, ctx, runtime, 0x13C308u, {obj, point});
    call(rdram, ctx, runtime, 0x13C3F8u, {g.ld32(obj + 0xBC8), m});
    g.stf(dir + 0, FPU_SUB_S(g.ldf(point + 0), g.ldf(m + 0x30)));
    g.stf(dir + 8, FPU_SUB_S(g.ldf(point + 8), g.ldf(m + 0x38)));
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x24EAA0u, {dir});
    if (setCC(ctx, FPU_C_LT_S(ctx->f[0], asFloat(0x38D1B717u)))) // 0.0001
        call(rdram, ctx, runtime, 0x13C3D0u, {g.ld32(obj + 0xBC8), dir});
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    // the third row = the first row x dir
    const float ax = g.ldf(m + 0x10), ay = g.ldf(m + 0x14), az = g.ldf(m + 0x18);
    const float bx = g.ldf(dir + 0), by = g.ldf(dir + 4), bz = g.ldf(dir + 8);
    g.stf(m + 0, FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by)));
    g.stf(m + 8, FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx)));
    g.stf(m + 4, FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz)));
    call(rdram, ctx, runtime, 0x24B650u, {m});
    part = g.ld32(obj + 0xBC8);
    const uint32_t vtable = g.ld32(part + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1C0));
    const uint32_t method = g.ld32(vtable + 0x1C4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {part + delta, m, part});
    const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {obj, 0x4D});
    const uint32_t entry = call(rdram, ctx, runtime, 0x101A60u, {obj, index});
    const uint32_t local = frame.at(0x50), turned = frame.at(0x60), from = frame.at(0x70), to = frame.at(0x80);
    g.st32(local, g.ld32(entry + 0x30));
    g.st32(local + 4, g.ld32(entry + 0x34));
    g.st32(local + 8, g.ld32(entry + 0x38));
    const uint32_t vtable3 = g.ld32(obj + 0x34);
    const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x138));
    const uint32_t method3 = g.ld32(vtable3 + 0x13C);
    setReg(ctx, 3, vtable3);
    setReg(ctx, 2, method3);
    call(rdram, ctx, runtime, method3, {obj + delta3, local});
    call(rdram, ctx, runtime, 0x24EBA8u, {turned, local, g.ld32(obj + 0x40) + 0x10});
    for (uint32_t k = 0; k < 0xC; k += 4)
    {
        g.st32(from + k, g.ld32(m + 0x30 + k));
        g.st32(to + k, g.ld32(turned + k));
    }
    for (uint32_t k = 0; k < 0xC; k += 4)
        g.stf(to + k, FPU_SUB_S(g.ldf(to + k), g.ldf(from + k)));
    setReg64(ctx, 2, static_cast<uint64_t>(g.ld32(m + 0x30 + 4)) << 32 | g.ld32(m + 0x30));
    setReg(ctx, 3, g.ld32(m + 0x38));
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(turned + 4)) << 32 | g.ld32(turned));
    setReg(ctx, 7, g.ld32(turned + 8));
    call(rdram, ctx, runtime, 0x1190B0u, {to, to});
    ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
    const float len = ctx->f[1];
    float k = len;
    if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
        k = FPU_DIV_S(1.0f, len);
    // 0.4 of the way along the unit offset, and a lift of 0.1
    const float step = asFloat(0x3ECCCCCDu), lift = asFloat(0x3DCCCCCDu);
    const float sx = FPU_MUL_S(FPU_MUL_S(g.ldf(to + 0), k), step);
    const float sz = FPU_MUL_S(FPU_MUL_S(g.ldf(to + 8), k), step);
    const float sy = FPU_MUL_S(FPU_MUL_S(g.ldf(to + 4), k), step);
    const float tx = g.ldf(turned + 0), ty = g.ldf(turned + 4), tz = g.ldf(turned + 8);
    g.stf(to + 0, FPU_ADD_S(sx, tx));
    g.stf(to + 8, FPU_ADD_S(sz, tz));
    g.stf(to + 4, FPU_ADD_S(FPU_ADD_S(sy, ty), lift));
    g.stf(from + 4, FPU_ADD_S(g.ldf(from + 4), lift));
    const uint32_t gap = frame.at(0xD0), shift = frame.at(0xC0), mine = frame.at(0xE0);
    g.stf(gap + 0, FPU_SUB_S(g.ldf(m + 0x30), tx));
    g.stf(gap + 4, FPU_SUB_S(g.ldf(m + 0x34), ty));
    g.stf(gap + 8, FPU_SUB_S(g.ldf(m + 0x38), tz));
    for (uint32_t k2 = 0; k2 < 0xC; k2 += 4)
        g.st32(shift + k2, g.ld32(gap + k2));
    call(rdram, ctx, runtime, 0x13C3F8u, {obj, mine});
    g.st32(shift + 4, 0);
    for (uint32_t k2 = 0; k2 < 0xC; k2 += 4)
        g.stf(mine + 0x30 + k2, FPU_ADD_S(g.ldf(mine + 0x30 + k2), g.ldf(shift + k2)));
    const uint32_t vtable2 = g.ld32(obj + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x38));
    const uint32_t method2 = g.ld32(vtable2 + 0x3C);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2, mine});
    g.st32(g.ld32(obj + 0xBC8) + 0xCD8, 1);
    g.st32(obj + 0xCD8, 1);
    ret(ctx, 1);
}
} // namespace fn_001272e0

// ===== 0x127638 Link_127638 (was 00127638_Link_127638.cpp) =====
// 0x127638 Link_127638(obj): when func_197160 (0x197160)(func_1A0860 (0x1A0860)(obj + 0x320), 0x68C570) is
// set: +0xBC8 = func_127190 (0x127190)(obj) with 2.0f; when that is set, func_19FF28 (0x19FF28)(obj + 0x320, obj +
// 0xD7C, 1), func_108980 (0x108980)(0x6B4238, obj), func_108950 (0x108950)(0x6B4238, it), and method 0xF0 of its
// vtable at +0x34 with the result of method 0x110 of obj's, returning 1; else func_19FF28(obj + 0x320, obj + 0xD84,
// 1) and 0
#include "ps2x_decomp.h"
namespace fn_00127638 {
PS2X_DECOMP(0x127638, Link_127638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t r = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    if (call(rdram, ctx, runtime, 0x197160u, {r, 0x68C570u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = 2.0f;
    const uint32_t other = call(rdram, ctx, runtime, 0x127190u, {obj});
    g.st32(obj + 0xBC8, other);
    if (other == 0)
    {
        call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD84, 1});
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD7C, 1});
    call(rdram, ctx, runtime, 0x108980u, {0x6B4238u, obj});
    call(rdram, ctx, runtime, 0x108950u, {0x6B4238u, g.ld32(obj + 0xBC8)});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x110));
    const uint32_t method = g.ld32(vtable + 0x114);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t v = reg(ctx, 2);
    const uint32_t item = g.ld32(obj + 0xBC8);
    const uint32_t vtable2 = g.ld32(item + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xF0));
    const uint32_t method2 = g.ld32(vtable2 + 0xF4);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {item + delta2, v, item});
    ret(ctx, 1);
}
} // namespace fn_00127638

// ===== 0x127718 Construct_127718 (was 00127718_Construct_127718.cpp) =====
// 0x127718 Construct_127718(obj, info): the player's constructor (Destruct_127D80 undoes it). It builds the
// bases (Call1883B8Ex_188320 (0x188320) with 0, _11F768 (0x11F768) on +0x40), puts in the vtables (0x68CA28,
// 0x68CB88,
// 0x68CA68, 0x68CA10, 0x68CBA8, 0x68CE68), the action entry (InitPlayer_1A1430 (0x1A1430) on +0x1510) and +0x28CC
// (CallMemset_12B610 (0x12B610)); clears the 24 event refs at +0x28F8 (ClearRef_1FEF98 (0x1FEF98) on the 13 at
// +0x29BC) and the rest, +0x2A98 = 0xDEADFACE, the list at +0x2C54 (Construct_168B08 (0x168B08) with 0x6BF740), the
// refs at +0x2CDC, +0x2D48 and +0x2D74 and the tuning values at +0x2D00 (ClearFields_12B918 (0x12B918)); makes a
// 0x138
// object (_2023C0 (0x2023C0) with 2, Construct1947B0 (0x1947B0)) for +0x2AA8, clears +0x2A24 (0x40) and +0x2A80
// (0x10)
// (memset_3124F4), names the events ("HeavyAttacked" ... "Aggressive"), adds four handlers to +0x78 (Call1FECD8IfNot
// 701A70_1FF260 (0x1FF260) with 0x6F8880, 0x6F8888, 0x6F8188 and 0x6B45F8, 0, 0x8000), counts it in *0x338348 (told
// to
// SetFlag33849C_178A68 (0x178A68) when *0x33870C has +0xC), sets three (0, 0, 1) vectors at +0x2C00 and +0x0 = the
// +0x40 part's +0x40 + 0x10. Gives back obj.
#include "ps2x_decomp.h"
namespace fn_00127718 {
PS2X_DECOMP(0x127718, Construct_127718, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xD0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1);
    const uint32_t body = obj + 0x40, handlers = obj + 0x78, list = obj + 0x2C54;
    call(rdram, ctx, runtime, 0x188320u, {obj, info, 0u});
    call(rdram, ctx, runtime, 0x11F768u, {body, info});
    g.st32(obj + 0x1500, 0);
    g.st32(obj + 0x1504, 0);
    // the vtables
    g.st32(obj + 0x88, 0x68CA68u);
    g.st32(obj + 0x7C, 0x68CB88u);
    g.st32(obj + 0x354, 0x68CA10u);
    g.st32(obj + 0x74, 0x68CBA8u);
    g.st32(obj + 0x30, 0x68CE68u);
    g.st32(obj + 0xC4, 0x68CA28u);
    call(rdram, ctx, runtime, 0x1A1430u, {obj + 0x1510, obj});
    call(rdram, ctx, runtime, 0x12B610u, {obj + 0x28CC});
    // the 24 event refs (8 bytes each from +0x28F8): their name words now, the refs after
    for (uint32_t o = 0x28FC; o <= 0x29B8; o += 4)
        g.st32(obj + o, 0);
    for (uint32_t o = 0x29BC; o <= 0x2A1C; o += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + o});
    for (uint32_t o = 0x2A64; o <= 0x2A74; o += 4)
        g.st32(obj + o, 0);
    g.st32(obj + 0x2A98, 0xDEADFACEu);
    g.st32(obj + 0x2BBC, 3);
    g.st32(obj + 0x2BC0, 3);
    for (const uint32_t o : {0x2A90u, 0x2A9Cu, 0x2AA0u, 0x2AA4u, 0x2BB0u, 0x2BB4u, 0x2BB8u,
                             0x2C40u, 0x2C44u, 0x2C48u, 0x2C50u})
        g.st32(obj + o, 0);
    call(rdram, ctx, runtime, 0x168B08u, {list, 0x6BF740u});
    g.st32(obj + 0x2CD0, 3);
    for (const uint32_t o : {0x2C68u, 0x2C6Cu, 0x2C70u, 0x2C74u, 0x2CD4u, 0x2CD8u})
        g.st32(obj + o, 0);
    for (const uint32_t o : {0x2CDCu, 0x2CE4u, 0x2CECu})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + o});
    // tuning values
    for (const uint32_t o : {0x2CF4u, 0x2D04u, 0x2D08u, 0x2D00u, 0x2D10u, 0x2D14u, 0x2D20u, 0x2D28u, 0x2D30u})
        g.st32(obj + o, 0);
    g.st32(obj + 0x2D1C, 1);
    g.stf(obj + 0x2D3C, 1.0f);
    g.stf(obj + 0x2D34, 2.0f);
    g.stf(obj + 0x2D38, 0.5f);
    g.st32(obj + 0x2D40, 0x3F99999Au); // 1.2
    g.st32(obj + 0x2D44, 0x3F333333u); // 0.7
    g.st32(obj + 0x2D2C, 0xFF);
    g.st32(obj + 0x2D24, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x2D48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x2D50});
    g.stf(obj + 0x2D58, 1.0f);
    g.st32(obj + 0x2D5C, 0);
    g.st32(obj + 0x2D60, 0);
    g.stf(obj + 0x2D64, 1.0f);
    g.st32(obj + 0x2D68, 0);
    g.stf(obj + 0x2D6C, 1.0f);
    g.stf(obj + 0x2D70, 1.0f);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x2D74});
    g.st32(obj + 0x2D84, 1);
    g.st32(obj + 0x2D7C, 0);
    g.st32(obj + 0x2D80, 0);
    g.st32(obj + 0x2D88, 0);
    call(rdram, ctx, runtime, 0x12B918u, {obj});
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x138u, 2u});
    g.st32(obj + 0x2AA8, call(rdram, ctx, runtime, 0x1947B0u, {mem}));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2A24, 0u, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2A80, 0u, 0x10u});
    g.st32(obj + 0xC10, 0);
    g.st32(obj + 0x84, 2);
    g.st32(list + 0xC, 0);
    g.st32(list + 8, body);
    // the events' names
    static const uint32_t kEventNames[24] = {
        0x68C5F8u, // "HeavyAttacked"
        0x68C608u, // "LightAttacked"
        0x68C618u, // "SpecialAttacked"
        0x68C628u, // "Blocking"
        0x68C638u, // "Walking"
        0x68C640u, // "SideSteppingLeft"
        0x68C658u, // "SideSteppingRight"
        0x68C670u, // "SteppingBack"
        0x68C680u, // "BeingHit"
        0x68C690u, // "WalkingRelease"
        0x68C6A0u, // "HeavyAttackedRelease"
        0x68C6B8u, // "LightAttackedRelease"
        0x68C6D0u, // "SpecialAttackedRelease"
        0x68C6E8u, // "BlockingRelease"
        0x68C6F8u, // "SideSteppingLeftRelease"
        0x68C710u, // "SideSteppingRightRelease"
        0x68C730u, // "SteppingBackRelease"
        0x68C748u, // "HasLanded"
        0x68C758u, // "SpiritShielded"
        0x68C768u, // "TurnBig"
        0x68C770u, // "TurnSmall"
        0x68C780u, // "KnockDown"
        0x68C790u, // "KnockDownFlinch"
        0x68C7A0u, // "Aggressive"
    };
    for (uint32_t k = 0; k < 24; ++k)
        g.st32(obj + 0x28FC + 8 * k, kEventNames[k]);
    // the handlers (t0..t3 still hold names 5 to 8 from the stores above)
    setReg(ctx, 8, kEventNames[4]);
    setReg(ctx, 9, kEventNames[5]);
    setReg(ctx, 10, kEventNames[6]);
    setReg(ctx, 11, kEventNames[7]);
    for (const uint32_t handler : {0x6F8880u, 0x6F8888u, 0x6F8188u, 0x6B45F8u})
        call(rdram, ctx, runtime, 0x1FF260u, {handlers, handler, 0u, 0x8000u});
    // count the players
    const uint32_t players = g.ld32(0x338348u) + 1;
    g.st32(0x338348u, players);
    const uint32_t flagged = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (flagged != 0)
        call(rdram, ctx, runtime, 0x178A68u, {flagged, players});
    for (uint32_t o = 0x2BC4; o <= 0x2BFC; o += 4)
        g.st32(obj + o, 0);
    g.st32(obj + 0x28C0, 0);
    // three (0, 0, 1) vectors
    for (const uint32_t o : {0x2C00u, 0x2C10u, 0x2C20u})
    {
        g.st32(obj + o, 0);
        g.st32(obj + o + 4, 0);
        g.stf(obj + o + 8, 1.0f);
    }
    g.st32(obj + 0x28C4, 0);
    g.st32(obj + 0x28C8, 0);
    g.st32(obj + 0x28F4, obj);
    g.st32(obj + 0x28F0, 0);
    g.st32(obj + 0, g.ld32(body + 0x40) + 0x10);
    setReg(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00127718

// ===== 0x127D80 Destruct_127D80 (was 00127d80_Destruct_127D80.cpp) =====
// 0x127D80 Destruct_127D80(obj, flags): the player's destructor. It puts back its vtables (0x68CA28, 0x68CB88,
// 0x68CA68, 0x68CA10, 0x68CBA8, 0x68CE68), stops the action entry (SetMode_1A1768 (0x1A1768) on +0x1510), lets go of
// its held count (+0x2860's +0x58, not below 0), drops its refs (ReleaseRef_1FEC30 (0x1FEC30) from +0x78: +0x2D74,
// 0x6B45F8, 0x6F8188, 0x6F8888; ClearRef_1FEB08 (0x1FEB08) on the sixteen refs from +0x29BC), leaves the global list
// (GetGlobal_1A47B0 (0x1A47B0), RemoveValue_At8_1A48C0 (0x1A48C0)), saves itself (SavePlayer_128428 (0x128428)),
// frees
// its three arrays (+0x2C30, +0x28C4, +0x28C8, OperatorDeleteArray_202350 (0x202350)), deletes +0x2AA8 (its method +8
// with 3), counts itself out of 0x338348 (SetFlag33849C_178A68 (0x178A68) on the scene's world), destroys its members
// (DeletingDtor_1FEFB0 (0x1FEFB0) with 2, +0x2C54 by Construct_168B60 (0x168B60), +0x1510 by Destroy_1A2400
// (0x1A2400),
// +0x40 by Destruct_11FF30 (0x11FF30)) and last its base (Destroy_188358 (0x188358) with flags).
#include "ps2x_decomp.h"
namespace fn_00127d80 {
PS2X_DECOMP(0x127D80, Destruct_127D80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    g.st32(frame.at(0), flags);
    g.st32(obj + 0xC4, 0x68CA28u);
    g.st32(obj + 0x7C, 0x68CB88u);
    g.st32(obj + 0x88, 0x68CA68u);
    g.st32(obj + 0x354, 0x68CA10u);
    g.st32(obj + 0x74, 0x68CBA8u);
    g.st32(obj + 0x30, 0x68CE68u);
    setReg(ctx, 7, 0x68CA10u);
    setReg(ctx, 8, 0x68CBA8u);
    setReg(ctx, 9, 0x68CE68u);
    call(rdram, ctx, runtime, 0x1A1768u, {obj + 0x1510, 0, 0});
    const uint32_t held = g.ld32(obj + 0x2860);
    if (held != 0)
    {
        const int32_t left = static_cast<int32_t>(g.ld32(held + 0x58)) - 1;
        g.st32(held + 0x58, static_cast<uint32_t>(left));
        if (left < 0)
            g.st32(held + 0x58, 0);
    }
    g.st32(obj + 0x2860, 0);
    // the refs, in the order the game keeps their addresses on its stack (sp+4 .. sp+0x24)
    static const uint16_t kSaved[9] = {0x29BC, 0x29CC, 0x29D4, 0x29DC, 0x29E4, 0x29EC, 0x29FC, 0x2A04, 0x2A0C};
    for (uint32_t i = 0; i < 9; ++i)
        g.st32(frame.at(4 + 4 * i), obj + kSaved[i]);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, obj + 0x2D74});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x2D74});
    const uint32_t list = call(rdram, ctx, runtime, 0x1A47B0u);
    call(rdram, ctx, runtime, 0x1A48C0u, {list, obj});
    call(rdram, ctx, runtime, 0x128428u, {obj});
    for (uint32_t name : {0x6B45F8u, 0x6F8188u, 0x6F8888u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, name});
    for (uint32_t ref : {0x29BCu, 0x29CCu, 0x29D4u, 0x29DCu, 0x29E4u, 0x29ECu, 0x29FCu, 0x2A04u, 0x2A0Cu,
                         0x2A14u, 0x2A1Cu, 0x2CDCu, 0x2CE4u, 0x2CECu, 0x2D48u, 0x2D50u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + ref});
    for (uint32_t array : {0x2C30u, 0x28C4u, 0x28C8u})
        if (g.ld32(obj + array) != 0)
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + array)});
    const uint32_t extra = g.ld32(obj + 0x2AA8);
    setReg(ctx, 5, 3);
    if (extra != 0)
    {
        const uint32_t vtable = g.ld32(extra + 0x4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x8));
        const uint32_t method = g.ld32(vtable + 0xC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {extra + delta, 3, extra});
    }
    const uint32_t count = g.ld32(0x338348u) - 1;
    g.st32(0x338348u, count);
    const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (world != 0)
        call(rdram, ctx, runtime, 0x178A68u, {world, count});
    for (uint32_t member : {0x2D74u, 0x2D50u, 0x2D48u, 0x2CECu, 0x2CE4u, 0x2CDCu})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + member, 2});
    call(rdram, ctx, runtime, 0x168B60u, {obj + 0x2C54, 2});
    for (uint32_t member : {0x2A1Cu, 0x2A14u, 0x2A0Cu, 0x2A04u, 0x29FCu, 0x29F4u, 0x29ECu, 0x29E4u,
                            0x29DCu, 0x29D4u, 0x29CCu, 0x29C4u, 0x29BCu})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + member, 2});
    call(rdram, ctx, runtime, 0x1A2400u, {obj + 0x1510, 2});
    call(rdram, ctx, runtime, 0x11FF30u, {obj + 0x40, 0});
    call(rdram, ctx, runtime, 0x188358u, {obj, g.ld32(frame.at(0))});
    retVoid(ctx);
}
} // namespace fn_00127d80

// ===== 0x128148 LoadSavedState_128148 (was 00128148_LoadSavedState_128148.cpp) =====
// 0x128148 LoadSavedState_128148(enemy): unless it has loaded already (+0x2D10), reads the enemy's saved state:
// the store (FindOrCreate_6B4144_1F48D0 (0x1F48D0)), its node for the class (the name at 0x68CF68,
// FindOrAddByName_1F4F58
// (0x1F4F58)) and the enemy's own node (+0x2C30). The current body position and axes (GetPart40/30/20/10 (0x13C330,
// 0x13C3C0, 0x13C388, 0x13C350)) and three counters (+0x27DC, +0x27F8, +0x2814) are the defaults; the names after it
// at
// 0x68CF6C .. 0x68CF90 read a flag, the position, two axes and +0xD54 (Call1F5340Kind1_1F4D20 (0x1F4D20) /
// Kind5_1F4DA0
// (0x1F4DA0)). The counters are stored back, the third axis is the cross product of the two read, and the rebuilt
// matrix
// (ClearFlags20003_24B650 (0x24B650)) is given to the body (method 0x38 of the vtable +0x74). With the flag set
// +0x2BE0 =
// 0, +0x2BC4 = 1, +0xC1C = 0. Returns 1 once read (else 0, +0x2D10 or the class node, as it stops).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00128148 {
PS2X_DECOMP(0x128148, LoadSavedState_128148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enemy = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    const uint32_t pos = frame.at(0), at = frame.at(0x10), up = frame.at(0x20), right = frame.at(0x30);
    const uint32_t matrix = frame.at(0x40), flag = frame.at(0x80);
    const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
    if (store == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(enemy + 0x2D10) != 0)
    {
        ret(ctx, g.ld32(enemy + 0x2D10));
        return;
    }
    const uint32_t names = 0x68CF68u;
    const uint32_t classNode = call(rdram, ctx, runtime, 0x1F4F58u, {store, g.ld32(names), 1});
    if (classNode == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(enemy + 0x2C30) == 0)
    {
        ret(ctx, classNode);
        return;
    }
    const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {classNode, g.ld32(enemy + 0x2C30), 1});
    if (node == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t body = enemy + 0x40;
    auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(to + i, g.ld32(from + i));
    };
    g.st32(flag, 0);
    copy12(pos, call(rdram, ctx, runtime, 0x13C330u, {body}));
    setReg(ctx, 5, g.ld32(pos + 8)); // a1: left by the copy
    copy12(at, call(rdram, ctx, runtime, 0x13C3C0u, {body}));
    setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(at + 4)) << 32 | g.ld32(at)); // t1 / t2: likewise
    setReg(ctx, 10, g.ld32(at + 8));
    copy12(up, call(rdram, ctx, runtime, 0x13C388u, {body}));
    setReg(ctx, 5, g.ld32(up + 8));
    copy12(right, call(rdram, ctx, runtime, 0x13C350u, {body}));
    const uint32_t counters = frame.at(0x84);
    g.st32(counters + 8, g.ld32(enemy + 0x2814));
    g.st32(counters + 0, g.ld32(enemy + 0x27DC));
    g.st32(counters + 4, g.ld32(enemy + 0x27F8));
    // a3 / t0 / t1 / t2: left by the loads and the copy
    setReg(ctx, 7, g.ld32(enemy + 0x27F8));
    setReg(ctx, 8, g.ld32(enemy + 0x27DC));
    setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(right + 4)) << 32 | g.ld32(right));
    setReg(ctx, 10, g.ld32(right + 8));
    call(rdram, ctx, runtime, 0x1F4D20u, {node, g.ld32(names + 4), flag});
    const uint32_t readTo[7] = {pos, pos + 4, pos + 8, at, at + 4, at + 8, enemy + 0xD54};
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, 0x1F4DA0u, {node, g.ld32(names + 8 + 4 * k), readTo[k]});
    for (uint32_t k = 0; k < 3; ++k)
        call(rdram, ctx, runtime, 0x1F4D20u, {node, g.ld32(names + 0x24 + 4 * k), counters + 4 * k});
    g.st32(enemy + 0x27DC, g.ld32(counters + 0));
    g.st32(enemy + 0x27F8, g.ld32(counters + 4));
    g.st32(enemy + 0x2814, g.ld32(counters + 8));
    // the right axis: at x up
    const float x1 = g.ldf(at + 0), y1 = g.ldf(at + 4), z1 = g.ldf(at + 8);
    const float x2 = g.ldf(up + 0), y2 = g.ldf(up + 4), z2 = g.ldf(up + 8);
    g.stf(right + 0, FPU_SUB_S(FPU_MUL_S(y1, z2), FPU_MUL_S(z1, y2)));
    g.stf(right + 8, FPU_SUB_S(FPU_MUL_S(x1, y2), FPU_MUL_S(y1, x2)));
    g.stf(right + 4, FPU_SUB_S(FPU_MUL_S(z1, x2), FPU_MUL_S(x1, z2)));
    copy12(matrix + 0x10, up);
    copy12(matrix + 0x20, at);
    copy12(matrix + 0x00, right);
    copy12(matrix + 0x30, pos);
    // a1 .. a3 / t3: left by the copies
    setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    setReg(ctx, 6, g.ld32(pos + 8));
    setReg(ctx, 7, g.ld32(at + 8));
    setReg64(ctx, 11, static_cast<uint64_t>(g.ld32(right + 4)) << 32 | g.ld32(right));
    call(rdram, ctx, runtime, 0x24B650u, {matrix});
    const uint32_t vtable = g.ld32(enemy + 0x74);
    const int32_t offset = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 6, method);
    call(rdram, ctx, runtime, method, {body + offset, matrix});
    if (g.ld32(flag) != 0)
    {
        g.st32(enemy + 0x2BE0, 0);
        g.st32(enemy + 0x2BC4, 1);
        g.st32(enemy + 0xC1C, 0);
    }
    ret(ctx, 1); // set in the branch's delay slot either way
}
} // namespace fn_00128148

// ===== 0x128428 SavePlayer_128428 (was 00128428_SavePlayer_128428.cpp) =====
// 0x128428 SavePlayer_128428(obj): into the save block func_1F48D0 (0x1F48D0) the section named by the 12-name
// table 0x68CF68 (func_1F4F58 (0x1F4F58)(block, name, 1)), then its entry +0x2C30, gets: whether the float +0xC1C is
// 0
// or less (func_1F4BB8 (0x1F4BB8)), the position func_13C330 (0x13C330)(obj + 0x40) and turn func_13C3C0 (0x13C3C0)
// (three
// floats each, func_1F4C30 (0x1F4C30)), the float +0xD54 and the words +0x27DC, +0x27F8 and +0x2814.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00128428 {
PS2X_DECOMP(0x128428, SavePlayer_128428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t names = 0x68CF68u;
    const uint32_t block = call(rdram, ctx, runtime, 0x1F48D0u);
    if (block == 0)
    {
        ret(ctx, 0x690000u); // left in v0 by the delay slot
        return;
    }
    const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {block, g.ld32(names), 1});
    if (section == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0x2C30) == 0)
    {
        ret(ctx, section);
        return;
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {section, g.ld32(obj + 0x2C30), 1});
    if (entry == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[1] = g.ldf(obj + 0xC1C);
    ctx->f[0] = 0.0f;
    const uint32_t dead = setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0])) ? 1u : 0u;
    call(rdram, ctx, runtime, 0x1F4BB8u, {entry, g.ld32(names + 4), dead});
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj + 0x40});
        ctx->f[12] = g.ldf(pos + 4 * i);
        call(rdram, ctx, runtime, 0x1F4C30u, {entry, g.ld32(names + 8 + 4 * i)});
    }
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t turn = call(rdram, ctx, runtime, 0x13C3C0u, {obj + 0x40});
        ctx->f[12] = g.ldf(turn + 4 * i);
        call(rdram, ctx, runtime, 0x1F4C30u, {entry, g.ld32(names + 0x14 + 4 * i)});
    }
    ctx->f[12] = g.ldf(obj + 0xD54);
    call(rdram, ctx, runtime, 0x1F4C30u, {entry, g.ld32(names + 0x20)});
    call(rdram, ctx, runtime, 0x1F4BB8u, {entry, g.ld32(names + 0x24), g.ld32(obj + 0x27DC)});
    call(rdram, ctx, runtime, 0x1F4BB8u, {entry, g.ld32(names + 0x28), g.ld32(obj + 0x27F8)});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1F4BB8u, {entry, g.ld32(names + 0x2C), g.ld32(obj + 0x2814)})), retVoid(ctx));
}
} // namespace fn_00128428

// ===== 0x1285A8 ReadPlayerSettings_1285A8 (was 001285a8_ReadPlayerSettings_1285A8.cpp) =====
// 0x1285A8 ReadPlayerSettings_1285A8(player, x): reads the player's settings after the records reader
// ReadRecords_187F28 and the base reader
// ReadCharacterBase_120200 (on +0x40). The records under the key *0x6B4670 each set one value by kind (jump table
// 0x68C7F0): floats and words at +0x27B4..+0x28EC, +0x2BBC..+0x2BE0, +0x2D24..+0x2D70; flags (data not 0) such as
// +0x2840, +0x28A8, +0x2D84; angles in degrees kept as cosines (+0x27A8, +0x27AC, +0x27B0, +0x27E0, +0x27FC, +0x2818,
// +0x2D44) or in radians (+0x278C); names given to Call1FEB08Then1FE690_1FF380 at +0x29CC..+0x2A1C (type "return
// RwReal") and +0x2D74 ("RwUInt32", then registered on +0x78 through Call1FECD8IfNot701A70_1FF260); +0x2CF4 keeps the
// data itself and +0x2D68 an entry found by name in +0x350. Under *0x6BEE88 (jump table 0x68C940): the behaviours
// +0xC30 / +0xC38 ("CCharacterBehaviour*"), +0x27A0, a copied string at +0x27A4 (the old one freed), and duplicated
// strings at +0x2C30, +0x28C4, +0x28C8; each of these records sets +0x1500. Under *0x6BEE90 (any record sets +0x2C50
// = x): kind 0 keeps its data at +0x2C6C, kinds 1 / 2 name +0x2D48 / +0x2D50, kind 3 with data not 0 walks the body's
// children (ForEachChild_13BBC0) and sets +0x2D7C. Under *0x6B47BC, kind 0 keeps its data at +0x2C70. With +0x1500
// set
// the body's children are walked at the end.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s
// does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001285a8 {
PS2X_DECOMP(0x1285A8, ReadPlayerSettings_1285A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const float kDegToRad = asFloat(0x3C8EFA35u); // pi / 180
    // the records under one key, with a cursor on the stack: +0 size, +4 kind, +8 data
    auto first = [&](uint32_t cursor, uint32_t key) { call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, key}); };
    auto more = [&](uint32_t cursor) { return g.ld32(g.ld32(cursor)) != 0; };
    auto next = [&](uint32_t cursor) {
        const uint32_t r = g.ld32(cursor);
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    };
    auto setName = [&](uint32_t off, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FF380u, {self + off, g.ld32(frame.at(0)) + 8, type});
    };
    auto copyFloat = [&](uint32_t off) { g.stf(self + off, g.ldf(g.ld32(frame.at(0)) + 8)); };
    auto copyWord = [&](uint32_t off) { g.st32(self + off, g.ld32(g.ld32(frame.at(0)) + 8)); };
    auto copyFlag = [&](uint32_t off) { g.st32(self + off, g.ld32(g.ld32(frame.at(0)) + 8) != 0); };
    // an angle in degrees, kept as its cosine
    auto cosine = [&](uint32_t off) {
        ctx->f[12] = FPU_MUL_S(g.ldf(g.ld32(frame.at(0)) + 8), kDegToRad);
        call(rdram, ctx, runtime, 0x26C3A0u, {});
        g.stf(self + off, ctx->f[0]);
    };

    call(rdram, ctx, runtime, 0x187F28u, {self, x});
    call(rdram, ctx, runtime, 0x120200u, {self + 0x40, x});

    // the settings records: each kind +4 sets one value from the data at +8
    const uint32_t settings = frame.at(0);
    first(settings, g.ld32(0x6B4670u));
    while (more(settings))
    {
        const uint32_t r = g.ld32(settings);
        switch (g.ld32(r + 4)) // the jump table at 0x68C7F0
        {
        case 0:
            g.stf(self + 0x278C, FPU_MUL_S(g.ldf(r + 8), kDegToRad)); // kept in radians
            break;
        case 1:
            setName(0x29CC, 0x68C7B0u); // "return RwReal"
            break;
        case 2:
            setName(0x29D4, 0x68C7B0u); // "return RwReal"
            break;
        case 3:
            setName(0x29DC, 0x68C7B0u); // "return RwReal"
            break;
        case 4:
            setName(0x29E4, 0x68C7B0u); // "return RwReal"
            break;
        case 5:
            setName(0x29EC, 0x68C7B0u); // "return RwReal"
            break;
        case 6:
            setName(0x29FC, 0x68C7B0u); // "return RwReal"
            break;
        case 7:
            setName(0x2A04, 0x68C7B0u); // "return RwReal"
            break;
        case 8:
            setName(0x2A0C, 0x68C7B0u); // "return RwReal"
            break;
        case 9:
            setName(0x2A14, 0x68C7B0u); // "return RwReal"
            break;
        case 10:
            setName(0x2A1C, 0x68C7B0u); // "return RwReal"
            break;
        case 11:
            copyWord(0x2BBC);
            break;
        case 12:
            copyWord(0x2BC0);
            break;
        case 13:
            copyFlag(0x2C60);
            break;
        case 14:
            cosine(0x27A8);
            break;
        case 15:
            copyFloat(0x27B4);
            break;
        case 16:
            copyFloat(0x27C0);
            break;
        case 17:
            copyFloat(0x27CC);
            break;
        case 18:
            cosine(0x27AC);
            break;
        case 19:
            copyFloat(0x27B8);
            break;
        case 20:
            copyFloat(0x27C4);
            break;
        case 21:
            copyFloat(0x27D0);
            break;
        case 22:
            cosine(0x27B0);
            break;
        case 23:
            copyFloat(0x27BC);
            break;
        case 24:
            copyFloat(0x27C8);
            break;
        case 25:
            copyFloat(0x27D4);
            break;
        case 26:
            copyFloat(0x27D8);
            break;
        case 27:
            copyFloat(0x28C0);
            break;
        case 28:
            copyFlag(0x2840);
            break;
        case 29:
            copyFlag(0x28A8);
            break;
        case 30:
            copyFlag(0x27DC);
            break;
        case 31:
            cosine(0x27E0);
            break;
        case 32:
            copyFloat(0x27E4);
            break;
        case 33:
            copyFloat(0x27E8);
            break;
        case 34:
            copyFloat(0x27EC);
            break;
        case 35:
            copyFloat(0x27F0);
            break;
        case 36:
            copyFlag(0x27F8);
            break;
        case 37:
            cosine(0x27FC);
            break;
        case 38:
            copyFloat(0x2800);
            break;
        case 39:
            copyFloat(0x2804);
            break;
        case 40:
            copyFloat(0x2808);
            break;
        case 41:
            copyFloat(0x280C);
            break;
        case 42:
            copyFlag(0x2814);
            break;
        case 43:
            cosine(0x2818);
            break;
        case 44:
            copyFloat(0x281C);
            break;
        case 45:
            copyFloat(0x2820);
            break;
        case 46:
            copyFloat(0x2824);
            break;
        case 47:
            copyFloat(0x2828);
            break;
        case 48:
            copyFloat(0x2830);
            break;
        case 49:
            copyFloat(0x2834);
            break;
        case 50:
            copyFloat(0x2838);
            break;
        case 51:
            copyFloat(0x283C);
            break;
        case 52:
            copyFloat(0x2BD0);
            break;
        case 53:
            copyFloat(0x2BD4);
            break;
        case 54:
            copyFloat(0x2BD8);
            break;
        case 55:
            copyFloat(0x2BDC);
            break;
        case 56:
            copyWord(0x2BE0);
            break;
        case 57:
            copyFlag(0x2D60);
            break;
        case 58:
            copyFloat(0x2D64);
            break;
        case 59:
            copyWord(0x28D0);
            break;
        case 60:
            copyWord(0x28CC);
            break;
        case 61:
            copyFloat(0x28DC);
            break;
        case 62:
            copyFloat(0x28E0);
            break;
        case 63:
            copyFloat(0x28E4);
            break;
        case 64:
            copyFloat(0x28D4);
            break;
        case 65:
            copyFloat(0x28D8);
            break;
        case 66:
            copyFloat(0x28E8);
            break;
        case 67:
            copyFloat(0x28EC);
            break;
        case 68:
            g.st32(self + 0x2CF4, r + 8); // the data itself
            break;
        case 69:
            g.st32(self + 0x2D04, 0);
            g.st32(self + 0x2D08, 0);
            g.st32(self + 0x2D00, 0);
            copyFloat(0x2D08);
            break;
        case 70:
            copyFlag(0x2D28);
            break;
        case 71:
            copyWord(0x2D24);
            break;
        case 72:
            copyFlag(0x2D1C);
            break;
        case 73:
            copyWord(0x2D30);
            break;
        case 74:
            copyFloat(0x2D38);
            break;
        case 75:
            copyFloat(0x2D3C);
            break;
        case 76:
            copyFloat(0x2D34);
            break;
        case 77:
            copyFloat(0x2D40);
            break;
        case 78:
            {
                const float degrees = g.ldf(r + 8);
                ctx->f[12] = FPU_MUL_S(degrees, kDegToRad);
                g.stf(self + 0x2D44, degrees);
                call(rdram, ctx, runtime, 0x26C3A0u, {});
                g.stf(self + 0x2D44, ctx->f[0]);
                break;
            }
        case 79:
            g.st32(self + 0x2D68, call(rdram, ctx, runtime, 0x10F398u, {self + 0x350, r + 8}));
            break;
        case 80:
            setName(0x2D74, 0x68C7C0u); // "RwUInt32"
            call(rdram, ctx, runtime, 0x1FF260u, {self + 0x78, self + 0x2D74, 0, 0x8000});
            break;
        case 81:
            copyFloat(0x2D6C);
            break;
        case 82:
            copyFloat(0x2D70);
            break;
        case 83:
            copyFlag(0x2D84);
            break;
        default: // kinds 84 and above are not read here
            break;
        }
        next(settings);
    }

    // the behaviours and strings
    const uint32_t behaviours = frame.at(0x10);
    first(behaviours, g.ld32(0x6BEE88u));
    while (more(behaviours))
    {
        const uint32_t r = g.ld32(behaviours);
        switch (g.ld32(r + 4)) // the jump table at 0x68C940
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF380u, {self + 0xC30, r + 8, 0x68C7D0u}); // "CCharacterBehaviour*"
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {self + 0xC38, r + 8, 0x68C7D0u}); // "CCharacterBehaviour*"
            break;
        case 2:
            g.st32(self + 0x27A0, g.ld32(r + 8));
            break;
        case 3:
        {
            const uint32_t old = g.ld32(self + 0x27A4), text = r + 8;
            if (old != 0)
                call(rdram, ctx, runtime, 0x202350u, {old});
            g.st32(self + 0x27A4, 0);
            if (text != 0)
            {
                const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {text});
                const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {length + 1, 2});
                g.st32(self + 0x27A4, copy);
                call(rdram, ctx, runtime, 0x3129C8u, {copy, text});
            }
            break;
        }
        case 4:
            g.st32(self + 0x2C30, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            break;
        case 8:
            g.st32(self + 0x28C4, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            break;
        case 9:
            g.st32(self + 0x28C8, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            break;
        default: // kinds 5-7 and 10 and above are not read here
            break;
        }
        next(behaviours);
        g.st32(self + 0x1500, 1);
    }

    // the third key
    const uint32_t links = frame.at(0x20);
    first(links, g.ld32(0x6BEE90u));
    if (more(links))
        g.st32(self + 0x2C50, x);
    while (more(links))
    {
        const uint32_t r = g.ld32(links);
        switch (g.ld32(r + 4))
        {
        case 0:
            g.st32(self + 0x2C6C, r + 8);
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {self + 0x2D48, r + 8, 0x68C7E8u}); // "" (no type)
            break;
        case 2:
            call(rdram, ctx, runtime, 0x1FF380u, {self + 0x2D50, r + 8, 0x68C7E8u}); // "" (no type)
            break;
        case 3:
            if (g.ld32(r + 8) != 0)
            {
                call(rdram, ctx, runtime, 0x13BBC0u, {self + 0x40, g.ld32(self + 0x40 + 0xC4), 0});
                g.st32(self + 0x2D7C, 1);
            }
            break;
        default:
            break;
        }
        next(links);
    }

    // the fourth key: kind 0 keeps its data
    const uint32_t extras = frame.at(0x30);
    first(extras, g.ld32(0x6B47BCu));
    while (more(extras))
    {
        const uint32_t r = g.ld32(extras);
        if (g.ld32(r + 4) == 0 && r + 8 != 0)
            g.st32(self + 0x2C70, r + 8);
        next(extras);
    }

    if (g.ld32(self + 0x1500) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x13BBC0u, {self + 0x40, g.ld32(self + 0x40 + 0xC4), 0});
    retVoid(ctx);
}
} // namespace fn_001285a8

// ===== 0x128FE8 SetHome_128FE8 (was 00128fe8_SetHome_128FE8.cpp) =====
// 0x128FE8 SetHome_128FE8(obj): func_125690 (0x125690)(obj + 0x40); the x and z of func_13C3C0 (0x13C3C0)(obj
// + 0x40) go (as 8 bytes, after a memset func_3124F4 (0x3124F4) of the buffer) to both +0x3C and +0x44 of +0x2AA8;
// func_1A48A0 (0x1A48A0)(func_1A47B0 (0x1A47B0)(), obj); +0x2740 = the 12 bytes of func_13C330 (0x13C330)(obj +
// 0x40),
// +0x2770 those of func_13C3C0(obj + 0x40); +0x284C = 1, +0x2780 = 0; the 64-byte matrix obj->+0x80 + 0x10 goes to
// +0x2C80; last the virtual call +0x74 slot 0x1D0 on obj + 0x40, whose answer is returned
#include "ps2x_decomp.h"
namespace fn_00128fe8 {
PS2X_DECOMP(0x128FE8, SetHome_128FE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), base = obj + 0x40;
    const Frame frame(ctx, 0x60);
    const uint32_t tmp = frame.at(0), xz = frame.at(0x10), pos = frame.at(0x20);
    call(rdram, ctx, runtime, 0x125690u, {base});
    call(rdram, ctx, runtime, 0x3124F4u, {xz, 0, 8});
    const uint32_t p1 = call(rdram, ctx, runtime, 0x13C3C0u, {base});
    ctx->f[0] = g.ldf(p1);
    g.stf(xz, ctx->f[0]);
    const uint32_t p2 = call(rdram, ctx, runtime, 0x13C3C0u, {base});
    ctx->f[0] = g.ldf(p2 + 8);
    g.stf(xz + 4, ctx->f[0]);
    g.stu64(tmp, g.ldu64(xz));
    g.stu64(xz, g.ldu64(tmp));
    g.stu64(g.ld32(obj + 0x2AA8) + 0x3C, g.ldu64(xz));
    g.stu64(xz, g.ldu64(tmp));
    g.stu64(g.ld32(obj + 0x2AA8) + 0x44, g.ldu64(xz));
    setReg64(ctx, 3, g.ldu64(xz)); // v1 and a2 hold the copied 8 bytes
    setReg64(ctx, 6, g.ldu64(xz));
    const uint32_t list = call(rdram, ctx, runtime, 0x1A47B0u); // a0 is still obj + 0x40, a1 0
    call(rdram, ctx, runtime, 0x1A48A0u, {list, obj});
    const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {base});
    g.stu64(pos, g.ldu64(at));
    g.st32(pos + 8, g.ld32(at + 8));
    g.stu64(obj + 0x2740, g.ldu64(pos));
    g.st32(obj + 0x2748, g.ld32(pos + 8));
    setReg64(ctx, 6, g.ldu64(pos));
    const uint32_t at2 = call(rdram, ctx, runtime, 0x13C3C0u, {base});
    g.stu64(xz, g.ldu64(at2));
    g.st32(xz + 8, g.ld32(at2 + 8));
    g.stu64(obj + 0x2770, g.ldu64(xz));
    g.st32(obj + 0x2778, g.ld32(xz + 8));
    g.st32(obj + 0x284C, 1);
    g.st32(obj + 0x2780, 0);
    const uint32_t model = g.ld32(obj + 0x80);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(obj + 0x2C80 + i, g.ldu64(model + 0x10 + i));
    setReg64(ctx, 6, g.ldu64(model + 0x30)); // a2, a1 still hold copied words
    setReg64(ctx, 5, g.ldu64(model + 0x48));
    const uint32_t vtable = g.ld32(base + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1D0));
    const uint32_t method = g.ld32(vtable + 0x1D4);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    const uint32_t answer = call(rdram, ctx, runtime, method, {base + delta});
    ret(ctx, answer);
}
} // namespace fn_00128fe8

// ===== 0x1291D0 OnMessage_1291D0 (was 001291d0_OnMessage_1291D0.cpp) =====
// 0x1291D0 OnMessage_1291D0(obj, msg): the player wrapper's message handler (the player at +0x40); msg = {id,
// data}. After the player's own (OnMessage_120F98 (0x120F98)): 0x6B45E8 answers obj into data; IGCStart (0x6CBCF0)
// and
// IGCEnd (0x6CBCF8) clear / set +0x284C and the player's +0xD10; 0x6F8188 puts the player at the target the script
// names (+0x28C4 / +0x28C8, GetGlobal_1A47B0 (0x1A47B0), FindAndApply_1A4B50 (0x1A4B50); GetPart40_13C330 (0x13C330),
// GetPart30_13C3C0 (0x13C3C0), SetPose_1296B8 (0x1296B8)); at IGCEnd the cutscene's last rotation (a quaternion in
// the
// motion record, CallFindIndex16_101A20 (0x101A20)) turns the frame (+0x80) upright: its "at" flattened and made unit
// length (Dot3_1190B0 (0x1190B0)), up = y, right = up x at (ClearFlags20003_24B650 (0x24B650)). 0x6F8888 drops the
// player from 1000 when it fell below -750 (the vtable +0x34 slot 0x2A0 method) and, with +0xC4 and a camera
// (Addr6F8948_1D8030 (0x1D8030) +0xC), fades by the camera's distance (FadeByDistance_12B3F0 (0x12B3F0)); 0x6B45F8
// sets
// the light slot +0x29B4 on or off (SetMode_1A1768 (0x1A1768) when off, GetOrAddNamedSlot1_19FF28 (0x19FF28)); the id
// at +0x2D74 shows / hides the children (ForEachChild_13BBC0 (0x13BBC0)). Leaves v0 as the original.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001291d0 {
PS2X_DECOMP(0x1291D0, OnMessage_1291D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const uint32_t player = obj + 0x40;
    call(rdram, ctx, runtime, 0x120F98u, {player, msg});
    const uint32_t id = g.ld32(msg + 0);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    if (id == g.ld32(0x6B45E8u))
    {
        g.st32(msg + 4, obj);
        ret(ctx, 0x6D0000u); // v0: left from a lui
        return;
    }
    if (id == g.ld32(0x6CBCF0u)) // IGCStart
    {
        g.st32(obj + 0x284C, 0);
        g.st32(player + 0xD10, 0);
        ret(ctx, 0x700000u);
        return;
    }
    if (id == g.ld32(0x6F8188u))
    {
        const uint32_t scripts = call(rdram, ctx, runtime, 0x1A47B0u);
        const uint32_t scriptA = g.ld32(obj + 0x28C4), scriptB = g.ld32(obj + 0x28C8);
        const uint32_t target = call(rdram, ctx, runtime, 0x1A4B50u, {scripts, scriptA, scriptB});
        if (target == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t where = frame.at(0), facing = frame.at(0x10);
        copy3(where, call(rdram, ctx, runtime, 0x13C330u, {target}));
        setReg(ctx, 5, g.ld32(where + 8)); // a1: left by the copy
        copy3(facing, call(rdram, ctx, runtime, 0x13C3C0u, {target}));
        setReg64(ctx, 8, g.ld64(facing)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(facing + 8));
        call(rdram, ctx, runtime, 0x1296B8u, {obj, where, facing});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6CBCF8u)) // IGCEnd
    {
        g.st32(obj + 0x284C, 1);
        g.st32(player + 0xD10, 1);
        // the cutscene motion's last rotation
        uint32_t rot = 0;
        if (g.ld32(player + 0x198) != 0)
        {
            const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {player, 0});
            if (index != 0xFFFFFFFFu)
            {
                const uint32_t motion = g.ld32(player + 0x198);
                rot = motion + index * g.ld32(motion + 0x24) + 0x4C;
            }
        }
        if (rot == 0)
        {
            ret(ctx, 3); // v0: left
            return;
        }
        // the quaternion (+8 x, +0xC y, +0x10 z, +0x14 w) as a matrix on the stack
        const uint32_t m = frame.at(0x20), sq = frame.at(0x60), scaled = frame.at(0);
        const float x = g.ldf(rot + 0x8), y = g.ldf(rot + 0xC), z = g.ldf(rot + 0x10), w = g.ldf(rot + 0x14);
        const float xyz = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        const float lenSq = FPU_ADD_S(FPU_MUL_S(w, w), xyz);
        if (lenSq == 0.0f)
            ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
        const float s = FPU_DIV_S(2.0f, lenSq);
        const float xs = FPU_MUL_S(x, s), ys = FPU_MUL_S(y, s), zs = FPU_MUL_S(z, s);
        g.stf(scaled + 0, xs);
        g.stf(scaled + 4, ys);
        g.stf(scaled + 8, zs);
        const float wx = FPU_MUL_S(xs, g.ldf(rot + 0x14)), wy = FPU_MUL_S(ys, g.ldf(rot + 0x14));
        const float wz = FPU_MUL_S(zs, g.ldf(rot + 0x14));
        g.stf(scaled + 0x10, wx);
        g.stf(scaled + 0x14, wy);
        g.stf(scaled + 0x18, wz);
        const float xx = FPU_MUL_S(g.ldf(rot + 0x8), xs), yy = FPU_MUL_S(g.ldf(rot + 0xC), ys);
        const float zz = FPU_MUL_S(g.ldf(rot + 0x10), zs);
        const float yz = FPU_MUL_S(g.ldf(rot + 0xC), zs), xz = FPU_MUL_S(g.ldf(rot + 0x10), xs);
        const float xy = FPU_MUL_S(g.ldf(rot + 0x8), ys);
        g.stf(sq + 0x0, xx);
        g.stf(sq + 0x4, yy);
        g.stf(sq + 0x8, zz);
        g.stf(sq + 0x10, yz);
        g.stf(sq + 0x14, xz);
        g.stf(sq + 0x18, xy);
        g.stf(m + 0x00, FPU_SUB_S(1.0f, FPU_ADD_S(yy, zz)));
        g.stf(m + 0x04, FPU_ADD_S(xy, wz));
        g.stf(m + 0x08, FPU_SUB_S(xz, wy));
        g.st32(m + 0x0C, 3);
        g.stf(m + 0x10, FPU_SUB_S(xy, wz));
        g.stf(m + 0x14, FPU_SUB_S(1.0f, FPU_ADD_S(zz, xx)));
        g.stf(m + 0x18, FPU_ADD_S(yz, wx));
        g.stf(m + 0x20, FPU_ADD_S(xz, wy));
        g.stf(m + 0x24, FPU_SUB_S(yz, wx));
        g.stf(m + 0x28, FPU_SUB_S(1.0f, FPU_ADD_S(xx, yy)));
        for (uint32_t o = 0x30; o < 0x3C; o += 4)
            g.st32(m + o, 0);
        // its "at", flat and unit length
        const uint32_t at = frame.at(0x60);
        copy3(at, m + 0x20);
        setReg64(ctx, 8, g.ld64(at)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(at + 8));
        g.st32(at + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {at, at});
        const float len = FPU_SQRT_S(ctx->f[0]);
        float k = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            k = FPU_DIV_S(1.0f, len);
        const float ax = FPU_MUL_S(g.ldf(at + 0), k);
        const float ay = FPU_MUL_S(g.ldf(at + 4), k);
        const float az = FPU_MUL_S(g.ldf(at + 8), k);
        g.stf(at + 0, ax);
        g.stf(at + 4, ay);
        g.stf(at + 8, az);
        // up = y, right = up x at
        const uint32_t up = frame.at(0), right = frame.at(0x10);
        g.st32(up + 8, 0);
        g.st32(up + 0, 0);
        g.stf(up + 4, 1.0f);
        const float zero = g.ldf(up + 8);
        g.stf(right + 8, FPU_SUB_S(FPU_MUL_S(ay, zero), ax));
        g.stf(right + 4, FPU_SUB_S(FPU_MUL_S(ax, zero), FPU_MUL_S(az, zero)));
        g.stf(right + 0, FPU_SUB_S(az, FPU_MUL_S(ay, zero)));
        const uint32_t mat = g.ld32(obj + 0x80) + 0x10;
        copy3(mat + 0x00, right);
        copy3(mat + 0x10, up);
        copy3(mat + 0x20, at);
        setReg(ctx, 5, g.ld32(right + 8)); // a1 / a2 / a3 / t0 / t1: left by the copies
        setReg64(ctx, 6, g.ld64(at));
        setReg(ctx, 7, g.ld32(at + 8));
        setReg64(ctx, 8, g.ld64(up));
        setReg(ctx, 9, g.ld32(up + 8));
        call(rdram, ctx, runtime, 0x24B650u, {mat});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8888u))
    {
        const uint32_t where = frame.at(0), camPos = frame.at(0x10), camCopy = frame.at(0x20);
        call(rdram, ctx, runtime, 0x13C308u, {player, where});
        ctx->f[1] = g.ldf(where + 4); // f1 / f0: left by the compare
        ctx->f[0] = asFloat(0xC43B8000u);
        if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0]))) // fell below -750
        {
            ctx->f[12] = 1000.0f;
            const uint32_t vtable = g.ld32(player + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2A0));
            const uint32_t method = g.ld32(vtable + 0x2A4);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {player + delta});
        }
        if (g.ld32(player + 0xC4) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t view = call(rdram, ctx, runtime, 0x1D8030u);
        if (g.ld32(view + 0xC) == 0)
        {
            ret(ctx, view);
            return;
        }
        const uint32_t camFrame = g.ld32(g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0xC) + 4);
        if (camFrame == 0)
        {
            ret(ctx, 0);
            return;
        }
        copy3(camPos, camFrame + 0x40);
        copy3(camCopy, camPos);
        setReg64(ctx, 7, g.ld64(camCopy)); // a3 / t0: left by the copy
        setReg(ctx, 8, g.ld32(camCopy + 8));
        call(rdram, ctx, runtime, 0x12B3F0u, {obj, camCopy});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B45F8u))
    {
        const bool on = g.ld32(msg + 4) != 0;
        if (!on)
            call(rdram, ctx, runtime, 0x1A1768u, {obj + 0x1510, 0, 0});
        call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x360, obj + 0x29B4, on ? 1u : 0u});
        retVoid(ctx);
        return;
    }
    if (id != g.ld32(obj + 0x2D74))
    {
        ret(ctx, g.ld32(obj + 0x2D74));
        return;
    }
    call(rdram, ctx, runtime, 0x13BBC0u, {player, g.ld32(player + 0xC4), g.ld32(msg + 4) == 0 ? 1u : 0u});
    retVoid(ctx);
}
} // namespace fn_001291d0

// ===== 0x1296B8 SetPose_1296B8 (was 001296b8_SetPose_1296B8.cpp) =====
// 0x1296B8 SetPose_1296B8(obj, pos, dir): builds the matrix (side = dir x up normalised (func_24EA20
// (0x24EA20)), up = side x dir, dir, pos), finishes it with func_24B650 (0x24B650) and hands it to the body's method
// +0x74/+0x38 (obj + 0x40, &m, obj + 0x40); dir's x/z go to (+0x2AA8)->+0x3C, dir to +0x2C00 (+0x2BFC = 0), pos to
// +0x2A80, then func_1ACD10 (0x1ACD10)(+0x2730, +0x2740, pos) and +0x2C68 = 1. Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001296b8 {
PS2X_DECOMP(0x1296B8, SetPose_1296B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1), dir = arg(ctx, 2);
    const Frame frame(ctx, 0xC0);
    const uint32_t m = frame.at(0), up = frame.at(0x40), flat = frame.at(0x50), flat2 = frame.at(0x60);
    g.stf(up + 4, 1.0f);
    g.st32(up + 0, 0);
    g.st32(up + 8, 0);
    ctx->f[4] = g.ldf(dir + 4);
    ctx->f[2] = g.ldf(dir + 8);
    ctx->f[1] = 1.0f;
    ctx->f[0] = g.ldf(dir + 0);
    const float upZ = g.ldf(up + 8);
    ctx->f[3] = g.ldf(up + 0);
    ctx->f[6] = FPU_MUL_S(ctx->f[2], ctx->f[1]);
    ctx->f[1] = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    ctx->f[5] = FPU_MUL_S(ctx->f[4], upZ);
    ctx->f[4] = FPU_MUL_S(ctx->f[4], ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[3]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], upZ);
    ctx->f[5] = FPU_SUB_S(ctx->f[5], ctx->f[6]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
    g.stf(m + 0, ctx->f[5]);
    g.stf(m + 8, ctx->f[1]);
    g.stf(m + 4, ctx->f[2]);
    call(rdram, ctx, runtime, 0x24EA20u, {m, m});
    ctx->f[4] = g.ldf(m + 4);
    ctx->f[1] = g.ldf(dir + 4);
    ctx->f[2] = g.ldf(m + 8);
    ctx->f[7] = g.ldf(dir + 8);
    ctx->f[0] = g.ldf(m + 0);
    ctx->f[6] = FPU_MUL_S(ctx->f[2], ctx->f[1]);
    ctx->f[3] = g.ldf(dir + 0);
    ctx->f[5] = FPU_MUL_S(ctx->f[4], ctx->f[7]);
    ctx->f[1] = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    ctx->f[4] = FPU_MUL_S(ctx->f[4], ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[3]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[7]);
    ctx->f[5] = FPU_SUB_S(ctx->f[5], ctx->f[6]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
    g.stf(m + 0x10, ctx->f[5]);
    g.stf(m + 0x18, ctx->f[1]);
    g.stf(m + 0x14, ctx->f[2]);
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        g.st32(m + 0x20 + i, g.ld32(dir + i));
        g.st32(m + 0x30 + i, g.ld32(pos + i));
    }
    // a2 / a3: left by the 64-bit copy
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    setReg(ctx, 7, g.ld32(pos + 8));
    call(rdram, ctx, runtime, 0x24B650u, {m});
    const uint32_t body = obj + 0x40;
    setReg(ctx, 6, body); // a2: the body, passed on
    const uint32_t vtable = g.ld32(body + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {body + delta, m});
    ctx->f[0] = g.ldf(m + 0x20);
    ctx->f[1] = g.ldf(m + 0x28);
    g.stf(flat + 0, ctx->f[0]);
    g.stf(flat + 4, ctx->f[1]);
    const uint32_t pair = g.ld32(obj + 0x2AA8) + 0x3C;
    for (uint32_t i = 0; i < 8; i += 4)
    {
        g.st32(flat2 + i, g.ld32(flat + i));
        g.st32(pair + i, g.ld32(flat2 + i));
    }
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2C00 + i, g.ld32(m + 0x20 + i));
    g.stf(obj + 0x2BFC, upZ);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2A80 + i, g.ld32(pos + i));
    // t1: left by the 64-bit copy (func_1ACD10 reads it as an argument register)
    setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    call(rdram, ctx, runtime, 0x1ACD10u, {obj + 0x2730, obj + 0x2740, pos});
    g.st32(obj + 0x2C68, 1);
    ret(ctx, 1);
}
} // namespace fn_001296b8

// ===== 0x129880 SetPosition_129880 (was 00129880_SetPosition_129880.cpp) =====
// 0x129880 SetPosition_129880(obj, pos): the old position (func_13C308 (0x13C308)(obj + 0x40, ..)) is kept; the
// current one (func_13C3C0 (0x13C3C0)) is copied to +0x2750 and +0x2770, the collision func_1ACB10
// (0x1ACB10)(+0x2730,
// +0x2740, pos) moves it, pos is stored at +0x2740, and +0x2A74 = 1 when pos differs from the old position (squared
// distance above 0). Returns that flag.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00129880 {
PS2X_DECOMP(0x129880, SetPosition_129880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t want = frame.at(0), old = frame.at(0x10), arg3 = frame.at(0x20);
    const uint32_t step = frame.at(0x30), diff = frame.at(0x40);
    const uint32_t body = obj + 0x40;
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(want + i, g.ld32(pos + i));
    call(rdram, ctx, runtime, 0x13C308u, {body, old});
    uint32_t at = call(rdram, ctx, runtime, 0x13C3C0u, {body});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2750 + i, g.ld32(at + i));
    at = call(rdram, ctx, runtime, 0x13C3C0u, {body});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2770 + i, g.ld32(at + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(arg3 + i, g.ld32(pos + i));
    // a3 / t0: left by the 64-bit copy
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    setReg(ctx, 8, g.ld32(pos + 8));
    call(rdram, ctx, runtime, 0x1ACB10u, {obj + 0x2730, obj + 0x2740, pos});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2740 + i, g.ld32(pos + i));
    // a0 / a1: left by the 64-bit copy
    setReg64(ctx, 4, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    setReg(ctx, 5, g.ld32(pos + 8));
    ctx->f[2] = g.ldf(want + 0);
    ctx->f[5] = g.ldf(pos + 8);
    ctx->f[3] = g.ldf(pos + 0);
    ctx->f[4] = g.ldf(pos + 4);
    ctx->f[1] = g.ldf(want + 4);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[3]);
    ctx->f[0] = g.ldf(want + 8);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[5]);
    g.stf(diff + 0, ctx->f[2]);
    g.stf(diff + 4, ctx->f[1]);
    g.stf(diff + 8, ctx->f[0]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(step + i, g.ld32(diff + i));
    // t0: left by the 64-bit copy
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(diff + 4)) << 32 | g.ld32(diff));
    ctx->f[3] = 0.0f;
    ctx->f[0] = FPU_MUL_S(g.ldf(step + 0), g.ldf(step + 0));
    ctx->f[2] = FPU_MUL_S(g.ldf(step + 4), g.ldf(step + 4));
    ctx->f[1] = FPU_MUL_S(g.ldf(step + 8), g.ldf(step + 8));
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    const uint32_t moved = setCC(ctx, FPU_C_OLT_S(ctx->f[3], ctx->f[0])) ? 1 : 0;
    g.st32(obj + 0x2A74, moved);
    ret(ctx, moved);
}
} // namespace fn_00129880

// ===== 0x1299E8 GetFlatDirection_1299E8 (was 001299e8_GetFlatDirection_1299E8.cpp) =====
// 0x1299E8 GetFlatDirection_1299E8(out, obj): the (x, z) pair at (+0x2AA8)->+0x3C as the vector (x, 0, z), made
// unit length (sqrt of func_1190B0 (0x1190B0), left as is when 0), is written to out. Returns out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001299e8 {
PS2X_DECOMP(0x1299E8, GetFlatDirection_1299E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t dir = frame.at(0);
    const uint32_t pair = g.ld32(obj + 0x2AA8) + 0x3C;
    const uint32_t x = g.ld32(pair), z = g.ld32(pair + 4);
    // the game copies the pair through the stack twice (struct copies); the words it leaves behind
    for (const uint32_t at : {0x20u, 0x10u, 0x30u})
    {
        g.st32(frame.at(at), x);
        g.st32(frame.at(at) + 4, z);
    }
    g.st32(dir + 0, x);
    g.st32(dir + 4, 0);
    g.st32(dir + 8, z);
    setReg64(ctx, 2, static_cast<uint64_t>(z) << 32 | x); // v0 / a2: left by the copies
    setReg64(ctx, 6, z);
    setReg64(ctx, 7, 0xFFFFFFFFull); // a3: the low-word mask
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
    ctx->f[0] = 0.0f;
    ctx->f[3] = ctx->f[1];
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
    {
        ctx->f[0] = 1.0f;
        ctx->f[3] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
    }
    ctx->f[0] = FPU_MUL_S(g.ldf(dir + 0), ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(g.ldf(dir + 4), ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(g.ldf(dir + 8), ctx->f[3]);
    g.stf(dir + 0, ctx->f[0]);
    g.stf(dir + 4, ctx->f[1]);
    g.stf(dir + 8, ctx->f[2]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(out + i, g.ld32(dir + i));
    // t1 / t2: left by the 64-bit copy
    setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(dir + 4)) << 32 | g.ld32(dir));
    setReg(ctx, 10, g.ld32(dir + 8));
    ret(ctx, out);
}
} // namespace fn_001299e8

// ===== 0x129B70 UpdateTurnOnSpot_129B70 (was 00129b70_UpdateTurnOnSpot_129B70.cpp) =====
// 0x129B70 UpdateTurnOnSpot_129B70(self, f12 = dt): the turning-on-the-spot states of a character (+0x2BF8), turning
// its
// wanted facing +0x2C00 (from its facing GetPart30_13C3C0, the stick direction GetFlatDirection_1299E8 and its right
// GetPart10_13C350). The angle between two directions is acos of their clamped dot product, negative where the
// second is to the left. In mode 3 (+0x28A4, unless +0x2840 is set with +0x28A0 = 2) it turns toward +0x2890 at
// +0x278C per second (state 1), or snaps to it within 5 degrees. Otherwise: state 0, with the stick held (+0x2AA8's
// +0x78 = 0) over 15 degrees away, starts a turn: 2 / 3 (right / left) under 90 degrees, else a quick turn 4 / 5
// keeping the start facing +0x2C10 and stick +0x2C20; states 2 / 3 turn at +0x278C per second while +0x2BF0, to 6
// within 5 degrees or past 90; 4 / 5 turn by the angle +0x2BFC times the animation's progress (+0xB7C / +0xB84),
// to 6 (facing +0x2C20) when done; 1 and 6 go back to 0 (clearing +0x2BFC, +0x2C10, +0x2C20) once +0x2BF0 is 0.
// +0x2BF4 keeps +0x2BF0; the entries named +0x2994 / +0x299C of +0x360 get -1 / 1 / 0 for states 4 / 5 and 2 / 3
// (SetEntryValueByName_1A00B8).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never
// ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00129b70 {
PS2X_DECOMP(0x129B70, UpdateTurnOnSpot_129B70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    const uint32_t facing = frame.at(0), stick = frame.at(0x10), right = frame.at(0x20);
    const uint32_t from = frame.at(0x30), to = frame.at(0x40), side = frame.at(0x50);
    const uint32_t entries = self + 0x360;
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto dot3 = [&](uint32_t a, uint32_t b) {
        const float x = FPU_MUL_S(g.ldf(a), g.ldf(b)), y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
        return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    // the angle from `from` to `to` (acos of the dot clamped to -1..1 through the slots -1, dot, 1 at `slots`),
    // negative where `to` is on the far side of `side`
    auto angleBetween = [&](uint32_t slots) {
        const float d = dot3(from, to);
        g.stf(slots, -1.0f);
        g.stf(slots + 4, d);
        g.stf(slots + 8, 1.0f);
        const uint32_t low = setCC(ctx, FPU_C_LT_S(-1.0f, d)) ? slots + 4 : slots;
        const uint32_t pick = setCC(ctx, FPU_C_LT_S(g.ldf(low), 1.0f)) ? low : slots + 8;
        ctx->f[12] = g.ldf(pick);
        call(rdram, ctx, runtime, 0x26CC80u, {});
        float angle = ctx->f[0];
        if (setCC(ctx, FPU_C_LT_S(dot3(to, side), 0.0f)))
            angle = FPU_NEG_S(angle);
        return angle;
    };
    // `to` turned by `angle` about the vertical into side (y = 0), then into from and +0x2C00
    auto turn = [&](float angle, int lo1, int hi1, int lo2, int hi2) {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u, {});
        const float c = ctx->f[0];
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C590u, {});
        const float s = ctx->f[0];
        const float x = g.ldf(to), z = g.ldf(to + 8);
        g.stf(side + 4, 0.0f);
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(z, c), FPU_MUL_S(x, s)));
        g.stf(side, FPU_ADD_S(FPU_MUL_S(x, c), FPU_MUL_S(z, s)));
        copy3(from, side, lo1, hi1);
        copy3(self + 0x2C00, from, lo2, hi2);
    };
    auto setState = [&](uint32_t state) { g.st32(self + 0x2BF8, state); };
    const float kSnap = asFloat(0x3DB2B8C2u), kQuarter = asFloat(0x3FC90FDBu); // 5 degrees, pi / 2

    copy3(facing, call(rdram, ctx, runtime, 0x13C3C0u, {self + 0x40}), 3, 6);
    call(rdram, ctx, runtime, 0x1299E8u, {stick, self});
    copy3(right, call(rdram, ctx, runtime, 0x13C350u, {self + 0x40}), 3, 5);
    copy3(self + 0x2C00, facing, 8, 2);

    if (g.ld32(self + 0x28A4) == 3)
    {
        const bool held = g.ld32(self + 0x2840) != 0 && g.ld32(self + 0x28A0) == 2;
        if (!held)
        {
            // mode 3: turn toward +0x2890
            copy3(from, facing, 6, 7);
            setState(1);
            copy3(to, self + 0x2890, 4, 5);
            copy3(side, right, 8, 4);
            const float angle = angleBetween(frame.at(0x60));
            const float size = FPU_ABS_S(angle);
            g.stf(self + 0x2BFC, angle);
            g.stf(frame.at(0x70), size);
            if (setCC(ctx, FPU_C_LT_S(size, kSnap)))
            {
                copy3(from, self + 0x2890, 7, 8);
                copy3(self + 0x2C00, from, 4, 5);
                g.stf(self + 0x2BFC, 0.0f);
            }
            else
            {
                const uint32_t stepAt = frame.at(0x6C);
                g.stf(stepAt, FPU_MUL_S(g.ldf(self + 0x278C), dt));
                float step = setCC(ctx, FPU_C_LT_S(size, g.ldf(stepAt))) ? g.ldf(frame.at(0x70)) : g.ldf(stepAt);
                g.stf(stepAt, step);
                if (setCC(ctx, FPU_C_LT_S(angle, 0.0f)))
                {
                    step = FPU_NEG_S(step);
                    g.stf(stepAt, step);
                }
                copy3(to, facing, 8, 2);
                turn(g.ldf(stepAt), 5, 6, 2, 3);
            }
        }
    }
    else
    {
        switch (g.ld32(self + 0x2BF8)) // the jump table at 0x68C9E0
        {
        case 0: // still: start a turn toward the stick
            if (setCC(ctx, FPU_C_EQ_S(g.ldf(g.ld32(self + 0x2AA8) + 0x78), 0.0f)))
            {
                copy3(from, facing, 6, 7);
                copy3(to, stick, 3, 4);
                copy3(side, right, 7, 8);
                const float angle = angleBetween(frame.at(0x74));
                const float size = FPU_ABS_S(angle);
                g.stf(self + 0x2BFC, angle);
                if (setCC(ctx, FPU_C_LT_S(asFloat(0x3E860A92u), size))) // 15 degrees
                {
                    if (setCC(ctx, FPU_C_LT_S(size, kQuarter)))
                        setState(setCC(ctx, FPU_C_LT_S(0.0f, angle)) ? 2 : 3);
                    else
                    {
                        // a quick turn: from this facing, toward this stick
                        copy3(self + 0x2C10, facing, 6, 7);
                        copy3(self + 0x2C20, stick, 3, 4);
                        setState(setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0x2BFC))) ? 4 : 5);
                    }
                }
            }
            break;
        case 2:
        case 3: // turning toward the stick
            if (g.ld32(self + 0x2BF0) != 0)
            {
                copy3(from, facing, 7, 8);
                copy3(to, stick, 4, 5);
                copy3(side, right, 8, 4);
                const float angle = angleBetween(frame.at(0x80));
                const float size = FPU_ABS_S(angle);
                g.stf(self + 0x2BFC, angle);
                g.stf(frame.at(0x90), size);
                if (setCC(ctx, FPU_C_LT_S(size, kSnap)))
                {
                    copy3(self + 0x2C00, stick, 7, 8);
                    setState(6);
                }
                else if (setCC(ctx, FPU_C_LT_S(kQuarter, size)))
                    setState(6);
                else
                {
                    const uint32_t stepAt = frame.at(0x8C);
                    g.stf(stepAt, FPU_MUL_S(g.ldf(self + 0x278C), dt));
                    float step = setCC(ctx, FPU_C_LT_S(size, g.ldf(stepAt))) ? g.ldf(frame.at(0x90)) : g.ldf(stepAt);
                    if (setCC(ctx, FPU_C_LT_S(angle, 0.0f)))
                        step = FPU_NEG_S(step);
                    copy3(to, facing, 5, 6);
                    turn(step, 3, 4, 7, 8);
                    setState(setCC(ctx, FPU_C_LT_S(0.0f, step)) ? 2 : 3);
                }
            }
            break;
        case 4:
        case 5: // a quick turn, as far as the animation has gone
            if (g.ld32(self + 0x2BF0) != 0)
            {
                const float progress = FPU_DIV_S(g.ldf(entries + 0x81C), g.ldf(entries + 0x824));
                copy3(to, self + 0x2C10, 5, 6);
                turn(FPU_MUL_S(g.ldf(self + 0x2BFC), progress), 2, 3, 6, 7);
                if (setCC(ctx, FPU_C_LE_S(1.0f, progress)))
                {
                    setState(6);
                    copy3(self + 0x2C00, self + 0x2C20, 3, 4);
                }
            }
            break;
        case 1:
        case 6: // done: back to still once +0x2BF0 is 0
            if (g.ld32(self + 0x2BF0) == 0)
            {
                setState(0);
                for (uint32_t o : {0x2C14u, 0x2C18u, 0x2C10u, 0x2C24u, 0x2C28u, 0x2C20u, 0x2BFCu})
                    g.st32(self + o, 0);
            }
            break;
        default:
            break;
        }
    }

    // the turn animations' weights
    g.st32(self + 0x2BF4, g.ld32(self + 0x2BF0));
    uint32_t state = g.ld32(self + 0x2BF8);
    ctx->f[12] = state == 4 ? -1.0f : state == 5 ? 1.0f : 0.0f;
    call(rdram, ctx, runtime, 0x1A00B8u, {entries, self + 0x2994});
    state = g.ld32(self + 0x2BF8);
    ctx->f[12] = state == 2 ? -1.0f : state == 3 ? 1.0f : 0.0f;
    call(rdram, ctx, runtime, 0x1A00B8u, {entries, self + 0x299C});
    retVoid(ctx);
}
} // namespace fn_00129b70

// ===== 0x12A490 UpdatePlayer_12A490 (was 0012a490_UpdatePlayer_12A490.cpp) =====
// 0x12A490 UpdatePlayer_12A490(self, f12 = dt): the player's update. The flashlight model +0xC40 (its node +0x54's
// tree:
// root float 0 through SetTreeFloat54_2A9D58, then its +4 gets 1 or 0.1 by the control +0x84's method +0x90); the
// turn on the spot (UpdateTurnOnSpot_129B70) and the body update (UpdatePlayer_121458). With a leash +0x2AA0 above 0,
// a focus (Addr6F8948_1D8030's +0x14) further away than the leash clears +0xC1C / +0xF04, sets +0x2CD8 and steps the
// body (NextStep_1269C0). +0x2C68 sets the body's flag 0x1C8. The distance moved since +0x2A80 goes to +0x2A90.
// Sixteen input flags (on where the input +0x2AA8's +0x50 values pass 0.5, only while +0xC1C is above 0; the first
// copied to the third and fourth while the counter +0x2D88, reset to 3 by the body's +0xC7C, counts down) are set
// by name into +0x360 (GetOrAddNamedSlot1_19FF28) with the other values, plus eight "pressed now" flags (on where
// the flag is off now but was 1 last time) and the control's method +0xE8, then kept at +0x2A24. While the control's
// method +0xB4 says so, the timer +0x2BE8 runs down to 0 and, when it or +0x2BEC lets go, +0xC1C becomes the body's
// +0xBD8 times +0x2BD4 (releasing the handle +0x2D50 through NotifyAndRelease_1FF460). +0x2D20 rebuilds +0x10 from
// its +0x30 scales of the body's right, up and facing. When the state +0x2850 goes from 0 / 1 to 2 / 3, +0x350
// takes the body's position (CallOnMain3_10F1F0) and the handle *0x6B4668 is told it, with the +0x27B4 entry of
// the current level (GetGlobal_1A47B0's +0x474).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s
// does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012a490 {
PS2X_DECOMP(0x12A490, UpdatePlayer_12A490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1E0);
    const uint32_t body = self + 0x40, control = self + 0x84, entries = self + 0x360, state = self + 0x2850;
    const uint32_t flags = frame.at(0x40);
    auto none = [&] { return g.ld32(0x701A70u); }; // the empty handle
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto lengthSquared = [&](uint32_t v) {
        const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    };
    auto scale3 = [&](uint32_t v, float by) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), by));
    };
    auto add3 = [&](uint32_t dst, uint32_t a, uint32_t b) {
        const float x = FPU_ADD_S(g.ldf(a), g.ldf(b)), y = FPU_ADD_S(g.ldf(a + 4), g.ldf(b + 4));
        const float z = FPU_ADD_S(g.ldf(a + 8), g.ldf(b + 8));
        g.stf(dst, x);
        g.stf(dst + 4, y);
        g.stf(dst + 8, z);
        return z;
    };
    // a method (offset, address) at vtable + slot, called on base + offset (base also in a1 unless told not to)
    auto method = [&](uint32_t vtable, uint32_t slot, uint32_t base, bool baseInA1 = true) {
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        if (baseInA1)
            setReg(ctx, 5, base);
        return call(rdram, ctx, runtime, fn, {base + delta});
    };
    auto setSlot = [&](uint32_t name, uint32_t value) {
        call(rdram, ctx, runtime, 0x19FF28u, {entries, name, value});
    };

    // the flashlight model
    const uint32_t model = g.ld32(self + 0xC40);
    if (model != 0)
    {
        const uint32_t node = g.ld32(model + 0x54);
        uint32_t tree = 0, root = 0;
        if (node != 0)
        {
            tree = g.ld32(node + 0x10);
            root = g.ld32(tree);
        }
        else
            tree = g.ld32(0x10); // the game reads through the missing node (address 0x10)
        const uint32_t fade = g.ld32(tree + 4);
        if (root != 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x2A9D58u, {root});
        }
        if (fade != 0)
        {
            const bool lit = method(g.ld32(self + 0x88), 0x90, control) != 0;
            ctx->f[12] = lit ? 1.0f : asFloat(0x3DCCCCCDu); // 0.1
            call(rdram, ctx, runtime, 0x2AE0E0u, {fade});
        }
    }

    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x129B70u, {self});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x121458u, {body});
    const uint32_t focus = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14);

    // too far from the focus: let go
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0x2AA0))) && focus != 0)
    {
        copy3(frame.at(0x10), call(rdram, ctx, runtime, 0x13C330u, {focus}), 3, 5);
        copy3(frame.at(0x20), call(rdram, ctx, runtime, 0x13C330u, {body}), 3, 4);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(frame.at(0x30) + o, FPU_SUB_S(g.ldf(frame.at(0x10) + o), g.ldf(frame.at(0x20) + o)));
        copy3(frame.at(0), frame.at(0x30), 7, 2);
        const float leash = g.ldf(self + 0x2AA0);
        if (setCC(ctx, FPU_C_LT_S(FPU_MUL_S(leash, leash), lengthSquared(frame.at(0)))))
        {
            g.stf(self + 0xC1C, 0.0f);
            g.st32(self + 0xF04, 0);
            g.st32(self + 0x2CD8, 1);
            setReg(ctx, 2, 1);
            call(rdram, ctx, runtime, 0x1269C0u, {body});
        }
    }
    if (g.ld32(self + 0x2C68) != 0)
    {
        call(rdram, ctx, runtime, 0x1019E0u, {body});
        g.st32(self + 0x2C68, 0);
    }

    // how far the body moved since last time
    const uint32_t position = frame.at(0);
    call(rdram, ctx, runtime, 0x13C308u, {body, position});
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(frame.at(0x20) + o, FPU_SUB_S(g.ldf(position + o), g.ldf(self + 0x2A80 + o)));
    copy3(frame.at(0x10), frame.at(0x20), 5, 6);
    g.stf(self + 0x2A90, FPU_SQRT_S(lengthSquared(frame.at(0x10))));
    copy3(self + 0x2A80, position, 3, 4);

    // the input flags
    g.st32(frame.at(0xE8), control);
    call(rdram, ctx, runtime, 0x3124F4u, {flags, 0, 0x40});
    // the slot names, as the game keeps their addresses on the stack
    static const uint16_t kNameAt[][2] = {
        {0x108, 0x2904}, {0x10C, 0x290C}, {0x110, 0x2914}, {0x114, 0x291C}, {0x118, 0x2924}, {0x11C, 0x292C},
        {0x120, 0x2934}, {0xD8, 0x293C}, {0xDC, 0x2944}, {0xE0, 0x294C}, {0xE4, 0x2954}, {0xEC, 0x295C},
        {0xF0, 0x2964}, {0xF4, 0x296C}, {0xF8, 0x2974}, {0xFC, 0x297C}, {0x100, 0x2984}, {0x104, 0x298C}};
    for (const auto &n : kNameAt)
        g.st32(frame.at(n[0]), self + n[1]);
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0xC1C))))
    {
        const uint32_t values = g.ld32(self + 0x2AA8) + 0x50;
        for (uint32_t i = 0; i < 16; ++i)
            g.st32(flags + i * 4, setCC(ctx, FPU_C_LT_S(0.5f, g.ldf(values + i * 4))) ? 1 : 0);
    }
    if (g.ld32(body + 0xC7C) != 0)
        g.st32(self + 0x2D88, 3);
    const int32_t hold = static_cast<int32_t>(g.ld32(self + 0x2D88));
    if (hold > 0)
    {
        g.st32(self + 0x2D88, hold - 1);
        g.st32(flags + 8, g.ld32(flags));
        g.st32(flags + 0xC, g.ld32(flags));
    }

    // the light timer
    setReg(ctx, 6, self + 0x2974);
    setReg(ctx, 7, self + 0x297C);
    if (method(g.ld32(self + 0x88), 0xB0, control) != 0)
    {
        const uint32_t zero = frame.at(0xD0), left = frame.at(0xD4);
        const float t = FPU_SUB_S(g.ldf(self + 0x2BE8), dt);
        g.stf(zero, 0.0f);
        g.stf(left, t);
        g.stf(self + 0x2BE8, g.ldf(setCC(ctx, FPU_C_LT_S(0.0f, t)) ? left : zero));
        const uint32_t busy = focus != 0 ? method(g.ld32(focus + 0x48), 0x80, focus + 0x44) : 0;
        const bool open = g.ld32(self + 0x2BEC) != 0 ||
                          (setCC(ctx, FPU_C_EQ_S(g.ldf(self + 0x2BE8), 0.0f)) && busy == 0);
        if (open)
        {
            if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0xC1C))))
            {
                g.st32(self + 0x2BC4, 0);
                g.stf(self + 0xC1C, FPU_MUL_S(g.ldf(body + 0xBD8), g.ldf(self + 0x2BD4)));
                const uint32_t handle = g.ld32(self + 0x2D50);
                if (handle != none() && g.ld32(handle) != 0)
                {
                    const uint32_t note = frame.at(0x20);
                    g.st32(note, handle);
                    g.st32(note + 4, 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {note});
                }
            }
            g.st32(self + 0x2BEC, 0);
        }
    }

    // everything by name into +0x360
    setSlot(self + 0x29A4, g.ld32(self + 0x2BC4));
    setSlot(self + 0x29AC, g.ld32(self + 0x2BC8));
    g.st32(self + 0x2A70, g.ld32(body + 0x1D8));
    setSlot(self + 0x28FC, g.ld32(flags + 0xC));
    static const uint8_t kHeld[] = {0x08, 0x00, 0x04, 0x28, 0x30, 0x34, 0x2C, 0x10}; // flags for 0x2904..0x293C
    for (uint32_t i = 0; i < 8; ++i)
        setSlot(g.ld32(frame.at(kNameAt[i][0])), g.ld32(flags + kHeld[i]));
    // pressed now: off this time, 1 last time (the flags kept at +0x2A24)
    static const uint8_t kPressed[] = {0x28, 0x0C, 0x08, 0x00, 0x04, 0x30, 0x34, 0x2C}; // for 0x2944..0x297C
    for (uint32_t i = 0; i < 8; ++i)
    {
        const uint32_t now = g.ld32(flags + kPressed[i]);
        setSlot(g.ld32(frame.at(kNameAt[8 + i][0])), now == 0 && g.ld32(self + 0x2A24 + kPressed[i]) == 1);
    }
    setSlot(g.ld32(frame.at(0x100)), 0);
    setReg(ctx, 6, control);
    const uint32_t extra = method(g.ld32(self + 0x88), 0xE8, control, false);
    setSlot(g.ld32(frame.at(0x104)), extra);
    // keep this time's flags (two by two, as the game copies them)
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        static const int kReg[] = {7, 2, 3, 4};
        for (uint32_t i = 0; i < 4; ++i)
        {
            const uint64_t pair = g.ldu64(flags + half + i * 8);
            setReg64(ctx, kReg[i], pair);
            g.stu64(self + 0x2A24 + half + i * 8, pair);
        }
    }
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(body + 0x40)});

    // +0x2D20: +0x10 from its scales of the body's right, up and facing
    const uint32_t scales = g.ld32(self + 0x2D20);
    if (scales != 0)
    {
        const uint32_t k = frame.at(0x20), right = frame.at(0x30), up = frame.at(0x80), facing = frame.at(0x90);
        copy3(k, scales + 0x30, 5, 6);
        copy3(right, call(rdram, ctx, runtime, 0x13C350u, {body}), 4, 5);
        scale3(right, g.ldf(k));
        copy3(up, call(rdram, ctx, runtime, 0x13C388u, {body}), 3, 4);
        scale3(up, g.ldf(k + 4));
        copy3(facing, call(rdram, ctx, runtime, 0x13C3C0u, {body}), 7, 3);
        scale3(facing, g.ldf(k + 8));
        add3(frame.at(0xC0), right, up);
        copy3(frame.at(0xB0), frame.at(0xC0), 6, 7);
        ctx->f[0] = add3(frame.at(0xC0), frame.at(0xB0), facing);
        copy3(frame.at(0xA0), frame.at(0xC0), 4, 5);
        copy3(k, frame.at(0xA0), 2, 3);
        copy3(self + 0x10, k, 6, 7);
    }

    // the state: from 0 / 1 into 2 / 3
    const uint32_t now = g.ld32(state);
    const uint32_t before = g.ld32(state + 4);
    g.st32(state + 4, now);
    if (!(before < 2 && now - 2 < 2))
    {
        ret(ctx, now);
        return;
    }
    const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {body});
    call(rdram, ctx, runtime, 0x10F1F0u, {self + 0x350, g.ld32(self + 0x2D68), where});
    copy3(frame.at(0x80), call(rdram, ctx, runtime, 0x13C330u, {body}), 4, 5);
    copy3(frame.at(0x20), frame.at(0x80), 2, 3);
    const uint32_t level = g.ld32(call(rdram, ctx, runtime, 0x1A47B0u, {}) + 0x474);
    const uint32_t handle = g.ld32(0x6B4668u);
    const float value = g.ldf(self + 0x27B4 + level * 4);
    g.stf(frame.at(0x30), value);
    ctx->f[0] = value;
    if (handle == none())
    {
        ret(ctx, handle);
        return;
    }
    if (g.ld32(handle) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t note = frame.at(0x80);
    g.st32(note, handle);
    g.st32(note + 4, frame.at(0x20));
    call(rdram, ctx, runtime, 0x1FF460u, {note});
    retVoid(ctx);
}
} // namespace fn_0012a490

// ===== 0x12AEB8 TakeDamage_12AEB8 (was 0012aeb8_TakeDamage_12AEB8.cpp) =====
// 0x12AEB8 TakeDamage_12AEB8(enemy, damage): while alive (+0xC1C above 0) the damage, times +0x2D58 (then
// reset to 1), is taken (Burn_1268F8 (0x1268F8)); with stages left (+0x2BE0) and none taken yet (+0x2BE4) it is
// capped
// so the health stays at +0x2BD0 of the maximum (+0xC18), at the rate +0xFA0. At 0 health +0x284C = 0 and
// ClearBlock_194D28 (0x194D28)(+0x2AA8). A blood amount +0x28C0 is sent with the position through the reference at
// 0x6B4668 (func_1FF460 (0x1FF460)); +0x2BCC sets +0x2BC8. Below the stage ratio: with a stage running (+0x2BC4) its
// time +0x2BE8 grows by +0x2BDC; otherwise +0x2BE4 counts up and either the enemy dies (+0x2BC4 = 1, the death
// message
// +0xC30 when +0xC36 is above 0, +0xC1C = 0) or the next stage starts (+0x2BE0 counts down unless 11, +0x2BE8 =
// +0x2BD8,
// +0x2BEC = 0, the message +0x2D48). Once dead, the kill counter for the kind +0x2D80 (1 -> 2, 2 -> 0, 3 -> 1;
// GetFloat6BF9A0_17E428 (0x17E428), SetFloat6BF9A0_17E440 (0x17E440)) goes up by one and +0x2D80 = 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012aeb8 {
PS2X_DECOMP(0x12AEB8, TakeDamage_12AEB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enemy = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const float zero = 0.0f;
    ctx->f[0] = zero;
    if (!setCC(ctx, FPU_C_OLT_S(zero, g.ldf(enemy + 0xC1C))))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t body = enemy + 0x40;
    float damage = FPU_MUL_S(ctx->f[12], g.ldf(enemy + 0x2D58));
    g.stf(enemy + 0x2D58, 1.0f);
    if (g.ld32(enemy + 0x2BE4) == 0 && g.ld32(enemy + 0x2BE0) != 0)
    {
        const float health = g.ldf(enemy + 0xC1C), rate = g.ldf(enemy + 0xFA0);
        const float floor = FPU_MUL_S(g.ldf(enemy + 0x2BD0), g.ldf(enemy + 0xC18));
        if (setCC(ctx, FPU_C_OLT_S(FPU_SUB_S(health, FPU_MUL_S(damage, rate)), floor)))
        {
            if (rate == 0.0f)
                ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
            damage = FPU_DIV_S(FPU_SUB_S(health, floor), rate);
        }
    }
    ctx->f[12] = damage;
    call(rdram, ctx, runtime, 0x1268F8u, {body});
    if (setCC(ctx, FPU_C_OLE_S(g.ldf(enemy + 0xC1C), zero)))
    {
        g.st32(enemy + 0x284C, 0);
        call(rdram, ctx, runtime, 0x194D28u, {g.ld32(enemy + 0x2AA8)});
    }
    if (setCC(ctx, FPU_C_OLT_S(zero, g.ldf(enemy + 0x28C0))))
    {
        const uint32_t blood = frame.at(0), pair = frame.at(0x20);
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {body});
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(pair + i, g.ld32(pos + i));
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(blood + i, g.ld32(pair + i));
        g.stf(blood + 0x10, g.ldf(enemy + 0x28C0));
        const uint32_t ref = g.ld32(0x6B4668u);
        if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
        {
            g.st32(pair, ref);
            g.st32(pair + 4, blood);
            // a1 / a2: left by the copies
            setReg(ctx, 5, g.ld32(blood + 8));
            setReg(ctx, 6, g.ld32(blood + 8));
            call(rdram, ctx, runtime, 0x1FF460u, {pair});
        }
    }
    if (g.ld32(enemy + 0x2BCC) != 0)
        g.st32(enemy + 0x2BC8, 1);
    const float maxHealth = g.ldf(enemy + 0xC18);
    if (maxHealth == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    const float ratio = FPU_DIV_S(g.ldf(enemy + 0xC1C), maxHealth);
    if (setCC(ctx, FPU_C_OLE_S(ratio, g.ldf(enemy + 0x2BD0))))
    {
        const uint32_t message = frame.at(0);
        if (g.ld32(enemy + 0x2BC4) != 0)
            g.stf(enemy + 0x2BE8, FPU_ADD_S(g.ldf(enemy + 0x2BE8), g.ldf(enemy + 0x2BDC)));
        else
        {
            g.st32(enemy + 0x2BE4, g.ld32(enemy + 0x2BE4) + 1);
            const uint32_t stage = g.ld32(enemy + 0x2BE0);
            if (stage == 0)
            {
                // no stage left: dies
                g.st32(enemy + 0x2BC4, 1);
                if (setCC(ctx, FPU_C_OLT_S(zero, g.ldf(enemy + 0xC1C))) &&
                    static_cast<int16_t>(g.ld16(enemy + 0xC36)) > 0)
                {
                    const uint32_t ref = g.ld32(enemy + 0xC30);
                    g.st32(message, ref);
                    g.st32(message + 4, enemy);
                    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
                        call(rdram, ctx, runtime, 0x1FF460u, {message});
                }
                g.st32(enemy + 0xC1C, 0);
            }
            else
            {
                if (stage != 11)
                    g.st32(enemy + 0x2BE0, stage - 1);
                g.st32(enemy + 0x2BC4, 1);
                g.stf(enemy + 0x2BE8, g.ldf(enemy + 0x2BD8));
                g.st32(enemy + 0x2BEC, 0);
                const uint32_t ref = g.ld32(enemy + 0x2D48);
                if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
                {
                    g.st32(message, ref);
                    g.st32(message + 4, 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {message});
                }
            }
        }
    }
    ctx->f[0] = zero;
    if (!setCC(ctx, FPU_C_OLE_S(g.ldf(enemy + 0xC1C), zero)))
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t kind = g.ld32(enemy + 0x2D80);
    uint32_t counter = 0x12; // none
    if (kind == 1)
        counter = 2;
    else if (kind == 2)
        counter = 0;
    else if (kind == 3)
        counter = 1;
    uint32_t v0 = 0;
    if (counter != 0x12)
    {
        call(rdram, ctx, runtime, 0x17E428u, {counter});
        ctx->f[12] = FPU_CVT_S_W(cvtWS(ctx->f[0]) + 1);
        v0 = call(rdram, ctx, runtime, 0x17E440u, {counter});
    }
    g.st32(enemy + 0x2D80, 0);
    ret(ctx, v0);
}
} // namespace fn_0012aeb8

// ===== 0x12B1C8 Update_12B1C8 (was 0012b1c8_Update_12B1C8.cpp) =====
// 0x12B1C8 Update_12B1C8(enemy): the effect of +0xC40 (its +0x54->+0x24) is updated with func_2AD0B8
// (0x2AD0B8)(.., 1); without +0x2D7C, func_13BBC0 (0x13BBC0)(body, +0x104, 1). With no time scale (+0xC1C == 0) it
// idles:
// func_126A20 (0x126A20)(body, 3), func_1242C0 (0x1242C0)(body, 0x68CA08), func_123480 (0x123480)(body, 1, 0) and
// UpdateMotion_101008 (0x101008)(body, 0). Otherwise func_188410 (0x188410)(enemy), a pending animation +0x2D24 is
// started once (func_101A20 (0x101A20), func_101A60 (0x101A60), +0x2D20), the body's method +0x74/+0x38 (+0x2C80)
// runs
// when the player's target is nearer than the two radii (func_125D68 (0x125D68)) together, and func_1269C0
// (0x1269C0)(body).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012b1c8 {
PS2X_DECOMP(0x12B1C8, Update_12B1C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enemy = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t a = frame.at(0), b = frame.at(0x10), d = frame.at(0x20);
    const uint32_t holder = g.ld32(enemy + 0xC40);
    if (holder != 0)
    {
        const uint32_t part = g.ld32(holder + 0x54);
        const uint32_t fx = g.ld32(part + 0x24);
        if (fx != 0)
            call(rdram, ctx, runtime, 0x2AD0B8u, {fx, part, 1});
    }
    const uint32_t body = enemy + 0x40;
    if (g.ld32(enemy + 0x2D7C) == 0)
        call(rdram, ctx, runtime, 0x13BBC0u, {body, g.ld32(body + 0xC4), 1});
    const float zero = 0.0f;
    ctx->f[0] = g.ldf(enemy + 0xC1C);
    setReg(ctx, 5, 3); // a1: set in the branch's delay slot
    if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], zero)))
    {
        call(rdram, ctx, runtime, 0x126A20u, {body, 3});
        call(rdram, ctx, runtime, 0x1242C0u, {body, 0x68CA08u});
        ctx->f[12] = zero;
        call(rdram, ctx, runtime, 0x123480u, {body, 1});
        ctx->f[12] = zero;
        (static_cast<void>(call(rdram, ctx, runtime, 0x101008u, {body})), retVoid(ctx));
        return;
    }
    call(rdram, ctx, runtime, 0x188410u, {enemy});
    if (g.ld32(enemy + 0x2D20) == 0 && static_cast<int32_t>(g.ld32(enemy + 0x2D24)) >= 0)
    {
        const uint32_t anim = call(rdram, ctx, runtime, 0x101A20u, {body, g.ld32(enemy + 0x2D24)});
        g.st32(enemy + 0x2D20, call(rdram, ctx, runtime, 0x101A60u, {body, anim}));
    }
    const uint32_t player = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t target = player != 0 ? g.ld32(player + 0x14) : 0;
    if (target != 0)
    {
        call(rdram, ctx, runtime, 0x125D68u, {target});
        float reach = ctx->f[0];
        call(rdram, ctx, runtime, 0x125D68u, {body});
        const float reach2 = ctx->f[0];
        uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {target});
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(a + i, g.ld32(pos + i));
        setReg(ctx, 5, g.ld32(a + 8)); // a1: left by the copy
        pos = call(rdram, ctx, runtime, 0x13C330u, {body});
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(b + i, g.ld32(pos + i));
        ctx->f[1] = FPU_SUB_S(g.ldf(b + 0), g.ldf(a + 0));
        ctx->f[2] = FPU_SUB_S(g.ldf(b + 4), g.ldf(a + 4));
        ctx->f[0] = FPU_SUB_S(g.ldf(b + 8), g.ldf(a + 8));
        ctx->f[3] = g.ldf(a + 8);
        ctx->f[4] = g.ldf(a + 4);
        for (const uint32_t to : {frame.at(0x30), d})
        {
            g.stf(to + 0, ctx->f[1]);
            g.stf(to + 4, ctx->f[2]);
            g.stf(to + 8, ctx->f[0]);
        }
        // a3 / v0: left by the 64-bit copy
        setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(d + 4)) << 32 | g.ld32(d));
        setReg(ctx, 2, g.ld32(d + 8));
        ctx->f[0] = FPU_MUL_S(g.ldf(d + 0), g.ldf(d + 0));
        ctx->f[2] = FPU_MUL_S(g.ldf(d + 4), g.ldf(d + 4));
        ctx->f[1] = FPU_MUL_S(g.ldf(d + 8), g.ldf(d + 8));
        ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
        ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
        ctx->f[0] = FPU_SQRT_S(ctx->f[0]);
        reach = FPU_ADD_S(reach, reach2);
        setReg(ctx, 5, enemy + 0x2C80); // a1: set in the branch's delay slot
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], reach)))
        {
            const uint32_t vtable = g.ld32(body + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
            const uint32_t method = g.ld32(vtable + 0x3C);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {body + delta, enemy + 0x2C80});
        }
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1269C0u, {body})), retVoid(ctx));
}
} // namespace fn_0012b1c8

// ===== 0x12B3F0 FadeByDistance_12B3F0 (was 0012b3f0_FadeByDistance_12B3F0.cpp) =====
// 0x12B3F0 FadeByDistance_12B3F0(obj, eye): the alpha (+0x2D2C, sent with func_1DD808 (0x1DD808)(+0x104, ..) when it
// changes) is 255, unless eye is no more than 0.5 below obj (func_13C330 (0x13C330)(obj + 0x40)) and at most +0x2D34
// above it, and nearer on the ground than +0x2D3C: then it goes from +0x2D30 at the distance +0x2D38 up to 255, kept
// within 0..255. Both y values are zeroed on the way, as the game does.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012b3f0 {
PS2X_DECOMP(0x12B3F0, FadeByDistance_12B3F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), eye = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t at = frame.at(0);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj + 0x40});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(at + i, g.ld32(pos + i));
    setReg(ctx, 4, g.ld32(at + 8)); // a0: left by the copy
    int32_t alpha = 0xFF;
    ctx->f[2] = -0.5f;
    ctx->f[0] = g.ldf(eye + 4);
    ctx->f[1] = FPU_SUB_S(ctx->f[0], g.ldf(at + 4));
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[2], ctx->f[1])))
    {
        ctx->f[0] = g.ldf(obj + 0x2D34);
        if (setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0])))
        {
            g.st32(at + 4, 0);
            g.st32(eye + 4, 0);
            ctx->f[3] = g.ldf(eye + 0);
            ctx->f[2] = g.ldf(eye + 8);
            ctx->f[0] = FPU_SUB_S(g.ldf(at + 0), ctx->f[3]);
            ctx->f[1] = FPU_SUB_S(g.ldf(at + 8), ctx->f[2]);
            ctx->f[2] = g.ldf(at + 4);
            g.stf(at + 0, ctx->f[0]);
            g.stf(at + 8, ctx->f[1]);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
            ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
            ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
            ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
            ctx->f[3] = FPU_SQRT_S(ctx->f[0]);
            ctx->f[1] = g.ldf(obj + 0x2D3C);
            if (setCC(ctx, FPU_C_OLT_S(ctx->f[3], ctx->f[1])))
            {
                ctx->f[0] = g.ldf(obj + 0x2D38);
                ctx->f[4] = 1.0f;
                ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
                ctx->f[0] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
                if (ctx->f[1] == 0.0f)
                    ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
                ctx->f[3] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
                if (setCC(ctx, FPU_C_OLT_S(ctx->f[4], ctx->f[3])))
                    ctx->f[3] = ctx->f[4];
                else if (setCC(ctx, FPU_C_OLT_S(ctx->f[3], ctx->f[2])))
                    ctx->f[3] = ctx->f[2];
                ctx->f[0] = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(obj + 0x2D30)));
                ctx->f[1] = 255.0f;
                ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
                ctx->f[1] = FPU_MUL_S(ctx->f[3], ctx->f[1]);
                ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
                alpha = cvtWS(ctx->f[1]);
                ctx->f[0] = asFloat(static_cast<uint32_t>(alpha));
                if (alpha >= 0x100)
                    alpha = 0xFF;
                else if (alpha < 0)
                    alpha = 0;
            }
        }
    }
    const uint32_t was = g.ld32(obj + 0x2D2C);
    if (static_cast<uint32_t>(alpha) == was)
    {
        ret(ctx, was);
        return;
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x1DD808u, {g.ld32(obj + 0x104), static_cast<uint32_t>(alpha)});
    g.st32(obj + 0x2D2C, static_cast<uint32_t>(alpha));
    ret(ctx, v0);
}
} // namespace fn_0012b3f0

// ===== 0x12B580 StaticInit_12B580 (was 0012b580_StaticInit_12B580.cpp) =====
// 0x12B580 StaticInit_12B580(initialize, priority): the file's static setup, only for priority 0xFFFF:
// initialize -> the member at 0x6B4668 set up (func_1FEF98 (0x1FEF98)), *0x6B4670 = func_1FC9A8 (0x1FC9A8)(the
// name 0x68CED0) and func_1FE1A8 (0x1FE1A8)(0x6B4678, the name, 0x12B630, 11664); otherwise undone
// (func_1FD730 (0x1FD730)(0x6B4678, 2), func_1FEFB0 (0x1FEFB0)(0x6B4668, 2))
#include "ps2x_decomp.h"
namespace fn_0012b580 {
PS2X_DECOMP(0x12B580, StaticInit_12B580, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (arg(ctx, 1) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6B4668u});
        g.st32(0x6B4670u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68CED0u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4678u, 0x68CED0u, 0x12B630u, 11664});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B4678u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6B4668u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0012b580

// ===== 0x12B610 CallMemset_12B610 (was 0012b610_CallMemset_12B610.cpp) =====
// 0x12B610 CallMemset_12B610(): memset (0x3124F4)(a0 as it came, 0, 48); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0012b610 {
PS2X_DECOMP(0x12B610, CallMemset_12B610, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 48u);
    call(rdram, ctx, runtime, 0x3124F4u);
    retVoid(ctx);
}
} // namespace fn_0012b610

// ===== 0x12B630 New127718_12B630 (was 0012b630_New127718_12B630.cpp) =====
// 0x12B630 New127718_12B630(owner): allocates 0x2D90 bytes (func_2023C0 (0x2023C0)(0x2D90, 2)),
// constructs it with func_127718 (0x127718)(it, owner) and returns a pointer to its base part (+0x44), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0012b630 {
PS2X_DECOMP(0x12B630, New127718_12B630, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x2D90, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x127718u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x44u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0012b630

// ===== 0x12B678 Return2_12B678 (was 0012b678_Return2_12B678.cpp) =====
// 0x12B678 Return2_12B678(): returns 2 (a stub).
#include "ps2x_decomp.h"
namespace fn_0012b678 {
PS2X_DECOMP(0x12B678, Return2_12B678, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 2);
}
} // namespace fn_0012b678

// ===== 0x12B680 IsBusy_12B680 (was 0012b680_IsBusy_12B680.cpp) =====
// 0x12B680 IsBusy_12B680(obj): 1 when the virtual method at obj->+0x88 +0xB4 (on obj + 0x84) says so or
// obj->+0xD18 is set; else 0
#include "ps2x_decomp.h"
namespace fn_0012b680 {
PS2X_DECOMP(0x12B680, IsBusy_12B680, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vtable = g.ld32(obj + 0x88);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 3, vtable);
    setReg(ctx, 5, obj + 0x84);
    const uint32_t r = call(rdram, ctx, runtime, method, {obj + 0x84 + delta, obj + 0x84});
    ret(ctx, (r != 0 || g.ld32(obj + 0xD18) != 0) ? 1u : 0u);
}
} // namespace fn_0012b680

// ===== 0x12B6E0 GetField2BC4_12B6E0 (was 0012b6e0_GetField2BC4_12B6E0.cpp) =====
// 0x12B6E0 GetField2BC4_12B6E0(obj): the word at +0x2BC4 of the object.
#include "ps2x_decomp.h"
namespace fn_0012b6e0 {
PS2X_DECOMP(0x12B6E0, GetField2BC4_12B6E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x2BC4));
}
} // namespace fn_0012b6e0

// ===== 0x12B6E8 GetField2BCC_12B6E8 (was 0012b6e8_GetField2BCC_12B6E8.cpp) =====
// 0x12B6E8 GetField2BCC_12B6E8(obj): the word at +0x2BCC of the object.
#include "ps2x_decomp.h"
namespace fn_0012b6e8 {
PS2X_DECOMP(0x12B6E8, GetField2BCC_12B6E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x2BCC));
}
} // namespace fn_0012b6e8

// ===== 0x12B6F0 GetVec2D00 (was 0012b6f0_GetVec2D00.cpp) =====
// 0x12B6F0 GetVec2D00(obj, p): copies the 12 bytes (3 floats) at obj+0x2D00 to p (any alignment).
#include "ps2x_decomp.h"
namespace fn_0012b6f0 {
PS2X_DECOMP(0x12B6F0, GetVec2D00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(obj + 0x2D00);
    const uint32_t t2 = g.ld32(obj + 0x2D08);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_0012b6f0

// ===== 0x12B718 IsStateAtLeast2_12B718 (was 0012b718_IsStateAtLeast2_12B718.cpp) =====
// 0x12B718 IsStateAtLeast2_12B718(obj): a method: 1 when the state +0x2850 is 2 or more (signed), else 0 (funcs2
// starts it 2 words early, a dead tail).
#include "ps2x_decomp.h"
namespace fn_0012b718 {
PS2X_DECOMP(0x12B718, IsStateAtLeast2_12B718, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, static_cast<int32_t>(g.ld32(arg(ctx, 0) + 0x2850)) >= 2 ? 1u : 0u);
}
} // namespace fn_0012b718

// ===== 0x12B730 GetPair2D6C_12B730 (was 0012b730_GetPair2D6C_12B730.cpp) =====
// 0x12B730 GetPair2D6C_12B730(obj, first, second): a method: *first = +0x2D6C, *second = +0x2D70 (funcs2 starts it 2
// words early, a dead tail). Leaves them in f0 and f1 as the game does.
#include "ps2x_decomp.h"
namespace fn_0012b730 {
PS2X_DECOMP(0x12B730, GetPair2D6C_12B730, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x2D6C);
    g.stf(arg(ctx, 1), ctx->f[0]);
    ctx->f[1] = g.ldf(obj + 0x2D70);
    g.stf(arg(ctx, 2), ctx->f[1]);
    retVoid(ctx);
}
} // namespace fn_0012b730

// ===== 0x12B748 Return1_12B748 (was 0012b748_Return1_12B748.cpp) =====
// 0x12B748 Return1_12B748(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_0012b748 {
PS2X_DECOMP(0x12B748, Return1_12B748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_0012b748

// ===== 0x12B750 Call1D8030Ex_12B750 (was 0012b750_Call1D8030Ex_12B750.cpp) =====
// 0x12B750 Call1D8030Ex_12B750(obj): res = 0x1D8030(), then obj->+0x28F0 = res->+0x14, then returns obj + 0x28CC
#include "ps2x_decomp.h"
namespace fn_0012b750 {
PS2X_DECOMP(0x12B750, Call1D8030Ex_12B750, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t res = call(rdram, ctx, runtime, 0x1D8030u);
    g.st32(obj + 0x28F0, g.ld32(res + 0x14));
    ret(ctx, obj + 0x28CC);
}
} // namespace fn_0012b750
