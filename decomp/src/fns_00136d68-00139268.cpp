// Hand-written game functions 0x136D68 to 0x139268 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x136D68 GetField14C0_136D68
//   0x136D78 GetKind2_136D78
//   0x136D80 Return3_136D80
//   0x136D88 GetVec18B0
//   0x136DA8 GetVec18C0
//   0x136DC8 GetFloat187C_136DC8
//   0x136DD0 ReturnFloat0_136DD0
//   0x136DE0 GetField1A70_136DE0
//   0x136DE8 GetFloat1B28_136DE8
//   0x136DF0 GetFloat1B7C_136DF0
//   0x136E08 Attach_136E08
//   0x136E28 Call126D00_136E28
//   0x136E48 Update_136E48
//   0x136EB0 CallGetFloat6BF9A0ThenSetFloat6BF9A0_136EB0
//   0x136EE8 FacingWithin192C
//   0x136F80 GetVecs18F0And1900
//   0x136FB8 GetVec1890
//   0x136FD8 Begin_136FD8
//   0x137058 Stop_137058
//   0x137118 Reset_137118
//   0x137180 Call126100_137180
//   0x1371A0 CallThenClear1964_1371A0
//   0x1371C8 Table338380Or126838
//   0x137210 Call126010_137210
//   0x137230 StopSound_137230
//   0x1372A0 CallThenSetFlag338B48_1372A0
//   0x1372C8 CallGetPart40Vec40ThenGetPart40Vec30_1372C8
//   0x137318 UpdateLevel_137318
//   0x1373A0 StepTowards_1373A0
//   0x137508 Progress150C
//   0x137550 StopAfter_137550
//   0x1375A0 Call123CD8_1375A0
//   0x1375C0 Call1265C8_1375C0
//   0x1375E0 Step_1375E0
//   0x137650 ZeroIfInsideRadius
//   0x137690 FindAndReport_137690
//   0x1376D8 IndexOfEntry10
//   0x137710 CountDown_137710
//   0x137788 MarkThenCall_137788
//   0x1377B8 IsFree1377B8
//   0x137818 CheckLook_137818
//   0x137918 CopyFrom153C
//   0x137940 IsState8
//   0x137950 DecreaseFloat1ABC
//   0x1379A0 AddFloat1ABCUpTo1AC0
//   0x1379C8 AddFloat1ABCPercent
//   0x137A18 SetFloat1AB4_137A18
//   0x137A20 Scaled126FB8
//   0x137A60 Check113F90If1874
//   0x137A98 IsState1To3Or9
//   0x137AC8 SetHeld_137AC8
//   0x137B30 NameIs3383C8Not3383CC
//   0x137BD0 NameIs3383D0Or3383D4
//   0x137C40 StopSound_137C40
//   0x137CC8 ResetUnlessBusy_137CC8
//   0x137D10 StaticConstructors_137D10
//   0x137D30 StaticDestructors_137D30
//   0x137D50 FindTargets_137D50
//   0x137F08 StrikeTarget_137F08
//   0x1387D0 PickAimMotion_1387D0
//   0x138B78 FindTargets_138B78
//   0x138D10 DetachIfAttached_138D10
//   0x138D58 DropTarget_138D58
//   0x138DB0 GetMatrix_138DB0
//   0x138E88 SetIdentity_138E88
//   0x138EE0 UpdateLinks_138EE0
//   0x138F70 LoadRecord37
//   0x138FD8 SetIdentityMatrix_138FD8
//   0x139030 Spawn_139030
//   0x1390E8 GetTable68E908ByField0
//   0x139108 GetTable68E9B8
//   0x139120 GetTable68EA90
//   0x139138 Lookup_139138
//   0x1391C0 LookupIndex_1391C0
//   0x139268 StaticInit_139268

// ===== 0x136D68 GetField14C0_136D68 (was 00136d68_GetField14C0_136D68.cpp) =====
// 0x136D68 GetField14C0_136D68(obj): the word at +0x14C0 of the object.
#include "ps2x_decomp.h"
namespace fn_00136d68 {
PS2X_DECOMP(0x136D68, GetField14C0_136D68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x14C0));
}
} // namespace fn_00136d68

// ===== 0x136D78 GetKind2_136D78 (was 00136d78_GetKind2_136D78.cpp) =====
// 0x136D78 GetKind2_136D78(): a method that answers 2 (funcs2 starts it 2 words early, a dead tail).
#include "ps2x_decomp.h"
namespace fn_00136d78 {
PS2X_DECOMP(0x136D78, GetKind2_136D78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 2);
}
} // namespace fn_00136d78

// ===== 0x136D80 Return3_136D80 (was 00136d80_Return3_136D80.cpp) =====
// 0x136D80 Return3_136D80(): returns 3 (a stub).
#include "ps2x_decomp.h"
namespace fn_00136d80 {
PS2X_DECOMP(0x136D80, Return3_136D80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 3);
}
} // namespace fn_00136d80

// ===== 0x136D88 GetVec18B0 (was 00136d88_GetVec18B0.cpp) =====
// 0x136D88 GetVec18B0(obj, p): copies the 12 bytes (3 floats) at obj+0x18B0 to p (any alignment).
#include "ps2x_decomp.h"
namespace fn_00136d88 {
PS2X_DECOMP(0x136D88, GetVec18B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(obj + 0x18B0);
    const uint32_t t2 = g.ld32(obj + 0x18B8);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_00136d88

// ===== 0x136DA8 GetVec18C0 (was 00136da8_GetVec18C0.cpp) =====
// 0x136DA8 GetVec18C0(obj, p): copies the 12 bytes (3 floats) at obj+0x18C0 to p (any alignment).
#include "ps2x_decomp.h"
namespace fn_00136da8 {
PS2X_DECOMP(0x136DA8, GetVec18C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(obj + 0x18C0);
    const uint32_t t2 = g.ld32(obj + 0x18C8);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_00136da8

// ===== 0x136DC8 GetFloat187C_136DC8 (was 00136dc8_GetFloat187C_136DC8.cpp) =====
// 0x136DC8 GetFloat187C_136DC8(obj): the float at +0x187C of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_00136dc8 {
PS2X_DECOMP(0x136DC8, GetFloat187C_136DC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x187C);
    retVoid(ctx);
}
} // namespace fn_00136dc8

// ===== 0x136DD0 ReturnFloat0_136DD0 (was 00136dd0_ReturnFloat0_136DD0.cpp) =====
// 0x136DD0 ReturnFloat0_136DD0(): returns 0.0 in f0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00136dd0 {
PS2X_DECOMP(0x136DD0, ReturnFloat0_136DD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_00136dd0

// ===== 0x136DE0 GetField1A70_136DE0 (was 00136de0_GetField1A70_136DE0.cpp) =====
// 0x136DE0 GetField1A70_136DE0(obj): the word at +0x1A70 of the object.
#include "ps2x_decomp.h"
namespace fn_00136de0 {
PS2X_DECOMP(0x136DE0, GetField1A70_136DE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x1A70));
}
} // namespace fn_00136de0

// ===== 0x136DE8 GetFloat1B28_136DE8 (was 00136de8_GetFloat1B28_136DE8.cpp) =====
// 0x136DE8 GetFloat1B28_136DE8(obj): the float at +0x1B28 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_00136de8 {
PS2X_DECOMP(0x136DE8, GetFloat1B28_136DE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x1B28);
    retVoid(ctx);
}
} // namespace fn_00136de8

// ===== 0x136DF0 GetFloat1B7C_136DF0 (was 00136df0_GetFloat1B7C_136DF0.cpp) =====
// 0x136DF0 GetFloat1B7C_136DF0(obj): the float at +0x1B7C of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_00136df0 {
PS2X_DECOMP(0x136DF0, GetFloat1B7C_136DF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x1B7C);
    retVoid(ctx);
}
} // namespace fn_00136df0

// ===== 0x136E08 Attach_136E08 (was 00136e08_Attach_136E08.cpp) =====
// 0x136E08 Attach_136E08(obj): a method (vtable 0x68E1B4; funcs2 starts it 4 words early, dead tails) that only
// calls Attach_126C58 with the same arguments.
#include "ps2x_decomp.h"
namespace fn_00136e08 {
PS2X_DECOMP(0x136E08, Attach_136E08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x126C58u, {arg(ctx, 0)});
    retVoid(ctx);
}
} // namespace fn_00136e08

// ===== 0x136E28 Call126D00_136E28 (was 00136e28_Call126D00_136E28.cpp) =====
// 0x136E28 Call126D00_136E28(a0, a1, a2, a3): func_126D00 (0x126D00) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00136e28 {
PS2X_DECOMP(0x136E28, Call126D00_136E28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x126D00u);
    retVoid(ctx);
}
} // namespace fn_00136e28

// ===== 0x136E48 Update_136E48 (was 00136e48_Update_136E48.cpp) =====
// 0x136E48 Update_136E48(obj): func_126F90 (0x126F90)(obj), func_13C3D0 (0x13C3D0)(obj, obj + 0x1880), then
// the 12 bytes at +0x1880 go to +0x1890 and on to +0x18A0, and +0x18D0 = 1
#include "ps2x_decomp.h"
namespace fn_00136e48 {
PS2X_DECOMP(0x136E48, Update_136E48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x126F90u, {obj});
    call(rdram, ctx, runtime, 0x13C3D0u, {obj, obj + 0x1880});
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(obj + 0x1890 + k, g.ld8(obj + 0x1880 + k));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(obj + 0x18A0 + k, g.ld8(obj + 0x1890 + k));
    setReg(ctx, 3, g.ld32(obj + 0x18A8));
    g.st32(obj + 0x18D0, 1);
    ret(ctx, 1);
}
} // namespace fn_00136e48

// ===== 0x136EB0 CallGetFloat6BF9A0ThenSetFloat6BF9A0_136EB0 (was 00136eb0_CallGetFloat6BF9A0ThenSetFloat6BF9A0_136EB0.cpp) =====
// 0x136EB0 CallGetFloat6BF9A0ThenSetFloat6BF9A0_136EB0(f12): GetFloat6BF9A0 (0x17E428)(7), then f12 = (call 1's float
// result + f12), then SetFloat6BF9A0 (0x17E440)(7); returns what the last call returns

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00136eb0 {
PS2X_DECOMP(0x136EB0, CallGetFloat6BF9A0ThenSetFloat6BF9A0_136EB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const float t1 = farg(ctx, 0);
    call(rdram, ctx, runtime, 0x17E428u, {7});
    const float fres1 = ctx->f[0];
    const float t2 = FPU_ADD_S(fres1, t1);
    ctx->f[12] = t2;
    call(rdram, ctx, runtime, 0x17E440u, {7});
    retVoid(ctx);
}
} // namespace fn_00136eb0

// ===== 0x136EE8 FacingWithin192C (was 00136ee8_FacingWithin192C.cpp) =====
// 0x136EE8 FacingWithin192C(obj, a, b, f12): 1 when f12 == 0.0 (f0 = 0.0); else normalizes a and b
// (0x24EAF0(a, a), 0x24EAF0(b, b); a1 for the first as it came) and returns 1 when their 2D dot product (in f0)
// is below obj->+0x192C (float), else 0

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00136ee8 {
PS2X_DECOMP(0x136EE8, FacingWithin192C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    if (setCC(ctx, FPU_C_EQ_S(farg(ctx, 0), 0.0f)))
    {
        ctx->f[0] = 0.0f;
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x24EAF0u, {a});
    call(rdram, ctx, runtime, 0x24EAF0u, {b, b});
    const float y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
    const float x = FPU_MUL_S(g.ldf(a), g.ldf(b));
    const float d = FPU_ADD_S(x, y);
    ctx->f[0] = d;
    ret(ctx, setCC(ctx, FPU_C_LT_S(d, g.ldf(obj + 0x192C))) ? 1u : 0u);
}
} // namespace fn_00136ee8

// ===== 0x136F80 GetVecs18F0And1900 (was 00136f80_GetVecs18F0And1900.cpp) =====
// 0x136F80 GetVecs18F0And1900(obj, p, q): copies the 12 bytes at obj+0x18F0 to p and the 12 at obj+0x1900 to q (any
// alignment).
#include "ps2x_decomp.h"
namespace fn_00136f80 {
PS2X_DECOMP(0x136F80, GetVecs18F0And1900, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const uint64_t t1 = g.ldu64(obj + 0x18F0);
    const uint32_t t2 = g.ld32(obj + 0x18F8);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    const uint64_t t3 = g.ldu64(obj + 0x1900);
    const uint32_t t4 = g.ld32(obj + 0x1908);
    g.stu64(q, t3);
    g.st32(q + 8, t4);
    setReg64(ctx, 2, t3);
    retVoid(ctx);
}
} // namespace fn_00136f80

// ===== 0x136FB8 GetVec1890 (was 00136fb8_GetVec1890.cpp) =====
// 0x136FB8 GetVec1890(obj, p): copies the 12 bytes (3 floats) at obj+0x1890 to p (any alignment).
#include "ps2x_decomp.h"
namespace fn_00136fb8 {
PS2X_DECOMP(0x136FB8, GetVec1890, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(obj + 0x1890);
    const uint32_t t2 = g.ld32(obj + 0x1898);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_00136fb8

// ===== 0x136FD8 Begin_136FD8 (was 00136fd8_Begin_136FD8.cpp) =====
// 0x136FD8 Begin_136FD8(obj): func_126B48 (0x126B48)(obj), func_125D90 (0x125D90)(obj, two 16-byte
// buffers on the stack), func_13C3D0 (0x13C3D0)(obj, obj + 0x1880), copies the 12 bytes at +0x1880 to +0x1890 and
// then to +0x18A0, +0x186C and +0x18D0 = 1; returns 1
#include "ps2x_decomp.h"
namespace fn_00136fd8 {
PS2X_DECOMP(0x136FD8, Begin_136FD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x126B48u, {obj});
    call(rdram, ctx, runtime, 0x125D90u, {obj, frame.at(0), frame.at(0x10)});
    call(rdram, ctx, runtime, 0x13C3D0u, {obj, obj + 0x1880});
    g.stu64(obj + 0x1890, g.ldu64(obj + 0x1880));
    g.st32(obj + 0x1898, g.ld32(obj + 0x1888));
    g.stu64(obj + 0x18A0, g.ldu64(obj + 0x1890));
    g.st32(obj + 0x18A8, g.ld32(obj + 0x1898));
    g.st32(obj + 0x186C, 1);
    g.st32(obj + 0x18D0, 1);
    ret(ctx, 1);
}
} // namespace fn_00136fd8

// ===== 0x137058 Stop_137058 (was 00137058_Stop_137058.cpp) =====
// 0x137058 Stop_137058(obj): func_126A70 (0x126A70)(obj), r = method 0x78 of obj's vtable at +0x34, the
// sound {*0x6B44C8, r} on the stack stopped with func_1FF460 (0x1FF460) unless the handle is the "none" handle
// *0x701A70 or its word +0 is 0, func_130028 (0x130028)(obj), func_13C308 (0x13C308)(obj, buffer A), method 0x208
// with (buffer B), then func_1885F8 (0x1885F8)(*0x338AC0, A, B)
#include "ps2x_decomp.h"
namespace fn_00137058 {
PS2X_DECOMP(0x137058, Stop_137058, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x126A70u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x78));
    const uint32_t method = g.ld32(vtable + 0x7C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t r = reg(ctx, 2);
    const uint32_t handle = g.ld32(0x6B44C8u);
    g.st32(frame.at(4), r);
    g.st32(frame.at(0), handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    call(rdram, ctx, runtime, 0x130028u, {obj});
    call(rdram, ctx, runtime, 0x13C308u, {obj, frame.at(0x10)});
    const uint32_t vtable2 = g.ld32(obj + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x208));
    const uint32_t method2 = g.ld32(vtable2 + 0x20C);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2, frame.at(0x20)});
    call(rdram, ctx, runtime, 0x1885F8u, {g.ld32(0x338AC0u), frame.at(0x10), frame.at(0x20)});
    retVoid(ctx);
}
} // namespace fn_00137058

// ===== 0x137118 Reset_137118 (was 00137118_Reset_137118.cpp) =====
// 0x137118 Reset_137118(obj, x): when obj->+0x1BB0 is 2: func_191390 (0x191390)(the object at 0x338B2C),
// func_19FF28 (0x19FF28)(obj + 0x320, obj + 0x1BC8, 0), +0x1BB8 = +0x1BB0 = 0; then returns func_1242C0
// (0x1242C0)(obj,
// x)
#include "ps2x_decomp.h"
namespace fn_00137118 {
PS2X_DECOMP(0x137118, Reset_137118, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    setReg(ctx, 2, 2);
    if (g.ld32(obj + 0x1BB0) == 2)
    {
        call(rdram, ctx, runtime, 0x191390u, {g.ld32(0x338B2Cu)});
        call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1BC8, 0});
        g.st32(obj + 0x1BB8, 0);
        g.st32(obj + 0x1BB0, 0);
    }
    call(rdram, ctx, runtime, 0x1242C0u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_00137118

// ===== 0x137180 Call126100_137180 (was 00137180_Call126100_137180.cpp) =====
// 0x137180 Call126100_137180(): 0x126100(a0 as it came); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00137180 {
PS2X_DECOMP(0x137180, Call126100_137180, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x126100u);
    retVoid(ctx);
}
} // namespace fn_00137180

// ===== 0x1371A0 CallThenClear1964_1371A0 (was 001371a0_CallThenClear1964_1371A0.cpp) =====
// 0x1371A0 CallThenClear1964_1371A0(obj): func_124738 (0x124738)(obj), then obj->+0x1964 = 0; returns what
// the call returned
#include "ps2x_decomp.h"
namespace fn_001371a0 {
PS2X_DECOMP(0x1371A0, CallThenClear1964_1371A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x124738u);
    g.st32(obj + 0x1964, 0);
    retVoid(ctx);
}
} // namespace fn_001371a0

// ===== 0x1371C8 Table338380Or126838 (was 001371c8_Table338380Or126838.cpp) =====
// 0x1371C8 Table338380Or126838(a, p, i): with bit 8 of p->+4 set: the word i of the table at 0x338380;
// else returns 0x126838(the arguments as they came)
#include "ps2x_decomp.h"
namespace fn_001371c8 {
PS2X_DECOMP(0x1371C8, Table338380Or126838, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1), i = arg(ctx, 2);
    if ((g.ld32(p + 4) & 8) == 0)
    {
        call(rdram, ctx, runtime, 0x126838u);
        retVoid(ctx);
        return;
    }
    ret(ctx, g.ld32(0x338380u + (i << 2)));
}
} // namespace fn_001371c8

// ===== 0x137210 Call126010_137210 (was 00137210_Call126010_137210.cpp) =====
// 0x137210 Call126010_137210(a0, a1, a2, a3): func_126010 (0x126010) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00137210 {
PS2X_DECOMP(0x137210, Call126010_137210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x126010u);
    retVoid(ctx);
}
} // namespace fn_00137210

// ===== 0x137230 StopSound_137230 (was 00137230_StopSound_137230.cpp) =====
// 0x137230 StopSound_137230(obj): func_123028 (0x123028)(obj), r = method 0x78 of obj's vtable at +0x34,
// then the sound {*0x6B44C8, r} on the stack is stopped with func_1FF460 (0x1FF460) unless the handle is the "none"
// handle *0x701A70 or its word +0 is 0, then func_130028 (0x130028)(obj)
#include "ps2x_decomp.h"
namespace fn_00137230 {
PS2X_DECOMP(0x137230, StopSound_137230, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x123028u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x78));
    const uint32_t method = g.ld32(vtable + 0x7C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t r = reg(ctx, 2);
    const uint32_t handle = g.ld32(0x6B44C8u);
    g.st32(frame.at(4), r);
    g.st32(frame.at(0), handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    call(rdram, ctx, runtime, 0x130028u, {obj});
    retVoid(ctx);
}
} // namespace fn_00137230

// ===== 0x1372A0 CallThenSetFlag338B48_1372A0 (was 001372a0_CallThenSetFlag338B48_1372A0.cpp) =====
// 0x1372A0 CallThenSetFlag338B48_1372A0(...): func_124850 (0x124850), then the word at 0x338B48 = 1;
// returns 1
#include "ps2x_decomp.h"
namespace fn_001372a0 {
PS2X_DECOMP(0x1372A0, CallThenSetFlag338B48_1372A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x124850u);
    setReg(ctx, 3, 0x340000u);
    g.st32(0x338B48u, 1);
    ret(ctx, 1);
}
} // namespace fn_001372a0

// ===== 0x1372C8 CallGetPart40Vec40ThenGetPart40Vec30_1372C8 (was 001372c8_CallGetPart40Vec40ThenGetPart40Vec30_1372C8.cpp) =====
// 0x1372C8 CallGetPart40Vec40ThenGetPart40Vec30_1372C8(obj): GetPart40Vec40 (0x13C308)(a0 as it came, obj + 0x88),
// then GetPart40Vec30 (0x13C3D0)(obj, obj + 0x94), then obj->+0xBC (byte) = 0x83, then returns obj + 0x88
#include "ps2x_decomp.h"
namespace fn_001372c8 {
PS2X_DECOMP(0x1372C8, CallGetPart40Vec40ThenGetPart40Vec30_1372C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg(ctx, 5, obj + 0x88);
    call(rdram, ctx, runtime, 0x13C308u);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, obj + 0x94);
    call(rdram, ctx, runtime, 0x13C3D0u);
    g.st8(obj + 0xBC, 0x83u);
    ret(ctx, obj + 0x88);
}
} // namespace fn_001372c8

// ===== 0x137318 UpdateLevel_137318 (was 00137318_UpdateLevel_137318.cpp) =====
// 0x137318 UpdateLevel_137318(obj): when bit 19 of the word at obj + 0xB5C is set: with f = func_102530
// (0x102530)(): func_1A0340 (0x1A0340)(obj + 0x320) when f is below the float at +0x1A74, which becomes f, then
// func_1A0368 (0x1A0368)(obj + 0x320, obj->+0x1A70, obj) with f.
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.lt.s does (NaN never ordered, denormals not 0);
// the
// EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00137318 {
PS2X_DECOMP(0x137318, UpdateLevel_137318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t m = obj + 0x320;
    setReg(ctx, 2, (g.ld32(m + 0x83C) >> 19) & 1);
    if (((g.ld32(m + 0x83C) >> 19) & 1) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x102530u);
    const float f = ctx->f[0];
    const float old = g.ldf(obj + 0x1A74);
    ctx->f[0] = old;
    if (FPU_C_LT_S(f, old))
        call(rdram, ctx, runtime, 0x1A0340u, {m});
    g.stf(obj + 0x1A74, f);
    ctx->f[12] = f;
    call(rdram, ctx, runtime, 0x1A0368u, {m, g.ld32(obj + 0x1A70), obj});
    retVoid(ctx);
}
} // namespace fn_00137318

// ===== 0x1373A0 StepTowards_1373A0 (was 001373a0_StepTowards_1373A0.cpp) =====
// 0x1373A0 StepTowards_1373A0(obj, entry, f12 target, f13 time): when the value of entry->+0 exists in the table
// +0x310 (func_10F2D0 (0x10F2D0)), it is refreshed (func_10F248 (0x10F248)(.., func_13C330 (0x13C330)(obj))) and its
// level (func_10F330 (0x10F330)) moves towards target by time / entry +0xC without passing it (func_10F2A8
// (0x10F2A8));
// at the target, a level of 0 removes it (func_10F220 (0x10F220)). Otherwise, for a target above 0, it is added
// (func_10F1F0 (0x10F1F0)) at level 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001373a0 {
PS2X_DECOMP(0x1373A0, StepTowards_1373A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), entry = arg(ctx, 1);
    const float target = ctx->f[12], time = ctx->f[13];
    const uint32_t table = obj + 0x310;
    auto divide = [&](float a, float b) {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    if (call(rdram, ctx, runtime, 0x10F2D0u, {table, g.ld32(entry)}) == 0)
    {
        const float zero = 0.0f;
        if (!setCC(ctx, FPU_C_OLT_S(zero, target)))
        {
            retVoid(ctx);
            return;
        }
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
        call(rdram, ctx, runtime, 0x10F1F0u, {table, g.ld32(entry), where});
        ctx->f[12] = zero;
        call(rdram, ctx, runtime, 0x10F2A8u, {table, g.ld32(entry)});
        retVoid(ctx);
        return;
    }
    const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
    call(rdram, ctx, runtime, 0x10F248u, {table, g.ld32(entry), where});
    call(rdram, ctx, runtime, 0x10F330u, {table, g.ld32(entry)});
    ctx->f[12] = ctx->f[0];
    if (setCC(ctx, FPU_C_OLT_S(target, ctx->f[12])))
    {
        ctx->f[0] = divide(time, g.ldf(entry + 0xC));
        ctx->f[12] = FPU_SUB_S(ctx->f[12], ctx->f[0]);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], target)))
            ctx->f[12] = target;
    }
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], target)))
    {
        ctx->f[0] = divide(time, g.ldf(entry + 0xC));
        ctx->f[12] = FPU_ADD_S(ctx->f[12], ctx->f[0]);
        if (setCC(ctx, FPU_C_OLT_S(target, ctx->f[12])))
            ctx->f[12] = target;
    }
    else
    {
        ctx->f[0] = 0.0f;
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[12], ctx->f[0])))
            call(rdram, ctx, runtime, 0x10F220u, {table, g.ld32(entry)});
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x10F2A8u, {table, g.ld32(entry)});
    retVoid(ctx);
}
} // namespace fn_001373a0

// ===== 0x137508 Progress150C (was 00137508_Progress150C.cpp) =====
// 0x137508 Progress150C(obj): with obj+0x1528 set and the float +0x152C not the float at 0x68E42C: (+0x152C -
// +0x150C) / (0 - +0x150C) + 0 (f0), else 0.0. Returns 0x690000 (left in v0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00137508 {
PS2X_DECOMP(0x137508, Progress150C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[3] = 0.0f;
    if (g.ld32(obj + 0x1528) != 0)
    {
        ctx->f[2] = g.ldf(obj + 0x152C);
        ctx->f[0] = g.ldf(0x68E42Cu);
        if (!setCC(ctx, FPU_C_EQ_S(ctx->f[2], ctx->f[0])))
        {
            ctx->f[0] = g.ldf(obj + 0x150C);
            ctx->f[1] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
            ctx->f[0] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
            if (ctx->f[1] == 0.0f)
                ctx->fcr31 |= 0x100000; // divide-by-zero flag, as the EE sets it
            ctx->f[0] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
            ctx->f[3] = FPU_ADD_S(ctx->f[0], ctx->f[3]);
        }
    }
    ctx->f[0] = ctx->f[3];
    ret(ctx, 0x690000u);
}
} // namespace fn_00137508

// ===== 0x137550 StopAfter_137550 (was 00137550_StopAfter_137550.cpp) =====
// 0x137550 StopAfter_137550(...): func_126518 (0x126518)(...), then stops the sound handle at 0x6B4620
#include "ps2x_decomp.h"
namespace fn_00137550 {
PS2X_DECOMP(0x137550, StopAfter_137550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x126518u);
    const uint32_t handle = g.ld32(0x6B4620u);
    setReg(ctx, 2, 0x6B0000u);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
        {
            const Frame frame(ctx, 0x20);
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00137550

// ===== 0x1375A0 Call123CD8_1375A0 (was 001375a0_Call123CD8_1375A0.cpp) =====
// 0x1375A0 Call123CD8_1375A0(a0, a1, a2, a3): func_123CD8 (0x123CD8) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_001375a0 {
PS2X_DECOMP(0x1375A0, Call123CD8_1375A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x123CD8u);
    retVoid(ctx);
}
} // namespace fn_001375a0

// ===== 0x1375C0 Call1265C8_1375C0 (was 001375c0_Call1265C8_1375C0.cpp) =====
// 0x1375C0 Call1265C8_1375C0(a0, a1, a2, a3): func_1265C8 (0x1265C8) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_001375c0 {
PS2X_DECOMP(0x1375C0, Call1265C8_1375C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1265C8u);
    retVoid(ctx);
}
} // namespace fn_001375c0

// ===== 0x1375E0 Step_1375E0 (was 001375e0_Step_1375E0.cpp) =====
// 0x1375E0 Step_1375E0(obj, f12): with +0x1B70 set the float +0x1B7C += f12 (returns +0x1B70); else +0xF64 = 0
// when +0x1980 is set, func_1268F8 (0x1268F8)(obj), and func_1269C0 (0x1269C0)(obj) when the float +0xBDC is 0 or
// less.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the
// EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001375e0 {
PS2X_DECOMP(0x1375E0, Step_1375E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = g.ld32(obj + 0x1B70);
    if (on != 0)
    {
        ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x1B7C), ctx->f[12]);
        g.stf(obj + 0x1B7C, ctx->f[0]);
        ret(ctx, on);
        return;
    }
    if (g.ld32(obj + 0x1980) != 0)
        g.st32(obj + 0xF64, 0);
    uint32_t v0 = call(rdram, ctx, runtime, 0x1268F8u, {obj});
    ctx->f[1] = g.ldf(obj + 0xBDC);
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0])))
        v0 = call(rdram, ctx, runtime, 0x1269C0u, {obj});
    ret(ctx, v0);
}
} // namespace fn_001375e0

// ===== 0x137650 ZeroIfInsideRadius (was 00137650_ZeroIfInsideRadius.cpp) =====
// 0x137650 ZeroIfInsideRadius(_, px, py): *px = *py = 0 when (*px)^2 + (*py)^2 < r^2, r = the float at 0x33836C (f0 =
// r^2).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00137650 {
PS2X_DECOMP(0x137650, ZeroIfInsideRadius, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t px = arg(ctx, 1), py = arg(ctx, 2);
    ctx->f[2] = g.ldf(px);
    ctx->f[1] = g.ldf(py);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[2]);
    ctx->f[0] = g.ldf(0x33836Cu);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[1]);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[2], ctx->f[0])))
    {
        g.st32(px, 0);
        g.st32(py, 0);
    }
    ret(ctx, 0x340000u);
}
} // namespace fn_00137650

// ===== 0x137690 FindAndReport_137690 (was 00137690_FindAndReport_137690.cpp) =====
// 0x137690 FindAndReport_137690(unused, key): FindByKey16_2018F0 (0x2018F0)(key, &found, 0, &extra); when
// that finds it, the function at 0x7310B0 is called with (the text at 0x68DF10, found); returns what the last call
// returns
#include "ps2x_decomp.h"
namespace fn_00137690 {
PS2X_DECOMP(0x137690, FindAndReport_137690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 6, 0);
    setReg(ctx, 5, frame.at(0));
    setReg(ctx, 7, frame.at(4));
    const uint32_t hit = call(rdram, ctx, runtime, 0x2018F0u);
    setReg(ctx, 3, 0x730000u);
    if (hit != 0)
    {
        const uint32_t fn = g.ld32(0x7310B0u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {0x68DF10u, g.ld32(frame.at(0))});
    }
    retVoid(ctx);
}
} // namespace fn_00137690

// ===== 0x1376D8 IndexOfEntry10 (was 001376d8_IndexOfEntry10.cpp) =====
// 0x1376D8 IndexOfEntry10(obj, key): obj = {.., count +4, .., entries +0x10}: the index of the first 16-byte entry
// whose +0 is key (whole register compared), or -1.
#include "ps2x_decomp.h"
namespace fn_001376d8 {
PS2X_DECOMP(0x1376D8, IndexOfEntry10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 4);
    if (n == 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t e = g.ld32(obj + 0x10);
    for (uint64_t i = 0;; e += 0x10)
    {
        if (sext(g.ld32(e)) == reg64(ctx, 5))
        {
            setReg64(ctx, 2, i);
            return retVoid(ctx);
        }
        ++i;
        if (!(i < sext(n))) // the count compared unsigned as a 64-bit register
            return ret(ctx, 0xFFFFFFFFu);
    }
}
} // namespace fn_001376d8

// ===== 0x137710 CountDown_137710 (was 00137710_CountDown_137710.cpp) =====
// 0x137710 CountDown_137710(obj, f12): func_124420 (0x124420)(obj, f12); the float timer *0x338370 += f12, and
// when it passes 600 the handler 0x12C250 is set on +0xC4 (func_255168 (0x255168)(+0xC4, 0x12C250, 0)) and the timer
// goes back to 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the
// EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00137710 {
PS2X_DECOMP(0x137710, CountDown_137710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float step = farg(ctx, 0);
    uint32_t v0 = call(rdram, ctx, runtime, 0x124420u, {obj});
    ctx->f[0] = FPU_ADD_S(g.ldf(0x338370u), step);
    ctx->f[1] = 600.0f;
    g.stf(0x338370u, ctx->f[0]);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0])))
    {
        v0 = call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0xC4), 0x12C250u, 0});
        g.st32(0x338370u, 0);
    }
    ret(ctx, v0);
}
} // namespace fn_00137710

// ===== 0x137788 MarkThenCall_137788 (was 00137788_MarkThenCall_137788.cpp) =====
// 0x137788 MarkThenCall_137788(a0, a1, c): c->+0x8->+0x90 = 1 when c->+0x8 is set; then func_122AE0
// (0x122AE0)(a0, a1, c); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00137788 {
PS2X_DECOMP(0x137788, MarkThenCall_137788, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 2) + 8);
    setReg(ctx, 3, p);
    setReg(ctx, 2, 1);
    if (p != 0)
        g.st32(p + 0x90, 1);
    call(rdram, ctx, runtime, 0x122AE0u);
    retVoid(ctx);
}
} // namespace fn_00137788

// ===== 0x1377B8 IsFree1377B8 (was 001377b8_IsFree1377B8.cpp) =====
// 0x1377B8 IsFree1377B8(obj): 1 if none of obj's busy flags is set (+0x1A34, +0x1A58, +0x1B80, bit 2 of +0xB5C,
// +0x18D8) and +0x153C is 0, else 0.
#include "ps2x_decomp.h"
namespace fn_001377b8 {
PS2X_DECOMP(0x1377B8, IsFree1377B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    if (g.ld32(o + 0x1A34) || g.ld32(o + 0x1A58) || g.ld32(o + 0x1B80) || ((g.ld32(o + 0xB5C) >> 2) & 1u) ||
        g.ld32(o + 0x18D8))
        return ret(ctx, 0);
    ret(ctx, g.ld32(o + 0x153C) == 0 ? 1u : 0u);
}
} // namespace fn_001377b8

// ===== 0x137818 CheckLook_137818 (was 00137818_CheckLook_137818.cpp) =====
// 0x137818 CheckLook_137818(obj): with a target +0x1B80: the facing func_13C3C0 (0x13C3C0)(obj) dotted with
// +0x1A40..+0x1A48 is compared with the cached cosine *0x6B4690 (func_26C3A0 (0x26C3A0)(5 degrees) the first time,
// marked
// by *0x6B4694); when it is at least that, func_189328 (0x189328)(target, obj), +0x1B80 = 0, +0x1860 = +0x1864 = 1
// unless
// +0x1874 was set, and +0x1874 = 1. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00137818 {
PS2X_DECOMP(0x137818, CheckLook_137818, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t dir = frame.at(0);
    if (g.ld32(obj + 0x1B80) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(dir + i, g.ld32(facing + i));
    const uint32_t want = obj + 0x1A40;
    ctx->f[0] = g.ldf(want);
    ctx->f[3] = g.ldf(want + 4);
    ctx->f[1] = FPU_MUL_S(g.ldf(dir), ctx->f[0]);
    ctx->f[2] = FPU_MUL_S(g.ldf(dir + 4), ctx->f[3]);
    ctx->f[4] = g.ldf(want + 8);
    ctx->f[0] = FPU_MUL_S(g.ldf(dir + 8), ctx->f[4]);
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    const float dot = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    if (g.ld32(0x6B4694u) == 0)
    {
        ctx->f[12] = asFloat(0x3DB2B8C2u); // 5 degrees in radians
        call(rdram, ctx, runtime, 0x26C3A0u);
        g.stf(0x6B4690u, ctx->f[0]);
        g.st32(0x6B4694u, 1);
    }
    ctx->f[0] = g.ldf(0x6B4690u);
    if (!setCC(ctx, FPU_C_OLE_S(ctx->f[0], dot)))
    {
        ret(ctx, g.ld32(0x6B4694u));
        return;
    }
    call(rdram, ctx, runtime, 0x189328u, {g.ld32(obj + 0x1B80), obj});
    const uint32_t was = g.ld32(obj + 0x1874);
    g.st32(obj + 0x1B80, 0);
    if (was == 0)
    {
        g.st32(obj + 0x1864, 1);
        g.st32(obj + 0x1860, 1);
    }
    g.st32(obj + 0x1874, 1);
    ret(ctx, was);
}
} // namespace fn_00137818

// ===== 0x137918 CopyFrom153C (was 00137918_CopyFrom153C.cpp) =====
// 0x137918 CopyFrom153C(obj): with p = obj->+0x153C set: obj+0x1B54 = p, obj+0x1B30 = p->+0x2D24, returns obj+0x1B2C;
// else returns 0.
#include "ps2x_decomp.h"
namespace fn_00137918 {
PS2X_DECOMP(0x137918, CopyFrom153C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj + 0x153C);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t v = g.ld32(p + 0x2D24);
    g.st32(obj + 0x1B54, p);
    g.st32(obj + 0x1B30, v);
    ret(ctx, obj + 0x1B2C);
}
} // namespace fn_00137918

// ===== 0x137940 IsState8 (was 00137940_IsState8.cpp) =====
// 0x137940 IsState8(obj): 1 when obj+0x1B84 is 8, else 0.
#include "ps2x_decomp.h"
namespace fn_00137940 {
PS2X_DECOMP(0x137940, IsState8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x1B84) == 8 ? 1u : 0u);
}
} // namespace fn_00137940

// ===== 0x137950 DecreaseFloat1ABC (was 00137950_DecreaseFloat1ABC.cpp) =====
// 0x137950 DecreaseFloat1ABC(obj, f12): when the float obj+0x1ABC is above 0 and obj+0x1B84 is not 10: +0x1ABC -=
// f12, and when that reaches 0 or less, +0x1ABC = 0 and +0x1ACC = +0x1AD0. Returns obj+0x1B84 ^ 10 (v0 left as it was
// when +0x1ABC was not above 0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00137950 {
PS2X_DECOMP(0x137950, DecreaseFloat1ABC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 0.0f;
    ctx->f[0] = g.ldf(obj + 0x1ABC);
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        return retVoid(ctx);
    const uint32_t k = g.ld32(obj + 0x1B84) ^ 0xAu;
    if (k == 0)
        return ret(ctx, 0);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[12]);
    g.stf(obj + 0x1ABC, ctx->f[0]);
    if (setCC(ctx, FPU_C_LE_S(ctx->f[0], ctx->f[1])))
    {
        ctx->f[0] = g.ldf(obj + 0x1AD0);
        g.stf(obj + 0x1ABC, ctx->f[1]);
        g.stf(obj + 0x1ACC, ctx->f[0]);
    }
    ret(ctx, k);
}
} // namespace fn_00137950

// ===== 0x1379A0 AddFloat1ABCUpTo1AC0 (was 001379a0_AddFloat1ABCUpTo1AC0.cpp) =====
// 0x1379A0 AddFloat1ABCUpTo1AC0(obj, f12): the float obj+0x1ABC += f12, at most obj+0x1AC0 (f0 = the sum before the
// limit).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001379a0 {
PS2X_DECOMP(0x1379A0, AddFloat1ABCUpTo1AC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x1ABC), ctx->f[12]);
    ctx->f[1] = g.ldf(obj + 0x1AC0);
    g.stf(obj + 0x1ABC, ctx->f[0]);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        g.stf(obj + 0x1ABC, ctx->f[1]);
    retVoid(ctx);
}
} // namespace fn_001379a0

// ===== 0x1379C8 AddFloat1ABCPercent (was 001379c8_AddFloat1ABCPercent.cpp) =====
// 0x1379C8 AddFloat1ABCPercent(obj, f12): clears the float obj+0x1ACC when it is above 0, then +0x1ABC += f12 / 100 *
// +0x1AC0, at most +0x1AC0 (f0 = the sum before the limit).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001379c8 {
PS2X_DECOMP(0x1379C8, AddFloat1ABCPercent, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 0.0f;
    ctx->f[0] = g.ldf(obj + 0x1ACC);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        g.stf(obj + 0x1ACC, ctx->f[1]);
    ctx->f[1] = 100.0f;
    ctx->f[2] = g.ldf(obj + 0x1AC0);
    ctx->f[1] = FPU_DIV_S(ctx->f[12], ctx->f[1]);
    ctx->f[0] = g.ldf(obj + 0x1ABC);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    g.stf(obj + 0x1ABC, ctx->f[0]);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[2], ctx->f[0])))
        g.stf(obj + 0x1ABC, ctx->f[2]);
    retVoid(ctx);
}
} // namespace fn_001379c8

// ===== 0x137A18 SetFloat1AB4_137A18 (was 00137a18_SetFloat1AB4_137A18.cpp) =====
// 0x137A18 SetFloat1AB4_137A18(obj, f12): the float at +0x1AB4 of the object = the float argument (f12).
#include "ps2x_decomp.h"
namespace fn_00137a18 {
PS2X_DECOMP(0x137A18, SetFloat1AB4_137A18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x1AB4, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_00137a18

// ===== 0x137A20 Scaled126FB8 (was 00137a20_Scaled126FB8.cpp) =====
// 0x137A20 Scaled126FB8(...): f0 = 0x126FB8(the arguments as they came)'s float result times
// p->+0x5C (float) where p = (the word at 0x338B2C)->+0x6C (1.0 when p is 0); returns p

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00137a20 {
PS2X_DECOMP(0x137A20, Scaled126FB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x126FB8u);
    const float r = ctx->f[0];
    const uint32_t p = g.ld32(g.ld32(0x338B2Cu) + 0x6C);
    const float scale = p != 0 ? g.ldf(p + 0x5C) : 1.0f;
    ctx->f[0] = FPU_MUL_S(scale, r);
    ret(ctx, p);
}
} // namespace fn_00137a20

// ===== 0x137A60 Check113F90If1874 (was 00137a60_Check113F90If1874.cpp) =====
// 0x137A60 Check113F90If1874(obj): 0 when obj->+0x1874 is 0; else 1 when 0x113F90(the word at 0x33830C) returns
// non-zero (all 64 bits), else 0
#include "ps2x_decomp.h"
namespace fn_00137a60 {
PS2X_DECOMP(0x137A60, Check113F90If1874, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1874) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x113F90u, {g.ld32(0x33830Cu)});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_00137a60

// ===== 0x137A98 IsState1To3Or9 (was 00137a98_IsState1To3Or9.cpp) =====
// 0x137A98 IsState1To3Or9(obj): 1 when obj+0x14C0 is 1, 2, 3 or 9, else 0.
#include "ps2x_decomp.h"
namespace fn_00137a98 {
PS2X_DECOMP(0x137A98, IsState1To3Or9, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = g.ld32(arg(ctx, 0) + 0x14C0);
    ret(ctx, state - 1 < 3 || state == 9 ? 1 : 0);
}
} // namespace fn_00137a98

// ===== 0x137AC8 SetHeld_137AC8 (was 00137ac8_SetHeld_137AC8.cpp) =====
// 0x137AC8 SetHeld_137AC8(obj, on): when on and obj->+0x1B8C is 0: +0x1B90 = 1 and, when +0x1B94 is 0, it gets
// func_1902B8 (0x1902B8)(the object at 0x338B2C); when not on and +0x1B8C is set, +0x1B90 = 0; then returns
// func_1364A0
// (0x1364A0)(obj)
#include "ps2x_decomp.h"
namespace fn_00137ac8 {
PS2X_DECOMP(0x137AC8, SetHeld_137AC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 2, 1);
        if (g.ld32(obj + 0x1B8C) == 0)
        {
            const uint32_t held = g.ld32(obj + 0x1B94);
            g.st32(obj + 0x1B90, 1);
            if (held == 0)
                g.st32(obj + 0x1B94, call(rdram, ctx, runtime, 0x1902B8u, {g.ld32(0x338B2Cu)}));
        }
    }
    else if (g.ld32(obj + 0x1B8C) != 0)
    {
        g.st32(obj + 0x1B90, 0);
    }
    call(rdram, ctx, runtime, 0x1364A0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00137ac8

// ===== 0x137B30 NameIs3383C8Not3383CC (was 00137b30_NameIs3383C8Not3383CC.cpp) =====
// 0x137B30 NameIs3383C8Not3383CC(obj): 0 when obj->+0x1BB0 is set or bit 5 or 6 of obj->+0xB5C is set, or
// StrEqualNoCaseN (0x1971F0)(the word at 0x3383C8, CurEntry98Plus4 (0x1A0860)(obj + 0x320), 9) is non-zero (all
// 64 bits); else 1 when the same with the word at 0x3383CC and 5 is 0, else 0
#include "ps2x_decomp.h"
namespace fn_00137b30 {
PS2X_DECOMP(0x137B30, NameIs3383C8Not3383CC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1BB0) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t flags = g.ld32(obj + 0xB5C);
    if (((flags >> 5) & 1) != 0 || ((flags >> 6) & 1) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    call(rdram, ctx, runtime, 0x1971F0u, {g.ld32(0x3383C8u), a, 9});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t b = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    call(rdram, ctx, runtime, 0x1971F0u, {g.ld32(0x3383CCu), b, 5});
    ret(ctx, reg64(ctx, 2) == 0 ? 1u : 0u);
}
} // namespace fn_00137b30

// ===== 0x137BD0 NameIs3383D0Or3383D4 (was 00137bd0_NameIs3383D0Or3383D4.cpp) =====
// 0x137BD0 NameIs3383D0Or3383D4(obj): 1 when StrEqualNoCaseN (0x1971F0)(the word at 0x3383D0,
// CurEntry98Plus4 (0x1A0860)(obj + 0x320), 11) is non-zero (all 64 bits); else 1 when the same with the word at
// 0x3383D4 and 10 is non-zero, else 0
#include "ps2x_decomp.h"
namespace fn_00137bd0 {
PS2X_DECOMP(0x137BD0, NameIs3383D0Or3383D4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t a = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    call(rdram, ctx, runtime, 0x1971F0u, {g.ld32(0x3383D0u), a, 11});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t b = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    call(rdram, ctx, runtime, 0x1971F0u, {g.ld32(0x3383D4u), b, 10});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_00137bd0

// ===== 0x137C40 StopSound_137C40 (was 00137c40_StopSound_137C40.cpp) =====
// 0x137C40 StopSound_137C40(): when the object at 0x6B4238 has +0x1C, +0x18 and +0x44 set: the sound
// {*0x6B4608, 0} on the stack is stopped with func_1FF460 (0x1FF460) unless the handle is the "none" handle *0x701A70
// or its word +0 is 0, then func_1089B8 (0x1089B8)(the object)
#include "ps2x_decomp.h"
namespace fn_00137c40 {
PS2X_DECOMP(0x137C40, StopSound_137C40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = 0x6B4238u;
    const Frame frame(ctx, 0x30);
    bool on = false;
    if (g.ld32(o + 0x1C) != 0 && g.ld32(o + 0x18) != 0)
        on = g.ld32(o + 0x44) != 0;
    if (!on)
    {
        setReg(ctx, 2, 0x6B0000u);
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(0x6B4608u);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    call(rdram, ctx, runtime, 0x1089B8u, {o});
    retVoid(ctx);
}
} // namespace fn_00137c40

// ===== 0x137CC8 ResetUnlessBusy_137CC8 (was 00137cc8_ResetUnlessBusy_137CC8.cpp) =====
// 0x137CC8 ResetUnlessBusy_137CC8(obj): unless obj->+0x1A58 is set (then returns it), ResetTrack_19FEB8
// (0x19FEB8)(obj + 0x320) and the virtual call at slot +0xC8 of obj's vtable (obj->+0x34); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00137cc8 {
PS2X_DECOMP(0x137CC8, ResetUnlessBusy_137CC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t busy = g.ld32(obj + 0x1A58);
    setReg(ctx, 2, busy);
    if (busy == 0)
    {
        call(rdram, ctx, runtime, 0x19FEB8u, {obj + 0x320});
    {
            const uint32_t vtable = g.ld32(obj + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xC8));
            const uint32_t method = g.ld32(vtable + 0xCC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            setReg(ctx, 4, obj + static_cast<uint32_t>(delta));
            call(rdram, ctx, runtime, method);
        }
    }
    retVoid(ctx);
}
} // namespace fn_00137cc8

// ===== 0x137D10 StaticConstructors_137D10 (was 00137d10_StaticConstructors_137D10.cpp) =====
// 0x137D10 StaticConstructors_137D10(): runs the static constructors of one source file: func_136A08 (0x136A08)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00137d10 {
PS2X_DECOMP(0x137D10, StaticConstructors_137D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x136A08u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00137d10

// ===== 0x137D30 StaticDestructors_137D30 (was 00137d30_StaticDestructors_137D30.cpp) =====
// 0x137D30 StaticDestructors_137D30(): runs the static destructors of one source file: func_136A08 (0x136A08)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00137d30 {
PS2X_DECOMP(0x137D30, StaticDestructors_137D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x136A08u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00137d30

// ===== 0x137D50 FindTargets_137D50 (was 00137d50_FindTargets_137D50.cpp) =====
// 0x137D50 FindTargets_137D50(obj, x): as FindTargets_138B78 with four lists: a marker +0x1AB0 is made
// first if missing (func_257830 (0x257830)(0x80), then func_2570E8 (0x2570E8)(it) with 10.0f); the bytes
// +0x1A80..+0x1A83
// are cleared and func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) finds records; for each record r with r->+4 = 0 whose
// name func_2018F0 (0x2018F0)(r + 8, &key, 0, &id) splits, the hook *(0x73108C + 0x24)(0x68E560, key) says no to and
// whose id is set: for each of the lists *0x3383E8..*0x3383F4 that func_1971A0 (0x1971A0)(list, id) finds it in,
// func_163568 (0x163568)(*0x338668, r + 8, +0xE4 ? +0xD8 : 0, obj + 0x1A80, 1) gives a target t, and t->+0x40 goes to
// +0x1A84 + 4 * list when t and t->+0x660 are set
#include "ps2x_decomp.h"
namespace fn_00137d50 {
PS2X_DECOMP(0x137D50, FindTargets_137D50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t cursor = frame.at(0), key = frame.at(0x10), id = frame.at(0x14);
    if (g.ld32(obj + 0x1AB0) == 0)
    {
        const uint32_t marker = call(rdram, ctx, runtime, 0x257830u, {0x80});
        g.st32(obj + 0x1AB0, marker);
        ctx->f[12] = 10.0f;
        call(rdram, ctx, runtime, 0x2570E8u, {marker});
    }
    g.st8(obj + 0x1A80, 0);
    g.st8(obj + 0x1A83, 0);
    g.st8(obj + 0x1A82, 0);
    g.st8(obj + 0x1A81, 0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        ret(ctx, 0x730000u); // set in the branch delay slot
        return;
    }
    do
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 0 && call(rdram, ctx, runtime, 0x2018F0u, {r + 8, key, 0, id}) != 0)
        {
            const uint32_t hook = g.ld32(0x73108Cu + 0x24);
            setReg(ctx, 2, hook);
            if (call(rdram, ctx, runtime, hook, {0x68E560u, g.ld32(key)}) == 0 && g.ld32(id) != 0)
            {
                for (uint32_t k = 0; k < 4; ++k)
                {
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x3383E8u + 4 * k), g.ld32(id)}) == 0)
                        continue;
                    const uint32_t finder = g.ld32(0x338668u);
                    const uint32_t user = g.ld32(obj + 0xE4) != 0 ? g.ld32(obj + 0xD8) : 0u;
                    const uint32_t t = call(rdram, ctx, runtime, 0x163568u, {finder, r + 8, user, obj + 0x1A80, 1});
                    if (t != 0 && g.ld32(t + 0x660) != 0)
                        g.st32(obj + 0x1A84 + 4 * k, g.ld32(t + 0x40));
                }
            }
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
} // namespace fn_00137d50

// ===== 0x137F08 StrikeTarget_137F08 (was 00137f08_StrikeTarget_137F08.cpp) =====
// 0x137F08 StrikeTarget_137F08(self): one blow of a character's weapon at its target +0x1538. The weapon state (the
// manager *0x338B2C's +0x6C) loses a use unless its +0x60 is 999999, the method +0xA8 fills a record (with
// func_138DB0 / func_138E88 and self) that starts or gets the list of the slot +0x1A84[params +0xC8], and the part
// named 0x63 of +0x16CC is framed by +0x1AB0 (coloured with params +0xD4 where func_25E8F8 says 0). With a target
// in front of it (its normalised direction within 0.98 of the facing func_13C3D0 gives) and no wall in between
// (QuerySegmentBsp_218558 from 1.6 above the feet to the target's point func_188060), the blow lands unless,
// past the reach params +0xB4 (scaled by +0xBC / +0xC0 for the linked object's +0x88), a roll of 0..99 is over
// 100 - (distance - reach) * params +0xB8; state 8 (IsState8_137940) always lands. A landing blow may push the
// target away (StartJump_127030 with params +0xCC, +0xD0) as its methods +0x180, +0x90, +0x70 and params +0xE4
// say, then the damage (the method +0xA0 less params +0xC4 per unit of distance, not below 0, times the
// target's +0x2D64) goes to the target's method +0xB8 with the hit record (flags 0x440, or 0x450 with params
// +0xE4) and the direction to it; its method +0x104 hears where it came from, and unless its method +0x50 then
// says so, func_157820 shows the hit. FindAndUse_1903E8 ends it with the params.PS2RECOMP-QUIRK: the compares follow
// IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00137f08 {
PS2X_DECOMP(0x137F08, StrikeTarget_137F08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const Frame frame(ctx, 0x170);
    const uint32_t record = frame.at(0), colour = frame.at(0x20), linkSlot = frame.at(0xA0);
    const uint32_t a = frame.at(0x20), b = frame.at(0x30), c = frame.at(0x40), d = frame.at(0x50);
    const uint32_t e = frame.at(0x60), h = frame.at(0x70), from = frame.at(0x80), way = frame.at(0x90);
    auto copy3 = [&](uint32_t to, uint32_t src) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(src + o));
    };
    auto sub3 = [&](uint32_t to, uint32_t x, uint32_t y) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(to + o, FPU_SUB_S(g.ldf(x + o), g.ldf(y + o)));
    };
    // to unit length (Dot3_1190B0, then sqrt); a zero length is kept as the scale
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), scale));
    };
    // a method (offset, address) at vtable + slot, called on base + offset: the method in v0, the vtable in v1
    auto method = [&](uint32_t vtable, uint32_t slot, uint32_t base) {
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        return call(rdram, ctx, runtime, fn, {base + delta});
    };

    const uint32_t manager = g.ld32(0x338B2Cu);
    const uint32_t weapon = g.ld32(manager + 0x6C);
    const uint32_t target = g.ld32(self + 0x1538);
    const uint32_t params = call(rdram, ctx, runtime, 0x1902E0u, {manager, weapon});
    if (g.ld32(weapon + 0x60) != 999999u) // 999999: no limit
        g.st32(weapon + 0x64, g.ld32(weapon + 0x64) - 1);

    g.st32(linkSlot, self + 4);
    {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
        const uint32_t fn = g.ld32(vtable + 0xAC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {self + delta, record});
    }
    g.st32(record, 0x138DB0u);
    g.st32(record + 4, 0x138E88u);
    g.st32(record + 0x1C, self);
    const uint32_t lists = g.ld32(0x338668u);
    const uint32_t slot = g.ld32(self + 0x1A84 + (g.ld32(params + 0xC8) << 2));
    const uint32_t node = call(rdram, ctx, runtime, 0x165AB8u, {lists, slot, g.ld32(self + 0xC), record, 0, 0});
    if (g.ld32(node + 0x20) != 0)
    {
        call(rdram, ctx, runtime, 0x165718u, {lists, g.ld32(node), 0});
        call(rdram, ctx, runtime, 0x165AF8u, {lists, g.ld32(node)});
    }

    // the part named 0x63 framed by +0x1AB0
    const uint32_t parts = g.ld32(self + 0x16CC);
    const uint32_t index = call(rdram, ctx, runtime, 0x1376D8u, {parts, 0x63});
    if (index != 0xFFFFFFFFu)
    {
        const uint32_t entry = (index << 4) + g.ld32(parts + 0x10);
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(self + 0x1AB0), g.ld32(entry + 0xC)});
        if (call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(self + 0x1AB0)}) == 0)
        {
            g.stu64(colour, g.ldu64(params + 0xD4));
            g.stu64(colour + 8, g.ldu64(params + 0xDC));
            call(rdram, ctx, runtime, 0x257128u, {g.ld32(self + 0x1AB0), colour});
            const uint32_t frameObj = g.ld32(self + 0x1AB0);
            call(rdram, ctx, runtime, 0x17BAA8u, {g.ld32(0x33870Cu), frameObj, g.ld32(g.ld32(linkSlot) + 8)});
        }
    }

    auto strike = [&]() {
        float distance = 0.0f;
        if (target == 0)
            return;
        const uint32_t aim = target + 0x40, reaction = target + 0x84;
        const uint32_t me = a, there = b, toward = c, facing = d;

        // is the target in front?
        call(rdram, ctx, runtime, 0x13C308u, {self, me});
        call(rdram, ctx, runtime, 0x13C308u, {aim, there});
        sub3(e, there, me);
        copy3(d, e);
        copy3(toward, d);
        setReg64(ctx, 7, g.ldu64(d));
        normalize(toward);
        call(rdram, ctx, runtime, 0x13C3D0u, {self, facing});
        const float x = FPU_MUL_S(g.ldf(facing), g.ldf(toward)), y = FPU_MUL_S(g.ldf(facing + 4), g.ldf(toward + 4));
        const float ahead = FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(facing + 8), g.ldf(toward + 8)));
        if (!setCC(ctx, FPU_C_LT_S(asFloat(0x3F7AE148u), ahead))) // 0.98
            return;

        // and nothing in the way?
        const uint32_t world = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xC)});
        call(rdram, ctx, runtime, 0x188060u, {target, a});
        call(rdram, ctx, runtime, 0x13C308u, {self, b});
        g.stf(b + 4, FPU_ADD_S(g.ldf(b + 4), asFloat(0x3FCCCCCDu))); // 1.6 up
        if (call(rdram, ctx, runtime, 0x218558u, {world, b, a, 0}) != 0)
            return;

        // within reach, or lucky
        bool lands = true;
        if (call(rdram, ctx, runtime, 0x137940u, {self}) == 0)
        {
            call(rdram, ctx, runtime, 0x13C308u, {self, c});
            sub3(h, a, c);
            copy3(e, h);
            copy3(d, e);
            setReg64(ctx, 5, g.ldu64(e));
            setReg(ctx, 6, g.ld32(e + 8));
            setReg(ctx, 7, g.ld32(h + 8));
            float scale = 1.0f;
            if (g.ld32(g.ld32(g.ld32(linkSlot) + 8) + 0x88) != 0)
            {
                const bool other = g.ld32(self + 0x1988) != 0 && g.ld32(self + 0x198C) == 0;
                scale = other ? g.ldf(params + 0xBC) : g.ldf(params + 0xC0);
            }
            const float reach = FPU_MUL_S(g.ldf(params + 0xB4), scale);
            const float xx = FPU_MUL_S(g.ldf(d), g.ldf(d)), yy = FPU_MUL_S(g.ldf(d + 4), g.ldf(d + 4));
            const float square = FPU_ADD_S(FPU_ADD_S(xx, yy), FPU_MUL_S(g.ldf(d + 8), g.ldf(d + 8)));
            distance = FPU_SQRT_S(square);
            if (setCC(ctx, FPU_C_LT_S(FPU_MUL_S(reach, reach), square)))
            {
                const float chance = FPU_SUB_S(100.0f, FPU_MUL_S(FPU_SUB_S(distance, reach), g.ldf(params + 0xB8)));
                if (setCC(ctx, FPU_C_LE_S(chance, 0.0f)))
                    lands = false;
                else
                {
                    const uint32_t roll = call(rdram, ctx, runtime, 0x281910u, {}) % 100u;
                    if (setCC(ctx, FPU_C_LT_S(chance, FPU_CVT_S_W(roll))))
                        lands = false;
                }
            }
        }
        if (!lands)
            return;

        // the hit record
        const uint32_t hit = c;
        g.st32(hit, 0);
        g.st32(hit + 4, g.ld32(params + 0xE4) != 0 ? 0x450u : 0x440u);

        // pushed away?
        const uint32_t ready = method(g.ld32(target + 0x74), 0x180, aim);
        bool busy = method(g.ld32(target + 0x88), 0x90, reaction) != 0;
        if (!busy)
            busy = method(g.ld32(target + 0x88), 0x70, reaction) != 0;
        const bool push = ready != 0 && (busy ? g.ld32(params + 0xE4) != 0 : g.ld32(params + 0xE4) == 0);
        if (push)
        {
            const uint32_t away = d;
            call(rdram, ctx, runtime, 0x13C308u, {aim, away});
            for (uint32_t o = 0; o < 12; o += 4)
            {
                const uint32_t mine = call(rdram, ctx, runtime, 0x13C330u, {self});
                g.stf(away + o, FPU_SUB_S(g.ldf(away + o), g.ldf(mine + o)));
            }
            normalize(away);
            ctx->f[12] = g.ldf(params + 0xCC);
            ctx->f[13] = g.ldf(params + 0xD0);
            call(rdram, ctx, runtime, 0x127030u, {aim, away});
        }

        // the damage
        const uint32_t body = self + 0x44;
        setReg(ctx, 5, body);
        method(g.ld32(self + 0x48), 0xA0, body);
        float damage = FPU_SUB_S(ctx->f[0], FPU_MUL_S(g.ldf(params + 0xC4), distance));
        if (setCC(ctx, FPU_C_LT_S(damage, 0.0f)))
            damage = 0.0f;
        damage = FPU_MUL_S(damage, g.ldf(target + 0x2D64));
        if (method(g.ld32(self + 0x48), 0x80, body) != 0)
            return;
        const uint32_t point = h, dir = e;
        call(rdram, ctx, runtime, 0x188060u, {target, point});
        call(rdram, ctx, runtime, 0x13C308u, {self, dir});
        sub3(dir, point, dir);
        normalize(dir);
        copy3(d, point);
        g.st32(target + 0x2D80, 3);
        setReg(ctx, 5, body);
        setReg(ctx, 6, hit);
        setReg(ctx, 7, dir);
        setReg(ctx, 8, 0);
        ctx->f[12] = damage;
        method(g.ld32(target + 0x88), 0xB8, reaction);

        // where it came from, then the hit shown
        const uint32_t vtable = g.ld32(target + 0x88);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x100));
        const uint32_t state = method(vtable, 0x50, reaction);
        const uint32_t heard = g.ld32(vtable + 0x104);
        setReg(ctx, 8, heard);
        call(rdram, ctx, runtime, heard, {reaction + delta, d, dir, state});
        if (method(g.ld32(target + 0x88), 0x50, reaction) != 0)
            return;
        copy3(from, d);
        copy3(way, dir);
        setReg64(ctx, 6, g.ldu64(d));
        setReg(ctx, 7, g.ld32(d + 8));
        setReg64(ctx, 4, g.ldu64(dir));
        setReg(ctx, 5, g.ld32(dir + 8));
        const uint32_t effects = call(rdram, ctx, runtime, 0x1586D8u, {});
        call(rdram, ctx, runtime, 0x157820u, {effects, static_cast<uint32_t>(cvtWS(damage)), from, way});
    };
    strike();
    call(rdram, ctx, runtime, 0x1903E8u, {g.ld32(0x338B2Cu), params});
    retVoid(ctx);
}
} // namespace fn_00137f08

// ===== 0x1387D0 PickAimMotion_1387D0 (was 001387d0_PickAimMotion_1387D0.cpp) =====
// 0x1387D0 PickAimMotion_1387D0(obj): picks the up / down aiming motion for obj's current motion (+0x1A8). The
// current motion is found among four named motions (FindEntry60ByName_101BA0 (0x101BA0) with the names at 0x68E570,
// 0x68E5E8, 0x68E648, 0x68E6B8), each with its aim-up and aim-down motions named after it. With both found, the aim
// point
// (the target's, FollowWithinRange_188060 (0x188060), else obj's point plus its facing, GetPart30_13C3C0 (0x13C3C0))
// against obj's point 1.4 up (GetPart40Vec40_13C308 (0x13C308)) picks the motion (+0x1AAC: down when below), and the
// angle between the flat and the full direction (Acosf26CC80_26CC80 (0x26CC80), in degrees, up to 50) over 50 is the
// blend +0x1AA8. Returns 1, or 0 when no motion matched.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001387d0 {
PS2X_DECOMP(0x1387D0, PickAimMotion_1387D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t eye = frame.at(0), aim = frame.at(0x10), full = frame.at(0x20), flat = frame.at(0x30);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // each motion name, then its aim-up and aim-down names
    static const uint32_t kNames[4][3] = {{0x68E570u, 0x68E598u, 0x68E5C0u},
                                          {0x68E5E8u, 0x68E608u, 0x68E628u},
                                          {0x68E648u, 0x68E670u, 0x68E690u},
                                          {0x68E6B8u, 0x68E6D8u, 0x68E6F8u}};
    uint32_t up = 0xFFFFFFFFu, down = 0xFFFFFFFFu;
    for (const auto &names : kNames)
    {
        const uint32_t current = g.ld32(obj + 0x1A8);
        if (call(rdram, ctx, runtime, 0x101BA0u, {obj, names[0]}) == current)
        {
            up = call(rdram, ctx, runtime, 0x101BA0u, {obj, names[1]});
            down = call(rdram, ctx, runtime, 0x101BA0u, {obj, names[2]});
            break;
        }
    }
    if (up == 0xFFFFFFFFu || down == 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x13C308u, {obj, eye});
    g.stf(eye + 4, FPU_ADD_S(g.ldf(eye + 4), asFloat(0x3FB33333u))); // 1.4
    const uint32_t target = g.ld32(obj + 0x1538);
    if (target != 0)
    {
        call(rdram, ctx, runtime, 0x188060u, {target, aim});
    }
    else
    {
        copy3(aim, eye);
        const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(aim + c, FPU_ADD_S(g.ldf(aim + c), g.ldf(facing + c)));
    }
    const float aimY = g.ldf(aim + 4), eyeY = g.ldf(eye + 4);
    g.st32(obj + 0x1AAC, setCC(ctx, FPU_C_LT_S(aimY, eyeY)) ? down : up);
    g.stf(flat + 4, FPU_SUB_S(aimY, eyeY));
    g.stf(flat + 0, FPU_SUB_S(g.ldf(aim + 0), g.ldf(eye + 0)));
    g.stf(flat + 8, FPU_SUB_S(g.ldf(aim + 8), g.ldf(eye + 8)));
    copy3(full, flat);
    copy3(flat, full);
    g.st32(flat + 4, 0);
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(full + 4)) << 32 | g.ld32(full));
    for (uint32_t v : {flat, full})
    {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        float k = ctx->f[1];
        if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
            k = FPU_DIV_S(1.0f, ctx->f[1]);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(v + c, FPU_MUL_S(g.ldf(v + c), k));
    }
    const float xx = FPU_MUL_S(g.ldf(flat + 0), g.ldf(full + 0)), yy = FPU_MUL_S(g.ldf(flat + 4), g.ldf(full + 4));
    const float xy = FPU_ADD_S(xx, yy);
    ctx->f[12] = FPU_ADD_S(xy, FPU_MUL_S(g.ldf(flat + 8), g.ldf(full + 8)));
    call(rdram, ctx, runtime, 0x26CC80u);
    const float most = 50.0f;
    float degrees = FPU_DIV_S(FPU_MUL_S(ctx->f[0], 180.0f), asFloat(0x40490FD8u)); // pi
    if (setCC(ctx, FPU_C_LT_S(most, degrees)))
        degrees = most;
    ctx->f[0] = FPU_DIV_S(degrees, most);
    g.stf(obj + 0x1AA8, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_001387d0

// ===== 0x138B78 FindTargets_138B78 (was 00138b78_FindTargets_138B78.cpp) =====
// 0x138B78 FindTargets_138B78(obj, a1): only while +0x1A98 is 0: the bytes +0x1A94..+0x1A97 are cleared and
// func_1FC700 (0x1FC700)(&cursor, a1, *0x701A68) finds records; for each record r with r->+4 = 0 whose name r + 8
// func_2018F0 (0x2018F0)(r + 8, &key, 0, &id) splits, the hook *(0x73108C + 0x24)(0x68E560, key) says no to and whose
// id
// is set: for both lists *0x3383F8 and *0x3383FC that func_1971A0 (0x1971A0)(list, id) finds it in,
// func_163568 (0x163568)(*0x338668, r + 8, +0xE4 ? +0xD8 : 0, obj + 0x1A94, 1) gives a target t, and t->+0x40 goes to
// +0x1A98 / +0x1A9C when t and t->+0x660 are set
#include "ps2x_decomp.h"
namespace fn_00138b78 {
PS2X_DECOMP(0x138B78, FindTargets_138B78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t cursor = frame.at(0), key = frame.at(0x10), id = frame.at(0x14);
    if (g.ld32(obj + 0x1A98) != 0)
    {
        ret(ctx, g.ld32(obj + 0x1A98));
        return;
    }
    g.st8(obj + 0x1A94, 0);
    g.st8(obj + 0x1A97, 0);
    g.st8(obj + 0x1A96, 0);
    g.st8(obj + 0x1A95, 0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, arg(ctx, 1), g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        ret(ctx, 0x730000u); // set in the branch delay slot
        return;
    }
    do
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 0 && call(rdram, ctx, runtime, 0x2018F0u, {r + 8, key, 0, id}) != 0)
        {
            const uint32_t hook = g.ld32(0x73108Cu + 0x24);
            setReg(ctx, 2, hook);
            if (call(rdram, ctx, runtime, hook, {0x68E560u, g.ld32(key)}) == 0 && g.ld32(id) != 0)
            {
                for (uint32_t k = 0; k < 2; ++k)
                {
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x3383F8u + 4 * k), g.ld32(id)}) == 0)
                        continue;
                    const uint32_t user = g.ld32(obj + 0xE4) != 0 ? g.ld32(obj + 0xD8) : 0u;
                    const uint32_t finder = g.ld32(0x338668u);
                    const uint32_t t = call(rdram, ctx, runtime, 0x163568u, {finder, r + 8, user, obj + 0x1A94, 1});
                    if (t != 0 && g.ld32(t + 0x660) != 0)
                        g.st32(obj + 0x1A98 + 4 * k, g.ld32(t + 0x40));
                }
            }
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
} // namespace fn_00138b78

// ===== 0x138D10 DetachIfAttached_138D10 (was 00138d10_DetachIfAttached_138D10.cpp) =====
// 0x138D10 DetachIfAttached_138D10(obj): when GetAtGpOffset_25E8F8 (0x25E8F8)(obj->+0x1AB0) is set,
// FindThenApply_17BAD0 (0x17BAD0)(the scene at 0x33870C, obj->+0x1AB0) and Reparent_22B5A8 (0x22B5A8)(obj->+0x1AB0,
// 0); returns what the last call returned
#include "ps2x_decomp.h"
namespace fn_00138d10 {
PS2X_DECOMP(0x138D10, DetachIfAttached_138D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t found = call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x1AB0)});
    setReg(ctx, 2, 0x340000u);
    if (found != 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0x1AB0));
        call(rdram, ctx, runtime, 0x17BAD0u, {g.ld32(0x33870Cu)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x1AB0), 0});
    }
    retVoid(ctx);
}
} // namespace fn_00138d10

// ===== 0x138D58 DropTarget_138D58 (was 00138d58_DropTarget_138D58.cpp) =====
// 0x138D58 DropTarget_138D58(obj): with t = obj->+0x1AB0: when func_25E8F8 (0x25E8F8)(t) says so,
// func_17BAD0 (0x17BAD0)(the object at 0x33870C, t) and func_22B5A8 (0x22B5A8)(t, 0); then func_2577D0
// (0x2577D0)(t) and obj->+0x1AB0 = 0
#include "ps2x_decomp.h"
namespace fn_00138d58 {
PS2X_DECOMP(0x138D58, DropTarget_138D58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x1AB0)}) != 0)
    {
        call(rdram, ctx, runtime, 0x17BAD0u, {g.ld32(0x33870Cu), g.ld32(obj + 0x1AB0)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x1AB0), 0});
    }
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x1AB0)});
    g.st32(obj + 0x1AB0, 0);
    retVoid(ctx);
}
} // namespace fn_00138d58

// ===== 0x138DB0 GetMatrix_138DB0 (was 00138db0_GetMatrix_138DB0.cpp) =====
// 0x138DB0 GetMatrix_138DB0(out, obj): r = func_1376D8 (0x1376D8)(obj->+0x16CC, 0x63); unless r is -1 the 0x40
// bytes at +0x50 of ((obj->+0x16CC->+0x10) + r * 16)->+0xC are copied to out
#include "ps2x_decomp.h"
namespace fn_00138db0 {
PS2X_DECOMP(0x138DB0, GetMatrix_138DB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t set = g.ld32(obj + 0x16CC);
    const uint32_t r = call(rdram, ctx, runtime, 0x1376D8u, {set, 0x63});
    if (r == 0xFFFFFFFFu)
    {
        setReg(ctx, 3, r << 4);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t from = g.ld32((r << 4) + g.ld32(set + 0x10) + 0xC);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(out + i, g.ldu64(from + 0x50 + i));
    setReg64(ctx, 3, g.ldu64(from + 0x78));
    setReg64(ctx, 5, g.ldu64(from + 0x80));
    setReg64(ctx, 6, g.ldu64(from + 0x88));
    setReg64(ctx, 4, from);
    setReg64(ctx, 2, g.ldu64(from + 0x70));
    retVoid(ctx);
}
} // namespace fn_00138db0

// ===== 0x138E88 SetIdentity_138E88 (was 00138e88_SetIdentity_138E88.cpp) =====
// 0x138E88 SetIdentity_138E88(unused, m): makes the 4x4 float matrix m the identity on its upper 3x4
// (1.0 on the diagonal at +0, +0x14, +0x28; 0 at +4, +8, +0x10, +0x18, +0x20, +0x24, +0x30, +0x34, +0x38) and sets
// bits
// 0x20003 in its flags word at +0xC
#include "ps2x_decomp.h"
namespace fn_00138e88 {
PS2X_DECOMP(0x138E88, SetIdentity_138E88, ps2x_decomp::Leaf)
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
} // namespace fn_00138e88

// ===== 0x138EE0 UpdateLinks_138EE0 (was 00138ee0_UpdateLinks_138EE0.cpp) =====
// 0x138EE0 UpdateLinks_138EE0(obj): func_275570 (0x275570)(obj->+0x1AA0, func_101CF8 (0x101CF8)(obj,
// obj->+0x1A8)) and the same for +0x1AA4 with +0x1AAC; func_276460 (0x276460)(obj->+0x1AA0, obj->+0xF0->+0x20);
// func_276498 (0x276498)(obj->+0x1AA4) with the float func_102540 (0x102540)(obj) returns; func_2764E0 (0x2764E0)(
// obj->+0xF0->+0x20, obj->+0x1AA0, obj->+0x1AA4) with the float at +0x1AA8; then func_102120 (0x102120)(obj)
#include "ps2x_decomp.h"
namespace fn_00138ee0 {
PS2X_DECOMP(0x138EE0, UpdateLinks_138EE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t a = call(rdram, ctx, runtime, 0x101CF8u, {obj, g.ld32(obj + 0x1A8)});
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x1AA0), a});
    const uint32_t b = call(rdram, ctx, runtime, 0x101CF8u, {obj, g.ld32(obj + 0x1AAC)});
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x1AA4), b});
    setReg(ctx, 3, g.ld32(obj + 0xF0));
    call(rdram, ctx, runtime, 0x276460u, {g.ld32(obj + 0x1AA0), g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    call(rdram, ctx, runtime, 0x102540u, {obj});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(obj + 0x1AA4)});
    setReg(ctx, 2, g.ld32(obj + 0xF0));
    ctx->f[12] = g.ldf(obj + 0x1AA8);
    const uint32_t model = g.ld32(g.ld32(obj + 0xF0) + 0x20);
    call(rdram, ctx, runtime, 0x2764E0u, {model, g.ld32(obj + 0x1AA0), g.ld32(obj + 0x1AA4)});
    call(rdram, ctx, runtime, 0x102120u, {obj});
    retVoid(ctx);
}
} // namespace fn_00138ee0

// ===== 0x138F70 LoadRecord37 (was 00138f70_LoadRecord37.cpp) =====
// 0x138F70 LoadRecord37(dst, src): i = CallFindIndex16_101A20 (0x101A20)(src, 0x37); GetRecord64
// (0x101AF0)(src, i, dst); then 0x24BE90(dst, src->+0x40 + 0x10, 2) (dst and src as whole registers); returns what
// that returns
#include "ps2x_decomp.h"
namespace fn_00138f70 {
PS2X_DECOMP(0x138F70, LoadRecord37, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dstWhole = reg64(ctx, 4), srcWhole = reg64(ctx, 5);
    const uint32_t src = arg(ctx, 1);
    setReg64(ctx, 4, srcWhole);
    setReg(ctx, 5, 0x37u);
    const uint64_t i = (call(rdram, ctx, runtime, 0x101A20u), reg64(ctx, 2));
    setReg64(ctx, 4, srcWhole);
    setReg64(ctx, 5, i);
    setReg64(ctx, 6, dstWhole);
    call(rdram, ctx, runtime, 0x101AF0u);
    const uint32_t name = g.ld32(src + 0x40) + 0x10;
    setReg64(ctx, 4, dstWhole);
    setReg(ctx, 5, name);
    setReg(ctx, 6, 2);
    call(rdram, ctx, runtime, 0x24BE90u);
    retVoid(ctx);
}
} // namespace fn_00138f70

// ===== 0x138FD8 SetIdentityMatrix_138FD8 (was 00138fd8_SetIdentityMatrix_138FD8.cpp) =====
// 0x138FD8 SetIdentityMatrix_138FD8(_, matrix): sets matrix to the identity and its flags +0xC |= 0x20003 (reached
// through pointers, the addiu at 0x139068 and others; funcs2 starts it 2 words early at 0x138FD0, a dead tail).
// Leaves 0x20003 in v0, 0 in f0 and 1 in f1 as the game does.
#include "ps2x_decomp.h"
namespace fn_00138fd8 {
PS2X_DECOMP(0x138FD8, SetIdentityMatrix_138FD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    const uint32_t flags = g.ld32(m + 0xC) | 0x20003u;
    g.stf(m, 1.0f);
    g.stf(m + 0x30, 0.0f);
    g.st32(m + 0xC, flags);
    setReg(ctx, 3, flags);
    g.stf(m + 0x28, 1.0f);
    g.stf(m + 0x14, 1.0f);
    for (uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + o, 0.0f);
    ret(ctx, 0x20003u);
}
} // namespace fn_00138fd8

// ===== 0x139030 Spawn_139030 (was 00139030_Spawn_139030.cpp) =====
// 0x139030 Spawn_139030(obj): method 0xA8 of obj's vtable at +0x34 with (a stack buffer), then with the
// manager at *0x338668: r = func_165AB8 (0x165AB8)(manager, obj->+0x1A98, obj->+0xC, the buffer with +0 = 0x138F70,
// +4 = 0x138FD8 and +0x1C = obj, 0, 0), and when r->+0x20 is set func_165718 (0x165718)(manager, r->+0, 0) and
// func_165AF8 (0x165AF8)(manager, r->+0)
#include "ps2x_decomp.h"
namespace fn_00139030 {
PS2X_DECOMP(0x139030, Spawn_139030, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, frame.at(0)});
    const uint32_t mgr = g.ld32(0x338668u);
    g.st32(frame.at(4), 0x138FD8u);
    g.st32(frame.at(0x1C), obj);
    g.st32(frame.at(0), 0x138F70u);
    const uint32_t r = call(rdram, ctx, runtime, 0x165AB8u,
                            {mgr, g.ld32(obj + 0x1A98), g.ld32(obj + 0xC), frame.at(0), 0, 0});
    setReg(ctx, 2, g.ld32(r + 0x20));
    if (g.ld32(r + 0x20) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x165718u, {mgr, g.ld32(r), 0});
    call(rdram, ctx, runtime, 0x165AF8u, {mgr, g.ld32(r)});
    retVoid(ctx);
}
} // namespace fn_00139030

// ===== 0x1390E8 GetTable68E908ByField0 (was 001390e8_GetTable68E908ByField0.cpp) =====
// 0x1390E8 GetTable68E908ByField0(obj): the word of the table at 0x68E908 picked by *obj.
#include "ps2x_decomp.h"
namespace fn_001390e8 {
PS2X_DECOMP(0x1390E8, GetTable68E908ByField0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(0x68E908u + (g.ld32(obj) << 2)));
}
} // namespace fn_001390e8

// ===== 0x139108 GetTable68E9B8 (was 00139108_GetTable68E9B8.cpp) =====
// 0x139108 GetTable68E9B8(value): the index-th word of the table at 0x68E9B8.
#include "ps2x_decomp.h"
namespace fn_00139108 {
PS2X_DECOMP(0x139108, GetTable68E9B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(0x68E9B8u + (value << 2)));
}
} // namespace fn_00139108

// ===== 0x139120 GetTable68EA90 (was 00139120_GetTable68EA90.cpp) =====
// 0x139120 GetTable68EA90(i): word i of the table at 0x68EA90. (What the table holds isn't known yet.)
#include "ps2x_decomp.h"
namespace fn_00139120 {
PS2X_DECOMP(0x139120, GetTable68EA90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x68EA90u + arg(ctx, 0) * 4));
}
} // namespace fn_00139120

// ===== 0x139138 Lookup_139138 (was 00139138_Lookup_139138.cpp) =====
// 0x139138 Lookup_139138(p): with the word *p on the stack: r = func_1F48D0 (0x1F48D0)(*p), then
// func_1F4F58 (0x1F4F58)(r, 0x68E8D8, 0) and func_1F4D48 (0x1F4D48)(that, *0x68EA90, the stack word) while each is
// nonzero; *p = the stack word; returns 1 when the last one returned nonzero, else 0
#include "ps2x_decomp.h"
namespace fn_00139138 {
PS2X_DECOMP(0x139138, Lookup_139138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t key = g.ld32(0x68EA90u);
    g.st32(frame.at(0), g.ld32(p));
    uint32_t ok = 0;
    const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {g.ld32(p)});
    if (r != 0)
    {
        const uint32_t r2 = call(rdram, ctx, runtime, 0x1F4F58u, {r, 0x68E8D8u, 0});
        if (r2 != 0)
            ok = call(rdram, ctx, runtime, 0x1F4D48u, {r2, key, frame.at(0)}) != 0 ? 1u : 0u;
    }
    setReg(ctx, 3, g.ld32(frame.at(0)));
    g.st32(p, g.ld32(frame.at(0)));
    ret(ctx, ok);
}
} // namespace fn_00139138

// ===== 0x1391C0 LookupIndex_1391C0 (was 001391c0_LookupIndex_1391C0.cpp) =====
// 0x1391C0 LookupIndex_1391C0(name): with two stack words 0: r = func_1F48D0 (0x1F48D0)(name), then
// func_1F4F58 (0x1F4F58)(r, 0x68E8D8, 0) and func_1F4D48 (0x1F4D48)(that, *0x68EA90, &second word) while each is
// nonzero; returns the word of the table at 0x68E908 indexed by the second word (also stored to the first)
#include "ps2x_decomp.h"
namespace fn_001391c0 {
PS2X_DECOMP(0x1391C0, LookupIndex_1391C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t key = g.ld32(0x68EA90u);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(4), 0);
    const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {arg(ctx, 0)});
    if (r != 0)
    {
        const uint32_t r2 = call(rdram, ctx, runtime, 0x1F4F58u, {r, 0x68E8D8u, 0});
        if (r2 != 0)
            call(rdram, ctx, runtime, 0x1F4D48u, {r2, key, frame.at(4)});
    }
    g.st32(frame.at(0), g.ld32(frame.at(4)));
    setReg(ctx, 4, g.ld32(frame.at(4)));
    const uint32_t at = (g.ld32(frame.at(0)) << 2) + 0x68E908u;
    setReg(ctx, 3, at);
    ret(ctx, g.ld32(at));
}
} // namespace fn_001391c0

// ===== 0x139268 StaticInit_139268 (was 00139268_StaticInit_139268.cpp) =====
// 0x139268 StaticInit_139268(): eight globals 0x6B4758 .. 0x6B4790 set up with func_1FE690 (0x1FE690)(at,
// name, 0 or 0x68EB90 or 0x68EC60)
#include "ps2x_decomp.h"
namespace fn_00139268 {
PS2X_DECOMP(0x139268, StaticInit_139268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t table[8][3] = {
        {0x6B4758u, 0x68EB30u, 0}, {0x6B4760u, 0x68EB50u, 0}, {0x6B4768u, 0x68EB70u, 0x68EB90u},
        {0x6B4770u, 0x68EBA0u, 0x68EB90u}, {0x6B4778u, 0x68EBC0u, 0x68EB90u}, {0x6B4780u, 0x68EBE8u, 0x68EB90u},
        {0x6B4788u, 0x68EC10u, 0x68EB90u}, {0x6B4790u, 0x68EC38u, 0x68EC60u}};
    for (const auto &row : table)
        call(rdram, ctx, runtime, 0x1FE690u, {row[0], row[1], row[2]});
    retVoid(ctx);
}
} // namespace fn_00139268
