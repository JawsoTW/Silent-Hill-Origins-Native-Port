// Hand-written game functions 0x114718 to 0x11C150 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x114718 StopSounds_114718
//   0x1147C0 ReadSettings_1147C0
//   0x1149F0 FileStatics_1149F0
//   0x114A68 New114AB8_114A68
//   0x114AB8 Construct_114AB8
//   0x114B60 Destroy_114B60
//   0x114BF0 Blend_114BF0
//   0x114CB0 BothCall48_114CB0
//   0x114D30 BothCall70_114D30
//   0x114DB0 Call111A68_114DB0
//   0x114DD0 StaticConstructors_114DD0
//   0x114DF0 StaticDestructors_114DF0
//   0x114E10 Construct_114E10
//   0x115010 BuildEdgePlanes_115010
//   0x115360 PlaceOnSpline_115360
//   0x1158D0 SlideAlongPlane
//   0x115C08 SlideAgainstWalls_115C08
//   0x116230 InsideByFaces
//   0x1163D8 FollowTarget_1163D8
//   0x116A10 FollowRail_116A10
//   0x1172B0 GetAimDirection_1172B0
//   0x117448 PlaceFromBody_117448
//   0x1177D8 UpdateCamera_1177D8
//   0x118AB8 ReadSettings_118AB8
//   0x119038 FileStatics_119038
//   0x1190B0 Dot3
//   0x1190E0 New114E10_1190E0
//   0x119128 Destroy_119128
//   0x1191B0 SetFloat230_1191B0
//   0x1191B8 Call24EAA0Ex_1191B8
//   0x119248 CallVec3NormalizeEx_119248
//   0x1192E0 SnapCamera_1192E0
//   0x119480 HandleMessage_119480
//   0x1194D8 SaveVecEC
//   0x119510 MakeTarget_119510
//   0x1195E8 SizeForKind1E4
//   0x119620 SetTarget_119620
//   0x119748 StaticConstructors_119748
//   0x119768 StaticDestructors_119768
//   0x119788 UpdateFreeCamera_119788
//   0x119B88 ReadRecords_119B88
//   0x119D30 FileStatics_119D30
//   0x119DA8 New119DF0_119DA8
//   0x119DF0 Construct_119DF0
//   0x119E78 Destroy_119E78
//   0x119F68 ClearTwoOut_119F68
//   0x119F78 StaticConstructors_119F78
//   0x119F98 StaticDestructors_119F98
//   0x119FB8 ReadRecords_119FB8
//   0x11A0E8 BuildSplineTangents_11A0E8
//   0x11A530 BlendCameraShot_11A530
//   0x11AF38 ReadRecords_11AF38
//   0x11B0B8 HandleMessage_11B0B8
//   0x11B280 StopSounds_11B280
//   0x11B380 StartShot_11B380
//   0x11B768 StaticInit_11B768
//   0x11B848 New11B8E8_11B848
//   0x11B890 New11BAB0_11B890
//   0x11B8D8 HasField8C
//   0x11B8E8 Construct_11B8E8
//   0x11B9B0 Destroy_11B9B0
//   0x11BA70 SetOwnerIfId_11BA70
//   0x11BAB0 Construct_11BAB0
//   0x11BBC8 Destroy_11BBC8
//   0x11BC58 StaticConstructors_11BC58
//   0x11BC78 StaticDestructors_11BC78
//   0x11BC98 FollowTarget_11BC98
//   0x11BEF0 ReadRecords_11BEF0
//   0x11BFE0 FileStatics_11BFE0
//   0x11C058 New11C0A0_11C058
//   0x11C0A0 Construct_11C0A0
//   0x11C0E8 SetVtablesAndCall_11C0E8
//   0x11C118 GetFloats8C90
//   0x11C130 StaticConstructors_11C130
//   0x11C150 StaticDestructors_11C150

// ===== 0x114718 StopSounds_114718 (was 00114718_StopSounds_114718.cpp) =====
// 0x114718 StopSounds_114718(obj): obj->+0x50 = 1, then the sounds obj->+0xD0 and +0xD8 are stopped
// (func_1FF460 (0x1FF460) with {handle, &out}, unless a handle is the "none" handle *0x701A70 or its word +0 is 0),
// their out words (0 when not stopped) going to +0xE0 and +0xE4
#include "ps2x_decomp.h"
namespace fn_00114718 {
PS2X_DECOMP(0x114718, StopSounds_114718, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x50, 1);
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t handle = g.ld32(obj + 0xD0 + k * 8), out = frame.at(0x10 + k * 4);
        g.st32(out, 0);
        g.st32(frame.at(4), out);
        g.st32(frame.at(0), handle);
        if (handle != g.ld32(0x701A70u))
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
        g.st32(obj + 0xE0 + k * 4, g.ld32(out));
    }
    ret(ctx, g.ld32(frame.at(0x14)));
}
} // namespace fn_00114718

// ===== 0x1147C0 ReadSettings_1147C0 (was 001147c0_ReadSettings_1147C0.cpp) =====
// 0x1147C0 ReadSettings_1147C0(obj, x): func_111670 (0x111670)(obj, x); among the records func_1FC700 (0x1FC700)
// (&c, x, *0x701A68) finds, kind 1 copies the 0x40 bytes at (+0x40)->+0x10 to +0x90; among those of *0x6B4518: kind 0
// and 1 read a name (func_1FF380 (0x1FF380)(+0xD0 / +0xD8, r + 8, 0x68AB60)), kind 2 the float +0xE8 = r->+8, kind 3
// and 4 the flags +0xEC / +0xF4 = (r->+8 != 0); returns the cursor
#include "ps2x_decomp.h"
namespace fn_001147c0 {
PS2X_DECOMP(0x1147C0, ReadSettings_1147C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t first = frame.at(0), second = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        if (g.ld32(g.ld32(first) + 4) == 1)
        {
            const uint32_t from = g.ld32(obj + 0x40) + 0x10;
            for (uint32_t i = 0; i < 0x40; i += 4)
                g.st32(obj + 0x90 + i, g.ld32(from + i));
            setReg64(ctx, 6, g.ld64(from + 0x38)); // left in a2 by the 64-bit copy
        }
        const uint32_t r = g.ld32(first);
        g.st32(first, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {second, x, g.ld32(0x6B4518u)});
    if (g.ld32(g.ld32(second)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        const uint32_t r = g.ld32(second);
        switch (g.ld32(r + 4))
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xD0, r + 8, 0x68AB60u});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xD8, r + 8, 0x68AB60u});
            break;
        case 2:
            g.st32(obj + 0xE8, g.ld32(r + 8)); // lwc1 / swc1: the bits move unchanged
            ctx->f[0] = asFloat(g.ld32(r + 8));
            break;
        case 3:
            g.st32(obj + 0xEC, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        case 4:
            g.st32(obj + 0xF4, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        default:
            break;
        }
        const uint32_t cur = g.ld32(second);
        g.st32(second, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {second, 1});
    } while (g.ld32(g.ld32(second)) != 0);
    ret(ctx, g.ld32(second));
}
} // namespace fn_001147c0

// ===== 0x1149F0 FileStatics_1149F0 (was 001149f0_FileStatics_1149F0.cpp) =====
// 0x1149F0 FileStatics_1149F0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4518 = func_1FC9A8 (0x1FC9A8)(0x68AC40) and the
// pool
// at 0x6B4520 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68AC40, New114AB8_114A68 (0x114A68), 0x100));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_001149f0 {
PS2X_DECOMP(0x1149F0, FileStatics_1149F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4518u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68AC40u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4520u, 0x68AC40u, 0x114A68u, 0x100});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4520u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001149f0

// ===== 0x114A68 New114AB8_114A68 (was 00114a68_New114AB8_114A68.cpp) =====
// 0x114A68 New114AB8_114A68(owner): allocates 0x100 bytes (func_2023C0 (0x2023C0)(0x100, 2)),
// constructs it with func_114AB8 (0x114AB8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00114a68 {
PS2X_DECOMP(0x114A68, New114AB8_114A68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x100, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x114AB8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00114a68

// ===== 0x114AB8 Construct_114AB8 (was 00114ab8_Construct_114AB8.cpp) =====
// 0x114AB8 Construct_114AB8(obj, a1): a constructor: func_111890 (0x111890)(obj, a1, 1), vtables +0x34 =
// 0x68ABA8 and +0x3C = 0x68AB88, the members at +0xD0 and +0xD8 set up (func_1FEF98 (0x1FEF98)) and cleared
// (func_1FEFE0 (0x1FEFE0)(member, 0)), +0xEC = 1, +0xE8 = 1.0f, +0xF0, +0xF8, +0xFC = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00114ab8 {
PS2X_DECOMP(0x114AB8, Construct_114AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    g.st32(o + 0x34, 0x68ABA8u);
    g.st32(o + 0x3C, 0x68AB88u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xD0});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xD8});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0xD0, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0xD8, 0});
    ctx->f[0] = 1.0f;
    g.st32(o + 0xEC, 1);
    g.stf(o + 0xE8, 1.0f);
    g.st32(o + 0xF0, 0);
    g.st32(o + 0xF8, 0);
    g.st32(o + 0xFC, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00114ab8

// ===== 0x114B60 Destroy_114B60 (was 00114b60_Destroy_114B60.cpp) =====
// 0x114B60 Destroy_114B60(obj, flags): a destructor: vtables +0x3C = 0x68AB88 and +0x34 = 0x68ABA8,
// func_1FEB08 (0x1FEB08) on the members at +0xD0 and +0xD8, their destructors func_1FEFB0 (0x1FEFB0)(member, 2)
// (+0xD8 first), then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00114b60 {
PS2X_DECOMP(0x114B60, Destroy_114B60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68AB88u);
    g.st32(obj + 0x34, 0x68ABA8u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD0, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00114b60

// ===== 0x114BF0 Blend_114BF0 (was 00114bf0_Blend_114BF0.cpp) =====
// 0x114BF0 Blend_114BF0(obj, outA, outB): with both +0xE0 and +0xE4 set, the two pairs of floats their method
// +0x34/+0x50 gives (from +0xE4 first, then +0xE0) are mixed by the float *0x338318: *outA = a0 + (b0 - a0) * t,
// *outB = a1
// + (b1 - a1) * t; returns 0x340000 (the code leaves it in v0), else +0xE0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00114bf0 {
PS2X_DECOMP(0x114BF0, Blend_114BF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), outA = arg(ctx, 1), outB = arg(ctx, 2);
    const Frame frame(ctx, 0x50);
    const uint32_t a = frame.at(0), b = frame.at(8);
    if (g.ld32(obj + 0xE0) == 0 || g.ld32(obj + 0xE4) == 0)
    {
        ret(ctx, g.ld32(obj + 0xE0));
        return;
    }
    {
        const uint32_t from = g.ld32(obj + 0xE4);
        const uint32_t vtable = g.ld32(from + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x50));
        const uint32_t method = g.ld32(vtable + 0x54);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {from + delta, a, a + 4, from});
    }
    {
        const uint32_t to = g.ld32(obj + 0xE0);
        const uint32_t vtable = g.ld32(to + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x50));
        const uint32_t method = g.ld32(vtable + 0x54);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {to + delta, b, b + 4, to});
    }
    ctx->f[4] = g.ldf(a);
    ctx->f[0] = g.ldf(b);
    ctx->f[2] = g.ldf(0x338318u);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[4]);
    ctx->f[3] = g.ldf(a + 4);
    ctx->f[1] = g.ldf(b + 4);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[2]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[3]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[4]);
    g.stf(outA, ctx->f[0]);
    ctx->f[2] = g.ldf(0x338318u);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[3]);
    g.stf(outB, ctx->f[1]);
    ret(ctx, 0x340000u);
}
} // namespace fn_00114bf0

// ===== 0x114CB0 BothCall48_114CB0 (was 00114cb0_BothCall48_114CB0.cpp) =====
// 0x114CB0 BothCall48_114CB0(obj, x, f): when both obj->+0xE0 and obj->+0xE4 are set: method 0x48 of each (vtable at
// +0x34) with (x, f, the object)
#include "ps2x_decomp.h"
namespace fn_00114cb0 {
PS2X_DECOMP(0x114CB0, BothCall48_114CB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const float f = ctx->f[12];
    const uint32_t a = g.ld32(obj + 0xE0);
    if (a == 0 || g.ld32(obj + 0xE4) == 0)
    {
        if (a != 0)
            setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(a + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x48));
    const uint32_t method = g.ld32(vtable + 0x4C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {a + delta, x, a});
    const uint32_t b = g.ld32(obj + 0xE4);
    ctx->f[12] = f;
    const uint32_t vtable2 = g.ld32(b + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x48));
    const uint32_t method2 = g.ld32(vtable2 + 0x4C);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {b + delta2, x, b});
    retVoid(ctx);
}
} // namespace fn_00114cb0

// ===== 0x114D30 BothCall70_114D30 (was 00114d30_BothCall70_114D30.cpp) =====
// 0x114D30 BothCall70_114D30(obj, x, f): when both obj->+0xE0 and obj->+0xE4 are set: method 0x70 of each (vtable at
// +0x34) with (x, f, the object)
#include "ps2x_decomp.h"
namespace fn_00114d30 {
PS2X_DECOMP(0x114D30, BothCall70_114D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const float f = ctx->f[12];
    const uint32_t a = g.ld32(obj + 0xE0);
    if (a == 0 || g.ld32(obj + 0xE4) == 0)
    {
        if (a != 0)
            setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(a + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
    const uint32_t method = g.ld32(vtable + 0x74);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {a + delta, x, a});
    const uint32_t b = g.ld32(obj + 0xE4);
    ctx->f[12] = f;
    const uint32_t vtable2 = g.ld32(b + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x70));
    const uint32_t method2 = g.ld32(vtable2 + 0x74);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {b + delta2, x, b});
    retVoid(ctx);
}
} // namespace fn_00114d30

// ===== 0x114DB0 Call111A68_114DB0 (was 00114db0_Call111A68_114DB0.cpp) =====
// 0x114DB0 Call111A68_114DB0(a0, a1, a2, a3): func_111A68 (0x111A68) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00114db0 {
PS2X_DECOMP(0x114DB0, Call111A68_114DB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x111A68u);
    retVoid(ctx);
}
} // namespace fn_00114db0

// ===== 0x114DD0 StaticConstructors_114DD0 (was 00114dd0_StaticConstructors_114DD0.cpp) =====
// 0x114DD0 StaticConstructors_114DD0(): runs the static constructors of one source file: func_1149F0 (0x1149F0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00114dd0 {
PS2X_DECOMP(0x114DD0, StaticConstructors_114DD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1149F0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00114dd0

// ===== 0x114DF0 StaticDestructors_114DF0 (was 00114df0_StaticDestructors_114DF0.cpp) =====
// 0x114DF0 StaticDestructors_114DF0(): runs the static destructors of one source file: func_1149F0 (0x1149F0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00114df0 {
PS2X_DECOMP(0x114DF0, StaticDestructors_114DF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1149F0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00114df0

// ===== 0x114E10 Construct_114E10 (was 00114e10_Construct_114E10.cpp) =====
// 0x114E10 Construct_114E10(cam, parent): the base constructor func_111890 (0x111890)(cam, parent, 1), the
// vtables 0x68AD50 / 0x68AD30, func_196978 (0x196978)(+0xA8) and func_1191B0 (0x1191B0)(cam, 0). With a setting block
// for parent (func_1FE2A8 (0x1FE2A8), func_2018F0 (0x2018F0)(.., &name, 0, 0)) the name is compared (the string
// compare
// at *0x7310B0) with "0x68AC60" (mode 1: func_1969E8 (0x1969E8)(+0xA8, parent), func_115010 (0x115010)) and
// "0x68AC70"
// (mode 2, +0x22C = block +0x18); in mode 0 func_119248 (0x119248). Then the default view settings. Returns cam.
#include "ps2x_decomp.h"
namespace fn_00114e10 {
PS2X_DECOMP(0x114E10, Construct_114E10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), parent = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t name = frame.at(0);
    call(rdram, ctx, runtime, 0x111890u, {cam, parent, 1});
    g.st32(cam + 0x34, 0x68AD50u);
    g.st32(cam + 0x3C, 0x68AD30u);
    call(rdram, ctx, runtime, 0x196978u, {cam + 0xA8});
    ctx->f[12] = 0.0f;
    g.st32(cam + 0x1E4, 0);
    g.st32(cam + 0x208, 0);
    call(rdram, ctx, runtime, 0x1191B0u, {cam});
    g.st32(cam + 0x20C, 1);
    g.st32(cam + 0x2B4, 0);
    const uint32_t settings = call(rdram, ctx, runtime, 0x1FE2A8u, {parent});
    setReg(ctx, 5, name); // a1: set in the branch's delay slot
    const uint32_t block = settings != 0 ? call(rdram, ctx, runtime, 0x2018F0u, {settings, name, 0, 0}) : 0;
    if (block != 0)
    {
        const uint32_t strcmp = 0x73108Cu + 0x24;
        if (call(rdram, ctx, runtime, g.ld32(strcmp), {0x68AC60u, g.ld32(name)}) == 0)
        {
            g.st32(cam + 0x1E4, 1);
            call(rdram, ctx, runtime, 0x1969E8u, {cam + 0xA8, parent});
            call(rdram, ctx, runtime, 0x115010u, {cam});
        }
        if (call(rdram, ctx, runtime, g.ld32(strcmp), {0x68AC70u, g.ld32(name)}) == 0)
        {
            g.st32(cam + 0x1E4, 2);
            g.st32(cam + 0x22C, g.ld32(block + 0x18));
        }
    }
    if (g.ld32(cam + 0x1E4) == 0)
        call(rdram, ctx, runtime, 0x119248u, {cam});
    ctx->f[8] = 1.0f;
    ctx->f[9] = 1.5f;
    ctx->f[0] = 10.0f;
    ctx->f[1] = 20.0f;
    ctx->f[2] = 15.0f;
    ctx->f[3] = 0.5f;
    ctx->f[4] = 0.75f;
    ctx->f[5] = 4.0f;
    ctx->f[6] = asFloat(0x3E860A92u); // 15 degrees in radians
    ctx->f[7] = 36.0f;
    g.stf(cam + 0x1D0, ctx->f[0]);
    g.stf(cam + 0x1D4, ctx->f[1]);
    g.stf(cam + 0x1D8, ctx->f[2]);
    g.stf(cam + 0x9C, ctx->f[8]);
    g.stf(cam + 0xA4, ctx->f[3]);
    g.stf(cam + 0x290, ctx->f[4]);
    g.stf(cam + 0x29C, ctx->f[5]);
    g.stf(cam + 0x2AC, ctx->f[9]);
    g.stf(cam + 0x2A8, ctx->f[6]);
    g.st32(cam + 0x2B0, 1);
    g.stf(cam + 0x2BC, ctx->f[7]);
    g.st32(cam + 0xF8, 0);
    g.st32(cam + 0xFC, 0);
    g.stf(cam + 0x100, ctx->f[8]);
    g.st32(cam + 0x10C, 0);
    g.st32(cam + 0x1DC, 0);
    g.st32(cam + 0x1E0, 0);
    g.st32(cam + 0xA0, 1);
    for (uint32_t at = 0x280; at < 0x290; at += 4)
        g.st32(cam + at, 0);
    g.stf(cam + 0x2A0, ctx->f[9]);
    g.st32(cam + 0x2A4, 1);
    g.st32(cam + 0x2B8, 0);
    setReg(ctx, 3, 1);
    ret(ctx, cam);
}
} // namespace fn_00114e10

// ===== 0x115010 BuildEdgePlanes_115010 (was 00115010_BuildEdgePlanes_115010.cpp) =====
// 0x115010 BuildEdgePlanes_115010(area): builds the edge planes of the area's polygon (GetField0_196A80
// (0x196A80)(+0xA8): a count, then points of 12 bytes). +0x204 = the count, +0x208 = room for one 0x3C-byte plane
// each
// (func_202490 (0x202490)), the floor normal +0x1E8 = (0, 1, 0). Every point is flattened to the mean height (kept
// negated
// in +0x200). For each edge (point i to the next) the plane holds the edge's direction (+0x10, Vec3Normalize_24EA20
// (0x24EA20)), the two ends (+0x24, +0x30) and their distances along it (+0x1C, +0x20), and the edge's outward normal
// (edge x floor normal, normalised, at +0) with its distance (+0xC = -normal . start).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00115010 {
PS2X_DECOMP(0x115010, BuildEdgePlanes_115010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t area = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t edge = frame.at(0x10), side = frame.at(0x20);
    const uint32_t poly = call(rdram, ctx, runtime, 0x196A80u, {area + 0xA8});
    const int32_t n = static_cast<int32_t>(g.ld32(poly));
    g.st32(area + 0x204, static_cast<uint32_t>(n));
    const uint32_t planes = call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) * 0x3C, 2});
    const float zero = 0.0f, one = 1.0f;
    g.st32(frame.at(0), 0);
    g.stf(area + 0x1EC, one);
    g.st32(area + 0x208, planes);
    g.st32(frame.at(4), 0);
    g.st32(frame.at(8), 0);
    g.stf(area + 0x1F0, zero);
    g.stf(area + 0x1E8, zero);
    float sum = zero;
    for (int32_t i = 0; i < n; ++i)
        sum = FPU_ADD_S(sum, g.ldf(g.ld32(poly + 4) + 4 + 0xC * i));
    const float count = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(area + 0x204)));
    if (count == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    ctx->f[0] = FPU_DIV_S(FPU_NEG_S(sum), count);
    g.stf(area + 0x200, ctx->f[0]);
    uint32_t v0 = g.ld32(area + 0x204);
    if (static_cast<int32_t>(v0) > 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(area + 0x204)); ++i)
        {
            ctx->f[0] = FPU_NEG_S(g.ldf(area + 0x200));
            g.stf(g.ld32(poly + 4) + 0xC * i + 4, ctx->f[0]);
        }
        v0 = 0;
    }
    auto dot = [&](uint32_t a, uint32_t b) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(a), g.ldf(b)), FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4))),
                         FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(area + 0x204)); ++i)
    {
        const int32_t count2 = static_cast<int32_t>(g.ld32(area + 0x204));
        const int32_t next = (i + 1) % count2;
        const uint32_t points = g.ld32(poly + 4);
        const uint32_t from = points + 0xC * i, to = points + 0xC * next;
        for (uint32_t k = 0; k < 0xC; k += 4)
            g.stf(edge + k, FPU_SUB_S(g.ldf(to + k), g.ldf(from + k)));
        const uint32_t plane = g.ld32(area + 0x208) + 0x3C * i;
        call(rdram, ctx, runtime, 0x24EA20u, {plane + 0x10, edge});
        for (uint32_t k = 0; k < 0xC; k += 4)
            g.st32(plane + 0x24 + k, g.ld32(g.ld32(poly + 4) + 0xC * i + k));
        const int32_t edgeCount = static_cast<int32_t>(g.ld32(area + 0x204));
        const int32_t end = (i + 1 + edgeCount) % edgeCount;
        for (uint32_t k = 0; k < 0xC; k += 4)
            g.st32(plane + 0x30 + k, g.ld32(g.ld32(poly + 4) + 0xC * end + k));
        g.stf(plane + 0x1C, dot(plane + 0x10, plane + 0x24));
        g.stf(plane + 0x20, dot(plane + 0x10, plane + 0x30));
        // edge x floor normal, each part as the game works it out
        const float ex = g.ldf(edge), ey = g.ldf(edge + 4), ez = g.ldf(edge + 8);
        const float nx = g.ldf(area + 0x1E8), ny = g.ldf(area + 0x1EC), nz = g.ldf(area + 0x1F0);
        g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(ey, nz), FPU_MUL_S(ez, ny)));
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ex, ny), FPU_MUL_S(ey, nx)));
        g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(ez, nx), FPU_MUL_S(ex, nz)));
        setReg(ctx, 6, g.ld32(poly + 4)); // a2: the points, left from the copy
        call(rdram, ctx, runtime, 0x24EA20u, {plane, side});
        const uint32_t start = g.ld32(poly + 4) + 0xC * i;
        const float px = FPU_MUL_S(g.ldf(plane), g.ldf(start)), py = FPU_MUL_S(g.ldf(plane + 4), g.ldf(start + 4));
        ctx->f[0] = FPU_MUL_S(g.ldf(plane + 8), g.ldf(start + 8));
        g.stf(plane + 0xC, FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(px, py), ctx->f[0])));
        v0 = 0;
    }
    ret(ctx, v0);
}
} // namespace fn_00115010

// ===== 0x115360 PlaceOnSpline_115360 (was 00115360_PlaceOnSpline_115360.cpp) =====
// 0x115360 PlaceOnSpline_115360(cam, from, target, side): places the spline camera: walks its spline (+0x22C) from t
// = 0
// to 1 in steps of 1 / ((segments + 1) * 15) (ModeOffset_2860B8 (0x2860B8), the count also kept at +0x108), taking
// the
// point (0x2859C0, kind 0xA) whose distance to target (Vec3Length_24EAA0 (0x24EAA0)) is closest to the distance at
// +0x90;
// points behind the target as seen from "from" (with side = 0), or (with a side) points on the far side of where the
// spline
// runs, count 100 worse. The path length walked is added up at +0x234 and the best t kept at +0x230. Then two updates
// (0x116A10 on +0xD4, +0x1F4) run with +0x21C at 4x and 2x (+0x258 held at 0 meanwhile), and +0x104 tells whether the
// point at +0x210 is ahead of the camera's point along +0xF8. Returns that (and f0 = +0x100).PS2RECOMP-QUIRK: the
// compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00115360 {
PS2X_DECOMP(0x115360, PlaceOnSpline_115360, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), from = arg(ctx, 1), target = arg(ctx, 2), side = arg(ctx, 3);
    const Frame frame(ctx, 0x120);
    const uint32_t dir = frame.at(0), prev = frame.at(0x10), point = frame.at(0x20), tangent = frame.at(0x30);
    const uint32_t delta = frame.at(0x40), unit = frame.at(0x50), along = frame.at(0x60);
    const int32_t segments = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2860B8u, {g.ld32(cam + 0x22C)}));
    g.st32(cam + 0x108, static_cast<uint32_t>(segments));
    const float steps = FPU_MUL_S(FPU_ADD_S(FPU_CVT_S_W(segments), 1.0f), 15.0f);
    if (steps == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float step = FPU_DIV_S(1.0f, steps);
    // the way from "from" to the target, and the plane through the target across it
    g.stf(dir + 0, FPU_SUB_S(g.ldf(from + 0), g.ldf(target + 0)));
    g.stf(dir + 4, FPU_SUB_S(g.ldf(from + 4), g.ldf(target + 4)));
    g.stf(dir + 8, FPU_SUB_S(g.ldf(from + 8), g.ldf(target + 8)));
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const float tx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(target + 0));
    const float ty = FPU_MUL_S(g.ldf(dir + 4), g.ldf(target + 4));
    const float tz = FPU_MUL_S(g.ldf(dir + 8), g.ldf(target + 8));
    g.stf(cam + 0x234, 0.0f);
    g.stf(prev + 8, 0.0f);
    g.stf(prev + 4, 0.0f);
    g.stf(prev + 0, 0.0f);
    const float planeD = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(tx, ty), tz));
    const float kNudge = asFloat(0x3A83126Fu), kWorse = 100.0f;
    float best = asFloat(0x47C34F80u), bestT = 0.0f;
    const uint32_t spline = cam + 0x22C;
    float t = 0.0f;
    do
    {
        float at = t;
        if (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
            at = 0.0f;
        if (setCC(ctx, FPU_C_LT_S(1.0f, at)))
            at = 1.0f;
        ctx->f[12] = at;
        call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(spline), 0xA, point, 0});
        // which way the spline runs here
        if (setCC(ctx, FPU_C_LT_S(at, asFloat(0x3F666666u))))
        {
            ctx->f[12] = FPU_ADD_S(at, kNudge);
            call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(spline), 0xA, tangent, 0});
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tangent + o, FPU_SUB_S(g.ldf(tangent + o), g.ldf(point + o)));
        }
        else
        {
            ctx->f[12] = FPU_SUB_S(at, kNudge);
            call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(spline), 0xA, tangent, 0});
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tangent + o, FPU_SUB_S(g.ldf(point + o), g.ldf(tangent + o)));
        }
        call(rdram, ctx, runtime, 0x24EA20u, {tangent, tangent});
        if (setCC(ctx, FPU_C_LT_S(0.0f, t)))
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(delta + o, FPU_SUB_S(g.ldf(point + o), g.ldf(prev + o)));
            call(rdram, ctx, runtime, 0x24EAA0u, {delta});
            g.stf(cam + 0x234, FPU_ADD_S(g.ldf(cam + 0x234), ctx->f[0]));
        }
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(prev + o, g.ld32(point + o));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(delta + o, FPU_SUB_S(g.ldf(point + o), g.ldf(target + o)));
        call(rdram, ctx, runtime, 0x24EAA0u, {delta});
        float miss = FPU_SUB_S(ctx->f[0], g.ldf(cam + 0x90));
        if (setCC(ctx, FPU_C_LT_S(miss, 0.0f)))
            miss = FPU_NEG_S(miss);
        bool wrongSide;
        if (side == 0)
        {
            // behind the target, seen from "from"
            const float px = FPU_MUL_S(g.ldf(dir + 0), g.ldf(point + 0));
            const float py = FPU_MUL_S(g.ldf(dir + 4), g.ldf(point + 4));
            const float pz = FPU_MUL_S(g.ldf(dir + 8), g.ldf(point + 8));
            wrongSide = setCC(ctx, FPU_C_LT_S(FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(px, py), pz), planeD), 0.0f));
        }
        else
        {
            // the spline's direction turned toward the side; the target on its far side
            call(rdram, ctx, runtime, 0x24EA20u, {unit, delta});
            const float kx = g.ldf(tangent + 0), ky = g.ldf(tangent + 4), kz = g.ldf(tangent + 8);
            const float sx = FPU_MUL_S(g.ldf(side + 0), kx), sy = FPU_MUL_S(g.ldf(side + 4), ky);
            const float sz = FPU_MUL_S(g.ldf(side + 8), kz);
            if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(FPU_ADD_S(sx, sy), sz))))
            {
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(along + o, g.ld32(tangent + o));
            }
            else
            {
                g.stf(along + 0, FPU_NEG_S(kx));
                g.stf(along + 4, FPU_NEG_S(ky));
                g.stf(along + 8, FPU_NEG_S(kz));
            }
            const float ax = FPU_MUL_S(g.ldf(delta + 0), g.ldf(along + 0));
            const float ay = FPU_MUL_S(g.ldf(delta + 4), g.ldf(along + 4));
            const float az = FPU_MUL_S(g.ldf(delta + 8), g.ldf(along + 8));
            wrongSide = setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(FPU_ADD_S(ax, ay), az)));
        }
        if (wrongSide)
            miss = FPU_ADD_S(miss, kWorse);
        if (setCC(ctx, FPU_C_LT_S(miss, best)))
        {
            best = miss;
            bestT = t;
        }
        t = FPU_ADD_S(t, step);
    } while (setCC(ctx, FPU_C_LT_S(t, 1.0f)));
    // two updates at 4x and 2x the rate, with +0x258 held at 0
    const float rate = g.ldf(cam + 0x21C);
    const uint32_t held = g.ld32(cam + 0x258);
    g.stf(cam + 0x230, bestT);
    g.st32(cam + 0x258, 0);
    g.stf(cam + 0x21C, FPU_MUL_S(rate, 4.0f));
    call(rdram, ctx, runtime, 0x116A10u, {cam, cam + 0xD4, cam + 0x1F4});
    g.stf(cam + 0x21C, FPU_ADD_S(rate, rate));
    call(rdram, ctx, runtime, 0x116A10u, {cam, cam + 0xD4, cam + 0x1F4});
    g.stf(cam + 0x21C, rate);
    // is the point at +0x210 ahead along +0xF8?
    float at = g.ldf(cam + 0x230);
    if (setCC(ctx, FPU_C_LT_S(at, 0.0f)))
        at = 0.0f;
    if (setCC(ctx, FPU_C_LT_S(1.0f, at)))
        at = 1.0f;
    ctx->f[12] = at;
    call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(cam + 0x22C), 0xA, point, 0});
    const float dx = FPU_SUB_S(g.ldf(cam + 0x210), g.ldf(point + 0));
    const float dy = FPU_SUB_S(g.ldf(cam + 0x214), g.ldf(point + 4));
    const float dz = FPU_SUB_S(g.ldf(cam + 0x218), g.ldf(point + 8));
    g.stf(delta + 0, dx);
    g.stf(delta + 4, dy);
    g.stf(delta + 8, dz);
    const float fx = FPU_MUL_S(dx, g.ldf(cam + 0xF8)), fy = FPU_MUL_S(dy, g.ldf(cam + 0xFC));
    const float fz = FPU_MUL_S(dz, g.ldf(cam + 0x100));
    const uint32_t ahead = setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(FPU_ADD_S(fx, fy), fz))) ? 1u : 0u;
    g.st32(cam + 0x258, held);
    g.st32(cam + 0x104, ahead);
    ctx->f[0] = g.ldf(cam + 0x100); // f0: left
    ret(ctx, ahead);
}
} // namespace fn_00115360

// ===== 0x1158D0 SlideAlongPlane (was 001158d0_SlideAlongPlane.cpp) =====
// 0x1158D0 SlideAlongPlane(obj, pos, prev): keeps a sphere moving from prev to pos off the plane obj->+0x1E8
// (normal, distance +0x200): both points are dropped onto the plane; when obj->+0x224 (the most it may push) is over
// 0 and the old point was less than obj->+0x220 in front, the push obj->+0x1DC = the shortfall (at most that) moves
// both out; the move pos - prev, made flat on the plane and unit length (Vec3Normalize (0x24EA20)), is then taken
// sqrt(max(obj->+0x90^2 - height^2, 0.1)) from the dropped old point, and that goes to pos; returns the game's
// leftovers (f0 = the new y)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001158d0 {
PS2X_DECOMP(0x1158D0, SlideAlongPlane, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1), prev = arg(ctx, 2);
    const Frame frame(ctx, 0x90);
    const uint32_t move = frame.at(0), from = frame.at(0x10), to = frame.at(0x20), dir = frame.at(0x40);
    const float nx = g.ldf(obj + 0x1E8), ny = g.ldf(obj + 0x1EC), nz = g.ldf(obj + 0x1F0), dist = g.ldf(obj + 0x200);
    const float px = g.ldf(pos + 0), py = g.ldf(pos + 4), pz = g.ldf(pos + 8);
    const float qx = g.ldf(prev + 0), qy = g.ldf(prev + 4), qz = g.ldf(prev + 8);
    g.stf(move + 4, FPU_SUB_S(py, qy));
    g.stf(move + 8, FPU_SUB_S(pz, qz));
    g.stf(move + 0, FPU_SUB_S(px, qx));
    g.stu64(from, g.ldu64(prev));
    g.st32(from + 8, g.ld32(prev + 8));
    g.stu64(to, g.ldu64(pos));
    g.st32(to + 8, g.ld32(pos + 8));
    // drop both points onto the plane
    auto height = [&](float x, float y, float z) {
        return FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, x), FPU_MUL_S(ny, y)), FPU_MUL_S(nz, z)), dist);
    };
    auto addTo = [&](uint32_t at, float x, float y, float z) {
        const float ax = FPU_ADD_S(g.ldf(at + 0), x), ay = FPU_ADD_S(g.ldf(at + 4), y), az = FPU_ADD_S(g.ldf(at + 8), z);
        g.stf(at + 0, ax);
        g.stf(at + 4, ay);
        g.stf(at + 8, az);
        return ay;
    };
    {
        const float h = FPU_NEG_S(height(px, py, pz));
        addTo(to, FPU_MUL_S(nx, h), FPU_MUL_S(ny, h), FPU_MUL_S(nz, h));
    }
    float up = FPU_NEG_S(height(qx, qy, qz));
    addTo(from, FPU_MUL_S(nx, up), FPU_MUL_S(ny, up), FPU_MUL_S(nz, up));
    g.stu64(frame.at(0x30), g.ldu64(to));
    g.st32(frame.at(0x38), g.ld32(to + 8));
    const float most = g.ldf(obj + 0x224);
    const float reach = g.ldf(obj + 0x220);
    if (!setCC(ctx, FPU_C_LT_S(0.0f, most)) || !setCC(ctx, FPU_C_LT_S(up, reach)))
        g.stf(obj + 0x1DC, 0.0f);
    else
    {
        const float push = FPU_SUB_S(reach, up);
        g.stf(obj + 0x1DC, push);
        if (setCC(ctx, FPU_C_LT_S(most, push)))
            g.stf(obj + 0x1DC, most);
        const float k = g.ldf(obj + 0x1DC);
        up = FPU_ADD_S(up, k);
        const float ox = FPU_MUL_S(g.ldf(obj + 0x1E8), k), oy = FPU_MUL_S(g.ldf(obj + 0x1EC), k);
        const float oz = FPU_MUL_S(g.ldf(obj + 0x1F0), k);
        addTo(to, ox, oy, oz);
        addTo(from, ox, oy, oz);
    }
    if (setCC(ctx, FPU_C_LT_S(up, 0.0f)))
        up = FPU_NEG_S(up);
    // the move, made flat on the plane
    g.stu64(dir, g.ldu64(move));
    g.st32(dir + 8, g.ld32(move + 8));
    {
        const float ax = g.ldf(obj + 0x1E8), mx = g.ldf(dir + 0), ay = g.ldf(obj + 0x1EC), my = g.ldf(dir + 4);
        const float az = g.ldf(obj + 0x1F0), mz = g.ldf(dir + 8);
        const float along = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ax, mx), FPU_MUL_S(ay, my)), FPU_MUL_S(az, mz)));
        g.stf(dir + 8, FPU_ADD_S(mz, FPU_MUL_S(az, along)));
        g.stf(dir + 0, FPU_ADD_S(mx, FPU_MUL_S(ax, along)));
        g.stf(dir + 4, FPU_ADD_S(my, FPU_MUL_S(ay, along)));
    }
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const float r = g.ldf(obj + 0x90);
    ctx->f[12] = FPU_SUB_S(FPU_MUL_S(r, r), FPU_MUL_S(up, up));
    if (setCC(ctx, FPU_C_LT_S(ctx->f[12], asFloat(0x3DCCCCCDu))))
        ctx->f[12] = asFloat(0x3DCCCCCDu);
    ctx->f[0] = FPU_SQRT_S(ctx->f[12]);
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[0])))
        call(rdram, ctx, runtime, 0x26D4B8u);
    const float s = ctx->f[0];
    const float sx = FPU_MUL_S(g.ldf(dir + 0), s), sy = FPU_MUL_S(g.ldf(dir + 4), s), sz = FPU_MUL_S(g.ldf(dir + 8), s);
    ctx->f[0] = addTo(from, sx, sy, sz);
    setReg64(ctx, 2, g.ldu64(from));
    g.stu64(pos, g.ldu64(from));
    g.st32(pos + 8, g.ld32(from + 8));
    retVoid(ctx);
}
} // namespace fn_001158d0

// ===== 0x115C08 SlideAgainstWalls_115C08 (was 00115c08_SlideAgainstWalls_115C08.cpp) =====
// 0x115C08 SlideAgainstWalls_115C08(cam, pos, target, want, ring): moves the camera position pos toward want on the
// flat
// (x, z) against the walls (+0x204 planes at +0x208, 0x3C apart: normal, distance, then an edge direction with its
// range +0x1C..+0x20), at most 4 times: the nearest wall crossed on the way (along the move, 1e-5 in front, the
// crossing
// inside the wall's range) stops the move just short of it (0.01 back along the way), and what is left slides along
// the
// wall (the part into it taken away) while it still heads the same way as the first move. With ring set it also stops
// once the distance to target is inside +0x8C..+0x90 (Vec3Length_24EAA0 (0x24EAA0), Vec3Normalize_24EA20 (0x24EA20)).
// pos gets where it ends up.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never
// ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00115c08 {
PS2X_DECOMP(0x115C08, SlideAgainstWalls_115C08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), pos = arg(ctx, 1), target = arg(ctx, 2), want = arg(ctx, 3), ring = arg(ctx, 4);
    const Frame frame(ctx, 0x100);
    const uint32_t unit = frame.at(0), move = frame.at(0x10), toTarget = frame.at(0x20), first = frame.at(0x30);
    const uint32_t at = frame.at(0x40), best = frame.at(0x50), tmp = frame.at(0x60), off = frame.at(0x70);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    // the flat move
    g.stf(move + 0, FPU_SUB_S(g.ldf(want + 0), g.ldf(pos + 0)));
    g.stf(move + 8, FPU_SUB_S(g.ldf(want + 8), g.ldf(pos + 8)));
    g.stf(toTarget + 0, FPU_SUB_S(g.ldf(want + 0), g.ldf(target + 0)));
    g.stf(toTarget + 8, FPU_SUB_S(g.ldf(want + 8), g.ldf(target + 8)));
    g.st32(move + 4, 0);
    g.st32(toTarget + 4, 0);
    copy3(first, move);
    const float mx = g.ldf(move + 0), my = g.ldf(move + 4), mz = g.ldf(move + 8);
    const float lenSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(mx, mx), FPU_MUL_S(my, my)), FPU_MUL_S(mz, mz));
    float left; // how far is still to go
    if (setCC(ctx, FPU_C_LT_S(lenSq, asFloat(0x00800000u))))
    {
        g.st32(unit + 8, 0);
        g.st32(unit + 4, 0);
        g.st32(unit + 0, 0);
        left = g.ldf(unit + 8);
    }
    else
    {
        call(rdram, ctx, runtime, 0x24EA20u, {unit, move});
        left = ctx->f[0];
    }
    copy3(at, pos);
    if (setCC(ctx, FPU_C_LT_S(left, asFloat(0x3C23D70Au))))
        left = 0.0f;
    else
    {
        setReg64(ctx, 6, g.ld64(pos)); // a2 / a3: left by the copy
        setReg(ctx, 7, g.ld32(pos + 8));
        call(rdram, ctx, runtime, 0x24EA20u, {unit, move}); // its answer is not used
    }
    ctx->f[0] = 1.0f; // f0: left
    float before = FPU_ADD_S(left, 1.0f);
    bool going = setCC(ctx, FPU_C_LT_S(0.0f, left)) && setCC(ctx, FPU_C_LT_S(left, before));
    bool stop = false;
    for (int32_t tries = 4; going;)
    {
        --tries;
        g.stf(best + 8, 0.0f);
        before = left;
        g.stf(best + 4, 0.0f);
        g.stf(best + 0, 0.0f);
        // the nearest wall crossed
        uint32_t wall = 0;
        float nearest = asFloat(0x3F800001u);
        uint32_t plane = g.ld32(cam + 0x208);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cam + 0x204)); ++i, plane += 0x3C)
        {
            const float nx = g.ldf(plane + 0), ny = g.ldf(plane + 4), nz = g.ldf(plane + 8);
            const float ix = FPU_MUL_S(nx, g.ldf(move + 0)), iy = FPU_MUL_S(ny, g.ldf(move + 4));
            const float iz = FPU_MUL_S(nz, g.ldf(move + 8));
            const float into = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(ix, iy), iz));
            const float px = FPU_MUL_S(nx, g.ldf(at + 0)), py = FPU_MUL_S(ny, g.ldf(at + 4));
            const float pz = FPU_MUL_S(nz, g.ldf(at + 8));
            const float side = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(px, py), pz), g.ldf(plane + 0xC));
            if (!setCC(ctx, FPU_C_LT_S(asFloat(0x3727C5ACu), into)) || !setCC(ctx, FPU_C_LT_S(0.0f, side)))
                continue;
            const float t = FPU_DIV_S(side, into);
            if (!setCC(ctx, FPU_C_LT_S(t, nearest)))
                continue;
            copy3(tmp, at);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_ADD_S(g.ldf(tmp + o), FPU_MUL_S(g.ldf(move + o), t)));
            const float ex = FPU_MUL_S(g.ldf(plane + 0x10), g.ldf(tmp + 0));
            const float ey = FPU_MUL_S(g.ldf(plane + 0x14), g.ldf(tmp + 4));
            const float ez = FPU_MUL_S(g.ldf(plane + 0x18), g.ldf(tmp + 8));
            const float along = FPU_ADD_S(FPU_ADD_S(ex, ey), ez);
            const float lo = g.ldf(plane + 0x1C);
            if (!setCC(ctx, FPU_C_LE_S(lo, along)) || !setCC(ctx, FPU_C_LE_S(along, g.ldf(plane + 0x20))))
                continue;
            copy3(best, tmp);
            nearest = t;
            wall = plane;
        }
        if (wall == 0)
        {
            // nothing in the way
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(at + o, FPU_ADD_S(g.ldf(at + o), g.ldf(move + o)));
            ctx->f[0] = g.ldf(at + 0);
        }
        else
        {
            // stop just short of the wall
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_SUB_S(g.ldf(best + o), g.ldf(at + o)));
            copy3(at, best);
            const float ux = g.ldf(unit + 0), uy = g.ldf(unit + 4), uz = g.ldf(unit + 8);
            const float dx = FPU_MUL_S(ux, g.ldf(wall + 0)), dy = FPU_MUL_S(uy, g.ldf(wall + 4));
            const float dz = FPU_MUL_S(uz, g.ldf(wall + 8));
            const float facing = FPU_ADD_S(FPU_ADD_S(dx, dy), dz);
            if (facing == 0.0f)
                ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
            const float back = FPU_DIV_S(asFloat(0x3C23D70Au), facing);
            g.stf(at + 0, FPU_ADD_S(g.ldf(at + 0), FPU_MUL_S(ux, back)));
            g.stf(at + 4, FPU_ADD_S(g.ldf(at + 4), FPU_MUL_S(uy, back)));
            g.stf(at + 8, FPU_ADD_S(g.ldf(at + 8), FPU_MUL_S(uz, back)));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(off + o, FPU_SUB_S(g.ldf(at + o), g.ldf(target + o)));
            call(rdram, ctx, runtime, 0x24EAA0u, {move}); // its answer is not used
            // slide: take away the part of the move into the wall
            const float sx = FPU_MUL_S(g.ldf(move + 0), g.ldf(wall + 0));
            const float sy = FPU_MUL_S(g.ldf(move + 4), g.ldf(wall + 4));
            const float sz = FPU_MUL_S(g.ldf(move + 8), g.ldf(wall + 8));
            const float k = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(sx, sy), sz));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(move + o, FPU_ADD_S(g.ldf(move + o), FPU_MUL_S(g.ldf(wall + o), k)));
            call(rdram, ctx, runtime, 0x24EA20u, {unit, move});
            left = ctx->f[0];
            const float vx = g.ldf(unit + 0), vy = g.ldf(unit + 4), vz = g.ldf(unit + 8);
            const float fxy = FPU_ADD_S(FPU_MUL_S(g.ldf(first + 0), vx), FPU_MUL_S(g.ldf(first + 4), vy));
            ctx->f[0] = FPU_MUL_S(g.ldf(first + 8), vz);
            const float same = FPU_ADD_S(fxy, ctx->f[0]);
            // still the same way as the first move?
            const bool keep = setCC(ctx, FPU_C_LT_S(left, 0.0f)) ? setCC(ctx, FPU_C_LT_S(same, 0.0f))
                                                                : setCC(ctx, FPU_C_LT_S(0.0f, same));
            if (!keep)
            {
                stop = true;
                break;
            }
            ctx->f[0] = FPU_MUL_S(vx, left);
            g.stf(move + 0, ctx->f[0]);
            g.stf(move + 4, FPU_MUL_S(vy, left));
            g.stf(move + 8, FPU_MUL_S(vz, left));
        }
        if (ring != 0)
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_SUB_S(g.ldf(target + o), g.ldf(at + o)));
            call(rdram, ctx, runtime, 0x24EAA0u, {tmp});
            const float dist = ctx->f[0];
            ctx->f[0] = g.ldf(cam + 0x8C);
            if (setCC(ctx, FPU_C_LT_S(ctx->f[0], dist)))
            {
                ctx->f[0] = g.ldf(cam + 0x90);
                if (setCC(ctx, FPU_C_LT_S(dist, ctx->f[0])))
                {
                    stop = true;
                    break;
                }
            }
        }
        going = setCC(ctx, FPU_C_LT_S(0.0f, left)) && setCC(ctx, FPU_C_LT_S(left, before)) && tries > 0;
    }
    copy3(pos, at);
    if (!stop)
        setReg64(ctx, 2, g.ld64(at)); // v0: left by the copy
    retVoid(ctx);
}
} // namespace fn_00115c08

// ===== 0x116230 InsideByFaces (was 00116230_InsideByFaces.cpp) =====
// 0x116230 InsideByFaces(obj, p): casts a ray from p + (0, 0, 1000) to p against the obj->+0x204 faces
// at obj->+0x208 (0x3C bytes each: plane normal +0 and distance +0xC, a second axis at +0x10 with its range +0x1C ..
// +0x20): counts the faces the ray meets past its start (t > 0) whose hit point lies in that range along the axis;
// returns the count & 1 (f0 = the last value the loop left there)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00116230 {
PS2X_DECOMP(0x116230, InsideByFaces, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float px = g.ldf(p + 0), py = g.ldf(p + 4), pz = g.ldf(p + 8);
    const float sz = FPU_ADD_S(pz, 1000.0f);
    const float dz = FPU_SUB_S(pz, sz), dx = FPU_SUB_S(px, px), dy = FPU_SUB_S(py, py);
    float f0 = dz;
    uint32_t face = g.ld32(obj + 0x208);
    uint32_t hits = 0;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x204)); ++i, face += 0x3C)
    {
        const float nx = g.ldf(face + 0), ny = g.ldf(face + 4), nz = g.ldf(face + 8);
        const float along = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, dx), FPU_MUL_S(ny, dy)), FPU_MUL_S(nz, dz));
        const float at = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, g.ldf(p + 0)), FPU_MUL_S(ny, g.ldf(p + 4))),
                                             FPU_MUL_S(nz, g.ldf(p + 8))),
                                   g.ldf(face + 0xC));
        f0 = at;
        const float t = FPU_DIV_S(at, FPU_NEG_S(along));
        if (!setCC(ctx, FPU_C_LT_S(0.0f, t)))
            continue;
        const float qx = FPU_ADD_S(g.ldf(p + 0), FPU_MUL_S(dx, t));
        const float qy = FPU_ADD_S(g.ldf(p + 4), FPU_MUL_S(dy, t));
        const float qz = FPU_ADD_S(g.ldf(p + 8), FPU_MUL_S(dz, t));
        f0 = FPU_MUL_S(g.ldf(face + 0x18), qz);
        const float s = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(face + 0x10), qx), FPU_MUL_S(g.ldf(face + 0x14), qy)), f0);
        if (!setCC(ctx, FPU_C_LE_S(g.ldf(face + 0x1C), s)))
            continue;
        f0 = g.ldf(face + 0x20);
        if (setCC(ctx, FPU_C_LE_S(s, f0)))
            ++hits;
    }
    ctx->f[0] = f0;
    ret(ctx, hits & 1u);
}
} // namespace fn_00116230

// ===== 0x1163D8 FollowTarget_1163D8 (was 001163d8_FollowTarget_1163D8.cpp) =====
// 0x1163D8 FollowTarget_1163D8(cam, pos, target): moves the camera at pos toward its target. The closeness
// 99 * (1 - |pos - target| / +0x90) (Vec3Length_24EAA0) pulls +0x254 down to it plus 0.01, not below +0x250; when it
// is
// above +0x254 and +0x1E0 is 0 or less the camera gets a bump instead. The height is target y + 0x220 held to
// 0x224 - 0x200. The aim point is the target at that height plus the flat way back (Vec3Normalize_24EA20) times
// sqrt(+0x90^2 - (+0x214 - height)^2) (at least 0.1; 0x26D4B8 when the quick square root is not a number). With a
// bump
// (+0x1E0 = 1) the wall (+0x204 of them at +0x208, 0x3C each) whose +0x24 point is nearest the camera pushes it back
// by -2 (its normal +0x10 . the way back) times the normal; if that point is nearer than 1, the walls whose +0x30
// (-4)
// or +0x24 (4) point is the same one and whose plane (+0, +0xC) puts the target further out push instead. The camera
// then slides there (SlideAgainstWalls_115C08, 0); else it slides to the aim point (1) and keeps the
// height.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not
// 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001163d8 {
PS2X_DECOMP(0x1163D8, FollowTarget_1163D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), pos = arg(ctx, 1), target = arg(ctx, 2);
    const Frame frame(ctx, 0xE0);
    const uint32_t away = frame.at(0), aim = frame.at(0x10), from = frame.at(0x20), flatFrom = frame.at(0x30);
    const uint32_t dir = frame.at(0x40), push = frame.at(0x50), nearest = frame.at(0x60), tmp = frame.at(0x70);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    auto lengthSq = [&](uint32_t v) {
        const float x = g.ldf(v + 0), y = g.ldf(v + 4), z = g.ldf(v + 8);
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    };
    // how far out a wall's plane (+0 normal, +0xC) puts the target
    auto side = [&](uint32_t wall) {
        const float x = FPU_MUL_S(g.ldf(wall + 0), g.ldf(target + 0));
        const float y = FPU_MUL_S(g.ldf(wall + 4), g.ldf(target + 4));
        const float xyz = FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(wall + 8), g.ldf(target + 8)));
        return FPU_ADD_S(xyz, g.ldf(wall + 0xC));
    };
    // push = the wall's normal (+0x10) times k * (normal . the way back)
    auto pushOff = [&](uint32_t wall, float k) {
        const float x = FPU_MUL_S(g.ldf(wall + 0x10), g.ldf(away + 0));
        const float y = FPU_MUL_S(g.ldf(wall + 0x14), g.ldf(away + 4));
        const float by = FPU_MUL_S(FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(wall + 0x18), g.ldf(away + 8))), k);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(push + o, FPU_MUL_S(g.ldf(wall + 0x10 + o), by));
    };

    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(away + o, FPU_SUB_S(g.ldf(pos + o), g.ldf(target + o)));
    call(rdram, ctx, runtime, 0x24EAA0u, {away});
    const float range = g.ldf(cam + 0x90);
    if (range == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float closeness = FPU_MUL_S(FPU_SUB_S(1.0f, FPU_DIV_S(ctx->f[0], range)), 99.0f);
    bool bump = false;
    if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x254), closeness)))
        bump = setCC(ctx, FPU_C_LE_S(g.ldf(cam + 0x1E0), 0.0f));
    if (setCC(ctx, FPU_C_LT_S(closeness, g.ldf(cam + 0x254))))
        g.stf(cam + 0x254, FPU_ADD_S(closeness, asFloat(0x3C23D70Au)));
    if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x254), g.ldf(cam + 0x250))))
        g.stf(cam + 0x254, g.ldf(cam + 0x250));

    // the height: the target's plus +0x220, at most +0x224 - +0x200
    float height = FPU_ADD_S(g.ldf(target + 4), g.ldf(cam + 0x220));
    const float ceiling = FPU_ADD_S(FPU_NEG_S(g.ldf(cam + 0x200)), g.ldf(cam + 0x224));
    copy3(aim, target);
    copy3(from, pos);
    if (setCC(ctx, FPU_C_LT_S(ceiling, height)))
        height = ceiling;
    g.stf(from + 4, height);
    g.stf(aim + 4, height);
    copy3(flatFrom, from);
    copy3(dir, away);
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});

    // how far back along the flat: sqrt(range^2 - (+0x214 - height)^2), at least sqrt(0.1)
    const float gap = FPU_SUB_S(g.ldf(cam + 0x214), height);
    const float far = g.ldf(cam + 0x90);
    ctx->f[12] = FPU_SUB_S(FPU_MUL_S(far, far), FPU_MUL_S(gap, gap));
    if (setCC(ctx, FPU_C_LT_S(ctx->f[12], asFloat(0x3DCCCCCDu))))
        ctx->f[12] = asFloat(0x3DCCCCCDu);
    ctx->f[0] = FPU_SQRT_S(ctx->f[12]);
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[0])))
        call(rdram, ctx, runtime, 0x26D4B8u);
    const float back = ctx->f[0];
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(aim + o, FPU_ADD_S(g.ldf(aim + o), FPU_MUL_S(g.ldf(dir + o), back)));

    bool toAim = true;
    if (bump)
    {
        g.stf(cam + 0x1E0, 1.0f);
        float best = 0.0f;
        float furthest = asFloat(0xCCBEBC20u);
        for (uint32_t o = 0; o < 12; o += 4)
        {
            g.stf(push + o, 0.0f);
            g.stf(nearest + o, 0.0f);
        }
        // the wall whose +0x24 point is nearest the camera
        uint32_t wall = g.ld32(cam + 0x208);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cam + 0x204)); ++i, wall += 0x3C)
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_SUB_S(g.ldf(wall + 0x24 + o), g.ldf(flatFrom + o)));
            const float d2 = lengthSq(tmp);
            if (i != 0 && !setCC(ctx, FPU_C_LT_S(d2, best)))
                continue;
            copy3(nearest, wall + 0x24);
            best = d2;
            furthest = side(wall);
            pushOff(wall, -2.0f);
        }
        if (setCC(ctx, FPU_C_LT_S(best, 1.0f)))
        {
            // a corner: of the walls meeting at that point, the one that puts the target furthest out
            toAim = false;
            wall = g.ld32(cam + 0x208);
            for (int32_t left = static_cast<int32_t>(g.ld32(cam + 0x204)); left > 0; --left, wall += 0x3C)
                for (const uint32_t end : {0x30u, 0x24u})
                {
                    for (uint32_t o = 0; o < 12; o += 4)
                        g.stf(tmp + o, FPU_SUB_S(g.ldf(wall + end + o), g.ldf(nearest + o)));
                    if (!setCC(ctx, FPU_C_LT_S(lengthSq(tmp), asFloat(0x38D1B717u))))
                        continue;
                    const float out = side(wall);
                    if (!setCC(ctx, FPU_C_LT_S(furthest, out)))
                        continue;
                    furthest = out;
                    pushOff(wall, end == 0x30u ? -4.0f : 4.0f);
                }
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_ADD_S(g.ldf(from + o), g.ldf(push + o)));
            call(rdram, ctx, runtime, 0x115C08u, {cam, pos, target, tmp, 0u});
        }
    }
    if (toAim)
    {
        call(rdram, ctx, runtime, 0x115C08u, {cam, pos, target, aim, 1u});
        g.stf(pos + 4, height);
    }
    retVoid(ctx);
}
} // namespace fn_001163d8

// ===== 0x116A10 FollowRail_116A10 (was 00116a10_FollowRail_116A10.cpp) =====
// 0x116A10 FollowRail_116A10(rail, out, target): moves a rail camera along its spline (+0x22C, sampled by
// _2859C0 with 10 segments) to keep its distance +0x90 from the target. From the current place +0x230 (clamped to
// 0..1; looping rails +0x2B8 wrap round) the way to go is set by which side of the tangent the target is (and
// whether it is nearer or further than +0x90); the step is +0x21C * +0x270 / +0x234 scaled by the spline's
// length there. Ten halving steps then search for the place whose distance to the target is nearest +0x90 (with
// +0x258 only where the target is on the side +0x104 says; elsewhere, before such a place is seen, the one most
// square to it). The place found is kept at +0x230, its point given in out and the spline's unit tangent there
// at +0xF8 (Vec3Normalize_24EA20; Vec3Length_24EAA0 for the distances).PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00116a10 {
PS2X_DECOMP(0x116A10, FollowRail_116A10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rail = arg(ctx, 0), out = arg(ctx, 1), target = arg(ctx, 2);
    const Frame frame(ctx, 0x140);
    const uint32_t here = frame.at(0), ahead = frame.at(0x10), toTarget = frame.at(0x20), next = frame.at(0x30);
    const uint32_t gap = frame.at(0x40), at = frame.at(0x40), tangent = frame.at(0x50), off = frame.at(0x60);
    const float kDelta = asFloat(0x3A83126Fu); // 0.001
    auto point = [&](float t, uint32_t to) {
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(rail + 0x22C), 10, to, 0});
    };
    // the spline's direction at t into `to` (from a point 0.001 further on, or back near the end), from `base`
    auto tangentAt = [&](float t, uint32_t base, uint32_t to) {
        if (setCC(ctx, FPU_C_LT_S(t, asFloat(0x3F666666u)))) // 0.9
        {
            point(FPU_ADD_S(t, kDelta), to);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(to + o, FPU_SUB_S(g.ldf(to + o), g.ldf(base + o)));
        }
        else
        {
            point(FPU_SUB_S(t, kDelta), to);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(to + o, FPU_SUB_S(g.ldf(base + o), g.ldf(to + o)));
        }
    };
    auto wrap = [&](float t) {
        if (setCC(ctx, FPU_C_LT_S(1.0f, t)))
        {
            t = FPU_SUB_S(t, 1.0f);
            while (setCC(ctx, FPU_C_LT_S(1.0f, t)))
                t = FPU_SUB_S(t, 1.0f);
        }
        if (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
        {
            t = FPU_ADD_S(t, 1.0f);
            while (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
                t = FPU_ADD_S(t, 1.0f);
        }
        return t;
    };
    auto clampLow = [&](float t) { return setCC(ctx, FPU_C_LT_S(t, 0.0f)) ? 0.0f : t; };
    auto clampHigh = [&](float t) { return setCC(ctx, FPU_C_LT_S(1.0f, t)) ? 1.0f : t; };
    auto dot3 = [&](uint32_t a, uint32_t b) {
        const float x = FPU_MUL_S(g.ldf(a), g.ldf(b)), y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
        return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    const bool looping = g.ld32(rail + 0x2B8) != 0;

    // where the target is from the current place
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(toTarget + o, FPU_SUB_S(g.ldf(out + o), g.ldf(target + o)));
    call(rdram, ctx, runtime, 0x24EAA0u, {toTarget});
    float bestError = ctx->f[0]; // the distance for now
    const float distance = bestError;
    const float now = clampHigh(clampLow(g.ldf(rail + 0x230)));
    point(now, here);
    tangentAt(now, here, ahead);
    call(rdram, ctx, runtime, 0x24EA20u, {ahead, ahead});
    const float side = dot3(toTarget, ahead);
    const bool behind = setCC(ctx, FPU_C_LT_S(side, 0.0f));
    float way;
    if (setCC(ctx, FPU_C_LT_S(g.ldf(rail + 0x90), distance)))
        way = behind ? 1.0f : -1.0f; // too far: go toward it
    else
        way = behind ? -1.0f : 1.0f;

    // the first step, scaled by the spline's length there
    float step = FPU_MUL_S(g.ldf(rail + 0x21C), g.ldf(rail + 0x270));
    const float scale = FPU_MUL_S(FPU_DIV_S(1.0f, g.ldf(rail + 0x234)), step);
    float t = FPU_ADD_S(g.ldf(rail + 0x230), FPU_MUL_S(scale, way));
    if (looping)
        t = wrap(t);
    t = clampHigh(clampLow(t));
    point(t, next);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(gap + o, FPU_SUB_S(g.ldf(next + o), g.ldf(here + o)));
    call(rdram, ctx, runtime, 0x24EAA0u, {gap});
    const float length = FPU_ADD_S(ctx->f[0], asFloat(0x33D6BF95u)); // + 1e-7
    bestError = FPU_ADD_S(FPU_SUB_S(distance, g.ldf(rail + 0x90)), asFloat(0x497423F0u)); // + 999999
    if (setCC(ctx, FPU_C_LT_S(bestError, 0.0f)))
        bestError = FPU_NEG_S(bestError);
    step = FPU_MUL_S(FPU_DIV_S(step, length), scale);
    float bestSquare = asFloat(0x4B18967Fu); // 9999999
    float best = g.ldf(rail + 0x230);
    step = FPU_MUL_S(step, 0.5f);
    t = FPU_ADD_S(best, FPU_MUL_S(step, way));

    // ten halving steps toward the place at distance +0x90
    bool seen = false;
    for (int i = 0; i < 10; ++i)
    {
        bool usable = true;
        if (looping)
            t = wrap(t);
        t = clampLow(clampHigh(t));
        const float u = clampHigh(clampLow(t));
        point(u, at);
        tangentAt(u, at, tangent);
        call(rdram, ctx, runtime, 0x24EA20u, {tangent, tangent});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(off + o, FPU_SUB_S(g.ldf(at + o), g.ldf(target + o)));
        call(rdram, ctx, runtime, 0x24EAA0u, {off});
        const float reach = ctx->f[0];
        float error = FPU_SUB_S(reach, g.ldf(rail + 0x90));
        if (setCC(ctx, FPU_C_LT_S(error, 0.0f)))
            error = FPU_NEG_S(error);
        const float across = dot3(off, tangent);
        if (g.ld32(rail + 0x258) != 0)
        {
            const uint32_t onBack = setCC(ctx, FPU_C_LT_S(across, 0.0f)) ? 1u : 0u;
            if ((onBack ^ g.ld32(rail + 0x104)) != 0)
                usable = false;
        }
        if (usable)
        {
            seen = true;
            if (setCC(ctx, FPU_C_LT_S(error, bestError)))
            {
                bestError = error;
                best = t;
            }
        }
        else if (!seen)
        {
            const float square = FPU_MUL_S(across, across);
            if (setCC(ctx, FPU_C_LT_S(square, bestSquare)))
            {
                bestSquare = square;
                best = t;
            }
        }
        float turn;
        if (usable)
        {
            // which way next, then half the step
            const bool back = setCC(ctx, FPU_C_LT_S(g.ldf(rail + 0x90), reach)) ? setCC(ctx, FPU_C_LT_S(across, 0.0f))
                                                                              : !setCC(ctx, FPU_C_LT_S(across, 0.0f));
            turn = back ? 1.0f : -1.0f;
            step = FPU_MUL_S(step, 0.5f);
        }
        else
            turn = g.ld32(rail + 0x104) == 0 ? 1.0f : -1.0f;
        t = FPU_ADD_S(t, FPU_MUL_S(step, turn));
    }

    // the place found, its point and tangent
    g.stf(rail + 0x230, best);
    const float place = clampHigh(clampLow(best));
    point(place, out);
    tangentAt(place, out, rail + 0xF8);
    call(rdram, ctx, runtime, 0x24EA20u, {rail + 0xF8, rail + 0xF8});
    retVoid(ctx);
}
} // namespace fn_00116a10

// ===== 0x1172B0 GetAimDirection_1172B0 (was 001172b0_GetAimDirection_1172B0.cpp) =====
// 0x1172B0 GetAimDirection_1172B0(obj, out): out = the unit direction from +0xEC to +0x1F4 (func_24EA20 (0x24EA20)),
// turned by the matrix +0x150 (func_24EC28 (0x24EC28)). When it is nearer to vertical than +0x264 (its dot with its
// flattened copy is below that; a flat copy at 90 degrees is nudged by 0.01 first), it is replaced by the flat copy
// lifted to the height sin(+0x260) (func_26C680 (0x26C680)), signed like out's y, and normalised. Then it is turned
// by
// the matrix +0x110.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001172b0 {
PS2X_DECOMP(0x1172B0, GetAimDirection_1172B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t flat = frame.at(0);
    ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x1F4), g.ldf(obj + 0xEC));
    g.stf(out + 0, ctx->f[0]);
    ctx->f[0] = g.ldf(obj + 0xF0);
    ctx->f[1] = FPU_SUB_S(g.ldf(obj + 0x1F8), ctx->f[0]);
    g.stf(out + 4, ctx->f[1]);
    ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x1FC), g.ldf(obj + 0xF4));
    g.stf(out + 8, ctx->f[0]);
    call(rdram, ctx, runtime, 0x24EA20u, {out, out});
    call(rdram, ctx, runtime, 0x24EC28u, {out, out, obj + 0x150});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(flat + i, g.ld32(out + i));
    g.st32(flat + 4, 0);
    call(rdram, ctx, runtime, 0x24EA20u, {flat, flat});
    auto dot = [&]() {
        ctx->f[2] = FPU_MUL_S(g.ldf(flat + 0), g.ldf(out + 0));
        ctx->f[3] = FPU_MUL_S(g.ldf(flat + 4), g.ldf(out + 4));
        ctx->f[1] = FPU_MUL_S(g.ldf(flat + 8), g.ldf(out + 8));
        ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[3]);
        ctx->f[1] = FPU_ADD_S(ctx->f[2], ctx->f[1]);
        ctx->f[4] = g.ldf(out + 4);
    };
    ctx->f[4] = g.ldf(out + 4);
    ctx->f[5] = g.ldf(flat + 0);
    ctx->f[1] = FPU_MUL_S(ctx->f[5], g.ldf(out + 0));
    ctx->f[2] = FPU_MUL_S(g.ldf(flat + 4), ctx->f[4]);
    ctx->f[3] = g.ldf(out + 8);
    ctx->f[0] = FPU_MUL_S(g.ldf(flat + 8), ctx->f[3]);
    ctx->f[4] = asFloat(0x3727C5ACu); // 1e-5
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[4])))
    {
        ctx->f[0] = FPU_ADD_S(ctx->f[5], asFloat(0x3C23D70Au)); // + 0.01
        g.stf(flat + 0, ctx->f[0]);
        call(rdram, ctx, runtime, 0x24EA20u, {out, flat});
        dot();
    }
    ctx->f[0] = g.ldf(obj + 0x264);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0])))
    {
        ctx->f[1] = g.ldf(out + 4);
        ctx->f[0] = 0.0f;
        const bool up = setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1]));
        ctx->f[12] = g.ldf(obj + 0x260);
        call(rdram, ctx, runtime, 0x26C680u);
        if (!up)
            ctx->f[0] = FPU_NEG_S(ctx->f[0]);
        g.stf(flat + 4, ctx->f[0]);
        call(rdram, ctx, runtime, 0x24EA20u, {out, flat});
    }
    call(rdram, ctx, runtime, 0x24EC28u, {out, out, obj + 0x110});
    retVoid(ctx);
}
} // namespace fn_001172b0

// ===== 0x117448 PlaceFromBody_117448 (was 00117448_PlaceFromBody_117448.cpp) =====
// 0x117448 PlaceFromBody_117448(cam, body): moves the camera's point (+0xD4, and its copies +0xE0 / +0xEC) to a body
// (+0 point, +0xC velocity, +0x34 flags) while the camera is on (+0x2B0) and not held (+0x25C). The point is the
// body's,
// led by its velocity times +0x9C when +0xA0 is set and the body moves (flag 2), and by camera mode (+0x1E4): mode 0
// puts
// it 3 velocities back; mode 1 lifts the target by +0x94 and walks to it from the point and from one velocity back
// (_115C08 (0x115C08) with 0 then 1, then _1163D8 (0x1163D8)), with the angle +0x254 = 90 and +0x1E0 = 1; mode 2
// (unless
// +0x258) lifts the point by +0x94 and walks with the velocity (_115360 (0x115360)). Returns what the game leaves in
// v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00117448 {
PS2X_DECOMP(0x117448, PlaceFromBody_117448, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), body = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t at = frame.at(0), target = frame.at(0x10);
    if (g.ld32(cam + 0x2B0) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(cam + 0x25C) != 0)
    {
        ret(ctx, g.ld32(cam + 0x25C));
        return;
    }
    // the body's point, led by its velocity when the camera leads and the body moves
    auto lead = [&](uint32_t p) {
        if (g.ld32(cam + 0xA0) != 0 && (g.ld8(body + 0x34) & 2) != 0)
        {
            const float k = g.ldf(cam + 0x9C);
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(p + c, FPU_ADD_S(g.ldf(p + c), FPU_MUL_S(g.ldf(body + 0xC + c), k)));
        }
    };
    auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    const int32_t mode = static_cast<int32_t>(g.ld32(cam + 0x1E4));
    const uint32_t point = cam + 0xD4;
    if (mode == 0)
    {
        copy3(at, body);
        lead(at);
        copy3(point, at);
        const float back = -3.0f;
        for (uint32_t c = 0; c < 0xC; c += 4)
        {
            ctx->f[0] = FPU_MUL_S(g.ldf(body + 0xC + c), back);
            g.stf(point + c, FPU_ADD_S(g.ldf(point + c), ctx->f[0]));
        }
        setReg64(ctx, 2, static_cast<uint64_t>(g.ld32(at + 4)) << 32 | g.ld32(at));
        retVoid(ctx);
        return;
    }
    if (mode == 1)
    {
        copy3(at, body);
        copy3(target, body);
        lead(target);
        g.stf(target + 4, FPU_ADD_S(g.ldf(target + 4), g.ldf(cam + 0x94)));
        call(rdram, ctx, runtime, 0x115C08u, {cam, point, target, at, 0});
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(at + c, FPU_ADD_S(g.ldf(at + c), FPU_NEG_S(g.ldf(body + 0xC + c))));
        call(rdram, ctx, runtime, 0x115C08u, {cam, point, target, at, 1});
        call(rdram, ctx, runtime, 0x1163D8u, {cam, point, target});
        copy3(cam + 0xE0, point);
        copy3(cam + 0xEC, cam + 0xE0);
        ctx->f[0] = 90.0f;
        ctx->f[1] = 1.0f;
        g.stf(cam + 0x254, ctx->f[0]);
        g.stf(cam + 0x1E0, ctx->f[1]);
        ret(ctx, g.ld32(cam + 0xDC));
        return;
    }
    if (mode != 2)
    {
        ret(ctx, mode < 2 ? 1u : 2u);
        return;
    }
    if (g.ld32(cam + 0x258) != 0)
    {
        ret(ctx, g.ld32(cam + 0x258));
        return;
    }
    copy3(at, body);
    lead(at);
    g.stf(at + 4, FPU_ADD_S(g.ldf(at + 4), g.ldf(cam + 0x94)));
    call(rdram, ctx, runtime, 0x115360u, {cam, point, at, body + 0xC});
    copy3(cam + 0xE0, point);
    copy3(cam + 0xEC, cam + 0xE0);
    retVoid(ctx);
}
} // namespace fn_00117448

// ===== 0x1177D8 UpdateCamera_1177D8 (was 001177d8_UpdateCamera_1177D8.cpp) =====
// 0x1177D8 UpdateCamera_1177D8(camera, target, f12 = dt): the camera's update toward a target (+0 position, +0xC
// facing, +0x34
// flags: bit 0 on, bit 1 look ahead by +0x9C while +0xA0, bit 5 blend the aim by +0x38). The point looked at +0x210
// is the target raised by +0x48 (or +0x94 + +0x228), kept at least +0x2AC from the camera +0xD4 on the ground plane;
// its speed (with the timer +0x1E0) drives the follow speed +0x21C (by +0x1D0..+0x1D8). The field of view +0x260
// turns toward +0x268 at +0x2A8 per second (its cosine at +0x264, or both from +0x294 / +0x298 while +0x284). On a
// reset (+0x20C) the smoothed target +0x1F4 snaps (to the plane +0x1E8 for mode 0, PlaceOnSpline_115360 for mode
// 2), otherwise it eases in by Powf_26CFB0. By the mode +0x1E4 the camera moves (SlideAlongPlane_1158D0,
// FollowTarget_1163D8, FollowRail_116A10), the eye +0xE0 steps toward it by +0x21C per second (snapping, and
// resetting when over 100 away) and the look point +0xEC eases after it (until still for 5 frames, +0x10C). A
// fixed cut (+0x284) waits inside its faces (InsideByFaces_116230) for the target to be +0x90 x +0x290 away,
// then jumps to +0x274 (+0x288), and with +0x2A4 the camera +0xD4 moves off along +0x130 by +0x2A0. The aim by
// +0x25C (0 GetAimDirection_1172B0, 1 the fixed axes +0x110.., 2 toward the target kept within the view cone,
// 3 / 4 along +0xF8 facing the target) builds the matrix at *+0x40's +0x10 (right, up +0x120, at, position
// +0xEC), which falls back to the last good one +0x190 when InLimits2B4740 says no. Returns +0x20C (then
// cleared).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001177d8 {
PS2X_DECOMP(0x1177D8, UpdateCamera_1177D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), target = arg(ctx, 1);
    const float dt = ctx->f[12];
    if (target == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t flags = g.ld8(target + 0x34);
    if ((flags & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x120);
    const uint32_t aimed = frame.at(0), toAimed = frame.at(0x10), v20 = frame.at(0x20), v30 = frame.at(0x30);
    const uint32_t v40 = frame.at(0x40), v50 = frame.at(0x50), v60 = frame.at(0x60), v70 = frame.at(0x70);
    const uint32_t eye = self + 0xE0, look = self + 0xEC, camera = self + 0xD4, smoothed = self + 0x1F4;
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto sub3 = [&](uint32_t dst, uint32_t a, uint32_t b) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + o, FPU_SUB_S(g.ldf(a + o), g.ldf(b + o)));
    };
    auto addScaled = [&](uint32_t dst, uint32_t v, float k) { // dst += v * k
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + o, FPU_ADD_S(g.ldf(dst + o), FPU_MUL_S(g.ldf(v + o), k)));
    };
    auto dot = [&](uint32_t a, uint32_t b) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(a), g.ldf(b)), FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4))),
                         FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    // dst = a x b
    auto cross = [&](uint32_t dst, uint32_t a, uint32_t b) {
        const float ax = g.ldf(a), ay = g.ldf(a + 4), az = g.ldf(a + 8);
        const float bx = g.ldf(b), by = g.ldf(b + 4), bz = g.ldf(b + 8);
        g.stf(dst, FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by)));
        g.stf(dst + 8, FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx)));
        g.stf(dst + 4, FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz)));
    };
    auto length = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x24EAA0u, {v});
        return ctx->f[0];
    };
    auto normalize = [&](uint32_t dst, uint32_t src) { call(rdram, ctx, runtime, 0x24EA20u, {dst, src}); };
    auto power = [&](float x, float y) {
        ctx->f[12] = x;
        ctx->f[13] = y;
        call(rdram, ctx, runtime, 0x26CFB0u, {});
        return ctx->f[0];
    };
    auto tangent = [&](float x) {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x26C680u, {});
        return ctx->f[0];
    };
    auto method48 = [&] { // told the target (with dt)
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x48));
        setReg(ctx, 5, target);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x4C), {self + delta});
    };
    auto mode = [&] { return static_cast<int32_t>(g.ld32(self + 0x1E4)); };

    // the point looked at: the target (looking ahead along its facing), raised
    copy3(aimed, target, 4, 5);
    if (g.ld32(self + 0xA0) != 0 && (flags & 2) != 0)
        addScaled(aimed, target + 0xC, g.ldf(self + 0x9C));
    const float raise = g.ld32(self + 0x44) != 0 ? g.ldf(self + 0x48)
                                                 : FPU_ADD_S(g.ldf(self + 0x94), g.ldf(self + 0x228));
    g.stf(aimed + 4, FPU_ADD_S(g.ldf(aimed + 4), raise));
    sub3(toAimed, aimed, self + 0x210);
    const float moved = length(toAimed);
    const float timer = FPU_SUB_S(g.ldf(self + 0x1E0), dt);
    g.stf(self + 0x1E0, timer);
    if (setCC(ctx, FPU_C_LT_S(timer, 0.0f)))
        g.st32(self + 0x1E0, 0);
    const float speed = FPU_MUL_S(moved, FPU_DIV_S(1.0f, dt));
    // kept at least +0x2AC from the camera on the ground plane
    copy3(v20, aimed, 8, 2);
    g.stf(v20 + 4, 0.0f);
    copy3(v30, camera, 5, 6);
    g.stf(v30 + 4, 0.0f);
    copy3(v40, v20, 2, 3);
    sub3(v40, v40, v30);
    {
        const float x = g.ldf(v40), y = g.ldf(v40 + 4), z = g.ldf(v40 + 8);
        const float flat = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
        if (setCC(ctx, FPU_C_LT_S(flat, g.ldf(self + 0x2AC))))
        {
            call(rdram, ctx, runtime, 0x1190B0u, {v40, v40});
            const float len = FPU_SQRT_S(ctx->f[0]);
            const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
            const float least = g.ldf(self + 0x2AC);
            const float nx = FPU_MUL_S(FPU_MUL_S(g.ldf(v40), k), least);
            const float ny = FPU_MUL_S(FPU_MUL_S(g.ldf(v40 + 4), k), least);
            const float nz = FPU_MUL_S(FPU_MUL_S(g.ldf(v40 + 8), k), least);
            g.stf(v40, nx);
            g.stf(v40 + 8, nz);
            g.stf(v40 + 4, ny);
            copy3(v50, v30, 6, 7);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(v50 + o, FPU_ADD_S(g.ldf(v50 + o), g.ldf(v40 + o)));
            g.stf(aimed, g.ldf(v50));
            g.stf(aimed + 8, g.ldf(v50 + 8));
        }
    }
    copy3(self + 0x210, aimed, 3, 4);
    g.stf(self + 0x270, dt);

    // the field of view
    if (g.ld32(self + 0x284) != 0)
    {
        g.stf(self + 0x260, g.ldf(self + 0x294));
        g.stf(self + 0x264, g.ldf(self + 0x298));
    }
    else
    {
        const float fov = g.ldf(self + 0x260), wanted = g.ldf(self + 0x268);
        if (!setCC(ctx, FPU_C_EQ_S(fov, wanted)))
        {
            const float most = FPU_MUL_S(g.ldf(self + 0x2A8), dt);
            float step = FPU_SUB_S(wanted, fov);
            if (setCC(ctx, FPU_C_LT_S(most, step)))
                step = most;
            if (setCC(ctx, FPU_C_LT_S(step, FPU_NEG_S(most))))
                step = FPU_NEG_S(most);
            const float now = FPU_ADD_S(fov, step);
            ctx->f[12] = now;
            g.stf(self + 0x260, now);
            call(rdram, ctx, runtime, 0x26C3A0u, {});
            g.stf(self + 0x264, ctx->f[0]);
        }
    }

    // a reset: the smoothed target snaps to the point looked at
    if (g.ld32(self + 0x20C) != 0)
    {
        copy3(smoothed, aimed, 7, 8);
        setReg(ctx, 6, smoothed);
        if (mode() == 0)
        {
            // onto the plane +0x1E8 through the camera matrix's position
            const uint32_t m = g.ld32(self + 0x40);
            copy3(v20, m + 0x20, 6, 7);
            call(rdram, ctx, runtime, 0x24EA20u, {self + 0x1E8, v20});
            g.stf(self + 0x200, FPU_NEG_S(dot(self + 0x1E8, m + 0x40)));
        }
        else if (mode() == 2)
            call(rdram, ctx, runtime, 0x115360u, {self, camera, smoothed, 0});
    }
    sub3(v20, aimed, smoothed);
    float gap = length(v20);
    if (g.ld32(self + 0xA0) != 0 && setCC(ctx, FPU_C_LT_S(g.ldf(self + 0xA4), gap)))
        gap = g.ldf(self + 0xA4);
    {
        const float k = g.ldf(self + 0x24C);
        const float ease = FPU_MUL_S(g.ldf(self + 0x248),
                                     FPU_DIV_S(1.0f, FPU_ADD_S(FPU_MUL_S(gap, FPU_MUL_S(FPU_MUL_S(k, k), k)), 1.0f)));
        const float rest = FPU_SUB_S(1.0f, power(FPU_MUL_S(ease, FPU_MUL_S(ease, ease)), g.ldf(self + 0x270)));
        addScaled(smoothed, v20, rest);
    }
    // the follow speed from the target's speed
    const float oldFollow = g.ldf(self + 0x21C);
    {
        const float low = g.ldf(self + 0x1D0);
        float t = FPU_DIV_S(FPU_SUB_S(speed, low), FPU_SUB_S(g.ldf(self + 0x1D4), low));
        if (setCC(ctx, FPU_C_LT_S(1.0f, t)))
            t = 1.0f;
        if (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
            t = 0.0f;
        g.stf(self + 0x21C, FPU_ADD_S(oldFollow, FPU_MUL_S(t, g.ldf(self + 0x1D8))));
    }
    // the camera moves by its mode
    if (mode() == 1)
        call(rdram, ctx, runtime, 0x1163D8u, {self, camera, aimed});
    else if (mode() == 0)
        call(rdram, ctx, runtime, 0x1158D0u, {self, camera, aimed});
    else if (mode() == 2)
        call(rdram, ctx, runtime, 0x116A10u, {self, camera, aimed});
    sub3(v30, camera, eye);
    const float away = length(v30);
    const float follow = g.ldf(self + 0x21C);
    g.stf(self + 0x21C, oldFollow); // (only for the movers above)
    const float stepLength = FPU_MUL_S(follow, g.ldf(self + 0x270));
    if (setCC(ctx, FPU_C_LT_S(100.0f, away)))
        g.st32(self + 0x20C, 1);
    // told the target when the smoothed target runs off a rail
    if (g.ld32(self + 0x2B8) != 0 && mode() == 2)
    {
        copy3(v40, smoothed, 4, 5);
        sub3(v40, v40, camera);
        const float x = g.ldf(v40), y = g.ldf(v40 + 4), z = g.ldf(v40 + 8);
        const float off = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        const bool far = setCC(ctx, FPU_C_LT_S(g.ldf(self + 0x2BC), off));
        ctx->f[12] = dt;
        if (far)
            method48();
    }
    // the eye steps toward the camera
    if (setCC(ctx, FPU_C_LT_S(stepLength, away)) && g.ld32(self + 0x20C) == 0)
    {
        normalize(v40, v30);
        addScaled(eye, v40, stepLength);
    }
    else
        copy3(eye, camera, 8, 2);
    // the look point eases after the eye
    if (g.ld32(self + 0x20C) != 0)
    {
        copy3(look, eye, 5, 6);
        g.st32(self + 0x10C, 0);
    }
    else
    {
        sub3(v40, eye, look);
        if (setCC(ctx, FPU_C_LT_S(length(v40), asFloat(0x3D4CCCCDu)))) // 0.05
            g.st32(self + 0x10C, g.ld32(self + 0x10C) + 1);
        else
            g.st32(self + 0x10C, 0);
        if (static_cast<int32_t>(g.ld32(self + 0x10C)) < 5)
        {
            const float k = g.ldf(self + 0x244);
            addScaled(look, v40, FPU_SUB_S(1.0f, power(FPU_MUL_S(FPU_MUL_S(k, k), k), g.ldf(self + 0x270))));
        }
    }

    // a fixed cut
    if (g.ld32(self + 0x284) != 0)
    {
        if (call(rdram, ctx, runtime, 0x116230u, {self, camera}) != 0)
        {
            sub3(v40, self + 0x210, camera);
            const float d = length(v40);
            setReg(ctx, 2, 1);
            if (setCC(ctx, FPU_C_LE_S(FPU_MUL_S(g.ldf(self + 0x90), g.ldf(self + 0x290)), d)))
            {
                g.st32(self + 0x284, 0);
                g.st32(self + 0x288, 1);
                copy3(eye, self + 0x274, 2, 3);
                copy3(look, eye, 6, 7);
            }
        }
        if (g.ld32(self + 0x284) != 0)
        {
            if (g.ld32(self + 0x28C) != 0)
            {
                const float facing = dot(target + 0xC, self + 0x130);
                const bool behind = setCC(ctx, FPU_C_LT_S(facing, asFloat(0xBE4CCCCDu))); // -0.2
                ctx->f[12] = dt;
                if (behind)
                    method48();
            }
            copy3(eye, self + 0x274, 3, 4);
            copy3(look, eye, 7, 8);
        }
        if (g.ld32(self + 0x2A4) != 0 && g.ld32(self + 0x284) != 0)
        {
            sub3(v40, self + 0x210, self + 0x274);
            if (setCC(ctx, FPU_C_LT_S(g.ldf(self + 0x29C), length(v40))))
            {
                copy3(camera, self + 0x274, 4, 5);
                addScaled(camera, self + 0x130, g.ldf(self + 0x2A0));
            }
            copy3(eye, self + 0x274, 8, 2);
            copy3(look, eye, 5, 6);
        }
    }

    // the aim
    const uint32_t matrix = g.ld32(self + 0x40) + 0x10; // right +0, up +0x10, at +0x20, position +0x30
    copy3(matrix + 0x30, look, 2, 4);
    bool blend = false;
    uint32_t aim = g.ld32(self + 0x25C);
    if ((flags & 0x20) != 0)
        blend = static_cast<int32_t>(aim) > 0;
    if (blend && setCC(ctx, FPU_C_EQ_S(g.ldf(target + 0x38), 1.0f)))
    {
        blend = false;
        aim = 0;
    }
    const uint32_t dir = v40;
    switch (aim) // the jump table at 0x68AC80
    {
    case 0:
        call(rdram, ctx, runtime, 0x1172B0u, {self, dir});
        break;
    case 1: // the fixed axes
        copy3(matrix + 0x20, self + 0x130, 7, 8);
        copy3(dir, matrix + 0x20, 4, 5);
        copy3(matrix + 0x10, self + 0x120, 8, 2);
        copy3(matrix, self + 0x110, 5, 6);
        break;
    case 2: // toward the smoothed target, flattened against +0x110 and kept inside the view cone
    {
        sub3(dir, smoothed, look);
        normalize(dir, dir);
        {
            const float d = FPU_NEG_S(dot(dir, self + 0x110));
            const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
            g.stf(dir + 8, FPU_ADD_S(z, FPU_MUL_S(g.ldf(self + 0x118), d)));
            g.stf(dir, FPU_ADD_S(x, FPU_MUL_S(g.ldf(self + 0x110), d)));
            g.stf(dir + 4, FPU_ADD_S(y, FPU_MUL_S(g.ldf(self + 0x114), d)));
        }
        normalize(dir, dir);
        call(rdram, ctx, runtime, 0x24EC28u, {dir, dir, self + 0x150});
        copy3(v50, dir, 2, 3);
        g.st32(v50 + 4, 0);
        normalize(v50, v50);
        const float y = g.ldf(dir + 4);
        if (setCC(ctx, FPU_C_LT_S(dot(v50, dir), g.ldf(self + 0x264))))
        {
            const bool upward = setCC(ctx, FPU_C_LT_S(0.0f, y));
            const float t = tangent(g.ldf(self + 0x260));
            g.stf(v50 + 4, upward ? t : FPU_NEG_S(t));
            normalize(dir, v50);
        }
        call(rdram, ctx, runtime, 0x24EC28u, {dir, dir, self + 0x110});
        break;
    }
    case 3: // along +0xF8, turned to face the smoothed target
        sub3(dir, smoothed, look);
        if (setCC(ctx, FPU_C_LT_S(dot(self + 0xF8, dir), 0.0f)))
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(dir + o, FPU_NEG_S(g.ldf(self + 0xF8 + o)));
        else
            copy3(dir, self + 0xF8, 7, 8);
        break;
    case 4: // along +0xF8 turned to face the smoothed target, then toward it within the view cone
    {
        sub3(dir, smoothed, look);
        if (setCC(ctx, FPU_C_LT_S(dot(self + 0xF8, dir), 0.0f)))
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(v50 + o, FPU_NEG_S(g.ldf(self + 0xF8 + o)));
        else
            copy3(v50, self + 0xF8, 4, 5);
        cross(v60, self + 0x120, v50);
        {
            const float d = FPU_NEG_S(dot(dir, v60));
            const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
            g.stf(dir + 8, FPU_ADD_S(z, FPU_MUL_S(g.ldf(v60 + 8), d)));
            g.stf(dir, FPU_ADD_S(x, FPU_MUL_S(g.ldf(v60), d)));
            g.stf(dir + 4, FPU_ADD_S(y, FPU_MUL_S(g.ldf(v60 + 4), d)));
        }
        normalize(dir, dir);
        if (setCC(ctx, FPU_C_LT_S(dot(v50, dir), g.ldf(self + 0x264))))
        {
            cross(v70, v50, v60);
            normalize(v70, v70);
            float t = tangent(g.ldf(self + 0x260));
            if (!setCC(ctx, FPU_C_LT_S(0.0f, dot(dir, v70))))
                t = FPU_NEG_S(t);
            copy3(dir, v50, 8, 2);
            addScaled(dir, v70, t);
            normalize(dir, dir);
        }
        break;
    }
    default:
        break;
    }
    if (blend)
    {
        // toward the aim direction by the target's +0x38
        call(rdram, ctx, runtime, 0x1172B0u, {self, v50});
        sub3(v60, v50, dir);
        const float k = g.ldf(target + 0x38);
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        g.stf(dir + 8, FPU_ADD_S(z, FPU_MUL_S(g.ldf(v60 + 8), k)));
        g.stf(dir, FPU_ADD_S(x, FPU_MUL_S(g.ldf(v60), k)));
        g.stf(dir + 4, FPU_ADD_S(y, FPU_MUL_S(g.ldf(v60 + 4), k)));
        normalize(dir, dir);
    }
    if (blend || aim != 1)
    {
        // the matrix: up +0x120, at the aim, right = up x at, then up = at x right
        copy3(matrix + 0x10, self + 0x120, 5, 6);
        copy3(matrix + 0x20, dir, 2, 3);
        cross(matrix, matrix + 0x10, matrix + 0x20);
        normalize(matrix, matrix);
        cross(matrix + 0x10, matrix + 0x20, matrix);
    }
    call(rdram, ctx, runtime, 0x24B650u, {matrix});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(self + 0x40)});
    if (call(rdram, ctx, runtime, 0x2B4740u, {matrix}) == 0)
        for (uint32_t o = 0; o < 0x40; o += 8) // back to the last good matrix
            g.stu64(matrix + o, g.ldu64(self + 0x190 + o));
    for (uint32_t o = 0; o < 0x40; o += 8)
        g.stu64(self + 0x190 + o, g.ldu64(matrix + o));
    const uint32_t reset = g.ld32(self + 0x20C);
    if (reset != 0)
        g.st32(self + 0x20C, 0);
    ret(ctx, reset);
}
} // namespace fn_001177d8

// ===== 0x118AB8 ReadSettings_118AB8 (was 00118ab8_ReadSettings_118AB8.cpp) =====
// 0x118AB8 ReadSettings_118AB8(cam, data): reads the spline camera's settings: the base reader (ReadRecords_111670
// (0x111670)), then the records under key 0x701A68 (InitPair_1FC320_1FC700 (0x1FC700), SkipToNextChunk_1FC320
// (0x1FC320)):
// kind 1 takes the start matrix from the frame (+0x40 +0x10) into +0x110 (CopyMatrixFast_24B9F0 (0x24B9F0) into
// +0x150)
// and its position into +0xD4, +0xE0 and +0xEC (+0x20C = 1); then the records under key 0x6B4528, kind 0..34 by the
// jump
// table at 0x68ACA0 setting a value (+8) as a float, a word, a flag, an angle in degrees (with its cosine,
// Cosf26C3A0_26C3A0 (0x26C3A0)), a square, or 1 - value / 100 held to 0..1. Last +0x8C = +0x90 * (100 - +0x250) /
// 100.
// Returns the last record pointer (0 with no records), f0 = +0x8C.PS2RECOMP-QUIRK: the compares follow IEEE rules as
// PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00118ab8 {
PS2X_DECOMP(0x118AB8, ReadSettings_118AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), data = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    call(rdram, ctx, runtime, 0x111670u, {cam, data});
    // the start matrix
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, data, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 1)
            {
                const uint32_t m = g.ld32(cam + 0x40) + 0x10;
                for (uint32_t o = 0; o < 0x40; o += 8)
                    g.st64(cam + 0x110 + o, g.ld64(m + o));
                setReg64(ctx, 6, g.ld64(m + 0x28)); // a2 / a3 / t0: left by the copy
                setReg64(ctx, 7, g.ld64(m + 0x30));
                setReg64(ctx, 8, g.ld64(m + 0x38));
                call(rdram, ctx, runtime, 0x24B9F0u, {cam + 0x150, cam + 0x110});
                copy3(cam + 0xD4, cam + 0x140);
                copy3(cam + 0xE0, cam + 0x140);
                copy3(cam + 0xEC, cam + 0x140);
                g.st32(cam + 0x20C, 1);
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
    }
    // the settings
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, data, g.ld32(0x6B4528u)});
    uint32_t last = 0;
    if (g.ld32(g.ld32(cursor2)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor2), value = r + 8;
            auto word = [&](uint32_t off) { g.st32(cam + off, g.ld32(value)); }; // floats too: lwc1 / swc1
            auto flag = [&](uint32_t off) { g.st32(cam + off, g.ld32(value) != 0 ? 1u : 0u); };
            const float kDegrees = asFloat(0x42652EE1u); // 57.29578
            switch (g.ld32(r + 4))
            {
            case 0: word(0x90); break;
            case 1: word(0x94); break;
            case 2: word(0x21C); break;
            case 3: word(0x23C); break;
            case 4: word(0x240); break;
            case 5: flag(0x238); break;
            case 6: flag(0x280); break;
            case 7: flag(0x28C); break;
            case 8:
            {
                // 1 - value / 100, held to 0..1
                g.stf(cam + 0x290, FPU_SUB_S(1.0f, FPU_DIV_S(g.ldf(value), 100.0f)));
                if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x290), 0.0f)))
                    g.stf(cam + 0x290, 0.0f);
                if (setCC(ctx, FPU_C_LT_S(1.0f, g.ldf(cam + 0x290))))
                    g.stf(cam + 0x290, 1.0f);
                break;
            }
            case 9:
            {
                const float angle = FPU_DIV_S(g.ldf(value), kDegrees);
                g.stf(cam + 0x294, angle);
                ctx->f[12] = angle;
                call(rdram, ctx, runtime, 0x26C3A0u);
                g.stf(cam + 0x298, ctx->f[0]);
                break;
            }
            case 10: word(0x244); break;
            case 11: word(0x248); break;
            case 12: word(0x24C); break;
            case 13: word(0x220); break;
            case 14: word(0x224); break;
            case 15: word(0x254); word(0x250); break;
            case 16: flag(0x258); break;
            case 17: word(0x25C); break;
            case 18:
            {
                const float angle = FPU_DIV_S(g.ldf(value), kDegrees);
                g.stf(cam + 0x268, angle);
                ctx->f[12] = angle;
                call(rdram, ctx, runtime, 0x26C3A0u);
                const float c = ctx->f[0];
                g.stf(cam + 0x264, c);
                g.st32(cam + 0x260, g.ld32(cam + 0x268));
                g.stf(cam + 0x26C, c);
                break;
            }
            case 19: word(0xCC); break;
            case 20: word(0xD0); break;
            case 21: word(0x228); break;
            case 22: word(0x1D0); break;
            case 23: word(0x1D4); break;
            case 24: word(0x1D8); break;
            case 25: word(0x9C); break;
            case 26: flag(0xA0); break;
            case 27: word(0xA4); break;
            case 28: word(0x2AC); break;
            case 29: flag(0x2B0); break;
            case 30: flag(0x2B8); break;
            case 31: g.stf(cam + 0x2BC, FPU_MUL_S(g.ldf(value), g.ldf(value))); break;
            case 32: flag(0x2A4); break;
            case 33: word(0x29C); break;
            case 34: word(0x2A0); break;
            default: break;
            }
            const uint32_t now = g.ld32(cursor2);
            g.st32(cursor2, now + g.ld32(now));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
        } while (g.ld32(g.ld32(cursor2)) != 0);
        last = g.ld32(cursor2);
    }
    const float kept = FPU_MUL_S(g.ldf(cam + 0x90), FPU_SUB_S(100.0f, g.ldf(cam + 0x250)));
    ctx->f[0] = FPU_MUL_S(kept, asFloat(0x3C23D70Au));
    g.stf(cam + 0x8C, ctx->f[0]);
    ret(ctx, last);
}
} // namespace fn_00118ab8

// ===== 0x119038 FileStatics_119038 (was 00119038_FileStatics_119038.cpp) =====
// 0x119038 FileStatics_119038(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4528 = func_1FC9A8 (0x1FC9A8)(0x68ADE8) and the
// pool
// at 0x6B4530 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68ADE8, New114E10_1190E0 (0x1190E0), 0x2C0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00119038 {
PS2X_DECOMP(0x119038, FileStatics_119038, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4528u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68ADE8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4530u, 0x68ADE8u, 0x1190E0u, 0x2C0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4530u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00119038

// ===== 0x1190B0 Dot3 (was 001190b0_Dot3.cpp) =====
// 0x1190B0 Dot3(obj, p): the dot product of the 3-float vectors obj and p (in f0), added up in the original's order.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001190b0 {
PS2X_DECOMP(0x1190B0, Dot3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float t1 = FPU_MUL_S(g.ldf(obj), g.ldf(p));
    const float t2 = FPU_MUL_S(g.ldf(obj + 4), g.ldf(p + 4));
    const float t3 = FPU_MUL_S(g.ldf(obj + 8), g.ldf(p + 8));
    const float t4 = FPU_ADD_S(t1, t2);
    const float t5 = FPU_ADD_S(t4, t3);
    ctx->f[0] = t5;
    retVoid(ctx);
}
} // namespace fn_001190b0

// ===== 0x1190E0 New114E10_1190E0 (was 001190e0_New114E10_1190E0.cpp) =====
// 0x1190E0 New114E10_1190E0(owner): allocates 0x2C0 bytes (func_2023C0 (0x2023C0)(0x2C0, 2)),
// constructs it with func_114E10 (0x114E10)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001190e0 {
PS2X_DECOMP(0x1190E0, New114E10_1190E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x2C0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x114E10u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001190e0

// ===== 0x119128 Destroy_119128 (was 00119128_Destroy_119128.cpp) =====
// 0x119128 Destroy_119128(obj, flags): a destructor: vtables +0x3C = 0x68AD30 and +0x34 = 0x68AD50, frees
// +0x208 (left as it is) and +0x2B4 (then 0) when set (func_2022E0 (0x2022E0)), func_1969C0 (0x1969C0)(obj + 0xA8,
// 2), then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00119128 {
PS2X_DECOMP(0x119128, Destroy_119128, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t a = g.ld32(obj + 0x208);
    g.st32(obj + 0x3C, 0x68AD30u);
    g.st32(obj + 0x34, 0x68AD50u);
    if (a != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {a});
    if (g.ld32(obj + 0x2B4) != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x2B4)});
        g.st32(obj + 0x2B4, 0);
    }
    call(rdram, ctx, runtime, 0x1969C0u, {obj + 0xA8, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00119128

// ===== 0x1191B0 SetFloat230_1191B0 (was 001191b0_SetFloat230_1191B0.cpp) =====
// 0x1191B0 SetFloat230_1191B0(obj, f12): the float at +0x230 of the object = the float argument (f12).
#include "ps2x_decomp.h"
namespace fn_001191b0 {
PS2X_DECOMP(0x1191B0, SetFloat230_1191B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x230, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_001191b0

// ===== 0x1191B8 Call24EAA0Ex_1191B8 (was 001191b8_Call24EAA0Ex_1191B8.cpp) =====
// 0x1191B8 Call24EAA0Ex_1191B8(obj, p, q): *buf (float) = (obj->+0x40 + 0x10)->+0x30 (float) - obj->+0x210 (float),
// then buf->+4 (float) = (obj->+0x40 + 0x10)->+0x34 (float) - obj->+0x214 (float), then buf->+8 (float) = (obj->+0x40
// + 0x10)->+0x38 (float) - obj->+0x218 (float), then 0x24EAA0(buf), then *p (float) = its float result, then *q
// (float) = (obj->+0x94 (float) + obj->+0x228 (float)), then f0 (returned) = (obj->+0x94 (float) + obj->+0x228
// (float)); v0 stays what that call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001191b8 {
PS2X_DECOMP(0x1191B8, Call24EAA0Ex_1191B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const Frame frame(ctx, 0x50); // its stack frame (buffers the callees fill)
    const uint32_t t1 = g.ld32(obj + 0x40) + 0x10;
    const float t2 = g.ldf(t1 + 0x30);
    const float t3 = g.ldf(obj + 0x210);
    const float t4 = g.ldf(obj + 0x214);
    const float t5 = FPU_SUB_S(t2, t3);
    const float t6 = g.ldf(obj + 0x218);
    g.stf(frame.at(0), t5);
    const float t7 = g.ldf(t1 + 0x34);
    const float t8 = FPU_SUB_S(t7, t4);
    g.stf(frame.at(4), t8);
    const float t9 = g.ldf(t1 + 0x38);
    const float t10 = FPU_SUB_S(t9, t6);
    g.stf(frame.at(8), t10);
    call(rdram, ctx, runtime, 0x24EAA0u, {frame.at(0)});
    const float fres = ctx->f[0];
    g.stf(p, fres);
    const float t11 = g.ldf(obj + 0x228);
    const float t12 = g.ldf(obj + 0x94);
    const float t13 = FPU_ADD_S(t12, t11);
    g.stf(q, t13);
    ctx->f[0] = t13;
    retVoid(ctx);
}
} // namespace fn_001191b8

// ===== 0x119248 CallVec3NormalizeEx_119248 (was 00119248_CallVec3NormalizeEx_119248.cpp) =====
// 0x119248 CallVec3NormalizeEx_119248(obj): *buf (64-bit) = obj->+0x40->+0x20 (8 bytes), then buf->+8 =
// obj->+0x40->+0x28, then Vec3Normalize (0x24EA20)(obj + 0x1E8, buf, obj->+0x40->+0x28), then obj->+0x200 (float) =
// (FPU_NEG_S((obj->+0x1E8 (float) * obj->+0x40->+0x40 (float)) + (obj->+0x1EC (float) * obj->+0x40->+0x44 (float)) +
// (obj->+0x1F0 (float) * obj->+0x40->+0x48 (float)))), then f0 (returned) = (FPU_NEG_S((obj->+0x1E8 (float) *
// obj->+0x40->+0x40 (float)) + (obj->+0x1EC (float) * obj->+0x40->+0x44 (float)) + (obj->+0x1F0 (float) *
// obj->+0x40->+0x48 (float)))); v0 stays what that call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00119248 {
PS2X_DECOMP(0x119248, CallVec3NormalizeEx_119248, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40); // its stack frame (buffers the callees fill)
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x20);
    const uint32_t t3 = g.ld32(t1 + 0x28);
    g.stu64(frame.at(0), t2);
    g.st32(frame.at(8), t3);
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x1E8, frame.at(0), t3});
    const float t4 = g.ldf(t1 + 0x40);
    const float t5 = g.ldf(t1 + 0x44);
    const float t6 = g.ldf(obj + 0x1E8);
    const float t7 = g.ldf(obj + 0x1EC);
    const float t8 = FPU_MUL_S(t6, t4);
    const float t9 = g.ldf(t1 + 0x48);
    const float t10 = FPU_MUL_S(t7, t5);
    const float t11 = g.ldf(obj + 0x1F0);
    const float t12 = FPU_MUL_S(t11, t9);
    const float t13 = FPU_ADD_S(t8, t10);
    const float t14 = FPU_ADD_S(t13, t12);
    const float t15 = FPU_NEG_S(t14);
    g.stf(obj + 0x200, t15);
    ctx->f[0] = t15;
    retVoid(ctx);
}
} // namespace fn_00119248

// ===== 0x1192E0 SnapCamera_1192E0 (was 001192e0_SnapCamera_1192E0.cpp) =====
// 0x1192E0 SnapCamera_1192E0(camera): a method (reached through the table at 0x68ADAC; funcs2 starts it 4 words early
// at
// 0x1192D0, a dead delay slot). Sets +0x50. While +0x238, the camera jumps to its set matrix +0x110 (right, up, at,
// position +0x140): into *+0x40's matrix +0x10 and the last good matrix +0x190, with the camera +0xD4, eye +0xE0 and
// look point +0xEC at its position, and a reset (+0x20C). A fixed cut waiting (+0x280 without +0x288) takes the look
// point as its point +0x274 (+0x284). Returns what the game leaves in v0: +0x288 when +0x280, else 0.
#include "ps2x_decomp.h"
namespace fn_001192e0 {
PS2X_DECOMP(0x1192E0, SnapCamera_1192E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    g.st32(self + 0x50, 1);
    if (g.ld32(self + 0x238) != 0)
    {
        const uint32_t matrix = g.ld32(self + 0x40) + 0x10;
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.stu64(matrix + o, g.ldu64(self + 0x110 + o));
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.stu64(self + 0x190 + o, g.ldu64(self + 0x110 + o));
        for (uint32_t at : {0xD4u, 0xE0u, 0xECu})
        {
            g.stu64(self + at, g.ldu64(self + 0x140));
            g.st32(self + at + 8, g.ld32(self + 0x148));
        }
        g.st32(self + 0x20C, 1);
    }
    uint32_t v0 = g.ld32(self + 0x280);
    if (v0 != 0)
    {
        v0 = g.ld32(self + 0x288);
        if (v0 == 0)
        {
            g.stu64(self + 0x274, g.ldu64(self + 0xEC));
            g.st32(self + 0x27C, g.ld32(self + 0xF4));
            g.st32(self + 0x284, 1);
        }
    }
    ret(ctx, v0);
}
} // namespace fn_001192e0

// ===== 0x119480 HandleMessage_119480 (was 00119480_HandleMessage_119480.cpp) =====
// 0x119480 HandleMessage_119480(obj, msg): the base class (func_111A68 (0x111A68)(obj, msg)); then when msg->+0 is
// obj->+0x60, calls obj's virtual method at vtable (+0x34) +0x58
#include "ps2x_decomp.h"
namespace fn_00119480 {
PS2X_DECOMP(0x119480, HandleMessage_119480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x111A68u);
    const uint32_t id = g.ld32(obj + 0x60);
    setReg(ctx, 2, id);
    if (g.ld32(msg) == id)
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta});
    }
    retVoid(ctx);
}
} // namespace fn_00119480

// ===== 0x1194D8 SaveVecEC (was 001194d8_SaveVecEC.cpp) =====
// 0x1194D8 SaveVecEC(obj): when obj+0x280 is set, copies the 12 bytes at obj+0xEC to obj+0x274 and sets +0x284 = 1,
// +0x288 = 0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001194d8 {
PS2X_DECOMP(0x1194D8, SaveVecEC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x280) != 0)
    {
        const uint64_t v = g.ldu64(obj + 0xEC);
        const uint32_t w = g.ld32(obj + 0xF4);
        g.stu64(obj + 0x274, v);
        g.st32(obj + 0x27C, w);
        g.st32(obj + 0x284, 1);
        g.st32(obj + 0x288, 0);
    }
    ret(ctx, 1);
}
} // namespace fn_001194d8

// ===== 0x119510 MakeTarget_119510 (was 00119510_MakeTarget_119510.cpp) =====
// 0x119510 MakeTarget_119510(obj): by the kind +0x1E4: kinds 0 and 1 replace the buffer +0x2B4 (freed with
// func_2022E0 (0x2022E0) when set) by a new 12-byte one (func_2023C0 (0x2023C0)(12, 2)) holding the 12 bytes at
// +0xEC; kind 2 by a new 16-byte one holding those 12 bytes and the float +0x230; other kinds leave it; returns
// +0x2B4
#include "ps2x_decomp.h"
namespace fn_00119510 {
PS2X_DECOMP(0x119510, MakeTarget_119510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t kind = static_cast<int32_t>(g.ld32(obj + 0x1E4));
    if (kind >= 0 && kind <= 2)
    {
        const uint32_t size = kind == 2 ? 0x10u : 0xCu;
        const uint32_t old = g.ld32(obj + 0x2B4);
        if (old != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {old});
            g.st32(obj + 0x2B4, 0);
        }
        const uint32_t buf = call(rdram, ctx, runtime, 0x2023C0u, {size, 2});
        g.st32(obj + 0x2B4, buf);
        const uint32_t f = g.ld32(obj + 0x230);
        if (kind == 2)
            ctx->f[0] = g.ldf(obj + 0x230);
        const uint64_t pos = g.ldu64(obj + 0xEC);
        const uint32_t z = g.ld32(obj + 0xF4);
        setReg64(ctx, 3, pos);
        g.stu64(buf, pos);
        g.st32(buf + 8, z);
        if (kind == 2)
            g.st32(buf + 0xC, f);
    }
    else
        setReg(ctx, 3, static_cast<uint32_t>(kind));
    ret(ctx, g.ld32(obj + 0x2B4));
}
} // namespace fn_00119510

// ===== 0x1195E8 SizeForKind1E4 (was 001195e8_SizeForKind1E4.cpp) =====
// 0x1195E8 SizeForKind1E4(obj): by obj+0x1E4 (signed): 0 or 1 gives 12, 2 gives 16, anything else 0.
#include "ps2x_decomp.h"
namespace fn_001195e8 {
PS2X_DECOMP(0x1195E8, SizeForKind1E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t k = static_cast<int32_t>(g.ld32(arg(ctx, 0) + 0x1E4));
    ret(ctx, k < 0 ? 0 : k < 2 ? 12 : k == 2 ? 16 : 0);
}
} // namespace fn_001195e8

// ===== 0x119620 SetTarget_119620 (was 00119620_SetTarget_119620.cpp) =====
// 0x119620 SetTarget_119620(obj, src, size): for a kind (+0x1E4) of 0 or 1 with size 12, or kind 2 with size 16,
// the 12 bytes at src are copied to +0xD4 and passed along +0xD4 -> +0xE0 -> +0xEC -> +0x1C0 (kind 2 also sets the
// float +0x230 = src->+0xC); then when +0x280 is set, +0x284 = 0 and +0x288 = 1; returns 1
#include "ps2x_decomp.h"
namespace fn_00119620 {
PS2X_DECOMP(0x119620, SetTarget_119620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1), size = arg(ctx, 2);
    const int32_t kind = static_cast<int32_t>(g.ld32(obj + 0x1E4));
    const auto copy12 = [&](uint32_t to, uint32_t from)
    {
        g.stu64(to, g.ldu64(from)); // ldl/ldr + sdl/sdr: 8 bytes at any alignment
        g.st32(to + 8, g.ld32(from + 8));
    };
    const bool take = (kind == 0 || kind == 1) ? size == 12 : (kind == 2 && size == 16);
    if (take)
    {
        copy12(obj + 0xD4, src);
        copy12(obj + 0xE0, obj + 0xD4);
        copy12(obj + 0xEC, obj + 0xE0);
        copy12(obj + 0x1C0, obj + 0xEC);
        if (kind == 2)
        {
            ctx->f[0] = g.ldf(src + 0xC);
            g.stf(obj + 0x230, ctx->f[0]);
        }
    }
    if (g.ld32(obj + 0x280) != 0)
    {
        g.st32(obj + 0x284, 0);
        g.st32(obj + 0x288, 1);
    }
    ret(ctx, 1);
}
} // namespace fn_00119620

// ===== 0x119748 StaticConstructors_119748 (was 00119748_StaticConstructors_119748.cpp) =====
// 0x119748 StaticConstructors_119748(): runs the static constructors of one source file: func_119038 (0x119038)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00119748 {
PS2X_DECOMP(0x119748, StaticConstructors_119748, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x119038u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00119748

// ===== 0x119768 StaticDestructors_119768 (was 00119768_StaticDestructors_119768.cpp) =====
// 0x119768 StaticDestructors_119768(): runs the static destructors of one source file: func_119038 (0x119038)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00119768 {
PS2X_DECOMP(0x119768, StaticDestructors_119768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x119038u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00119768

// ===== 0x119788 UpdateFreeCamera_119788 (was 00119788_UpdateFreeCamera_119788.cpp) =====
// 0x119788 UpdateFreeCamera_119788(obj, f12 = dt): moves the free (debug) camera frame +0x40 by five input
// values, each read through its handle (+0xB8 mode, +0x98 turn, +0xA0 pitch/move, +0xA8 side, +0xB0 up) with
// NotifyAndRelease_1FF460 (0x1FF460) into the 2nd word of a {handle, 0} pair; the last four get a dead zone (|v| <
// 0.5
// reads as 0). With the frame's matrix (RwFrameGetLTM_226528 (0x226528)): when the mode value is below -0.9 it moves
// along "at" by dt * pitch * +0x90 (Destroy24BCD0And2264B8_226760 (0x226760), combine 2) and turns about Y by
// dt * turn * +0x8C (RwFrameRotate_2267D8 (0x2267D8)); otherwise it turns about X by dt * pitch * +0x8C and about Z
// by
// dt * turn * +0x8C. Then it moves along "up" by dt * up * +0x94 and along "right" by dt * side * +0x94.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00119788 {
PS2X_DECOMP(0x119788, UpdateFreeCamera_119788, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    const uint32_t vec = frame.at(0);
    const uint32_t kNone = 0x701A70u; // the empty handle
    // value i through the handle at +handleAt; 0 when there is none
    auto read = [&](uint32_t i, uint32_t handleAt) {
        const uint32_t pair = frame.at(0x10 + 0x10 * i);
        const uint32_t handle = g.ld32(obj + handleAt);
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        if (handle != g.ld32(kNone) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {pair});
        return g.ld32(pair + 4);
    };
    // a value with the dead zone: -0.5 < v < 0.5 reads as 0
    auto deadZone = [&](uint32_t i, uint32_t handleAt) {
        const uint32_t word = read(i, handleAt);
        if (word == 0)
            return 0.0f;
        const float v = asFloat(word);
        ctx->f[0] = 0.5f;
        if (!setCC(ctx, FPU_C_LT_S(v, ctx->f[0])))
            return v;
        ctx->f[0] = -0.5f;
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], v)))
            return v;
        return 0.0f;
    };
    bool rotateMode = true;
    const uint32_t mode = read(0, 0xB8);
    if (mode != 0)
    {
        ctx->f[0] = asFloat(0xBF666666u); // -0.9
        if (setCC(ctx, FPU_C_LT_S(asFloat(mode), ctx->f[0])))
            rotateMode = false;
    }
    const float turn = deadZone(1, 0x98);
    const float pitch = deadZone(2, 0xA0);
    const float side = deadZone(3, 0xA8);
    const float up = deadZone(4, 0xB0);
    const uint32_t camFrame = g.ld32(obj + 0x40);
    if (camFrame == 0)
    {
        ret(ctx, g.ld32(frame.at(0x54))); // v0: the last value's word
        return;
    }
    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {camFrame});
    if (ltm == 0)
    {
        ret(ctx, 0);
        return;
    }
    // moves the frame along axis (a vector in the matrix) by k
    auto move = [&](uint32_t axis, float k) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(vec + o, FPU_MUL_S(g.ldf(axis + o), k));
        call(rdram, ctx, runtime, 0x226760u, {camFrame, vec, 2});
    };
    auto rotate = [&](uint32_t axis, float amount) {
        ctx->f[12] = FPU_MUL_S(FPU_MUL_S(dt, amount), g.ldf(obj + 0x8C));
        call(rdram, ctx, runtime, 0x2267D8u, {camFrame, axis, 1});
    };
    const uint32_t kAxisX = 0x68AE20u, kAxisY = 0x68AE10u, kAxisZ = 0x68AE30u;
    if (!rotateMode)
    {
        move(ltm + 0x20, FPU_MUL_S(FPU_MUL_S(dt, pitch), g.ldf(obj + 0x90)));
        rotate(kAxisY, turn);
    }
    else
    {
        rotate(kAxisX, pitch);
        rotate(kAxisZ, turn);
    }
    move(ltm + 0x10, FPU_MUL_S(FPU_MUL_S(dt, up), g.ldf(obj + 0x94)));
    move(ltm + 0x00, FPU_MUL_S(FPU_MUL_S(dt, side), g.ldf(obj + 0x94)));
    retVoid(ctx);
}
} // namespace fn_00119788

// ===== 0x119B88 ReadRecords_119B88 (was 00119b88_ReadRecords_119B88.cpp) =====
// 0x119B88 ReadRecords_119B88(obj, x): the base reader func_111670 (0x111670)(obj, x); the records that
// func_1FC700 (0x1FC700)(&c, x, *0x701A68) finds are only stepped over; then for the records of func_1FC700(&cursor,
// x,
// *0x6B4538), switched on r->+4 (the jump table at 0x68AE50): kinds 0-2 the floats +0x8C, +0x90, +0x94, kinds 3-7
// func_1FF380 (0x1FF380)(obj + 0x98 / + 0xA0 / + 0xA8 / + 0xB0 / + 0xB8, r + 8, 0x68AE40)
#include "ps2x_decomp.h"
namespace fn_00119b88 {
PS2X_DECOMP(0x119B88, ReadRecords_119B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t first = frame.at(0), cursor = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        const uint32_t r = g.ld32(first);
        g.st32(first, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4538u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68AE50
            {
            case 0:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x8C, ctx->f[0]);
                break;
            case 1:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x90, ctx->f[0]);
                break;
            case 2:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x94, ctx->f[0]);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x98 + 8 * (g.ld32(r + 4) - 3), r + 8, 0x68AE40u});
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
} // namespace fn_00119b88

// ===== 0x119D30 FileStatics_119D30 (was 00119d30_FileStatics_119D30.cpp) =====
// 0x119D30 FileStatics_119D30(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4538 = func_1FC9A8 (0x1FC9A8)(0x68AF28) and the
// pool
// at 0x6B4540 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68AF28, New119DF0_119DA8 (0x119DA8), 0xC0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00119d30 {
PS2X_DECOMP(0x119D30, FileStatics_119D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4538u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68AF28u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4540u, 0x68AF28u, 0x119DA8u, 0xC0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4540u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00119d30

// ===== 0x119DA8 New119DF0_119DA8 (was 00119da8_New119DF0_119DA8.cpp) =====
// 0x119DA8 New119DF0_119DA8(owner): allocates 0xC0 bytes (func_2023C0 (0x2023C0)(0xC0, 2)),
// constructs it with func_119DF0 (0x119DF0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00119da8 {
PS2X_DECOMP(0x119DA8, New119DF0_119DA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xC0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x119DF0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00119da8

// ===== 0x119DF0 Construct_119DF0 (was 00119df0_Construct_119DF0.cpp) =====
// 0x119DF0 Construct_119DF0(obj, a1): a constructor: func_111890 (0x111890)(obj, a1, 1), vtables +0x34 =
// 0x68AE90 and +0x3C = 0x68AE70, +0x8C = 60.0f, +0x90 and +0x94 = 10.0f, the members at +0x98, +0xA0, +0xA8, +0xB0,
// +0xB8 set up (func_1FEF98 (0x1FEF98)); returns obj
#include "ps2x_decomp.h"
namespace fn_00119df0 {
PS2X_DECOMP(0x119DF0, Construct_119DF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    ctx->f[1] = 10.0f;
    ctx->f[0] = 60.0f;
    g.st32(o + 0x34, 0x68AE90u);
    g.stf(o + 0x8C, 60.0f);
    g.stf(o + 0x94, 10.0f);
    g.stf(o + 0x90, 10.0f);
    g.st32(o + 0x3C, 0x68AE70u);
    for (uint32_t at = 0x98; at <= 0xB8; at += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00119df0

// ===== 0x119E78 Destroy_119E78 (was 00119e78_Destroy_119E78.cpp) =====
// 0x119E78 Destroy_119E78(obj, flags): a destructor: vtables +0x3C = 0x68AE70 and +0x34 = 0x68AE90, func_1FEB08
// (0x1FEB08) on the members at +0x98, +0xA0, +0xA8, +0xB0, +0xB8, the member destructors func_1FEFB0
// (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00119e78 {
PS2X_DECOMP(0x119E78, Destroy_119E78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68AE70u);
    g.st32(obj + 0x34, 0x68AE90u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x98});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xA0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xA8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xB0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xB8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xB0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xA8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xA0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x98, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00119e78

// ===== 0x119F68 ClearTwoOut_119F68 (was 00119f68_ClearTwoOut_119F68.cpp) =====
// 0x119F68 ClearTwoOut_119F68(obj, p): writes 0 to *obj and *p.
#include "ps2x_decomp.h"
namespace fn_00119f68 {
PS2X_DECOMP(0x119F68, ClearTwoOut_119F68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    g.st32(obj, 0);
    g.st32(p, 0);
    retVoid(ctx);
}
} // namespace fn_00119f68

// ===== 0x119F78 StaticConstructors_119F78 (was 00119f78_StaticConstructors_119F78.cpp) =====
// 0x119F78 StaticConstructors_119F78(): runs the static constructors of one source file: func_119D30 (0x119D30)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00119f78 {
PS2X_DECOMP(0x119F78, StaticConstructors_119F78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x119D30u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00119f78

// ===== 0x119F98 StaticDestructors_119F98 (was 00119f98_StaticDestructors_119F98.cpp) =====
// 0x119F98 StaticDestructors_119F98(): runs the static destructors of one source file: func_119D30 (0x119D30)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00119f98 {
PS2X_DECOMP(0x119F98, StaticDestructors_119F98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x119D30u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00119f98

// ===== 0x119FB8 ReadRecords_119FB8 (was 00119fb8_ReadRecords_119FB8.cpp) =====
// 0x119FB8 ReadRecords_119FB8(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6B4550) after func_13BF68 (0x13BF68)(obj,
// x)):
// kind 0 gives func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44, r + 8, 0x68AFA0), kinds 1 and 2 func_1FF380 (0x1FF380)
// (obj + 0x4C / + 0x54, r + 8, 0x68AFB0 / 0x68AFA0), kinds 3-5 the floats +0x5C, +0x60, +0x64
#include "ps2x_decomp.h"
namespace fn_00119fb8 {
PS2X_DECOMP(0x119FB8, ReadRecords_119FB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4550u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68AFC0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, r + 8, 0x68AFA0u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, r + 8, 0x68AFB0u});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x54, r + 8, 0x68AFA0u});
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x5C, ctx->f[0]);
                break;
            case 4:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x60, ctx->f[0]);
                break;
            case 5:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x64, ctx->f[0]);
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
} // namespace fn_00119fb8

// ===== 0x11A0E8 BuildSplineTangents_11A0E8 (was 0011a0e8_BuildSplineTangents_11A0E8.cpp) =====
// 0x11A0E8 BuildSplineTangents_11A0E8(obj): gathers the path's nodes (the first through the handle +0xA0, each next
// through its handle +0x54, NotifyAndRelease_1FF460 (0x1FF460) into the 2nd word of a {handle, 0} pair; at most 50)
// on
// the stack, then gives each node i two tangents from its neighbours' frames (+0x40; the previous and next node, held
// at the ends): the position (+0x40) difference made unit length (Vec3Normalize_24EA20 (0x24EA20)) into +0x68 and
// +0x74, and the +0x30 difference into +0x80 and +0x8C. Last, for each pair of nodes i, i + 1 the outgoing tangents
// of
// i (+0x74, +0x8C) and the incoming ones of i + 1 (+0x68, +0x80) are scaled by the distances between them
// (Vec3Length_24EAA0 (0x24EAA0)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011a0e8 {
PS2X_DECOMP(0x11A0E8, BuildSplineTangents_11A0E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x180);
    const uint32_t list = frame.at(0), firstPair = frame.at(0xD0), pair = frame.at(0xE0), dir = frame.at(0xF0);
    const uint32_t kNone = 0x701A70u; // the empty handle
    // the node the handle names, through the pair at `at`
    auto follow = [&](uint32_t at, uint32_t handle) {
        g.st32(at + 0, handle);
        g.st32(at + 4, 0);
        if (handle != g.ld32(kNone) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {at});
        return g.ld32(at + 4);
    };
    int32_t count = 0;
    uint32_t node = follow(firstPair, g.ld32(obj + 0xA0));
    bool roomLeft = true;
    if (node != 0)
    {
        g.st32(list, node);
        for (;;)
        {
            ++count;
            node = follow(pair, g.ld32(node + 0x54));
            if (node == 0)
                break;
            roomLeft = count < 50;
            if (!roomLeft)
                break;
            g.st32(list + 4 * count, node);
        }
    }
    const int32_t last = count - 1;
    auto at = [&](int32_t i) { return g.ld32(list + 4 * i); };
    // to - from of a frame vector, into v
    auto diff = [&](uint32_t v, uint32_t to, uint32_t from, uint32_t offset) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_SUB_S(g.ldf(g.ld32(to + 0x40) + offset + o), g.ldf(g.ld32(from + 0x40) + offset + o)));
    };
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    for (int32_t i = 0; i < count; ++i)
    {
        const int32_t next = i + 1 < count ? i + 1 : last;
        const int32_t prev = i - 1 > -1 ? i - 1 : 0;
        diff(dir, at(next), at(prev), 0x40);
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        copy3(at(i) + 0x68, dir);
        copy3(at(i) + 0x74, dir);
        setReg64(ctx, 7, g.ld64(dir)); // a3: left by the copy
        diff(dir, at(next), at(prev), 0x30);
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        copy3(at(i) + 0x80, dir);
        copy3(at(i) + 0x8C, dir);
        setReg64(ctx, 6, g.ld64(dir)); // a2 / a3: left by the copy
        setReg(ctx, 7, g.ld32(dir + 8));
    }
    if (last <= 0)
    {
        ret(ctx, count == 0 ? 1u : at(0)); // v0: left (the room check, or the node)
        return;
    }
    // scales v (12 bytes) by k
    auto scale = [&](uint32_t v, float k) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), k));
    };
    for (int32_t i = 0; i < last; ++i)
    {
        const int32_t next = i + 1;
        diff(pair, at(next), at(i), 0x40);
        setReg(ctx, 5, g.ld32(at(i) + 0x40)); // a1: left
        call(rdram, ctx, runtime, 0x24EAA0u, {pair});
        const float span = ctx->f[0];
        scale(at(i) + 0x74, span);
        scale(at(next) + 0x68, span);
        diff(pair, at(next), at(i), 0x30);
        setReg(ctx, 5, g.ld32(at(i) + 0x40));
        call(rdram, ctx, runtime, 0x24EAA0u, {pair});
        const float span2 = ctx->f[0];
        scale(at(i) + 0x8C, span2);
        scale(at(next) + 0x80, span2);
    }
    ret(ctx, 0);
}
} // namespace fn_0011a0e8

// ===== 0x11A530 BlendCameraShot_11A530 (was 0011a530_BlendCameraShot_11A530.cpp) =====
// 0x11A530 BlendCameraShot_11A530(cam, f12 = dt): moves a camera between two shots, from +0xA8 to +0xAC. While the
// delay +0xB0
// runs down (and +0xF0 is set) it eases its eye +0xF8 and target +0x104 (by +0xF4 a step) toward the first shot's
// matrix. Then the time +0xC4 runs to +0xC0 at the first shot's speed +0x60 (blended toward the second's): the FOV
// blends between their +0x64 (SetFov_111B18), the matrix rotation by slerp of the quaternions +0xC8 and +0xD8
// (angle +0xE8, 1 / sin +0xEC), and with +0xF0 the eye and target follow a Hermite curve between the shots' points
// (tangents +0x68 / +0x74 and +0x80 / +0x8C) and the matrix is rebuilt to look along them; without +0xF0 the eye
// moves from the first shot's point at the velocity +0xB4. The matrix is relinked (func_2264B8); at the end of the
// time the second shot starts (StartShot_11B380), and with no shot left the message +0x98 is queued
// (func_1FF098 on +0x38). v0 and f0 are left as the game leaves them.PS2RECOMP-QUIRK: the compares follow IEEE rules
// as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011a530 {
PS2X_DECOMP(0x11A530, BlendCameraShot_11A530, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xE0);
    const uint32_t a = frame.at(0), b = frame.at(0x10), c = frame.at(0x20), d = frame.at(0x30);
    // eye +0xF8 and target +0x104 eased toward these, by +0xF4 (the target's gap kept at `gapAt`)
    auto ease = [&](float px, float py, float pz, float tx, float ty, float tz, uint32_t gapAt) {
        const float rate = g.ldf(cam + 0xF4);
        const float ex = g.ldf(cam + 0xF8), ey = g.ldf(cam + 0xFC), ez = g.ldf(cam + 0x100);
        g.stf(cam + 0xF8, FPU_ADD_S(ex, FPU_MUL_S(FPU_SUB_S(px, ex), rate)));
        g.stf(cam + 0xFC, FPU_ADD_S(ey, FPU_MUL_S(FPU_SUB_S(py, ey), rate)));
        g.stf(cam + 0x100, FPU_ADD_S(ez, FPU_MUL_S(FPU_SUB_S(pz, ez), rate)));
        const float ax = g.ldf(cam + 0x104), ay = g.ldf(cam + 0x108), az = g.ldf(cam + 0x10C);
        const float gx = FPU_SUB_S(tx, ax), gy = FPU_SUB_S(ty, ay), gz = FPU_SUB_S(tz, az);
        g.stf(gapAt, gx);
        g.stf(gapAt + 4, gy);
        g.stf(gapAt + 8, gz);
        g.stf(cam + 0x104, FPU_ADD_S(ax, FPU_MUL_S(gx, rate)));
        g.stf(cam + 0x10C, FPU_ADD_S(az, FPU_MUL_S(gz, rate)));
        g.stf(cam + 0x108, FPU_ADD_S(ay, FPU_MUL_S(gy, rate)));
    };
    auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    // eye and target into the frame, then its matrix rebuilt to look along at (+0x30) with right (+0x10) and up (+0x20)
    auto look = [&]() {
        copy3(call(rdram, ctx, runtime, 0x13C330u, {cam}), cam + 0xF8);
        copy3(call(rdram, ctx, runtime, 0x13C3C0u, {cam}), cam + 0x104);
        const uint32_t m = g.ld32(cam + 0x40);
        const uint32_t right = m + 0x10, up = m + 0x20, at = m + 0x30;
        call(rdram, ctx, runtime, 0x24EA20u, {at, at});
        g.stf(right, FPU_SUB_S(FPU_MUL_S(g.ldf(up + 4), g.ldf(at + 8)), FPU_MUL_S(g.ldf(up + 8), g.ldf(at + 4))));
        {
            const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
            const float tx = g.ldf(at), ty = g.ldf(at + 4), tz = g.ldf(at + 8);
            g.stf(right + 4, FPU_SUB_S(FPU_MUL_S(uz, tx), FPU_MUL_S(ux, tz)));
            g.stf(right + 8, FPU_SUB_S(FPU_MUL_S(ux, ty), FPU_MUL_S(uy, tx)));
        }
        call(rdram, ctx, runtime, 0x24EA20u, {right, right});
        const float tx = g.ldf(at), ty = g.ldf(at + 4), tz = g.ldf(at + 8);
        const float ry = g.ldf(right + 4), rz = g.ldf(right + 8);
        g.stf(up, FPU_SUB_S(FPU_MUL_S(ty, rz), FPU_MUL_S(tz, ry)));
        const float rx = g.ldf(right);
        g.stf(up + 8, FPU_SUB_S(FPU_MUL_S(tx, ry), FPU_MUL_S(ty, rx)));
        g.stf(up + 4, FPU_SUB_S(FPU_MUL_S(tz, rx), FPU_MUL_S(tx, rz)));
    };

    const uint32_t from = g.ld32(cam + 0xA8);
    if (from == 0)
    {
        ret(ctx, frame.at(0x70));
        return;
    }
    // the delay first
    g.stf(frame.at(0x70), 0.0f);
    g.stf(frame.at(0x74), FPU_SUB_S(g.ldf(cam + 0xB0), dt));
    const uint32_t pick = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(frame.at(0x74)))) ? frame.at(0x74) : frame.at(0x70);
    ctx->f[0] = g.ldf(pick);
    g.stf(cam + 0xB0, ctx->f[0]);
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], 0.0f)))
    {
        if (g.ld32(cam + 0xF0) == 0)
        {
            ret(ctx, 0);
            return;
        }
        // waiting: ease toward the first shot
        copy3(a, g.ld32(from + 0x40) + 0x40);
        copy3(b, g.ld32(from + 0x40) + 0x30);
        ease(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(b), g.ldf(b + 4), g.ldf(b + 8), c);
        look();
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)});
        retVoid(ctx);
        return;
    }

    // the time runs on at the shot's speed
    const uint32_t to = g.ld32(cam + 0xAC);
    {
        float speed = g.ldf(from + 0x60);
        const float time = g.ldf(cam + 0xC4);
        if (g.ld32(cam + 0xF0) != 0 && to != 0)
            speed = FPU_ADD_S(speed, FPU_MUL_S(FPU_DIV_S(time, g.ldf(cam + 0xC0)), FPU_SUB_S(g.ldf(to + 0x60), speed)));
        g.stf(cam + 0xC4, FPU_ADD_S(time, FPU_MUL_S(speed, dt)));
        if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0xC0), g.ldf(cam + 0xC4))))
            g.stf(cam + 0xC4, g.ldf(cam + 0xC0));
    }
    const float length = g.ldf(cam + 0xC0);
    if (!setCC(ctx, FPU_C_EQ_S(length, 0.0f)) && to != 0)
    {
        // the FOV, then the rotation by slerp
        const float t = FPU_DIV_S(g.ldf(cam + 0xC4), length);
        const float fov = g.ldf(g.ld32(cam + 0xA8) + 0x64);
        ctx->f[12] = FPU_ADD_S(fov, FPU_MUL_S(t, FPU_SUB_S(g.ldf(to + 0x64), fov)));
        call(rdram, ctx, runtime, 0x111B18u, {cam});
        const float angle = g.ldf(cam + 0xE8);
        if (!setCC(ctx, FPU_C_EQ_S(angle, 0.0f)))
        {
            ctx->f[12] = FPU_MUL_S(angle, t);
            call(rdram, ctx, runtime, 0x26C590u, {});
            const float sinA = ctx->f[0];
            ctx->f[12] = FPU_MUL_S(g.ldf(cam + 0xE8), FPU_SUB_S(1.0f, t));
            call(rdram, ctx, runtime, 0x26C590u, {});
            const float sinB = ctx->f[0];
            const float inv = g.ldf(cam + 0xEC);
            float q[4];
            for (uint32_t k = 0; k < 4; ++k)
            {
                const float p0 = FPU_MUL_S(g.ldf(cam + 0xC8 + 4 * k), sinB);
                const float p1 = FPU_MUL_S(g.ldf(cam + 0xD8 + 4 * k), sinA);
                g.stf(a + 4 * k, p0);
                g.stf(b + 4 * k, p1);
                q[k] = FPU_MUL_S(FPU_ADD_S(p0, p1), inv);
                g.stf(c + 4 * k, q[k]);
            }
            const float x = q[0], y = q[1], z = q[2], w = q[3];
            const float squares = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
            const float norm = FPU_ADD_S(FPU_MUL_S(w, w), squares);
            const float s = FPU_DIV_S(2.0f, norm);
            const float xs = FPU_MUL_S(x, s), ys = FPU_MUL_S(y, s), zs = FPU_MUL_S(z, s);
            const float wx = FPU_MUL_S(xs, w), wy = FPU_MUL_S(ys, w), wz = FPU_MUL_S(zs, w);
            const float xx = FPU_MUL_S(x, xs), yy = FPU_MUL_S(y, ys), zz = FPU_MUL_S(z, zs);
            const float yz = FPU_MUL_S(y, zs), xz = FPU_MUL_S(z, xs), xy = FPU_MUL_S(x, ys);
            const float slots[] = {xs, ys, zs, 0, wx, wy, wz, 0, xx, yy, zz, 0, yz, xz, xy};
            for (uint32_t k = 0; k < 15; ++k)
                if (k % 4 != 3)
                    g.stf(d + 4 * k, slots[k]);
            const uint32_t m = g.ld32(cam + 0x40);
            g.stf(m + 0x10, FPU_SUB_S(1.0f, FPU_ADD_S(yy, zz)));
            g.stf(m + 0x14, FPU_ADD_S(xy, wz));
            g.stf(m + 0x18, FPU_SUB_S(xz, wy));
            g.stf(m + 0x20, FPU_SUB_S(xy, wz));
            g.stf(m + 0x24, FPU_SUB_S(1.0f, FPU_ADD_S(zz, xx)));
            g.stf(m + 0x28, FPU_ADD_S(yz, wx));
            g.stf(m + 0x30, FPU_ADD_S(xz, wy));
            g.stf(m + 0x34, FPU_SUB_S(yz, wx));
            g.stf(m + 0x38, FPU_SUB_S(1.0f, FPU_ADD_S(xx, yy)));
            g.stf(m + 0x40, 0.0f);
            g.stf(m + 0x44, 0.0f);
            g.stf(m + 0x48, 0.0f);
            g.st32(m + 0x1C, 3);
        }
    }

    if (g.ld32(cam + 0xF0) != 0)
    {
        const uint32_t first = g.ld32(cam + 0xA8), second = g.ld32(cam + 0xAC);
        if (first != 0 && second != 0)
        {
            // the Hermite curve between the shots' points
            const float t = FPU_DIV_S(g.ldf(cam + 0xC4), g.ldf(cam + 0xC0));
            const float t2 = FPU_MUL_S(t, t), t3 = FPU_MUL_S(t2, t);
            const float three = FPU_MUL_S(t2, 3.0f);
            const float h1 = FPU_ADD_S(FPU_SUB_S(FPU_ADD_S(t3, t3), three), 1.0f);
            const float h2 = FPU_ADD_S(FPU_MUL_S(t3, -2.0f), three);
            const float h3 = FPU_ADD_S(FPU_SUB_S(t3, FPU_ADD_S(t2, t2)), t);
            const float h4 = FPU_SUB_S(t3, t2);
            g.stf(c + 4, h2);
            g.stf(c + 8, h3);
            g.stf(c, h1);
            g.stf(c + 0xC, h4);
            auto curve = [&](uint32_t out, uint32_t p1, uint32_t p2, uint32_t t2At, uint32_t t1At) {
                float v[3];
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(out + 4 * k, v[k] = FPU_MUL_S(g.ldf(p1 + 4 * k), h1));
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(out + 4 * k, v[k] = FPU_ADD_S(v[k], FPU_MUL_S(g.ldf(p2 + 4 * k), h2)));
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(out + 4 * k, v[k] = FPU_ADD_S(v[k], FPU_MUL_S(g.ldf(t2At + 4 * k), h4)));
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(out + 4 * k, v[k] = FPU_ADD_S(v[k], FPU_MUL_S(g.ldf(t1At + 4 * k), h3)));
            };
            curve(a, g.ld32(first + 0x40) + 0x40, g.ld32(second + 0x40) + 0x40, second + 0x68, first + 0x74);
            curve(b, g.ld32(first + 0x40) + 0x30, g.ld32(second + 0x40) + 0x30, second + 0x80, first + 0x8C);
            ease(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(b), g.ldf(b + 4), g.ldf(b + 8), d);
            look();
        }
    }
    else
    {
        // no curve: the first shot's point moved at the velocity +0xB4 for the time
        const float time = g.ldf(cam + 0xC4);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(a + k, FPU_MUL_S(g.ldf(cam + 0xB4 + k), time));
        for (uint32_t k = 0; k < 12; k += 4)
        {
            const uint32_t point = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(cam + 0xA8)});
            g.stf(b + k, FPU_ADD_S(g.ldf(point + k), g.ldf(a + k)));
        }
        copy3(call(rdram, ctx, runtime, 0x13C330u, {cam}), b);
    }

    // relinked; at the end of the time the next shot starts
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)});
    ctx->f[0] = g.ldf(cam + 0xC0);
    if (!setCC(ctx, FPU_C_EQ_S(g.ldf(cam + 0xC4), ctx->f[0])))
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x11B380u, {cam, g.ld32(cam + 0xAC)});
    setReg(ctx, 2, g.ld32(cam + 0xA8));
    if (reg(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(a, g.ld32(cam + 0x98));
    g.st32(a + 4, 0);
    call(rdram, ctx, runtime, 0x1FF098u, {cam + 0x38, a, 0});
    retVoid(ctx);
}
} // namespace fn_0011a530

// ===== 0x11AF38 ReadRecords_11AF38 (was 0011af38_ReadRecords_11AF38.cpp) =====
// 0x11AF38 ReadRecords_11AF38(obj, x): the record reader as in
// ReadRecords_10B550 but on the base reader func_111670 (0x111670)(obj, x) and the records from func_1FC700
// (0x1FC700)
// (&cursor, x, *0x6B4554): kinds 0 and 1 give func_1FF380 (0x1FF380)(obj + 0xA0 / + 0x98, r + 8, 0x68AFA0 /
// 0x68AFB0),
// kinds 2-5 copy r->+8 to +0x90, +0x8C, +0x94, +0x110, kinds 6-8 and 10 the floats +0x114, +0x118, +0x11C, +0xF4,
// kind 9
// the flag +0xF0
#include "ps2x_decomp.h"
namespace fn_0011af38 {
PS2X_DECOMP(0x11AF38, ReadRecords_11AF38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4554u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68AFE0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xA0, r + 8, 0x68AFA0u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x98, r + 8, 0x68AFB0u});
                break;
            case 2:
                g.st32(obj + 0x90, g.ld32(r + 8));
                break;
            case 3:
                g.st32(obj + 0x8C, g.ld32(r + 8));
                break;
            case 4:
                g.st32(obj + 0x94, g.ld32(r + 8));
                break;
            case 5:
                g.st32(obj + 0x110, g.ld32(r + 8));
                break;
            case 6:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x114, ctx->f[0]);
                break;
            case 7:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x118, ctx->f[0]);
                break;
            case 8:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x11C, ctx->f[0]);
                break;
            case 9:
                g.st32(obj + 0xF0, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 10:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0xF4, ctx->f[0]);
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
} // namespace fn_0011af38

// ===== 0x11B0B8 HandleMessage_11B0B8 (was 0011b0b8_HandleMessage_11B0B8.cpp) =====
// 0x11B0B8 HandleMessage_11B0B8(obj, msg): the base handler func_111A68 (0x111A68)(obj, msg); only the
// message obj->+0x60 goes on: func_11A0E8 (0x11A0E8)(obj); the sound +0xA0 goes to func_1FF460 (0x1FF460)(&{sound,
// 0})
// unless it is the "none" sound *0x701A70 or its +0 is 0; with +0x94 set the message {*0x6B4548, 1} is posted
// (func_1FF098 (0x1FF098)(obj + 0x38, &m, 0, &m, 1)); func_11B380 (0x11B380)(obj, the second word of the sound
// request); with +0xF0 set the virtual call +0x34 slot 0x38 gets the matrix +0xA8->+0x40 + 0x10; the 12 bytes at that
// model + 0x40 go to +0xF8 and those at + 0x30 to +0x104; the messages {*0x6B46C8, 0x338324} and {*0x6B46C0,
// 0x338324}
// are posted while +0x8C / +0x90 are 0; last func_1D7588 (0x1D7588) with +0x114, +0x118 when +0x110 is set, else with
// 1.0f, 0.01f
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0011b0b8 {
PS2X_DECOMP(0x11B0B8, HandleMessage_11B0B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t req = frame.at(0), m = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111A68u, {obj, msg});
    if (g.ld32(msg) != g.ld32(obj + 0x60))
    {
        ret(ctx, g.ld32(obj + 0x60));
        return;
    }
    call(rdram, ctx, runtime, 0x11A0E8u, {obj});
    const uint32_t sound = g.ld32(obj + 0xA0);
    g.st32(req, sound);
    g.st32(req + 4, 0);
    if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {req});
    if (g.ld32(obj + 0x94) != 0)
    {
        g.st32(m, g.ld32(0x6B4548u));
        g.st32(m + 4, 1);
        call(rdram, ctx, runtime, 0x1FF098u, {obj + 0x38, m, 0, m, 1});
    }
    call(rdram, ctx, runtime, 0x11B380u, {obj, g.ld32(req + 4)});
    if (g.ld32(obj + 0xF0) != 0)
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
        const uint32_t method = g.ld32(vtable + 0x3C);
        setReg(ctx, 3, vtable);
        setReg(ctx, 6, method);
        call(rdram, ctx, runtime, method, {obj + delta, g.ld32(g.ld32(obj + 0xA8) + 0x40) + 0x10});
    }
    const uint32_t model = g.ld32(g.ld32(obj + 0xA8) + 0x40);
    g.stu64(obj + 0xF8, g.ldu64(model + 0x40));
    g.st32(obj + 0x100, g.ld32(model + 0x48));
    const uint32_t model2 = g.ld32(g.ld32(obj + 0xA8) + 0x40);
    g.stu64(obj + 0x104, g.ldu64(model2 + 0x30));
    g.st32(obj + 0x10C, g.ld32(model2 + 0x38));
    setReg(ctx, 4, g.ld32(model2 + 0x38)); // a0 still holds the last word copied
    for (const uint32_t at : {0x8Cu, 0x90u})
    {
        if (g.ld32(obj + at) != 0)
            continue;
        g.st32(m, g.ld32(at == 0x8C ? 0x6B46C8u : 0x6B46C0u));
        g.st32(m + 4, 0x338324u);
        call(rdram, ctx, runtime, 0x1FF098u, {obj + 0x38, m, 0});
    }
    if (g.ld32(obj + 0x110) != 0)
    {
        ctx->f[13] = g.ldf(obj + 0x118);
        ctx->f[12] = g.ldf(obj + 0x114);
    }
    else
    {
        ctx->f[12] = 1.0f;
        ctx->f[13] = 0.01f;
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1D7588u)), retVoid(ctx)); // a0-a2 as the calls before left them
}
} // namespace fn_0011b0b8

// ===== 0x11B280 StopSounds_11B280 (was 0011b280_StopSounds_11B280.cpp) =====
// 0x11B280 StopSounds_11B280(obj): +0x50 = 0; with a word 1 on the stack: unless +0x8C is set the sound
// *0x6B46C8 and unless +0x90 is set the sound *0x6B46C0 are each sent {handle, &word} (func_1FF460 (0x1FF460)), and
// when +0x94 is set {*0x6B4548, 0}; each unless the handle is the "none" handle *0x701A70 or its word +0 is 0; then
// func_1D7588 (0x1D7588) with 1.0f and the float +0x11C when +0x110 is set
#include "ps2x_decomp.h"
namespace fn_0011b280 {
PS2X_DECOMP(0x11B280, StopSounds_11B280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t word = frame.at(0x10);
    g.st32(word, 1);
    g.st32(obj + 0x50, 0);
    for (const uint32_t at : {0x8Cu, 0x90u})
    {
        if (g.ld32(obj + at) != 0)
            continue;
        const uint32_t handle = g.ld32(at == 0x8Cu ? 0x6B46C8u : 0x6B46C0u);
        setReg(ctx, 4, handle);
        setReg(ctx, 5, word);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), word);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), word});
        }
    }
    if (g.ld32(obj + 0x94) != 0)
    {
        const uint32_t handle = g.ld32(0x6B4548u);
        setReg(ctx, 4, g.ld32(0x701A70u));
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    setReg(ctx, 2, g.ld32(obj + 0x110));
    if (g.ld32(obj + 0x110) == 0)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[12] = 1.0f;
    ctx->f[13] = g.ldf(obj + 0x11C);
    call(rdram, ctx, runtime, 0x1D7588u);
    retVoid(ctx);
}
} // namespace fn_0011b280

// ===== 0x11B380 StartShot_11B380 (was 0011b380_StartShot_11B380.cpp) =====
// 0x11B380 StartShot_11B380(cam, shot): starts a camera shot. +0xA8 = shot and the shot state +0xAC..+0xEC is
// cleared. With a shot, its +0x5C goes to +0xB0 and its field of view +0x64 to SetFov_111B18 (0x111B18), and (unless
// +0xF0) cam's method +0x38 takes the shot's frame. When the shot has a target handle (+0x54) whose answer
// (NotifyAndRelease_1FF460 (0x1FF460)) is an object (+0xAC) farther than the distance at 0x338320 from the shot
// (GetPart40_13C330 (0x13C330)), the distance (+0xC0) and direction (+0xB4, Vec3Normalize_24EA20 (0x24EA20)) to it
// are
// kept, and both frames' rotations (orthonormalised, OrthonormalizeMatrixCall_24B6F0 (0x24B6F0); as quaternions +0xC8
// /
// +0xD8, MatrixToQuat293348_293348 (0x293348)) give the turn angle +0xE8 (twice acos of their dot, kept to -1..1) and
// 1 / sin of it (+0xEC, 1 when 0) for slerping. Last the shot's event (+0x4C) is queued (QueueEntry702898_1FF098
// (0x1FF098) in +0x38).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011b380 {
PS2X_DECOMP(0x11B380, StartShot_11B380, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), shot = arg(ctx, 1);
    const Frame frame(ctx, 0x100);
    const uint32_t msg = frame.at(0), gap = frame.at(0x10), from = frame.at(0x20), to = frame.at(0x60);
    const uint32_t lowest = frame.at(0xA0), cosine = frame.at(0xA4), highest = frame.at(0xA8);
    g.st32(cam + 0xA8, shot);
    for (uint32_t o = 0xAC; o <= 0xEC; o += 4)
        g.st32(cam + o, 0);
    if (shot == 0)
    {
        retVoid(ctx);
        return;
    }
    g.stf(cam + 0xB0, g.ldf(shot + 0x5C));
    ctx->f[12] = g.ldf(shot + 0x64);
    call(rdram, ctx, runtime, 0x111B18u, {cam, shot});
    if (g.ld32(cam + 0xF0) == 0)
    {
        // cam's method +0x38 with the shot's frame (the game has the method in a2)
        const uint32_t vtable = g.ld32(cam + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
        const uint32_t method = g.ld32(vtable + 0x3C);
        setReg(ctx, 2, g.ld32(cam + 0xA8));
        setReg(ctx, 3, vtable);
        setReg(ctx, 6, method);
        call(rdram, ctx, runtime, method, {cam + delta, g.ld32(g.ld32(cam + 0xA8) + 0x40) + 0x10});
    }
    const float zero = 0.0f, one = 1.0f;
    uint32_t queued;
    do
    {
        const uint32_t handle = g.ld32(g.ld32(cam + 0xA8) + 0x54);
        if (handle == 0)
            break;
        g.st32(msg, handle);
        g.st32(msg + 4, 0);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        const uint32_t target = g.ld32(msg + 4);
        g.st32(cam + 0xAC, target);
        if (target == 0)
            break;
        setReg(ctx, 4, target);
        for (uint32_t c = 0; c < 0xC; c += 4)
        {
            const uint32_t there = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(cam + 0xAC)});
            const uint32_t here = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(cam + 0xA8)});
            g.stf(gap + c, FPU_SUB_S(g.ldf(there + c), g.ldf(here + c)));
        }
        call(rdram, ctx, runtime, 0x24EAA0u, {gap});
        const float dist = ctx->f[0];
        ctx->f[0] = g.ldf(0x338320u);
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], dist)))
            break;
        g.stf(cam + 0xC0, dist);
        call(rdram, ctx, runtime, 0x24EA20u, {cam + 0xB4, gap});
        // both frames' matrices, the shot's without its position
        const uint32_t sf = g.ld32(g.ld32(cam + 0xA8) + 0x40), tf = g.ld32(g.ld32(cam + 0xAC) + 0x40);
        for (uint32_t c = 0; c < 0x40; c += 8)
        {
            g.stu64(from + c, g.ldu64(sf + 0x10 + c));
            g.stu64(to + c, g.ldu64(tf + 0x10 + c));
        }
        setReg64(ctx, 6, g.ldu64(tf + 0x38));
        setReg64(ctx, 7, g.ldu64(tf + 0x40));
        setReg64(ctx, 8, g.ldu64(tf + 0x48));
        setReg64(ctx, 9, g.ldu64(sf + 0x48));
        g.st32(from + 0x30, 0);
        g.st32(from + 0x34, 0);
        g.st32(from + 0x38, 0);
        call(rdram, ctx, runtime, 0x24B6F0u, {from, from});
        call(rdram, ctx, runtime, 0x24B6F0u, {to, to});
        call(rdram, ctx, runtime, 0x293348u, {cam + 0xC8, from});
        call(rdram, ctx, runtime, 0x293348u, {cam + 0xD8, to});
        const float ww = FPU_MUL_S(g.ldf(cam + 0xD4), g.ldf(cam + 0xE4));
        const float xx = FPU_MUL_S(g.ldf(cam + 0xC8), g.ldf(cam + 0xD8));
        const float yy = FPU_MUL_S(g.ldf(cam + 0xCC), g.ldf(cam + 0xDC));
        const float zz = FPU_MUL_S(g.ldf(cam + 0xD0), g.ldf(cam + 0xE0));
        const float dot = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(ww, xx), yy), zz);
        g.stf(highest, one);
        g.stf(lowest, -1.0f);
        g.stf(cosine, dot);
        // kept to -1..1 by picking the bound's address, as std::max / std::min do
        const uint32_t atLeast = setCC(ctx, FPU_C_LT_S(-1.0f, dot)) ? cosine : lowest;
        const uint32_t atMost = setCC(ctx, FPU_C_LT_S(g.ldf(atLeast), one)) ? atLeast : highest;
        ctx->f[12] = g.ldf(atMost);
        call(rdram, ctx, runtime, 0x26CC80u);
        const float turn = FPU_ADD_S(ctx->f[0], ctx->f[0]);
        g.stf(cam + 0xE8, turn);
        ctx->f[12] = turn;
        call(rdram, ctx, runtime, 0x26C590u);
        const float s = ctx->f[0];
        g.stf(cam + 0xEC, one);
        ctx->f[0] = zero;
        if (!setCC(ctx, FPU_C_EQ_S(s, zero)))
        {
            ctx->f[0] = FPU_DIV_S(one, s);
            g.stf(cam + 0xEC, ctx->f[0]);
        }
    } while (false);
    queued = g.ld32(g.ld32(cam + 0xA8) + 0x4C);
    if (queued == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(msg, queued);
    g.st32(msg + 4, 0);
    call(rdram, ctx, runtime, 0x1FF098u, {cam + 0x38, msg, 0});
    retVoid(ctx);
}
} // namespace fn_0011b380

// ===== 0x11B768 StaticInit_11B768 (was 0011b768_StaticInit_11B768.cpp) =====
// 0x11B768 StaticInit_11B768(init, which): the set-up / tear-down of a group of globals, only for which
// 0xFFFF: with init set, the member 0x6B4548 set up (func_1FEF98 (0x1FEF98)), *0x6B4550 = func_1FC9A8 (0x1FC9A8)
// (0x68B138), *0x6B4554 = func_1FC9A8(0x68B148), func_1FE1A8 (0x1FE1A8)(0x6B4558, 0x68B148, 0x11B890, 0x120) and
// func_1FE1A8(0x6B4560, 0x68B138, 0x11B848, 0x98); with init 0, func_1FD730 (0x1FD730)(.., 2) on 0x6B4560 and
// 0x6B4558 and the member destructor func_1FEFB0 (0x1FEFB0)(0x6B4548, 2)
#include "ps2x_decomp.h"
namespace fn_0011b768 {
PS2X_DECOMP(0x11B768, StaticInit_11B768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0);
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (init != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6B4548u});
        g.st32(0x6B4550u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68B138u}));
        g.st32(0x6B4554u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68B148u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4558u, 0x68B148u, 0x11B890u, 0x120});
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4560u, 0x68B138u, 0x11B848u, 0x98});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B4560u, 2});
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B4558u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6B4548u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0011b768

// ===== 0x11B848 New11B8E8_11B848 (was 0011b848_New11B8E8_11B848.cpp) =====
// 0x11B848 New11B8E8_11B848(owner): allocates 0x98 bytes (func_2023C0 (0x2023C0)(0x98, 2)),
// constructs it with func_11B8E8 (0x11B8E8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0011b848 {
PS2X_DECOMP(0x11B848, New11B8E8_11B848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x98, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x11B8E8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0011b848

// ===== 0x11B890 New11BAB0_11B890 (was 0011b890_New11BAB0_11B890.cpp) =====
// 0x11B890 New11BAB0_11B890(owner): allocates 0x120 bytes (func_2023C0 (0x2023C0)(0x120, 2)),
// constructs it with func_11BAB0 (0x11BAB0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0011b890 {
PS2X_DECOMP(0x11B890, New11BAB0_11B890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x120, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x11BAB0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0011b890

// ===== 0x11B8D8 HasField8C (was 0011b8d8_HasField8C.cpp) =====
// 0x11B8D8 HasField8C(obj): 1 if obj+0x8C is set, else 0.
#include "ps2x_decomp.h"
namespace fn_0011b8d8 {
PS2X_DECOMP(0x11B8D8, HasField8C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x8C) != 0 ? 1u : 0u);
}
} // namespace fn_0011b8d8

// ===== 0x11B8E8 Construct_11B8E8 (was 0011b8e8_Construct_11B8E8.cpp) =====
// 0x11B8E8 Construct_11B8E8(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj), vtables
// +0x34 = 0x68B0F0 and +0x3C = 0x68B0D0, the members at +0x44, +0x4C, +0x54 set up (func_1FEF98 (0x1FEF98)) and
// cleared (func_1FEFE0 (0x1FEFE0)(member, 0)), the words +0x5C .. +0x7C = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0011b8e8 {
PS2X_DECOMP(0x11B8E8, Construct_11B8E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x68B0F0u);
    g.st32(o + 0x3C, 0x68B0D0u);
    for (const uint32_t at : {0x44u, 0x4Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    for (const uint32_t at : {0x44u, 0x4Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEFE0u, {o + at, 0});
    for (uint32_t at = 0x5C; at <= 0x7C; at += 4)
        g.st32(o + at, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0011b8e8

// ===== 0x11B9B0 Destroy_11B9B0 (was 0011b9b0_Destroy_11B9B0.cpp) =====
// 0x11B9B0 Destroy_11B9B0(obj, flags): a destructor: vtables +0x3C = 0x68B0D0 and +0x34 = 0x68B0F0,
// func_1FEC30 (0x1FEC30)(obj + 0x38, member) for the members at +0x44, func_1FEB08
// (0x1FEB08) on +0x44, +0x4C, +0x54, the member
// destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_13C210
// (0x13C210)(obj,
// flags)
#include "ps2x_decomp.h"
namespace fn_0011b9b0 {
PS2X_DECOMP(0x11B9B0, Destroy_11B9B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68B0D0u);
    g.st32(obj + 0x34, 0x68B0F0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x54});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x54, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0011b9b0

// ===== 0x11BA70 SetOwnerIfId_11BA70 (was 0011ba70_SetOwnerIfId_11BA70.cpp) =====
// 0x11BA70 SetOwnerIfId_11BA70(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; then
// p->+4 = obj when *p == obj->+0x44; returns *p
#include "ps2x_decomp.h"
namespace fn_0011ba70 {
PS2X_DECOMP(0x11BA70, SetOwnerIfId_11BA70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(obj + 0x44), cur = g.ld32(p);
    if (cur == id)
        g.st32(p + 4, obj);
    ret(ctx, cur);
}
} // namespace fn_0011ba70

// ===== 0x11BAB0 Construct_11BAB0 (was 0011bab0_Construct_11BAB0.cpp) =====
// 0x11BAB0 Construct_11BAB0(obj, x): a constructor: the base constructor func_111890 (0x111890)(obj, x, 1),
// vtables +0x34 = 0x68B030 and +0x3C = 0x68B010, the members at +0x98 and +0xA0 set up (func_1FEF98 (0x1FEF98)) and
// cleared (func_1FEFE0 (0x1FEFE0)(member, 0)), +0x8C = +0x90 = +0x94 = 1, the words +0xA8 .. +0xEC, +0x110, +0x118,
// +0x11C = 0, +0x114 = 1.0f, func_11B380 (0x11B380)(obj, 0), +0xF0 = 0 and +0xF4 = 0.2f; returns obj
#include "ps2x_decomp.h"
namespace fn_0011bab0 {
PS2X_DECOMP(0x11BAB0, Construct_11BAB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    g.st32(o + 0x34, 0x68B030u);
    g.st32(o + 0x3C, 0x68B010u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x98});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xA0});
    g.st32(o + 0x94, 1);
    g.st32(o + 0x8C, 1);
    g.st32(o + 0x90, 1);
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x98, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0xA0, 0});
    for (uint32_t at = 0xA8; at <= 0xEC; at += 4)
        g.st32(o + at, 0);
    g.st32(o + 0x110, 0);
    ctx->f[0] = 1.0f;
    g.st32(o + 0x118, 0);
    g.st32(o + 0x11C, 0);
    g.stf(o + 0x114, 1.0f);
    call(rdram, ctx, runtime, 0x11B380u, {o, 0});
    ctx->f[0] = 0.2f;
    g.st32(o + 0xF0, 0);
    g.stf(o + 0xF4, 0.2f);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0011bab0

// ===== 0x11BBC8 Destroy_11BBC8 (was 0011bbc8_Destroy_11BBC8.cpp) =====
// 0x11BBC8 Destroy_11BBC8(obj, flags): a destructor: vtables +0x3C = 0x68B010 and +0x34 = 0x68B030,
// func_1FEB08 (0x1FEB08) on the members at +0x98 and +0xA0, their destructors func_1FEFB0 (0x1FEFB0)(member, 2)
// (+0xA0 first), then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0011bbc8 {
PS2X_DECOMP(0x11BBC8, Destroy_11BBC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68B010u);
    g.st32(obj + 0x34, 0x68B030u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x98});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xA0});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xA0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x98, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0011bbc8

// ===== 0x11BC58 StaticConstructors_11BC58 (was 0011bc58_StaticConstructors_11BC58.cpp) =====
// 0x11BC58 StaticConstructors_11BC58(): runs the static constructors of one source file: func_11B768 (0x11B768)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011bc58 {
PS2X_DECOMP(0x11BC58, StaticConstructors_11BC58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11B768u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011bc58

// ===== 0x11BC78 StaticDestructors_11BC78 (was 0011bc78_StaticDestructors_11BC78.cpp) =====
// 0x11BC78 StaticDestructors_11BC78(): runs the static destructors of one source file: func_11B768 (0x11B768)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011bc78 {
PS2X_DECOMP(0x11BC78, StaticDestructors_11BC78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11B768u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011bc78

// ===== 0x11BC98 FollowTarget_11BC98 (was 0011bc98_FollowTarget_11BC98.cpp) =====
// 0x11BC98 FollowTarget_11BC98(cam, target): with a target whose +0x34 has one of its low two bits set, the
// camera's frame (+0x40) moves towards a point behind the target and looks at another. The axis is the target's
// direction
// (+0xC..+0x14) crossed with up (0, 1, 0); the offset (0, +0x90, -+0x8C) turned by it (func_24EBA8 (0x24EBA8)) gives
// the
// point the position (frame +0x40..+0x48) closes on by the rate +0x98; the offset (0, 0, +0x94) turned the same way
// is the
// look point, less the new position, handed to BuildLookAxes_111B70 (0x111B70)(cam, frame + 0x10, &look, 0). The
// frame
// is then marked changed (func_2264B8 (0x2264B8)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011bc98 {
PS2X_DECOMP(0x11BC98, FollowTarget_11BC98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), target = arg(ctx, 1);
    if (target == 0)
    {
        retVoid(ctx);
        return;
    }
    if ((g.ld8(target + 0x34) & 3) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x120);
    const uint32_t axis = frame.at(0), dir = frame.at(0x20), origin = frame.at(0x30);
    const uint32_t from = frame.at(0x40), copy = frame.at(0x50), point = frame.at(0x60), step = frame.at(0x70);
    const uint32_t from2 = frame.at(0x80), copy2 = frame.at(0x90), look = frame.at(0xA0), toLook = frame.at(0xB0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(origin + i, g.ld32(target + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(dir + i, g.ld32(target + 0xC + i));
    const float zero = 0.0f, one = 1.0f;
    g.stf(frame.at(0x14), one);
    g.stf(frame.at(0x18), zero);
    g.stf(frame.at(0x10), zero);
    // the direction crossed with up (0, 1, 0), each part as the game works it out (times 0 included)
    const float x = g.ldf(dir + 0), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
    g.stf(axis + 4, FPU_SUB_S(FPU_MUL_S(x, zero), FPU_MUL_S(z, zero)));
    g.stf(axis + 8, FPU_SUB_S(FPU_MUL_S(y, zero), x));
    g.stf(axis + 0, FPU_SUB_S(z, FPU_MUL_S(y, zero)));
    const uint32_t camFrame = g.ld32(cam + 0x40);
    const uint32_t pos = camFrame + 0x40;
    // a3 / t0: left by the copy of the direction
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(target + 0xC + 4)) << 32 | g.ld32(target + 0xC));
    setReg(ctx, 8, g.ld32(target + 0x14));
    call(rdram, ctx, runtime, 0x3124F4u, {point, 0, 0xC});
    g.stf(point + 4, g.ldf(cam + 0x90));
    g.stf(point + 8, FPU_NEG_S(g.ldf(cam + 0x8C)));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(copy + i, g.ld32(point + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(from + i, g.ld32(copy + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(copy + 4)) << 32 | g.ld32(copy));
    setReg(ctx, 8, g.ld32(copy + 8));
    call(rdram, ctx, runtime, 0x24EBA8u, {point, from, axis});
    const float rate = g.ldf(cam + 0x98);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(step + i, FPU_MUL_S(FPU_SUB_S(g.ldf(point + i), g.ldf(pos + i)), rate));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(pos + i, FPU_ADD_S(g.ldf(pos + i), g.ldf(step + i)));
    call(rdram, ctx, runtime, 0x3124F4u, {look, 0, 0xC});
    g.stf(look + 8, g.ldf(cam + 0x94));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(copy2 + i, g.ld32(look + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(from2 + i, g.ld32(copy2 + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(copy2 + 4)) << 32 | g.ld32(copy2));
    setReg(ctx, 8, g.ld32(copy2 + 8));
    call(rdram, ctx, runtime, 0x24EBA8u, {look, from2, axis});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(toLook + i, FPU_SUB_S(g.ldf(look + i), g.ldf(pos + i)));
    call(rdram, ctx, runtime, 0x111B70u, {cam, camFrame + 0x10, toLook, 0});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)});
    retVoid(ctx);
}
} // namespace fn_0011bc98

// ===== 0x11BEF0 ReadRecords_11BEF0 (was 0011bef0_ReadRecords_11BEF0.cpp) =====
// 0x11BEF0 ReadRecords_11BEF0(obj, x): the base call func_111670 (0x111670)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4568) finds x's records; for
// each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): records
// of kind 0, 1, 2, 3 set the floats +0x8C, +0x90, +0x94, +0x98 from r->+8
#include "ps2x_decomp.h"
namespace fn_0011bef0 {
PS2X_DECOMP(0x11BEF0, ReadRecords_11BEF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4568u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind <= 3)
            {
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x8C + kind * 4, ctx->f[0]);
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0011bef0

// ===== 0x11BFE0 FileStatics_11BFE0 (was 0011bfe0_FileStatics_11BFE0.cpp) =====
// 0x11BFE0 FileStatics_11BFE0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4568 = func_1FC9A8 (0x1FC9A8)(0x68B228) and the
// pool
// at 0x6B4570 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68B228, New11C0A0_11C058 (0x11C058), 0x9C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0011bfe0 {
PS2X_DECOMP(0x11BFE0, FileStatics_11BFE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4568u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68B228u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4570u, 0x68B228u, 0x11C058u, 0x9C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4570u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0011bfe0

// ===== 0x11C058 New11C0A0_11C058 (was 0011c058_New11C0A0_11C058.cpp) =====
// 0x11C058 New11C0A0_11C058(owner): allocates 0x9C bytes (func_2023C0 (0x2023C0)(0x9C, 2)),
// constructs it with func_11C0A0 (0x11C0A0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0011c058 {
PS2X_DECOMP(0x11C058, New11C0A0_11C058, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x9C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x11C0A0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0011c058

// ===== 0x11C0A0 Construct_11C0A0 (was 0011c0a0_Construct_11C0A0.cpp) =====
// 0x11C0A0 Construct_11C0A0(obj, a1): func_111890 (0x111890)(obj, a1, 1) (the base class), then obj->+0x3C
// = 0x68B170 and obj->+0x34 = 0x68B190 (its two vtables); returns obj
#include "ps2x_decomp.h"
namespace fn_0011c0a0 {
PS2X_DECOMP(0x11C0A0, Construct_11C0A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x111890u);
    setReg(ctx, 3, 0x68B170u);
    setReg(ctx, 4, 0x68B190u);
    g.st32(static_cast<uint32_t>(obj) + 0x3C, 0x68B170u);
    g.st32(static_cast<uint32_t>(obj) + 0x34, 0x68B190u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0011c0a0

// ===== 0x11C0E8 SetVtablesAndCall_11C0E8 (was 0011c0e8_SetVtablesAndCall_11C0E8.cpp) =====
// 0x11C0E8 SetVtablesAndCall_11C0E8(obj, ...): obj->+0x3C = 0x68B170 and obj->+0x34 = 0x68B190 (its two
// vtables), then func_111978 (0x111978) with the same arguments (a destructor handing over to its base class);
// returns
// what that returns
#include "ps2x_decomp.h"
namespace fn_0011c0e8 {
PS2X_DECOMP(0x11C0E8, SetVtablesAndCall_11C0E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x68B170u);
    setReg(ctx, 3, 0x68B190u);
    g.st32(obj + 0x3C, 0x68B170u);
    g.st32(obj + 0x34, 0x68B190u);
    call(rdram, ctx, runtime, 0x111978u);
    retVoid(ctx);
}
} // namespace fn_0011c0e8

// ===== 0x11C118 GetFloats8C90 (was 0011c118_GetFloats8C90.cpp) =====
// 0x11C118 GetFloats8C90(obj, p, q): *p = the float obj+0x8C, *q = obj+0x90 (f0 = the first).
#include "ps2x_decomp.h"
namespace fn_0011c118 {
PS2X_DECOMP(0x11C118, GetFloats8C90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const float t1 = g.ldf(obj + 0x8C);
    g.stf(p, t1);
    const float t2 = g.ldf(obj + 0x90);
    g.stf(q, t2);
    ctx->f[0] = t1;
    retVoid(ctx);
}
} // namespace fn_0011c118

// ===== 0x11C130 StaticConstructors_11C130 (was 0011c130_StaticConstructors_11C130.cpp) =====
// 0x11C130 StaticConstructors_11C130(): runs the static constructors of one source file: func_11BFE0 (0x11BFE0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011c130 {
PS2X_DECOMP(0x11C130, StaticConstructors_11C130, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11BFE0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011c130

// ===== 0x11C150 StaticDestructors_11C150 (was 0011c150_StaticDestructors_11C150.cpp) =====
// 0x11C150 StaticDestructors_11C150(): runs the static destructors of one source file: func_11BFE0 (0x11BFE0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011c150 {
PS2X_DECOMP(0x11C150, StaticDestructors_11C150, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11BFE0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011c150
