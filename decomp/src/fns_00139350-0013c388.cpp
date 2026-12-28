// Hand-written game functions 0x139350 to 0x13C388 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x139350 Construct_139350
//   0x1394C0 Construct_1394C0
//   0x139660 OnMessage_139660
//   0x139A68 CallGetPart40ThenGetPart10_139A68
//   0x139D28 ToLocalMatrix_139D28
//   0x139FF0 StaticInit_139FF0
//   0x13A148 New139350_13A148
//   0x13A190 CallMemset_13A190
//   0x13A1C0 ClearAll_13A1C0
//   0x13A238 ReadRecords_13A238
//   0x13A2E0 FindEntryC48
//   0x13A328 Add_13A328
//   0x13A448 Remove_13A448
//   0x13A538 ReleaseAll_13A538
//   0x13A5D8 SetHighByte62To40
//   0x13A608 StaticConstructors_13A608
//   0x13A628 StaticDestructors_13A628
//   0x13A648 FindTargets_13A648
//   0x13A7E8 Update_13A7E8
//   0x13A910 BuildUprightMatrix_13A910
//   0x13AA28 Update_13AA28
//   0x13ABE8 AimAtPlayer_13ABE8
//   0x13AFC8 FileStatics_13AFC8
//   0x13B040 New13B090_13B040
//   0x13B088 Return0_13B088
//   0x13B090 Construct_13B090
//   0x13B140 Destroy_13B140
//   0x13B1F0 CallUnlessCurrent_13B1F0
//   0x13B220 SetIdentity_13B220
//   0x13B280 Refresh_13B280
//   0x13B2A8 SetName_13B2A8
//   0x13B3B0 StopCurrentSound_13B3B0
//   0x13B3F8 StaticConstructors_13B3F8
//   0x13B418 StaticDestructors_13B418
//   0x13B438 ReadRecords_13B438
//   0x13B510 ReadRecords_13B510
//   0x13B600 FileStatics_13B600
//   0x13B640 CallGetPart40Ex_13B640
//   0x13B680 GetFieldC8_13B680
//   0x13B688 DoNothing_13B688
//   0x13B690 DoNothing_13B690
//   0x13B698 DoNothing_13B698
//   0x13B6A0 DoNothing_13B6A0
//   0x13B6A8 Construct_13B6A8
//   0x13B750 Load_13B750
//   0x13B858 Destroy_13B858
//   0x13B928 CallIfFieldC_13B928
//   0x13B950 Start_13B950
//   0x13B9B8 Restart_13B9B8
//   0x13BA18 CallThenOnPart4C_13BA18
//   0x13BA58 SetMode_13BA58
//   0x13BAD8 ToggleBit338418
//   0x13BBC0 ForEachChild_13BBC0
//   0x13BC18 Finish_13BC18
//   0x13BCC0 NotifyField18ReturnFirst_13BCC0
//   0x13BD00 CallOnFieldC4_13BD00
//   0x13BD28 SetCurrent_13BD28
//   0x13BDA0 CallGetPart40Ex_13BDA0
//   0x13BDE8 ResetBlock3C
//   0x13BE38 Destroy_13BE38
//   0x13BE68 DoNothing_13BE68
//   0x13BE70 StaticConstructors_13BE70
//   0x13BE90 NameMatches_13BE90
//   0x13BF68 ReadRecords_13BF68
//   0x13C118 FileStatics_13C118
//   0x13C168 Construct_13C168
//   0x13C210 Destroy_13C210
//   0x13C2A8 ReplaceField40_13C2A8
//   0x13C2F0 DoNothing_13C2F0
//   0x13C308 GetPart40Vec40
//   0x13C330 GetPart40
//   0x13C340 GetPart40_13C340
//   0x13C350 GetPart10
//   0x13C360 GetPart40Vec10
//   0x13C388 GetPart20

// ===== 0x139350 Construct_139350 (was 00139350_Construct_139350.cpp) =====
// 0x139350 Construct_139350(obj): the base constructor func_13C168 (0x13C168)(obj), the vtables 0x68EC70 (+0x3C)
// and 0x68EC90 (+0x34), the 32 slots of 12 bytes from +0x48 set up with func_13A190 (0x13A190), func_1FEF98
// (0x1FEF98)
// (obj + 0x1CC), +0x44 = +0x1C8 = 0, func_139268 (0x139268)() (a0 still obj + 0x1CC), then obj listens for 0x6B4790,
// 0x6B4758 to 0x6B4788 and 0x6BF8A8 (func_1FF260 (0x1FF260)(obj + 0x38, id, 0, 0x8000)); returns obj
#include "ps2x_decomp.h"
namespace fn_00139350 {
PS2X_DECOMP(0x139350, Construct_139350, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3C, 0x68EC70u);
    g.st32(obj + 0x34, 0x68EC90u);
    for (uint32_t i = 0; i < 32; ++i)
        call(rdram, ctx, runtime, 0x13A190u, {obj + 0x48 + i * 12});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x1CC});
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x1C8, 0);
    call(rdram, ctx, runtime, 0x139268u);
    const uint32_t ids[] = {0x6B4790u, 0x6B4758u, 0x6B4760u, 0x6B4768u, 0x6B4770u,
                            0x6B4778u, 0x6B4780u, 0x6B4788u, 0x6BF8A8u};
    for (const uint32_t id : ids)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, id, 0, 0x8000});
    ret(ctx, obj);
}
} // namespace fn_00139350

// ===== 0x1394C0 Construct_1394C0 (was 001394c0_Construct_1394C0.cpp) =====
// 0x1394C0 Construct_1394C0(obj, x): the type words +0x34 = 0x68EC90, +0x3C = 0x68EC70; the message ids
// *0x6BF8A8 and the sounds 0x6B4788, 0x6B4780, 0x6B4778, 0x6B4768, 0x6B4770, 0x6B4760, 0x6B4758, 0x6B4790 are added
// to
// the list at +0x38 (func_1FEC30 (0x1FEC30)); the handle +0x1CC and the sounds 0x6B4758..0x6B4790 are set up
// (func_1FEB08 (0x1FEB08)), +0x1CC gets func_1FEFB0 (0x1FEFB0)(+0x1CC, 2), and func_13C210 (0x13C210)(obj, x)
// finishes; returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001394c0 {
PS2X_DECOMP(0x1394C0, Construct_1394C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), x);
    g.st32(obj + 0x34, 0x68EC90u);
    g.st32(obj + 0x3C, 0x68EC70u);
    const uint32_t added[] = {0x6BF8A8u, 0x6B4788u, 0x6B4780u, 0x6B4778u, 0x6B4768u,
                              0x6B4770u, 0x6B4760u, 0x6B4758u, 0x6B4790u};
    const uint32_t setUp[] = {0x6B4758u, 0x6B4760u, 0x6B4768u, 0x6B4770u, 0x6B4778u, 0x6B4780u, 0x6B4788u, 0x6B4790u};
    g.st32(frame.at(4), obj + 0x1CC);
    for (const uint32_t h : added)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, h});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x1CC});
    for (const uint32_t h : setUp)
        call(rdram, ctx, runtime, 0x1FEB08u, {h});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x1CC, 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, x})), retVoid(ctx));
}
} // namespace fn_001394c0

// ===== 0x139660 OnMessage_139660 (was 00139660_OnMessage_139660.cpp) =====
// 0x139660 OnMessage_139660(obj, msg): the model-parts object's message handler; msg = {id, data}. After
// DoNothing_13C2F0 (0x13C2F0): 0x6B4768 adds a part (Add_13A328 (0x13A328)), 0x6B4770 removes one (Remove_13A448
// (0x13A448)); 0x6B4778 / 0x6B4780 put the clump of the part data names (FindEntryC48_13A2E0 (0x13A2E0)) into the
// scene's world (WorldAddClump25E578_25E578 (0x25E578), when it is in none: GetPluginWord25E7D8_25E7D8 (0x25E7D8)) or
// take it out of its world (WorldRemoveClump25E668_25E668 (0x25E668)); 0x6B4788 copies the part's attach matrix, in
// obj
// space (ToLocalMatrix_139D28 (0x139D28)), to the part's frame (MatrixOptimize24B528_24B528 (0x24B528),
// LinkIntoList731084_2264B8 (0x2264B8)); 0x6B4760 / 0x6B4758 put all hidden parts back / take all parts out (+0x1C8 =
// 0 / 1, a flag word per part at +0x50 + 0xC * i); 0x6B4790 sends the matrix data in obj space (50 lower when +0x1C8
// is
// set) through the handle +0x1CC (NotifyAndRelease_1FF460 (0x1FF460)); 0x6BF8A8 releases all (ReleaseAll_13A538
// (0x13A538)). Leaves v0 as the original does on each way out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00139660 {
PS2X_DECOMP(0x139660, OnMessage_139660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t matrix = frame.at(0), pair = frame.at(0x40);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg + 0), data = g.ld32(msg + 4);
    const uint32_t kScene = 0x33870Cu;
    // the scene's world, 0 when there is none
    auto sceneWorld = [&]() {
        const uint32_t scene = g.ld32(g.ld32(kScene) + 0xC);
        return scene != 0 ? g.ld32(scene + 0x58) : 0u;
    };
    if (id == g.ld32(0x6B4768u))
    {
        call(rdram, ctx, runtime, 0x13A328u, {obj, data});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4770u))
    {
        call(rdram, ctx, runtime, 0x13A448u, {obj, data});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4778u) || id == g.ld32(0x6B4780u))
    {
        const bool add = id == g.ld32(0x6B4778u);
        const uint32_t entry = call(rdram, ctx, runtime, 0x13A2E0u, {obj, data});
        if (entry == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t clump = g.ld32(entry + 4);
        if (clump == 0)
        {
            ret(ctx, entry);
            return;
        }
        const uint32_t inWorld = call(rdram, ctx, runtime, 0x25E7D8u, {clump});
        if (add)
        {
            const uint32_t world = sceneWorld();
            if (inWorld != 0 || world == 0)
            {
                ret(ctx, inWorld != 0 ? inWorld : 0x340000u); // v0: left from a lui when there is no world
                return;
            }
            call(rdram, ctx, runtime, 0x25E578u, {world, clump});
        }
        else
        {
            if (inWorld == 0)
            {
                ret(ctx, 0);
                return;
            }
            call(rdram, ctx, runtime, 0x25E668u, {inWorld, clump});
        }
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4788u))
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x13A2E0u, {obj, data});
        if (entry == 0)
        {
            ret(ctx, 0);
            return;
        }
        // the attach matrix: +0x10 of the attach frame, when there is one
        const uint32_t attach = g.ld32(entry + 0);
        uint32_t from = 0, v0 = 0;
        if (attach != 0)
        {
            const uint32_t attachFrame = g.ld32(attach + 4);
            v0 = attachFrame + 0x10;
            from = attachFrame != 0 ? attachFrame + 0x10 : 0u;
        }
        if (from == 0)
        {
            ret(ctx, v0);
            return;
        }
        call(rdram, ctx, runtime, 0x139D28u, {matrix, obj, from});
        const uint32_t part = g.ld32(entry + 4);
        if (part == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t partFrame = g.ld32(part + 4);
        if (partFrame == 0 || partFrame + 0x10 == 0)
        {
            ret(ctx, part);
            return;
        }
        for (uint32_t o = 0; o < 0x40; o += 4)
            g.st32(partFrame + 0x10 + o, g.ld32(matrix + o));
        setReg64(ctx, 6, g.ld64(matrix + 0x30)); // a2 / a3: left by the copy
        setReg64(ctx, 7, g.ld64(matrix + 0x38));
        call(rdram, ctx, runtime, 0x24B528u, {partFrame + 0x10, 0});
        call(rdram, ctx, runtime, 0x2264B8u, {partFrame});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4760u))
    {
        // put every hidden part (flag set) back into the scene's world
        g.st32(obj + 0x1C8, 0);
        const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x44));
        if (count <= 0)
        {
            ret(ctx, static_cast<uint32_t>(count));
            return;
        }
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x44)); ++i)
        {
            const uint32_t slot = obj + 0x4C + 0xC * i;
            if (g.ld32(slot + 4) == 0)
                continue;
            const uint32_t clump = g.ld32(slot + 0);
            bool added = false;
            if (clump != 0 && call(rdram, ctx, runtime, 0x25E7D8u, {clump}) == 0)
            {
                const uint32_t world = sceneWorld();
                if (world != 0)
                    added = call(rdram, ctx, runtime, 0x25E578u, {world, clump}) != 0;
            }
            if (added)
                g.st32(slot + 4, 0);
        }
        ret(ctx, 0);
        return;
    }
    if (id == g.ld32(0x6B4758u))
    {
        // take every shown part out of its world (flag set when it was)
        g.st32(obj + 0x1C8, 1);
        if (static_cast<int32_t>(g.ld32(obj + 0x44)) <= 0)
        {
            ret(ctx, 1);
            return;
        }
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x44)); ++i)
        {
            const uint32_t slot = obj + 0x4C + 0xC * i;
            if (g.ld32(slot + 4) != 0)
                continue;
            const uint32_t clump = g.ld32(slot + 0);
            bool removed = false;
            if (clump != 0)
            {
                const uint32_t world = call(rdram, ctx, runtime, 0x25E7D8u, {clump});
                if (world != 0)
                    removed = call(rdram, ctx, runtime, 0x25E668u, {world, clump}) != 0;
            }
            if (removed)
                g.st32(slot + 4, 1);
        }
        ret(ctx, 0);
        return;
    }
    if (id == g.ld32(0x6B4790u))
    {
        if (data == 0)
        {
            ret(ctx, 0x6C0000u); // v0: left from a lui
            return;
        }
        call(rdram, ctx, runtime, 0x139D28u, {matrix, obj, data});
        ctx->f[0] = g.ldf(matrix + 0x34);
        if (g.ld32(obj + 0x1C8) != 0)
        {
            ctx->f[0] = FPU_SUB_S(ctx->f[0], 50.0f);
            g.stf(matrix + 0x34, ctx->f[0]);
        }
        const uint32_t handle = g.ld32(obj + 0x1CC);
        g.st32(pair + 0, handle);
        g.st32(pair + 4, matrix);
        if (handle == g.ld32(0x701A70u))
        {
            ret(ctx, 0x700000u); // v0: left from a lui
            return;
        }
        if (g.ld32(handle) == 0)
        {
            ret(ctx, 0);
            return;
        }
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6BF8A8u))
    {
        call(rdram, ctx, runtime, 0x13A538u, {obj});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0x6C0000u); // v0: left from a lui
}
} // namespace fn_00139660

// ===== 0x139A68 CallGetPart40ThenGetPart10_139A68 (was 00139a68_CallGetPart40ThenGetPart10_139A68.cpp) =====
// 0x139A68 CallGetPart40ThenGetPart10_139A68(obj, p): calls GetPart40 (0x13C330), GetPart30 (0x13C3C0), GetPart20
// (0x13C388), GetPart10 (0x13C350) with float vector math on its stack frame in between (see the code: it follows the
// game step by step)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00139a68 {
PS2X_DECOMP(0x139A68, CallGetPart40ThenGetPart10_139A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 2);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const uint64_t valueWhole = reg64(ctx, 5); // a1, all 64 bits
    const Frame frame(ctx, 0xB0); // its stack frame (buffers the callees fill)
    setReg64(ctx, 4, valueWhole);
    const uint32_t res1 = call(rdram, ctx, runtime, 0x13C330u);
    const uint64_t t1 = g.ldu64(res1);
    const uint32_t t2 = g.ld32(res1 + 8);
    g.stu64(frame.at(0), t1);
    g.st32(frame.at(8), t2);
    setReg64(ctx, 4, valueWhole);
    setReg(ctx, 5, t2);
    const uint32_t res2 = call(rdram, ctx, runtime, 0x13C3C0u);
    const uint64_t t3 = g.ldu64(res2);
    const uint32_t t4 = g.ld32(res2 + 8);
    g.stu64(frame.at(0x10), t3);
    g.st32(frame.at(0x18), t4);
    setReg64(ctx, 4, valueWhole);
    setReg(ctx, 5, t4);
    const uint32_t res3 = call(rdram, ctx, runtime, 0x13C388u);
    const uint64_t t5 = g.ldu64(res3);
    const uint32_t t6 = g.ld32(res3 + 8);
    g.stu64(frame.at(0x20), t5);
    g.st32(frame.at(0x28), t6);
    setReg64(ctx, 4, valueWhole);
    setReg(ctx, 5, t6);
    const uint32_t res4 = call(rdram, ctx, runtime, 0x13C350u);
    const uint64_t t7 = g.ldu64(res4);
    const uint32_t t8 = g.ld32(res4 + 8);
    g.stu64(frame.at(0x30), t7);
    g.st32(frame.at(0x38), t8);
    const float t9 = g.ldf(p);
    const float t10 = g.ldf(p + 8);
    const float t11 = g.ldf(p + 4);
    const float t12 = g.ldf(frame.at(0));
    const float t13 = g.ldf(frame.at(4));
    const float t14 = g.ldf(frame.at(8));
    const float t15 = FPU_SUB_S(t9, t12);
    const float t16 = FPU_SUB_S(t11, t13);
    const float t17 = FPU_SUB_S(t10, t14);
    g.stf(frame.at(0x50), t15);
    g.stf(frame.at(0x54), t16);
    g.stf(frame.at(0x58), t17);
    const uint64_t t18 = g.ldu64(frame.at(0x50));
    const uint32_t t19 = g.ld32(frame.at(0x58));
    g.stu64(frame.at(0x40), t18);
    g.st32(frame.at(0x48), t19);
    const float t20 = g.ldf(frame.at(0x44));
    const float t21 = g.ldf(frame.at(0x14));
    const float t22 = g.ldf(frame.at(0x24));
    const float t23 = g.ldf(frame.at(0x34));
    const float t24 = FPU_MUL_S(t21, t20);
    const float t25 = g.ldf(frame.at(0x40));
    const float t26 = FPU_MUL_S(t22, t20);
    const float t27 = g.ldf(frame.at(0x10));
    const float t28 = FPU_MUL_S(t23, t20);
    const float t29 = g.ldf(frame.at(0x20));
    const float t30 = g.ldf(frame.at(0x30));
    const float t31 = FPU_MUL_S(t27, t25);
    const float t32 = g.ldf(frame.at(0x48));
    const float t33 = FPU_MUL_S(t29, t25);
    const float t34 = FPU_MUL_S(t30, t25);
    const float t35 = g.ldf(frame.at(0x28));
    const float t36 = g.ldf(frame.at(0x38));
    const float t37 = FPU_ADD_S(t31, t24);
    const float t38 = g.ldf(frame.at(0x18));
    const float t39 = FPU_MUL_S(t35, t32);
    const float t40 = FPU_MUL_S(t36, t32);
    const float t41 = FPU_ADD_S(t33, t26);
    const float t42 = FPU_ADD_S(t34, t28);
    const float t43 = FPU_MUL_S(t38, t32);
    const float t44 = FPU_ADD_S(t41, t39);
    const float t45 = FPU_ADD_S(t42, t40);
    const float t46 = FPU_ADD_S(t37, t43);
    const float t47 = FPU_MUL_S(t27, t46);
    const float t48 = FPU_MUL_S(t38, t46);
    g.stf(frame.at(0x60), t47);
    const float t49 = FPU_MUL_S(t21, t46);
    g.stf(frame.at(0x68), t48);
    g.stf(frame.at(0x64), t49);
    const uint64_t t50 = g.ldu64(frame.at(0x60));
    const uint32_t t51 = g.ld32(frame.at(0x68));
    g.stu64(frame.at(0x50), t50);
    g.st32(frame.at(0x58), t51);
    const float t52 = g.ldf(frame.at(0));
    const float t53 = g.ldf(frame.at(4));
    const float t54 = g.ldf(frame.at(8));
    const float t55 = g.ldf(frame.at(0x50));
    const float t56 = g.ldf(frame.at(0x54));
    const float t57 = g.ldf(frame.at(0x58));
    const float t58 = FPU_SUB_S(t52, t55);
    const float t59 = FPU_SUB_S(t53, t56);
    const float t60 = FPU_SUB_S(t54, t57);
    g.stf(frame.at(0), t58);
    g.stf(frame.at(4), t59);
    g.stf(frame.at(8), t60);
    const float t61 = g.ldf(frame.at(0x20));
    const float t62 = g.ldf(frame.at(0x24));
    const float t63 = FPU_MUL_S(t61, t44);
    const float t64 = g.ldf(frame.at(0x28));
    const float t65 = FPU_MUL_S(t62, t44);
    const float t66 = FPU_MUL_S(t64, t44);
    g.stf(frame.at(0x60), t63);
    g.stf(frame.at(0x64), t65);
    g.stf(frame.at(0x68), t66);
    const uint64_t t67 = g.ldu64(frame.at(0x60));
    const uint32_t t68 = g.ld32(frame.at(0x68));
    g.stu64(frame.at(0x50), t67);
    g.st32(frame.at(0x58), t68);
    const float t69 = g.ldf(frame.at(0));
    const float t70 = g.ldf(frame.at(4));
    const float t71 = g.ldf(frame.at(8));
    const float t72 = g.ldf(frame.at(0x50));
    const float t73 = g.ldf(frame.at(0x54));
    const float t74 = g.ldf(frame.at(0x58));
    const float t75 = FPU_ADD_S(t69, t72);
    const float t76 = FPU_ADD_S(t70, t73);
    const float t77 = FPU_ADD_S(t71, t74);
    g.stf(frame.at(0), t75);
    g.stf(frame.at(4), t76);
    g.stf(frame.at(8), t77);
    const float t78 = g.ldf(frame.at(0x30));
    const float t79 = g.ldf(frame.at(0x34));
    const float t80 = FPU_MUL_S(t78, t45);
    const float t81 = g.ldf(frame.at(0x38));
    const float t82 = FPU_MUL_S(t79, t45);
    const float t83 = FPU_MUL_S(t81, t45);
    g.stf(frame.at(0x60), t80);
    g.stf(frame.at(0x64), t82);
    g.stf(frame.at(0x68), t83);
    const uint64_t t84 = g.ldu64(frame.at(0x60));
    const uint32_t t85 = g.ld32(frame.at(0x68));
    g.stu64(frame.at(0x50), t84);
    g.st32(frame.at(0x58), t85);
    const float t86 = g.ldf(frame.at(0));
    const float t87 = g.ldf(frame.at(4));
    const float t88 = g.ldf(frame.at(8));
    const float t89 = g.ldf(frame.at(0x50));
    const float t90 = g.ldf(frame.at(0x54));
    const float t91 = g.ldf(frame.at(0x58));
    const float t92 = FPU_ADD_S(t86, t89);
    const float t93 = FPU_ADD_S(t87, t90);
    const float t94 = FPU_ADD_S(t88, t91);
    g.stf(frame.at(0), t92);
    g.stf(frame.at(4), t93);
    g.stf(frame.at(8), t94);
    const uint64_t t95 = g.ldu64(frame.at(0));
    const uint32_t t96 = g.ld32(frame.at(8));
    g.stu64(obj, t95);
    g.st32(obj + 8, t96);
    ctx->f[0] = t92;
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00139a68

// ===== 0x139D28 ToLocalMatrix_139D28 (was 00139d28_ToLocalMatrix_139D28.cpp) =====
// 0x139D28 ToLocalMatrix_139D28(out, obj, m): brings the matrix m into obj's space: its position (+0x30) and
// the position plus each axis (+0x20, +0x10, +0) go through CallGetPart40ThenGetPart10_139A68 (0x139A68)(to, obj,
// point);
// the axes are the turned points less the turned position. The new matrix (axes in the order +0, +0x10, +0x20, then
// the
// position; each row's fourth word is what the stack held) gets its flags cleared (ClearFlags20003_24B650 (0x24B650))
// and
// is copied to out, which is returned.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00139d28 {
PS2X_DECOMP(0x139D28, ToLocalMatrix_139D28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1), m = arg(ctx, 2);
    const Frame frame(ctx, 0x120);
    const uint32_t origin = frame.at(0), pos = frame.at(0x10), axisZ = frame.at(0x20), axisY = frame.at(0x30);
    const uint32_t axisX = frame.at(0x40), result = frame.at(0x80);
    const uint32_t point2 = frame.at(0x40), point3 = frame.at(0x50);
    auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(to + i, g.ld32(from + i));
    };
    copy12(origin, m + 0x30);
    call(rdram, ctx, runtime, 0x139A68u, {pos, obj, origin});
    // each axis end: the position plus the axis, built in a scratch slot and copied to the point handed over
    copy12(frame.at(0x40), m + 0x20);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(frame.at(0x50) + i, FPU_ADD_S(g.ldf(origin + i), g.ldf(frame.at(0x40) + i)));
    copy12(frame.at(0x30), frame.at(0x50));
    setReg(ctx, 7, g.ld32(frame.at(0x38))); // a3: left by the copy
    call(rdram, ctx, runtime, 0x139A68u, {axisZ, obj, frame.at(0x30)});
    copy12(frame.at(0x50), m + 0x10);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(frame.at(0x60) + i, FPU_ADD_S(g.ldf(origin + i), g.ldf(frame.at(0x50) + i)));
    copy12(frame.at(0x40), frame.at(0x60));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(point2 + 4)) << 32 | g.ld32(point2)); // a3 / t0: left by the copy
    setReg(ctx, 8, g.ld32(frame.at(0x48)));
    call(rdram, ctx, runtime, 0x139A68u, {axisY, obj, frame.at(0x40)});
    copy12(frame.at(0x60), m + 0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(frame.at(0x70) + i, FPU_ADD_S(g.ldf(origin + i), g.ldf(frame.at(0x60) + i)));
    copy12(frame.at(0x50), frame.at(0x70));
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(point3 + 4)) << 32 | g.ld32(point3)); // t0: left by the copy
    call(rdram, ctx, runtime, 0x139A68u, {axisX, obj, frame.at(0x50)});
    for (const uint32_t axis : {axisZ, axisY, axisX})
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.stf(axis + i, FPU_SUB_S(g.ldf(axis + i), g.ldf(pos + i)));
    copy12(result + 0x30, pos);
    copy12(result + 0x20, axisZ);
    copy12(result + 0x10, axisY);
    copy12(result + 0x00, axisX);
    // a1 / a2 / a3: left by the copies
    setReg(ctx, 5, g.ld32(axisX + 8));
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(axisY + 4)) << 32 | g.ld32(axisY));
    setReg(ctx, 7, g.ld32(axisY + 8));
    call(rdram, ctx, runtime, 0x24B650u, {result});
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(out + i, g.ld32(result + i));
    ret(ctx, out);
}
} // namespace fn_00139d28

// ===== 0x139FF0 StaticInit_139FF0 (was 00139ff0_StaticInit_139FF0.cpp) =====
// 0x139FF0 StaticInit_139FF0(init, priority): the file's statics, for priority 0xFFFF only: on init func_1FEF98
// (0x1FEF98) for the eight ids 0x6B4758 to 0x6B4790, *0x6B4798 = func_1FC9A8 (0x1FC9A8)(0x68ECD8) and the pool
// func_1FE1A8 (0x1FE1A8)(0x6B47A0, 0x68ECD8, 0x13A148, 0x1D4); on exit func_1FD730 (0x1FD730)(0x6B47A0, 2) and
// func_1FEFB0 (0x1FEFB0)(id, 2) for the ids in reverse
#include "ps2x_decomp.h"
namespace fn_00139ff0 {
PS2X_DECOMP(0x139FF0, StaticInit_139FF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0), priority = arg(ctx, 1);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (init != 0)
    {
        for (uint32_t id = 0x6B4758u; id <= 0x6B4790u; id += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {id});
        g.st32(0x6B4798u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68ECD8u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B47A0u, 0x68ECD8u, 0x13A148u, 0x1D4});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B47A0u, 2});
        for (uint32_t id = 0x6B4790u; id >= 0x6B4758u; id -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {id, 2});
    }
    retVoid(ctx);
}
} // namespace fn_00139ff0

// ===== 0x13A148 New139350_13A148 (was 0013a148_New139350_13A148.cpp) =====
// 0x13A148 New139350_13A148(owner): allocates 0x1D4 bytes (func_2023C0 (0x2023C0)(0x1D4, 2)),
// constructs it with func_139350 (0x139350)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013a148 {
PS2X_DECOMP(0x13A148, New139350_13A148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x1D4, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x139350u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013a148

// ===== 0x13A190 CallMemset_13A190 (was 0013a190_CallMemset_13A190.cpp) =====
// 0x13A190 CallMemset_13A190(): memset (0x3124F4)(a0 as it came, 0, 12); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013a190 {
PS2X_DECOMP(0x13A190, CallMemset_13A190, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 12u);
    call(rdram, ctx, runtime, 0x3124F4u);
    retVoid(ctx);
}
} // namespace fn_0013a190

// ===== 0x13A1C0 ClearAll_13A1C0 (was 0013a1c0_ClearAll_13A1C0.cpp) =====
// 0x13A1C0 ClearAll_13A1C0(): func_1FEB08 (0x1FEB08) on each of the eight 8-byte members 0x6B4758 ..
// 0x6B4790
#include "ps2x_decomp.h"
namespace fn_0013a1c0 {
PS2X_DECOMP(0x13A1C0, ClearAll_13A1C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    for (uint32_t at = 0x6B4758u; at <= 0x6B4790u; at += 8)
        call(rdram, ctx, runtime, 0x1FEB08u, {at});
    retVoid(ctx);
}
} // namespace fn_0013a1c0

// ===== 0x13A238 ReadRecords_13A238 (was 0013a238_ReadRecords_13A238.cpp) =====
// 0x13A238 ReadRecords_13A238(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4798) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 gives func_1FF380 (0x1FF380)(obj + 0x1CC, r +
// 8, 0x68EC60)
#include "ps2x_decomp.h"
namespace fn_0013a238 {
PS2X_DECOMP(0x13A238, ReadRecords_13A238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4798u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x1CC, r + 8, 0x68EC60u});
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0013a238

// ===== 0x13A2E0 FindEntryC48 (was 0013a2e0_FindEntryC48.cpp) =====
// 0x13A2E0 FindEntryC48(obj, key): the first 12-byte entry from obj+0x48 (obj+0x44 of them, signed) whose +0 is key
// (whole register compared), or 0.
#include "ps2x_decomp.h"
namespace fn_0013a2e0 {
PS2X_DECOMP(0x13A2E0, FindEntryC48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(g.ld32(obj + 0x44));
    uint32_t e = obj + 0x48;
    for (int32_t i = 0; i < n; ++i, e += 0xC)
        if (sext(g.ld32(e)) == reg64(ctx, 5))
            return ret(ctx, e);
    ret(ctx, 0);
}
} // namespace fn_0013a2e0

// ===== 0x13A328 Add_13A328 (was 0013a328_Add_13A328.cpp) =====
// 0x13A328 Add_13A328(obj, x): with x set and fewer than 32 entries (+0x44): a new entry of 12 bytes at obj
// + 0x48 + count * 12 = {x, r = func_255658 (0x255658)(x)}; r is detached from its owner (func_25E668 (0x25E668)
// (func_25E7D8 (0x25E7D8)(r), r) when both are set); for each index i while func_207038 (0x207038)(x, i) gives a
// part, func_282DB8 (0x282DB8)(func_207038(r, i), func_282DD0 (0x282DD0)(part)); then func_255168 (0x255168)(r,
// 0x13A5D8, 0), func_2503D0 (0x2503D0)(func_206F90 (0x206F90)(r)) (func_206F90(x) also called) and the count goes up
#include "ps2x_decomp.h"
namespace fn_0013a328 {
PS2X_DECOMP(0x13A328, Add_13A328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (x == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x44));
    setReg(ctx, 2, 0xC);
    if (count >= 0x20)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t entry = obj + static_cast<uint32_t>(count) * 12 + 0x48;
    const uint32_t r = call(rdram, ctx, runtime, 0x255658u, {x});
    g.st32(entry, x);
    g.st32(entry + 4, r);
    if (r != 0)
    {
        const uint32_t owner = call(rdram, ctx, runtime, 0x25E7D8u, {r});
        if (owner != 0)
            call(rdram, ctx, runtime, 0x25E668u, {owner, r});
    }
    call(rdram, ctx, runtime, 0x206F90u, {x});
    const uint32_t z = call(rdram, ctx, runtime, 0x206F90u, {g.ld32(entry + 4)});
    for (uint32_t i = 0;; ++i)
    {
        const uint32_t part = call(rdram, ctx, runtime, 0x207038u, {g.ld32(entry), i});
        if (part == 0)
            break;
        const uint32_t v = call(rdram, ctx, runtime, 0x282DD0u, {part});
        const uint32_t other = call(rdram, ctx, runtime, 0x207038u, {g.ld32(entry + 4), i});
        call(rdram, ctx, runtime, 0x282DB8u, {other, v});
    }
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(entry + 4), 0x13A5D8u, 0});
    call(rdram, ctx, runtime, 0x2503D0u, {z});
    g.st32(obj + 0x44, g.ld32(obj + 0x44) + 1);
    retVoid(ctx);
}
} // namespace fn_0013a328

// ===== 0x13A448 Remove_13A448 (was 0013a448_Remove_13A448.cpp) =====
// 0x13A448 Remove_13A448(obj, key): with key set, the first of the obj->+0x44 entries of 12 bytes at +0x48
// whose +0 is key is removed: its object +4 detached (func_25E668 (0x25E668)(func_25E7D8 (0x25E7D8)(it), it) when
// both are set) and released (func_2557E0 (0x2557E0)), the last entry moved into its place and cleared (memset
// 0x3124F4), and the count lowered
#include "ps2x_decomp.h"
namespace fn_0013a448 {
PS2X_DECOMP(0x13A448, Remove_13A448, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    if (key == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x44));
    setReg(ctx, 2, static_cast<uint32_t>(count));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = obj + 0x48 + static_cast<uint32_t>(i) * 12;
        if (g.ld32(entry) != key)
        {
            setReg(ctx, 2, i + 1 < count ? 1u : 0u);
            continue;
        }
        const uint32_t item = g.ld32(entry + 4);
        if (item != 0)
        {
            const uint32_t owner = call(rdram, ctx, runtime, 0x25E7D8u, {item});
            if (owner != 0)
                call(rdram, ctx, runtime, 0x25E668u, {owner, item});
        }
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(entry + 4)});
        const uint32_t last = g.ld32(obj + 0x44) * 12 + obj;
        g.stu64(entry, g.ldu64(last + 0x3C));
        g.st32(entry + 8, g.ld32(last + 0x44));
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44) * 12 + obj + 0x3C, 0, 12});
        g.st32(obj + 0x44, g.ld32(obj + 0x44) - 1);
        break;
    }
    retVoid(ctx);
}
} // namespace fn_0013a448

// ===== 0x13A538 ReleaseAll_13A538 (was 0013a538_ReleaseAll_13A538.cpp) =====
// 0x13A538 ReleaseAll_13A538(obj): for each of the obj->+0x44 12-byte entries at obj + 0x48: with s =
// entry->+4: when s is set and r = func_25E7D8 (0x25E7D8)(s) is nonzero, func_25E668 (0x25E668)(r, s); then
// func_2557E0 (0x2557E0)(entry->+4) and the entry cleared (memset 0x3124F4); then obj->+0x44 = 0
#include "ps2x_decomp.h"
namespace fn_0013a538 {
PS2X_DECOMP(0x13A538, ReleaseAll_13A538, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x44));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x44)); ++i)
    {
        const uint32_t e = obj + 0x48 + static_cast<uint32_t>(i) * 0xC;
        const uint32_t s = g.ld32(e + 4);
        if (s != 0)
        {
            const uint32_t r = call(rdram, ctx, runtime, 0x25E7D8u, {s});
            if (r != 0)
                call(rdram, ctx, runtime, 0x25E668u, {r, s});
        }
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(e + 4)});
        call(rdram, ctx, runtime, 0x3124F4u, {e, 0, 0xC});
    }
    g.st32(obj + 0x44, 0);
    retVoid(ctx);
}
} // namespace fn_0013a538

// ===== 0x13A5D8 SetHighByte62To40 (was 0013a5d8_SetHighByte62To40.cpp) =====
// 0x13A5D8 SetHighByte62To40(obj): SetHighByte62 (0x25EC60)(obj, 0x40); returns obj (the whole register)
#include "ps2x_decomp.h"
namespace fn_0013a5d8 {
PS2X_DECOMP(0x13A5D8, SetHighByte62To40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t objWhole = reg64(ctx, 4);
    setReg(ctx, 5, 0x40u);
    call(rdram, ctx, runtime, 0x25EC60u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0013a5d8

// ===== 0x13A608 StaticConstructors_13A608 (was 0013a608_StaticConstructors_13A608.cpp) =====
// 0x13A608 StaticConstructors_13A608(): runs the static constructors of one source file: func_139FF0 (0x139FF0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013a608 {
PS2X_DECOMP(0x13A608, StaticConstructors_13A608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x139FF0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013a608

// ===== 0x13A628 StaticDestructors_13A628 (was 0013a628_StaticDestructors_13A628.cpp) =====
// 0x13A628 StaticDestructors_13A628(): runs the static destructors of one source file: func_139FF0 (0x139FF0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013a628 {
PS2X_DECOMP(0x13A628, StaticDestructors_13A628, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x139FF0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013a628

// ===== 0x13A648 FindTargets_13A648 (was 0013a648_FindTargets_13A648.cpp) =====
// 0x13A648 FindTargets_13A648(obj, x): as FindTargets_138B78 for another kind of object, without its
// guard: func_1285A8 (0x1285A8)(obj, x) first; the bytes +0x2DA0..+0x2DA3 are cleared and func_1FC700
// (0x1FC700)(&cursor,
// x, *0x701A68) finds records; for each record r with r->+4 = 0 whose name r + 8 func_2018F0 (0x2018F0)(r + 8, &key,
// 0,
// &id) splits, the hook *(0x73108C + 0x24)(0x68EDA0, key) says no to and whose id is set: for both lists *0x338410
// and
// *0x338414 that func_1971A0 (0x1971A0)(list, id) finds it in, func_163568 (0x163568)(*0x338668, r + 8, +0x124 ?
// +0x118
// : 0, obj + 0x2DA0, 1) gives a target t, and t->+0x40 goes to +0x2DA4 / +0x2DA8 when t and t->+0x660 are set
#include "ps2x_decomp.h"
namespace fn_0013a648 {
PS2X_DECOMP(0x13A648, FindTargets_13A648, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t cursor = frame.at(0), key = frame.at(0x10), id = frame.at(0x14);
    call(rdram, ctx, runtime, 0x1285A8u, {obj, x});
    g.st8(obj + 0x2DA0, 0);
    g.st8(obj + 0x2DA3, 0);
    g.st8(obj + 0x2DA2, 0);
    g.st8(obj + 0x2DA1, 0);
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
            if (call(rdram, ctx, runtime, hook, {0x68EDA0u, g.ld32(key)}) == 0 && g.ld32(id) != 0)
            {
                for (uint32_t k = 0; k < 2; ++k)
                {
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x338410u + 4 * k), g.ld32(id)}) == 0)
                        continue;
                    const uint32_t finder = g.ld32(0x338668u);
                    const uint32_t user = g.ld32(obj + 0x124) != 0 ? g.ld32(obj + 0x118) : 0u;
                    const uint32_t t = call(rdram, ctx, runtime, 0x163568u, {finder, r + 8, user, obj + 0x2DA0, 1});
                    if (t != 0 && g.ld32(t + 0x660) != 0)
                        g.st32(obj + 0x2DA4 + 4 * k, g.ld32(t + 0x40));
                }
            }
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
} // namespace fn_0013a648

// ===== 0x13A7E8 Update_13A7E8 (was 0013a7e8_Update_13A7E8.cpp) =====
// 0x13A7E8 Update_13A7E8(obj): func_128FE8 (0x128FE8)(obj); the two bones +0x2D9C / +0x2D98 are found once
// (func_276380 (0x276380)(+0x12C->+4, +0x12C->+0x20->+0x20)); the message *0x6B45F8 (1) is sent (func_1FF460
// (0x1FF460));
// then +0x285C = the smaller of itself and max(0, rand() * 2^-31 * 0 + 0.5) (func_316030 (0x316030)), as the game
// does.
// Returns the address the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013a7e8 {
PS2X_DECOMP(0x13A7E8, Update_13A7E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t msg = frame.at(0), zero = frame.at(0x10), value = frame.at(0x14);
    call(rdram, ctx, runtime, 0x128FE8u, {obj});
    for (const uint32_t slot : {0x2D9Cu, 0x2D98u})
    {
        if (g.ld32(obj + slot) != 0)
            continue;
        const uint32_t model = g.ld32(obj + 0x12C);
        const uint32_t root = g.ld32(g.ld32(model + 0x20) + 0x20);
        g.st32(obj + slot, call(rdram, ctx, runtime, 0x276380u, {g.ld32(model + 4), root}));
    }
    const uint32_t to = g.ld32(0x6B45F8u);
    g.st32(msg + 4, 1);
    g.st32(msg, to);
    if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {msg, to});
    const uint32_t r = call(rdram, ctx, runtime, 0x316030u);
    ctx->f[0] = FPU_CVT_S_W(static_cast<int32_t>(r));
    ctx->f[2] = asFloat(0x30000000u); // 2^-31
    ctx->f[1] = 0.0f;
    ctx->f[3] = 0.5f;
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[2]);
    g.stf(zero, ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[3]);
    const bool above = setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0]));
    g.stf(value, ctx->f[0]);
    uint32_t pick = above ? value : zero;
    ctx->f[1] = g.ldf(pick);
    ctx->f[0] = g.ldf(obj + 0x285C);
    pick = obj + 0x285C;
    const bool less = setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1]));
    g.stf(value, ctx->f[1]);
    if (less)
        pick = value;
    ctx->f[0] = g.ldf(pick);
    g.stf(obj + 0x285C, ctx->f[0]);
    ret(ctx, pick);
}
} // namespace fn_0013a7e8

// ===== 0x13A910 BuildUprightMatrix_13A910 (was 0013a910_BuildUprightMatrix_13A910.cpp) =====
// 0x13A910 BuildUprightMatrix_13A910(_, matrix, obj): the matrix of obj's record 0x12 (CallFindIndex16_101A20 /
// GetRecord64_101AF0) through obj's frame (+0x40's +0x10, MatrixTransform24BE90 mode 2), stood upright: up (0, 1, 0),
// the at row flattened (y 0) and normalized, right = up x at, and the height (+0x34) taken from the player's
// position (the named ref GetPlayer 0x6B45E0 through NotifyAndRelease_1FF460, then GetPart40_13C330), then
// ClearFlags20003_24B650.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never
// ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013a910 {
PS2X_DECOMP(0x13A910, BuildUprightMatrix_13A910, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t matrix = arg(ctx, 1), obj = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    const uint32_t note = frame.at(0);
    const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {obj, 0x12});
    call(rdram, ctx, runtime, 0x101AF0u, {obj, index, matrix});
    call(rdram, ctx, runtime, 0x24BE90u, {matrix, g.ld32(obj + 0x40) + 0x10, 2});
    // upright: up (0, 1, 0), at flattened
    const uint32_t up = matrix + 0x10, at = matrix + 0x20;
    g.stf(at + 4, 0.0f);
    g.stf(up + 4, 1.0f);
    g.stf(up + 8, 0.0f);
    g.stf(up, 0.0f);
    call(rdram, ctx, runtime, 0x24EA20u, {at, at});
    {
        const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        const float ax = g.ldf(at), ay = g.ldf(at + 4), az = g.ldf(at + 8);
        g.stf(matrix, FPU_SUB_S(FPU_MUL_S(uy, az), FPU_MUL_S(uz, ay)));
        g.stf(matrix + 8, FPU_SUB_S(FPU_MUL_S(ux, ay), FPU_MUL_S(uy, ax)));
        g.stf(matrix + 4, FPU_SUB_S(FPU_MUL_S(uz, ax), FPU_MUL_S(ux, az)));
    }
    // the height from the player
    const uint32_t player = g.ld32(0x6B45E0u);
    g.st32(note, player);
    g.st32(note + 4, 0);
    if (player != g.ld32(0x701A70u) && g.ld32(player) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {note});
    const uint32_t position = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(note + 4)});
    g.stf(matrix + 0x34, g.ldf(position + 4));
    call(rdram, ctx, runtime, 0x24B650u, {matrix});
    retVoid(ctx);
}
} // namespace fn_0013a910

// ===== 0x13AA28 Update_13AA28 (was 0013aa28_Update_13AA28.cpp) =====
// 0x13AA28 Update_13AA28(obj, f12 dt): func_12A490 (0x12A490) and func_13ABE8 (0x13ABE8)(obj, dt); +0x2DB8 = 1
// when the current animation name (func_1A0860 (0x1A0860)(+0x360)) is "0x68EDC0" or "0x68EDC8" (func_197160
// (0x197160)); func_13B3B0 (0x13B3B0)(obj, the motion +0x1E0 is func_101BA0 (0x101BA0)(obj + 0x40, 0x68EDD0));
// func_19FF28 (0x19FF28)(+0x360, +0x2D90, 0). The player (asked of *0x6B45E0 with func_1FF460 (0x1FF460)) whose state
// name (+0x34/+0xC0) is not 0x68EDE8 (func_317258 (0x317258)) sets +0x2DBC; while it is set, a player not in
// +0x34/+0xF8
// or a +0x360->+0x810 above 15 plays the sound (19FF28(.., 1)) and clears it. A pending +0x2DAC goes to func_165AF8
// (0x165AF8)(*0x338668, ..). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013aa28 {
PS2X_DECOMP(0x13AA28, Update_13AA28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    const uint32_t msg = frame.at(0);
    call(rdram, ctx, runtime, 0x12A490u, {obj});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x13ABE8u, {obj});
    const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x360});
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68EDC0u}) != 0 ||
        call(rdram, ctx, runtime, 0x197160u, {name, 0x68EDC8u}) != 0)
        g.st32(obj + 0x2DB8, 1);
    const uint32_t motion = g.ld32(obj + 0x1E0);
    const bool idle = motion == call(rdram, ctx, runtime, 0x101BA0u, {obj + 0x40, 0x68EDD0u});
    call(rdram, ctx, runtime, 0x13B3B0u, {obj, idle ? 1u : 0u});
    const uint32_t sounds = obj + 0x360, cue = obj + 0x2D90;
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, cue, 0});
    const uint32_t to = g.ld32(0x6B45E0u);
    g.st32(msg + 0, to);
    g.st32(msg + 4, 0);
    if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    const uint32_t player = g.ld32(msg + 4);
    const uint32_t vtable = g.ld32(player + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xC0));
    const uint32_t method = g.ld32(vtable + 0xC4);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {player + delta});
    if (call(rdram, ctx, runtime, 0x317258u, {reg(ctx, 2), 0x68EDE8u}) == 0)
        g.st32(obj + 0x2DBC, 1);
    bool play = false;
    if (g.ld32(obj + 0x2DBC) != 0)
    {
        const uint32_t vtable2 = g.ld32(player + 0x34);
        const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xF8));
        const uint32_t method2 = g.ld32(vtable2 + 0xFC);
        setReg(ctx, 3, vtable2);
        setReg(ctx, 2, method2);
        call(rdram, ctx, runtime, method2, {player + delta2});
        play = reg(ctx, 2) == 0;
    }
    if (!play)
    {
        ctx->f[1] = g.ldf(sounds + 0x810);
        ctx->f[0] = 15.0f;
        play = setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1]));
        if (!play)
            setReg(ctx, 4, sounds);
    }
    if (play)
    {
        call(rdram, ctx, runtime, 0x19FF28u, {sounds, cue, 1});
        g.st32(obj + 0x2DBC, 0);
    }
    const uint32_t pending = g.ld32(obj + 0x2DAC);
    if (pending == 0)
    {
        setReg(ctx, 5, 0);
        ret(ctx, 0x340000u);
        return;
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x165AF8u, {g.ld32(0x338668u), pending});
    g.st32(obj + 0x2DAC, 0);
    ret(ctx, v0);
}
} // namespace fn_0013aa28

// ===== 0x13ABE8 AimAtPlayer_13ABE8 (was 0013abe8_AimAtPlayer_13ABE8.cpp) =====
// 0x13ABE8 AimAtPlayer_13ABE8(obj): an enemy's aiming blend. Unless +0x2DB8 holds it, the player (the answer of the
// handle at 0x6B45E0, NotifyAndRelease_1FF460 (0x1FF460)) is compared with obj's part +0x40 (GetPart40Vec40_13C308
// (0x13C308)): the flat direction to the player against the part's side row (GetPart10_13C350 (0x13C350)) gives the
// side +0x2DC0 (1 when on the left), and the angle off its facing (GetPart30_13C3C0 (0x13C3C0), Acosf26CC80_26CC80
// (0x26CC80), in degrees over 50, kept to 0..1) the blend +0x2DB0. The aim motion +0x2DB4 is the side's aim motion of
// whichever of three named motions is playing (FindEntry60ByName_101BA0 (0x101BA0); -1, and nothing more, with none).
// Both element arrays +0x2D98 / +0x2D9C take their motions' records (GetRecord60Word24_101CF8 (0x101CF8), _275570
// (0x275570)), step on (GetFloatOf198_102530 (0x102530), StepTowards_276498 (0x276498)) and are blended by +0x2DB0
// (BlendElementArrays_2764E0 (0x2764E0)), then BlendMotions_102040 (0x102040) and CallIfFieldC70_125E90 (0x125E90).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013abe8 {
PS2X_DECOMP(0x13ABE8, AimAtPlayer_13ABE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t msg = frame.at(0), theirs = frame.at(0x10), mine = frame.at(0x20), dir = frame.at(0x30);
    const uint32_t low = frame.at(0x40), high = frame.at(0x44);
    const uint32_t part = obj + 0x40;
    if (g.ld32(obj + 0x2DB8) == 0)
    {
        const uint32_t handle = g.ld32(0x6B45E0u);
        g.st32(msg, handle);
        g.st32(msg + 4, 0);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        call(rdram, ctx, runtime, 0x13C308u, {g.ld32(msg + 4), theirs});
        call(rdram, ctx, runtime, 0x13C308u, {part, mine});
        g.stu64(dir, g.ldu64(theirs));
        g.st32(dir + 8, g.ld32(theirs + 8));
        g.stf(dir + 0, FPU_SUB_S(g.ldf(dir + 0), g.ldf(mine + 0)));
        g.stf(dir + 8, FPU_SUB_S(g.ldf(dir + 8), g.ldf(mine + 8)));
        g.st32(dir + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        float k = ctx->f[1];
        if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
            k = FPU_DIV_S(1.0f, ctx->f[1]);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
        auto dot = [&](uint32_t row) {
            const float x = FPU_MUL_S(g.ldf(dir + 0), g.ldf(row + 0)), y = FPU_MUL_S(g.ldf(dir + 4), g.ldf(row + 4));
            return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(dir + 8), g.ldf(row + 8)));
        };
        const uint32_t sideRow = call(rdram, ctx, runtime, 0x13C350u, {part});
        g.st32(obj + 0x2DC0, setCC(ctx, FPU_C_LT_S(dot(sideRow), 0.0f)) ? 1u : 0u);
        const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj + 0x40});
        ctx->f[12] = dot(facing);
        g.stf(obj + 0x2DB0, ctx->f[12]);
        call(rdram, ctx, runtime, 0x26CC80u);
        const float most = 50.0f;
        const float blend = FPU_DIV_S(FPU_DIV_S(FPU_MUL_S(ctx->f[0], 180.0f), asFloat(0x40490FD8u)), most); // pi
        g.stf(low, 0.0f);
        g.stf(obj + 0x2DB0, blend);
        // kept to 0..1 by picking the bound's address, as std::max / std::min do
        const uint32_t atLeast = setCC(ctx, FPU_C_LT_S(blend, 0.0f)) ? low : obj + 0x2DB0;
        const float b1 = g.ldf(atLeast);
        g.stf(obj + 0x2DB0, b1);
        g.stf(high, 1.0f);
        const uint32_t atMost = setCC(ctx, FPU_C_LT_S(1.0f, b1)) ? high : obj + 0x2DB0;
        ctx->f[0] = g.ldf(atMost);
        g.stf(obj + 0x2DB0, ctx->f[0]);
    }
    g.st32(obj + 0x2DB4, 0xFFFFFFFFu);
    // each motion name, then its aim motions for the left and the right side
    static const uint32_t kNames[3][3] = {{0x68EE00u, 0x68EE18u, 0x68EE30u},
                                          {0x68EE48u, 0x68EE60u, 0x68EE78u},
                                          {0x68EE90u, 0x68EEA0u, 0x68EEB8u}};
    for (const auto &names : kNames)
    {
        const uint32_t current = g.ld32(part + 0x1A0);
        if (call(rdram, ctx, runtime, 0x101BA0u, {part, names[0]}) == current)
        {
            const uint32_t aim = g.ld32(obj + 0x2DC0) != 0 ? names[1] : names[2];
            g.st32(obj + 0x2DB4, call(rdram, ctx, runtime, 0x101BA0u, {part, aim}));
        }
    }
    if (g.ld32(obj + 0x2DB4) == 0xFFFFFFFFu)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t r1 = call(rdram, ctx, runtime, 0x101CF8u, {part, g.ld32(part + 0x1A0)});
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x2D98), r1});
    const uint32_t r2 = call(rdram, ctx, runtime, 0x101CF8u, {part, g.ld32(obj + 0x2DB4)});
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x2D9C), r2});
    for (uint32_t array : {0x2D98u, 0x2D9Cu})
    {
        call(rdram, ctx, runtime, 0x102530u, {part});
        ctx->f[12] = ctx->f[0];
        call(rdram, ctx, runtime, 0x276498u, {g.ld32(obj + array)});
    }
    ctx->f[12] = g.ldf(obj + 0x2DB0);
    const uint32_t elements = g.ld32(g.ld32(part + 0xEC) + 0x20);
    call(rdram, ctx, runtime, 0x2764E0u, {elements, g.ld32(obj + 0x2D98), g.ld32(obj + 0x2D9C)});
    call(rdram, ctx, runtime, 0x102040u, {part});
    call(rdram, ctx, runtime, 0x125E90u, {part});
    retVoid(ctx);
}
} // namespace fn_0013abe8

// ===== 0x13AFC8 FileStatics_13AFC8 (was 0013afc8_FileStatics_13AFC8.cpp) =====
// 0x13AFC8 FileStatics_13AFC8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B47A8 = func_1FC9A8 (0x1FC9A8)(0x68F390) and the
// pool
// at 0x6B47B0 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68F390, New13B090_13B040 (0x13B040), 0x2DD0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0013afc8 {
PS2X_DECOMP(0x13AFC8, FileStatics_13AFC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B47A8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68F390u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B47B0u, 0x68F390u, 0x13B040u, 0x2DD0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B47B0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013afc8

// ===== 0x13B040 New13B090_13B040 (was 0013b040_New13B090_13B040.cpp) =====
// 0x13B040 New13B090_13B040(owner): allocates 0x2DD0 bytes (func_2023C0 (0x2023C0)(0x2DD0, 2)),
// constructs it with func_13B090 (0x13B090)(it, owner) and returns a pointer to its base part (+0x44), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013b040 {
PS2X_DECOMP(0x13B040, New13B090_13B040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x2DD0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13B090u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x44u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013b040

// ===== 0x13B088 Return0_13B088 (was 0013b088_Return0_13B088.cpp) =====
// 0x13B088 Return0_13B088(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_0013b088 {
PS2X_DECOMP(0x13B088, Return0_13B088, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_0013b088

// ===== 0x13B090 Construct_13B090 (was 0013b090_Construct_13B090.cpp) =====
// 0x13B090 Construct_13B090(obj): a constructor: the base constructor func_127718 (0x127718)(obj), then the
// vtables +0x7C = 0x68F048, +0x88 = 0x68EF28, +0xC4 = 0x68EEE8, +0x354 = 0x68EED0, +0x74 = 0x68F068, +0x30 =
// 0x68F328, +0x2D90 = 0x68ED90, +0x2D5C = 1, and +0x2D94,
// +0x2D98, +0x2D9C, +0x2DA4, +0x2DA8, +0x2DAC, +0x2DB0, +0x2DB8, +0x2DBC, +0x2DC0 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0013b090 {
PS2X_DECOMP(0x13B090, Construct_13B090, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x127718u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x7C, 0x68F048u);
    g.st32(o + 0x88, 0x68EF28u);
    g.st32(o + 0xC4, 0x68EEE8u);
    g.st32(o + 0x354, 0x68EED0u);
    g.st32(o + 0x74, 0x68F068u);
    g.st32(o + 0x30, 0x68F328u);
    g.st32(o + 0x2D90, 0x68ED90u);
    g.st32(o + 0x2D5C, 1);
    for (const uint32_t at : {0x2D94u, 0x2D98u, 0x2D9Cu, 0x2DA4u, 0x2DA8u, 0x2DACu, 0x2DB8u, 0x2DB0u, 0x2DC0u, 0x2DBCu})
        g.st32(o + at, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013b090

// ===== 0x13B140 Destroy_13B140 (was 0013b140_Destroy_13B140.cpp) =====
// 0x13B140 Destroy_13B140(obj, flags): a destructor: the vtables +0x7C = 0x68F048, +0x88 = 0x68EF28, +0xC4 =
// 0x68EEE8, +0x354 = 0x68EED0, +0x74 = 0x68F068, +0x30 = 0x68F328,
// the handles +0x2D9C and +0x2D98 released (func_276428 (0x276428)) and cleared when set, then the base destructor
// func_127D80 (0x127D80)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0013b140 {
PS2X_DECOMP(0x13B140, Destroy_13B140, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t first = g.ld32(obj + 0x2D9C);
    g.st32(obj + 0x7C, 0x68F048u);
    g.st32(obj + 0x88, 0x68EF28u);
    g.st32(obj + 0xC4, 0x68EEE8u);
    g.st32(obj + 0x354, 0x68EED0u);
    g.st32(obj + 0x74, 0x68F068u);
    g.st32(obj + 0x30, 0x68F328u);
    setReg(ctx, 6, 0x68EED0u); // a2-t1 still hold vtables (and the first handle) at the first call, as in the game
    setReg(ctx, 7, 0x68F068u);
    setReg(ctx, 8, 0x68F328u);
    setReg(ctx, 9, first);
    if (first != 0)
    {
        call(rdram, ctx, runtime, 0x276428u, {first});
        g.st32(obj + 0x2D9C, 0);
    }
    if (g.ld32(obj + 0x2D98) != 0)
    {
        call(rdram, ctx, runtime, 0x276428u, {g.ld32(obj + 0x2D98)});
        g.st32(obj + 0x2D98, 0);
    }
    call(rdram, ctx, runtime, 0x127D80u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0013b140

// ===== 0x13B1F0 CallUnlessCurrent_13B1F0 (was 0013b1f0_CallUnlessCurrent_13B1F0.cpp) =====
// 0x13B1F0 CallUnlessCurrent_13B1F0(a0, item): unless item->+0 is the word at 0x6B45F8, func_1291D0
// (0x1291D0)(a0, item) and returns what that returns; else returns item->+0
#include "ps2x_decomp.h"
namespace fn_0013b1f0 {
PS2X_DECOMP(0x13B1F0, CallUnlessCurrent_13B1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t current = g.ld32(0x6B45F8u);
    const uint32_t first = g.ld32(arg(ctx, 1));
    setReg(ctx, 3, current);
    setReg(ctx, 2, first);
    if (first != current)
        call(rdram, ctx, runtime, 0x1291D0u);
    retVoid(ctx);
}
} // namespace fn_0013b1f0

// ===== 0x13B220 SetIdentity_13B220 (was 0013b220_SetIdentity_13B220.cpp) =====
// 0x13B220 SetIdentity_13B220(m): makes the 4x4 float matrix m the identity on its upper 3x4
// (1.0 on the diagonal at +0, +0x14, +0x28; 0 at +4, +8, +0x10, +0x18, +0x20, +0x24, +0x30, +0x34, +0x38) and sets
// bits
// 0x20003 in its flags word at +0xC
#include "ps2x_decomp.h"
namespace fn_0013b220 {
PS2X_DECOMP(0x13B220, SetIdentity_13B220, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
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
} // namespace fn_0013b220

// ===== 0x13B280 Refresh_13B280 (was 0013b280_Refresh_13B280.cpp) =====
// 0x13B280 Refresh_13B280(obj): a method (vtable 0x68F124; funcs2 starts it 2 words early, a dead tail):
// Refresh_12BA90, then clears +0x2DB8.
#include "ps2x_decomp.h"
namespace fn_0013b280 {
PS2X_DECOMP(0x13B280, Refresh_13B280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x12BA90u, {obj});
    g.st32(obj + 0x2DB8, 0);
    retVoid(ctx);
}
} // namespace fn_0013b280

// ===== 0x13B2A8 SetName_13B2A8 (was 0013b2a8_SetName_13B2A8.cpp) =====
// 0x13B2A8 SetName_13B2A8(obj, name) with three floats: when name matches 0x68EDB0 (func_197160 (0x197160)):
// fills a request on the stack (method 0xA8 of the vtable at +0x74 of the part at obj + 0x40, then the callbacks
// 0x13B220 and 0x13A910, +0x1C = obj + 0x40), starts the sound +0x2DA8 with func_165AB8 (0x165AB8)(*0x338668, it,
// obj->+0x4C, request, 0, 0) and, when the result's +0x20 is set, func_165718 (0x165718)(*0x338668, its +0, 0) and
// +0x2DAC = its +0; otherwise func_12B7A8 (0x12B7A8)(obj, name) with the three floats
#include "ps2x_decomp.h"
namespace fn_0013b2a8 {
PS2X_DECOMP(0x13B2A8, SetName_13B2A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const float x = ctx->f[12], y = ctx->f[13], z = ctx->f[14];
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68EDB0u}) == 0)
    {
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = z;
        call(rdram, ctx, runtime, 0x12B7A8u, {obj, name});
        retVoid(ctx);
        return;
    }
    const uint32_t part = obj + 0x40;
    const uint32_t vtable = g.ld32(obj + 0x74);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {part + delta, frame.at(0)});
    const uint32_t sounds = g.ld32(0x338668u);
    g.st32(frame.at(4), 0x13A910u);
    g.st32(frame.at(0x1C), part);
    g.st32(frame.at(0), 0x13B220u);
    const uint32_t sound = g.ld32(obj + 0x2DA8);
    const uint32_t r = call(rdram, ctx, runtime, 0x165AB8u, {sounds, sound, g.ld32(obj + 0x4C), frame.at(0), 0, 0});
    if (g.ld32(r + 0x20) != 0)
    {
        call(rdram, ctx, runtime, 0x165718u, {sounds, g.ld32(r), 0});
        g.st32(obj + 0x2DAC, g.ld32(r));
    }
    retVoid(ctx);
}
} // namespace fn_0013b2a8

// ===== 0x13B3B0 StopCurrentSound_13B3B0 (was 0013b3b0_StopCurrentSound_13B3B0.cpp) =====
// 0x13B3B0 StopCurrentSound_13B3B0(unused, x): sound = the word at 0x6B45F8; unless it is the "none" handle
// (the word at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, x}); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013b3b0 {
PS2X_DECOMP(0x13B3B0, StopCurrentSound_13B3B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t sound = g.ld32(0x6B45F8u), none = g.ld32(0x701A70u);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 4, sound);
    setReg(ctx, 2, none);
    g.st32(frame.at(4), arg(ctx, 1));
    g.st32(frame.at(0), sound);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        if (playing != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    retVoid(ctx);
}
} // namespace fn_0013b3b0

// ===== 0x13B3F8 StaticConstructors_13B3F8 (was 0013b3f8_StaticConstructors_13B3F8.cpp) =====
// 0x13B3F8 StaticConstructors_13B3F8(): runs the static constructors of one source file: func_13AFC8 (0x13AFC8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013b3f8 {
PS2X_DECOMP(0x13B3F8, StaticConstructors_13B3F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13AFC8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013b3f8

// ===== 0x13B418 StaticDestructors_13B418 (was 0013b418_StaticDestructors_13B418.cpp) =====
// 0x13B418 StaticDestructors_13B418(): runs the static destructors of one source file: func_13AFC8 (0x13AFC8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013b418 {
PS2X_DECOMP(0x13B418, StaticDestructors_13B418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13AFC8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013b418

// ===== 0x13B438 ReadRecords_13B438 (was 0013b438_ReadRecords_13B438.cpp) =====
// 0x13B438 ReadRecords_13B438(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), method 0x40 of obj's
// vtable at +0x34 with x, func_107270 (0x107270)(obj + 0x4C, x), then func_1FC700 (0x1FC700)(&cursor, x, *0x6B47B8)
// finds x's records; for each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)
// (&cursor, 1)): a record of kind 0 puts r->+8 in a word on the stack and, when it and obj->+0xC4 are set, gives
// func_255168 (0x255168)(obj->+0xC4, 0x13BA58, &word)
#include "ps2x_decomp.h"
namespace fn_0013b438 {
PS2X_DECOMP(0x13B438, ReadRecords_13B438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, x});
    call(rdram, ctx, runtime, 0x107270u, {obj + 0x4C, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47B8u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                const uint32_t word = g.ld32(r + 8);
                g.st32(frame.at(0x10), word);
                if (g.ld32(obj + 0xC4) != 0 && word != 0)
                    call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0xC4), 0x13BA58u, frame.at(0x10)});
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0013b438

// ===== 0x13B510 ReadRecords_13B510 (was 0013b510_ReadRecords_13B510.cpp) =====
// 0x13B510 ReadRecords_13B510(obj, x): func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) finds x's records; for
// each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record
// of kind 1 gives func_1FE580 (0x1FE580)(obj->+0x40, r) when obj->+0x40 is set; one of kind 4 gives
// func_13BBC0 (0x13BBC0)(obj, obj->+0xC4, r->+8 == 0)
#include "ps2x_decomp.h"
namespace fn_0013b510 {
PS2X_DECOMP(0x13B510, ReadRecords_13B510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 1 && g.ld32(obj + 0x40) != 0)
                call(rdram, ctx, runtime, 0x1FE580u, {g.ld32(obj + 0x40), r});
            else if (kind == 4)
                call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), g.ld32(r + 8) == 0 ? 1u : 0u});
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0013b510

// ===== 0x13B600 FileStatics_13B600 (was 0013b600_FileStatics_13B600.cpp) =====
// 0x13B600 FileStatics_13B600(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6B47B8 = func_1FC9A8 (0x1FC9A8)(0x68F5F0); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_0013b600 {
PS2X_DECOMP(0x13B600, FileStatics_13B600, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x68F5F0u});
        g.st32(0x6B47B8u, made);
    }
    retVoid(ctx);
}
} // namespace fn_0013b600

// ===== 0x13B640 CallGetPart40Ex_13B640 (was 0013b640_CallGetPart40Ex_13B640.cpp) =====
// 0x13B640 CallGetPart40Ex_13B640(obj): res = GetPart40_13C340 (0x13C340)(a0 as it came), then *obj (64-bit) =
// res->+0 (8 bytes), then obj->+8 = res->+8, then obj->+0xC = 0; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013b640 {
PS2X_DECOMP(0x13B640, CallGetPart40Ex_13B640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint32_t res = call(rdram, ctx, runtime, 0x13C340u);
    const uint64_t t1 = g.ldu64(res);
    const uint32_t t2 = g.ld32(res + 8);
    g.stu64(obj, t1);
    g.st32(obj + 8, t2);
    g.st32(obj + 0xC, 0);
    retVoid(ctx);
}
} // namespace fn_0013b640

// ===== 0x13B680 GetFieldC8_13B680 (was 0013b680_GetFieldC8_13B680.cpp) =====
// 0x13B680 GetFieldC8_13B680(obj): the word at +0xC8 of the object.
#include "ps2x_decomp.h"
namespace fn_0013b680 {
PS2X_DECOMP(0x13B680, GetFieldC8_13B680, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xC8));
}
} // namespace fn_0013b680

// ===== 0x13B688 DoNothing_13B688 (was 0013b688_DoNothing_13B688.cpp) =====
// 0x13B688 DoNothing_13B688(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013b688 {
PS2X_DECOMP(0x13B688, DoNothing_13B688, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013b688

// ===== 0x13B690 DoNothing_13B690 (was 0013b690_DoNothing_13B690.cpp) =====
// 0x13B690 DoNothing_13B690(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013b690 {
PS2X_DECOMP(0x13B690, DoNothing_13B690, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013b690

// ===== 0x13B698 DoNothing_13B698 (was 0013b698_DoNothing_13B698.cpp) =====
// 0x13B698 DoNothing_13B698(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013b698 {
PS2X_DECOMP(0x13B698, DoNothing_13B698, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013b698

// ===== 0x13B6A0 DoNothing_13B6A0 (was 0013b6a0_DoNothing_13B6A0.cpp) =====
// 0x13B6A0 DoNothing_13B6A0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013b6a0 {
PS2X_DECOMP(0x13B6A0, DoNothing_13B6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013b6a0

// ===== 0x13B6A8 Construct_13B6A8 (was 0013b6a8_Construct_13B6A8.cpp) =====
// 0x13B6A8 Construct_13B6A8(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x),
// +0x44 = 0, the member at +0x48 (vtable 0x68F600, set up by func_107A68 (0x107A68)(obj + 0x4C)), vtables +0x3C =
// 0x68F548, +0x84 = 0x68F3E8, +0x34 = 0x68F568, +0x48 = 0x68F428, the member at +0x88 set up (func_13BDE8
// (0x13BDE8)),
// +0xC4 = 0, +0xD0 = 1, then func_13B750 (0x13B750)(obj, x, 1); returns obj
#include "ps2x_decomp.h"
namespace fn_0013b6a8 {
PS2X_DECOMP(0x13B6A8, Construct_13B6A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(o + 0x44, 0);
    g.st32(o + 0x48, 0x68F600u);
    call(rdram, ctx, runtime, 0x107A68u, {o + 0x4C});
    g.st32(o + 0x3C, 0x68F548u);
    g.st32(o + 0x84, 0x68F3E8u);
    g.st32(o + 0x34, 0x68F568u);
    g.st32(o + 0x48, 0x68F428u);
    call(rdram, ctx, runtime, 0x13BDE8u, {o + 0x88, 0x68F3E8u, 0x68F568u});
    g.st32(o + 0xC4, 0);
    g.st32(o + 0xD0, 1);
    call(rdram, ctx, runtime, 0x13B750u, {o, x, 1});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013b6a8

// ===== 0x13B750 Load_13B750 (was 0013b750_Load_13B750.cpp) =====
// 0x13B750 Load_13B750(obj, x, flag): +0xC4 = func_200F40 (0x200F40)(x, obj + 0x38) when flag is set, else
// func_200F70 (0x200F70)(x, obj + 0x38); +0xD4 = flag; when +0xC4 is set func_2018F0 (0x2018F0)(func_1FE2A8
// (0x1FE2A8)(x), &a, 0, &b), else func_107070 (0x107070)(obj + 0x4C, x), +0xC4 = func_107B60 (0x107B60)(obj + 0x4C)
// and the message 0x6F8880 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); then +0xC8 = +0xCC = 0,
// func_13C2A8 (0x13C2A8)(obj, obj->+0xC4->+4), func_226810 (0x226810)(obj->+0x40), func_13BD00 (0x13BD00)(obj)
#include "ps2x_decomp.h"
namespace fn_0013b750 {
PS2X_DECOMP(0x13B750, Load_13B750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1), flag = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    g.st32(obj + 0xC4, call(rdram, ctx, runtime, flag != 0 ? 0x200F40u : 0x200F70u, {x, obj + 0x38}));
    g.st32(obj + 0xD4, flag);
    if (g.ld32(obj + 0xC4) != 0)
    {
        const uint32_t k = call(rdram, ctx, runtime, 0x1FE2A8u, {x});
        call(rdram, ctx, runtime, 0x2018F0u, {k, frame.at(0), 0, frame.at(4)});
    }
    else
    {
        call(rdram, ctx, runtime, 0x107070u, {obj + 0x4C, x});
        g.st32(obj + 0xC4, call(rdram, ctx, runtime, 0x107B60u, {obj + 0x4C}));
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    }
    const uint32_t c4 = g.ld32(obj + 0xC4);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xCC, 0);
    call(rdram, ctx, runtime, 0x13C2A8u, {obj, g.ld32(c4 + 4)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(obj + 0x40)});
    call(rdram, ctx, runtime, 0x13BD00u, {obj});
    retVoid(ctx);
}
} // namespace fn_0013b750

// ===== 0x13B858 Destroy_13B858 (was 0013b858_Destroy_13B858.cpp) =====
// 0x13B858 Destroy_13B858(obj, flags): a destructor: +0x40 = 0, vtables +0x3C = 0x68F548, +0x48 = 0x68F428,
// +0x84 = 0x68F3E8, +0x34 = 0x68F568; the message 0x6F8880 unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)) when
// func_107B60 (0x107B60)(obj + 0x4C) is set, func_13B9B8 (0x13B9B8)(obj, obj->+0xC), func_2557E0 (0x2557E0)(obj->
// +0xC4) when +0xD4 is set, +0xC4 = 0, func_107AB8 (0x107AB8)(obj + 0x4C, 0), +0x48 = 0x68F600, then the base
// destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0013b858 {
PS2X_DECOMP(0x13B858, Destroy_13B858, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x3C, 0x68F548u);
    g.st32(obj + 0x48, 0x68F428u);
    g.st32(obj + 0x84, 0x68F3E8u);
    g.st32(obj + 0x34, 0x68F568u);
    setReg(ctx, 6, 0x68F3E8u); // a2/a3 still hold vtables at the call, as in the game
    setReg(ctx, 7, 0x68F568u);
    const uint32_t r = call(rdram, ctx, runtime, 0x107B60u, {obj + 0x4C});
    setReg(ctx, 5, 0x700000u);
    if (r != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x13B9B8u, {obj, g.ld32(obj + 0xC)});
    if (g.ld32(obj + 0xD4) != 0)
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0xC4)});
    g.st32(obj + 0xC4, 0);
    call(rdram, ctx, runtime, 0x107AB8u, {obj + 0x4C, 0});
    g.st32(obj + 0x48, 0x68F600u);
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0013b858

// ===== 0x13B928 CallIfFieldC_13B928 (was 0013b928_CallIfFieldC_13B928.cpp) =====
// 0x13B928 CallIfFieldC_13B928(obj): func_13B950 (0x13B950)(obj, obj->+0xC) when that is set; returns what
// that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"
namespace fn_0013b928 {
PS2X_DECOMP(0x13B928, CallIfFieldC_13B928, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = g.ld32(arg(ctx, 0) + 0xC);
    setReg(ctx, 5, item);
    if (item != 0)
        call(rdram, ctx, runtime, 0x13B950u);
    retVoid(ctx);
}
} // namespace fn_0013b928

// ===== 0x13B950 Start_13B950 (was 0013b950_Start_13B950.cpp) =====
// 0x13B950 Start_13B950(obj, x): when x is set: obj->+0xC = x, func_17BA40 (0x17BA40)(the object at 0x33870C,
// obj->+0xC4, x), obj's virtual method at vtable (+0x34) +0x68 with x, and obj->+0xC = x again
#include "ps2x_decomp.h"
namespace fn_0013b950 {
PS2X_DECOMP(0x13B950, Start_13B950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0xC, x);
    call(rdram, ctx, runtime, 0x17BA40u, {g.ld32(0x33870Cu), g.ld32(obj + 0xC4), x});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x68));
    const uint32_t method = g.ld32(vtable + 0x6C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, x});
    g.st32(obj + 0xC, x);
    retVoid(ctx);
}
} // namespace fn_0013b950

// ===== 0x13B9B8 Restart_13B9B8 (was 0013b9b8_Restart_13B9B8.cpp) =====
// 0x13B9B8 Restart_13B9B8(obj, x): obj->+0xC = 0, func_17BA68 (0x17BA68)(the object at 0x33870C, obj->+0xC4),
// obj's virtual method at vtable (+0x34) +0x70 with x, then obj->+0xC = 0 again
#include "ps2x_decomp.h"
namespace fn_0013b9b8 {
PS2X_DECOMP(0x13B9B8, Restart_13B9B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0xC, 0);
    call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0xC4)});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
    const uint32_t method = g.ld32(vtable + 0x74);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, x});
    g.st32(obj + 0xC, 0);
    retVoid(ctx);
}
} // namespace fn_0013b9b8

// ===== 0x13BA18 CallThenOnPart4C_13BA18 (was 0013ba18_CallThenOnPart4C_13BA18.cpp) =====
// 0x13BA18 CallThenOnPart4C_13BA18(obj, x): func_13C2F0 (0x13C2F0)(obj, x), then func_107B18
// (0x107B18)(obj + 0x4C, x); returns what the second returns
#include "ps2x_decomp.h"
namespace fn_0013ba18 {
PS2X_DECOMP(0x13BA18, CallThenOnPart4C_13BA18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x13C2F0u);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x107B18u, {obj + 0x4Cu});
    retVoid(ctx);
}
} // namespace fn_0013ba18

// ===== 0x13BA58 SetMode_13BA58 (was 0013ba58_SetMode_13BA58.cpp) =====
// 0x13BA58 SetMode_13BA58(obj, p): by the mode *p: 1 -> func_25EC60 (0x25EC60)(obj, 4), 3 ->
// func_25EC60(obj, 2), others (2 too) nothing; returns obj
#include "ps2x_decomp.h"
namespace fn_0013ba58 {
PS2X_DECOMP(0x13BA58, SetMode_13BA58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const int32_t mode = static_cast<int32_t>(g.ld32(arg(ctx, 1)));
    if (mode == 1)
        call(rdram, ctx, runtime, 0x25EC60u, {static_cast<uint32_t>(obj), 4});
    else if (mode == 3)
        call(rdram, ctx, runtime, 0x25EC60u, {static_cast<uint32_t>(obj), 2});
    else
        setReg(ctx, 5, static_cast<uint32_t>(mode));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013ba58

// ===== 0x13BAD8 ToggleBit338418 (was 0013bad8_ToggleBit338418.cpp) =====
// 0x13BAD8 ToggleBit338418(obj, on): with bit = the word at 0x338418 and mask = *(the word at 0x33841C):
// on (all 64 bits) 0: if bit 2 of the byte obj->+2 is set, 0x1DA868(obj, 0) and the bit is set in mask; on: if the
// bit is set in mask, 0x1DA868(obj, 1) and it is cleared; then bit goes up by one, held at 31; returns obj (the
// whole register)
#include "ps2x_decomp.h"
namespace fn_0013bad8 {
PS2X_DECOMP(0x13BAD8, ToggleBit338418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    if (reg64(ctx, 5) == 0)
    {
        if (g.ld8(obj + 2) & 4)
        {
            call(rdram, ctx, runtime, 0x1DA868u, {obj, 0});
            const uint32_t bit = g.ld32(0x338418u), mask = g.ld32(0x33841Cu);
            g.st32(mask, g.ld32(mask) | (1u << (bit & 31)));
        }
    }
    else
    {
        const uint32_t mask = g.ld32(0x33841Cu), bit = g.ld32(0x338418u);
        if (g.ld32(mask) & (1u << (bit & 31)))
        {
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, 1);
            call(rdram, ctx, runtime, 0x1DA868u);
            const uint32_t m2 = g.ld32(0x33841Cu), b2 = g.ld32(0x338418u);
            g.st32(m2, g.ld32(m2) & ~(1u << (b2 & 31)));
        }
    }
    const uint32_t next = g.ld32(0x338418u) + 1;
    g.st32(0x338418u, next);
    if (next >= 0x20)
        g.st32(0x338418u, 0x1F);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0013bad8

// ===== 0x13BBC0 ForEachChild_13BBC0 (was 0013bbc0_ForEachChild_13BBC0.cpp) =====
// 0x13BBC0 ForEachChild_13BBC0(obj, list, on): sets the globals 0x338418 = 0 and 0x33841C = obj + 0xCC, runs
// func_13BAD8 (0x13BAD8) on each entry of list (func_255168 (0x255168)(list, 0x13BAD8, on != 0)), then obj->+0xD0 =
// on
#include "ps2x_decomp.h"
namespace fn_0013bbc0 {
PS2X_DECOMP(0x13BBC0, ForEachChild_13BBC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 6);
    g.st32(0x338418u, 0);
    g.st32(0x33841Cu, obj + 0xCC);
    call(rdram, ctx, runtime, 0x255168u, {arg(ctx, 1), 0x13BAD8u, on != 0 ? 1u : 0u});
    g.st32(obj + 0xD0, static_cast<uint32_t>(on));
    retVoid(ctx);
}
} // namespace fn_0013bbc0

// ===== 0x13BC18 Finish_13BC18 (was 0013bc18_Finish_13BC18.cpp) =====
// 0x13BC18 Finish_13BC18(obj): when func_280B80 (0x280B80)(obj) is 2: func_280DD8 (0x280DD8)(obj, 1),
// func_280E48 (0x280E48)(obj) with 1.0f, and when func_280E98 (0x280E98)(obj) is 0: func_2806F0 (0x2806F0)(obj, 0),
// func_257DA8 (0x257DA8)(obj, 0) and func_107A18 (0x107A18)(0x68F3C0, obj->+0 + 0x10 when +0 is set, else 0x68F3B8);
// returns obj
#include "ps2x_decomp.h"
namespace fn_0013bc18 {
PS2X_DECOMP(0x13BC18, Finish_13BC18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    if (call(rdram, ctx, runtime, 0x280B80u, {o}) == 2)
    {
        call(rdram, ctx, runtime, 0x280DD8u, {o, 1});
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, 0x280E48u, {o});
        if (call(rdram, ctx, runtime, 0x280E98u, {o}) == 0)
        {
            const uint32_t first = g.ld32(o);
            const uint32_t name = first != 0 ? first + 0x10 : 0x68F3B8u;
            call(rdram, ctx, runtime, 0x2806F0u, {o, 0});
            call(rdram, ctx, runtime, 0x257DA8u, {o, 0});
            call(rdram, ctx, runtime, 0x107A18u, {0x68F3C0u, name});
        }
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013bc18

// ===== 0x13BCC0 NotifyField18ReturnFirst_13BCC0 (was 0013bcc0_NotifyField18ReturnFirst_13BCC0.cpp) =====
// 0x13BCC0 NotifyField18ReturnFirst_13BCC0(obj, value): func_256598 (0x256598)(obj->+0x18, 0x13BC18, value)
// when obj->+0x18 is set; returns obj
#include "ps2x_decomp.h"
namespace fn_0013bcc0 {
PS2X_DECOMP(0x13BCC0, NotifyField18ReturnFirst_13BCC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t target = g.ld32(static_cast<uint32_t>(obj) + 0x18);
    setReg(ctx, 4, target);
    setReg64(ctx, 6, reg64(ctx, 5));
    if (target != 0)
    {
        setReg(ctx, 5, 0x13BC18u);
        call(rdram, ctx, runtime, 0x256598u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013bcc0

// ===== 0x13BD00 CallOnFieldC4_13BD00 (was 0013bd00_CallOnFieldC4_13BD00.cpp) =====
// 0x13BD00 CallOnFieldC4_13BD00(obj): func_255168 (0x255168)(obj->+0xC4, 0x13BCC0, 0); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0013bd00 {
PS2X_DECOMP(0x13BD00, CallOnFieldC4_13BD00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(arg(ctx, 0) + 0xC4), 0x13BCC0u, 0});
    retVoid(ctx);
}
} // namespace fn_0013bd00

// ===== 0x13BD28 SetCurrent_13BD28 (was 0013bd28_SetCurrent_13BD28.cpp) =====
// 0x13BD28 SetCurrent_13BD28(obj, x): when x is not already obj->+0xC8: method 0x60 of obj's vtable at
// +0x34 with (the old one) when there is one, obj->+0xC8 = x, then method 0x58 with (x) when x is set
#include "ps2x_decomp.h"
namespace fn_0013bd28 {
PS2X_DECOMP(0x13BD28, SetCurrent_13BD28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t cur = g.ld32(obj + 0xC8);
    if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(cur))) == x)
    {
        retVoid(ctx);
        return;
    }
    if (cur != 0)
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
        const uint32_t method = g.ld32(vtable + 0x64);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, cur});
    }
    g.st32(obj + 0xC8, static_cast<uint32_t>(x));
    if (x != 0)
    {
        const uint32_t vtable2 = g.ld32(obj + 0x34);
        const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x58));
        const uint32_t method2 = g.ld32(vtable2 + 0x5C);
        setReg(ctx, 2, vtable2);
        setReg(ctx, 3, method2);
        call(rdram, ctx, runtime, method2, {obj + delta2, static_cast<uint32_t>(x)});
    }
    retVoid(ctx);
}
} // namespace fn_0013bd28

// ===== 0x13BDA0 CallGetPart40Ex_13BDA0 (was 0013bda0_CallGetPart40Ex_13BDA0.cpp) =====
// 0x13BDA0 CallGetPart40Ex_13BDA0(obj): res = GetPart40 (0x13C330)(a0 as it came), then obj->+0x88 (64-bit) = res->+0
// (8 bytes), then obj->+0x90 = res->+8, then obj->+0xBC (byte) = 1, then returns obj + 0x88
#include "ps2x_decomp.h"
namespace fn_0013bda0 {
PS2X_DECOMP(0x13BDA0, CallGetPart40Ex_13BDA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t res = call(rdram, ctx, runtime, 0x13C330u);
    const uint64_t t1 = g.ldu64(res);
    const uint32_t t2 = g.ld32(res + 8);
    g.stu64(obj + 0x88, t1);
    g.st32(obj + 0x90, t2);
    g.st8(obj + 0xBC, 1);
    ret(ctx, obj + 0x88);
}
} // namespace fn_0013bda0

// ===== 0x13BDE8 ResetBlock3C (was 0013bde8_ResetBlock3C.cpp) =====
// 0x13BDE8 ResetBlock3C(obj): clears the floats +0..+0x2C and +0x38 and the byte +0x34, sets +0x30 = 1; returns obj.
#include "ps2x_decomp.h"
namespace fn_0013bde8 {
PS2X_DECOMP(0x13BDE8, ResetBlock3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x30, 1);
    g.stf(obj + 0x38, 0.0f);
    g.stf(obj + 8, 0.0f);
    g.stf(obj + 4, 0.0f);
    g.stf(obj, 0.0f);
    g.stf(obj + 0x14, 0.0f);
    g.stf(obj + 0x10, 0.0f);
    g.stf(obj + 0xC, 0.0f);
    g.stf(obj + 0x20, 0.0f);
    g.stf(obj + 0x1C, 0.0f);
    g.stf(obj + 0x18, 0.0f);
    g.stf(obj + 0x2C, 0.0f);
    g.stf(obj + 0x28, 0.0f);
    g.stf(obj + 0x24, 0.0f);
    g.st8(obj + 0x34, 0);
    ctx->f[0] = 0.0f;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0013bde8

// ===== 0x13BE38 Destroy_13BE38 (was 0013be38_Destroy_13BE38.cpp) =====
// 0x13BE38 Destroy_13BE38(obj, flags): a deleting destructor: obj->+0x4 (its vtable) = 0x68F600, then
// func_2022E0 (0x2022E0)(obj, 1) (frees it) when bit 0 of flags is set; returns 0x68F600 when not
#include "ps2x_decomp.h"
namespace fn_0013be38 {
PS2X_DECOMP(0x13BE38, Destroy_13BE38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0x68F600u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1);
    g.st32(arg(ctx, 0) + 0x4, 0x68F600u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0013be38

// ===== 0x13BE68 DoNothing_13BE68 (was 0013be68_DoNothing_13BE68.cpp) =====
// 0x13BE68 DoNothing_13BE68(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013be68 {
PS2X_DECOMP(0x13BE68, DoNothing_13BE68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013be68

// ===== 0x13BE70 StaticConstructors_13BE70 (was 0013be70_StaticConstructors_13BE70.cpp) =====
// 0x13BE70 StaticConstructors_13BE70(): runs the static constructors of one source file: func_13B600 (0x13B600)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013be70 {
PS2X_DECOMP(0x13BE70, StaticConstructors_13BE70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13B600u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013be70

// ===== 0x13BE90 NameMatches_13BE90 (was 0013be90_NameMatches_13BE90.cpp) =====
// 0x13BE90 NameMatches_13BE90(name, x): with name set, func_1FC700 (0x1FC700)(&cursor, x, *0x6B47BC) finds
// x's records and the walk (the next record is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)) stops after the
// first of kind 0 or at a record with +0 = 0; returns 1 when such a record's text r + 8 passes the check through
// *0x7310BC and matches name through *0x7310B8, else 0
#include "ps2x_decomp.h"
namespace fn_0013be90 {
PS2X_DECOMP(0x13BE90, NameMatches_13BE90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0);
    if (name == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47BCu)});
    uint32_t text = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
                text = r + 8;
            g.st32(cursor, r + g.ld32(r));
            setReg(ctx, 3, g.ld32(r + 4));
            setReg(ctx, 6, g.ld32(r));
            setReg(ctx, 7, r + 8);
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (text == 0 && g.ld32(g.ld32(cursor)) != 0);
    }
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t check = call(rdram, ctx, runtime, g.ld32(0x7310BCu), {text});
    if (check == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t same = call(rdram, ctx, runtime, g.ld32(0x7310B8u), {name, text});
    ret(ctx, same != 0 ? 1u : 0u);
}
} // namespace fn_0013be90

// ===== 0x13BF68 ReadRecords_13BF68 (was 0013bf68_ReadRecords_13BF68.cpp) =====
// 0x13BF68 ReadRecords_13BF68(obj, x): the base record reader of many objects: each record of kind 1 that
// func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) finds is a 64-byte matrix copied to obj->+0x40 + 0x10, which
// func_24B528 (0x24B528)(it, 0) and func_2264B8 (0x2264B8)(obj->+0x40) then take; for the records of
// func_1FC700(&cursor, x, *0x6B47BC), kind 0 replaces the name +0x10 (the old one freed with func_2022E0 (0x2022E0),
// the
// new one from func_206D58 (0x206D58)(r + 8, 0))
#include "ps2x_decomp.h"
namespace fn_0013bf68 {
PS2X_DECOMP(0x13BF68, ReadRecords_13BF68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 1)
        {
            const uint32_t model = g.ld32(obj + 0x40);
            for (uint32_t i = 0; i < 0x40; i += 8)
                g.stu64(model + 0x10 + i, g.ldu64(r + 8 + i));
            for (int k = 0; k < 4; ++k) // a2, a3, t0, t1 still hold the last four words copied
                setReg64(ctx, 6 + k, g.ldu64(r + 0x28 + 8 * k));
            call(rdram, ctx, runtime, 0x24B528u, {model + 0x10, 0});
            call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
        }
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47BCu)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x10)});
                g.st32(obj + 0x10, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0013bf68

// ===== 0x13C118 FileStatics_13C118 (was 0013c118_FileStatics_13C118.cpp) =====
// 0x13C118 FileStatics_13C118(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6B47BC = func_1FC9A8 (0x1FC9A8)(0x68F798); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_0013c118 {
PS2X_DECOMP(0x13C118, FileStatics_13C118, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x68F798u});
        g.st32(0x6B47BCu, made);
    }
    retVoid(ctx);
}
} // namespace fn_0013c118

// ===== 0x13C168 Construct_13C168 (was 0013c168_Construct_13C168.cpp) =====
// 0x13C168 Construct_13C168(obj): the base constructor of the game objects: the list members at +4 and +0x14
// (+0x20 = vtable 0x68F7A8) and the words +4 .. +0x30 cleared, +0x40 = 0, vtables +0x34 = 0x68F730 and +0x3C =
// 0x68F778, +0x38 = 1, then +0x40 = func_226248 (0x226248)() and func_226810 (0x226810)(it); returns obj
#include "ps2x_decomp.h"
namespace fn_0013c168 {
PS2X_DECOMP(0x13C168, Construct_13C168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x6A32D0u);
    g.st32(o + 4, 0);
    g.st32(o + 0x10, 0);
    g.st32(o + 8, 0);
    g.st32(o + 0xC, 0);
    g.st32(o + 0x20, 0x68F7A8u);
    g.st32(o + 0x14, 0);
    g.st32(o + 0x1C, 0);
    g.st32(o + 0x18, 0);
    g.st32(o + 0x24, 0);
    g.st32(o + 0x30, 0);
    g.st32(o + 0x28, 0);
    g.st32(o + 0x2C, 0);
    g.st32(o + 0x40, 0);
    g.st32(o + 0x34, 0x68F730u);
    g.st32(o + 0x3C, 0x68F778u);
    g.st32(o + 0x38, 1);
    const uint32_t h = call(rdram, ctx, runtime, 0x226248u, {0x68F778u, arg(ctx, 1), o + 0x24});
    g.st32(o + 0x40, h);
    call(rdram, ctx, runtime, 0x226810u, {h});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013c168

// ===== 0x13C210 Destroy_13C210 (was 0013c210_Destroy_13C210.cpp) =====
// 0x13C210 Destroy_13C210(obj, flags): the base destructor of the game objects: vtables +0x3C = 0x68F778
// and +0x34 = 0x68F730, func_178D98 (0x178D98)(obj->+0xC, obj->+8) when +0xC is set, func_226348 (0x226348)(obj->
// +0x40) and +0x40 = 0 when that is set, func_1FF188 (0x1FF188)(obj + 0x38, 0), func_1FC470 (0x1FC470)(obj + 4, 0),
// and frees obj (func_2022E0 (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"
namespace fn_0013c210 {
PS2X_DECOMP(0x13C210, Destroy_13C210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t c = g.ld32(obj + 0xC);
    g.st32(obj + 0x3C, 0x68F778u);
    g.st32(obj + 0x34, 0x68F730u);
    if (c != 0)
        call(rdram, ctx, runtime, 0x178D98u, {c, g.ld32(obj + 8)});
    if (g.ld32(obj + 0x40) != 0)
    {
        call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x40)});
        g.st32(obj + 0x40, 0);
    }
    call(rdram, ctx, runtime, 0x1FF188u, {obj + 0x38, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    setReg(ctx, 2, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0013c210

// ===== 0x13C2A8 ReplaceField40_13C2A8 (was 0013c2a8_ReplaceField40_13C2A8.cpp) =====
// 0x13C2A8 ReplaceField40_13C2A8(obj, item): func_226348 (0x226348)(the old obj->+0x40) when there is one;
// then obj->+0x40 = item; returns what the call returned (v0 is left as it was when there was none)
#include "ps2x_decomp.h"
namespace fn_0013c2a8 {
PS2X_DECOMP(0x13C2A8, ReplaceField40_13C2A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t old = g.ld32(obj + 0x40);
    setReg(ctx, 4, old);
    if (old != 0)
    {
        call(rdram, ctx, runtime, 0x226348u);
        g.st32(obj + 0x40, 0);
    }
    g.st32(obj + 0x40, item);
    retVoid(ctx);
}
} // namespace fn_0013c2a8

// ===== 0x13C2F0 DoNothing_13C2F0 (was 0013c2f0_DoNothing_13C2F0.cpp) =====
// 0x13C2F0 DoNothing_13C2F0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0013c2f0 {
PS2X_DECOMP(0x13C2F0, DoNothing_13C2F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0013c2f0

// ===== 0x13C308 GetPart40Vec40 (was 0013c308_GetPart40Vec40.cpp) =====
// 0x13C308 GetPart40Vec40(obj, p): copies the 12 bytes at +0x40 of obj->+0x40 to p (any alignment); returns
// obj->+0x40.
#include "ps2x_decomp.h"
namespace fn_0013c308 {
PS2X_DECOMP(0x13C308, GetPart40Vec40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x40);
    const uint32_t t3 = g.ld32(t1 + 0x48);
    g.stu64(p, t2);
    g.st32(p + 8, t3);
    ret(ctx, t1);
}
} // namespace fn_0013c308

// ===== 0x13C330 GetPart40 (was 0013c330_GetPart40.cpp) =====
// 0x13C330 GetPart40(obj): the pointer at +0x40, plus 0x40 (a part inside what it points to). 222 call sites.
// (Name from what it does.)
#include "ps2x_decomp.h"
namespace fn_0013c330 {
PS2X_DECOMP(0x13C330, GetPart40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40) + 0x40);
}
} // namespace fn_0013c330

// ===== 0x13C340 GetPart40_13C340 (was 0013c340_GetPart40_13C340.cpp) =====
// 0x13C340 GetPart40_13C340(obj): the pointer at obj+0x40, plus 0x40 (like GetPart10 / GetPart20).
#include "ps2x_decomp.h"
namespace fn_0013c340 {
PS2X_DECOMP(0x13C340, GetPart40_13C340, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x40) + 0x40);
}
} // namespace fn_0013c340

// ===== 0x13C350 GetPart10 (was 0013c350_GetPart10.cpp) =====
// 0x13C350 GetPart10(obj): the pointer at +0x40, plus 0x10 (see GetPart40).
#include "ps2x_decomp.h"
namespace fn_0013c350 {
PS2X_DECOMP(0x13C350, GetPart10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40) + 0x10);
}
} // namespace fn_0013c350

// ===== 0x13C360 GetPart40Vec10 (was 0013c360_GetPart40Vec10.cpp) =====
// 0x13C360 GetPart40Vec10(obj, p): copies the 12 bytes at +0x10 of obj->+0x40 to p (any alignment); returns
// obj->+0x40.
#include "ps2x_decomp.h"
namespace fn_0013c360 {
PS2X_DECOMP(0x13C360, GetPart40Vec10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x10);
    const uint32_t t3 = g.ld32(t1 + 0x18);
    g.stu64(p, t2);
    g.st32(p + 8, t3);
    ret(ctx, t1);
}
} // namespace fn_0013c360

// ===== 0x13C388 GetPart20 (was 0013c388_GetPart20.cpp) =====
// 0x13C388 GetPart20(obj): the pointer at +0x40, plus 0x20 (see GetPart40).
#include "ps2x_decomp.h"
namespace fn_0013c388 {
PS2X_DECOMP(0x13C388, GetPart20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40) + 0x20);
}
} // namespace fn_0013c388
