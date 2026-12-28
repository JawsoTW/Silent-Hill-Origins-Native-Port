// Hand-written game functions 0x12B780 to 0x136D18 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x12B780 ClearOut3_12B780
//   0x12B790 GetField2CF4_12B790
//   0x12B7A0 DoNothing_12B7A0
//   0x12B7A8 SetFlagByName_12B7A8
//   0x12B8E0 Call126838Unless2BC8
//   0x12B918 ClearFields_12B918
//   0x12B960 GetPosition2C00_12B960
//   0x12B9A0 GetVec2C00IfD50
//   0x12B9D0 GetFloat4COf2AA8
//   0x12B9E0 ReturnFloat1_12B9E0
//   0x12B9F0 Release_12B9F0
//   0x12BA50 UpdateBodyFlag_12BA50
//   0x12BA70 CallOnPart40_12BA70
//   0x12BA90 Refresh_12BA90
//   0x12BB30 Forward_12BB30
//   0x12BB50 Restart_12BB50
//   0x12BBA0 CallTwiceOnPart40_12BBA0
//   0x12BBD0 Shutdown_12BBD0
//   0x12BC40 Forward_12BC40
//   0x12BC60 SendPose_12BC60
//   0x12BCE0 CallDoNothing_12BCE0
//   0x12BD08 AttachBody_12BD08
//   0x12BD48 StaticConstructors_12BD48
//   0x12BD68 StaticDestructors_12BD68
//   0x12BD88 SetName_12BD88
//   0x12BE90 FileStatics_12BE90
//   0x12BF08 New12BF50_12BF08
//   0x12BF50 Construct_12BF50
//   0x12BFC0 SetVtables_12BFC0
//   0x12C028 Start_12C028
//   0x12C0C0 StaticConstructors_12C0C0
//   0x12C0E0 StaticDestructors_12C0E0
//   0x12C100 CopyVerts_12C100
//   0x12C250 RestoreVerts_12C250
//   0x12C3B0 ConstructPlayer_12C3B0
//   0x12D250 Destruct_12D250
//   0x12D9E8 ReadCharacterSettings_12D9E8
//   0x12E2A0 OnPlayerMessage_12E2A0
//   0x12F020 GetMove_12F020
//   0x12F140 UpdateStrafe_12F140
//   0x12F858 UpdateControlAxes_12F858
//   0x130028 PlaceSound_130028
//   0x1300F0 UpdatePlayerControls_1300F0
//   0x1314D8 SwapModel_1314D8
//   0x131680 PoseModel_131680
//   0x131810 AimThrow_131810
//   0x131BA0 Update_131BA0
//   0x131CE0 FaceOther_131CE0
//   0x131EF0 Update_131EF0
//   0x131FE8 Update_131FE8
//   0x132340 PickStickDirectionAnim
//   0x1324D8 PickTarget_1324D8
//   0x132890 UpdateLockOn_132890
//   0x133068 StepBlend_133068
//   0x133238 Flicker_133238
//   0x133440 AimAtTarget_133440
//   0x1335B8 OnAnimEvent_1335B8
//   0x133BB0 Reset_133BB0
//   0x133F08 LoadSettings_133F08
//   0x1342A8 PublishPlayerData_1342A8
//   0x134718 Footstep_134718
//   0x134C10 AimFlatAtTarget
//   0x134DB0 AimFlatAtTargetAndPose
//   0x134FC8 ReleaseHeld_134FC8
//   0x135150 GetPartEntries135150
//   0x135420 AimAngles_135420
//   0x1358F0 UpdateHeadLook_1358F0
//   0x135EA0 UpdateStamina_135EA0
//   0x136148 UpdateHeartbeat_136148
//   0x1364A0 UpdateLight_1364A0
//   0x1366F0 CameraCue_1366F0
//   0x1368A8 UpdateHoldState_1368A8
//   0x136A08 StaticInit_136A08
//   0x136CC8 New12C3B0_136CC8
//   0x136D18 IsHeld_136D18

// ===== 0x12B780 ClearOut3_12B780 (was 0012b780_ClearOut3_12B780.cpp) =====
// 0x12B780 ClearOut3_12B780(obj): zeroes the three words at obj (the second argument).
#include "ps2x_decomp.h"
namespace fn_0012b780 {
PS2X_DECOMP(0x12B780, ClearOut3_12B780, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    g.st32(obj, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 4, 0);
    retVoid(ctx);
}
} // namespace fn_0012b780

// ===== 0x12B790 GetField2CF4_12B790 (was 0012b790_GetField2CF4_12B790.cpp) =====
// 0x12B790 GetField2CF4_12B790(obj): the word at +0x2CF4 of the object.
#include "ps2x_decomp.h"
namespace fn_0012b790 {
PS2X_DECOMP(0x12B790, GetField2CF4_12B790, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x2CF4));
}
} // namespace fn_0012b790

// ===== 0x12B7A0 DoNothing_12B7A0 (was 0012b7a0_DoNothing_12B7A0.cpp) =====
// 0x12B7A0 DoNothing_12B7A0(): an empty method (funcs2 starts it 2 words early, a dead tail).
#include "ps2x_decomp.h"
namespace fn_0012b7a0 {
PS2X_DECOMP(0x12B7A0, DoNothing_12B7A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0012b7a0

// ===== 0x12B7A8 SetFlagByName_12B7A8 (was 0012b7a8_SetFlagByName_12B7A8.cpp) =====
// 0x12B7A8 SetFlagByName_12B7A8(obj, name, f12, f13, f14): func_124920 (0x124920)(obj + 0x40); then by the name
// (func_197160 (0x197160)): 0x68C968 (only when the method +0x84/+0x50 says yes) sets +0x2D14 = 1, 0x68C978 sets
// +0x2BCC =
// 1, 0x68C988 clears +0x2BC8 and +0x2BCC, 0x68C998 sets +0x2BEC = 1, and 0x68C9A8 sets the slot int(f13) (below 3;
// 0x1C
// bytes from +0x27DC) to whether f14 is not 0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012b7a8 {
PS2X_DECOMP(0x12B7A8, SetFlagByName_12B7A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const float slotF = ctx->f[13], on = ctx->f[14];
    call(rdram, ctx, runtime, 0x124920u, {obj + 0x40});
    const uint32_t self = obj + 0x84;
    const uint32_t vtable = g.ld32(self + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x50));
    const uint32_t method = g.ld32(vtable + 0x54);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {self + delta, self});
    if (reg(ctx, 2) != 0 && call(rdram, ctx, runtime, 0x197160u, {name, 0x68C968u}) != 0)
    {
        g.st32(obj + 0x2D14, 1);
        ret(ctx, 1);
        return;
    }
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68C978u}) != 0)
    {
        g.st32(obj + 0x2BCC, 1);
        ret(ctx, 1);
        return;
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x197160u, {name, 0x68C988u});
    if (v0 != 0)
    {
        g.st32(obj + 0x2BC8, 0);
        g.st32(obj + 0x2BCC, 0);
        ret(ctx, v0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68C998u}) != 0)
    {
        g.st32(obj + 0x2BEC, 1);
        ret(ctx, 1);
        return;
    }
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68C9A8u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = 0.0f;
    const int32_t slot = cvtWS(slotF);
    ctx->f[1] = asFloat(static_cast<uint32_t>(slot));
    const uint32_t value = setCC(ctx, FPU_C_EQ_S(on, ctx->f[0])) ? 0u : 1u;
    if (slot >= 3)
    {
        ret(ctx, 0x1C);
        return;
    }
    const uint32_t at = obj + static_cast<uint32_t>(slot) * 0x1C;
    g.st32(at + 0x27DC, value);
    ret(ctx, at);
}
} // namespace fn_0012b7a8

// ===== 0x12B8E0 Call126838Unless2BC8 (was 0012b8e0_Call126838Unless2BC8.cpp) =====
// 0x12B8E0 Call126838Unless2BC8(obj): obj->+0x2BC8 set: returns 0x68C9B8; else returns 0x126838(obj + 0x40)
#include "ps2x_decomp.h"
namespace fn_0012b8e0 {
PS2X_DECOMP(0x12B8E0, Call126838Unless2BC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x2BC8) != 0)
    {
        ret(ctx, 0x68C9B8u);
        return;
    }
    call(rdram, ctx, runtime, 0x126838u, {obj + 0x40});
    retVoid(ctx);
}
} // namespace fn_0012b8e0

// ===== 0x12B918 ClearFields_12B918 (was 0012b918_ClearFields_12B918.cpp) =====
// 0x12B918 ClearFields_12B918(obj): memset (0x3124F4)(obj + 0x2AAD, 0, 0x100), then obj->+0x2AAC (byte) = 0; returns
// what that returns
#include "ps2x_decomp.h"
namespace fn_0012b918 {
PS2X_DECOMP(0x12B918, ClearFields_12B918, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2AAD, 0, 0x100u});
    g.st8(obj + 0x2AAC, 0);
    retVoid(ctx);
}
} // namespace fn_0012b918

// ===== 0x12B960 GetPosition2C00_12B960 (was 0012b960_GetPosition2C00_12B960.cpp) =====
// 0x12B960 GetPosition2C00_12B960(obj, out): a method (vtables 0x68BA1C, 0x68CDAC, 0x68D3BC; funcs2 starts it 4 words
// early, a dead tail): copies the vector +0x2C00 to out, through a 12-byte copy on the stack as the game does.
#include "ps2x_decomp.h"
namespace fn_0012b960 {
PS2X_DECOMP(0x12B960, GetPosition2C00_12B960, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x10);
    const uint32_t tmp = frame.at(0);
    g.stu64(tmp, g.ldu64(obj + 0x2C00));
    g.st32(tmp + 8, g.ld32(obj + 0x2C08));
    const uint64_t first = g.ldu64(tmp);
    const uint32_t last = g.ld32(tmp + 8);
    g.stu64(out, first);
    g.st32(out + 8, last);
    setReg64(ctx, 2, first);
    setReg(ctx, 3, last);
    retVoid(ctx);
}
} // namespace fn_0012b960

// ===== 0x12B9A0 GetVec2C00IfD50 (was 0012b9a0_GetVec2C00IfD50.cpp) =====
// 0x12B9A0 GetVec2C00IfD50(obj, p): when obj+0xD50 is set, copies the 12 bytes at obj+0x2C00 to p (any alignment).
#include "ps2x_decomp.h"
namespace fn_0012b9a0 {
PS2X_DECOMP(0x12B9A0, GetVec2C00IfD50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    if (g.ld32(obj + 0xD50) == 0)
        return ret(ctx, 0);
    const uint64_t v = g.ldu64(obj + 0x2C00);
    const uint32_t w = g.ld32(obj + 0x2C08);
    g.stu64(p, v);
    g.st32(p + 8, w);
    setReg64(ctx, 2, v);
    retVoid(ctx);
}
} // namespace fn_0012b9a0

// ===== 0x12B9D0 GetFloat4COf2AA8 (was 0012b9d0_GetFloat4COf2AA8.cpp) =====
// 0x12B9D0 GetFloat4COf2AA8(obj): the float +0x4C of obj->+0x2AA8 (f0).
#include "ps2x_decomp.h"
namespace fn_0012b9d0 {
PS2X_DECOMP(0x12B9D0, GetFloat4COf2AA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x2AA8);
    ctx->f[0] = g.ldf(t1 + 0x4C);
    ret(ctx, t1);
}
} // namespace fn_0012b9d0

// ===== 0x12B9E0 ReturnFloat1_12B9E0 (was 0012b9e0_ReturnFloat1_12B9E0.cpp) =====
// 0x12B9E0 ReturnFloat1_12B9E0(): returns 1.0 in f0 (a stub).
#include "ps2x_decomp.h"
namespace fn_0012b9e0 {
PS2X_DECOMP(0x12B9E0, ReturnFloat1_12B9E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 1.0f;
    retVoid(ctx);
}
} // namespace fn_0012b9e0

// ===== 0x12B9F0 Release_12B9F0 (was 0012b9f0_Release_12B9F0.cpp) =====
// 0x12B9F0 Release_12B9F0(obj): Release_126B48 (0x126B48)(obj + 0x40), then func_19FF28 (0x19FF28)(obj + 0x360,
// obj + 0x29A4, 0) and the same for obj + 0x29AC
#include "ps2x_decomp.h"
namespace fn_0012b9f0 {
PS2X_DECOMP(0x12B9F0, Release_12B9F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x126B48u, {obj + 0x40});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x360, obj + 0x29A4, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x360, obj + 0x29AC, 0});
    retVoid(ctx);
}
} // namespace fn_0012b9f0

// ===== 0x12BA50 UpdateBodyFlag_12BA50 (was 0012ba50_UpdateBodyFlag_12BA50.cpp) =====
// 0x12BA50 UpdateBodyFlag_12BA50(obj): a method: UpdateFlag_126010 on the body +0x40 (funcs2 starts it 2 words early,
// a dead tail).
#include "ps2x_decomp.h"
namespace fn_0012ba50 {
PS2X_DECOMP(0x12BA50, UpdateBodyFlag_12BA50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x126010u, {arg(ctx, 0) + 0x40});
    retVoid(ctx);
}
} // namespace fn_0012ba50

// ===== 0x12BA70 CallOnPart40_12BA70 (was 0012ba70_CallOnPart40_12BA70.cpp) =====
// 0x12BA70 CallOnPart40_12BA70(obj, ...): func_123028 (0x123028)(obj + 0x40, ...); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0012ba70 {
PS2X_DECOMP(0x12BA70, CallOnPart40_12BA70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 4, arg(ctx, 0) + 0x40);
    call(rdram, ctx, runtime, 0x123028u);
    retVoid(ctx);
}
} // namespace fn_0012ba70

// ===== 0x12BA90 Refresh_12BA90 (was 0012ba90_Refresh_12BA90.cpp) =====
// 0x12BA90 Refresh_12BA90(obj): with m = obj + 0x40: func_126100 (0x126100)(m), +0x2BC8 = 0, +0x2BF0 = 1 when
// the name func_1A0860 (0x1A0860)(obj + 0x360) starts with the 4 bytes at 0x68CA00 (func_312DE0 (0x312DE0)), else 0;
// then unless m->+0xF54 is 3, func_1269C0 (0x1269C0)(m) when func_317258 (0x317258)(that name, 0x68CA08) is 0
#include "ps2x_decomp.h"
namespace fn_0012ba90 {
PS2X_DECOMP(0x12BA90, Refresh_12BA90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t m = obj + 0x40;
    call(rdram, ctx, runtime, 0x126100u, {m});
    g.st32(obj + 0x2BC8, 0);
    const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x360});
    g.st32(obj + 0x2BF0, call(rdram, ctx, runtime, 0x312DE0u, {name, 0x68CA00u, 4}) == 0 ? 1u : 0u);
    setReg(ctx, 2, g.ld32(m + 0xF54) ^ 3);
    if (g.ld32(m + 0xF54) == 3)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t name2 = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x360});
    if (call(rdram, ctx, runtime, 0x317258u, {name2, 0x68CA08u}) == 0)
        call(rdram, ctx, runtime, 0x1269C0u, {m});
    retVoid(ctx);
}
} // namespace fn_0012ba90

// ===== 0x12BB30 Forward_12BB30 (was 0012bb30_Forward_12BB30.cpp) =====
// 0x12BB30 Forward_12BB30(obj): returns func_124738 (0x124738)(obj + 0x40), its member there
#include "ps2x_decomp.h"
namespace fn_0012bb30 {
PS2X_DECOMP(0x12BB30, Forward_12BB30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 4) + 0x40);
    call(rdram, ctx, runtime, 0x124738u);
    retVoid(ctx);
}
} // namespace fn_0012bb30

// ===== 0x12BB50 Restart_12BB50 (was 0012bb50_Restart_12BB50.cpp) =====
// 0x12BB50 Restart_12BB50(obj): when the float at obj + 0xC1C is 0 or less, obj->+0xF04 = obj->+0xF00 = 0;
// then func_126A28 (0x126A28)(obj + 0x40, 1) and returns func_1019F0 (0x1019F0)(obj + 0x40)
#include "ps2x_decomp.h"
namespace fn_0012bb50 {
PS2X_DECOMP(0x12BB50, Restart_12BB50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 0.0f;
    ctx->f[0] = g.ldf(obj + 0xC1C);
    if (setCC(ctx, ctx->f[0] <= ctx->f[1]))
    {
        g.st32(obj + 0xF04, 0);
        g.st32(obj + 0xF00, 0);
    }
    call(rdram, ctx, runtime, 0x126A28u, {obj + 0x40, 1});
    call(rdram, ctx, runtime, 0x1019F0u, {obj + 0x40});
    retVoid(ctx);
}
} // namespace fn_0012bb50

// ===== 0x12BBA0 CallTwiceOnPart40_12BBA0 (was 0012bba0_CallTwiceOnPart40_12BBA0.cpp) =====
// 0x12BBA0 CallTwiceOnPart40_12BBA0(obj): func_124650 (0x124650)(obj + 0x40), then SetFlag1C8_1019E0
// (0x1019E0)(obj + 0x40); returns what the second returns
#include "ps2x_decomp.h"
namespace fn_0012bba0 {
PS2X_DECOMP(0x12BBA0, CallTwiceOnPart40_12BBA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t part = arg(ctx, 0) + 0x40;
    call(rdram, ctx, runtime, 0x124650u, {part});
    call(rdram, ctx, runtime, 0x1019E0u, {part});
    retVoid(ctx);
}
} // namespace fn_0012bba0

// ===== 0x12BBD0 Shutdown_12BBD0 (was 0012bbd0_Shutdown_12BBD0.cpp) =====
// 0x12BBD0 Shutdown_12BBD0(obj): func_126B98 (0x126B98)(obj + 0x40), func_188438 (0x188438)(obj),
// func_1A1768 (0x1A1768)(obj + 0x1510, 0, 0), then when p = obj->+0x2860 is set p->+0x58 goes down by one (not below
// 0); obj->+0x2860 = 0
#include "ps2x_decomp.h"
namespace fn_0012bbd0 {
PS2X_DECOMP(0x12BBD0, Shutdown_12BBD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x126B98u, {obj + 0x40});
    call(rdram, ctx, runtime, 0x188438u, {obj});
    call(rdram, ctx, runtime, 0x1A1768u, {obj + 0x1510, 0, 0});
    const uint32_t p = g.ld32(obj + 0x2860);
    setReg(ctx, 3, p);
    if (p != 0)
    {
        const int32_t count = static_cast<int32_t>(g.ld32(p + 0x58)) - 1;
        setReg(ctx, 2, static_cast<uint32_t>(count));
        g.st32(p + 0x58, static_cast<uint32_t>(count));
        if (count < 0)
            g.st32(p + 0x58, 0);
    }
    g.st32(obj + 0x2860, 0);
    retVoid(ctx);
}
} // namespace fn_0012bbd0

// ===== 0x12BC40 Forward_12BC40 (was 0012bc40_Forward_12BC40.cpp) =====
// 0x12BC40 Forward_12BC40(obj): returns func_1269C0 (0x1269C0)(obj + 0x40), its member there
#include "ps2x_decomp.h"
namespace fn_0012bc40 {
PS2X_DECOMP(0x12BC40, Forward_12BC40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 4) + 0x40);
    call(rdram, ctx, runtime, 0x1269C0u);
    retVoid(ctx);
}
} // namespace fn_0012bc40

// ===== 0x12BC60 SendPose_12BC60 (was 0012bc60_SendPose_12BC60.cpp) =====
// 0x12BC60 SendPose_12BC60(obj): with m = obj + 0x40: func_124850 (0x124850)(m), copies the 12 bytes at
// func_13C330 (0x13C330)(m) and at func_13C3C0 (0x13C3C0)(m) to two stack buffers, then func_157550 (0x157550)(
// func_1586D8 (0x1586D8)(), first buffer, second buffer)
#include "ps2x_decomp.h"
namespace fn_0012bc60 {
PS2X_DECOMP(0x12BC60, SendPose_12BC60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0) + 0x40;
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x124850u, {m});
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {m});
    g.stu64(frame.at(0), g.ldu64(pos));
    g.st32(frame.at(8), g.ld32(pos + 8));
    const uint32_t dir = call(rdram, ctx, runtime, 0x13C3C0u, {m, g.ld32(pos + 8)});
    g.stu64(frame.at(0x10), g.ldu64(dir));
    g.st32(frame.at(0x18), g.ld32(dir + 8));
    const uint32_t target = call(rdram, ctx, runtime, 0x1586D8u, {g.ld32(dir + 8)});
    call(rdram, ctx, runtime, 0x157550u, {target, frame.at(0), frame.at(0x10)});
    retVoid(ctx);
}
} // namespace fn_0012bc60

// ===== 0x12BCE0 CallDoNothing_12BCE0 (was 0012bce0_CallDoNothing_12BCE0.cpp) =====
// 0x12BCE0 CallDoNothing_12BCE0(value): DoNothing_126C50 (0x126C50)(value + 0x40); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0012bce0 {
PS2X_DECOMP(0x12BCE0, CallDoNothing_12BCE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x126C50u, {value + 0x40});
    retVoid(ctx);
}
} // namespace fn_0012bce0

// ===== 0x12BD08 AttachBody_12BD08 (was 0012bd08_AttachBody_12BD08.cpp) =====
// 0x12BD08 AttachBody_12BD08(obj): a method (vtables 0x68B884, 0x68CC14, 0x68D224; funcs2 starts it 2 words early, a
// dead tail): attaches the body +0x40 (Attach_126C58) and sets the item flag 3 on its model +0xC40
// (CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8) when it has one.
#include "ps2x_decomp.h"
namespace fn_0012bd08 {
PS2X_DECOMP(0x12BD08, AttachBody_12BD08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t body = arg(ctx, 0) + 0x40;
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x126C58u, {body});
    const uint32_t model = g.ld32(body + 0xC00);
    if (model != 0)
        call(rdram, ctx, runtime, 0x1472B8u, {model, 3});
    retVoid(ctx);
}
} // namespace fn_0012bd08

// ===== 0x12BD48 StaticConstructors_12BD48 (was 0012bd48_StaticConstructors_12BD48.cpp) =====
// 0x12BD48 StaticConstructors_12BD48(): runs the static constructors of one source file: func_12B580 (0x12B580)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0012bd48 {
PS2X_DECOMP(0x12BD48, StaticConstructors_12BD48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x12B580u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0012bd48

// ===== 0x12BD68 StaticDestructors_12BD68 (was 0012bd68_StaticDestructors_12BD68.cpp) =====
// 0x12BD68 StaticDestructors_12BD68(): runs the static destructors of one source file: func_12B580 (0x12B580)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0012bd68 {
PS2X_DECOMP(0x12BD68, StaticDestructors_12BD68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x12B580u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0012bd68

// ===== 0x12BD88 SetName_12BD88 (was 0012bd88_SetName_12BD88.cpp) =====
// 0x12BD88 SetName_12BD88(obj, name): func_12B7A8 (0x12B7A8)(obj, name), the position func_13C330
// (0x13C330)(obj + 0x40) copied (through the stack) to 0x6BF0B0; then when name matches 0x68D000 (func_1971A0
// (0x1971A0)) the sound *0x6BF0C0, else when it matches 0x68D010 the sound *0x6BF0C8, is sent {handle, 0} on the
// stack (func_1FF460 (0x1FF460)) unless the handle is the "none" handle *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"
namespace fn_0012bd88 {
PS2X_DECOMP(0x12BD88, SetName_12BD88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x12B7A8u, {obj, name});
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj + 0x40});
    g.stu64(frame.at(0), g.ldu64(pos));
    g.st32(frame.at(8), g.ld32(pos + 8));
    g.stu64(0x6BF0B0u, g.ldu64(frame.at(0)));
    g.st32(0x6BF0B8u, g.ld32(frame.at(8)));
    setReg(ctx, 6, g.ld32(frame.at(8)));
    setReg(ctx, 8, 0x6BF0B0u);
    uint32_t at = 0;
    if (call(rdram, ctx, runtime, 0x1971A0u, {name, 0x68D000u}) != 0)
        at = 0x6BF0C0u;
    else if (call(rdram, ctx, runtime, 0x1971A0u, {name, 0x68D010u}) != 0)
        at = 0x6BF0C8u;
    setReg(ctx, 2, 0x6C0000u);
    if (at == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(at);
    if (handle == g.ld32(0x701A70u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, frame.at(0x10));
    if (g.ld32(handle) != 0)
    {
        g.st32(frame.at(0x10), handle);
        g.st32(frame.at(0x14), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_0012bd88

// ===== 0x12BE90 FileStatics_12BE90 (was 0012be90_FileStatics_12BE90.cpp) =====
// 0x12BE90 FileStatics_12BE90(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4680 = func_1FC9A8 (0x1FC9A8)(0x68D4E0) and the
// pool
// at 0x6B4688 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68D4E0, New12BF50_12BF08 (0x12BF08), 0x2D90));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0012be90 {
PS2X_DECOMP(0x12BE90, FileStatics_12BE90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4680u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68D4E0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4688u, 0x68D4E0u, 0x12BF08u, 0x2D90});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4688u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0012be90

// ===== 0x12BF08 New12BF50_12BF08 (was 0012bf08_New12BF50_12BF08.cpp) =====
// 0x12BF08 New12BF50_12BF08(owner): allocates 0x2D90 bytes (func_2023C0 (0x2023C0)(0x2D90, 2)),
// constructs it with func_12BF50 (0x12BF50)(it, owner) and returns a pointer to its base part (+0x44), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0012bf08 {
PS2X_DECOMP(0x12BF08, New12BF50_12BF08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x2D90, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x12BF50u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x44u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0012bf08

// ===== 0x12BF50 Construct_12BF50 (was 0012bf50_Construct_12BF50.cpp) =====
// 0x12BF50 Construct_12BF50(obj): a constructor: the base constructor func_127718 (0x127718)(obj), then
// the vtables +0x7C = 0x68D198, +0x88 = 0x68D078, +0xC4 = 0x68D038, +0x354 = 0x68D020, +0x74 = 0x68D1B8, +0x30 =
// 0x68D478; returns obj
#include "ps2x_decomp.h"
namespace fn_0012bf50 {
PS2X_DECOMP(0x12BF50, Construct_12BF50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x127718u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x7C, 0x68D198u);
    g.st32(o + 0x88, 0x68D078u);
    g.st32(o + 0xC4, 0x68D038u);
    g.st32(o + 0x354, 0x68D020u);
    g.st32(o + 0x74, 0x68D1B8u);
    g.st32(o + 0x30, 0x68D478u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0012bf50

// ===== 0x12BFC0 SetVtables_12BFC0 (was 0012bfc0_SetVtables_12BFC0.cpp) =====
// 0x12BFC0 SetVtables_12BFC0(obj): part of a destructor: vtables +0x7C = 0x68D198, +0x88 = 0x68D078, +0xC4 =
// 0x68D038, +0x354 = 0x68D020, +0x74 = 0x68D1B8, +0x30 = 0x68D478, then hands over to func_127D80 (0x127D80)(obj)
#include "ps2x_decomp.h"
namespace fn_0012bfc0 {
PS2X_DECOMP(0x12BFC0, SetVtables_12BFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vt[6][2] = {{0x7C, 0x68D198u}, {0x88, 0x68D078u}, {0xC4, 0x68D038u},
                               {0x354, 0x68D020u}, {0x74, 0x68D1B8u}, {0x30, 0x68D478u}};
    for (const auto &v : vt)
        g.st32(obj + v[0], v[1]);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x68D198u);
    setReg(ctx, 6, 0x68D078u);
    setReg(ctx, 7, 0x68D038u);
    setReg(ctx, 8, 0x68D020u);
    setReg(ctx, 9, 0x68D1B8u);
    setReg(ctx, 10, 0x68D478u);
    call(rdram, ctx, runtime, 0x127D80u);
    retVoid(ctx);
}
} // namespace fn_0012bfc0

// ===== 0x12C028 Start_12C028 (was 0012c028_Start_12C028.cpp) =====
// 0x12C028 Start_12C028(obj, a, b, c, d, f): with e = 1, or d when method 0xB0 of the member at obj + 0x84
// (vtable at +0x88) with (the member) returns 0: func_123F00 (0x123F00)(obj + 0x40, a, b, c, e) with f
#include "ps2x_decomp.h"
namespace fn_0012c028 {
PS2X_DECOMP(0x12C028, Start_12C028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3), d = arg(ctx, 4);
    const float f = ctx->f[12];
    const uint32_t m = obj + 0x84;
    const uint32_t vtable = g.ld32(m + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {m + delta, m});
    const uint32_t e = reg(ctx, 2) == 0 ? d : 1u;
    ctx->f[12] = f;
    call(rdram, ctx, runtime, 0x123F00u, {obj + 0x40, a, b, c, e});
    retVoid(ctx);
}
} // namespace fn_0012c028

// ===== 0x12C0C0 StaticConstructors_12C0C0 (was 0012c0c0_StaticConstructors_12C0C0.cpp) =====
// 0x12C0C0 StaticConstructors_12C0C0(): runs the static constructors of one source file: func_12BE90 (0x12BE90)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0012c0c0 {
PS2X_DECOMP(0x12C0C0, StaticConstructors_12C0C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x12BE90u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0012c0c0

// ===== 0x12C0E0 StaticDestructors_12C0E0 (was 0012c0e0_StaticDestructors_12C0E0.cpp) =====
// 0x12C0E0 StaticDestructors_12C0E0(): runs the static destructors of one source file: func_12BE90 (0x12BE90)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0012c0e0 {
PS2X_DECOMP(0x12C0E0, StaticDestructors_12C0E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x12BE90u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0012c0e0

// ===== 0x12C100 CopyVerts_12C100 (was 0012c100_CopyVerts_12C100.cpp) =====
// 0x12C100 CopyVerts_12C100(obj): for the mesh m = obj->+0x18 with a buffer at m + *0x6B3860 that is set (else
// returns obj) and locked by func_256620 (0x256620)(m, 0xFFF) (else returns 0): for each of the m->+0x18 parts p
// (0x1C
// bytes from m->+0x5C): *0x338374 = n = m->+0x14, two buffers of n * 12 bytes (func_202490 (0x202490)(size, 2)) go to
// *0x338378 and *0x33837C and get p->+0x14 and p->+0x18 copied in (func_1D7F70 (0x1D7F70)); then func_256670
// (0x256670)(m); returns 0
#include "ps2x_decomp.h"
namespace fn_0012c100 {
PS2X_DECOMP(0x12C100, CopyVerts_12C100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t mesh = g.ld32(obj + 0x18);
    const uint32_t buffer = g.ld32(mesh + g.ld32(0x6B3860u));
    if (buffer == 0 || g.ld32(buffer) == 0)
    {
        ret(ctx, obj);
        return;
    }
    if (call(rdram, ctx, runtime, 0x256620u, {mesh, 0xFFF}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t parts = g.ld32(mesh + 0x18);
    for (uint32_t i = 0; i < parts; ++i)
    {
        const uint32_t part = g.ld32(mesh + 0x5C) + i * 0x1C;
        if (part == 0)
            continue;
        const uint32_t n = g.ld32(mesh + 0x14);
        const uint32_t normals = g.ld32(part + 0x18), positions = g.ld32(part + 0x14);
        g.st32(0x338374u, n);
        g.st32(0x338378u, call(rdram, ctx, runtime, 0x202490u, {n * 12, 2}));
        const uint32_t second = call(rdram, ctx, runtime, 0x202490u, {n * 12, 2});
        g.st32(0x33837Cu, second);
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(0x338378u), positions, g.ld32(0x338374u) * 12});
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(0x33837Cu), normals, g.ld32(0x338374u) * 12});
    }
    call(rdram, ctx, runtime, 0x256670u, {mesh});
    ret(ctx, 0);
}
} // namespace fn_0012c100

// ===== 0x12C250 RestoreVerts_12C250 (was 0012c250_RestoreVerts_12C250.cpp) =====
// 0x12C250 RestoreVerts_12C250(obj): for the mesh m = obj->+0x18 with a buffer b at m + *0x6B3860 that is set and
// locked by func_256620 (0x256620)(m, 0xFFF): for each of the m->+0x18 parts p (0x1C bytes from m->+0x5C) the saved
// copies *0x338378 / *0x33837C (*0x338374 * 12 bytes each) go back to p->+0x14 / p->+0x18 (func_1D7F70 (0x1D7F70)),
// func_3124F4 (0x3124F4)(b->+8, 0, b->+0 * 4) clears b's flags and func_2560E0 (0x2560E0)(p, &box) gives p a new 16
// byte
// box at p + 4 when it can; then func_256670 (0x256670)(m); returns 0
#include "ps2x_decomp.h"
namespace fn_0012c250 {
PS2X_DECOMP(0x12C250, RestoreVerts_12C250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t box = frame.at(0);
    const uint32_t mesh = g.ld32(obj + 0x18);
    const uint32_t buffer = g.ld32(mesh + g.ld32(0x6B3860u));
    if (buffer == 0 || g.ld32(buffer) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x256620u, {mesh, 0xFFF}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t parts = g.ld32(mesh + 0x18);
    for (uint32_t i = 0; i < parts; ++i)
    {
        const uint32_t part = g.ld32(mesh + 0x5C) + i * 0x1C;
        setReg(ctx, 6, g.ld32(0x338374u));
        if (part == 0)
            continue;
        const uint32_t normals = g.ld32(part + 0x18);
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(part + 0x14), g.ld32(0x338378u), g.ld32(0x338374u) * 12});
        call(rdram, ctx, runtime, 0x1D7F70u, {normals, g.ld32(0x33837Cu), g.ld32(0x338374u) * 12});
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(buffer + 8), 0, g.ld32(buffer) * 4});
        if (call(rdram, ctx, runtime, 0x2560E0u, {part, box}) != 0)
        {
            g.stu64(part + 4, g.ldu64(box));
            g.stu64(part + 0xC, g.ldu64(box + 8));
        }
    }
    call(rdram, ctx, runtime, 0x256670u, {mesh});
    ret(ctx, 0);
}
} // namespace fn_0012c250

// ===== 0x12C3B0 ConstructPlayer_12C3B0 (was 0012c3b0_ConstructPlayer_12C3B0.cpp) =====
// 0x12C3B0 ConstructPlayer_12C3B0(player): the player's constructor. After the character constructor
// ConstructCharacter_11F768 it
// sets the player vtables (+0x34, +0x3C, +0x48, +0x84, +0x314), clears its refs and tables, builds the weapon
// +0x16C0 (Construct_14B938) and +0x1958 (Construct_168B08), then names the player's messages (RefSetString_1FE690:
// "PlayerActivate", "GetPlayer", "EnablePlayerCombat", "PlayerTorchOn", "TutorialBeenHit", "RespotPlayer" and the
// rest, at *0x6B45E0..*0x6B4740, *0x6BEEA8, *0x6BF950) and listens for them on +0x38 (Call1FECD8IfNot701A70_1FF260,
// priority 0x8000), names its input flags ("HasBlocked".."HasAmmo" at +0x1540..+0x1628 and "SwitchWeapon" at
// +0x1BC8) and sets its defaults: angles 30 degrees with their cosines (+0x1928..+0x1934), limits at FLT_MAX
// (+0x152C, +0x1530), the camera and aim values +0x19A8..+0x1A58, the tables 2 and 3 of GetTable338658Entry44_1620A8
// (+0x26C, +0x270), the frame updates *0x6F8880 / *0x6F8898 (priority 0xFFFF), and registers itself as the player
// (Addr6F8948_1D8030's +0x14). Returns the player.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012c3b0 {
PS2X_DECOMP(0x12C3B0, ConstructPlayer_12C3B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const Frame frame(ctx, 0xF0);
    const uint32_t listener = self + 0x38;
    auto zero = [&](uint32_t from, uint32_t to) { // the words from..to (inclusive)
        for (uint32_t o = from; o <= to; o += 4)
            g.st32(self + o, 0);
    };
    auto name = [&](uint32_t ref, uint32_t text, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FE690u, {ref, text, type});
    };
    auto listen = [&](uint32_t ref, uint32_t priority) {
        call(rdram, ctx, runtime, 0x1FF260u, {listener, ref, 0, priority});
    };

    call(rdram, ctx, runtime, 0x11F768u, {self});
    g.st32(self + 0x48, 0x68E008u); // the player's vtables
    g.st32(self + 0x34, 0x68E148u);
    g.st32(self + 0x84, 0x68DFC8u);
    g.st32(self + 0x314, 0x68DFB0u);
    g.st32(self + 0x3C, 0x68E128u);
    call(rdram, ctx, runtime, 0x1FEF98u, {self + 0x14C4});
    call(rdram, ctx, runtime, 0x3124F4u, {self + 0x1504, 0, 0x10});
    call(rdram, ctx, runtime, 0x3124F4u, {self + 0x1514, 0, 0x10});
    zero(0x1540, 0x162C);
    for (uint32_t i = 0; i < 18; ++i)
        call(rdram, ctx, runtime, 0x1FEF98u, {self + 0x1630 + i * 8});
    const uint32_t partsAt = frame.at(0x10);
    g.st32(partsAt, self + 0x1958);
    call(rdram, ctx, runtime, 0x14B938u, {self + 0x16C0});
    call(rdram, ctx, runtime, 0x168B08u, {g.ld32(partsAt), 0x6BF738u});
    call(rdram, ctx, runtime, 0x1FEF98u, {self + 0x196C});
    call(rdram, ctx, runtime, 0x1FEF98u, {self + 0x1974});
    call(rdram, ctx, runtime, 0x12B610u, {self + 0x1B2C});
    g.st32(self + 0x1BC8, 0);
    g.st32(self + 0x1BCC, 0);
    call(rdram, ctx, runtime, 0x139268u, {});

    // the player's messages, by name (and the type of their data)
    const uint32_t kBool = 0x68D618u, kNone = 0x68D5E0u; // "bool*", ""
    static const uint32_t kNames[][3] = {
        {0x6B46A0u, 0x68D578u, 0}, // PlayerActivate
        {0x6B46A8u, 0x68D588u, 0}, // PlayerDeactivate
        {0x6B45E0u, 0x68D5A0u, 0x68D5B0u}, // GetPlayer, CCharacterBehaviour*
        {0x6B46B0u, 0x68D5C8u, kNone}, // EnablePlayerCombat
        {0x6B46B8u, 0x68D5E8u, kNone}, // DisablePlayerCombat
        {0x6B46C8u, 0x68D600u, kBool}, // EnablePlayerControl
        {0x6B46C0u, 0x68D620u, kBool}, // EnablePlayerRender
        {0x6B46E8u, 0x68D638u, 0x68D650u}, // GetPlayerAttackAnim, RwUInt32
        {0x6B46F0u, 0x68D660u, 0}, // KillPlayerWithExplosion
        {0x6B46F8u, 0x68D678u, 0}, // PlayerTorchOn
        {0x6B4700u, 0x68D688u, 0}, // PlayerTorchOff
        {0x6B4708u, 0x68D698u, 0}, // PlayerTorchCreated
        {0x6B4710u, 0x68D6B0u, 0}, // PlayerHeartBeat1
        {0x6B4718u, 0x68D6C8u, 0}, // PlayerHeartBeat2
        {0x6B4720u, 0x68D6E0u, 0}, // RadioStaticEnable
        {0x6B4728u, 0x68D6F8u, 0}, // RadioStaticDisable
        {0x6B4730u, 0x68D710u, 0}, // ScreenStaticEnable
        {0x6B4738u, 0x68D728u, 0}, // ScreenStaticDisable
        {0x6B4740u, 0x68D740u, 0}, // OneShotDestroyed
        {0x6B4620u, 0x68D758u, 0}, // TutorialBeenHit
        {0x6B4628u, 0x68D768u, 0}, // TutorialComboLevel1
        {0x6B4630u, 0x68D780u, 0}, // TutorialPickedUpEssence
        {0x6B4638u, 0x68D798u, 0}, // TutorialPenanceGaugeHalf
        {0x6B4640u, 0x68D7B8u, 0}, // TutorialLowEssenceReached
        {0x6B4648u, 0x68D7D8u, 0}, // TutorialLinkGaugeFull
        {0x6B4650u, 0x68D7F0u, 0}, // TutorialHasGrabbed
        {0x6B4658u, 0x68D808u, 0}, // TutorialEnemyDazed
        {0x6B46D0u, 0x68D820u, kBool}, // PlayerSwitchedWeaponLeft
        {0x6B46D8u, 0x68D840u, kBool}, // PlayerSwitchedWeaponRight
        {0x6B46E0u, 0x68D860u, kBool}, // PlayerSwitchedWeaponType
    };
    for (const auto &n : kNames)
        name(n[0], n[1], n[2]);
    static const uint32_t kHeard[] = {0x6B45E0u, 0x6B46B0u, 0x6B46B8u, 0x6B46C8u, 0x6B46C0u, 0x6B46E8u, 0x6B46F0u,
                                      0x6B46F8u, 0x6B4700u, 0x6B4708u, 0x6B4720u, 0x6B4728u, 0x6B4730u, 0x6B4738u,
                                      0x6B4740u, 0x6B4710u, 0x6B4718u, 0x6CBD80u, 0x6CBD88u, 0x6B4600u, 0x6B4608u,
                                      0x6BF8E8u, 0x6BF8F0u, 0x6BF8F8u, 0x6BF900u, 0x6BF910u};
    for (const uint32_t ref : kHeard)
        listen(ref, 0x8000);
    name(0x6BEEA8u, 0x68D880u, 0); // RespotPlayer
    listen(0x6BEEA8u, 0x8000);
    name(0x6BF950u, 0x68D890u, 0x68D8A0u); // FMARespotPlayer, RwMatrix*
    listen(0x6BF950u, 0x8000);
    listen(0x6F8868u, 0x8000);

    for (const uint32_t o : {0x1860u, 0x1864u, 0x1868u, 0x1870u, 0x1874u, 0x1878u})
        g.st32(self + o, 1);
    g.st32(self + 0x14C0, 0);
    zero(0x1830, 0x185C);
    zero(0x1BBC, 0x1BC4);
    g.st32(self + 0x1B5C, 0);
    g.st32(self + 0x186C, 0);
    // two angles of 30 degrees, with their cosines
    const float kDegToRad = asFloat(0x3C8EFA33u); // pi / 180
    g.stf(self + 0x1928, 30.0f);
    ctx->f[12] = asFloat(0x3F060A90u); // 30 degrees in radians
    call(rdram, ctx, runtime, 0x26C3A0u, {});
    ctx->f[12] = FPU_MUL_S(g.ldf(self + 0x1928), kDegToRad);
    g.stf(self + 0x1930, 30.0f);
    g.stf(self + 0x192C, ctx->f[0]);
    call(rdram, ctx, runtime, 0x26C3A0u, {});
    g.stf(self + 0x1934, ctx->f[0]);

    g.stf(self + 0x1B20, asFloat(0x3D23D70Au)); // 0.04
    g.stf(self + 0x1B24, 0.5f);
    g.stf(self + 0x1B1C, 0.75f);
    zero(0x1938, 0x1940);
    for (const uint32_t o : {0x1880u, 0x1890u, 0x18A0u, 0x18B0u})
        zero(o, o + 8);
    for (const uint32_t o : {0x18D0u, 0x1950u, 0x1954u, 0x18DCu, 0x18F0u, 0x18F4u})
        g.st32(self + o, 0);
    g.stf(self + 0x18F8, 1.0f);
    g.stf(self + 0x1900, 1.0f);
    g.st32(self + 0x1904, 0);
    g.st32(self + 0x1908, 0);
    {
        const uint64_t first = g.ldu64(self + 0x18F0);
        const uint32_t last = g.ld32(self + 0x18F8);
        g.stu64(self + 0x1910, first);
        g.st32(self + 0x1918, last);
    }
    zero(0x18E0, 0x18E8);
    for (const uint32_t o : {0x1A64u, 0x1A68u, 0x1A6Cu})
        g.st32(self + o, 0xFFFFFFFFu);
    g.st32(self + 0x1924, 0);
    g.st32(self + 0x44, 1);
    g.st32(self + 0x1920, 0);
    g.stf(self + 0x18D4, asFloat(0x3ECCCCCDu)); // 0.4
    zero(0x1B04, 0x1B18);
    zero(0x1A70, 0x1A7C);
    zero(0x1AA0, 0x1AB0);
    g.st32(self + 0x18D8, 0);
    g.st32(self + 0x187C, 0);
    const uint32_t parts = g.ld32(partsAt);
    g.st32(parts + 0xC, 1);
    g.st32(parts + 8, self);

    // the input flags, by name
    static const uint32_t kFlags[][2] = {
        {0x1540, 0x68D8B0u}, {0x1548, 0x68D8C0u}, {0x1558, 0x68D8C8u}, {0x1560, 0x68D8D8u}, {0x1568, 0x68D8E8u},
        {0x1570, 0x68D8F8u}, {0x1578, 0x68D908u}, {0x1BC8, 0x68D918u}, {0x1580, 0x68D928u}, {0x1588, 0x68D940u},
        {0x1598, 0x68D950u}, {0x15A0, 0x68D968u}, {0x15A8, 0x68D980u}, {0x15B0, 0x68D998u}, {0x15B8, 0x68D9B0u},
        {0x15C0, 0x68D9C8u}, {0x15C8, 0x68D9D8u}, {0x15D0, 0x68D9E8u}, {0x15D8, 0x68D9F8u}, {0x15E0, 0x68DA08u},
        {0x15E8, 0x68DA18u}, {0x15F0, 0x68DA28u}, {0x15F8, 0x68DA38u}, {0x1600, 0x68DA40u}, {0x1608, 0x68DA58u},
        {0x1618, 0x68DA70u}, {0x1610, 0x68DA88u}, {0x1620, 0x68DAA0u}, {0x1628, 0x68DAB0u}};
        // HasBlocked .. HasToggled, SwitchWeapon, HasBlockedReleased .. HasToggledReleased, HeldWeaponClass,
        // LockedToEnemy, PickupFloor .. PickupNoAnim, Fatigued, Injured, StrafeForwardValue, StrafeSidewaysValue,
        // ForwardMovementValue, EnableFinishingMove, HasBullets, HasAmmo
    for (const auto &fl : kFlags)
        g.st32(self + fl[0], fl[1]);
    const float most = g.ldf(0x68DAB8u); // FLT_MAX
    g.stf(self + 0x1530, most);
    g.stf(self + 0x152C, most);
    g.stf(self + 0x1B28, 1.0f);
    for (const uint32_t o : {0x14E8u, 0x14D4u, 0x14D8u, 0x14DCu, 0x1534u, 0x1538u, 0x153Cu, 0x14E0u, 0x14E4u})
        g.st32(self + o, 0);

    if (const uint32_t table = call(rdram, ctx, runtime, 0x1620A8u, {2}))
        g.st32(self + 0x26C, table);
    if (const uint32_t table = call(rdram, ctx, runtime, 0x1620A8u, {3}))
        g.st32(self + 0x270, table);
    g.st32(self + 0x1A98, 0);
    g.st32(self + 0x1A9C, 0);
    // the frame updates, heard first
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    listen(0x6F8880u, 0xFFFF);
    listen(0x6F8898u, 0xFFFF);
    listen(0x6F86B8u, 0x8000);
    listen(0x6F86C0u, 0x8000);
    call(rdram, ctx, runtime, 0x1EF940u, {g.ld32(0x6B4120u), 0});

    // the camera and aim defaults
    for (const uint32_t o : {0x19ECu, 0x19D4u, 0x19D8u, 0x19DCu, 0x19E8u})
        g.st32(self + o, 0xFFFFFFFFu);
    g.stf(self + 0x19B0, 4.0f);
    g.stf(self + 0x19B4, 5.0f);
    g.stf(self + 0x19BC, 100.0f);
    g.stf(self + 0x19C0, 64.0f);
    g.stf(self + 0x1A20, asFloat(0x3E99999Au)); // 0.3
    g.stf(self + 0x19B8, 90.0f);
    g.stf(self + 0x19A8, 0.75f);
    g.st32(self + 0x197C, 1);
    g.st32(self + 0x1524, 1);
    g.st32(self + 0x1528, 1);
    g.stf(self + 0x19AC, 2.0f);
    for (const uint32_t o : {0x1A28u, 0x1A24u, 0x19F8u, 0x19FCu, 0x1A00u, 0x1980u, 0x14CCu, 0x1988u, 0x198Cu, 0x19C4u,
                             0x19C8u, 0x19CCu, 0x19D0u, 0x19E0u, 0x19E4u, 0x19F0u, 0x19F4u, 0x1A04u})
        g.st32(self + o, 0);
    const uint32_t origin = frame.at(0);
    g.stf(origin, 0.0f);
    g.stf(origin + 4, 0.0f);
    g.stf(origin + 8, 0.0f);
    g.stf(self + 0x1A08, 90.0f);
    g.stf(self + 0x1A0C, 180.0f);
    g.stf(self + 0x1A14, -60.0f);
    g.stf(self + 0x1A18, 30.0f);
    g.stf(self + 0x1A1C, -20.0f);
    g.stf(self + 0x1A10, 60.0f);
    zero(0x1A2C, 0x1A34);
    g.stu64(self + 0x1A40, g.ldu64(origin));
    g.st32(self + 0x1A48, g.ld32(origin + 8));
    zero(0x1A50, 0x1A58);
    g.st32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14, self); // this is the player

    g.stf(self + 0x1BD0, 3.0f);
    g.stf(self + 0x1BD8, 1.0f);
    g.stf(self + 0x1BDC, asFloat(0x3DCCCCCDu)); // 0.1
    g.stf(self + 0x1BE0, 2.0f);
    g.stf(self + 0x1BD4, 2.0f);
    zero(0x1ABC, 0x1AF8);
    zero(0x1AFC, 0x1B00);
    g.st32(self + 0x1B58, 1);
    g.st32(self + 0x1AB8, 0);
    g.st32(self + 0x1B50, self);
    g.st32(self + 0x1B54, 0);
    zero(0x14F0, 0x14F8);
    zero(0x1B60, 0x1B68);
    g.stf(self + 0x1BAC, asFloat(0x3ECCCCCDu)); // 0.4
    g.stf(self + 0x1BA4, asFloat(0x3ECCCCCDu));
    for (const uint32_t o : {0x1BB4u, 0x1AB4u, 0x1B7Cu, 0x1BA0u, 0x1BA8u})
        g.st32(self + o, 0);
    g.st32(self + 0x1458, 1);
    zero(0x1B70, 0x1B9C);
    for (const uint32_t o : {0x1BB0u, 0x1BB8u, 0x1BE4u})
        g.st32(self + o, 0);
    ctx->f[0] = 3.0f;
    ret(ctx, self);
}
} // namespace fn_0012c3b0

// ===== 0x12D250 Destruct_12D250 (was 0012d250_Destruct_12D250.cpp) =====
// 0x12D250 Destruct_12D250(player, flags): the player's destructor (the other half of Construct_127718). The
// vtables go back to the player's own (0x68E008 / 0x68DFC8 / 0x68DFB0 / 0x68E128 / 0x68E148); its part is let go
// (ClearFieldE0E4_191380 in *0x338B2C), its sound stopped (StopSound_137C40), *0x6F8948 +0x14 cleared, the fixed
// float (SetFloat3386B0Fixed_168A90) and flicker (Flicker_133238) set to 0 and its target dropped (DropTarget
// _138D58); handles *0x6B4780 / *0x6B4770 are told +0xC4 and *0x6B46A8 the player (NotifyAndRelease_1FF460) and
// the player's data published (PublishPlayerData_1342A8). Its listener (+0x38) lets go of 30 message ids
// (ReleaseRef_1FEC30) and those and its own refs (+0x14C4, +0x196C, +0x1974, 18 at +0x1630) are cleared
// (ClearRef_1FEB08). The buffers +0x1AA0 / +0x1AA4 are freed (RwFreeWrapper276428), the objects +0x1B98 (handles
// told first) and +0x1B9C taken out of the world *0x33870C and destroyed (FindThenApply_17BA68, DestroyPluginObject
// 2557E0), +0x1B94 given back (FindAndUse_1903E8 in *0x338B2C); then SetGlobal33E704_1E4908 (0), ClearAll_13A1C0,
// *0x6F8948 +0x14 = 0, *0x338B48 = 0, the arrays *0x338378 / *0x33837C deleted (OperatorDeleteArray_202350), the
// members destroyed (DeletingDtor_1FEFB0 / Construct_168B60 / Destroy_14CFC0 with 2, the 18 at +0x1630 from the
// last) and the base destructor run (Destruct_11FF30 with flags).
#include "ps2x_decomp.h"
namespace fn_0012d250 {
PS2X_DECOMP(0x12D250, Destruct_12D250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xF0);
    const uint32_t note = frame.at(0);
    const uint32_t refA = player + 0x14C4, refB = player + 0x196C, refC = player + 0x1974;
    const uint32_t refs = player + 0x1630, refsEnd = player + 0x16C0, member = player + 0x1958;
    auto tell = [&](uint32_t handle, uint32_t data) {
        // NotifyAndRelease unless the handle is empty (*0x701A70) or has nothing behind it
        if (handle == g.ld32(0x701A70u) || g.ld32(handle) == 0)
            return;
        g.st32(note, handle);
        g.st32(note + 4, data);
        call(rdram, ctx, runtime, 0x1FF460u, {note});
    };

    g.st32(player + 0x48, 0x68E008u);
    g.st32(player + 0x84, 0x68DFC8u);
    g.st32(player + 0x314, 0x68DFB0u);
    g.st32(player + 0x3C, 0x68E128u);
    g.st32(frame.at(0x10), flags);
    g.st32(player + 0x34, 0x68E148u);
    call(rdram, ctx, runtime, 0x191380u, {g.ld32(0x338B2Cu)});
    call(rdram, ctx, runtime, 0x137C40u, {player});
    g.st32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14, 0);
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x168A90u);
    ctx->f[12] = 0.0f;
    ctx->f[13] = 0.0f;
    call(rdram, ctx, runtime, 0x133238u, {player});
    call(rdram, ctx, runtime, 0x138D58u, {player});
    tell(g.ld32(0x6B4780u), g.ld32(player + 0xC4));
    tell(g.ld32(0x6B4770u), g.ld32(player + 0xC4));
    tell(g.ld32(0x6B46A8u), player);
    call(rdram, ctx, runtime, 0x1342A8u, {player});

    // the message ids the listener (+0x38) let go of
    const uint32_t listener = player + 0x38;
    auto release = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FEC30u, {listener, id}); };
    auto clear = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEB08u, {ref}); };
    g.st32(frame.at(0x14), refA);
    g.st32(frame.at(0x30), refA);
    release(0x6F8868u);
    g.st32(frame.at(0x18), refB);
    g.st32(frame.at(0x34), refB);
    release(0x6F8898u);
    g.st32(frame.at(0x1C), refC);
    g.st32(frame.at(0x38), refC);
    release(0x6F86B8u);
    g.st32(frame.at(0x28), refs);
    release(0x6F86C0u);
    release(0x6B4600u);
    g.st32(frame.at(0x2C), member);
    g.st32(frame.at(0x24), refsEnd);
    release(0x6B4608u);
    g.st32(frame.at(0x20), 0x11);
    release(0x6BEEA8u);
    clear(0x6BEEA8u);
    release(0x6BF950u);
    clear(0x6BF950u);
    for (uint32_t id : {0x6B45E0u, 0x6B46B0u, 0x6B46B8u, 0x6B46C8u, 0x6B46C0u, 0x6B46E8u, 0x6B46F0u, 0x6B46F8u,
                        0x6B4700u, 0x6B4708u, 0x6B4720u, 0x6B4728u, 0x6B4730u, 0x6B4738u, 0x6B4740u, 0x6CBD80u,
                        0x6CBD88u, 0x6B4710u, 0x6B4718u, 0x6BF8E8u, 0x6BF8F0u, 0x6BF8F8u, 0x6BF900u, 0x6BF910u})
        release(id);
    for (uint32_t ref : {0x6B46D0u, 0x6B46D8u, 0x6B46E0u, 0x6B46A0u, 0x6B46A8u, 0x6B4710u, 0x6B4718u, 0x6B45E0u,
                         0x6B46B0u, 0x6B46B8u, 0x6B46C8u, 0x6B46C0u, 0x6B46E8u, 0x6B46F0u, 0x6B46F8u, 0x6B4700u,
                         0x6B4708u, 0x6B4720u, 0x6B4728u, 0x6B4730u, 0x6B4738u, 0x6B4740u, 0x6B4620u, 0x6B4628u,
                         0x6B4630u, 0x6B4638u, 0x6B4640u, 0x6B4648u, 0x6B4650u, 0x6B4658u, refA, refB, refC})
        clear(ref);
    // the 18 refs at +0x1630 (the count kept on the stack runs from 0x11 down to -1)
    int32_t left = 0x11;
    uint32_t ref = refs;
    do
    {
        --left;
        g.st32(frame.at(0x20), static_cast<uint32_t>(left));
        clear(ref);
        ref += 8;
    } while (left >= 0);

    // buffers and world objects
    for (uint32_t o : {0x1AA0u, 0x1AA4u})
        if (g.ld32(player + o) != 0)
        {
            call(rdram, ctx, runtime, 0x276428u, {g.ld32(player + o)});
            g.st32(player + o, 0);
        }
    if (g.ld32(player + 0x1B98) != 0)
    {
        tell(g.ld32(0x6B4780u), g.ld32(player + 0x1B98));
        tell(g.ld32(0x6B4770u), g.ld32(player + 0x1B98));
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(player + 0x1B98)});
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(player + 0x1B98)});
        g.st32(player + 0x1B98, 0);
    }
    if (const uint32_t obj = g.ld32(player + 0x1B9C); obj != 0)
    {
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), obj});
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(player + 0x1B9C)});
        g.st32(player + 0x1B9C, 0);
    }
    if (const uint32_t part = g.ld32(player + 0x1B94); part != 0)
    {
        call(rdram, ctx, runtime, 0x1903E8u, {g.ld32(0x338B2Cu), part});
        g.st32(player + 0x1B94, 0);
    }
    call(rdram, ctx, runtime, 0x1E4908u, {0});
    call(rdram, ctx, runtime, 0x13A1C0u);
    g.st32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14, 0);
    const uint32_t first = g.ld32(0x338378u);
    g.st32(0x338B48u, 0);
    if (first != 0)
        call(rdram, ctx, runtime, 0x202350u, {first});
    const uint32_t second = g.ld32(0x33837Cu);
    g.st32(0x338378u, 0);
    if (second != 0)
        call(rdram, ctx, runtime, 0x202350u, {second});
    g.st32(0x33837Cu, 0);

    // the members
    call(rdram, ctx, runtime, 0x1FEFB0u, {refC, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {refB, 2});
    call(rdram, ctx, runtime, 0x168B60u, {member, 2});
    call(rdram, ctx, runtime, 0x14CFC0u, {refsEnd, 2});
    if (refs != 0 && refs != refsEnd)
    {
        // the 18 at +0x1630, last first
        for (uint32_t at = refsEnd - 8;; at -= 8)
        {
            call(rdram, ctx, runtime, 0x1FEFB0u, {at, 2});
            if (at == refs)
                break;
        }
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {refA, 2});
    call(rdram, ctx, runtime, 0x11FF30u, {player, flags});
    retVoid(ctx);
}
} // namespace fn_0012d250

// ===== 0x12D9E8 ReadCharacterSettings_12D9E8 (was 0012d9e8_ReadCharacterSettings_12D9E8.cpp) =====
// 0x12D9E8 ReadCharacterSettings_12D9E8(character, x): reads a character's settings after the base reader
// func_120200. The records found under the
// key *0x6B4748 each set one value by kind (jump table 0x68DAE0): floats at +0x1944.., +0x1508.., +0x19A8..,
// +0x1A08.., +0x1AC4..+0x1AF0, +0x1B0C..+0x1B44, +0x1BD0..; names given to func_1FF380 at +0x1630..+0x16B8 (type
// "return RwReal") and +0x14C4 ("RwMatrix*"); entries looked up by name (FindEntry38ByName_10F398 in +0x310) at
// +0x14D8, +0x14E8, +0x1504, +0x1514, +0x1AF4, +0x1AF8; angles in degrees with their cosines (+0x1928, +0x1930);
// the cosine of half angles into the object at *0x338AC0. Then kind 8 under *0x6B4660 gives +0xBD8, and each
// record of kind 0 under *0x701A68 goes to the method +0x2B8. After FindTargets_137D50 and _138B78, the values
// +0x130..+0x140 of the object at +0xC replace +0x1AC0 (and +0x1ABC), +0x1AD0, +0x1AD4, +0x1AC4, +0x1AC8 where
// they are not below 0. Returns the object at +0xC.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012d9e8 {
PS2X_DECOMP(0x12D9E8, ReadCharacterSettings_12D9E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0);
    auto record = [&] { return g.ld32(cursor); };
    auto next = [&] {
        const uint32_t r = record();
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    };
    auto copyFloat = [&](uint32_t off) { g.stf(obj + off, g.ldf(record() + 8)); };
    auto setName = [&](uint32_t off, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FF380u, {obj + off, record() + 8, type});
    };
    // an angle in degrees: kept as it is, with its cosine beside it
    auto angle = [&](uint32_t off, uint32_t cosOff) {
        const float degrees = g.ldf(record() + 8);
        g.stf(obj + off, degrees);
        ctx->f[12] = FPU_MUL_S(degrees, asFloat(0x3C8EFA33u)); // pi / 180
        call(rdram, ctx, runtime, 0x26C3A0u, {});
        g.stf(obj + cosOff, ctx->f[0]);
    };
    // the cosine of half an angle in degrees, into the shared object at *0x338AC0
    auto halfAngle = [&](uint32_t off) {
        const uint32_t shared = g.ld32(0x338AC0u);
        ctx->f[12] = FPU_MUL_S(g.ldf(record() + 8), asFloat(0x3C0EFA35u)); // pi / 360
        call(rdram, ctx, runtime, 0x26C3A0u, {});
        g.stf(shared + off, ctx->f[0]);
    };

    call(rdram, ctx, runtime, 0x120200u, {obj, x});

    // the settings records: each kind +4 sets one value from the data at +8
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4748u)});
    while (g.ld32(record()) != 0)
    {
        const uint32_t r = record();
        switch (g.ld32(r + 4)) // the jump table at 0x68DAE0
        {
        case 0:
            copyFloat(0x1944);
            break;
        case 1:
            copyFloat(0x1948);
            break;
        case 4:
            copyFloat(0x194C);
            break;
        case 5:
            g.st32(obj + 0x14E8, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 6:
            g.st32(obj + 0x14D8, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 7:
            copyFloat(0x14D4);
            break;
        case 8:
            g.stf(obj + 0x14D0, FPU_CVT_S_W(g.ld32(r + 8))); // a whole number, kept as a float
            break;
        case 9:
        case 10:
            angle(0x1928, 0x192C);
            break;
        case 11:
            angle(0x1930, 0x1934);
            break;
        case 12:
            setName(0x1630, 0x68DAC8u); // "return RwReal"
            break;
        case 13:
            setName(0x1638, 0x68DAC8u); // "return RwReal"
            break;
        case 14:
            setName(0x1640, 0x68DAC8u); // "return RwReal"
            break;
        case 15:
            setName(0x1648, 0x68DAC8u); // "return RwReal"
            break;
        case 16:
            setName(0x1650, 0x68DAC8u); // "return RwReal"
            break;
        case 17:
            setName(0x1658, 0x68DAC8u); // "return RwReal"
            break;
        case 18:
            setName(0x1660, 0x68DAC8u); // "return RwReal"
            break;
        case 19:
            setName(0x1698, 0x68DAC8u); // "return RwReal"
            break;
        case 20:
            setName(0x1668, 0x68DAC8u); // "return RwReal"
            break;
        case 21:
            setName(0x1670, 0x68DAC8u); // "return RwReal"
            break;
        case 22:
            setName(0x1678, 0x68DAC8u); // "return RwReal"
            break;
        case 23:
            setName(0x1680, 0x68DAC8u); // "return RwReal"
            break;
        case 24:
            setName(0x1688, 0x68DAC8u); // "return RwReal"
            break;
        case 25:
            setName(0x1690, 0x68DAC8u); // "return RwReal"
            break;
        case 26:
            setName(0x16A0, 0x68DAC8u); // "return RwReal"
            break;
        case 27:
            setName(0x16A8, 0x68DAC8u); // "return RwReal"
            break;
        case 28:
            setName(0x16B0, 0x68DAC8u); // "return RwReal"
            break;
        case 29:
            setName(0x16B8, 0x68DAC8u); // "return RwReal"
            break;
        case 38:
            setName(0x14C4, 0x68D8A0u); // "RwMatrix*"
            break;
        case 39:
            g.st32(obj + 0x1504, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 40:
            copyFloat(0x1508);
            break;
        case 41:
            copyFloat(0x150C);
            break;
        case 42:
            copyFloat(0x1510);
            break;
        case 43:
            g.st32(obj + 0x1514, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 44:
            copyFloat(0x1518);
            break;
        case 45:
            copyFloat(0x151C);
            break;
        case 46:
            copyFloat(0x1520);
            break;
        case 47:
            g.stf(g.ld32(0x338AC0u) + 0x128, g.ldf(r + 8));
            break;
        case 48:
            halfAngle(0x12C);
            break;
        case 49:
            halfAngle(0x130);
            break;
        case 50:
            copyFloat(0x19A8);
            break;
        case 51:
            copyFloat(0x19AC);
            break;
        case 52:
            copyFloat(0x19B0);
            break;
        case 53:
            copyFloat(0x19B4);
            break;
        case 54:
            copyFloat(0x19B8);
            break;
        case 55:
            copyFloat(0x19BC);
            break;
        case 56:
            copyFloat(0x19C0);
            break;
        case 57:
            copyFloat(0x1A08);
            break;
        case 58:
            copyFloat(0x1A0C);
            break;
        case 59:
            copyFloat(0x1A10);
            break;
        case 60:
            copyFloat(0x1A14);
            break;
        case 61:
            copyFloat(0x1A18);
            break;
        case 62:
            copyFloat(0x1A1C);
            break;
        case 63:
            copyFloat(0x1A20);
            break;
        case 64:
            copyFloat(0x1ABC);
            copyFloat(0x1AC0);
            break;
        case 65:
            copyFloat(0x1AD0);
            break;
        case 66:
            copyFloat(0x1AD4);
            break;
        case 67:
            copyFloat(0x1AD8);
            break;
        case 68:
            copyFloat(0x1ADC);
            break;
        case 69:
            copyFloat(0x1AC4);
            break;
        case 70:
            copyFloat(0x1AC8);
            break;
        case 71:
            copyFloat(0x1AE0);
            break;
        case 72:
            g.st32(obj + 0x1B2C, g.ld32(r + 8));
            break;
        case 73:
            copyFloat(0x1B3C);
            break;
        case 74:
            copyFloat(0x1B40);
            break;
        case 75:
            copyFloat(0x1B44);
            break;
        case 76:
            copyFloat(0x1B34);
            break;
        case 77:
            copyFloat(0x1B38);
            break;
        case 78:
            copyFloat(0x1AE4);
            break;
        case 79:
            copyFloat(0x1AE8);
            break;
        case 80:
            copyFloat(0x1AEC);
            break;
        case 81:
            copyFloat(0x1AF0);
            break;
        case 82:
            g.st32(obj + 0x1AF4, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 83:
            g.st32(obj + 0x1AF8, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8}));
            break;
        case 84:
            copyFloat(0x1B1C);
            break;
        case 85:
            copyFloat(0x1B20);
            break;
        case 86:
            copyFloat(0x1B24);
            break;
        case 87:
            copyFloat(0x1B0C);
            break;
        case 88:
            copyFloat(0x1B10);
            break;
        case 89:
            copyFloat(0x1B14);
            break;
        case 90:
            copyFloat(0x1B18);
            break;
        case 93:
            copyFloat(0x1954);
            break;
        case 94:
            copyFloat(0x1BD0);
            break;
        case 95:
            copyFloat(0x1BD4);
            break;
        case 96:
            copyFloat(0x1BD8);
            break;
        case 97:
            copyFloat(0x1BDC);
            break;
        case 98:
            copyFloat(0x1BE0);
            break;
        default: // kinds 2, 3, 30-37, 91, 92 and above 98 are not read here
            break;
        }
        next();
    }

    // the records under the second key: kind 8 gives +0xBD8
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4660u)});
    while (g.ld32(record()) != 0)
    {
        const uint32_t r = record();
        if (g.ld32(r + 4) == 8)
            g.stf(obj + 0xBD8, g.ldf(r + 8));
        next();
    }

    // the records under the third key: each of kind 0 goes to the object's method at +0x2B8
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(record()) != 0)
    {
        const uint32_t r = record();
        if (g.ld32(r + 4) == 0)
        {
            const uint32_t extra = g.ld32(obj + 0xE4) != 0 ? g.ld32(obj + 0xD8) : 0;
            const uint32_t vtable = g.ld32(obj + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2B8));
            const uint32_t method = g.ld32(vtable + 0x2BC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {obj + delta, r + 8, extra});
        }
        next();
    }

    call(rdram, ctx, runtime, 0x137D50u, {obj, x});
    call(rdram, ctx, runtime, 0x138B78u, {obj, x});

    // values the linked object +0xC gives (those not below 0) win over the records
    const uint32_t linked = g.ld32(obj + 0xC);
    auto take = [&](uint32_t from, uint32_t to) {
        const float v = g.ldf(linked + from);
        const float kept = setCC(ctx, FPU_C_LE_S(0.0f, v)) ? v : g.ldf(obj + to);
        g.stf(obj + to, kept);
        return kept;
    };
    g.stf(obj + 0x1ABC, take(0x130, 0x1AC0));
    take(0x134, 0x1AD0);
    take(0x138, 0x1AD4);
    take(0x13C, 0x1AC4);
    ctx->f[0] = take(0x140, 0x1AC8);
    ctx->f[1] = 0.0f;
    ret(ctx, linked);
}
} // namespace fn_0012d9e8

// ===== 0x12E2A0 OnPlayerMessage_12E2A0 (was 0012e2a0_OnPlayerMessage_12E2A0.cpp) =====
// 0x12E2A0 OnPlayerMessage_12E2A0(player, message): the player's message handler. A message is its kind +0 (a named
// ref, compared with
// the refs the player constructor names) and its data +4. The frame updates *0x6F8880 / *0x6F8898, unless
// IsSet_180F90 says so or the handle *0x6CBD10 answers through +4, first run the heartbeat, lock-on and blend updates
// with the time at data +8. Then the character handler OnMessage_120F98 runs, and by kind: GetPlayer answers the
// player in the data; PlayerHeartBeat1 / 2 (while *0x33870C's +0x38 is set and the game state *0x339168's +0x150 is
// 0x1B or 1), with health +0xBDC / +0xBD8 at most +0x1AEC, play the heartbeat +0x1AF4 / +0x1AF8 at a strength from
// +0x1AF0 up to 1 and tell the rumble handles *0x6CBDB8 (and *0x6CBDC8); *0x6B4600 / *0x6B4608 start and land a fall
// (+0x1B70, the method +0x2A0 with +0x1B7C, +0x1B74 when dead); the frame update also counts the play time (and the
// timer 8 while the torch +0x1988 is on and *0x338474 or *0x338478) and, when the method +0x160 says so, falls out
// of the world below -750; RespotPlayer / FMARespotPlayer go to the method +0x1C0; Enable / DisablePlayerCombat set
// +0x1870; EnablePlayerControl sets +0x1874 from its bool (marking +0x1860 / +0x1864 when it comes on);
// EnablePlayerRender shows or hides the body (ForEachChild_13BBC0, CallOnField8_14D098 on the weapon +0x16C0,
// +0x198C); KillPlayerWithExplosion (OnHit_123F00); PlayerTorchOn / Off set +0x1988 and PlayerTorchCreated tells
// the matching one; Radio / ScreenStaticEnable / Disable set +0x1524 / +0x1528; *0x6CBD80 refreshes the weapon;
// *0x6CBD88 breaks it (its attach point, Spawn_139030 and "WeaponBreak" unless it is a kind 2 / 10 item,
// ScatterPieces_14C110 with the velocity +0x1B60 when it is fast enough); OneShotDestroyed uses up the item;
// GetPlayerAttackAnim answers the current animation entry; *0x6CBCF0 ends control and tells PlayerTorchOn;
// *0x6CBCF8 (in the "IGCState" entry) takes the facing from the quaternion of animation entry 0 into +0x1880 /
// +0x1890 / +0x18A0 and gives control back; *0x6BF8E8, *0x6BF8F0, *0x6BF8F8 and *0x6BF900 set +0xF5C (10000 or 1),
// +0xF64, +0xE80 (2 or 1) and full health; *0x6BF910 calls the method +0x2A0 with 1000; *0x6F8868 marks +0x1860 /
// +0x1864.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012e2a0 {
PS2X_DECOMP(0x12E2A0, OnPlayerMessage_12E2A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), message = arg(ctx, 1);
    const Frame frame(ctx, 0x160);
    const uint32_t weapon = self + 0x16C0, entries = self + 0x310;
    auto none = [&] { return g.ld32(0x701A70u); }; // the empty handle
    auto data = [&] { return g.ld32(message + 4); };
    auto is = [&](uint32_t kindAt) { return g.ld32(message) == g.ld32(kindAt); };
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    // a method (offset, address) at the player's vtable +0x34 + slot, on the player + offset
    auto method = [&](uint32_t slot, std::initializer_list<uint32_t> more = {}) {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        uint32_t a = 5;
        for (const uint32_t v : more)
            setReg(ctx, a++, v);
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {self + delta});
    };
    // tell a handle (unless it is the empty one or has nobody) a note of handle and value, at `note` on the stack;
    // returns false (and v0 as the game leaves it) when nobody was told
    auto tell = [&](uint32_t handle, uint32_t note, uint32_t value) {
        if (handle == none())
        {
            setReg(ctx, 2, handle);
            return false;
        }
        if (g.ld32(handle) == 0)
        {
            setReg(ctx, 2, 0);
            return false;
        }
        g.st32(note, handle);
        g.st32(note + 4, value);
        call(rdram, ctx, runtime, 0x1FF460u, {note});
        return true;
    };
    auto setFlags = [&] {
        g.st32(self + 0x1864, 1);
        g.st32(self + 0x1860, 1);
    };

    // updates: the heartbeat, lock-on and blend, unless held up
    if (is(0x6F8880u) || is(0x6F8898u))
    {
        if (call(rdram, ctx, runtime, 0x180F90u, {self, g.ld32(message)}) == 0)
        {
            const uint32_t answer = frame.at(0);
            const uint32_t handle = g.ld32(0x6CBD10u);
            g.st32(answer, handle);
            g.st32(answer + 4, 0);
            if (handle != none() && g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {answer});
            if (g.ld32(answer + 4) == 0)
            {
                const uint32_t time = data();
                ctx->f[12] = g.ldf(time + 8);
                call(rdram, ctx, runtime, 0x136148u, {self});
                ctx->f[12] = g.ldf(time + 8);
                call(rdram, ctx, runtime, 0x132890u, {self});
                ctx->f[12] = g.ldf(time + 8);
                call(rdram, ctx, runtime, 0x133068u, {self});
            }
        }
    }
    call(rdram, ctx, runtime, 0x120F98u, {self, message});

    const uint32_t kind = g.ld32(message);
    setReg(ctx, 5, kind);
    if (kind == g.ld32(0x6B45E0u)) // GetPlayer
    {
        g.st32(message + 4, self);
        ret(ctx, 0x6B0000u);
        return;
    }
    const uint32_t lowHealthNear = g.ld32(0x6B4710u);
    setReg(ctx, 6, lowHealthNear);
    if (kind == lowHealthNear || kind == g.ld32(0x6B4718u)) // PlayerHeartBeat1 / 2: the heartbeat
    {
        if (g.ld32(g.ld32(0x33870Cu) + 0x38) == 0)
        {
            ret(ctx, 0x340000u);
            return;
        }
        const uint32_t state = g.ld32(g.ld32(0x339168u) + 0x150);
        if (state != 0x1B && state != 1)
        {
            ret(ctx, 1);
            return;
        }
        const float full = g.ldf(self + 0xBD8);
        const float health = FPU_DIV_S(g.ldf(self + 0xBDC), full), limit = g.ldf(self + 0x1AEC);
        if (!setCC(ctx, FPU_C_LE_S(health, limit)))
        {
            ctx->f[0] = full;
            ret(ctx, 1);
            return;
        }
        const bool near = kind == lowHealthNear;
        const float least = g.ldf(self + 0x1AF0);
        const float t = FPU_DIV_S(FPU_SUB_S(health, limit), FPU_SUB_S(0.0f, limit));
        const float wanted = FPU_ADD_S(least, FPU_MUL_S(FPU_SUB_S(1.0f, least), t));
        float strength = wanted;
        if (setCC(ctx, FPU_C_LE_S(wanted, least)))
            strength = least;
        else if (setCC(ctx, FPU_C_LE_S(1.0f, wanted)))
            strength = 1.0f;
        const uint32_t effect = near ? self + 0x1AF4 : self + 0x1AF8;
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {self});
        call(rdram, ctx, runtime, 0x10F1F0u, {entries, g.ld32(effect), where});
        ctx->f[12] = strength;
        call(rdram, ctx, runtime, 0x10F2A8u, {entries, g.ld32(effect)});
        const float shake = FPU_MUL_S(strength, g.ldf(self + 0x1B0C));
        const uint32_t pad = frame.at(0), rumble = frame.at(0x10);
        if (near)
        {
            g.stf(rumble + 4, shake);
            g.stf(rumble + 8, g.ldf(self + 0x1B10));
            g.stf(rumble + 0xC, g.ldf(self + 0x1B14));
            g.st32(rumble, 0);
            ctx->f[0] = shake;
            tell(g.ld32(0x6CBDB8u), frame.at(0x20), rumble);
            retVoid(ctx);
            return;
        }
        g.stf(pad + 8, -1.0f);
        g.stf(pad + 4, shake);
        g.st32(pad, 0);
        g.st32(pad + 0xC, 0);
        tell(g.ld32(0x6CBDB8u), rumble, pad);
        const float far = g.ldf(self + 0x1B18);
        g.stf(rumble + 4, far);
        g.st32(rumble, 0);
        ctx->f[0] = far;
        const uint32_t second = g.ld32(0x6CBDC8u);
        if (second == none())
            setReg(ctx, 2, 0x6D0000u);
        else
            tell(second, frame.at(0x30), rumble);
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6B4600u)) // a fall starts
    {
        g.st32(self + 0x1874, 0);
        g.st32(self + 0x1B70, 1);
        ret(ctx, 1);
        return;
    }
    if (kind == g.ld32(0x6B4608u)) // a fall lands
    {
        if (g.ld32(self + 0x1B70) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(self + 0x1874) == 0)
            setFlags();
        g.st32(self + 0x1874, 1);
        g.st32(self + 0x1B70, 0);
        ctx->f[12] = g.ldf(self + 0x1B7C);
        method(0x2A0);
        const float health = g.ldf(self + 0xBDC);
        if (setCC(ctx, FPU_C_LE_S(health, 0.0f)))
            g.st32(self + 0x1B74, 1);
        g.stf(self + 0x1B7C, 0.0f);
        ctx->f[0] = health;
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6F8880u)) // the frame update: the play time, and falling out of the world
    {
        const uint32_t time = data();
        ctx->f[12] = g.ldf(time + 4);
        call(rdram, ctx, runtime, 0x136EB0u, {});
        if (g.ld32(self + 0x1988) != 0 && (g.ld32(0x338474u) != 0 || g.ld32(0x338478u) != 0))
        {
            call(rdram, ctx, runtime, 0x17E428u, {8});
            ctx->f[12] = FPU_ADD_S(ctx->f[0], g.ldf(time + 4));
            call(rdram, ctx, runtime, 0x17E440u, {8});
        }
        if (method(0x160) == 0)
        {
            retVoid(ctx);
            return;
        }
        const uint32_t body = g.ld32(self + 0x40);
        const float height = g.ldf(body + 0x44);
        if (setCC(ctx, FPU_C_LT_S(height, -750.0f)))
        {
            ctx->f[12] = 1000.0f;
            method(0x2A0);
        }
        else
        {
            ctx->f[0] = height;
            setReg(ctx, 2, body);
        }
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6BEEA8u) || kind == g.ld32(0x6BF950u)) // RespotPlayer, FMARespotPlayer
    {
        method(0x1C0, {data()});
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6B46B0u)) // EnablePlayerCombat
    {
        g.st32(self + 0x1870, 1);
        ret(ctx, 1);
        return;
    }
    if (kind == g.ld32(0x6B46B8u)) // DisablePlayerCombat
    {
        g.st32(self + 0x1870, 0);
        ret(ctx, 0x6B0000u);
        return;
    }
    setReg(ctx, 4, kind);
    if (kind == g.ld32(0x6B46C8u)) // EnablePlayerControl, from its bool
    {
        const uint32_t p = data();
        const uint32_t action = p != 0 ? g.ld32(p) : 0;
        if (action == 0)
        {
            g.st32(self + 0x1874, 0);
            ret(ctx, kind);
            return;
        }
        const uint32_t current = g.ld32(self + 0x1874);
        if (current != 0)
        {
            g.st32(self + 0x1874, action);
            ret(ctx, current);
            return;
        }
        g.st32(self + 0x1860, 1);
        g.st32(self + 0x1864, 1);
        g.st32(self + 0x1874, action);
        ret(ctx, 1);
        return;
    }
    if (kind == g.ld32(0x6BF948u))
    {
        ret(ctx, 0x6B0000u);
        return;
    }
    if (kind == g.ld32(0x6B46C0u)) // EnablePlayerRender: show or hide the body
    {
        const uint32_t children = g.ld32(self + 0xC4);
        if (children == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t p = data();
        const uint32_t shown = p != 0 ? g.ld32(p) : 0;
        call(rdram, ctx, runtime, 0x13BBC0u, {self, children, shown});
        call(rdram, ctx, runtime, 0x14D098u, {weapon, shown});
        g.st32(self + 0x198C, shown ^ 1);
        ret(ctx, shown ^ 1);
        return;
    }
    if (kind == g.ld32(0x6B46F0u)) // KillPlayerWithExplosion
    {
        const uint32_t hit = frame.at(0), at = frame.at(0x10);
        g.st32(hit, 0);
        g.st32(hit + 4, 0x110);
        copy3(at, call(rdram, ctx, runtime, 0x13C330u, {self}), 3, 5);
        const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {self});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(at + o, FPU_ADD_S(g.ldf(at + o), g.ldf(facing + o)));
        g.st32(self + 0x1980, 1);
        ctx->f[12] = asFloat(0x4B189680u); // 10000000
        call(rdram, ctx, runtime, 0x123F00u, {self, 0, at, hit, 0});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 6, 0x6B46F8u);
    if (kind == g.ld32(0x6B46F8u)) // PlayerTorchOn
    {
        g.st32(self + 0x1988, 1);
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 5, 0x6B4700u);
    if (kind == g.ld32(0x6B4700u)) // PlayerTorchOff
    {
        g.st32(self + 0x1988, 0);
        ret(ctx, kind);
        return;
    }
    if (kind == g.ld32(0x6B4708u)) // PlayerTorchCreated: tell the torch ref that matches
    {
        const uint32_t handle = g.ld32(g.ld32(self + 0x1988) != 0 ? 0x6B46F8u : 0x6B4700u);
        tell(handle, frame.at(0), 0);
        retVoid(ctx);
        return;
    }
    // Radio / ScreenStaticEnable / Disable
    static const uint32_t kSwitches[][3] = {
        {0x6B4720u, 0x1524, 1}, {0x6B4728u, 0x1524, 0}, {0x6B4730u, 0x1528, 1}, {0x6B4738u, 0x1528, 0}};
    static const uint32_t kSwitchV0[] = {1, 0x6B0000u, 1, 0x6D0000u}; // v0 as each case leaves it
    for (uint32_t i = 0; i < 4; ++i)
        if (kind == g.ld32(kSwitches[i][0]))
        {
            g.st32(self + kSwitches[i][1], kSwitches[i][2]);
            ret(ctx, kSwitchV0[i]);
            return;
        }
    if (kind == g.ld32(0x6CBD80u)) // refresh the weapon
    {
        const uint32_t with = data();
        call(rdram, ctx, runtime, 0x14D308u, {weapon});
        call(rdram, ctx, runtime, 0x14D2C0u, {weapon, self, with});
        method(0xC8);
        retVoid(ctx);
        return;
    }
    const uint32_t items = 0x338B2Cu;
    if (kind == g.ld32(0x6CBD88u)) // the weapon breaks
    {
        const uint32_t item = data();
        if (item != 0 && call(rdram, ctx, runtime, 0x14D140u, {weapon}) != 0)
        {
            const uint32_t point = call(rdram, ctx, runtime, 0x14D140u, {weapon}) != 0
                                       ? call(rdram, ctx, runtime, 0x14D140u, {weapon}) + 0x30
                                       : call(rdram, ctx, runtime, 0x13C330u, {self});
            const uint32_t info = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(items), item});
            const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {entries, g.ld32(info + 0xA4)});
            call(rdram, ctx, runtime, 0x10F1F0u, {entries, entry, point});
            call(rdram, ctx, runtime, 0x190318u, {g.ld32(items), item});
        }
        const uint32_t velocity = self + 0x1B60;
        uint32_t pieces = 0;
        // (the game reads the item's +0x50 / +0x54 even with no item)
        if (g.ld32(item + 0x50) == 2 && g.ld32(item + 0x54) == 10)
        {
            const float x = g.ldf(velocity), y = g.ldf(velocity + 4), z = g.ldf(velocity + 8);
            const float speed = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
            if (setCC(ctx, FPU_C_LT_S(asFloat(0x3C23D70Au), speed))) // 0.01
                pieces = velocity;
        }
        else
        {
            call(rdram, ctx, runtime, 0x139030u, {self});
            method(0xB0, {0x68DC70u}); // "WeaponBreak"
        }
        call(rdram, ctx, runtime, 0x14C110u, {weapon, pieces});
        g.st32(velocity + 4, 0);
        g.st32(velocity + 8, 0);
        g.st32(velocity, 0);
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6B4740u)) // OneShotDestroyed: the item is used up
    {
        g.st32(self + 0x1B5C, 0);
        const uint32_t itemAt = frame.at(0xD0);
        const uint32_t list = g.ld32(items);
        g.st32(itemAt, data());
        if (g.ld32(itemAt) != 0)
        {
            const uint32_t point = call(rdram, ctx, runtime, 0x14D160u, {weapon}) != 0
                                       ? call(rdram, ctx, runtime, 0x14D160u, {weapon}) + 0x30
                                       : call(rdram, ctx, runtime, 0x13C330u, {self});
            const uint32_t info = call(rdram, ctx, runtime, 0x1902E0u, {list, g.ld32(itemAt)});
            const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {entries, g.ld32(info + 0xA4)});
            call(rdram, ctx, runtime, 0x10F1F0u, {entries, entry, point});
            call(rdram, ctx, runtime, 0x190318u, {g.ld32(items), g.ld32(itemAt)});
        }
        call(rdram, ctx, runtime, 0x18F520u, {list, 0});
        if (g.ld32(itemAt) != 0)
            call(rdram, ctx, runtime, 0x190828u, {list, itemAt, 1});
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6B46E8u)) // GetPlayerAttackAnim: the current animation entry
    {
        const uint32_t anim = self + 0x320;
        uint32_t entry = 0xFFFFFFFFu;
        if (((g.ld32(anim + 0x83C) >> 15) & 1) == 0)
            entry = g.ld32(g.ld32(anim + 0x80C) * 4 + g.ld32(anim + 0x848));
        const uint32_t out = data();
        g.st32(out, entry);
        ret(ctx, out);
        return;
    }
    if (kind == g.ld32(0x6CBCF0u)) // control ends
    {
        const uint32_t p = data();
        if (p != 0)
            g.st32(self + 0x1878, g.ld32(p + 4));
        g.st32(self + 0x1870, 0);
        g.st32(self + 0x1874, 0);
        call(rdram, ctx, runtime, 0x18F520u, {g.ld32(items), 0});
        const uint32_t handle = g.ld32(0x6B46F8u);
        if (handle == none())
            ret(ctx, 0x700000u);
        else
        {
            tell(handle, frame.at(0), 0);
            retVoid(ctx);
        }
        return;
    }
    if (kind == g.ld32(0x6CBCF8u)) // a cutscene pose: facing from animation entry 0, then control back
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {self + 0x320});
        if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x338358u), name}) != 0) // "IGCState"
        {
            uint32_t q = 0;
            const uint32_t anim = g.ld32(self + 0x198);
            if (anim != 0)
            {
                const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {self, 0});
                if (index != 0xFFFFFFFFu)
                {
                    const uint32_t base = g.ld32(self + 0x198);
                    q = base + index * g.ld32(base + 0x24) + 0x4C;
                }
            }
            if (q != 0)
            {
                // the quaternion (x, y, z, w) at +8 as a rotation matrix at sp+0x40
                const float x = g.ldf(q + 8), y = g.ldf(q + 0xC), z = g.ldf(q + 0x10), w = g.ldf(q + 0x14);
                const float xyz = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
                const float lengthSq = FPU_ADD_S(FPU_MUL_S(w, w), xyz);
                const float s = FPU_DIV_S(2.0f, lengthSq);
                const float xs = FPU_MUL_S(x, s), ys = FPU_MUL_S(y, s), zs = FPU_MUL_S(z, s);
                const float wx = FPU_MUL_S(xs, w), wy = FPU_MUL_S(ys, w), wz = FPU_MUL_S(zs, w);
                const float xx = FPU_MUL_S(x, xs), yy = FPU_MUL_S(y, ys), zz = FPU_MUL_S(z, zs);
                const float yz = FPU_MUL_S(y, zs), xz = FPU_MUL_S(z, xs), xy = FPU_MUL_S(x, ys);
                const float kept[] = {xs, ys, zs, 0, wx, wy, wz, 0, xx, yy, zz};
                for (uint32_t i = 0; i < 11; ++i)
                    if (i != 3 && i != 7)
                        g.stf(frame.at(i * 4), kept[i]);
                g.stf(frame.at(0xC0), yz);
                g.stf(frame.at(0xC4), xz);
                g.stf(frame.at(0xC8), xy);
                const uint32_t m = frame.at(0x40);
                const float rows[] = {FPU_SUB_S(1.0f, FPU_ADD_S(yy, zz)), FPU_ADD_S(xy, wz), FPU_SUB_S(xz, wy), 0,
                                      FPU_SUB_S(xy, wz), FPU_SUB_S(1.0f, FPU_ADD_S(zz, xx)), FPU_ADD_S(yz, wx), 0,
                                      FPU_ADD_S(xz, wy), FPU_SUB_S(yz, wx), FPU_SUB_S(1.0f, FPU_ADD_S(xx, yy))};
                for (uint32_t i = 0; i < 11; ++i)
                    if (i != 3 && i != 7)
                        g.stf(m + i * 4, rows[i]);
                g.st32(m + 0xC, 3); // the matrix flags
                g.st32(m + 0x30, 0);
                g.st32(m + 0x34, 0);
                g.st32(m + 0x38, 0);
                const uint32_t product = frame.at(0x80), facing = self + 0x1880;
                const uint32_t frameAt = call(rdram, ctx, runtime, 0x101A60u, {self, g.ld32(self + 0x210)});
                call(rdram, ctx, runtime, 0x24B670u, {product, m, frameAt});
                copy3(facing, product + 0x20, 2, 3);
                g.st32(facing + 4, 0); // flat
                call(rdram, ctx, runtime, 0x1190B0u, {facing, facing});
                const float length = FPU_SQRT_S(ctx->f[0]);
                const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(facing + o, FPU_MUL_S(g.ldf(facing + o), scale));
                copy3(self + 0x1890, facing, 6, 7);
                copy3(self + 0x18A0, self + 0x1890, 4, 5);
                g.st32(self + 0x18D0, 1);
            }
        }
        const uint32_t list = g.ld32(items);
        call(rdram, ctx, runtime, 0x18F520u, {list, g.ld32(list + 0x70)});
        const uint32_t current = g.ld32(self + 0x1874);
        if (current == 0)
            setFlags();
        for (const uint32_t off : {0x1864u, 0x1874u, 0x1870u, 0x1878u, 0x1860u})
            g.st32(self + off, 1);
        ret(ctx, current);
        return;
    }
    if (kind == g.ld32(0x6BF8E8u))
    {
        const uint32_t on = data();
        ctx->f[0] = on != 0 ? 10000.0f : 1.0f;
        g.stf(self + 0xF5C, ctx->f[0]);
        ret(ctx, on);
        return;
    }
    if (kind == g.ld32(0x6BF8F0u))
    {
        g.st32(self + 0xF64, data() != 0 ? 1 : 0);
        ret(ctx, 1);
        return;
    }
    if (kind == g.ld32(0x6BF8F8u))
    {
        const uint32_t on = data();
        ctx->f[0] = on != 0 ? 2.0f : 1.0f;
        g.stf(self + 0xE80, ctx->f[0]);
        ret(ctx, on);
        return;
    }
    if (kind == g.ld32(0x6BF900u)) // full health
    {
        const uint32_t on = data();
        if (on != 0)
        {
            ctx->f[0] = g.ldf(self + 0xBD8);
            g.stf(self + 0xBDC, ctx->f[0]);
        }
        ret(ctx, on);
        return;
    }
    if (kind == g.ld32(0x6BF910u))
    {
        ctx->f[12] = 1000.0f;
        method(0x2A0);
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6F8868u))
        setFlags();
    ret(ctx, kind == g.ld32(0x6F8868u) ? 1 : 0x700000u);
}
} // namespace fn_0012e2a0

// ===== 0x12F020 GetMove_12F020 (was 0012f020_GetMove_12F020.cpp) =====
// 0x12F020 GetMove_12F020(obj, outX, outZ, outLen): all three start at 0; unless +0x1BB0 is set, the messages
// +0x1630 and +0x1638 are asked (func_1FF460 (0x1FF460), answer in the second word) and their non-zero answers go to
// *outZ
// and *outX; func_137650 (0x137650)(obj, outX, outZ); *outLen = the length sqrt(x*x + z*z) (also stored before the
// root).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012f020 {
PS2X_DECOMP(0x12F020, GetMove_12F020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), outX = arg(ctx, 1), outZ = arg(ctx, 2), outLen = arg(ctx, 3);
    const Frame frame(ctx, 0x80);
    const uint32_t askA = frame.at(0), askB = frame.at(0x10);
    ctx->f[0] = 0.0f;
    g.stf(outZ, ctx->f[0]);
    g.stf(outX, ctx->f[0]);
    g.stf(outLen, ctx->f[0]);
    const uint32_t busy = g.ld32(obj + 0x1BB0);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    for (const uint32_t m : {askA, askB})
    {
        const uint32_t to = g.ld32(obj + (m == askA ? 0x1630 : 0x1638));
        g.st32(m, to);
        g.st32(m + 4, 0);
        if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {m});
    }
    ctx->f[0] = g.ldf(askA + 4);
    if (g.ld32(askA + 4) != 0)
        g.stf(outZ, ctx->f[0]);
    ctx->f[0] = g.ldf(askB + 4);
    if (g.ld32(askB + 4) != 0)
        g.stf(outX, ctx->f[0]);
    const uint32_t v0 = call(rdram, ctx, runtime, 0x137650u, {obj, outX, outZ});
    ctx->f[0] = FPU_MUL_S(g.ldf(outX), g.ldf(outX));
    ctx->f[1] = FPU_MUL_S(g.ldf(outZ), g.ldf(outZ));
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    g.stf(outLen, ctx->f[0]);
    ctx->f[0] = FPU_SQRT_S(ctx->f[0]);
    g.stf(outLen, ctx->f[0]);
    ret(ctx, v0);
}
} // namespace fn_0012f020

// ===== 0x12F140 UpdateStrafe_12F140 (was 0012f140_UpdateStrafe_12F140.cpp) =====
// 0x12F140 UpdateStrafe_12F140(obj, f12 = dt): the player's move direction and strafing. With flag 0x2000 of the
// animation's +0x83C and a lock-on target (+0x153C), or flag 0x4 and a target (+0x1538), the flat way to it from the
// player (GetPart40Vec40_13C308, GetPart40_13C330, normalised with Dot3_1190B0 and the square root) goes to +0x1880
// and
// +0xCE0 with +0x18D8 = 1 (the second also sets the slot at +0x15C8; GetOrAddNamedSlot1_19FF28). With stick input
// (+0x1940 > 0) the move +0x18A0 = the camera's forward and side (method 0x1F8) times +0x193C and +0x1938, normalised
// (+0x18C0 = their negatives), and it is the way too when there was no target. With flag 0x4 and input above 0.1 the
// strafe slots +0x1600 / +0x1608 (SetEntryValueByName_1A00B8) get +-1 by whichever of the move's dots with the
// frame's
// forward and side rows (+0x40) is larger (forward only, without a target); else both 0. The run slot +0x1618 gets
// the
// move's dot with the facing (GetPart30_13C3C0) times the input, or 0 once that has stayed above 0.1 for longer than
// +0x1954 (counted in +0x1950). With flag 0x100 +0x1600 gets that speed too, the way becomes +0x1890 and the move
// turns
// to it (or away from it when they point apart).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s
// does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012f140 {
PS2X_DECOMP(0x12F140, UpdateStrafe_12F140, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xC0);
    const uint32_t ahead = frame.at(0), side = frame.at(0x10), sum = frame.at(0x30);
    const uint32_t anim = obj + 0x320, way = obj + 0x1880, move = obj + 0x18A0;
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // v normalised in place (a zero one stays zero)
    auto normalise = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), scale));
    };
    // the flat way from the player to a target
    auto wayTo = [&](uint32_t target) {
        call(rdram, ctx, runtime, 0x13C308u, {target + 0x40, way});
        const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {obj});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(way + o, FPU_SUB_S(g.ldf(way + o), g.ldf(at + o)));
        g.st32(way + 4, 0);
        normalise(way);
    };
    auto setValue = [&](uint32_t name, float value) {
        ctx->f[12] = value;
        call(rdram, ctx, runtime, 0x1A00B8u, {anim, name});
    };
    // the move's dot with the facing, times the input
    auto speed = [&]() {
        const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
        const float x = FPU_MUL_S(g.ldf(move + 0), g.ldf(facing + 0)), y = FPU_MUL_S(g.ldf(move + 4), g.ldf(facing + 4));
        const float dot = FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(move + 8), g.ldf(facing + 8)));
        return FPU_MUL_S(dot, g.ldf(obj + 0x1940));
    };

    call(rdram, ctx, runtime, 0x19FF28u, {anim, obj + 0x15C8, 0u});
    g.st32(obj + 0x18D8, 0);
    const uint32_t flags = g.ld32(anim + 0x83C);
    const bool strafing = (flags >> 2) & 1;
    if (((flags >> 13) & 1) != 0 && g.ld32(obj + 0x153C) != 0)
    {
        wayTo(g.ld32(obj + 0x153C));
        copy3(obj + 0xCE0, way);
        g.st32(obj + 0x18D8, 1);
    }
    else if (strafing && g.ld32(obj + 0x1538) != 0)
    {
        wayTo(g.ld32(obj + 0x1538));
        g.st32(obj + 0x18D8, 1);
        copy3(obj + 0xCE0, way);
        call(rdram, ctx, runtime, 0x19FF28u, {anim, obj + 0x15C8, 1u});
    }

    // the move from the stick
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(obj + 0x1940))))
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1F8));
        call(rdram, ctx, runtime, g.ld32(vtable + 0x1FC), {obj + delta, ahead, side});
        const float ky = g.ldf(obj + 0x193C);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(ahead + o, FPU_MUL_S(g.ldf(ahead + o), ky));
        const float kx = g.ldf(obj + 0x1938);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(side + o, FPU_MUL_S(g.ldf(side + o), kx));
        g.stf(obj + 0x18C0, FPU_NEG_S(kx));
        g.stf(obj + 0x18C4, 0.0f);
        g.stf(obj + 0x18C8, FPU_NEG_S(ky));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(sum + o, FPU_ADD_S(g.ldf(ahead + o), g.ldf(side + o)));
        copy3(frame.at(0x20), sum);
        copy3(move, frame.at(0x20));
        normalise(move);
        if (g.ld32(obj + 0x18D8) == 0)
            copy3(way, move);
    }
    g.st32(obj + 0x1A5C, 0);
    g.st32(obj + 0x1A60, 0);

    // strafing: +-1 on the larger of forward and side
    const uint32_t strafeAhead = obj + 0x1600, strafeSide = obj + 0x1608;
    if (strafing && setCC(ctx, FPU_C_LT_S(asFloat(0x3DCCCCCDu), g.ldf(obj + 0x1940))))
    {
        float across, along;
        if (g.ld32(obj + 0x1538) == 0)
        {
            across = g.ldf(obj + 0x1A5C);
            along = 1.0f;
        }
        else
        {
            const uint32_t m = g.ld32(obj + 0x40);
            const float mx = g.ldf(move + 0), my = g.ldf(move + 4), mz = g.ldf(move + 8);
            across = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(mx, g.ldf(m + 0x10)), FPU_MUL_S(my, g.ldf(m + 0x14))),
                               FPU_MUL_S(mz, g.ldf(m + 0x18)));
            along = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(mx, g.ldf(m + 0x30)), FPU_MUL_S(my, g.ldf(m + 0x34))),
                              FPU_MUL_S(mz, g.ldf(m + 0x38)));
        }
        if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(across), FPU_ABS_S(along))))
        {
            const float sign = setCC(ctx, FPU_C_LT_S(0.0f, along)) ? 1.0f : -1.0f;
            setValue(strafeAhead, sign);
            setValue(strafeSide, 0.0f);
            g.stf(obj + 0x1A5C, sign);
            g.stf(obj + 0x1A60, 0.0f);
        }
        else
        {
            const float sign = setCC(ctx, FPU_C_LT_S(0.0f, across)) ? -1.0f : 1.0f;
            setValue(strafeAhead, 0.0f);
            setValue(strafeSide, sign);
            g.stf(obj + 0x1A60, sign);
            g.stf(obj + 0x1A5C, 0.0f);
        }
    }
    else
    {
        setValue(strafeAhead, 0.0f);
        setValue(strafeSide, 0.0f);
    }

    // running: the speed, or 0 once it has run longer than +0x1954
    float run = speed();
    if (setCC(ctx, FPU_C_LT_S(asFloat(0x3DCCCCCDu), run)))
        g.stf(obj + 0x1950, FPU_ADD_S(g.ldf(obj + 0x1950), dt));
    else
        g.st32(obj + 0x1950, 0);
    if (setCC(ctx, FPU_C_LT_S(g.ldf(obj + 0x1954), g.ldf(obj + 0x1950))))
        run = 0.0f;
    setValue(obj + 0x1618, run);
    if (((g.ld32(anim + 0x83C) >> 8) & 1) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    setValue(strafeAhead, speed());
    // the way becomes +0x1890; the move turns to it, or away from it when they point apart
    copy3(way, obj + 0x1890);
    const float wx = g.ldf(way + 0);
    const float xy = FPU_ADD_S(FPU_MUL_S(wx, g.ldf(move + 0)), FPU_MUL_S(g.ldf(way + 4), g.ldf(move + 4)));
    ctx->f[0] = FPU_MUL_S(g.ldf(way + 8), g.ldf(move + 8));
    if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(xy, ctx->f[0]))))
    {
        copy3(move, way);
        setReg(ctx, 2, way);
    }
    else
    {
        g.stf(side + 0, FPU_NEG_S(wx));
        g.stf(side + 4, FPU_NEG_S(g.ldf(way + 4)));
        ctx->f[0] = FPU_NEG_S(g.ldf(way + 8));
        g.stf(side + 8, ctx->f[0]);
        copy3(ahead, side);
        copy3(move, ahead);
        setReg(ctx, 2, g.ld32(ahead + 8));
    }
    retVoid(ctx);
}
} // namespace fn_0012f140

// ===== 0x12F858 UpdateControlAxes_12F858 (was 0012f858_UpdateControlAxes_12F858.cpp) =====
// 0x12F858 UpdateControlAxes_12F858(player, f12 = dt): keeps the stick's forward / side axes steady when the
// camera cuts. The camera's flat forward and side (GetViewAxes_125D90, y cleared, normalised) are compared with the
// view in use (the first override of the camera manager *0x33830C, else its view +8; nothing to do without one):
// when the view changed (+0x1924) the old forward +0x1910 against the new view's axis (GetPart30_13C3C0, or
// GetPart20_13C388 when that is within 0.7 of straight up / down) under +0x1934 means a cut (+0x1920 = 0); with
// the same view a dot under -0.2 means the camera turned round (+0x1920 = 1). The state +0x18DC: 0 takes the axes
// (+0x18F0 forward, +0x1900 side) and goes to 1; 1 follows the camera until a cut; a cut keeps the axes for the
// hold time (+0x18E0 = the view's +0x7C, 0 after a turn round) and remembers the stick +0x1938/+0x193C (state 2);
// 2 runs the hold down while the stick stays within +0x1940 of that (FacingWithin192C_136EE8; leaving it goes back
// to 0) and then blends (3): forward moves toward the camera's by the view's rate +0x80 (1 without a view) each
// frame, side = up x forward, and back to 0 within 0.98 of it. The forward is kept at +0x1910 for next
// time.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not
// 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0012f858 {
PS2X_DECOMP(0x12F858, UpdateControlAxes_12F858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xD0);
    const uint32_t forward = frame.at(0), side = frame.at(0x10), stick = frame.at(0x20), aim = frame.at(0x30);
    const uint32_t was = frame.at(0x40), wasToo = frame.at(0x50), keep = frame.at(0x60);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // v normalised in place (a zero one stays zero); f0 is left as the new x
    auto normalise = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), scale));
        ctx->f[0] = g.ldf(v);
    };
    auto dot3 = [&](uint32_t a, uint32_t b) {
        const float x = FPU_MUL_S(g.ldf(a), g.ldf(b)), y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
        const float z = FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8));
        return FPU_ADD_S(FPU_ADD_S(x, y), z);
    };

    call(rdram, ctx, runtime, 0x125D90u, {player, forward, side});
    g.st32(forward + 4, 0);
    g.st32(side + 4, 0);
    normalise(forward);
    normalise(side);

    // the view in use
    const uint32_t manager = g.ld32(0x33830Cu);
    const uint32_t overrides = g.ld32(manager + 0x1A8);
    uint32_t view = overrides != 0 ? g.ld32(overrides) : 0u;
    if (view == 0)
    {
        const uint32_t slot = manager + g.ld32(manager + 8) * 4;
        view = g.ld32(slot + 0xD8);
        if (view == 0)
        {
            setReg(ctx, 2, slot);
            retVoid(ctx);
            return;
        }
    }

    // a cut (a new view and a different axis), or the camera turned round
    const uint32_t last = g.ld32(player + 0x1924);
    const bool newView = last != 0 && last != view;
    copy3(stick, player + 0x1910);
    uint32_t part = call(rdram, ctx, runtime, 0x13C3C0u, {view});
    copy3(aim, part);
    setReg64(ctx, 7, g.ldu64(part)); // a3, t0: left by the copy
    setReg(ctx, 8, g.ld32(part + 8));
    const float up = g.ldf(aim + 4);
    if (setCC(ctx, FPU_C_LT_S(up, asFloat(0xBF333333u))) || setCC(ctx, FPU_C_LT_S(asFloat(0x3F333333u), up)))
    {
        part = call(rdram, ctx, runtime, 0x13C388u, {view});
        copy3(aim, part);
    }
    const float along = dot3(aim, stick);
    ctx->f[0] = along;
    bool cut = false;
    if (setCC(ctx, FPU_C_LT_S(along, newView ? g.ldf(player + 0x1934) : asFloat(0xBE4CCCCDu))))
    {
        cut = true;
        g.st32(player + 0x1920, newView ? 0u : 1u);
    }

    auto done = [&]() {
        g.st32(player + 0x1924, view);
        copy3(player + 0x1910, forward);
        retVoid(ctx);
    };
    auto hold = [&]() {
        // keep the axes for the hold time and remember the stick
        float time = 0.0f;
        if (g.ld32(player + 0x1920) == 0)
            time = g.ldf(view + 0x7C);
        ctx->f[0] = g.ldf(player + 0x1938);
        g.stf(player + 0x18E0, time);
        g.stf(player + 0x18E4, ctx->f[0]);
        g.stf(player + 0x18E8, g.ldf(player + 0x193C));
        g.st32(player + 0x18DC, 2);
        setReg(ctx, 2, 2);
        done();
    };
    // the stick still where it was when the hold began (+0x18E4) within +0x1940
    auto stickHeld = [&](uint32_t before) {
        g.stf(stick, g.ldf(player + 0x1938));
        g.stf(stick + 4, g.ldf(player + 0x193C));
        g.stu64(aim, g.ldu64(stick));
        g.stu64(before, g.ldu64(player + 0x18E4));
        ctx->f[12] = g.ldf(player + 0x1940);
        return call(rdram, ctx, runtime, 0x136EE8u, {player, aim, before});
    };

    const int32_t state = static_cast<int32_t>(g.ld32(player + 0x18DC));
    if (state == 1)
    {
        if (cut)
        {
            hold();
            return;
        }
        copy3(player + 0x18F0, forward);
        copy3(player + 0x1900, side);
        setReg64(ctx, 2, g.ldu64(forward));
        done();
        return;
    }
    if (state == 0)
    {
        copy3(player + 0x18F0, forward);
        copy3(player + 0x1910, forward);
        copy3(player + 0x1900, side);
        g.st32(player + 0x18DC, 1);
        setReg64(ctx, 2, g.ldu64(forward));
        done();
        return;
    }
    if (state == 2)
    {
        const uint32_t blends = g.ld32(player + 0x1920) == 0 ? g.ld32(view + 0x78) : 0u;
        const uint32_t moved = stickHeld(was);
        if (moved != 0)
        {
            g.st32(player + 0x18DC, 0);
            done();
            return;
        }
        if (cut)
        {
            hold();
            return;
        }
        if (blends != 0)
        {
            // run the hold time down
            const float time = FPU_SUB_S(g.ldf(player + 0x18E0), dt);
            g.stf(player + 0x18E0, time);
            ctx->f[0] = time;
            if (setCC(ctx, FPU_C_LE_S(time, 0.0f)))
            {
                g.stf(player + 0x18E0, 0.0f);
                g.st32(player + 0x18DC, 3);
                setReg(ctx, 2, 3);
            }
        }
        done();
        return;
    }
    if (state != 3)
    {
        setReg(ctx, 2, state < 2 ? 2u : 3u);
        done();
        return;
    }

    // 3: blend the forward toward the camera's
    ctx->f[0] = g.ldf(player + 0x1938);
    const uint32_t moved = stickHeld(wasToo);
    if (moved != 0)
    {
        g.st32(player + 0x18DC, 0);
        done();
        return;
    }
    const float rate = view != 0 ? g.ldf(view + 0x80) : 1.0f;
    copy3(aim, forward);
    g.stf(aim + 0, FPU_MUL_S(g.ldf(aim + 0), rate));
    g.stf(aim + 4, FPU_MUL_S(g.ldf(aim + 4), rate));
    g.stf(aim + 8, FPU_MUL_S(g.ldf(aim + 8), rate));
    const float rest = FPU_SUB_S(1.0f, rate);
    const uint32_t axes = player + 0x18F0;
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(keep + o, FPU_MUL_S(g.ldf(axes + o), rest));
    copy3(was, keep);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(aim + o, FPU_ADD_S(g.ldf(aim + o), g.ldf(was + o)));
    const float x = g.ldf(aim), y = g.ldf(aim + 4), z = g.ldf(aim + 8);
    const float lengthSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    if (setCC(ctx, FPU_C_LT_S(asFloat(0x38D1B717u), lengthSq))) // 0.0001
        normalise(aim);
    else
        copy3(aim, forward);
    copy3(axes, aim);
    // side = up x forward
    g.st32(was + 0, 0);
    g.stf(was + 4, 1.0f);
    g.st32(was + 8, 0);
    const float ux = g.ldf(was), uy = g.ldf(was + 4), uz = g.ldf(was + 8);
    g.stf(player + 0x1900, FPU_SUB_S(FPU_MUL_S(uy, g.ldf(axes + 8)), FPU_MUL_S(g.ldf(axes + 4), uz)));
    g.stf(player + 0x1904, FPU_SUB_S(FPU_MUL_S(g.ldf(axes), uz), FPU_MUL_S(ux, g.ldf(axes + 8))));
    g.stf(player + 0x1908, FPU_SUB_S(FPU_MUL_S(ux, g.ldf(axes + 4)), FPU_MUL_S(uy, g.ldf(axes))));
    const float close = dot3(axes, forward);
    ctx->f[0] = close;
    if (setCC(ctx, FPU_C_LT_S(asFloat(0x3F7AE148u), close))) // 0.98: caught up
        g.st32(player + 0x18DC, 0);
    setReg(ctx, 2, axes);
    done();
}
} // namespace fn_0012f858

// ===== 0x130028 PlaceSound_130028 (was 00130028_PlaceSound_130028.cpp) =====
// 0x130028 PlaceSound_130028(obj): finds the bone +0x14CC first when it is 0 (func_101A60 (0x101A60)(obj,
// func_101A20 (0x101A20)(obj, 0x1B)), giving up when none); builds a position on the stack from it (func_24B670
// (0x24B670)(buf, bone, obj->+0x40 + 0x10) and func_24B6F0 (0x24B6F0)(buf, buf)); then sends {obj->+0x14C4, buf} and
// {*0x6B4790, buf} to func_1FF460 (0x1FF460), each unless the handle is the "none" handle *0x701A70 or its word +0 is
// 0
#include "ps2x_decomp.h"
namespace fn_00130028 {
PS2X_DECOMP(0x130028, PlaceSound_130028, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    if (g.ld32(obj + 0x14CC) == 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x101A20u, {obj, 0x1B});
        const uint32_t bone = call(rdram, ctx, runtime, 0x101A60u, {obj, r});
        g.st32(obj + 0x14CC, bone);
        if (bone == 0)
        {
            retVoid(ctx);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x24B670u, {frame.at(0), g.ld32(obj + 0x14CC), g.ld32(obj + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x24B6F0u, {frame.at(0), frame.at(0)});
    const uint32_t handle = g.ld32(obj + 0x14C4);
    g.st32(frame.at(0x40), handle);
    g.st32(frame.at(0x44), frame.at(0));
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x40)});
    setReg(ctx, 2, 0x6B0000u);
    const uint32_t handle2 = g.ld32(0x6B4790u);
    if (handle2 == g.ld32(0x701A70u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, frame.at(0x50));
    if (g.ld32(handle2) != 0)
    {
        g.st32(frame.at(0x50), handle2);
        g.st32(frame.at(0x54), frame.at(0));
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x50)});
    }
    retVoid(ctx);
}
} // namespace fn_00130028

// ===== 0x1300F0 UpdatePlayerControls_1300F0 (was 001300f0_UpdatePlayerControls_1300F0.cpp) =====
// 0x1300F0 UpdatePlayerControls_1300F0(player, f12 = dt): the player's control step each frame. It adds the ground
// distance moved since +0x14F0 to the total at 6 (GetFloat6BF9A0 / SetFloat6BF9A0, under 0.01 counts 0) and keeps
// the new position, sets the flashlight tree (+0xC00's chain), and works out whether the player is in control (s6:
// +0x1874, cleared without a field or while busy). It follows the aim (+0x16C0, CallOnField8_14D098 when +0x83C bit
// 8 changes), the low-health effects (+0x14D4 through CallOnMain3_10F1F0 / 10F248 / CallOnMain_10F220, the same for
// +0xF80) and the flicker. It reads 18 input refs (+0x1630, 8 apart) into pressed flags, sets the named slots of
// +0x320 (pressed, released, held), steps 0x6B4238 (SelectSide_1087C8 / StepFloat28_108798 / Update_108720),
// toggles the torch through the named refs at 0x6B4700 / 0x6B4480 (on) or 0x6B46F8 / 0x6B4478 (off), then moves:
// GetMove_12F020, the control axes, the facing +0x1890 eased toward the stick (+0x1880 x 0.2 + +0x1890 x 0.8,
// normalized; +0x1B28 their dot, at least 0.3), the strafe +0x18B0 (+0x1890 or +0x18A0 times +0x1940) and its
// length +0x187C, the targets (PickTargets_1885F8 / NotifyListener_188C30) and the per-frame updates after it.
// Two game quirks kept: entries 13..17 are read twice when all 18 are read (the loop restarts at 13), and with no
// model node the chain reads *(0x10). The "released" test for input 3 uses input 2's flag (both share
// +0x1834).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001300f0 {
PS2X_DECOMP(0x1300F0, UpdatePlayerControls_1300F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1A0);
    const uint32_t sp = frame.at(0), v10 = frame.at(0x10), v20 = frame.at(0x20), pressed = frame.at(0x30);
    const uint32_t controls = self + 0x320, place = self + 0x14F0, facing = self + 0x1890, strafe = self + 0x18B0;
    const uint32_t aimObj = self + 0x16C0, sides = 0x6B4238u;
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
    auto scale3 = [&](uint32_t dst, uint32_t src, float k) {
        const float x = FPU_MUL_S(g.ldf(src), k), y = FPU_MUL_S(g.ldf(src + 4), k), z = FPU_MUL_S(g.ldf(src + 8), k);
        g.stf(dst, x);
        g.stf(dst + 4, y);
        g.stf(dst + 8, z);
    };
    // v / |v| (by Dot3), or v x |v| when the length is 0
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        scale3(v, v, k);
    };
    auto slot = [&](uint32_t nameAt, uint32_t value) { // the name pointer kept in the frame
        call(rdram, ctx, runtime, 0x19FF28u, {controls, g.ld32(sp + nameAt), value});
    };
    auto word = [&](uint32_t i) { return g.ld32(pressed + 4 * i); };
    // input i: its ref answers (through NotifyAndRelease_1FF460) a value; pressed when over the threshold 0x338368
    auto query = [&](uint32_t i) {
        const uint32_t ref = g.ld32(self + 0x1630 + 8 * i);
        g.st32(sp + 4, 0);
        g.st32(sp, ref);
        if (ref != none() && g.ld32(ref) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {sp});
        if (g.ld32(sp + 4) != 0)
            g.st32(pressed + 4 * i, setCC(ctx, FPU_C_LT_S(g.ldf(0x338368u), g.ldf(sp + 4))) ? 1u : 0u);
    };
    auto send = [&](uint32_t refAt) { // a named message ref, sent when it is set
        const uint32_t ref = g.ld32(refAt);
        if (ref != none() && g.ld32(ref) != 0)
        {
            g.st32(sp, ref);
            g.st32(sp + 4, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {sp});
        }
    };

    // the ground distance moved since last frame, added to the total at 6
    const float before = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(place), g.ldf(place)),
                                             FPU_MUL_S(g.ldf(place + 4), g.ldf(place + 4))),
                                   FPU_MUL_S(g.ldf(place + 8), g.ldf(place + 8)));
    if (!setCC(ctx, FPU_C_EQ_S(before, 0.0f)))
    {
        copy3(sp, call(rdram, ctx, runtime, 0x13C330u, {self}), 3, 4);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v20 + o, FPU_SUB_S(g.ldf(sp + o), g.ldf(place + o)));
        copy3(v10, v20, 2, 3);
        g.stf(v10 + 4, 0.0f);
        const float x = g.ldf(v10), z = g.ldf(v10 + 8);
        const float moved = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), 0.0f), FPU_MUL_S(z, z)));
        g.stf(self + 0x1500, moved);
        if (setCC(ctx, FPU_C_LT_S(moved, asFloat(0x3C23D70Au)))) // 0.01
            g.stf(self + 0x1500, 0.0f);
        call(rdram, ctx, runtime, 0x17E428u, {6});
        ctx->f[12] = FPU_ADD_S(ctx->f[0], g.ldf(self + 0x1500));
        call(rdram, ctx, runtime, 0x17E440u, {6});
    }
    copy3(sp, call(rdram, ctx, runtime, 0x13C330u, {self}), 6, 3);
    copy3(place, sp, 6, 2);

    // the flashlight tree
    {
        const uint32_t model = g.ld32(self + 0xC00);
        const uint32_t node = model != 0 ? g.ld32(model + 0x54) : 0;
        uint32_t tree, root = 0;
        if (node != 0)
        {
            tree = g.ld32(node + 0x10);
            root = g.ld32(tree);
        }
        else
            tree = g.ld32(0x10u); // (the game reads through a null node)
        const uint32_t lamp = g.ld32(tree + 4);
        if (root != 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x2A9D58u, {root});
        }
        if (lamp != 0)
        {
            ctx->f[12] = asFloat(0x3DCCCCCDu); // 0.1
            call(rdram, ctx, runtime, 0x2AE0E0u, {lamp});
        }
    }

    // in control?
    uint32_t active = g.ld32(self + 0x1874);
    if (call(rdram, ctx, runtime, 0x113F90u, {g.ld32(0x33830Cu)}) == 0)
    {
        active = 0;
        g.st32(self + 0x1860, 1);
        g.st32(self + 0x1864, 1);
    }
    if ((g.ld32(controls + 0x83C) >> 22 & 1) != 0)
        active = 0;
    if (call(rdram, ctx, runtime, 0x1AE480u, {}) != 0)
    {
        active = 0;
        g.st32(self + 0x1860, 1);
        g.st32(self + 0x1864, 1);
    }

    // the aim follows +0x83C bit 8
    {
        const bool aiming = (g.ld32(controls + 0x83C) >> 8 & 1) != 0;
        g.st32(sp + 0x98, aimObj);
        if (g.ld32(self + 0x1BE4) == 0)
        {
            if (aiming)
                call(rdram, ctx, runtime, 0x14D098u, {aimObj, 0});
        }
        else if (!aiming)
            call(rdram, ctx, runtime, 0x14D098u, {aimObj, 1});
        g.st32(self + 0x1BE4, g.ld32(controls + 0x83C) >> 8 & 1);
        const uint32_t kind = g.ld32(g.ld32(sp + 0x98) + 0x10);
        if (kind == 1 || kind == 2 || kind == 3 || kind == 9)
        {
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x138D10u, {self});
            if (call(rdram, ctx, runtime, 0x1387D0u, {self}) != 0)
                call(rdram, ctx, runtime, 0x138EE0u, {self});
        }
    }

    // low health: the effect on while health / most is in (0, +0x14D4]
    {
        const float health = FPU_DIV_S(g.ldf(self + 0xBDC), g.ldf(self + 0xBD8));
        bool low = false;
        if (setCC(ctx, FPU_C_LT_S(0.0f, health)))
            low = setCC(ctx, FPU_C_LE_S(health, g.ldf(self + 0x14D4)));
        if (low)
        {
            const bool on = g.ld32(self + 0x14DC) != 0;
            if (!on)
                g.st32(self + 0x14DC, 1);
            const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {self});
            call(rdram, ctx, runtime, on ? 0x10F248u : 0x10F1F0u, {self + 0x310, g.ld32(self + 0x14D8), at});
        }
        else if (g.ld32(self + 0x14DC) != 0)
        {
            g.st32(self + 0x14DC, 0);
            call(rdram, ctx, runtime, 0x10F220u, {self + 0x310, g.ld32(self + 0x14D8)});
        }
    }
    // the same for the effect +0x14E0 while +0xF80
    if (g.ld32(self + 0xF80) != 0)
    {
        const bool on = g.ld32(self + 0x14E4) != 0;
        const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {self});
        call(rdram, ctx, runtime, on ? 0x10F248u : 0x10F1F0u, {self + 0x310, g.ld32(self + 0x14E0), at});
        if (!on)
            g.st32(self + 0x14E4, 1);
    }
    else if (g.ld32(self + 0x14E4) != 0)
    {
        call(rdram, ctx, runtime, 0x10F220u, {self + 0x310, g.ld32(self + 0x14E0)});
        g.st32(self + 0x14E4, 0);
    }

    // the flicker: 1.1 x the progress (at least 0) + the total + +0x1BA0, at most 1
    {
        call(rdram, ctx, runtime, 0x137508u, {self});
        float level = FPU_MUL_S(ctx->f[0], asFloat(0x3F8CCCCDu));
        if (setCC(ctx, FPU_C_LT_S(level, 0.0f)))
            level = 0.0f;
        call(rdram, ctx, runtime, 0x1689F0u, {});
        level = FPU_ADD_S(level, ctx->f[0]);
        level = FPU_ADD_S(level, g.ldf(self + 0x1BA0));
        if (setCC(ctx, FPU_C_LT_S(1.0f, level)))
            level = 1.0f;
        ctx->f[12] = level;
        ctx->f[13] = dt;
        g.st32(sp + 0x88, 0);
        call(rdram, ctx, runtime, 0x133238u, {self});
    }
    g.st32(sp + 0x8C, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {pressed, 0, 0x48});
    // the slot names, kept in the frame
    static const uint16_t kNames[][2] = {{0xA8, 0x1540}, {0xAC, 0x1548}, {0xB0, 0x1558}, {0xB4, 0x1560}, {0xB8, 0x1568},
        {0xBC, 0x1570}, {0xC0, 0x1578}, {0xE0, 0x15C0}, {0xC4, 0x1580}, {0xC8, 0x1588}, {0xCC, 0x1598}, {0xD0, 0x15A0},
        {0xD4, 0x15A8}, {0xD8, 0x15B0}, {0xDC, 0x15B8}, {0x90, 0x1620}, {0x94, 0x1628}, {0x9C, 0x1938}, {0xA0, 0x193C},
        {0xA4, 0x1940}, {0xE4, 0x15F0}, {0xE8, 0x15F8}};
    for (const auto &n : kNames)
        g.st32(sp + n[0], self + n[1]);

    // the inputs (only 8, 11 and 12 while +0x1BB0; 13..17 always, and again after all 18)
    if (active != 0)
    {
        if (g.ld32(self + 0x1BB0) == 0)
            for (uint32_t i = 0; i < 18; ++i)
                query(i);
        else
            for (uint32_t i : {8u, 11u, 12u})
                query(i);
    }
    for (uint32_t i = 13; i < 18; ++i)
        query(i);
    if (call(rdram, ctx, runtime, 0x17F658u, {}) != 0)
        g.st32(pressed + 0xC, word(3) ^ 1);
    if (active != 0 && call(rdram, ctx, runtime, 0x1377B8u, {self}) != 0 && g.ld32(self + 0x1860) != 0 && word(5) == 0)
        g.st32(self + 0x1860, 0);
    if (call(rdram, ctx, runtime, 0x1377B8u, {self}) == 0)
    {
        g.st32(pressed + 0x14, 0);
        g.st32(pressed + 0x18, 0);
    }
    if (g.ld32(self + 0x1870) == 0)
        g.st32(pressed + 0x34, 0);

    // pressed this frame
    g.st32(self + 0x1BC4, 0);
    g.st32(self + 0x1BC0, 0);
    g.st32(self + 0x1BBC, 0);
    if (word(11) != 0 && g.ld32(self + 0x1858) == 0)
        g.st32(self + 0x1BBC, 1);
    if (word(12) != 0 && g.ld32(self + 0x185C) == 0)
        g.st32(self + 0x1BC0, 1);
    if (word(8) != 0 && g.ld32(self + 0x184C) == 0)
        g.st32(self + 0x1BC4, 1);
    g.st32(self + 0x1858, word(11));
    g.st32(self + 0x185C, word(12));
    g.st32(self + 0x184C, word(8));
    if (word(7) != 0 && g.ld32(self + 0x1848) == 0)
        g.st32(self + 0x1868, 1);

    // the named slots: held, then released (was on, now off)
    slot(0xA8, word(2));
    slot(0xAC, word(3));
    slot(0xB0, word(5) != 0 || word(6) != 0 ? 1u : 0u);
    slot(0xB4, word(13));
    slot(0xB8, word(7));
    slot(0xBC, word(9));
    slot(0xC0, word(10));
    call(rdram, ctx, runtime, 0x19FFF0u, {controls, g.ld32(sp + 0xE0), g.ld32(self + 0x14C0)});
    slot(0xC4, word(2) == 0 && g.ld32(self + 0x1834) == 1 ? 1u : 0u);
    g.st32(self + 0x1834, word(2));
    slot(0xC8, word(3) == 0 && word(2) == 1 ? 1u : 0u); // (the game keeps both in +0x1834)
    g.st32(self + 0x1834, word(3));
    slot(0xCC, (word(6) == 0 && g.ld32(self + 0x1840) != 0) || (word(5) == 0 && g.ld32(self + 0x183C) != 0) ? 1u : 0u);
    if (g.ld32(self + 0x1840) == 0)
        g.st32(sp + 0x8C, word(6) != 0 ? 1u : 0u);
    if (g.ld32(self + 0x183C) == 0 && word(5) != 0)
        g.st32(sp + 0x88, g.ld32(self + 0x1860) == 0 ? 1u : 0u);
    g.st32(self + 0x1840, word(6));
    g.st32(self + 0x183C, word(5));
    const bool fresh13 = word(13) != 0 && g.ld32(self + 0x1844) == 0;
    slot(0xD0, word(13) == 0 && g.ld32(self + 0x1844) == 1 ? 1u : 0u);
    g.st32(self + 0x1844, word(13));
    slot(0xD4, word(7) == 0 && g.ld32(self + 0x1848) == 1 ? 1u : 0u);
    g.st32(self + 0x1848, word(7));
    slot(0xD8, word(9) == 0 && g.ld32(self + 0x1850) == 1 ? 1u : 0u);
    g.st32(self + 0x1850, word(9));
    slot(0xDC, word(10) == 0 && g.ld32(self + 0x1854) == 1 ? 1u : 0u);
    g.st32(self + 0x1854, word(10));
    // the two slots from the room (+0x6C of the world 0x338B2C) when it is of kind 3
    {
        uint32_t count = 0, has = 0;
        const uint32_t world = g.ld32(0x338B2Cu);
        const uint32_t room = g.ld32(world + 0x6C);
        if (room != 0 && g.ld32(room + 0x50) == 3)
        {
            count = static_cast<int32_t>(g.ld32(room + 0x64)) > 0 ? 1u : 0u;
            has = call(rdram, ctx, runtime, 0x191258u, {world, room});
        }
        slot(0x90, count);
        slot(0x94, has);
    }
    // the side inputs 14..17 step 0x6B4238
    for (uint32_t i = 14; i < 18; ++i)
    {
        setReg(ctx, 6, 0x6B0000u);
        if (word(i) != 0)
            call(rdram, ctx, runtime, 0x1087C8u, {sides, i - 14});
    }
    if (fresh13)
        call(rdram, ctx, runtime, 0x108798u, {sides});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x108720u, {sides});

    // the torch (input 4): when allowed (0x338474 or 0x338478), pressed now, and not +0x1864
    if ((g.ld32(0x338474u) != 0 || g.ld32(0x338478u) != 0) && word(4) != 0 && g.ld32(self + 0x1838) == 0 &&
        g.ld32(self + 0x1864) == 0)
    {
        if (g.ld32(self + 0x1988) != 0)
        {
            send(0x6B4700u);
            send(0x6B4480u);
        }
        else
        {
            send(0x6B46F8u);
            send(0x6B4478u);
        }
    }
    g.st32(self + 0x1838, word(4));
    if (active != 0 && g.ld32(self + 0x1864) != 0 && word(4) == 0)
        g.st32(self + 0x1864, 0);

    // the move
    call(rdram, ctx, runtime, 0x12F020u, {self, g.ld32(sp + 0x9C), g.ld32(sp + 0xA0), g.ld32(sp + 0xA4)});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x12F858u, {self});
    call(rdram, ctx, runtime, 0x134FC8u, {self});
    call(rdram, ctx, runtime, 0x137818u, {self});
    if (g.ld32(self + 0x18D0) != 0)
        g.st32(self + 0x18D0, 0);
    else
        call(rdram, ctx, runtime, 0x13C3D0u, {self, facing});
    const uint32_t wanted = self + 0x1880, fixedAt = self + 0x1A40;
    if (active != 0)
    {
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, 0x12F140u, {self});
    }
    else if (g.ld32(self + 0x1A34) != 0 || g.ld32(self + 0x1B80) != 0)
    {
        // held in place: every direction is the fixed one
        copy3(wanted, fixedAt, 6, 2);
        copy3(self + 0xCF0, fixedAt, 5, 6);
        copy3(self + 0xCE0, fixedAt, 4, 5);
        copy3(self + 0xD00, fixedAt, 3, 4);
        g.st32(strafe, 0);
        g.st32(strafe + 4, 0);
        g.st32(strafe + 8, 0);
    }
    else
        copy3(wanted, facing, 2, 3);
    if (active == 0)
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(strafe + o, 0.0f);

    float sx, sz; // the strafe as measured (y left 0)
    const uint32_t blocked = g.ld32(self + 0xE64);
    if (blocked != 0 && (g.ld32(controls + 0x83C) >> 19 & 1) == 0 && g.ld32(self + 0x18D8) == 0)
    {
        copy3(wanted, facing, 6, 2);
        sx = 0.0f;
        sz = 0.0f;
    }
    else if (g.ld32(self + 0xC8C) == 0 && blocked == 0)
    {
        sx = FPU_MUL_S(g.ldf(strafe), asFloat(0x3C23D70Au)); // 0.01
        sz = FPU_MUL_S(g.ldf(strafe + 8), asFloat(0x3C23D70Au));
    }
    else
    {
        g.st32(sp + 0x80, 0);
        call(rdram, ctx, runtime, 0x19FF10u, {controls, g.ld32(sp + 0xAC), sp + 0x80});
        // the facing eases toward the wanted direction: 0.2 of it plus 0.8 of the old
        const float k = asFloat(0x3E4CCCCDu); // 0.2
        g.stf(self + 0x18D4, k);
        copy3(sp, wanted, 5, 6);
        scale3(sp, sp, k);
        scale3(v20, facing, asFloat(0x3F4CCCCDu)); // 0.8
        copy3(v10, v20, 4, 5);
        const float x = FPU_ADD_S(g.ldf(sp), g.ldf(v10)), y = FPU_ADD_S(g.ldf(sp + 4), g.ldf(v10 + 4));
        const float z = FPU_ADD_S(g.ldf(sp + 8), g.ldf(v10 + 8));
        g.stf(sp, x);
        g.stf(sp + 4, y);
        g.stf(sp + 8, z);
        const float along = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(facing), g.ldf(wanted)),
                                                FPU_MUL_S(g.ldf(facing + 4), g.ldf(wanted + 4))),
                                      FPU_MUL_S(g.ldf(facing + 8), g.ldf(wanted + 8)));
        g.stf(sp + 0x84, asFloat(0x3E99999Au)); // 0.3
        g.stf(self + 0x1B28, along);
        g.stf(self + 0x1B28, g.ldf(setCC(ctx, FPU_C_LT_S(along, asFloat(0x3E99999Au))) ? sp + 0x84 : self + 0x1B28));
        const float n = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        if (setCC(ctx, FPU_C_LT_S(asFloat(0x38D1B717u), n))) // 0.0001
            normalize(sp);
        else
            copy3(sp, wanted, 4, 5);
        copy3(facing, sp, 3, 4);
        // the strafe: the facing (or +0x18A0 while +0x18D8) times +0x1940
        const float amount = g.ldf(self + 0x1940);
        if (active != 0 && setCC(ctx, FPU_C_LT_S(asFloat(0x3C23D70Au), amount)))
        {
            if (g.ld32(self + 0x18D8) == 0)
            {
                g.stf(v20 + 8, FPU_MUL_S(g.ldf(facing + 8), amount));
                g.stf(v20, FPU_MUL_S(g.ldf(facing), amount));
                g.stf(v20 + 4, FPU_MUL_S(g.ldf(facing + 4), amount));
                copy3(v10, v20, 2, 3);
                copy3(strafe, v10, 6, 2);
            }
            else
            {
                scale3(v20, self + 0x18A0, amount);
                copy3(v10, v20, 5, 6);
                copy3(strafe, v10, 4, 5);
            }
        }
        else
        {
            g.st32(strafe + 4, 0);
            g.st32(strafe + 8, 0);
            g.st32(strafe, 0);
            copy3(wanted, facing, 3, 4);
        }
        sx = g.ldf(strafe);
        sz = g.ldf(strafe + 8);
    }
    g.stf(sp, sx);
    g.stf(sp + 8, sz);
    g.st32(sp + 4, 0);
    call(rdram, ctx, runtime, 0x24EAA0u, {sp});
    g.stf(self + 0x187C, ctx->f[0]);
    if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])))
        normalize(strafe);

    // the targets
    call(rdram, ctx, runtime, 0x13C308u, {self, v10});
    {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x208));
        const uint32_t method = g.ld32(vtable + 0x20C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {self + delta, v20});
    }
    call(rdram, ctx, runtime, 0x1885F8u, {g.ld32(0x338AC0u), v10, v20});
    if ((g.ld32(sp + 0x88) != 0 || g.ld32(sp + 0x8C) != 0) && (g.ld32(controls + 0x83C) >> 2 & 1) == 0)
    {
        g.st32(self + 0x1A50, g.ld32(sp + 0x8C));
        call(rdram, ctx, runtime, 0x188C30u, {g.ld32(0x338AC0u), self, g.ld32(sp + 0x8C)});
    }
    call(rdram, ctx, runtime, 0x1324D8u, {self});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x14BA28u, {g.ld32(sp + 0x98)});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x1368A8u, {self});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x135EA0u, {self});
    slot(0xE4, setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0x1ACC))) ? 1u : 0u);
    slot(0xE8, setCC(ctx, FPU_C_LE_S(FPU_DIV_S(g.ldf(self + 0xBDC), g.ldf(self + 0xBD8)), 0.25f)) ? 1u : 0u);
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x121458u, {self});
    retVoid(ctx);
}
} // namespace fn_001300f0

// ===== 0x1314D8 SwapModel_1314D8 (was 001314d8_SwapModel_1314D8.cpp) =====
// 0x1314D8 SwapModel_1314D8(obj): +0x1B5C = 0, +0x14C0 = +0x16D0, and func_123B78 (0x123B78)(obj) when
// +0x1A54 is 0. When the camera *0x338B2C->+0x6C is in mode 2 / 0x10 (its +0x50, +0x54): without a model at +0x1B9C
// one
// is made (func_255658 (0x255658)(+0x16C8)), handed to func_17BA40 (0x17BA40)(*0x33870C, model, *0x33870C->+0xC)
// unless
// func_25E7D8 (0x25E7D8)(model) says it is in already, and the sounds *0x6B4768 and *0x6B4778 go out for it.
// Otherwise
// a model at +0x1B9C is taken out (func_17BA68 (0x17BA68)(*0x33870C, model)), the sounds *0x6B4780 and *0x6B4770 go
// out, and it is freed (func_2557E0 (0x2557E0)) and +0x1B9C = 0. A sound goes to func_1FF460 (0x1FF460)(&{sound,
// model}) unless it is the "none" sound *0x701A70 or its +0 is 0
#include "ps2x_decomp.h"
namespace fn_001314d8 {
PS2X_DECOMP(0x1314D8, SwapModel_1314D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t msg = frame.at(0);
    const auto send = [&](uint32_t handleAt) -> uint32_t
    {
        const uint32_t sound = g.ld32(handleAt), model = g.ld32(obj + 0x1B9C);
        if (sound == g.ld32(0x701A70u))
            return 0x6B0000u; // v0 still holds the lui of the handle's address
        if (g.ld32(sound) == 0)
            return 0;
        g.st32(msg, sound);
        g.st32(msg + 4, model);
        return call(rdram, ctx, runtime, 0x1FF460u, {msg});
    };
    g.st32(obj + 0x1B5C, 0);
    g.st32(obj + 0x14C0, g.ld32(obj + 0x16D0));
    if (g.ld32(obj + 0x1A54) == 0)
        call(rdram, ctx, runtime, 0x123B78u, {obj});
    const uint32_t camera = g.ld32(g.ld32(0x338B2Cu) + 0x6C);
    if (camera != 0 && g.ld32(camera + 0x50) == 2 && g.ld32(camera + 0x54) == 0x10)
    {
        if (g.ld32(obj + 0x1B9C) != 0)
        {
            ret(ctx, g.ld32(obj + 0x1B9C));
            return;
        }
        const uint32_t model = call(rdram, ctx, runtime, 0x255658u, {g.ld32(obj + 0x16C8)});
        g.st32(obj + 0x1B9C, model);
        if (call(rdram, ctx, runtime, 0x25E7D8u, {model}) == 0)
        {
            const uint32_t scene = g.ld32(0x33870Cu);
            call(rdram, ctx, runtime, 0x17BA40u, {scene, g.ld32(obj + 0x1B9C), g.ld32(scene + 0xC)});
        }
        send(0x6B4768u);
        ret(ctx, send(0x6B4778u));
        return;
    }
    if (g.ld32(obj + 0x1B9C) == 0)
    {
        ret(ctx, 0x340000u); // set in the branch delay slot
        return;
    }
    call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0x1B9C)});
    send(0x6B4780u);
    send(0x6B4770u);
    call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0x1B9C)});
    g.st32(obj + 0x1B9C, 0);
    retVoid(ctx);
}
} // namespace fn_001314d8

// ===== 0x131680 PoseModel_131680 (was 00131680_PoseModel_131680.cpp) =====
// 0x131680 PoseModel_131680(obj): the matrix built by func_101A20 (0x101A20)(obj, 0x37, or 0xF with a model at
// +0x1B9C) and func_101AF0 (0x101AF0)(obj, bone, &m) is combined (func_24BE90 (0x24BE90)(&m, obj->+0x40 + 0x10, 2));
// the
// virtual call at +0x48 slot 0x48 on obj + 0x44 decides whether func_14D0C8 (0x14D0C8)(obj + 0x16C0, &m, ..) gets
// +0xB58
// or 0. With a model at +0x1B9C: bone 8 gives the matrix again, scaled by {1, 1, -1} (func_24BA90 (0x24BA90)) and
// turned 180 degrees about z (func_24B8C8 (0x24B8C8), func_24BE90), then put on model->+4 (func_2267A0 (0x2267A0),
// func_2264B8 (0x2264B8)); last the sound *0x6B4788, unless it is *0x701A70 or its +0 is 0, goes to func_1FF460
// (0x1FF460)(&{sound, model})
#include "ps2x_decomp.h"
namespace fn_00131680 {
PS2X_DECOMP(0x131680, PoseModel_131680, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xF0);
    const uint32_t m = frame.at(0), scale = frame.at(0x40), rot = frame.at(0x50), axis = frame.at(0x90);
    const uint32_t bone = call(rdram, ctx, runtime, 0x101A20u, {obj, g.ld32(obj + 0x1B9C) != 0 ? 0xFu : 0x37u});
    call(rdram, ctx, runtime, 0x101AF0u, {obj, bone, m});
    call(rdram, ctx, runtime, 0x24BE90u, {m, g.ld32(obj + 0x40) + 0x10, 2});
    const uint32_t vtable = g.ld32((obj + 0x44) + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x48));
    const uint32_t method = g.ld32(vtable + 0x4C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    const uint32_t hit = call(rdram, ctx, runtime, method, {(obj + 0x44) + delta, obj + 0x44});
    call(rdram, ctx, runtime, 0x14D0C8u, {obj + 0x16C0, m, hit != 0 ? g.ld32(obj + 0xB58) : 0u});
    if (g.ld32(obj + 0x1B9C) == 0)
    {
        ret(ctx, 0); // v0 still holds the +0x1B9C just read
        return;
    }
    const uint32_t bone2 = call(rdram, ctx, runtime, 0x101A20u, {obj, 8});
    call(rdram, ctx, runtime, 0x101AF0u, {obj, bone2, m});
    ctx->f[0] = 1.0f;
    ctx->f[1] = -1.0f;
    g.stf(scale + 0, ctx->f[0]);
    g.stf(scale + 8, ctx->f[1]);
    g.stf(scale + 4, ctx->f[0]);
    g.st32(axis + 0, 0);
    g.st32(axis + 4, 0);
    ctx->f[12] = 180.0f;
    g.stf(axis + 8, ctx->f[0]);
    call(rdram, ctx, runtime, 0x24B8C8u, {rot, axis, 0});
    call(rdram, ctx, runtime, 0x24BA90u, {m, scale, 1});
    call(rdram, ctx, runtime, 0x24BE90u, {m, rot, 1});
    call(rdram, ctx, runtime, 0x24BE90u, {m, g.ld32(obj + 0x40) + 0x10, 2});
    const uint32_t model = g.ld32(g.ld32(obj + 0x1B9C) + 4);
    call(rdram, ctx, runtime, 0x2267A0u, {model, m, 0});
    call(rdram, ctx, runtime, 0x2264B8u, {model});
    const uint32_t sound = g.ld32(0x6B4788u), owner = g.ld32(obj + 0x1B9C);
    uint32_t v0 = g.ld32(0x701A70u);
    if (sound != v0)
    {
        v0 = g.ld32(sound);
        if (v0 != 0)
        {
            g.st32(frame.at(0xA0), sound);
            g.st32(frame.at(0xA4), owner);
            v0 = call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0xA0)});
        }
    }
    ret(ctx, v0);
}
} // namespace fn_00131680

// ===== 0x131810 AimThrow_131810 (was 00131810_AimThrow_131810.cpp) =====
// 0x131810 AimThrow_131810(obj): sets the throw velocity of obj's held item block (+0x16C0, SetVec140Flags_14D290
// (0x14D290)) while the menu at 0x338B2C has an item (+0x6C). With no target (+0x1538) it is obj's facing
// (GetPart40Vec30_13C3D0 (0x13C3D0)) times 12 across with 0.5 up. With a target the flat direction to it from obj's
// point
// pushed 0.3 back along its side row (GetPart40_13C330 (0x13C330), GetPart10_13C350 (0x13C350)) is normalised, and
// the
// distance left (+0x1530 less 3 less the height gap from Call188060Ex_188460 (0x188460)) picks the throw: at 0.5 or
// under
// a lob of 2.5 across and -0.5 up; else the launch angle is half asinf(distance * 9.81 / 144) (kept to -1..1,
// Asinf26CD80_26CD80 (0x26CD80)), with 12 * cos across and 12 * sin up (Cosf26C3A0_26C3A0 (0x26C3A0),
// Sinf26C590_26C590
// (0x26C590)). Then +0x1B5C = 1 and 1 is returned (0x340000, left from a lui, with no item).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00131810 {
PS2X_DECOMP(0x131810, AimThrow_131810, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(g.ld32(0x338B2Cu) + 0x6C) == 0)
    {
        ret(ctx, 0x340000u); // left from the lui of the menu's address
        return;
    }
    const Frame frame(ctx, 0xA0);
    const uint32_t throwBy = frame.at(0), dir = frame.at(0x10), from = frame.at(0x20), back = frame.at(0x30);
    const uint32_t side = frame.at(0x40), push = frame.at(0x50);
    auto copy3 = [&](uint32_t to, uint32_t src) {
        g.stu64(to, g.ldu64(src));
        g.st32(to + 8, g.ld32(src + 8));
    };
    const float half = 0.5f, speed = 12.0f;
    const uint32_t target = g.ld32(obj + 0x1538);
    if (target == 0)
    {
        call(rdram, ctx, runtime, 0x13C3D0u, {obj, throwBy});
        g.stf(throwBy + 0, FPU_MUL_S(g.ldf(throwBy + 0), speed));
        g.stf(throwBy + 8, FPU_MUL_S(g.ldf(throwBy + 8), speed));
        ctx->f[0] = half;
        g.stf(throwBy + 4, ctx->f[0]);
    }
    else
    {
        copy3(dir, call(rdram, ctx, runtime, 0x13C330u, {target + 0x40}));
        copy3(from, call(rdram, ctx, runtime, 0x13C330u, {obj}));
        copy3(side, call(rdram, ctx, runtime, 0x13C350u, {obj}));
        const float pullBack = asFloat(0xBE99999Au); // -0.3
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(push + c, FPU_MUL_S(g.ldf(side + c), pullBack));
        copy3(back, push);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(from + c, FPU_ADD_S(g.ldf(from + c), g.ldf(back + c)));
        g.stf(dir + 0, FPU_SUB_S(g.ldf(dir + 0), g.ldf(from + 0)));
        g.stf(dir + 8, FPU_SUB_S(g.ldf(dir + 8), g.ldf(from + 8)));
        g.st32(dir + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        float k = ctx->f[1];
        if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
            k = FPU_DIV_S(1.0f, ctx->f[1]);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
        float left = g.ldf(obj + 0x1530);
        call(rdram, ctx, runtime, 0x188460u, {back, g.ld32(obj + 0x1538)});
        const float rise = FPU_SUB_S(g.ldf(back + 4), g.ldf(from + 4));
        left = FPU_SUB_S(left, FPU_SUB_S(3.0f, rise));
        if (setCC(ctx, FPU_C_LE_S(left, half)))
        {
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(side + c, FPU_MUL_S(g.ldf(dir + c), 2.5f));
            copy3(back, side);
            copy3(throwBy, back);
            ctx->f[0] = -0.5f;
            g.stf(throwBy + 4, ctx->f[0]);
            setReg(ctx, 6, g.ld32(back + 8)); // a2: left from the copy
        }
        else
        {
            // asin(d g / v^2) / 2 with g = 9.81 and v = 12
            float s = FPU_MUL_S(FPU_MUL_S(left, asFloat(0x411CF5C3u)), asFloat(0x3BE38E39u));
            if (setCC(ctx, FPU_C_LT_S(1.0f, s)))
                s = 1.0f;
            if (setCC(ctx, FPU_C_LT_S(s, -1.0f)))
                s = -1.0f;
            ctx->f[12] = s;
            call(rdram, ctx, runtime, 0x26CD80u);
            const float angle = FPU_MUL_S(ctx->f[0], half);
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C3A0u);
            const float across = FPU_MUL_S(ctx->f[0], speed);
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(side + c, FPU_MUL_S(g.ldf(dir + c), across));
            copy3(back, side);
            copy3(throwBy, back);
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C590u);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], speed);
            g.stf(throwBy + 4, ctx->f[0]);
        }
    }
    call(rdram, ctx, runtime, 0x14D290u, {obj + 0x16C0, throwBy});
    g.st32(obj + 0x1B5C, 1);
    ret(ctx, 1);
}
} // namespace fn_00131810

// ===== 0x131BA0 Update_131BA0 (was 00131ba0_Update_131BA0.cpp) =====
// 0x131BA0 Update_131BA0(obj, f12 = t): func_123480 (0x123480)(obj); the sound *0x6B4788 is stopped for +0xC4
// (func_1FF460 (0x1FF460)(&{handle, +0xC4}) while live), func_18B8E8 (0x18B8E8)(*0x338ACC, obj->+0x40 + 0x10),
// func_1358F0 (0x1358F0)(obj) with t, func_1364A0 (0x1364A0)(obj), the method at vtable +0x2C0; when +0x1B88 differs
// from
// +0x1B84 it is taken, s = func_139120 (0x139120)(13) and func_1F4BE0 (0x1F4BE0)(e, s, +0x1B84) for e =
// func_1F4F58 (0x1F4F58)(func_1F48D0 (0x1F48D0)(), 0x68DC80, 1) when both are set; then the sound *0x6BEEE0 is
// stopped
// with func_1FF460(&{handle, 0}) while live
#include "ps2x_decomp.h"
namespace fn_00131ba0 {
PS2X_DECOMP(0x131BA0, Update_131BA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = ctx->f[12];
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x123480u, {obj});
    const uint32_t sound = g.ld32(0x6B4788u);
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
    {
        g.st32(frame.at(0), sound);
        g.st32(frame.at(4), g.ld32(obj + 0xC4));
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    call(rdram, ctx, runtime, 0x18B8E8u, {g.ld32(0x338ACCu), g.ld32(obj + 0x40) + 0x10});
    ctx->f[12] = t;
    call(rdram, ctx, runtime, 0x1358F0u, {obj});
    call(rdram, ctx, runtime, 0x1364A0u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2C0));
    const uint32_t method = g.ld32(vtable + 0x2C4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t wanted = g.ld32(obj + 0x1B88);
    setReg(ctx, 2, g.ld32(obj + 0x1B84));
    if (wanted == g.ld32(obj + 0x1B84))
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x1B84, wanted);
    const uint32_t s = call(rdram, ctx, runtime, 0x139120u, {0xD});
    const uint32_t base = call(rdram, ctx, runtime, 0x1F48D0u);
    if (base != 0)
    {
        const uint32_t e = call(rdram, ctx, runtime, 0x1F4F58u, {base, 0x68DC80u, 1});
        if (e != 0)
            call(rdram, ctx, runtime, 0x1F4BE0u, {e, s, g.ld32(obj + 0x1B84)});
    }
    setReg(ctx, 2, 0x6C0000u);
    const uint32_t sound2 = g.ld32(0x6BEEE0u);
    if (sound2 != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound2));
        if (g.ld32(sound2) != 0)
        {
            g.st32(frame.at(0), sound2);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00131ba0

// ===== 0x131CE0 FaceOther_131CE0 (was 00131ce0_FaceOther_131CE0.cpp) =====
// 0x131CE0 FaceOther_131CE0(obj, other): func_126278 (0x126278)(obj, other); the unit direction (sqrt of
// func_1190B0 (0x1190B0), left as is when 0) from other (its method +4/+0x20) to obj (func_13C330 (0x13C330)) goes to
// +0x1B60. With the world's (*0x338B2C) current event (+0x6C) of kind 2 / 10 the other character (other - 0x84) gets
// state 2 at +0x2D80 (and +0x2D58 = 0.25 when its +0x2D60 is set); with none, state 1. Then, unless the body's method
// +0x48/+0x80 (obj + 0x44) says yes, func_18F138 (0x18F138)(world, &event). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00131ce0 {
PS2X_DECOMP(0x131CE0, FaceOther_131CE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t from = frame.at(0), at = frame.at(0x10), event = frame.at(0x50);
    call(rdram, ctx, runtime, 0x126278u, {obj, other});
    const uint32_t vtable = g.ld32(other + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x20));
    const uint32_t method = g.ld32(vtable + 0x24);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {other + delta, from});
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        g.st32(at + i, g.ld32(pos + i));
        g.st32(frame.at(0x20) + i, g.ld32(from + i));
    }
    ctx->f[1] = FPU_SUB_S(g.ldf(at + 0), g.ldf(from + 0));
    ctx->f[2] = FPU_SUB_S(g.ldf(at + 4), g.ldf(from + 4));
    ctx->f[0] = FPU_SUB_S(g.ldf(at + 8), g.ldf(from + 8));
    ctx->f[3] = g.ldf(from + 8);
    ctx->f[4] = g.ldf(from + 4);
    const uint32_t dir = obj + 0x1B60;
    for (const uint32_t to : {frame.at(0x40), frame.at(0x30), dir})
    {
        g.stf(to + 0, ctx->f[1]);
        g.stf(to + 4, ctx->f[2]);
        g.stf(to + 8, ctx->f[0]);
    }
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
    const uint32_t base = other != 0 ? other - 0x44 : 0;
    const uint32_t character = base != 0 ? base - 0x40 : 0;
    const uint32_t world = g.ld32(0x338B2Cu);
    setReg(ctx, 4, character);
    const uint32_t current = world != 0 ? g.ld32(world + 0x6C) : 0;
    if (world != 0)
        setReg(ctx, 6, current);
    if (current == 0)
    {
        g.st32(character + 0x2D80, 1);
        ret(ctx, 1);
        return;
    }
    if (g.ld32(current + 0x50) == 2)
    {
        if (g.ld32(current + 0x54) == 0xA && g.ld32(character + 0x2D60) != 0)
        {
            ctx->f[0] = 0.25f;
            g.stf(character + 0x2D58, ctx->f[0]);
        }
        g.st32(character + 0x2D80, 2);
    }
    const uint32_t body = obj + 0x44;
    const uint32_t vtable2 = g.ld32(body + 0x4);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x80));
    const uint32_t method2 = g.ld32(vtable2 + 0x84);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {body + delta2, body});
    if (reg(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(event, g.ld32(world + 0x6C));
    call(rdram, ctx, runtime, 0x18F138u, {world, event});
    retVoid(ctx);
}
} // namespace fn_00131ce0

// ===== 0x131EF0 Update_131EF0 (was 00131ef0_Update_131EF0.cpp) =====
// 0x131EF0 Update_131EF0(obj): func_126B98 (0x126B98)(obj), then *0x339168->+0x248 = 1; the animation to start
// (func_1242C0 (0x1242C0)(obj, name)): with +0x1B74 set, 0x68DCF0 unless +0x1B78 is set (then none); else 0x68DD00
// when
// +0x1980 is set (which is cleared), else 0x68DD18 when the float +0x194C is below +0xBE0, else 0x68DCF0; then
// func_13C308 (0x13C308)(obj, &buf), func_10F1F0 (0x10F1F0)(obj + 0x310, +0xEC4, &buf), func_10F220 (0x10F220)(obj +
// 0x310, +0x14D8), func_10D908 (0x10D908)(*0x3382F0, 0, 1, 1) and returns func_137C40 (0x137C40)(obj).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.lt.s does (NaN never ordered, denormals not 0);
// the
// EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00131ef0 {
PS2X_DECOMP(0x131EF0, Update_131EF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t buf = frame.at(0);
    call(rdram, ctx, runtime, 0x126B98u, {obj});
    g.st32(g.ld32(0x339168u) + 0x248, 1);
    setReg(ctx, 4, 1);
    setReg(ctx, 5, 0);
    ctx->f[1] = g.ldf(obj + 0xBE0);
    uint32_t name = 0;
    if (g.ld32(obj + 0x1B74) != 0)
    {
        if (g.ld32(obj + 0x1B78) == 0)
            name = 0x68DCF0u;
    }
    else if (g.ld32(obj + 0x1980) != 0)
    {
        g.st32(obj + 0x1980, 0);
        name = 0x68DD00u;
    }
    else
    {
        ctx->f[0] = g.ldf(obj + 0x194C);
        name = setCC(ctx, ctx->f[0] < ctx->f[1]) ? 0x68DD18u : 0x68DCF0u;
    }
    if (name != 0)
        call(rdram, ctx, runtime, 0x1242C0u, {obj, name});
    call(rdram, ctx, runtime, 0x13C308u, {obj, buf});
    call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0xEC4), buf});
    call(rdram, ctx, runtime, 0x10F220u, {obj + 0x310, g.ld32(obj + 0x14D8)});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
    (static_cast<void>(call(rdram, ctx, runtime, 0x137C40u, {obj})), retVoid(ctx));
}
} // namespace fn_00131ef0

// ===== 0x131FE8 Update_131FE8 (was 00131fe8_Update_131FE8.cpp) =====
// 0x131FE8 Update_131FE8(obj, dt): the player's per-frame update. After Call19FF28Then1A00B8_126BD8 (0x126BD8), a new
// facing from TakeResult_126878 (0x126878, into a vector that starts as up (0, 1, 0)) first sets each of obj's slots
// (+0x21C, +0x25C of them) that the slot table at 0x338668 has in state 2 (GetCurrentSlotByte_165730 (0x165730),
// OrHalf34_165878 (0x165878)), then becomes the matrix's third row (normalised) and its cross with up the first row
// (GetPart30_13C3C0 (0x13C3C0), GetPart10_13C350 (0x13C350)), and the frame is marked changed (ClearFlags20003_24B650
// (0x24B650), LinkIntoList731084_2264B8 (0x2264B8)). Then _121AF0 (0x121AF0) and _123480 (0x123480) run with dt, the
// two
// fades +0x1BA0 / +0x1BA8 move by their rates (+0x1BA4 / +0x1BAC) times dt up to 1, the second goes to
// SetFloat3386B0Fixed_168A90 (0x168A90), and the flicker (Flicker_133238 (0x133238)) is 1.1 times Progress150C_137508
// (0x137508) (not below 0) plus TotalFloat68_1689F0 (0x1689F0) plus the first fade, up to 1. Last, obj's method
// +0x78's
// answer goes to the handle at 0x6B44C8 (NotifyAndRelease_1FF460 (0x1FF460)), PlaceSound_130028 (0x130028) runs, and
// when
// the action entry's name (CurEntry98Plus4_1A0860 (0x1A0860)) is the one at 0x68DD28, NextStep_1269C0 (0x1269C0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00131fe8 {
PS2X_DECOMP(0x131FE8, Update_131FE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x100);
    const uint32_t facing = frame.at(0), side = frame.at(0x10), up = frame.at(0x20), msg = frame.at(0x30);
    const float one = 1.0f, zero = 0.0f;
    call(rdram, ctx, runtime, 0x126BD8u, {obj});
    g.st32(up + 0, 0);
    g.stf(up + 4, one);
    g.st32(up + 8, 0);
    if (call(rdram, ctx, runtime, 0x126878u, {obj, facing}) != 0)
    {
        if (g.ld32(obj + 0x25C) != 0)
        {
            uint32_t i = 0;
            do
            {
                const uint32_t slot = g.ld32(obj + 0x21C + 4 * i);
                if (call(rdram, ctx, runtime, 0x165730u, {g.ld32(0x338668u), slot}) == 2)
                    call(rdram, ctx, runtime, 0x165878u, {g.ld32(0x338668u), slot, 2});
                ++i;
            } while (i < g.ld32(obj + 0x25C));
        }
        call(rdram, ctx, runtime, 0x1190B0u, {facing, facing});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        float k = ctx->f[1];
        if (setCC(ctx, FPU_C_LT_S(zero, ctx->f[1])))
            k = FPU_DIV_S(one, ctx->f[1]);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(facing + c, FPU_MUL_S(g.ldf(facing + c), k));
        // side = up x facing
        const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        const float fx = g.ldf(facing + 0), fy = g.ldf(facing + 4), fz = g.ldf(facing + 8);
        g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(uy, fz), FPU_MUL_S(uz, fy)));
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, fy), FPU_MUL_S(uy, fx)));
        g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(uz, fx), FPU_MUL_S(ux, fz)));
        const uint32_t row3 = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
        g.stu64(row3, g.ldu64(facing));
        g.st32(row3 + 8, g.ld32(facing + 8));
        setReg(ctx, 5, g.ld32(facing + 8));
        const uint32_t row1 = call(rdram, ctx, runtime, 0x13C350u, {obj});
        g.stu64(row1, g.ldu64(side));
        g.st32(row1 + 8, g.ld32(side + 8));
        call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    }
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x121AF0u, {obj});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x123480u, {obj, 0});
    for (uint32_t fade : {0x1BA0u, 0x1BA8u})
    {
        const float value = FPU_ADD_S(g.ldf(obj + fade), FPU_MUL_S(g.ldf(obj + fade + 4), dt));
        g.stf(obj + fade, value);
        if (setCC(ctx, FPU_C_LT_S(one, value)))
            g.stf(obj + fade, one);
    }
    ctx->f[12] = g.ldf(obj + 0x1BA8);
    call(rdram, ctx, runtime, 0x168A90u);
    call(rdram, ctx, runtime, 0x137508u, {obj});
    float flicker = FPU_MUL_S(ctx->f[0], asFloat(0x3F8CCCCDu)); // 1.1
    if (setCC(ctx, FPU_C_LT_S(flicker, zero)))
        flicker = zero;
    call(rdram, ctx, runtime, 0x1689F0u);
    flicker = FPU_ADD_S(FPU_ADD_S(flicker, ctx->f[0]), g.ldf(obj + 0x1BA0));
    if (setCC(ctx, FPU_C_LT_S(one, flicker)))
        flicker = one;
    ctx->f[12] = flicker;
    ctx->f[13] = dt;
    call(rdram, ctx, runtime, 0x133238u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x78));
    const uint32_t method = g.ld32(vtable + 0x7C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t handle = g.ld32(0x6B44C8u);
    g.st32(msg + 4, reg(ctx, 2));
    g.st32(msg, handle);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    call(rdram, ctx, runtime, 0x130028u, {obj});
    const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    if (call(rdram, ctx, runtime, 0x31287Cu, {name, 0x68DD28u}) == 0)
        call(rdram, ctx, runtime, 0x1269C0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00131fe8

// ===== 0x132340 PickStickDirectionAnim (was 00132340_PickStickDirectionAnim.cpp) =====
// 0x132340 PickStickDirectionAnim(obj, out): *out = -1; unless bit 19 of obj->+0xB5C is set returns 0; the
// direction is 0 (none), 1 / 2 for obj->+0x1A5C over 0.2 / under -0.2, 3 / 4 for obj->+0x1A60 (the later test
// wins); obj->+0x1A70 = FindByName32_804 (0x1A0920)(obj + 0x320, the name at 0x338390[dir]); obj->+0x1A7C += 1/30;
// obj->+0x1A68 = FindEntry60ByName (0x101BA0)(obj, the name at 0x3383A8[dir]); returns 1 there when that is
// obj->+0x1A0 or obj->+0x1A4; else *out = it (when obj->+0x1A78 is not 1 or the timer is over 0.2), the timer is
// cleared, Clear20At870 (0x1A0340)(obj + 0x320), obj->+0x1A74 = 0, obj->+0x1A78 = (dir == 0); returns 1

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00132340 {
PS2X_DECOMP(0x132340, PickStickDirectionAnim, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t anim = obj + 0x320;
    const float dead = asFloat(0x3E4CCCCDu), negDead = asFloat(0xBE4CCCCDu);
    g.st32(out, 0xFFFFFFFFu);
    if (((static_cast<int32_t>(g.ld32(anim + 0x83C)) >> 19) & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t dir = 0;
    float stick = g.ldf(obj + 0x1A5C);
    if (setCC(ctx, FPU_C_LT_S(dead, stick)))
        dir = 1;
    if (setCC(ctx, FPU_C_LT_S(stick, negDead)))
        dir = 2;
    stick = g.ldf(obj + 0x1A60);
    if (setCC(ctx, FPU_C_LT_S(dead, stick)))
        dir = 3;
    if (setCC(ctx, FPU_C_LT_S(stick, negDead)))
        dir = 4;
    const uint32_t v = call(rdram, ctx, runtime, 0x1A0920u, {anim, g.ld32(0x338390u + dir * 4)});
    const float timer = g.ldf(obj + 0x1A7C);
    g.st32(obj + 0x1A70, v);
    g.stf(obj + 0x1A7C, FPU_ADD_S(timer, asFloat(0x3D088889u)));
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(0x3383A8u + dir * 4));
    call(rdram, ctx, runtime, 0x101BA0u);
    const uint64_t found = reg64(ctx, 2);
    g.st32(obj + 0x1A68, static_cast<uint32_t>(found));
    if (static_cast<uint64_t>(sext(g.ld32(obj + 0x1A0))) == found || static_cast<uint64_t>(sext(g.ld32(obj + 0x1A4))) == found)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(obj + 0x1A78) != 1 || setCC(ctx, FPU_C_LT_S(dead, g.ldf(obj + 0x1A7C))))
        g.st32(out, static_cast<uint32_t>(found));
    g.st32(obj + 0x1A7C, 0);
    call(rdram, ctx, runtime, 0x1A0340u, {anim});
    g.st32(obj + 0x1A74, 0);
    g.st32(obj + 0x1A78, dir == 0 ? 1u : 0u);
    ret(ctx, 1);
}
} // namespace fn_00132340

// ===== 0x1324D8 PickTarget_1324D8 (was 001324d8_PickTarget_1324D8.cpp) =====
// 0x1324D8 PickTarget_1324D8(obj): picks the enemy the player aims at (+0x153C). Unless obj's +0x44 method +0x80
// says it keeps the current one, every enemy in the global list (IsGlobal3390A0Set_1A4760 (0x1A4760),
// GetGlobal_1A47B0 (0x1A47B0): a count at +8, then the enemies, copied into a local list) that is alive (its +0x40
// method +0x160), targetable (+0x2D1C, its +0x84 method +0xB0 and its +0x30 method +0x48), nearer than its range
// (+0x2D40) and inside the player's view cone (the facing, GetPart30_13C3C0 (0x13C3C0), against its cone +0x2D44) is
// a
// choice; the nearest choice (closer than the distance at 0x68DE08) becomes the target, unless the current target is
// still a choice (then it is kept). With a target the aim slot +0x1610 is set in +0x320 (GetOrAddNamedSlot1_19FF28
// (0x19FF28); first cleared). Returns what the game leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001324d8 {
PS2X_DECOMP(0x1324D8, PickTarget_1324D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    const uint32_t list = frame.at(0), there = frame.at(0x30), here = frame.at(0x40), dir = frame.at(0x50);
    const uint32_t gap = frame.at(0x60);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1610, 0});
    const uint32_t vtable0 = g.ld32(obj + 0x44 + 0x4);
    const int32_t delta0 = static_cast<int16_t>(g.ld16(vtable0 + 0x80));
    const uint32_t method0 = g.ld32(vtable0 + 0x84);
    setReg(ctx, 3, vtable0);
    setReg(ctx, 2, method0);
    setReg(ctx, 5, obj + 0x44);
    const bool yes0 = call(rdram, ctx, runtime, method0, {obj + 0x44 + delta0}) != 0;
    if (yes0 && g.ld32(obj + 0x153C) != 0)
    {
        ret(ctx, g.ld32(obj + 0x153C));
        return;
    }
    // the local list: +0 the index, +4 the count, +8 the enemies
    call(rdram, ctx, runtime, 0x3124F4u, {list, 0, 0x2C});
    float best = g.ldf(0x68DE08u);
    uint32_t chosen = 0;
    bool replace = true;
    if (call(rdram, ctx, runtime, 0x1A4760u) != 0)
    {
        const uint32_t enemies = call(rdram, ctx, runtime, 0x1A47B0u);
        setReg(ctx, 5, 0);
        const uint32_t n = g.ld32(enemies + 8);
        g.st32(list + 4, n);
        if (n != 0)
            for (uint32_t i = 0; i < g.ld32(list + 4); ++i)
                g.st32(list + 8 + 4 * i, g.ld32(enemies + 0xC + 4 * i));
    }
    auto enemy = [&]() { return g.ld32(list + 8 + 4 * g.ld32(list)); };
    while (g.ld32(list) != g.ld32(list + 4))
    {
        do
        {
            const uint32_t body = enemy() + 0x40;
            const uint32_t vtable1 = g.ld32(body + 0x34);
            const int32_t delta1 = static_cast<int16_t>(g.ld16(vtable1 + 0x160));
            const uint32_t method1 = g.ld32(vtable1 + 0x164);
            setReg(ctx, 3, vtable1);
            setReg(ctx, 2, method1);
            setReg(ctx, 5, delta1);
            const bool yes1 = call(rdram, ctx, runtime, method1, {body + delta1}) != 0;
            if (!yes1 || g.ld32(enemy() + 0x2D1C) == 0)
                break;
            const uint32_t part = enemy() + 0x84;
            const uint32_t vtable2 = g.ld32(part + 0x4);
            const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xB0));
            const uint32_t method2 = g.ld32(vtable2 + 0xB4);
            setReg(ctx, 3, vtable2);
            setReg(ctx, 2, method2);
            setReg(ctx, 5, part);
            const bool yes2 = call(rdram, ctx, runtime, method2, {part + delta2}) != 0;
            if (!yes2)
                break;
            const uint32_t self = enemy();
            const uint32_t vtable3 = g.ld32(self + 0x30);
            const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x48));
            const uint32_t method3 = g.ld32(vtable3 + 0x4C);
            setReg(ctx, 3, vtable3);
            setReg(ctx, 2, method3);
            setReg(ctx, 5, self);
            const bool yes3 = call(rdram, ctx, runtime, method3, {self + delta3}) != 0;
            if (!yes3)
                break;
            const uint32_t e = enemy();
            const float range = g.ldf(e + 0x2D40), cone = g.ldf(e + 0x2D44);
            const uint32_t p = call(rdram, ctx, runtime, 0x13C330u, {e + 0x40});
            g.stu64(there, g.ldu64(p));
            g.st32(there + 8, g.ld32(p + 8));
            const uint32_t q = call(rdram, ctx, runtime, 0x13C330u, {obj});
            g.stu64(here, g.ldu64(q));
            g.st32(here + 8, g.ld32(q + 8));
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(gap + c, FPU_SUB_S(g.ldf(there + c), g.ldf(here + c)));
            g.stu64(dir, g.ldu64(gap));
            setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(gap + 4)) << 32 | g.ld32(gap)); // a3: left from the copy
            g.st32(dir + 8, g.ld32(gap + 8));
            const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
            ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
            const float dist = FPU_SQRT_S(ctx->f[0]);
            if (!setCC(ctx, FPU_C_LT_S(dist, range)))
                break;
            call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
            ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
            float k = ctx->f[1];
            if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
                k = FPU_DIV_S(1.0f, ctx->f[1]);
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
            const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
            const float fx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(facing + 0));
            const float fy = FPU_MUL_S(g.ldf(dir + 4), g.ldf(facing + 4));
            ctx->f[0] = FPU_MUL_S(g.ldf(dir + 8), g.ldf(facing + 8));
            if (!setCC(ctx, FPU_C_LE_S(cone, FPU_ADD_S(FPU_ADD_S(fx, fy), ctx->f[0]))))
                break;
            if (setCC(ctx, FPU_C_LT_S(dist, best)))
            {
                best = dist;
                chosen = enemy();
            }
            if (enemy() == g.ld32(obj + 0x153C))
                replace = false;
        } while (false);
        if (!replace)
            break;
        const uint32_t index = g.ld32(list);
        if (index < g.ld32(list + 4))
            g.st32(list, index + 1);
    }
    if (replace)
        g.st32(obj + 0x153C, chosen);
    if (g.ld32(obj + 0x153C) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1610, 1});
    retVoid(ctx);
}
} // namespace fn_001324d8

// ===== 0x132890 UpdateLockOn_132890 (was 00132890_UpdateLockOn_132890.cpp) =====
// 0x132890 UpdateLockOn_132890(player): keeps or switches the enemy the player is locked on to (+0x1538).
// +0x1868 drops it first. The nearest live enemy is kept at +0x1534 / +0x152C (from FLT_MAX at 0x68DE0C), and an
// enemy is a choice when it is alive (its +0x40 method 0x160), targetable (+0x2D1C), within the lock range (+0x1944,
// or +0x1948 while the scene state *0x338B2C +0x6C +0x50 is 3), not hidden from the head (its +0x30 method 0x50, then
// QuerySegmentBsp_218558 from the head GetPart40Vec40_13C308 +1.6 up to its point FollowWithinRange_188060 +0.1 up,
// in the world GetField80_178E58 of *0x33870C +0xC). While the current target is a choice it stays (+0x1530 = its
// distance); else the nearest choice is taken (+0x1530) unless lock-on is off (+0xB5C bit 13: none). With the target
// still there and a switch asked (+0x1BBC right or +0x1BC0 left, with +0xB5C bit 2 and not bit 13) the nearest
// other targetable live enemy within range in front of the player (+0x1890) on that side of the line to the
// current one becomes the target (+0x1530 its distance). The enemies come from the global list
// (IsGlobal3390A0Set_1A4760, GetGlobal_1A47B0) copied into a local list.PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00132890 {
PS2X_DECOMP(0x132890, UpdateLockOn_132890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const Frame frame(ctx, 0x1A0);
    const uint32_t list = frame.at(0), there = frame.at(0x30), here = frame.at(0x40), side = frame.at(0x50);
    const uint32_t aim = frame.at(0x60), head = frame.at(0x70), others = frame.at(0x80), at = frame.at(0xB0);
    const uint32_t gap = frame.at(0xC0);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // the global enemy list copied into a local one: +0 the index, +4 the count, +8 the enemies
    auto gather = [&](uint32_t to) {
        call(rdram, ctx, runtime, 0x3124F4u, {to, 0, 0x2C});
        if (call(rdram, ctx, runtime, 0x1A4760u) == 0)
            return;
        const uint32_t enemies = call(rdram, ctx, runtime, 0x1A47B0u);
        const uint32_t n = g.ld32(enemies + 8);
        g.st32(to + 4, n);
        if (n != 0)
            for (uint32_t i = 0; i < g.ld32(to + 4); ++i)
                g.st32(to + 8 + 4 * i, g.ld32(enemies + 0xC + 4 * i));
    };
    auto next = [&](uint32_t from) {
        const uint32_t index = g.ld32(from);
        if (index < g.ld32(from + 4))
            g.st32(from, index + 1);
    };
    // the distance from the player (+the gap from here, copied as the game does); f0 is left as its square
    auto distanceTo = [&](uint32_t pos, uint32_t to, uint32_t copy) {
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(to + c, FPU_SUB_S(g.ldf(pos + c), g.ldf(here + c)));
        copy3(copy, to);
        setReg64(ctx, 7, g.ldu64(to)); // a3: left from the copy
        const float x = g.ldf(copy), y = g.ldf(copy + 4), z = g.ldf(copy + 8);
        ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        return FPU_SQRT_S(ctx->f[0]);
    };

    bool keepLooking = true; // until the current target is seen
    uint32_t nearest = 0;
    if (g.ld32(player + 0x1868) != 0)
    {
        g.st32(player + 0x1538, 0);
        g.st32(player + 0x1868, 0);
    }
    g.st32(player + 0x1534, 0);
    const float far = g.ldf(0x68DE0Cu); // FLT_MAX
    float range = g.ldf(player + 0x1944);
    g.stf(player + 0x152C, far);
    g.stf(player + 0x1530, far);
    const uint32_t scene = g.ld32(g.ld32(0x338B2Cu) + 0x6C);
    if (scene != 0 && g.ld32(scene + 0x50) == 3)
        range = g.ldf(player + 0x1948);

    gather(list);
    auto enemy = [&]() { return g.ld32(list + 8 + 4 * g.ld32(list)); };
    while (g.ld32(list) != g.ld32(list + 4))
    {
        do
        {
            // alive?
            const uint32_t body = enemy() + 0x40;
            const uint32_t vtable = g.ld32(body + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x160));
            setReg(ctx, 5, static_cast<uint32_t>(delta)); // a1: left from finding the method
            if (call(rdram, ctx, runtime, g.ld32(vtable + 0x164), {body + delta}) == 0)
                break;
            if (g.ld32(enemy() + 0x2D1C) == 0)
                break;
            copy3(there, call(rdram, ctx, runtime, 0x13C330u, {enemy() + 0x40}));
            copy3(here, call(rdram, ctx, runtime, 0x13C330u, {player}));
            const float dist = distanceTo(there, aim, frame.at(0x50));
            if (setCC(ctx, FPU_C_LT_S(dist, g.ldf(player + 0x152C))))
            {
                g.stf(player + 0x152C, dist);
                g.st32(player + 0x1534, enemy());
            }
            const bool inRange = setCC(ctx, FPU_C_LE_S(dist, range));
            // the line from the head to it
            const uint32_t world = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xC)});
            call(rdram, ctx, runtime, 0x188060u, {enemy(), aim});
            g.stf(aim + 4, FPU_ADD_S(g.ldf(aim + 4), asFloat(0x3DCCCCCDu))); // 0.1
            call(rdram, ctx, runtime, 0x13C308u, {player, head});
            ctx->f[0] = FPU_ADD_S(g.ldf(head + 4), asFloat(0x3FCCCCCDu)); // 1.6
            g.stf(head + 4, ctx->f[0]);
            if (!keepLooking || !inRange)
                break;
            const uint32_t self = enemy();
            const uint32_t vtable2 = g.ld32(self + 0x30);
            setReg(ctx, 5, self); // a1: left from finding the method
            const uint32_t check = call(rdram, ctx, runtime, g.ld32(vtable2 + 0x54),
                                        {self + static_cast<int16_t>(g.ld16(vtable2 + 0x50))});
            if (check != 0 && call(rdram, ctx, runtime, 0x218558u, {world, head, aim, 0}) != 0)
                break; // hidden
            if (enemy() == g.ld32(player + 0x1538))
            {
                g.stf(player + 0x1530, dist);
                keepLooking = false;
                break;
            }
            ctx->f[0] = g.ldf(player + 0x1530);
            if (setCC(ctx, FPU_C_LT_S(dist, ctx->f[0])))
            {
                g.stf(player + 0x1530, dist);
                nearest = enemy();
            }
        } while (false);
        next(list);
    }

    const uint32_t flags = g.ld32(player + 0xB5C);
    if (keepLooking)
    {
        // the current target is gone: the nearest choice, unless lock-on is off
        const uint32_t off = flags >> 13 & 1;
        g.st32(player + 0x1538, off == 0 ? nearest : 0u);
        setReg(ctx, 2, off);
        retVoid(ctx);
        return;
    }
    const bool right = g.ld32(player + 0x1BBC) != 0;
    if (!right && g.ld32(player + 0x1BC0) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    if ((flags >> 2 & 1) == 0 || (flags >> 13 & 1) != 0)
    {
        // v0: the flags shifted down by 13 (arithmetic), the bit test's delay slot
        setReg(ctx, 2, (flags >> 2 & 1) == 0 ? static_cast<uint32_t>(static_cast<int32_t>(flags) >> 13) : 1u);
        retVoid(ctx);
        return;
    }

    // switch: the flat way to the current target, and its side
    copy3(there, call(rdram, ctx, runtime, 0x13C330u, {g.ld32(player + 0x1538) + 0x40}));
    copy3(here, call(rdram, ctx, runtime, 0x13C330u, {player}));
    g.stf(there, FPU_SUB_S(g.ldf(there), g.ldf(here)));
    g.stf(there + 8, FPU_SUB_S(g.ldf(there + 8), g.ldf(here + 8)));
    g.st32(there + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {there, there});
    {
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        const float dx = FPU_MUL_S(g.ldf(there), scale), dy = FPU_MUL_S(g.ldf(there + 4), scale);
        const float dz = FPU_MUL_S(g.ldf(there + 8), scale);
        g.stf(there, dx);
        g.stf(there + 4, dy);
        g.stf(there + 8, dz);
        // side = way x up, with up (0, 1, 0)
        g.st32(side + 8, 0);
        g.st32(aim + 8, 0);
        g.stf(aim + 4, 1.0f);
        g.st32(aim, 0);
        const float zero = g.ldf(side + 8);
        const float ay = FPU_MUL_S(dy, zero), az = FPU_MUL_S(dz, zero), ax = FPU_MUL_S(dx, zero);
        g.stf(side + 8, FPU_SUB_S(ay, dx));
        g.stf(side + 0, FPU_SUB_S(dz, ay));
        g.stf(side + 4, FPU_SUB_S(ax, az));
    }
    uint32_t chosen = 0;
    float chosenDist = 0.0f, best = far;
    gather(others);
    auto other = [&]() { return g.ld32(others + 8 + 4 * g.ld32(others)); };
    const uint32_t facing = player + 0x1890;
    while (g.ld32(others) != g.ld32(others + 4))
    {
        do
        {
            const uint32_t e = other();
            ctx->f[0] = g.ldf(e + 0x40 + 0xBDC);
            if (!setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])) || g.ld32(e + 0x2D1C) == 0 || e == g.ld32(player + 0x1538))
                break;
            copy3(head, call(rdram, ctx, runtime, 0x13C330u, {e + 0x40}));
            const float dist = distanceTo(head, gap, at);
            if (!setCC(ctx, FPU_C_LT_S(dist, range)))
                break;
            g.st32(at + 4, 0);
            call(rdram, ctx, runtime, 0x1190B0u, {at, at});
            const float length = FPU_SQRT_S(ctx->f[0]);
            const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
            const float vx = FPU_MUL_S(g.ldf(at), scale), vy = FPU_MUL_S(g.ldf(at + 4), scale);
            const float vz = FPU_MUL_S(g.ldf(at + 8), scale);
            g.stf(at, vx);
            g.stf(at + 4, vy);
            g.stf(at + 8, vz);
            // in front of the player
            ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, g.ldf(facing)), FPU_MUL_S(vy, g.ldf(facing + 4))),
                                  FPU_MUL_S(vz, g.ldf(facing + 8)));
            if (!setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])))
                break;
            // on the asked side, the nearest to the line
            ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, g.ldf(side)), FPU_MUL_S(vy, g.ldf(side + 4))),
                                  FPU_MUL_S(vz, g.ldf(side + 8)));
            if (g.ld32(player + 0x1BC0) != 0)
                ctx->f[0] = FPU_NEG_S(ctx->f[0]);
            if (!setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])) || !setCC(ctx, FPU_C_LT_S(ctx->f[0], best)))
                break;
            best = ctx->f[0];
            chosenDist = dist;
            chosen = e;
        } while (false);
        next(others);
    }
    if (chosen != 0)
    {
        g.stf(player + 0x1530, chosenDist);
        g.st32(player + 0x1538, chosen);
    }
    setReg(ctx, 2, g.ld32(others + 4));
    retVoid(ctx);
}
} // namespace fn_00132890

// ===== 0x133068 StepBlend_133068 (was 00133068_StepBlend_133068.cpp) =====
// 0x133068 StepBlend_133068(obj, f12 dt): with +0x1524 set and the level +0x152C not the "off" value
// *0x68DE10: below +0x150C the first target is +0x1508 + (1 - +0x1508) * the fraction (level - +0x150C) / -+0x150C
// kept
// in 0..1, and not below 0; below +0x151C the second target is worked out the same way from +0x1518. Then both
// entries
// +0x1504 / +0x1514 step towards their target (0 otherwise) with StepTowards_1373A0 (0x1373A0)(obj, .., target, dt).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00133068 {
PS2X_DECOMP(0x133068, StepBlend_133068, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x40);
    const uint32_t first = frame.at(0), second = frame.at(8);
    const float zero = 0.0f, one = 1.0f;
    g.stf(first, zero);
    g.stf(second, zero);
    auto divide = [&](float a, float b) {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    // the target for one entry: base + (1 - base) * the fraction, but at least what the slot holds (0)
    auto target = [&](float level, float from, uint32_t base, uint32_t slot) {
        float t = FPU_ADD_S(divide(FPU_SUB_S(level, from), FPU_SUB_S(zero, from)), zero);
        if (setCC(ctx, FPU_C_OLT_S(t, zero)))
            t = zero;
        else if (setCC(ctx, FPU_C_OLT_S(one, t)))
            t = one;
        const float b = g.ldf(obj + base);
        const float value = FPU_ADD_S(b, FPU_MUL_S(FPU_SUB_S(one, b), FPU_SUB_S(t, zero)));
        g.stf(slot + 4, value);
        if (setCC(ctx, FPU_C_OLT_S(g.ldf(slot), value)))
            g.stf(slot, value);
    };
    if (g.ld32(obj + 0x1524) != 0 && !setCC(ctx, FPU_C_EQ_S(g.ldf(obj + 0x152C), g.ldf(0x68DE10u))))
    {
        const float from = g.ldf(obj + 0x150C);
        if (setCC(ctx, FPU_C_OLT_S(g.ldf(obj + 0x152C), from)))
            target(g.ldf(obj + 0x152C), from, 0x1508, first);
        const float from2 = g.ldf(obj + 0x151C);
        if (setCC(ctx, FPU_C_OLT_S(g.ldf(obj + 0x152C), from2)))
            target(g.ldf(obj + 0x152C), from2, 0x1518, second);
    }
    ctx->f[12] = g.ldf(first);
    ctx->f[13] = dt;
    call(rdram, ctx, runtime, 0x1373A0u, {obj, obj + 0x1504});
    ctx->f[12] = g.ldf(second);
    ctx->f[13] = dt;
    call(rdram, ctx, runtime, 0x1373A0u, {obj, obj + 0x1514});
    retVoid(ctx);
}
} // namespace fn_00133068

// ===== 0x133238 Flicker_133238 (was 00133238_Flicker_133238.cpp) =====
// 0x133238 Flicker_133238(obj, f12 dt, f13 speed): a light flicker; with no time step its six phases
// (+0x1990..+0x19A4) are reset. *0x3386A4 = dt. The phases advance by dt * speed * +0x19AC (x1, x3, x7) and * +0x19B0
// (x1, x3, x7); the products of the cosines of each three (func_26C590 (0x26C590)), made positive and times dt, give
// the brightness: func_26CFB0 (0x26CFB0)(the second * dt, +0x19B4) * +0x19B8 for the red byte (0..255, the green and
// blue bytes are its complement) and +0x19BC * (dt * (1 - +0x19A8) + the first * +0x19A8) + +0x19C0 for alpha (at
// most
// 255), packed (red 255 first) and set with func_1E4818 (0x1E4818).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00133238 {
PS2X_DECOMP(0x133238, Flicker_133238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    float dt = ctx->f[12];
    const float speed = ctx->f[13];
    const Frame frame(ctx, 0x60);
    const uint32_t rgba = frame.at(0), word = frame.at(0x10);
    const float zero = 0.0f;
    if (setCC(ctx, FPU_C_OLE_S(dt, zero)))
    {
        dt = zero;
        for (const uint32_t at : {0x1998u, 0x1994u, 0x1990u, 0x19A4u, 0x19A0u, 0x199Cu})
            g.stf(obj + at, zero);
    }
    ctx->f[5] = FPU_MUL_S(dt, speed);
    g.stf(0x3386A4u, dt);
    ctx->f[6] = 3.0f;
    ctx->f[4] = FPU_MUL_S(ctx->f[5], g.ldf(obj + 0x19AC));
    ctx->f[3] = 7.0f;
    ctx->f[5] = FPU_MUL_S(ctx->f[5], g.ldf(obj + 0x19B0));
    ctx->f[11] = FPU_MUL_S(ctx->f[4], ctx->f[3]);
    ctx->f[10] = FPU_MUL_S(ctx->f[5], ctx->f[6]);
    ctx->f[3] = FPU_MUL_S(ctx->f[5], ctx->f[3]);
    ctx->f[6] = FPU_MUL_S(ctx->f[4], ctx->f[6]);
    ctx->f[2] = FPU_ADD_S(g.ldf(obj + 0x1998), ctx->f[11]);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x19A0), ctx->f[10]);
    ctx->f[8] = FPU_ADD_S(g.ldf(obj + 0x1994), ctx->f[6]);
    ctx->f[1] = FPU_ADD_S(g.ldf(obj + 0x19A4), ctx->f[3]);
    g.stf(obj + 0x1998, ctx->f[2]);
    ctx->f[9] = FPU_ADD_S(g.ldf(obj + 0x1990), ctx->f[4]);
    g.stf(obj + 0x19A0, ctx->f[0]);
    ctx->f[7] = FPU_ADD_S(g.ldf(obj + 0x199C), ctx->f[5]);
    g.stf(obj + 0x19A4, ctx->f[1]);
    g.stf(obj + 0x1990, ctx->f[9]);
    g.stf(obj + 0x199C, ctx->f[7]);
    g.stf(obj + 0x1994, ctx->f[8]);
    auto cosine = [&](uint32_t at) {
        ctx->f[12] = g.ldf(obj + at);
        call(rdram, ctx, runtime, 0x26C590u);
        return ctx->f[0];
    };
    float first = cosine(0x1994);
    first = FPU_MUL_S(first, cosine(0x1998));
    first = FPU_MUL_S(first, cosine(0x1990));
    float second = cosine(0x19A0);
    second = FPU_MUL_S(second, cosine(0x19A4));
    const float last = cosine(0x199C);
    const bool negative = setCC(ctx, FPU_C_OLT_S(first, zero));
    second = FPU_MUL_S(second, last);
    if (negative)
        first = FPU_NEG_S(first);
    if (setCC(ctx, FPU_C_OLT_S(second, zero)))
        second = FPU_NEG_S(second);
    ctx->f[12] = FPU_MUL_S(second, dt);
    ctx->f[13] = g.ldf(obj + 0x19B4);
    first = FPU_MUL_S(first, dt);
    call(rdram, ctx, runtime, 0x26CFB0u);
    ctx->f[4] = g.ldf(obj + 0x19A8);
    ctx->f[1] = 1.0f;
    ctx->f[5] = FPU_MUL_S(first, ctx->f[4]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
    ctx->f[2] = FPU_MUL_S(g.ldf(obj + 0x19B8), ctx->f[0]);
    ctx->f[1] = FPU_MUL_S(dt, ctx->f[1]);
    g.st8(rgba + 0, 0xFF);
    int32_t red = cvtWS(ctx->f[2]);
    ctx->f[4] = asFloat(static_cast<uint32_t>(red));
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[5]);
    if (red < 0)
        red = 0;
    ctx->f[3] = FPU_MUL_S(g.ldf(obj + 0x19BC), ctx->f[1]);
    if (red >= 0x100)
        red = 0xFF;
    const uint32_t rest = ~static_cast<uint32_t>(red);
    ctx->f[3] = FPU_ADD_S(ctx->f[3], g.ldf(obj + 0x19C0));
    g.st8(rgba + 2, static_cast<uint8_t>(rest));
    g.st8(rgba + 1, static_cast<uint8_t>(rest));
    int32_t alpha = cvtWS(ctx->f[3]);
    ctx->f[0] = asFloat(static_cast<uint32_t>(alpha));
    if (alpha >= 0x100)
        alpha = 0xFF;
    g.st8(rgba + 3, static_cast<uint8_t>(alpha));
    g.st32(word, g.ld32(rgba));
    setReg64(ctx, 5, 0xFFFFFFFFull); // a1: the low-word mask
    setReg64(ctx, 4, g.ld32(word)); // a0: the word, zero-extended
    call(rdram, ctx, runtime, 0x1E4818u);
    retVoid(ctx);
}
} // namespace fn_00133238

// ===== 0x133440 AimAtTarget_133440 (was 00133440_AimAtTarget_133440.cpp) =====
// 0x133440 AimAtTarget_133440(obj): func_126438 (0x126438)(obj); with a target (*0x6B4250, less 0x40), the flat
// direction from obj (func_13C330 (0x13C330)) to it (func_13C308 (0x13C308)) is made unit length (sqrt of func_1190B0
// (0x1190B0), left as is when 0) and stored at +0x1880 and +0x1890, +0x18D0 = 1 and +0x1B78 = target +0x2D28. Then,
// when
// the world's (*0x338B2C) current event +0x6C is of kind 2 / 10 (+0x50 / +0x54), func_18F138 (0x18F138)(world,
// &event).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00133440 {
PS2X_DECOMP(0x133440, AimAtTarget_133440, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t event = frame.at(0);
    call(rdram, ctx, runtime, 0x126438u, {obj});
    const uint32_t head = g.ld32(0x6B4250u);
    const uint32_t target = head != 0 ? head - 0x40 : 0;
    if (target != 0)
    {
        const uint32_t dir = obj + 0x1880;
        call(rdram, ctx, runtime, 0x13C308u, {target + 0x40, dir});
        const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {obj});
        ctx->f[0] = FPU_SUB_S(g.ldf(dir + 0), g.ldf(at + 0));
        g.stf(dir + 0, ctx->f[0]);
        ctx->f[1] = g.ldf(at + 4);
        ctx->f[0] = g.ldf(dir + 4);
        ctx->f[2] = g.ldf(dir + 8);
        ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
        g.stf(dir + 4, ctx->f[0]);
        ctx->f[1] = g.ldf(at + 8);
        ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[1]);
        g.stf(dir + 8, ctx->f[2]);
        g.st32(obj + 0x1884, 0);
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
            g.st32(obj + 0x1890 + i, g.ld32(dir + i));
        g.st32(obj + 0x18D0, 1);
        g.st32(obj + 0x1B78, g.ld32(target + 0x2D28));
    }
    const uint32_t world = g.ld32(0x338B2Cu);
    const uint32_t current = g.ld32(world + 0x6C);
    g.st32(event, current);
    setReg(ctx, 4, world);
    setReg(ctx, 5, current);
    if (current == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    if (g.ld32(current + 0x50) != 2)
    {
        ret(ctx, 2);
        return;
    }
    if (g.ld32(current + 0x54) != 0xA)
    {
        ret(ctx, 0xA);
        return;
    }
    call(rdram, ctx, runtime, 0x18F138u, {world, event});
    retVoid(ctx);
}
} // namespace fn_00133440

// ===== 0x1335B8 OnAnimEvent_1335B8 (was 001335b8_OnAnimEvent_1335B8.cpp) =====
// 0x1335B8 OnAnimEvent_1335B8(player, name, f12..f14 = x, y, z): the player's animation events, by name
// (StrEqual_197160
// (0x197160), the last six StrEqualNoCase_1971A0 (0x1971A0)): SetTNFButtonPrompt / EnableTNFDisplay start / place the
// button prompt (0x6B4238, Start_108850 (0x108850), SetPositionAndNotify_108988 (0x108988)); GiveDamageNoFlinch is
// the
// player's method 0x2A0 with x; FootStep the right foot when y != 0 (Footstep_134718 (0x134718)); DoPickup sets
// +0x1A54;
// DamageEnemyTarget hits the target (+0x153C, kind 3 / 2 / 1 by x into its +0x2D80) through its method 0xD0 with
// {player, 0x14} and its +0xC18, uses up a melee weapon (kind 2, 10; UseItem_18F138 (0x18F138)), knocks it back from
// its
// height (GetFloat4C_125D68 (0x125D68), its +0x84 method 0x100) and marks the spot (Global33861C_1586D8 (0x1586D8),
// 0x157820); FireGun (0x137F08), ThrowWeapon (AimThrow_131810 (0x131810)), PlayerReload (a gun, kind 3:
// ReloadWeapon_18F840 (0x18F840)), WpnSwapNow (ReleasePairE0_191390 (0x191390) unless +0x1BB0, clears +0x1A58),
// SwitchWeapon (+0x1BB8 = 1 when +0x1BB0 is 2), Snd.Fire / Snd.Reload / Snd.Empty play the weapon's sound (+0xA8,
// +0xAC,
// +0xB0 of Call18D538_1902E0 (0x1902E0); FindEntry38ByName_10F398 (0x10F398), CallOnMain_10F220 (0x10F220) but not
// for
// reload, CallOnMain3_10F1F0 (0x10F1F0) at the weapon part (GetPartOf8_14D140 (0x14D140) +0x30, else the player),
// Call190338_190318 (0x190318)); ReduceStamina by x / 100 (DecreaseFloat1ABC_137950 (0x137950)); anything else goes
// to
// 0x124920.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001335b8 {
PS2X_DECOMP(0x1335B8, OnAnimEvent_1335B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), name = arg(ctx, 1);
    const float x = ctx->f[12], y = ctx->f[13], z = ctx->f[14];
    const Frame frame(ctx, 0xF0);
    auto is = [&](uint32_t text) { return call(rdram, ctx, runtime, 0x197160u, {name, text}) != 0; };
    auto isNoCase = [&](uint32_t text) { return call(rdram, ctx, runtime, 0x1971A0u, {name, text}) != 0; };
    const uint32_t game = 0x338B2Cu; // the game: +0x6C the weapon in hand, +0xE4 a held pair
    if (is(0x68DE18u)) // SetTNFButtonPrompt
    {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x108850u, {0x6B4238u});
        retVoid(ctx);
        return;
    }
    if (is(0x68DE30u)) // EnableTNFDisplay
    {
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = z;
        call(rdram, ctx, runtime, 0x108988u, {0x6B4238u});
        retVoid(ctx);
        return;
    }
    const bool noFlinch = is(0x68DE48u); // GiveDamageNoFlinch
    ctx->f[12] = x;
    if (noFlinch)
    {
        const uint32_t vtable = g.ld32(player + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2A0));
        const uint32_t method = g.ld32(vtable + 0x2A4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {player + delta});
        retVoid(ctx);
        return;
    }
    if (is(0x68DE60u)) // FootStep
    {
        ctx->f[0] = 0.0f;
        const bool right = !setCC(ctx, FPU_C_EQ_S(y, 0.0f));
        call(rdram, ctx, runtime, 0x134718u, {player, right ? 1u : 0u});
        retVoid(ctx);
        return;
    }
    if (is(0x68DE70u)) // DoPickup
    {
        g.st32(player + 0x1A54, 1);
        ret(ctx, 1);
        return;
    }
    if (is(0x68DE80u)) // DamageEnemyTarget
    {
        const uint32_t target = g.ld32(player + 0x153C);
        if (target == 0)
        {
            retVoid(ctx); // v0: StrEqual's answer
            return;
        }
        uint32_t kind = 1;
        ctx->f[0] = 3.0f;
        if (setCC(ctx, FPU_C_EQ_S(x, 3.0f)))
            kind = 3;
        else
        {
            ctx->f[0] = 2.0f;
            if (setCC(ctx, FPU_C_EQ_S(x, 2.0f)))
                kind = 2;
        }
        g.st32(target + 0x2D80, kind);
        // the hit: {player, 0x14} through the target's method 0xD0
        const uint32_t hit = frame.at(0);
        g.st32(hit + 0, player);
        g.st32(hit + 4, 0x14);
        const uint32_t body = target + 0x40, vt = g.ld32(target + 0x74);
        const uint32_t self = body + static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xD0)));
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {body});
        const uint32_t method = g.ld32(vt + 0xD4);
        ctx->f[12] = g.ldf(g.ld32(player + 0x153C) + 0xC18);
        setReg(ctx, 9, method); // t1: the method
        call(rdram, ctx, runtime, method, {self, player, part, hit, 0});
        // a melee weapon (kind 2, 10) is used up
        const uint32_t weaponAt = frame.at(0x50);
        const uint32_t weapon = g.ld32(g.ld32(game) + 0x6C);
        g.st32(weaponAt, weapon);
        if (weapon != 0 && g.ld32(weapon + 0x50) == 2 && g.ld32(weapon + 0x54) == 10)
            call(rdram, ctx, runtime, 0x18F138u, {g.ld32(game), weaponAt});
        // knocked back from its height
        const uint32_t at = frame.at(0x10), up = frame.at(0x20), at2 = frame.at(0x30), up2 = frame.at(0x40);
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(player + 0x153C) + 0x40});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(at + o, g.ld32(where + o));
        g.st32(up + 0, 0);
        g.stf(up + 4, 1.0f);
        g.st32(up + 8, 0);
        call(rdram, ctx, runtime, 0x125D68u, {g.ld32(player + 0x153C) + 0x40});
        g.stf(at + 4, FPU_ADD_S(g.ldf(at + 4), ctx->f[0]));
        const uint32_t knock = g.ld32(player + 0x153C) + 0x84, kvt = g.ld32(g.ld32(player + 0x153C) + 0x88);
        const uint32_t kmethod = g.ld32(kvt + 0x104);
        const uint32_t kself = knock + static_cast<int32_t>(static_cast<int16_t>(g.ld16(kvt + 0x100)));
        setReg(ctx, 8, knock); // t0: left
        setReg(ctx, 3, kmethod);
        call(rdram, ctx, runtime, kmethod, {kself, at, up, 0});
        // and the spot marked
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(at2 + o, g.ld32(at + o));
        g.st32(up2 + 0, 0);
        g.stf(up2 + 4, 1.0f);
        g.st32(up2 + 8, 0);
        const uint32_t marks = call(rdram, ctx, runtime, 0x1586D8u);
        ctx->f[0] = g.ldf(g.ld32(player + 0x153C) + 0xC18);
        const int32_t power = cvtWS(ctx->f[0]);
        ctx->f[1] = asFloat(static_cast<uint32_t>(power));
        call(rdram, ctx, runtime, 0x157820u, {marks, static_cast<uint32_t>(power), at2, up2});
        retVoid(ctx);
        return;
    }
    if (is(0x68DE98u)) // FireGun
    {
        call(rdram, ctx, runtime, 0x137F08u, {player, 0});
        retVoid(ctx);
        return;
    }
    if (is(0x68DEA0u)) // ThrowWeapon
    {
        call(rdram, ctx, runtime, 0x131810u, {player});
        retVoid(ctx);
        return;
    }
    if (is(0x68DEB0u)) // PlayerReload: a gun (kind 3)
    {
        const uint32_t weaponAt = frame.at(0x54);
        const uint32_t weapon = g.ld32(g.ld32(game) + 0x6C);
        g.st32(weaponAt, weapon);
        if (weapon == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(weapon + 0x50) != 3)
        {
            ret(ctx, 3);
            return;
        }
        call(rdram, ctx, runtime, 0x18F840u, {g.ld32(game), weaponAt});
        retVoid(ctx);
        return;
    }
    if (isNoCase(0x68DEC0u)) // WpnSwapNow
    {
        uint32_t v0 = 0x340000u; // left from a lui
        if (g.ld32(player + 0x1BB0) == 0)
        {
            if (g.ld32(g.ld32(game) + 0xE4) == 0)
                v0 = 0;
            else
            {
                call(rdram, ctx, runtime, 0x191390u, {g.ld32(game)});
                v0 = reg(ctx, 2);
            }
        }
        g.st32(player + 0x1A58, 0);
        ret(ctx, v0);
        return;
    }
    if (isNoCase(0x68D918u)) // SwitchWeapon
    {
        if (g.ld32(player + 0x1BB0) != 2)
        {
            ret(ctx, 2);
            return;
        }
        g.st32(player + 0x1BB8, 1);
        ret(ctx, 1);
        return;
    }
    // the weapon's sounds, at its part (or at the player)
    auto weaponSound = [&](uint32_t slot, bool start) {
        const uint32_t parts = player + 0x16C0;
        uint32_t at;
        if (call(rdram, ctx, runtime, 0x14D140u, {parts}) != 0)
            at = call(rdram, ctx, runtime, 0x14D140u, {parts}) + 0x30;
        else
            at = call(rdram, ctx, runtime, 0x13C330u, {player});
        const uint32_t sounds = player + 0x310, weapon = g.ld32(g.ld32(game) + 0x6C);
        const uint32_t info = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(game), weapon});
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {sounds, g.ld32(info + slot)});
        if (start)
            call(rdram, ctx, runtime, 0x10F220u, {sounds, entry});
        call(rdram, ctx, runtime, 0x10F1F0u, {sounds, entry, at});
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(game), weapon});
        retVoid(ctx);
    };
    if (isNoCase(0x68DED0u)) // Snd.Fire
    {
        weaponSound(0xA8, true);
        return;
    }
    if (isNoCase(0x68DEE0u)) // Snd.Reload
    {
        weaponSound(0xAC, false);
        return;
    }
    if (isNoCase(0x68DEF0u)) // Snd.Empty
    {
        weaponSound(0xB0, true);
        return;
    }
    if (isNoCase(0x68DF00u)) // ReduceStamina
    {
        ctx->f[12] = FPU_MUL_S(x, asFloat(0x3C23D70Au));
        call(rdram, ctx, runtime, 0x137950u, {player});
        retVoid(ctx);
        return;
    }
    ctx->f[12] = x;
    ctx->f[13] = y;
    ctx->f[14] = z;
    call(rdram, ctx, runtime, 0x124920u, {player, name});
    retVoid(ctx);
}
} // namespace fn_001335b8

// ===== 0x133BB0 Reset_133BB0 (was 00133bb0_Reset_133BB0.cpp) =====
// 0x133BB0 Reset_133BB0(obj): resets the player-like obj for a new start. Reset_125690 (0x125690) and obj's method
// +0x78 come first; then messages go out through NotifyAndRelease_1FF460 (0x1FF460) to the live handles at 0x6B44C8
// (with the method's answer), 0x6B46A0 (obj), 0x6B4768 and 0x6B4778 (obj's +0xC4), 0x6B4720 or 0x6B4728 (by +0x1524)
// and
// 0x6CBD90 (0), with Flicker_133238 (0x133238) set to (0, 0) after the first. The two arrays at 0x338378 / 0x33837C
// are
// freed (OperatorDeleteArray_202350 (0x202350)) and the four words at 0x338370 cleared, the model's atomics walked
// (RpClumpForAllAtomics_255168 (0x255168) with 0x12C100). The block at +0x16C0 is flushed and set up again
// (Flush_14D308 (0x14D308), PrepareAndApply_14D2C0 (0x14D2C0); with 0x3384D8 = 1 first SelectItem_18F520 (0x18F520)
// of
// the menu at 0x338B2C and no item, else the menu's +0x6C), then obj's method +0xC8. The element arrays +0x1AA0 /
// +0x1AA4
// are made when missing (CreateElementArray_276380 (0x276380) from +0xF0), +0xEAC gets CallOnField24_167198
// (0x167198), and the three named slots +0x15D8, +0x15D0, +0x15E8 are added to +0x320 (GetOrAddNamedSlot1_19FF28
// (0x19FF28)).
#include "ps2x_decomp.h"
namespace fn_00133bb0 {
PS2X_DECOMP(0x133BB0, Reset_133BB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t first = frame.at(0), msg = frame.at(0x10);
    const uint32_t kNone = 0x701A70u; // the empty handle
    call(rdram, ctx, runtime, 0x125690u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x78));
    const uint32_t method = g.ld32(vtable + 0x7C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t answer = reg(ctx, 2);
    const uint32_t h1 = g.ld32(0x6B44C8u);
    setReg(ctx, 5, h1);
    g.st32(first + 4, answer);
    g.st32(first, h1);
    if (h1 != g.ld32(kNone) && g.ld32(h1) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {first});
    ctx->f[12] = 0.0f;
    ctx->f[13] = 0.0f;
    call(rdram, ctx, runtime, 0x133238u, {obj});
    const uint32_t h2 = g.ld32(0x6B46A0u);
    if (h2 != g.ld32(kNone) && g.ld32(h2) != 0)
    {
        g.st32(msg, h2);
        g.st32(msg + 4, obj);
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t h3 = g.ld32(0x6B4768u);
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    if (h3 != g.ld32(kNone) && g.ld32(h3) != 0)
    {
        g.st32(msg, h3);
        g.st32(msg + 4, g.ld32(obj + 0xC4));
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t h4 = g.ld32(0x6B4778u);
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    if (h4 != g.ld32(kNone) && g.ld32(h4) != 0)
    {
        g.st32(msg, h4);
        g.st32(msg + 4, g.ld32(obj + 0xC4));
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t model = g.ld32(obj + 0xC4);
    if (g.ld32(0x338378u) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(0x338378u)});
    if (g.ld32(0x33837Cu) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(0x33837Cu)});
    g.st32(0x338370u, 0);
    g.st32(0x338378u, 0);
    g.st32(0x33837Cu, 0);
    g.st32(0x338374u, 0);
    call(rdram, ctx, runtime, 0x255168u, {model, 0x12C100u, 0});
    const uint32_t h5 = g.ld32(g.ld32(obj + 0x1524) != 0 ? 0x6B4720u : 0x6B4728u);
    if (h5 != g.ld32(kNone) && g.ld32(h5) != 0)
    {
        g.st32(msg, h5);
        g.st32(msg + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t h6 = g.ld32(0x6CBD90u);
    setReg(ctx, 5, h6);
    if (h6 != g.ld32(kNone) && g.ld32(h6) != 0)
    {
        g.st32(msg, h6);
        g.st32(msg + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t block = obj + 0x16C0;
    if (g.ld32(0x3384D8u) != 1)
    {
        const uint32_t item = g.ld32(g.ld32(0x338B2Cu) + 0x6C);
        call(rdram, ctx, runtime, 0x14D308u, {block});
        call(rdram, ctx, runtime, 0x14D2C0u, {block, obj, item});
    }
    else
    {
        call(rdram, ctx, runtime, 0x18F520u, {g.ld32(0x338B2Cu), 0});
        call(rdram, ctx, runtime, 0x14D308u, {block});
        call(rdram, ctx, runtime, 0x14D2C0u, {block, obj, 0});
    }
    const uint32_t vtable2 = g.ld32(obj + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xC8));
    const uint32_t method2 = g.ld32(vtable2 + 0xCC);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2});
    for (uint32_t at : {0x1AA0u, 0x1AA4u})
    {
        if (g.ld32(obj + at) != 0)
            continue;
        const uint32_t source = g.ld32(obj + 0xF0);
        if (source == 0)
            continue;
        const uint32_t count = g.ld32(g.ld32(source + 0x20) + 0x20);
        g.st32(obj + at, call(rdram, ctx, runtime, 0x276380u, {g.ld32(source + 4), count}));
    }
    if (g.ld32(obj + 0xEAC) != 0)
        call(rdram, ctx, runtime, 0x167198u, {g.ld32(obj + 0xEAC)});
    for (uint32_t name : {0x15D8u, 0x15D0u, 0x15E8u})
        call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + name, 0});
    retVoid(ctx);
}
} // namespace fn_00133bb0

// ===== 0x133F08 LoadSettings_133F08 (was 00133f08_LoadSettings_133F08.cpp) =====
// 0x133F08 LoadSettings_133F08(obj): reads the player's saved settings. Each one takes its name
// (GetTable68EA90_139120 (0x139120)), the settings store (FindOrCreate_6B4144_1F48D0 (0x1F48D0)) and its section
// named
// at 0x68DC80 (FindOrAddByName_1F4F58 (0x1F4F58)), then a reader by type (Call1F5340Kind7_1F4DD0 (0x1F4DD0) strings,
// Kind5_1F4DA0 (0x1F4DA0) floats, Kind1_1F4D20 (0x1F4D20) ints, Kind2_1F4D48 (0x1F4D48)). The names 1 and 2 go to
// SetNames_126E10 (0x126E10); 4 the health max +0xBD8, 3 the health share (1 at most; +0xBDC = +0xBD8 times it); 6 /
// 7
// the flags +0x1988 / +0x1524 (1 by default); 9 +0x1ABC (+0x1AC0 by default); 8 / 10 +0x1ACC / +0x1AB4; 14 the held
// item
// (SetHeld_137AC8 (0x137AC8)); 13 both +0x1B84 and +0x1B88, which is returned.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00133f08 {
PS2X_DECOMP(0x133F08, LoadSettings_133F08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t name1 = frame.at(0), name2 = frame.at(4), share = frame.at(8), held = frame.at(0xC);
    const uint32_t last = frame.at(0x10);
    const uint32_t kSection = 0x68DC80u;
    g.st32(name1, 0);
    g.st32(name2, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {1});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DD0u, {section, name, name1});
        }
    }
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {2});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 5, kSection);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 5, name);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DD0u, {section, name, name2});
        }
    }
    call(rdram, ctx, runtime, 0x126E10u, {obj, name1, name2});
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {4});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, obj + 0xBD8});
        }
    }
    g.stf(share, 1.0f);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {3});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, share});
        }
    }
    if (setCC(ctx, FPU_C_LT_S(1.0f, g.ldf(share))))
        g.stf(share, 1.0f);
    g.st32(obj + 0x1988, 1);
    g.stf(obj + 0xBDC, FPU_MUL_S(g.ldf(obj + 0xBD8), g.ldf(share)));
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {6});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {section, name, obj + 0x1988});
        }
    }
    g.st32(obj + 0x1524, 1);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {7});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {section, name, obj + 0x1524});
        }
    }
    g.stf(obj + 0x1ABC, g.ldf(obj + 0x1AC0));
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {9});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, obj + 0x1ABC});
        }
    }
    g.st32(obj + 0x1ACC, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {8});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, obj + 0x1ACC});
        }
    }
    g.st32(obj + 0x1AB4, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {10});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4DA0u, {section, name, obj + 0x1AB4});
        }
    }
    g.st32(held, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {14});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 5, kSection);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 5, name);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {section, name, held});
        }
    }
    call(rdram, ctx, runtime, 0x137AC8u, {obj, g.ld32(held)});
    g.st32(last, 0);
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x139120u, {13});
        const uint32_t store = call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 4, store);
        if (store != 0)
        {
            const uint32_t section = call(rdram, ctx, runtime, 0x1F4F58u, {store, kSection, 0});
            setReg(ctx, 4, section);
            if (section != 0)
                call(rdram, ctx, runtime, 0x1F4D48u, {section, name, last});
        }
    }
    const uint32_t value = g.ld32(last);
    g.st32(obj + 0x1B84, value);
    g.st32(obj + 0x1B88, value);
    ret(ctx, value);
}
} // namespace fn_00133f08

// ===== 0x1342A8 PublishPlayerData_1342A8 (was 001342a8_PublishPlayerData_1342A8.cpp) =====
// 0x1342A8 PublishPlayerData_1342A8(player): writes the player's state into the "PlayerData" script variables. Each
// value i goes through its name (GetTable68EA90_139120 (0x139120)(i)), the variable set (FindOrCreate_6B4144_1F48D0
// (0x1F48D0)) and the "PlayerData" entry (FindOrAddByName_1F4F58 (0x1F4F58), create 1; the string at 0x68DC80, or
// 0x68D530 for the two vectors), skipped when either is missing: 1 / 2 the pair from GetPairF70_126E90 (0x126E90)
// (Call1F5080Mode7_1F4C58 (0x1F4C58)), 3 the health ratio +0xBDC / +0xBD8 held at 1 (0 or less: 1) and 4 +0xBD8
// (Call1F5080Mode5Float_1F4C30 (0x1F4C30)), 11 / 12 the position and facing (GetPart40Vec40_13C308 (0x13C308),
// GetPart40Vec30_13C3D0 (0x13C3D0); Call1F5080Mode8_1F4CA8 (0x1F4CA8), 12 bytes), 13 +0x1B84
// (Call1F5080Mode2Ref_1F4BE0
// (0x1F4BE0)), 14 +0x1B8C (Call1F5080Mode1Ref_1F4BB8 (0x1F4BB8)); then when dead (+0xBDC <= 0) 6 and 7 = 1, else 6
// +0x1988, 7 +0x1524 and the floats 9 +0x1ABC, 8 +0x1ACC, 10 +0x1AB4.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001342a8 {
PS2X_DECOMP(0x1342A8, PublishPlayerData_1342A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t position = frame.at(0), facing = frame.at(0x10), pairA = frame.at(0x20), pairB = frame.at(0x24);
    const uint32_t kPlayerData = 0x68DC80u, kPlayerDataVec = 0x68D530u; // both "PlayerData"
    g.st32(pairA, 0);
    g.st32(pairB, 0);
    call(rdram, ctx, runtime, 0x126E90u, {player, pairA, pairB});
    // the entry for value i, 0 when the set or the entry is missing; name gets the value's name
    uint32_t name = 0;
    auto entry = [&](uint32_t i, uint32_t category) {
        name = call(rdram, ctx, runtime, 0x139120u, {i});
        const uint32_t set = call(rdram, ctx, runtime, 0x1F48D0u);
        if (set == 0)
            return 0u;
        return call(rdram, ctx, runtime, 0x1F4F58u, {set, category, 1});
    };
    // a word value (setter Mode7 / Mode2Ref / Mode1Ref) and a float one (Mode5Float)
    auto putWord = [&](uint32_t i, uint32_t setter, uint32_t value) {
        if (const uint32_t e = entry(i, kPlayerData))
            call(rdram, ctx, runtime, setter, {e, name, value});
    };
    auto putFloat = [&](uint32_t i, float value) {
        if (const uint32_t e = entry(i, kPlayerData))
        {
            ctx->f[12] = value;
            call(rdram, ctx, runtime, 0x1F4C30u, {e, name});
        }
    };
    putWord(1, 0x1F4C58u, g.ld32(pairA));
    putWord(2, 0x1F4C58u, g.ld32(pairB));
    // the health ratio, at most 1
    float ratio = 1.0f;
    const float health = g.ldf(player + 0xBDC);
    if (setCC(ctx, FPU_C_LT_S(0.0f, health)))
    {
        const float most = g.ldf(player + 0xBD8);
        if (most == 0.0f)
            ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
        ratio = FPU_DIV_S(health, most);
        if (setCC(ctx, FPU_C_LT_S(1.0f, ratio)))
            ratio = 1.0f;
    }
    putFloat(3, ratio);
    putFloat(4, g.ldf(player + 0xBD8));
    call(rdram, ctx, runtime, 0x13C308u, {player, position});
    if (const uint32_t e = entry(0xB, kPlayerDataVec))
        call(rdram, ctx, runtime, 0x1F4CA8u, {e, name, position, 0xC});
    call(rdram, ctx, runtime, 0x13C3D0u, {player, facing});
    if (const uint32_t e = entry(0xC, kPlayerDataVec))
        call(rdram, ctx, runtime, 0x1F4CA8u, {e, name, facing, 0xC});
    putWord(0xD, 0x1F4BE0u, g.ld32(player + 0x1B84));
    putWord(0xE, 0x1F4BB8u, g.ld32(player + 0x1B8C));
    if (setCC(ctx, FPU_C_LE_S(g.ldf(player + 0xBDC), 0.0f))) // dead
    {
        putWord(6, 0x1F4BB8u, 1);
        putWord(7, 0x1F4BB8u, 1);
    }
    else
    {
        putWord(6, 0x1F4BB8u, g.ld32(player + 0x1988));
        putWord(7, 0x1F4BB8u, g.ld32(player + 0x1524));
        putFloat(9, g.ldf(player + 0x1ABC));
        putFloat(8, g.ldf(player + 0x1ACC));
        putFloat(0xA, g.ldf(player + 0x1AB4));
    }
    retVoid(ctx);
}
} // namespace fn_001342a8

// ===== 0x134718 Footstep_134718 (was 00134718_Footstep_134718.cpp) =====
// 0x134718 Footstep_134718(obj, right): one footstep of the player (obj); right = 0 takes the left foot (bone 0x1D,
// counter +0x19C8), else the right (bone 0x18, counter +0x19C4). Finds the bone (CallFindIndex16_101A20 (0x101A20),
// Entry64AtEC_101A60 (0x101A60)) and its world matrix (0x24B670, frame +0x40 +0x10; the world at +0xC), then casts a
// ray
// from 0.5 above the foot to 2.5 below (Call218558OnItem_17BB18 (0x17BB18)). On a hit the matrix is rebuilt on the
// floor:
// the hit point, up = the hit normal, side = (old at x normal) made unit length (Dot3_1190B0 (0x1190B0)), at = normal
// x
// side, and the floor kind comes from the world's table +0x74 by the hit's +0x24 (0x22 with no hit). Standing near a
// marker
// (Global33861C_1586D8 (0x1586D8), NearAnyMarker_157FD8 (0x157FD8)) loads the foot's counter with the marker count
// 0x734FD8 and leaves a full print (Call158100WithPoint735048_1587D0 (0x1587D0), 1.0) with a step sound
// (GetPart40_13C330 (0x13C330), CallOnMain3_10F1F0 (0x10F1F0) on +0x310 with +0x14E8); otherwise a running counter
// leaves a
// print faded by counter / count, counts down (not below 0) and plays the step sound; a counter at 0 plays the
// floor's
// step (Global338300_10EF68 (0x10EF68), CallForPair_10F0B8 (0x10F0B8)).PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00134718 {
PS2X_DECOMP(0x134718, Footstep_134718, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), right = arg(ctx, 1);
    const Frame frame(ctx, 0x180);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    const uint32_t sp = frame.at(0);
    const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {obj, right == 0 ? 0x1Du : 0x18u});
    const uint32_t bone = call(rdram, ctx, runtime, 0x101A60u, {obj, index});
    const uint32_t world = g.ld32(obj + 0xC);
    if (bone == 0 || world == 0)
    {
        ret(ctx, bone);
        return;
    }
    // the foot's world matrix: rows at sp+0 (side), +0x10 (up), +0x20 (at), +0x30 (position)
    call(rdram, ctx, runtime, 0x24B670u, {sp, bone, g.ld32(obj + 0x40) + 0x10});
    const uint32_t pos = frame.at(0x40), at = frame.at(0x50), up = frame.at(0x60), side = frame.at(0x70);
    copy3(pos, sp + 0x30);
    copy3(at, sp + 0x20);
    copy3(up, sp + 0x10);
    copy3(side, sp + 0x00);
    uint32_t kind = 0x22;
    // a ray from 0.5 above the foot to 2.5 below
    const uint32_t top = frame.at(0xB0), bottom = frame.at(0xC0), from = frame.at(0xD0), to = frame.at(0xE0);
    const uint32_t hit = frame.at(0x80);
    copy3(top, pos);
    copy3(bottom, pos);
    g.stf(top + 4, FPU_ADD_S(g.ldf(top + 4), 0.5f));
    g.stf(bottom + 4, FPU_SUB_S(g.ldf(bottom + 4), 2.5f));
    copy3(from, top);
    copy3(to, bottom);
    setReg64(ctx, 8, g.ld64(bottom)); // t0 / t1: left by the copy
    setReg(ctx, 9, g.ld32(bottom + 8));
    if (call(rdram, ctx, runtime, 0x17BB18u, {world, from, to, hit}) != 0)
    {
        // on the floor: the hit point, and the hit normal as up
        copy3(pos, hit + 0x00);
        copy3(up, hit + 0x10);
        {
            const float ux = g.ldf(at + 0), uy = g.ldf(at + 4), uz = g.ldf(at + 8);
            const float nx = g.ldf(up + 0), ny = g.ldf(up + 4), nz = g.ldf(up + 8);
            const float sx = FPU_SUB_S(FPU_MUL_S(uy, nz), FPU_MUL_S(uz, ny));
            const float sz = FPU_SUB_S(FPU_MUL_S(ux, ny), FPU_MUL_S(uy, nx));
            const float sy = FPU_SUB_S(FPU_MUL_S(uz, nx), FPU_MUL_S(ux, nz));
            g.stf(side + 0, sx);
            g.stf(side + 8, sz);
            g.stf(side + 4, sy);
        }
        setReg64(ctx, 8, g.ld64(up)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(up + 8));
        call(rdram, ctx, runtime, 0x1190B0u, {side, side});
        const float len = FPU_SQRT_S(ctx->f[0]);
        float k = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            k = FPU_DIV_S(1.0f, len);
        const float vx = FPU_MUL_S(g.ldf(side + 0), k);
        const float vy = FPU_MUL_S(g.ldf(side + 4), k);
        const float vz = FPU_MUL_S(g.ldf(side + 8), k);
        g.stf(side + 0, vx);
        g.stf(side + 4, vy);
        g.stf(side + 8, vz);
        // at = up x side
        const float nx = g.ldf(up + 0), ny = g.ldf(up + 4), nz = g.ldf(up + 8);
        const float ax = FPU_SUB_S(FPU_MUL_S(ny, vz), FPU_MUL_S(nz, vy));
        const float ay = FPU_SUB_S(FPU_MUL_S(nz, vx), FPU_MUL_S(nx, vz));
        const float az = FPU_SUB_S(FPU_MUL_S(nx, vy), FPU_MUL_S(ny, vx));
        g.stf(at + 8, az);
        g.stf(at + 4, ay);
        g.stf(at + 0, ax);
        kind = g.ld32(g.ld32(world + 0x74) + g.ld32(hit + 0x24) * 4);
        copy3(sp + 0x10, up);
        copy3(sp + 0x20, at);
        copy3(sp + 0x00, side);
        copy3(sp + 0x30, pos);
        setReg64(ctx, 8, g.ld64(pos)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(pos + 8));
    }
    copy3(from, pos);
    setReg64(ctx, 4, g.ld64(pos)); // a0 / a1: left by the copy
    setReg(ctx, 5, g.ld32(pos + 8));
    const int32_t count = static_cast<int32_t>(g.ld32(0x734FD8u));
    const uint32_t counter = obj + (right != 0 ? 0x19C4u : 0x19C8u);
    const uint32_t markers = call(rdram, ctx, runtime, 0x1586D8u);
    if (call(rdram, ctx, runtime, 0x157FD8u, {markers, from}) != 0)
    {
        // near a marker: a full print
        g.st32(counter, static_cast<uint32_t>(count));
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
        call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0x14E8), where});
        const uint32_t prints = call(rdram, ctx, runtime, 0x1586D8u);
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, 0x1587D0u, {prints, sp});
        retVoid(ctx);
        return;
    }
    const int32_t left = static_cast<int32_t>(g.ld32(counter));
    if (left == 0)
    {
        // the floor's own step
        copy3(from, pos);
        setReg64(ctx, 8, g.ld64(pos)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(pos + 8));
        const uint32_t steps = call(rdram, ctx, runtime, 0x10EF68u);
        call(rdram, ctx, runtime, 0x10F0B8u, {steps, from, kind});
        retVoid(ctx);
        return;
    }
    // a fading print, counting down
    const float n = FPU_CVT_S_W(count);
    const float m = FPU_CVT_S_W(left);
    if (n == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float fade = FPU_DIV_S(m, n);
    const uint32_t prints = call(rdram, ctx, runtime, 0x1586D8u);
    ctx->f[12] = fade;
    call(rdram, ctx, runtime, 0x1587D0u, {prints, sp});
    // the new count goes through the stack: max(counter - 1, 0)
    const uint32_t slot = frame.at(right != 0 ? 0xF0 : 0xF8);
    const int32_t next = static_cast<int32_t>(g.ld32(counter)) - 1;
    g.st32(slot + 4, 0);
    g.st32(slot, static_cast<uint32_t>(next));
    g.st32(counter, g.ld32(next < 0 ? slot + 4 : slot));
    setReg(ctx, 5, next < 0 ? 1u : 0u); // a1 / a2: left
    setReg(ctx, 6, slot);
    const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
    call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0x14E8), where});
    retVoid(ctx);
}
} // namespace fn_00134718

// ===== 0x134C10 AimFlatAtTarget (was 00134c10_AimFlatAtTarget.cpp) =====
// 0x134C10 AimFlatAtTarget(obj, v): obj->+0x1B80 = v; the target point from Call188060Ex (0x188460)(on the
// stack, v passed on) minus GetPart40 (0x13C330)(obj) goes to obj->+0x1A40 with its y cleared; made unit length
// (Dot3 (0x1190B0) and a square root, kept as it is when that is not over 0) when it is not zero, else
// replaced by GetPart30 (0x13C3C0)(obj); obj->+0x1874 = 0; returns what the last call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00134c10 {
PS2X_DECOMP(0x134C10, AimFlatAtTarget, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    const Frame frame(ctx, 0x80);
    const uint32_t target = frame.at(0x10), here = frame.at(0x20), aim = obj + 0x1A40;
    g.st32(obj + 0x1B80, arg(ctx, 1));
    setReg(ctx, 4, target);
    call(rdram, ctx, runtime, 0x188460u);
    setReg64(ctx, 4, objWhole);
    const uint32_t part = call(rdram, ctx, runtime, 0x13C330u);
    g.stu64(here, g.ldu64(part));
    g.st32(here + 8, g.ld32(part + 8));
    for (uint32_t k = 0; k < 12; k += 4)
        g.stf(aim + k, FPU_SUB_S(g.ldf(target + k), g.ldf(here + k)));
    g.st32(aim + 4, 0);
    const float x = g.ldf(aim + 0), y = g.ldf(aim + 4), z = g.ldf(aim + 8);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    if (setCC(ctx, FPU_C_LT_S(0.0f, len2)))
    {
        call(rdram, ctx, runtime, 0x1190B0u, {aim, aim});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        const float nx = FPU_MUL_S(g.ldf(aim + 0), k);
        const float ny = FPU_MUL_S(g.ldf(aim + 4), k);
        const float nz = FPU_MUL_S(g.ldf(aim + 8), k);
        g.stf(aim + 0, nx);
        g.stf(aim + 4, ny);
        g.stf(aim + 8, nz);
        ctx->f[0] = nx;
    }
    else
    {
        setReg64(ctx, 4, objWhole);
        const uint32_t fwd = call(rdram, ctx, runtime, 0x13C3C0u);
        g.stu64(aim, g.ldu64(fwd));
        g.st32(aim + 8, g.ld32(fwd + 8));
    }
    g.st32(obj + 0x1874, 0);
    retVoid(ctx);
}
} // namespace fn_00134c10

// ===== 0x134DB0 AimFlatAtTargetAndPose (was 00134db0_AimFlatAtTargetAndPose.cpp) =====
// 0x134DB0 AimFlatAtTargetAndPose(obj, who): obj->+0x1A34 = who, obj->+0x1A58 = 1; aims obj->+0x1A40 at the
// target from Call188060Ex (0x188460) as AimFlatAtTarget (0x134C10) does; then by who->+0x110 (1, 0, other) adds
// the named slot obj + 0x15D0 / 0x15D8 / 0x15E8 to obj + 0x320 with GetOrAddNamedSlot1 (0x19FF28)(.., 1), and obj +
// 0x15E0 with 0; obj->+0x1874 = 0; returns what the last call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00134db0 {
PS2X_DECOMP(0x134DB0, AimFlatAtTargetAndPose, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), who = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    const Frame frame(ctx, 0x90);
    const uint32_t target = frame.at(0x10), here = frame.at(0x20), aim = obj + 0x1A40, anim = obj + 0x320;
    g.st32(obj + 0x1A34, who);
    g.st32(obj + 0x1A58, 1);
    setReg(ctx, 4, target);
    call(rdram, ctx, runtime, 0x188460u);
    setReg64(ctx, 4, objWhole);
    const uint32_t part = call(rdram, ctx, runtime, 0x13C330u);
    g.stu64(here, g.ldu64(part));
    g.st32(here + 8, g.ld32(part + 8));
    for (uint32_t k = 0; k < 12; k += 4)
        g.stf(aim + k, FPU_SUB_S(g.ldf(target + k), g.ldf(here + k)));
    g.st32(aim + 4, 0);
    const float x = g.ldf(aim + 0), y = g.ldf(aim + 4), z = g.ldf(aim + 8);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    if (setCC(ctx, FPU_C_LT_S(0.0f, len2)))
    {
        call(rdram, ctx, runtime, 0x1190B0u, {aim, aim});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        const float nx = FPU_MUL_S(g.ldf(aim + 0), k);
        const float ny = FPU_MUL_S(g.ldf(aim + 4), k);
        const float nz = FPU_MUL_S(g.ldf(aim + 8), k);
        g.stf(aim + 0, nx);
        g.stf(aim + 4, ny);
        g.stf(aim + 8, nz);
        ctx->f[0] = nx;
    }
    else
    {
        setReg64(ctx, 4, objWhole);
        const uint32_t fwd = call(rdram, ctx, runtime, 0x13C3C0u);
        g.stu64(aim, g.ldu64(fwd));
        g.st32(aim + 8, g.ld32(fwd + 8));
    }
    const uint32_t pose = g.ld32(who + 0x110);
    const uint32_t slot = pose == 1 ? obj + 0x15D0 : pose == 0 ? obj + 0x15D8 : obj + 0x15E8;
    call(rdram, ctx, runtime, 0x19FF28u, {anim, slot, 1});
    call(rdram, ctx, runtime, 0x19FF28u, {anim, obj + 0x15E0, 0});
    g.st32(obj + 0x1874, 0);
    retVoid(ctx);
}
} // namespace fn_00134db0

// ===== 0x134FC8 ReleaseHeld_134FC8 (was 00134fc8_ReleaseHeld_134FC8.cpp) =====
// 0x134FC8 ReleaseHeld_134FC8(obj): with a held object +0x1A34 in front (the facing +0x1A40 dotted with the
// position func_13C3C0 (0x13C3C0) is at least cos 5 degrees, the cosine *0x6B4698 worked out once with func_26C3A0
// (0x26C3A0)) and +0x1A54 set: the counter 3 goes up by one (func_17E428 (0x17E428) / func_17E440 (0x17E440)), the
// held object's method +0x30/+0x48 (obj, +0x1A50) is told, both are cleared, four sounds are set (func_19FF28
// (0x19FF28)(+0x320, +0x15E0 .. +0x15E8)), and +0x1874 = 1 (with +0x1860 = +0x1864 = 1 the first time).
// Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00134fc8 {
PS2X_DECOMP(0x134FC8, ReleaseHeld_134FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t at = frame.at(0);
    if (g.ld32(obj + 0x1A34) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(at + i, g.ld32(pos + i));
    setReg(ctx, 4, g.ld32(at + 8)); // a0: left by the copy
    const uint32_t facing = obj + 0x1A40;
    ctx->f[1] = FPU_MUL_S(g.ldf(at + 0), g.ldf(facing + 0));
    ctx->f[2] = FPU_MUL_S(g.ldf(at + 4), g.ldf(facing + 4));
    ctx->f[0] = FPU_MUL_S(g.ldf(at + 8), g.ldf(facing + 8));
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    const float dot = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    uint32_t v0 = g.ld32(0x6B469Cu);
    if (v0 == 0)
    {
        ctx->f[12] = asFloat(0x3DB2B8C2u); // 5 degrees in radians
        call(rdram, ctx, runtime, 0x26C3A0u);
        v0 = 1;
        g.stf(0x6B4698u, ctx->f[0]);
        g.st32(0x6B469Cu, v0);
    }
    ctx->f[0] = g.ldf(0x6B4698u);
    if (!setCC(ctx, FPU_C_OLE_S(ctx->f[0], dot)))
    {
        ret(ctx, v0);
        return;
    }
    if (g.ld32(obj + 0x1A54) == 0)
    {
        setReg(ctx, 4, 3); // a0: set in the branch's delay slot
        ret(ctx, 0);
        return;
    }
    const uint32_t sounds = obj + 0x320;
    call(rdram, ctx, runtime, 0x17E428u, {3});
    const int32_t count = cvtWS(ctx->f[0]);
    ctx->f[1] = asFloat(static_cast<uint32_t>(count));
    ctx->f[12] = FPU_CVT_S_W(count + 1);
    call(rdram, ctx, runtime, 0x17E440u, {3});
    const uint32_t held = g.ld32(obj + 0x1A34);
    setReg(ctx, 7, held); // a3: the held object, left in a3
    const uint32_t vtable = g.ld32(held + 0x30);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x48));
    const uint32_t method = g.ld32(vtable + 0x4C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {held + delta, obj, g.ld32(obj + 0x1A50)});
    g.st32(obj + 0x1A34, 0);
    g.st32(obj + 0x1A54, 0);
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, obj + 0x15E0, 1});
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, obj + 0x15D8, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, obj + 0x15D0, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, obj + 0x15E8, 0});
    const uint32_t was = g.ld32(obj + 0x1874);
    setReg(ctx, 3, 1);
    if (was == 0)
    {
        g.st32(obj + 0x1864, 1);
        g.st32(obj + 0x1860, 1);
    }
    g.st32(obj + 0x1874, 1);
    ret(ctx, was);
}
} // namespace fn_00134fc8

// ===== 0x135150 GetPartEntries135150 (was 00135150_GetPartEntries135150.cpp) =====
// 0x135150 GetPartEntries135150(obj, recA, recB, out1, out2 in t0, out3 in t1, out4 in t2): looks up (and
// caches in obj->+0x19CC ..) the indices of the named parts 5 and 3 (CallFindIndex16_101A20 (0x101A20)) and their
// entries (Entry64AtEC (0x101A60)); then, from the table at obj->+0xF0 when obj->+0x2A4 is set
// (CallFindIndex16_101A40
// (0x101A40) and Entry64AtF0 (0x101AA8)) or else from the one at obj->+0xEC, the entries of parts 4, 5 (3 tables
// in the second case uses the cached part 5), 0x1E and 0x1F go to *out1 .. *out4 and the records of the first two
// (table->+0x20 + index * its +0x24 + 0x4C, cached) to *recA / *recB when given; returns the last one stored
#include "ps2x_decomp.h"
namespace fn_00135150 {
PS2X_DECOMP(0x135150, GetPartEntries135150, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0), recA = arg(ctx, 1), recB = arg(ctx, 2), out1 = arg(ctx, 3);
    const uint32_t out2 = reg(ctx, 8), out3 = reg(ctx, 9), out4 = reg(ctx, 10);
    const uint32_t none = 0xFFFFFFFFu;
    auto lookup = [&](uint32_t fn, uint64_t a1) {
        setReg64(ctx, 4, objWhole);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto word = [&](uint32_t off) { return static_cast<uint64_t>(sext(g.ld32(obj + off))); };
    auto record = [&](uint32_t table, uint32_t index) {
        const uint32_t base = g.ld32(g.ld32(obj + table) + 0x20);
        return base + index * g.ld32(base + 0x24) + 0x4C;
    };
    if (g.ld32(obj + 0x19D4) == none)
        g.st32(obj + 0x19D4, static_cast<uint32_t>(lookup(0x101A20u, 5)));
    if (g.ld32(obj + 0x19CC) == 0)
        g.st32(obj + 0x19CC, static_cast<uint32_t>(lookup(0x101A60u, word(0x19D4))));
    if (g.ld32(obj + 0x19D8) == none)
        g.st32(obj + 0x19D8, static_cast<uint32_t>(lookup(0x101A20u, 3)));
    if (g.ld32(obj + 0x19D0) == 0)
        g.st32(obj + 0x19D0, static_cast<uint32_t>(lookup(0x101A60u, word(0x19D8))));
    uint32_t idxA, idxB, cacheA, cacheB, find, entry, table;
    if (g.ld32(obj + 0x2A4) != 0)
    {
        idxA = 0x19EC; cacheA = 0x19F0; idxB = 0x19E8; cacheB = 0x19F4;
        find = 0x101A40u; entry = 0x101AA8u; table = 0xF0;
    }
    else
    {
        idxA = 0x19DC; cacheA = 0x19E0; idxB = 0x19D4; cacheB = 0x19E4;
        find = 0x101A20u; entry = 0x101A60u; table = 0xEC;
    }
    if (g.ld32(obj + idxA) == none)
        g.st32(obj + idxA, static_cast<uint32_t>(lookup(find, 4)));
    if (g.ld32(obj + cacheA) == 0)
        g.st32(obj + cacheA, record(table, g.ld32(obj + idxA)));
    g.st32(out1, static_cast<uint32_t>(lookup(entry, word(idxA))));
    if (table == 0xF0 && g.ld32(obj + idxB) == none)
        g.st32(obj + idxB, static_cast<uint32_t>(lookup(find, 5)));
    if (g.ld32(obj + cacheB) == 0)
        g.st32(obj + cacheB, record(table, g.ld32(obj + idxB)));
    const uint32_t e2 = static_cast<uint32_t>(lookup(entry, word(idxB)));
    g.st32(out2, e2);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x1E);
    call(rdram, ctx, runtime, find);
    g.st32(out3, static_cast<uint32_t>(lookup(entry, reg64(ctx, 2))));
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x1F);
    call(rdram, ctx, runtime, find);
    g.st32(out4, static_cast<uint32_t>(lookup(entry, reg64(ctx, 2))));
    if (recA != 0)
    {
        ret(ctx, g.ld32(obj + cacheA));
        g.st32(recA, g.ld32(obj + cacheA));
    }
    if (recB != 0)
    {
        ret(ctx, g.ld32(obj + cacheB));
        g.st32(recB, g.ld32(obj + cacheB));
    }
    retVoid(ctx);
}
} // namespace fn_00135150

// ===== 0x135420 AimAngles_135420 (was 00135420_AimAngles_135420.cpp) =====
// 0x135420 AimAngles_135420(out, matrix, target, behind): the angles in degrees from matrix (right +0, up +0x10,
// at +0x20, position +0x30) to target, into out = {pitch, yaw}. The direction (scaled by 100 when its length squared
// is
// under 0.9, then unit length: Dot3_1190B0 (0x1190B0), left as is when not above 0) is behind when its dot with "at"
// is 0 or less (*behind, when given). Flattened onto the up plane (the same scaling and unit length) its angle to
// "at"
// (Acosf26CC80 (0x26CC80) of the dot held to -1..1) is the yaw, negative on the left (right dot below 0). The pitch
// is
// the angle between the flat and the full direction, negative below; 0 when behind. Returns out.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00135420 {
PS2X_DECOMP(0x135420, AimAngles_135420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1), target = arg(ctx, 2), behindAt = arg(ctx, 3);
    const Frame frame(ctx, 0xF0);
    const uint32_t angles = frame.at(0), from = frame.at(0x10), dir = frame.at(0x20), flat = frame.at(0x30);
    const uint32_t lift = frame.at(0x40), up = frame.at(0x50), upPart = frame.at(0x60);
    const uint32_t kRight = m + 0x0, kUp = m + 0x10, kAt = m + 0x20;
    const float kNear = asFloat(0x3F666666u), kToDegrees = asFloat(0x42652EE0u);
    auto copy3 = [&](uint32_t to, uint32_t src) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(src + o));
    };
    auto dot = [&](uint32_t a, uint32_t b) {
        const float x = FPU_MUL_S(g.ldf(a + 0), g.ldf(b + 0)), y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
        return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    // a short v (length squared under 0.9) times 100, then unit length
    auto unit = [&](uint32_t v) {
        if (setCC(ctx, FPU_C_LT_S(dot(v, v), kNear)))
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(v + o, FPU_MUL_S(g.ldf(v + o), 100.0f));
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        ctx->f[3] = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            ctx->f[3] = FPU_DIV_S(1.0f, len);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), ctx->f[3]));
    };
    // the angle (degrees) whose cosine is c, held to -1..1
    auto angle = [&](float c) {
        if (setCC(ctx, FPU_C_LT_S(1.0f, c)))
            c = 1.0f;
        if (setCC(ctx, FPU_C_LT_S(c, -1.0f)))
            c = -1.0f;
        ctx->f[12] = c;
        call(rdram, ctx, runtime, 0x26CC80u);
        return FPU_MUL_S(ctx->f[0], kToDegrees);
    };
    copy3(from, m + 0x30);
    copy3(dir, target);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(dir + o, FPU_SUB_S(g.ldf(dir + o), g.ldf(from + o)));
    unit(dir);
    const bool behind = setCC(ctx, FPU_C_LE_S(dot(dir, kAt), 0.0f));
    if (behindAt != 0)
        g.st32(behindAt, behind ? 1u : 0u);
    // the direction flattened onto the up plane
    copy3(flat, dir);
    const float rise = dot(flat, kUp);
    copy3(up, kUp);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(upPart + o, FPU_MUL_S(g.ldf(up + o), -rise));
    copy3(lift, upPart);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(flat + o, FPU_ADD_S(g.ldf(flat + o), g.ldf(lift + o)));
    setReg(ctx, 6, g.ld32(upPart + 8)); // a2: left by the copy
    unit(flat);
    const float yaw = angle(dot(flat, kAt));
    g.stf(angles + 4, yaw);
    ctx->f[0] = FPU_MUL_S(g.ldf(flat + 8), g.ldf(kRight + 8));
    if (setCC(ctx, FPU_C_LT_S(dot(flat, kRight), 0.0f))) // to the left
    {
        ctx->f[0] = -yaw;
        g.stf(angles + 4, ctx->f[0]);
    }
    if (behind)
    {
        g.stf(angles + 0, 0.0f);
    }
    else
    {
        const float pitch = angle(dot(flat, dir));
        g.stf(angles + 0, pitch);
        ctx->f[0] = FPU_MUL_S(g.ldf(dir + 8), g.ldf(kUp + 8));
        if (setCC(ctx, FPU_C_LT_S(dot(dir, kUp), 0.0f))) // below
        {
            ctx->f[0] = -pitch;
            g.stf(angles + 0, ctx->f[0]);
        }
    }
    g.st64(out, g.ld64(angles));
    ret(ctx, out);
}
} // namespace fn_00135420

// ===== 0x1358F0 UpdateHeadLook_1358F0 (was 001358f0_UpdateHeadLook_1358F0.cpp) =====
// 0x1358F0 UpdateHeadLook_1358F0(player, f12 = dt): turns the player's head toward what it looks at (only with
// +0x1878, not
// with flag bit 8 of +0xB5C, and with +0x1CC (when +0x2A4) or else +0x1C8 set). Takes the body part matrices
// (GetPartEntries135150_135150 (0x135150)) and the two bones +0x19CC, +0x19D0 (0x24B670 in the frame +0x40 +0x10).
// The rest
// angles are AimAngles_135420 (0x135420) from the second bone to its own position plus the first bone's "at"; with a
// target
// (+0x1538, else the global one at 0x338AC0 +0x104; none with flag bit 18 of +0xB5C) the wanted angles (+0x19F8 yaw,
// +0x19FC pitch) aim at its position (Call188060Ex_188460 (0x188460)), the rest yaw when behind. The pitch is held to
// +0x1A14..+0x1A10, the yaw to +0x1A1C..+0x1A18 times 1 - (pitch / its limit) squared. Looking at the same target and
// within 0.02 of both locks (+0x1A2C) the head; otherwise the head (+0x1A00, +0x1A04) moves toward the wanted angles
// at most
// +0x1A08 / +0x1A0C times dt, plus how the rest angles (+0x1A24) moved. Then the head and neck parts are turned
// (MatrixRotate24B8C8_24B8C8 (0x24B8C8) about 0x68E440 and 0x68E430) by the head angles from rest times +0x1A20 (when
// 0x3383BC) and fully (when 0x3383C0, with the two linked parts moved along, MatrixTransform24BE90_24BE90
// (0x24BE90)).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered,
// denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001358f0 {
PS2X_DECOMP(0x1358F0, UpdateHeadLook_1358F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1B0);
    if (g.ld32(player + 0x1878) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t flags = player + 0x320 + 0x83C;
    if ((g.ld32(flags) >> 8 & 1) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t looking = g.ld32(player + (g.ld32(player + 0x2A4) != 0 ? 0x1CCu : 0x1C8u));
    if (looking == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t head = frame.at(0), neck = frame.at(0x40), rest = frame.at(0x80), ahead = frame.at(0x90);
    const uint32_t angles = frame.at(0xA0), neck2 = frame.at(0xB0), aimAt = frame.at(0xF0), parts = frame.at(0x100);
    const uint32_t behind = frame.at(0x118);
    for (uint32_t i = 0; i < 6; ++i)
        g.st32(parts + 4 * i, 0);
    const uint32_t p = parts;
    call(rdram, ctx, runtime, 0x135150u, {player, p, p + 4, p + 8, p + 0xC, p + 0x10, p + 0x14});
    g.st32(behind, 0);
    uint32_t target = g.ld32(player + 0x1538);
    if (target == 0)
        target = g.ld32(g.ld32(0x338AC0u) + 0x104);
    call(rdram, ctx, runtime, 0x24B670u, {head, g.ld32(player + 0x19CC), g.ld32(player + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x24B670u, {neck, g.ld32(player + 0x19D0), g.ld32(player + 0x40) + 0x10});
    // the rest angles: from the neck bone along the head's "at"
    g.st32(rest + 0, 0);
    g.st32(rest + 4, 0);
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(ahead + o, g.ld32(neck + 0x30 + o));
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(ahead + o, FPU_ADD_S(g.ldf(ahead + o), g.ldf(head + 0x20 + o)));
    call(rdram, ctx, runtime, 0x135420u, {angles, neck, ahead, 0});
    g.st64(rest, g.ld64(angles));
    if ((g.ld32(flags) >> 18 & 1) != 0)
        target = 0;
    if (target != 0)
    {
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.st64(neck2 + o, g.ld64(neck + o));
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(neck2 + 0x30 + o, g.ld32(head + 0x30 + o));
        setReg(ctx, 6, g.ld32(head + 0x38)); // a2 / a3: left by the copies
        setReg64(ctx, 7, g.ld64(neck + 0x30));
        call(rdram, ctx, runtime, 0x188460u, {aimAt, target});
        call(rdram, ctx, runtime, 0x135420u, {angles, neck2, aimAt, behind});
        g.st64(player + 0x19F8, g.ld64(angles));
        if (g.ld32(behind) != 0)
            g.st32(player + 0x19F8, g.ld32(rest));
    }
    else
    {
        g.st64(player + 0x19F8, g.ld64(rest));
    }
    // hold the pitch, and the yaw by how far the pitch is turned
    {
        const float pitch = g.ldf(player + 0x19FC);
        if (setCC(ctx, FPU_C_LT_S(g.ldf(player + 0x1A10), pitch)))
            g.st32(player + 0x19FC, g.ld32(player + 0x1A10));
        else if (setCC(ctx, FPU_C_LT_S(pitch, g.ldf(player + 0x1A14))))
            g.st32(player + 0x19FC, g.ld32(player + 0x1A14));
    }
    const float pitch = g.ldf(player + 0x19FC);
    const float limit = setCC(ctx, FPU_C_LT_S(0.0f, pitch)) ? g.ldf(player + 0x1A10) : g.ldf(player + 0x1A14);
    if (limit == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float r = FPU_DIV_S(pitch, limit);
    const float room = FPU_SUB_S(1.0f, FPU_MUL_S(r, r));
    const float yawMax = FPU_MUL_S(g.ldf(player + 0x1A18), room), yawMin = FPU_MUL_S(g.ldf(player + 0x1A1C), room);
    const float yaw = g.ldf(player + 0x19F8);
    if (setCC(ctx, FPU_C_LT_S(yawMax, yaw)))
        g.stf(player + 0x19F8, yawMax);
    else if (setCC(ctx, FPU_C_LT_S(yaw, yawMin)))
        g.stf(player + 0x19F8, yawMin);
    // locked on: the same target as before and already there
    const uint32_t last = g.ld32(player + 0x1A30);
    if (last == 0 || target == 0 || last != target)
        g.st32(player + 0x1A2C, 0);
    else if (g.ld32(player + 0x1A2C) == 0)
    {
        const float kNear = asFloat(0x3CA3D70Au);
        if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(FPU_SUB_S(g.ldf(player + 0x1A00), g.ldf(player + 0x19F8))), kNear)) &&
            setCC(ctx, FPU_C_LT_S(FPU_ABS_S(FPU_SUB_S(g.ldf(player + 0x1A04), g.ldf(player + 0x19FC))), kNear)))
            g.st32(player + 0x1A2C, 1);
    }
    g.st32(player + 0x1A30, target);
    if (g.ld32(behind) == 0 && g.ld32(player + 0x1A2C) != 0)
    {
        g.st64(player + 0x1A00, g.ld64(player + 0x19F8));
    }
    else
    {
        // move toward the wanted angles, at most the turn speed, plus how the rest moved
        const float restYaw = FPU_SUB_S(g.ldf(rest + 0), g.ldf(player + 0x1A24));
        const float restPitch = FPU_SUB_S(g.ldf(rest + 4), g.ldf(player + 0x1A28));
        const float yawStep = FPU_MUL_S(g.ldf(player + 0x1A08), dt);
        const float curYaw = g.ldf(player + 0x1A00);
        float dYaw = FPU_SUB_S(g.ldf(player + 0x19F8), curYaw);
        const float upYaw = FPU_ADD_S(yawStep, restYaw);
        if (setCC(ctx, FPU_C_LT_S(upYaw, dYaw)))
            dYaw = upYaw;
        else
        {
            const float downYaw = FPU_ADD_S(FPU_NEG_S(yawStep), restYaw);
            if (setCC(ctx, FPU_C_LT_S(dYaw, downYaw)))
                dYaw = downYaw;
        }
        const float pitchStep = FPU_MUL_S(g.ldf(player + 0x1A0C), dt);
        float dPitch = FPU_SUB_S(g.ldf(player + 0x19FC), g.ldf(player + 0x1A04));
        g.stf(player + 0x1A00, FPU_ADD_S(curYaw, dYaw));
        const float upPitch = FPU_ADD_S(pitchStep, restPitch);
        if (setCC(ctx, FPU_C_LT_S(upPitch, dPitch)))
            dPitch = upPitch;
        else
        {
            const float downPitch = FPU_ADD_S(FPU_NEG_S(pitchStep), restPitch);
            if (setCC(ctx, FPU_C_LT_S(dPitch, downPitch)))
                dPitch = downPitch;
        }
        g.stf(player + 0x1A04, FPU_ADD_S(g.ldf(player + 0x1A04), dPitch));
    }
    // turn the head parts by the head angles from rest
    g.st64(player + 0x1A24, g.ld64(rest));
    const float turnYaw = FPU_SUB_S(g.ldf(player + 0x1A00), g.ldf(rest + 0));
    const float turnPitch = FPU_SUB_S(g.ldf(player + 0x1A04), g.ldf(rest + 4));
    const float share = g.ldf(player + 0x1A20);
    const float shareYaw = FPU_MUL_S(turnYaw, share);
    ctx->f[0] = g.ldf(player + 0x1A00); // f0: left
    ctx->f[12] = FPU_MUL_S(turnPitch, share);
    if (g.ld32(0x3383BCu) != 0)
    {
        call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(parts + 8), 0x68E440u, 1});
        ctx->f[12] = FPU_NEG_S(shareYaw);
        call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(parts + 8), 0x68E430u, 1});
    }
    if (g.ld32(0x3383C0u) == 0)
    {
        ret(ctx, 0x340000u); // v0: left from a lui
        return;
    }
    call(rdram, ctx, runtime, 0x24B9F0u, {angles, g.ld32(parts + 0xC)});
    ctx->f[12] = turnPitch;
    call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(parts + 0xC), 0x68E440u, 1});
    ctx->f[12] = FPU_NEG_S(turnYaw);
    call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(parts + 0xC), 0x68E430u, 1});
    // the two linked parts follow
    const uint32_t linkA = g.ld32(parts + 0x10);
    if (linkA == 0 || g.ld32(parts + 0x14) == 0)
    {
        ret(ctx, g.ld32(parts + 0x14)); // v0: left
        return;
    }
    call(rdram, ctx, runtime, 0x24BE90u, {linkA, angles, 2});
    call(rdram, ctx, runtime, 0x24BE90u, {g.ld32(parts + 0x14), angles, 2});
    call(rdram, ctx, runtime, 0x24BE90u, {g.ld32(parts + 0x10), g.ld32(parts + 0xC), 2});
    call(rdram, ctx, runtime, 0x24BE90u, {g.ld32(parts + 0x14), g.ld32(parts + 0xC), 2});
    retVoid(ctx);
}
} // namespace fn_001358f0

// ===== 0x135EA0 UpdateStamina_135EA0 (was 00135ea0_UpdateStamina_135EA0.cpp) =====
// 0x135EA0 UpdateStamina_135EA0(player, dt): the rate of recovery comes from the height of the current entry
// (func_1A09B8 (0x1A09B8) with method 0xE8 of the vtable +0x34 when +0x320 +0x83C has bit 19, else func_1A08C0
// (0x1A08C0)): +0x1BD0 normally, +0x1BD4 above +0x1BDC, +0x1BD8 above +0x1BE0 (that one also drains) or when method
// 0x178
// answers. The hold timer +0x1ACC runs down by dt * rate and at 0 refills +0x1ABC from +0x1AC0; the delay +0x1AB4
// runs
// down by dt. The level at 0x6B426C is 1, or +0x1AD8 while the hold timer runs. With no delay and the state +0x1B84
// not
// 10: drain (DecreaseFloat1ABC_137950 (0x137950), dt * +0x1AC4) or recovery (AddFloat1ABCUpTo1AC0_1379A0 (0x1379A0),
// dt * +0x1AC8, while +0x1ABC is above 0), a drain of 0x6B4264 * +0x1ADC * dt while the flags at 0x6B4250 / 0x6B4254
// /
// 0x6B427C are all set, and when method 0x48 of the part +0x44 (vtable +0x48) starts an action (+0x1AB8 was 0)
// outside
// states 1-3 and 9 (IsState1To3Or9_137A98 (0x137A98)), a drain of +0x1AE0 * method 0xA0's answer. +0x1AB8 keeps the
// answer.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00135ea0 {
PS2X_DECOMP(0x135EA0, UpdateStamina_135EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t entry = frame.at(0);
    const uint32_t state = player + 0x320;
    if (((g.ld32(state + 0x83C) >> 19) & 1) != 0)
    {
        const uint32_t vtableE = g.ld32(player + 0x34);
        const int32_t deltaE = static_cast<int16_t>(g.ld16(vtableE + 0xE8));
        const uint32_t methodE = g.ld32(vtableE + 0xEC);
        setReg(ctx, 3, vtableE);
        setReg(ctx, 2, methodE);
        call(rdram, ctx, runtime, methodE, {player + deltaE});
        call(rdram, ctx, runtime, 0x1A09B8u, {state, reg(ctx, 2), entry});
    }
    else
        call(rdram, ctx, runtime, 0x1A08C0u, {state, entry});
    const float height = g.ldf(entry + 8);
    ctx->f[1] = height;
    bool draining = false;
    float rate = g.ldf(player + 0x1BD0);
    ctx->f[0] = g.ldf(player + 0x1BE0);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], height)))
    {
        draining = true;
        rate = g.ldf(player + 0x1BD8);
    }
    else
    {
        ctx->f[0] = g.ldf(player + 0x1BDC);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], height)))
            rate = g.ldf(player + 0x1BD4);
    }
    const uint32_t vtableRun = g.ld32(player + 0x34);
    const int32_t deltaRun = static_cast<int16_t>(g.ld16(vtableRun + 0x178));
    const uint32_t methodRun = g.ld32(vtableRun + 0x17C);
    setReg(ctx, 3, vtableRun);
    setReg(ctx, 2, methodRun);
    call(rdram, ctx, runtime, methodRun, {player + deltaRun});
    if (reg(ctx, 2) != 0)
        rate = g.ldf(player + 0x1BD8);
    const float zero = 0.0f;
    const float hold = g.ldf(player + 0x1ACC);
    if (setCC(ctx, FPU_C_OLT_S(zero, hold)))
    {
        ctx->f[0] = FPU_SUB_S(hold, FPU_MUL_S(dt, rate));
        g.stf(player + 0x1ACC, ctx->f[0]);
        if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
        {
            ctx->f[0] = g.ldf(player + 0x1AC0);
            g.stf(player + 0x1ACC, zero);
            g.stf(player + 0x1ABC, ctx->f[0]);
        }
    }
    ctx->f[0] = g.ldf(player + 0x1AB4);
    if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
    {
        ctx->f[0] = FPU_SUB_S(ctx->f[0], dt);
        g.stf(player + 0x1AB4, ctx->f[0]);
    }
    const uint32_t globals = 0x6B4238u;
    g.stf(globals + 0x34, 1.0f);
    ctx->f[0] = g.ldf(player + 0x1AB4);
    if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(player + 0x1B84) == 0xA)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(player + 0x1ACC);
    if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
    {
        ctx->f[0] = g.ldf(player + 0x1AD8);
        g.stf(globals + 0x34, ctx->f[0]);
        ret(ctx, 1);
        return;
    }
    if (draining)
    {
        ctx->f[12] = FPU_MUL_S(dt, g.ldf(player + 0x1AC4));
        call(rdram, ctx, runtime, 0x137950u, {player});
    }
    else
    {
        ctx->f[0] = g.ldf(player + 0x1ABC);
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
        {
            ctx->f[12] = FPU_MUL_S(dt, g.ldf(player + 0x1AC8));
            call(rdram, ctx, runtime, 0x1379A0u, {player});
        }
    }
    if (g.ld32(globals + 0x1C) != 0 && g.ld32(globals + 0x18) != 0 && g.ld32(globals + 0x44) != 0)
    {
        ctx->f[0] = g.ldf(player + 0x1ADC);
        ctx->f[12] = FPU_MUL_S(FPU_MUL_S(g.ldf(globals + 0x2C), ctx->f[0]), dt);
        call(rdram, ctx, runtime, 0x137950u, {player});
    }
    const uint32_t vtableAct = g.ld32(player + 0x44 + 0x4);
    const int32_t deltaAct = static_cast<int16_t>(g.ld16(vtableAct + 0x48));
    const uint32_t methodAct = g.ld32(vtableAct + 0x4C);
    setReg(ctx, 3, vtableAct);
    setReg(ctx, 2, methodAct);
    call(rdram, ctx, runtime, methodAct, {player + 0x44 + deltaAct});
    const uint32_t action = reg(ctx, 2);
    if (action == 0)
    {
        g.st32(player + 0x1AB8, 0);
        ret(ctx, 0);
        return;
    }
    uint32_t v0 = g.ld32(player + 0x1AB8);
    if (v0 == 0)
    {
        v0 = call(rdram, ctx, runtime, 0x137A98u, {player});
        if (v0 == 0)
        {
            const uint32_t vtableCost = g.ld32(player + 0x44 + 0x4);
            const int32_t deltaCost = static_cast<int16_t>(g.ld16(vtableCost + 0xA0));
            const uint32_t methodCost = g.ld32(vtableCost + 0xA4);
            setReg(ctx, 2, vtableCost);
            setReg(ctx, 3, methodCost);
            call(rdram, ctx, runtime, methodCost, {player + 0x44 + deltaCost});
            ctx->f[12] = FPU_MUL_S(g.ldf(player + 0x1AE0), ctx->f[0]);
            v0 = call(rdram, ctx, runtime, 0x137950u, {player});
        }
    }
    g.st32(player + 0x1AB8, action);
    ret(ctx, v0);
}
} // namespace fn_00135ea0

// ===== 0x136148 UpdateHeartbeat_136148 (was 00136148_UpdateHeartbeat_136148.cpp) =====
// 0x136148 UpdateHeartbeat_136148(obj, dt): the low-health heartbeat. With health (+0xBDC / +0xBD8) under full, the
// beat rate
// runs from +0x1AE4 (at full) to +0x1AE8 (at none), kept between them. The timer +0x1AFC counts down by dt; when it
// runs
// out it restarts at 60 / rate, a beat starts (+0x1B04 = 1, +0x1B00 = the time to the second beat by the share at
// 0x3383C4) and the handle at 0x6B4710 is told (NotifyAndRelease_1FF460 (0x1FF460)); when the timer passes +0x1B00
// the
// second beat starts (+0x1B08 = 1, the handle at 0x6B4718). Each beat fades by dt * +0x1B20 * rate, its pulse being
// 1 + cos((beat - 0.5) * 2 pi) (Cosf26C3A0_26C3A0 (0x26C3A0)); the stronger pulse, scaled down above +0x1B1C health
// (none from half health), times +0x1B24 * rate / 2 (up to 255) goes to SetGlobal33E710_1E48E8 (0x1E48E8). At full
// health the timer is cleared and 0 is sent.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00136148 {
PS2X_DECOMP(0x136148, UpdateHeartbeat_136148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x50);
    const uint32_t msg = frame.at(0);
    const float one = 1.0f, zero = 0.0f, half = 0.5f;
    const float maxHealth = g.ldf(obj + 0xBD8);
    if (maxHealth == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    const float health = FPU_DIV_S(g.ldf(obj + 0xBDC), maxHealth);
    if (!setCC(ctx, FPU_C_LT_S(health, one)))
    {
        g.st32(obj + 0x1AFC, 0);
        call(rdram, ctx, runtime, 0x1E48E8u, {0});
        retVoid(ctx);
        return;
    }
    const float hurt = FPU_DIV_S(FPU_SUB_S(health, one), -1.0f);
    const float slow = g.ldf(obj + 0x1AE4), fast = g.ldf(obj + 0x1AE8);
    const float wanted = FPU_ADD_S(slow, FPU_MUL_S(FPU_SUB_S(fast, slow), hurt));
    float rate = slow;
    if (!setCC(ctx, FPU_C_LE_S(wanted, slow)))
    {
        rate = wanted;
        if (setCC(ctx, FPU_C_LE_S(fast, wanted)))
            rate = fast;
    }
    auto tell = [&](uint32_t handle) {
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(msg, handle);
            g.st32(msg + 4, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        }
    };
    if (setCC(ctx, FPU_C_LT_S(zero, rate)))
    {
        const float timer = FPU_SUB_S(g.ldf(obj + 0x1AFC), dt);
        g.stf(obj + 0x1AFC, timer);
        if (setCC(ctx, FPU_C_LE_S(timer, zero)))
        {
            const float period = FPU_DIV_S(asFloat(0x42700000u), rate); // 60
            g.stf(obj + 0x1AFC, period);
            g.stf(obj + 0x1B04, one);
            g.stf(obj + 0x1B00, FPU_MUL_S(FPU_SUB_S(one, g.ldf(0x3383C4u)), period));
            tell(g.ld32(0x6B4710u));
        }
        else if (setCC(ctx, FPU_C_LT_S(timer, g.ldf(obj + 0x1B00))))
        {
            const uint32_t handle = g.ld32(0x6B4718u);
            setReg(ctx, 5, handle);
            tell(handle);
            g.st32(obj + 0x1B00, 0);
            g.stf(obj + 0x1B08, one);
        }
    }
    const float fade = FPU_MUL_S(FPU_MUL_S(dt, g.ldf(obj + 0x1B20)), rate);
    float pulse = zero;
    for (uint32_t beat : {0x1B04u, 0x1B08u})
    {
        if (!setCC(ctx, FPU_C_LT_S(zero, g.ldf(obj + beat))))
            continue;
        const float left = FPU_SUB_S(g.ldf(obj + beat), fade);
        g.stf(obj + beat, left);
        if (setCC(ctx, FPU_C_LT_S(left, zero)))
            g.stf(obj + beat, zero);
        const float turn = FPU_MUL_S(FPU_SUB_S(g.ldf(obj + beat), half), asFloat(0x40490FDAu)); // pi
        ctx->f[12] = FPU_ADD_S(turn, turn);
        call(rdram, ctx, runtime, 0x26C3A0u);
        const float wave = FPU_ADD_S(ctx->f[0], one);
        if (setCC(ctx, FPU_C_LT_S(pulse, wave)))
            pulse = wave;
    }
    if (setCC(ctx, FPU_C_LT_S(health, half)))
    {
        const float low = g.ldf(obj + 0x1B1C);
        if (low == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        float scale = FPU_DIV_S(FPU_SUB_S(low, health), low);
        if (setCC(ctx, FPU_C_LT_S(one, scale)))
            scale = one;
        if (setCC(ctx, FPU_C_LT_S(scale, zero)))
            scale = zero;
        pulse = FPU_MUL_S(pulse, scale);
    }
    else
    {
        pulse = zero;
    }
    const float level = FPU_MUL_S(FPU_MUL_S(FPU_MUL_S(pulse, g.ldf(obj + 0x1B24)), rate), half);
    ctx->f[1] = asFloat(static_cast<uint32_t>(cvtWS(level)));
    const int32_t value = cvtWS(level);
    call(rdram, ctx, runtime, 0x1E48E8u, {value < 0x100 ? static_cast<uint32_t>(value) : 0xFFu});
    retVoid(ctx);
}
} // namespace fn_00136148

// ===== 0x1364A0 UpdateLight_1364A0 (was 001364a0_UpdateLight_1364A0.cpp) =====
// 0x1364A0 UpdateLight_1364A0(obj): turns the light +0x1B98 on or off to match +0x1B8C / +0x1B90: when off and
// +0x1B90 asks for it, func_1E4908 (0x1E4908)(1), +0x1B98 = func_18C978 (0x18C978)(+0x1B94) when that is set, the
// light
// is added (func_17BA40 (0x17BA40)(*0x33870C, light, scene->+0xC)) and the messages *0x6B4768 / *0x6B4778 get it
// (func_1FF460 (0x1FF460)), and +0x1B8C = +0x1B90 = 1; when on and +0x1B90 is 0, func_1E4908(0), the messages
// *0x6B4780 /
// *0x6B4770 get the light, it is removed (func_17BA68 (0x17BA68)) and freed (func_2557E0 (0x2557E0)), +0x1B94 is let
// go
// (func_1903E8 (0x1903E8)(*0x338B2C, it)) and all three are cleared; while on, a light with a frame +4 is placed
// (func_24B670 (0x24B670)(frame + 0x10, +0x19CC, +0x40 + 0x10), with +0x19D4 = func_101A20 (0x101A20)(obj, 5) when it
// is
// -1 and +0x19CC = func_101A60 (0x101A60)(obj, +0x19D4) when 0, then func_2264B8 (0x2264B8)(frame)), and *0x6B4788
// gets
// it
#include "ps2x_decomp.h"
namespace fn_001364a0 {
PS2X_DECOMP(0x1364A0, UpdateLight_1364A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t msg = frame.at(0);
    auto send = [&](uint32_t to, uint32_t a1, uint32_t a2) -> uint32_t
    {
        // the caller skips the message 0x701A70 and empty ones; v0 is what the check left in it
        if (to == g.ld32(0x701A70u))
            return 0x6B0000u;
        if (g.ld32(to) == 0)
            return 0;
        g.st32(msg, to);
        g.st32(msg + 4, g.ld32(obj + 0x1B98));
        return call(rdram, ctx, runtime, 0x1FF460u, {msg, a1, a2});
    };
    if (g.ld32(obj + 0x1B8C) == 0)
    {
        if (g.ld32(obj + 0x1B90) == 0)
        {
            ret(ctx, 0);
            return;
        }
        call(rdram, ctx, runtime, 0x1E4908u, {1});
        if (g.ld32(obj + 0x1B94) != 0)
            g.st32(obj + 0x1B98, call(rdram, ctx, runtime, 0x18C978u, {g.ld32(obj + 0x1B94)}));
        if (g.ld32(obj + 0x1B98) != 0)
        {
            const uint32_t scene = g.ld32(0x33870Cu);
            call(rdram, ctx, runtime, 0x17BA40u, {scene, g.ld32(obj + 0x1B98), g.ld32(scene + 0xC)});
            const uint32_t to = g.ld32(0x6B4768u);
            send(to, to, g.ld32(obj + 0x1B98));
            send(g.ld32(0x6B4778u), g.ld32(obj + 0x1B98), g.ld32(obj + 0x1B98));
        }
        g.st32(obj + 0x1B8C, 1);
        g.st32(obj + 0x1B90, 1);
    }
    else if (g.ld32(obj + 0x1B90) == 0)
    {
        call(rdram, ctx, runtime, 0x1E4908u, {0});
        if (g.ld32(obj + 0x1B98) != 0)
        {
            send(g.ld32(0x6B4780u), g.ld32(obj + 0x1B98), arg(ctx, 2));
            send(g.ld32(0x6B4770u), g.ld32(obj + 0x1B98), arg(ctx, 2));
            call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0x1B98)});
            call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0x1B98)});
            g.st32(obj + 0x1B98, 0);
        }
        if (g.ld32(obj + 0x1B94) != 0)
        {
            call(rdram, ctx, runtime, 0x1903E8u, {g.ld32(0x338B2Cu), g.ld32(obj + 0x1B94)});
            g.st32(obj + 0x1B94, 0);
        }
        g.st32(obj + 0x1B90, 0);
        g.st32(obj + 0x1B8C, 0);
    }
    if (g.ld32(obj + 0x1B8C) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t light = g.ld32(obj + 0x1B98);
    if (light != 0 && g.ld32(light + 4) != 0)
    {
        const uint32_t lframe = g.ld32(light + 4);
        if (g.ld32(obj + 0x19D4) == 0xFFFFFFFFu)
            g.st32(obj + 0x19D4, call(rdram, ctx, runtime, 0x101A20u, {obj, 5}));
        if (g.ld32(obj + 0x19CC) == 0)
            g.st32(obj + 0x19CC, call(rdram, ctx, runtime, 0x101A60u, {obj, g.ld32(obj + 0x19D4)}));
        call(rdram, ctx, runtime, 0x24B670u, {lframe + 0x10, g.ld32(obj + 0x19CC), g.ld32(obj + 0x40) + 0x10});
        call(rdram, ctx, runtime, 0x2264B8u, {lframe});
    }
    const uint32_t to = g.ld32(0x6B4788u);
    ret(ctx, send(to, to, arg(ctx, 2)));
}
} // namespace fn_001364a0

// ===== 0x1366F0 CameraCue_1366F0 (was 001366f0_CameraCue_1366F0.cpp) =====
// 0x1366F0 CameraCue_1366F0(obj): 0 when *0x3384D8 is 1 or when the place func_1A0860 (0x1A0860)(obj +
// 0x320) is in none of the lists 0x68DF58, 0x68DF70, 0x68DF88, 0x68DFA0 (func_1971A0 (0x1971A0)); otherwise, by the
// first of the flags +0x1BBC, +0x1BC0, +0x1BC4 that is set, the camera *0x338B2C gives a cue c from func_18FC10
// (0x18FC10), func_18FD30 (0x18FD30) or func_18FE68 (0x18FE68), the sound *0x6B46D0 / *0x6B46D8 / *0x6B46E0 goes to
// func_1FF460 (0x1FF460)(&{sound, &c}) unless it is the "none" sound *0x701A70 or its +0 is 0, and c is returned (0
// with no flag set)
#include "ps2x_decomp.h"
namespace fn_001366f0 {
PS2X_DECOMP(0x1366F0, CameraCue_1366F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t msg = frame.at(0), cue = frame.at(0x10);
    if (g.ld32(0x3384D8u) == 1)
    {
        ret(ctx, 0);
        return;
    }
    bool found = false;
    for (const uint32_t list : {0x68DF58u, 0x68DF70u, 0x68DF88u, 0x68DFA0u})
    {
        const uint32_t place = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
        if (call(rdram, ctx, runtime, 0x1971A0u, {place, list}) != 0)
        {
            found = true;
            break;
        }
    }
    if (!found)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(cue, 0);
    uint32_t pick = 0, sound = 0;
    if (g.ld32(obj + 0x1BBC) != 0)
    {
        pick = 0x18FC10u;
        sound = 0x6B46D0u;
    }
    else if (g.ld32(obj + 0x1BC0) != 0)
    {
        pick = 0x18FD30u;
        sound = 0x6B46D8u;
    }
    else if (g.ld32(obj + 0x1BC4) != 0)
    {
        pick = 0x18FE68u;
        sound = 0x6B46E0u;
    }
    if (pick != 0)
    {
        g.st32(cue, call(rdram, ctx, runtime, pick, {g.ld32(0x338B2Cu)}));
        const uint32_t handle = g.ld32(sound);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(msg, handle);
            g.st32(msg + 4, cue);
            setReg(ctx, 5, handle); // a1 and a2 still hold the sound and &c
            setReg(ctx, 6, cue);
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        }
    }
    ret(ctx, g.ld32(cue));
}
} // namespace fn_001366f0

// ===== 0x1368A8 UpdateHoldState_1368A8 (was 001368a8_UpdateHoldState_1368A8.cpp) =====
// 0x1368A8 UpdateHoldState_1368A8(obj, f12 dt): the state +0x1BB0: 0 = waits for func_1366F0 (0x1366F0)(obj),
// then state 1 with a 0.35 s timer (+0x1BB4); 1 = restarts the timer while func_1366F0 says yes, else counts it down;
// at 0 the world *0x338B2C (with +0xE4 and a +0x6C that is not func_191330 (0x191330)) starts func_19FF28
// (0x19FF28)(+0x320, +0x1BC8, 1) and goes to state 2, otherwise func_191380 (0x191380) and state 0; 2 = with +0x1BB8,
// func_191390 (0x191390), func_19FF28(.., 0) and state 0. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001368a8 {
PS2X_DECOMP(0x1368A8, UpdateHoldState_1368A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const uint32_t state = g.ld32(obj + 0x1BB0);
    if (state == 1)
    {
        uint32_t v0 = call(rdram, ctx, runtime, 0x1366F0u, {obj});
        if (v0 != 0)
        {
            ctx->f[0] = asFloat(0x3EB33333u); // 0.35
            g.stf(obj + 0x1BB4, ctx->f[0]);
            ret(ctx, v0);
            return;
        }
        ctx->f[0] = g.ldf(obj + 0x1BB4);
        ctx->f[1] = 0.0f;
        ctx->f[0] = FPU_SUB_S(ctx->f[0], dt);
        g.stf(obj + 0x1BB4, ctx->f[0]);
        if (!setCC(ctx, FPU_C_OLE_S(ctx->f[0], ctx->f[1])))
        {
            ret(ctx, v0);
            return;
        }
        g.stf(obj + 0x1BB4, ctx->f[1]);
        const uint32_t world = g.ld32(0x338B2Cu);
        if (g.ld32(world + 0xE4) != 0)
        {
            const uint32_t current = g.ld32(world + 0x6C);
            if (current != call(rdram, ctx, runtime, 0x191330u, {world}))
            {
                call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1BC8, 1});
                g.st32(obj + 0x1BB8, 0);
                g.st32(obj + 0x1BB0, 2);
                ret(ctx, 2);
                return;
            }
        }
        v0 = call(rdram, ctx, runtime, 0x191380u, {world});
        g.st32(obj + 0x1BB0, 0);
        ret(ctx, v0);
        return;
    }
    if (static_cast<int32_t>(state) >= 2)
    {
        if (state != 2)
        {
            ret(ctx, 2);
            return;
        }
        if (g.ld32(obj + 0x1BB8) == 0)
        {
            ret(ctx, 0x340000u);
            return;
        }
        call(rdram, ctx, runtime, 0x191390u, {g.ld32(0x338B2Cu)});
        const uint32_t v0 = call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1BC8, 0});
        g.st32(obj + 0x1BB0, 0);
        g.st32(obj + 0x1BB8, 0);
        ret(ctx, v0);
        return;
    }
    if (state != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x1366F0u, {obj});
    if (v0 != 0)
    {
        ctx->f[0] = asFloat(0x3EB33333u); // 0.35
        g.st32(obj + 0x1BB0, 1);
        g.stf(obj + 0x1BB4, ctx->f[0]);
    }
    ret(ctx, v0);
}
} // namespace fn_001368a8

// ===== 0x136A08 StaticInit_136A08 (was 00136a08_StaticInit_136A08.cpp) =====
// 0x136A08 StaticInit_136A08(init, priority): the file's static constructor and destructor (priority 0xFFFF
// only). Constructing clears the 21 references at 0x6B46A0 .. 0x6B4740 (ClearRef_1FEF98 (0x1FEF98)), interns the name
// at
// 0x68E418 into 0x6B4748 (InternString_1FC9A8 (0x1FC9A8)) and registers the named set at 0x6B4750
// (NewNodeAndInsert_1FE1A8
// (0x1FE1A8)(set, name, 0x136CC8, 0x1BF0)). Destroying frees the set (DestroyNamedSet_1FD730 (0x1FD730)(set, 2)),
// then
// the references from the last back (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00136a08 {
PS2X_DECOMP(0x136A08, StaticInit_136A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0), priority = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    if (priority != 0xFFFF)
    {
        ret(ctx, 0xFFFF);
        return;
    }
    const uint32_t refs = 0x6B46A0u, name = 0x68E418u, set = 0x6B4750u;
    if (init != 0)
    {
        for (uint32_t ref = refs; ref <= refs + 0xA0; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
        g.st32(0x6B4748u, call(rdram, ctx, runtime, 0x1FC9A8u, {name}));
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FE1A8u, {set, name, 0x136CC8u, 0x1BF0})), retVoid(ctx));
        return;
    }
    call(rdram, ctx, runtime, 0x1FD730u, {set, 2});
    uint32_t v0 = 0;
    for (uint32_t ref = refs + 0xA0; ref >= refs; ref -= 8)
        v0 = call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    ret(ctx, v0);
}
} // namespace fn_00136a08

// ===== 0x136CC8 New12C3B0_136CC8 (was 00136cc8_New12C3B0_136CC8.cpp) =====
// 0x136CC8 New12C3B0_136CC8(owner): allocates 0x1BF0 bytes (func_2023C0 (0x2023C0)(0x1BF0, 2)),
// constructs it with func_12C3B0 (0x12C3B0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00136cc8 {
PS2X_DECOMP(0x136CC8, New12C3B0_136CC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x1BF0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x12C3B0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00136cc8

// ===== 0x136D18 IsHeld_136D18 (was 00136d18_IsHeld_136D18.cpp) =====
// 0x136D18 IsHeld_136D18(player): a method (vtable 0x68E054; funcs2 starts it 2 words early, a dead tail): 1 when
// Check1A0A00IfBit6_126D98 says so or +0x1B5C is set, else 0.
#include "ps2x_decomp.h"
namespace fn_00136d18 {
PS2X_DECOMP(0x136D18, IsHeld_136D18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    uint32_t held = 0;
    if (call(rdram, ctx, runtime, 0x126D98u, {self}) != 0 || g.ld32(self + 0x1B5C) != 0)
        held = 1;
    ret(ctx, held);
}
} // namespace fn_00136d18
