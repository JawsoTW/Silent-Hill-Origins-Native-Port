// Hand-written game functions 0x123CD8 to 0x125EF0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x123CD8 ApplyMove_123CD8
//   0x123F00 OnHit_123F00
//   0x1242C0 Start_1242C0
//   0x124420 UpdateState_124420
//   0x124650 Release_124650
//   0x124738 Release_124738
//   0x124850 Release_124850
//   0x124920 OnScriptCommand_124920
//   0x124FF0 ToWorld_124FF0
//   0x1250F0 Sounds_1250F0
//   0x1252E8 CallGetPart40x3_1252E8
//   0x125360 CallCurEntry98Plus4_125360
//   0x125380 CallGetPart40Vec40Ex_125380
//   0x1253B8 ReturnFloat1_1253B8
//   0x1253C8 Return0_1253C8
//   0x1253D0 GetFieldC94_1253D0
//   0x1253D8 GetFieldBD4_1253D8
//   0x1253E0 Return0_1253E0
//   0x1253E8 BeenGrabbedName
//   0x1253F8 GetFieldCD8_1253F8
//   0x125400 Return0_125400
//   0x125408 GetFloatE24_125408
//   0x125410 SquareFloatE24
//   0x125420 ClearOut3
//   0x125430 GetRange1And1
//   0x125448 Return0_125448
//   0x125450 CallPartVirtual38_125450
//   0x125480 IsBDCPositiveAndF54Below3
//   0x1254A8 SetFlagF80
//   0x1254B8 ClearFieldF80_1254B8
//   0x1254C0 FlagB5CBit4
//   0x1254D0 FlagB5CBit5
//   0x1254E0 FlagB5CBit3
//   0x1254F0 FlagB5CBit8
//   0x125500 FlagB5CBit7
//   0x125510 FlagB5CBit11
//   0x125520 FlagB5CBit10
//   0x125530 FlagB5CBit6
//   0x125540 GetFieldC90_125540
//   0x125548 FlagB5CBit13
//   0x125558 FlagB5CBit14
//   0x125568 FlagB5CBit17
//   0x125578 FlagB5CBit20Clear
//   0x125590 Return1_125590
//   0x125598 GetCurrentEntry98Float2C
//   0x1255D0 GetOne_1255D0
//   0x1255E0 GetVecE40
//   0x125600 ReturnMinus1_125600
//   0x125608 GetFieldC70_125608
//   0x125610 ReturnFloat0_125610
//   0x125620 DoNothing_125620
//   0x125628 DoNothing_125628
//   0x125630 Return0_125630
//   0x125638 Return4_125638
//   0x125640 Return5_125640
//   0x125648 DoNothing_125648
//   0x125650 Return0_125650
//   0x125658 DoNothing_125658
//   0x125660 ReturnFloat1_125660
//   0x125670 GetRangeHalfAndTwo
//   0x125690 Reset_125690
//   0x125768 TryPartThenSelf_125768
//   0x1257B0 CopyFrom_1257B0
//   0x125870 Fill848From101BA0
//   0x125910 LoadParts_125910
//   0x1259D8 LoadParts_1259D8
//   0x125AD0 FindRecordByName
//   0x125BE0 SetHeld_125BE0
//   0x125C50 ParseCommand_125C50
//   0x125CE0 Release_125CE0
//   0x125D68 GetFloat4C
//   0x125D90 GetViewAxes
//   0x125E90 CallIfFieldC70_125E90
//   0x125EB8 CallIfReady_125EB8
//   0x125EF0 Call19FF28x2_125EF0

// ===== 0x123CD8 ApplyMove_123CD8 (was 00123cd8_ApplyMove_123CD8.cpp) =====
// 0x123CD8 ApplyMove_123CD8(obj, move): for a move with a speed (+0x24 at least 0.001), the flags word (0x10,
// plus 2, 1, 4, 8 and 0x40 from the move's +0x48 bits) gets 0x10 when the body (+0x44) is not in its method
// +0x48/+0x70
// state and, when +0x48/+0x68 says yes, the move has bit 1; then obj's method +0x34/+0xD0 (0, move, &flags, 0; f12 =
// speed) runs, and the body's method +0x48/+0x100 gets its position (+0x48/+0x20) and the offset from the move's
// target
// (+0..+8), with "not grounded" = the 0x10 test failed.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00123cd8 {
PS2X_DECOMP(0x123CD8, ApplyMove_123CD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), move = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t flags = frame.at(0), pos = frame.at(0x10), offset = frame.at(0x20);
    ctx->f[1] = asFloat(0x3A83126Fu); // 0.001
    ctx->f[0] = g.ldf(move + 0x24);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bits = g.ld32(move + 0x48);
    g.st32(flags + 0, 0);
    uint32_t word = (bits >> 1 & 1) != 0 ? 0x12u : 0x10u;
    word = (bits & 1) != 0 ? word | 1 : word & ~1u;
    word = (bits >> 2 & 1) != 0 ? word | 4 : word & ~4u;
    word = (bits >> 3 & 1) != 0 ? word | 8 : word & ~8u;
    word = (bits & 0x16) != 0 ? word | 0x40 : word & ~0x40u;
    const uint32_t body = obj + 0x44;
    uint32_t ground = 1;
    const uint32_t vtable = g.ld32(body + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
    const uint32_t method = g.ld32(vtable + 0x74);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {body + delta, body});
    if (reg(ctx, 2) != 0)
        ground = 0;
    else
    {
        const uint32_t vtable2 = g.ld32(body + 0x4);
        const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x68));
        const uint32_t method2 = g.ld32(vtable2 + 0x6C);
        setReg(ctx, 3, vtable2);
        setReg(ctx, 2, method2);
        call(rdram, ctx, runtime, method2, {body + delta2});
        if (reg(ctx, 2) != 0 && (g.ld32(move + 0x48) & 1) == 0)
            ground = 0;
    }
    word = ground != 0 ? word | 0x10 : word & ~0x10u;
    g.st32(flags + 4, word);
    ctx->f[12] = g.ldf(move + 0x24);
    const uint32_t vtable3 = g.ld32(obj + 0x34);
    const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0xD0));
    const uint32_t method3 = g.ld32(vtable3 + 0xD4);
    setReg(ctx, 3, vtable3);
    setReg(ctx, 2, method3);
    call(rdram, ctx, runtime, method3, {obj + delta3, 0, move, flags, 0});
    const uint32_t vtable4 = g.ld32(body + 0x4);
    const int32_t delta4 = static_cast<int16_t>(g.ld16(vtable4 + 0x20));
    const uint32_t method4 = g.ld32(vtable4 + 0x24);
    setReg(ctx, 3, vtable4);
    setReg(ctx, 2, method4);
    call(rdram, ctx, runtime, method4, {body + delta4, pos});
    ctx->f[2] = FPU_SUB_S(g.ldf(pos + 0), g.ldf(move + 0));
    ctx->f[5] = g.ldf(move + 8);
    ctx->f[3] = g.ldf(move + 0);
    ctx->f[4] = g.ldf(move + 4);
    ctx->f[1] = FPU_SUB_S(g.ldf(pos + 4), ctx->f[4]);
    ctx->f[0] = FPU_SUB_S(g.ldf(pos + 8), ctx->f[5]);
    g.stf(offset + 0, ctx->f[2]);
    g.stf(offset + 4, ctx->f[1]);
    g.stf(offset + 8, ctx->f[0]);
    // the game holds this method in t0 and its offset in v1
    const uint32_t vtable5 = g.ld32(obj + 0x48);
    const int32_t delta5 = static_cast<int16_t>(g.ld16(vtable5 + 0x100));
    const uint32_t method5 = g.ld32(vtable5 + 0x104);
    setReg(ctx, 2, vtable5);
    setReg(ctx, 3, static_cast<uint32_t>(delta5));
    setReg(ctx, 8, method5);
    call(rdram, ctx, runtime, method5, {body + delta5, pos, offset, ground ^ 1});
    retVoid(ctx);
}
} // namespace fn_00123cd8

// ===== 0x123F00 OnHit_123F00 (was 00123f00_OnHit_123F00.cpp) =====
// 0x123F00 OnHit_123F00(obj, motion, point, hit, noReact): the player is hit at point by hit (+0 the attacker
// words, +4 flags). Unless obj is busy (+0xF54 not 2, or +0xF68 set; that is returned), obj's method +0x2A0 runs, the
// point goes to +0xBE4 and hit's first 8 bytes to +0xF78. The side hit is from behind (the flat direction to the
// point
// against the facing under -0.7, GetPart30_13C3C0 (0x13C3C0)) or FacesDirection_126718 (0x126718) /
// SideOfAxes_126770 (0x126770) (flag 0x200) of +0xE00. Unless flag 0x20 the hit sounds +0xEB8 (and +0xEBC with flag
// 0x400) play at the point (CallOnMain3_10F1F0 (0x10F1F0) in +0x310). Whether obj reacts comes from its +0x44 methods
// +0x90 / +0x70 and its method +0x180 (with flag 0x400; flag 0x10 turns it round), always with noReact; a hit that
// only
// knocks calls Settle_1270E0 (0x1270E0). A reaction marks +0xDE8 / +0xDE4 (by +0xBB8) when +0xC94 is set, else obj's
// method +0x158 picks the reaction motion for {motion, hit's word 1} and the side, and method +0xB0 plays it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00123f00 {
PS2X_DECOMP(0x123F00, OnHit_123F00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), motion = arg(ctx, 1), point = arg(ctx, 2), hit = arg(ctx, 3);
    const uint32_t noReact = arg(ctx, 4); // t0
    const Frame frame(ctx, 0xA0);
    const uint32_t dir = frame.at(0), pick = frame.at(0x10);
    const uint32_t state = g.ld32(obj + 0xF54) ^ 2;
    if (state != 0)
    {
        ret(ctx, state);
        return;
    }
    if (g.ld32(obj + 0xF68) != 0)
    {
        ret(ctx, g.ld32(obj + 0xF68));
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2A0));
    const uint32_t method = g.ld32(vtable + 0x2A4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    g.stu64(obj + 0xBE4, g.ldu64(point));
    g.st32(obj + 0xBEC, g.ld32(point + 8));
    g.stu64(obj + 0xF78, g.ldu64(hit));
    g.stu64(dir, g.ldu64(point));
    g.st32(dir + 8, g.ld32(point + 8));
    setReg64(ctx, 5, g.ldu64(point));
    setReg(ctx, 6, g.ld32(point + 8));
    const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {obj});
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(dir + c, FPU_SUB_S(g.ldf(dir + c), g.ldf(at + c)));
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
    float k = ctx->f[1];
    if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
        k = FPU_DIV_S(1.0f, ctx->f[1]);
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
    const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
    const float xx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(facing + 0)), yy = FPU_MUL_S(g.ldf(dir + 4), g.ldf(facing + 4));
    ctx->f[0] = FPU_ADD_S(FPU_ADD_S(xx, yy), FPU_MUL_S(g.ldf(dir + 8), g.ldf(facing + 8)));
    uint32_t side = 1;
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], asFloat(0xBF333333u)))) // -0.7: from behind
    {
        side = call(rdram, ctx, runtime, 0x126718u, {obj, obj + 0xE00});
        if (g.ld32(hit + 4) & 0x200)
            side = call(rdram, ctx, runtime, 0x126770u, {obj, obj + 0xE00});
    }
    if ((g.ld32(hit + 4) & 0x20) == 0)
    {
        call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0xEB8), point});
        if (g.ld32(hit + 4) & 0x400)
            call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0xEBC), point});
    }
    bool react = false, knock = false;
    if (noReact != 0)
    {
        react = true;
    }
    else
    {
        const uint32_t parts = obj + 0x44;
        const uint32_t vtable2 = g.ld32(parts + 0x4);
        const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x90));
        const uint32_t method2 = g.ld32(vtable2 + 0x94);
        setReg(ctx, 3, vtable2);
        setReg(ctx, 2, method2);
        call(rdram, ctx, runtime, method2, {parts + delta2});
        const uint32_t answer2 = reg(ctx, 2);
        bool blocked = answer2 != 0;
        if (!blocked)
        {
            const uint32_t vtable3 = g.ld32(parts + 0x4);
            const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x70));
            const uint32_t method3 = g.ld32(vtable3 + 0x74);
            setReg(ctx, 3, vtable3);
            setReg(ctx, 2, method3);
            call(rdram, ctx, runtime, method3, {parts + delta3});
            const uint32_t answer3 = reg(ctx, 2);
            blocked = answer3 != 0;
        }
        if ((g.ld32(hit + 4) & 0x400) == 0)
        {
            if (blocked)
                knock = true;
            else
                react = true;
        }
        else
        {
            bool turn = false;
            if (!blocked)
            {
                const uint32_t vtable4 = g.ld32(obj + 0x34);
                const int32_t delta4 = static_cast<int16_t>(g.ld16(vtable4 + 0x180));
                const uint32_t method4 = g.ld32(vtable4 + 0x184);
                setReg(ctx, 3, vtable4);
                setReg(ctx, 2, method4);
                call(rdram, ctx, runtime, method4, {obj + delta4});
                const uint32_t answer4 = reg(ctx, 2);
                turn = answer4 != 0;
            }
            const bool round = (g.ld32(hit + 4) & 0x10) != 0;
            if (turn)
            {
                if (round)
                    react = true;
                else
                    knock = true;
            }
            else if (round)
            {
                knock = true;
            }
        }
    }
    if (knock)
    {
        call(rdram, ctx, runtime, 0x1270E0u, {obj});
        retVoid(ctx);
        return;
    }
    if (!react)
    {
        ret(ctx, 0);
        return;
    }
    g.stu64(pick, g.ldu64(hit));
    g.st32(pick, motion);
    if (g.ld32(obj + 0xC94) != 0)
    {
        g.st32(obj + (g.ld32(obj + 0xBB8) != 0 ? 0xDE4 : 0xDE8), 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t vtable5 = g.ld32(obj + 0x34);
    const int32_t delta5 = static_cast<int16_t>(g.ld16(vtable5 + 0x158));
    const uint32_t method5 = g.ld32(vtable5 + 0x15C);
    setReg(ctx, 3, vtable5);
    setReg(ctx, 2, method5);
    call(rdram, ctx, runtime, method5, {obj + delta5, pick, side});
    const uint32_t answer5 = reg(ctx, 2);
    if (answer5 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t vtable6 = g.ld32(obj + 0x34);
    const int32_t delta6 = static_cast<int16_t>(g.ld16(vtable6 + 0xB0));
    const uint32_t method6 = g.ld32(vtable6 + 0xB4);
    setReg(ctx, 3, vtable6);
    setReg(ctx, 2, method6);
    call(rdram, ctx, runtime, method6, {obj + delta6, answer5});
    retVoid(ctx);
}
} // namespace fn_00123f00

// ===== 0x1242C0 Start_1242C0 (was 001242c0_Start_1242C0.cpp) =====
// 0x1242C0 Start_1242C0(obj): the AI at obj + 0x320: when func_1A06E8 (0x1A06E8)(ai) gives a plan: func_123820
// (0x123820)(obj, the current goal, 0, 0, 0), the four func_19FF28 (0x19FF28)(ai, obj + 0xD2C/D34/D3C/D44, 0), the
// three
// func_1A00B8 (0x1A00B8)(ai, obj + 0xD4C/D54/D5C) with ai->+0x810, 0.0f, 0.0f, the three times moved along as in
// Think_123B78, and +0xC7C = (func_317358 (0x317358)(func_1A0860 (0x1A0860)(ai), 0x68BE58, 7) == 0); then a pending
// +0x1450 is handled with func_126EB8 (0x126EB8)(obj, +0x1454) and cleared; returns the plan
#include "ps2x_decomp.h"
namespace fn_001242c0 {
PS2X_DECOMP(0x1242C0, Start_1242C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t ai = obj + 0x320;
    const uint32_t plan = call(rdram, ctx, runtime, 0x1A06E8u, {ai});
    if (plan != 0)
    {
        call(rdram, ctx, runtime, 0x123820u, {obj, g.ld32(g.ld32(ai + 0x848) + g.ld32(ai + 0x80C) * 4), 0, 0, 0});
        const uint32_t slots[] = {0xD2Cu, 0xD34u, 0xD3Cu, 0xD44u};
        for (const uint32_t off : slots)
            call(rdram, ctx, runtime, 0x19FF28u, {ai, obj + off, 0});
        ctx->f[12] = g.ldf(ai + 0x810);
        call(rdram, ctx, runtime, 0x1A00B8u, {ai, obj + 0xD4C});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x1A00B8u, {ai, obj + 0xD54});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x1A00B8u, {ai, obj + 0xD5C});
        call(rdram, ctx, runtime, 0x102530u, {obj});
        ctx->f[1] = g.ldf(ai + 0x81C);
        g.stf(ai + 0x81C, ctx->f[0]);
        g.stf(ai + 0x820, ctx->f[1]);
        call(rdram, ctx, runtime, 0x102540u, {obj});
        ctx->f[1] = g.ldf(ai + 0x828);
        g.stf(ai + 0x828, ctx->f[0]);
        g.stf(ai + 0x82C, ctx->f[1]);
        call(rdram, ctx, runtime, 0x102578u, {obj});
        g.stf(ai + 0x824, ctx->f[0]);
        const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {ai});
        g.st32(obj + 0xC7C, call(rdram, ctx, runtime, 0x317358u, {name, 0x68BE58u, 7}) == 0 ? 1u : 0u);
    }
    if (g.ld32(obj + 0x1450) != 0)
    {
        call(rdram, ctx, runtime, 0x126EB8u, {obj, g.ld32(obj + 0x1454)});
        g.st32(obj + 0x1450, 0);
    }
    ret(ctx, plan);
}
} // namespace fn_001242c0

// ===== 0x124420 UpdateState_124420 (was 00124420_UpdateState_124420.cpp) =====
// 0x124420 UpdateState_124420(obj, dt): runs the state machine +0xF54 (func_1269C0 (0x1269C0) picks a first state
// when it is 0). When the next state +0xF58 differs, the old one's exit method (vtable +0x34, slots 0x240 / 0x258 /
// 0x270
// for states 1 / 2 / 3) runs, +0xF54 = +0xF58 and the new one's enter method (0x230 with 1, 0x248, 0x260) runs. Then
// the
// state's update (a switch through the jump table at 0x68BEC0: 0x238, 0x250, 0x268 with dt, 0x278 for state 4).
// func_140A28 (0x140A28)(+0xF6C, (+0x40) + 0x40, dt) when +0xF6C is set. A pending ground fix (+0xEB0 clear, +0xEAC
// set)
// places +0xEAC on the ground at the key +0x210's point (func_101A60 (0x101A60), func_24B670 (0x24B670) with (+0x40)
// +
// 0x10, func_166828 (0x166828) with dt); +0xEB0 ends 0 either way.
#include "ps2x_decomp.h"
namespace fn_00124420 {
PS2X_DECOMP(0x124420, UpdateState_124420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    if (g.ld32(obj + 0xF54) == 0)
        call(rdram, ctx, runtime, 0x1269C0u, {obj});
    const uint32_t old = g.ld32(obj + 0xF54);
    if (g.ld32(obj + 0xF58) != old)
    {
        if (old == 1)
        {
            const uint32_t vtableExit1 = g.ld32(obj + 0x34);
            const int32_t deltaExit1 = static_cast<int16_t>(g.ld16(vtableExit1 + 0x240));
            const uint32_t methodExit1 = g.ld32(vtableExit1 + 0x244);
            setReg(ctx, 2, vtableExit1);
            setReg(ctx, 3, methodExit1);
            call(rdram, ctx, runtime, methodExit1, {obj + deltaExit1});
        }
        else if (old == 2)
        {
            const uint32_t vtableExit2 = g.ld32(obj + 0x34);
            const int32_t deltaExit2 = static_cast<int16_t>(g.ld16(vtableExit2 + 0x258));
            const uint32_t methodExit2 = g.ld32(vtableExit2 + 0x25C);
            setReg(ctx, 2, vtableExit2);
            setReg(ctx, 3, methodExit2);
            call(rdram, ctx, runtime, methodExit2, {obj + deltaExit2});
        }
        else if (old == 3)
        {
            const uint32_t vtableExit3 = g.ld32(obj + 0x34);
            const int32_t deltaExit3 = static_cast<int16_t>(g.ld16(vtableExit3 + 0x270));
            const uint32_t methodExit3 = g.ld32(vtableExit3 + 0x274);
            setReg(ctx, 2, vtableExit3);
            setReg(ctx, 3, methodExit3);
            call(rdram, ctx, runtime, methodExit3, {obj + deltaExit3});
        }
        const uint32_t next = g.ld32(obj + 0xF58);
        g.st32(obj + 0xF54, next);
        if (next == 1)
        {
            setReg(ctx, 5, 1);
            const uint32_t vtableEnter1 = g.ld32(obj + 0x34);
            const int32_t deltaEnter1 = static_cast<int16_t>(g.ld16(vtableEnter1 + 0x230));
            const uint32_t methodEnter1 = g.ld32(vtableEnter1 + 0x234);
            setReg(ctx, 2, vtableEnter1);
            setReg(ctx, 3, methodEnter1);
            call(rdram, ctx, runtime, methodEnter1, {obj + deltaEnter1, 1});
        }
        else if (next == 2)
        {
            const uint32_t vtableEnter2 = g.ld32(obj + 0x34);
            const int32_t deltaEnter2 = static_cast<int16_t>(g.ld16(vtableEnter2 + 0x248));
            const uint32_t methodEnter2 = g.ld32(vtableEnter2 + 0x24C);
            setReg(ctx, 2, vtableEnter2);
            setReg(ctx, 3, methodEnter2);
            call(rdram, ctx, runtime, methodEnter2, {obj + deltaEnter2});
        }
        else if (next == 3)
        {
            const uint32_t vtableEnter3 = g.ld32(obj + 0x34);
            const int32_t deltaEnter3 = static_cast<int16_t>(g.ld16(vtableEnter3 + 0x260));
            const uint32_t methodEnter3 = g.ld32(vtableEnter3 + 0x264);
            setReg(ctx, 2, vtableEnter3);
            setReg(ctx, 3, methodEnter3);
            call(rdram, ctx, runtime, methodEnter3, {obj + deltaEnter3});
        }
    }
    switch (g.ld32(obj + 0xF54)) // the jump table at 0x68BEC0
    {
    case 1:
    {
        ctx->f[12] = dt;
        const uint32_t vtableUpdate1 = g.ld32(obj + 0x34);
        const int32_t deltaUpdate1 = static_cast<int16_t>(g.ld16(vtableUpdate1 + 0x238));
        const uint32_t methodUpdate1 = g.ld32(vtableUpdate1 + 0x23C);
        setReg(ctx, 2, vtableUpdate1);
        setReg(ctx, 3, methodUpdate1);
        call(rdram, ctx, runtime, methodUpdate1, {obj + deltaUpdate1});
        break;
    }
    case 2:
    {
        ctx->f[12] = dt;
        const uint32_t vtableUpdate2 = g.ld32(obj + 0x34);
        const int32_t deltaUpdate2 = static_cast<int16_t>(g.ld16(vtableUpdate2 + 0x250));
        const uint32_t methodUpdate2 = g.ld32(vtableUpdate2 + 0x254);
        setReg(ctx, 2, vtableUpdate2);
        setReg(ctx, 3, methodUpdate2);
        call(rdram, ctx, runtime, methodUpdate2, {obj + deltaUpdate2});
        break;
    }
    case 3:
    {
        ctx->f[12] = dt;
        const uint32_t vtableUpdate3 = g.ld32(obj + 0x34);
        const int32_t deltaUpdate3 = static_cast<int16_t>(g.ld16(vtableUpdate3 + 0x268));
        const uint32_t methodUpdate3 = g.ld32(vtableUpdate3 + 0x26C);
        setReg(ctx, 2, vtableUpdate3);
        setReg(ctx, 3, methodUpdate3);
        call(rdram, ctx, runtime, methodUpdate3, {obj + deltaUpdate3});
        break;
    }
    case 4:
    {
        // f12 is not set again here: the method gets what the calls before left
        const uint32_t vtableUpdate4 = g.ld32(obj + 0x34);
        const int32_t deltaUpdate4 = static_cast<int16_t>(g.ld16(vtableUpdate4 + 0x278));
        const uint32_t methodUpdate4 = g.ld32(vtableUpdate4 + 0x27C);
        setReg(ctx, 2, vtableUpdate4);
        setReg(ctx, 3, methodUpdate4);
        call(rdram, ctx, runtime, methodUpdate4, {obj + deltaUpdate4});
        break;
    }
    default:
        break;
    }
    const uint32_t glow = g.ld32(obj + 0xF6C);
    setReg(ctx, 4, glow);
    ctx->f[12] = dt;
    if (glow != 0)
        call(rdram, ctx, runtime, 0x140A28u, {glow, g.ld32(obj + 0x40) + 0x40});
    uint32_t v0 = g.ld32(obj + 0xEB0);
    if (v0 == 0)
    {
        v0 = g.ld32(obj + 0xEAC);
        if (v0 != 0)
        {
            const uint32_t point = frame.at(0);
            const uint32_t key = call(rdram, ctx, runtime, 0x101A60u, {obj, g.ld32(obj + 0x210)});
            call(rdram, ctx, runtime, 0x24B670u, {point, key, g.ld32(obj + 0x40) + 0x10});
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x166828u, {g.ld32(obj + 0xEAC), point});
            g.st32(obj + 0xEB0, 1);
            v0 = 1;
        }
    }
    g.st32(obj + 0xEB0, 0);
    ret(ctx, v0);
}
} // namespace fn_00124420

// ===== 0x124650 Release_124650 (was 00124650_Release_124650.cpp) =====
// 0x124650 Release_124650(obj): unless the state +0xF58 is 2: when the item +0xC00 is set, method 0x40 of
// the item's vtable at +0x34 with (obj->+0xC->+0x7C->+0 or 0), then method 0x08 of the same table on the item's part
// at +4 with 3, and +0xC00 = 0; when +0xC70 is set: func_1058A0 (0x1058A0)(it, 0), the message 0x6F8888
// unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)), func_105848 (0x105848)(it, 0), func_104320 (0x104320)(it, 3)
// and +0xC70 = 0; then func_1029C8 (0x1029C8)(obj)
#include "ps2x_decomp.h"
namespace fn_00124650 {
PS2X_DECOMP(0x124650, Release_124650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0xF58) ^ 2);
    if (g.ld32(obj + 0xF58) == 2)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t item = g.ld32(obj + 0xC00);
    setReg(ctx, 6, item);
    if (item != 0)
    {
        const uint32_t vtable = g.ld32(item + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t list = g.ld32(g.ld32(obj + 0xC) + 0x7C);
        const uint32_t first = list != 0 ? g.ld32(list) : 0u;
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 2, method);
        setReg(ctx, 3, delta);
        call(rdram, ctx, runtime, method, {item + delta, first, item, vtable + 0x40});
        const uint32_t item2 = g.ld32(obj + 0xC00);
        setReg(ctx, 6, item2);
        if (item2 != 0)
        {
            const uint32_t vtable2 = g.ld32(item2 + 0x34);
            const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 8));
            const uint32_t method2 = g.ld32(vtable2 + 0xC);
            setReg(ctx, 2, method2);
            setReg(ctx, 3, vtable2);
            call(rdram, ctx, runtime, method2, {item2 + 4 + delta2, 3, item2 + 4});
        }
        g.st32(obj + 0xC00, 0);
    }
    if (g.ld32(obj + 0xC70) != 0)
    {
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(obj + 0xC70), 0});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
        call(rdram, ctx, runtime, 0x105848u, {g.ld32(obj + 0xC70), 0});
        if (g.ld32(obj + 0xC70) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(obj + 0xC70), 3});
        g.st32(obj + 0xC70, 0);
    }
    call(rdram, ctx, runtime, 0x1029C8u, {obj});
    retVoid(ctx);
}
} // namespace fn_00124650

// ===== 0x124738 Release_124738 (was 00124738_Release_124738.cpp) =====
// 0x124738 Release_124738(obj): when +0xC70 is set, func_1058A0 (0x1058A0)(it, 0) and the message 0x6F8888
// unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)); func_1019F0 (0x1019F0)(obj); unless +0x44 is 1 the item
// +0xC00 released as in Release_124650 (methods 0x40 and 0x08 of its vtable, +0xC00 = 0); then the +0xC70 tear-down
// of Release_124650 (func_1058A0, func_1FEC30, func_105848 (0x105848), func_104320 (0x104320)(it, 3), +0xC70 = 0)
// and func_1029C8 (0x1029C8)(obj)
#include "ps2x_decomp.h"
namespace fn_00124738 {
PS2X_DECOMP(0x124738, Release_124738, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0xC70) != 0)
    {
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(obj + 0xC70), 0});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
    }
    call(rdram, ctx, runtime, 0x1019F0u, {obj});
    if ((g.ld32(obj + 0x44) ^ 1) != 0)
    {
        const uint32_t item = g.ld32(obj + 0xC00);
        setReg(ctx, 6, item);
        if (item != 0)
        {
            const uint32_t vtable = g.ld32(item + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
            const uint32_t list = g.ld32(g.ld32(obj + 0xC) + 0x7C);
            const uint32_t first = list != 0 ? g.ld32(list) : 0u;
            const uint32_t method = g.ld32(vtable + 0x44);
            setReg(ctx, 2, method);
            setReg(ctx, 3, delta);
            call(rdram, ctx, runtime, method, {item + delta, first, item, vtable + 0x40});
            const uint32_t item2 = g.ld32(obj + 0xC00);
            setReg(ctx, 6, item2);
            if (item2 != 0)
            {
                const uint32_t vtable2 = g.ld32(item2 + 0x34);
                const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 8));
                const uint32_t method2 = g.ld32(vtable2 + 0xC);
                setReg(ctx, 2, method2);
                setReg(ctx, 3, vtable2);
                call(rdram, ctx, runtime, method2, {item2 + 4 + delta2, 3, item2 + 4});
            }
            g.st32(obj + 0xC00, 0);
        }
    }
    if (g.ld32(obj + 0xC70) != 0)
    {
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(obj + 0xC70), 0});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
        call(rdram, ctx, runtime, 0x105848u, {g.ld32(obj + 0xC70), 0});
        if (g.ld32(obj + 0xC70) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(obj + 0xC70), 3});
        g.st32(obj + 0xC70, 0);
    }
    call(rdram, ctx, runtime, 0x1029C8u, {obj});
    retVoid(ctx);
}
} // namespace fn_00124738

// ===== 0x124850 Release_124850 (was 00124850_Release_124850.cpp) =====
// 0x124850 Release_124850(obj): when +0x44 is 1 and the item +0xC00 is set: method 0x40 of the item's
// vtable at +0x34 with (obj->+0xC->+0x7C->+0 or 0), then method 0x08 of the same table on the item's part at +4 with
// 3, and +0xC00 = 0; then when the short +0xBFE is above 0 the sound {obj->+0xBF8, obj} on the stack is stopped
// (func_1FF460 (0x1FF460)) unless the handle is the "none" handle *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"
namespace fn_00124850 {
PS2X_DECOMP(0x124850, Release_124850, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t item = g.ld32(obj + 0xC00);
    setReg(ctx, 2, g.ld32(obj + 0x44));
    if (g.ld32(obj + 0x44) == 1 && item != 0)
    {
        const uint32_t vtable = g.ld32(item + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t list = g.ld32(g.ld32(obj + 0xC) + 0x7C);
        const uint32_t first = list != 0 ? g.ld32(list) : 0u;
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 2, method);
        setReg(ctx, 3, delta);
        call(rdram, ctx, runtime, method, {item + delta, first, item, vtable + 0x40});
        const uint32_t item2 = g.ld32(obj + 0xC00);
        if (item2 != 0)
        {
            const uint32_t vtable2 = g.ld32(item2 + 0x34);
            const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 8));
            const uint32_t method2 = g.ld32(vtable2 + 0xC);
            setReg(ctx, 2, method2);
            setReg(ctx, 3, vtable2);
            call(rdram, ctx, runtime, method2, {item2 + 4 + delta2, 3, item2 + 4});
        }
        g.st32(obj + 0xC00, 0);
    }
    setReg(ctx, 2, 0x700000u);
    if (static_cast<int16_t>(g.ld16(obj + 0xBFE)) <= 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(obj + 0xBF8);
    g.st32(frame.at(4), obj);
    g.st32(frame.at(0), handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    retVoid(ctx);
}
} // namespace fn_00124850

// ===== 0x124920 OnScriptCommand_124920 (was 00124920_OnScriptCommand_124920.cpp) =====
// 0x124920 OnScriptCommand_124920(obj, name, f12 = x, f13 = y, f14 = z): runs a script command by name
// (StrEqual_197160). SetSlowMo: SetScale339CCC_1D7588 (y, x). SetZoom, SetTnfAngle, SetTnfBias, SetTnfZoom,
// CameraShake,
// CancelGrab, SetGrabSyncStage, GrabCameraStart, GrabCameraEnd and GrabEnd send a message to a sound/camera handle
// (*0x6B44D8 or *0x6B44E0 by y > 0, *0x6B44F0, *0x6B44F8, *0x6B44E8, *0x6B4510, *0x6B4610, *0x6B4618, *0x6B4500,
// *0x6B4508, *0x6B4608; NotifyAndRelease_1FF460 with {handle, ...}, unless it is *0x701A70 or empty): the values or a
// pointer to them, obj, y as a whole number, method 0x1E0's answer, or 0. CameraShake's values are {y * method 0x298
// of Addr6F8948_1D8030's +0x14, x (a year when x < 0, then off), z (0.075 when 0), on}. IncrementAnger / ResetAnger:
// +0xDDC + 1 / 0. SyncGrabPositions: AimAtPart_1272E0 and +0x14B4 = 1. EnableEntCollision: +0xCD8 = 0.
// SyncVEToEntity:
// +0x29C = 1. DisconnectSFX / KillSfx: AddAll_1036D8 / _103750. teleportOUT / teleportIN: +0xF68 = 1 / 0 around
// ForEachChild_13BBC0 (+0xC4, 0 / 1). SetStateMode: +0xD14 = y. "AtomicOn." / "AtomicOff." + a keyword
// (StrEqualNoCaseN_1971F0, MatchKeyword4_195310): the atomics QueryWithCallback_1952D0 finds in +0xC4 (and in
// +0xEAC's
// +0x24 when that is another one) get flag 4 set / cleared in their +2 byte, the found list freed
// (OperatorDelete_2022E0)
// as it goes. Gives back what the code leaves in v0.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00124920 {
PS2X_DECOMP(0x124920, OnScriptCommand_124920, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const float x = ctx->f[12], y = ctx->f[13], z = ctx->f[14];
    const Frame frame(ctx, 0xA0);
    const uint32_t values = frame.at(0), msgAt10 = frame.at(0x10), msgAt20 = frame.at(0x20);
    auto is = [&](uint32_t text) { return call(rdram, ctx, runtime, 0x197160u, {name, text}) != 0; };
    // a message {handle, second} at msg to the handle, unless it is *0x701A70 (v0 = ifSame) or empty (v0 = ifEmpty)
    auto send = [&](uint32_t handle, uint32_t msg, uint32_t second, uint32_t ifSame, uint32_t ifEmpty) {
        if (handle == g.ld32(0x701A70u))
        {
            setReg(ctx, 2, ifSame);
            return;
        }
        if (g.ld32(handle) == 0)
        {
            setReg(ctx, 2, ifEmpty);
            return;
        }
        g.st32(msg + 0, handle);
        g.st32(msg + 4, second);
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    };
    // the same, its words stored first
    auto sendStored = [&](uint32_t handle, uint32_t msg) {
        g.st32(msg + 0, handle);
        g.st32(msg + 4, values);
        send(handle, msg, values, handle, 0);
    };
    // obj's method at slot (vtable at +0x34)
    auto method = [&](uint32_t self, uint32_t slot) {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {self + delta});
    };
    // sets or clears flag 4 of the atomics found in root, freeing the list as it goes
    auto mark = [&](uint32_t root, uint32_t key, bool on) {
        uint32_t node = call(rdram, ctx, runtime, 0x1952D0u, {root, key});
        while (node != 0)
        {
            const uint32_t atomic = g.ld32(node);
            if (atomic != 0)
                g.st8(atomic + 2, on ? (g.ld8(atomic + 2) | 4) : (g.ld8(atomic + 2) & 0xFB));
            const uint32_t next = g.ld32(node + 4);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            node = next;
        }
    };
    auto atomics = [&](uint32_t length, bool on) {
        const uint32_t key = call(rdram, ctx, runtime, 0x195310u, {name + length, 0xFFFFFFFFu});
        mark(g.ld32(obj + 0xC4), key, on);
        const uint32_t other = g.ld32(obj + 0xEAC);
        if (other == 0 || g.ld32(other + 0x24) == 0)
            return;
        if (g.ld32(other + 0x24) == g.ld32(obj + 0xC4))
        {
            setReg(ctx, 2, g.ld32(obj + 0xC4));
            return;
        }
        mark(g.ld32(other + 0x24), key, on);
    };

    const bool slowMo = is(0x68BED8u); // "SetSlowMo"
    ctx->f[12] = y;
    if (slowMo)
    {
        ctx->f[13] = x;
        call(rdram, ctx, runtime, 0x1D7588u);
    }
    else if (is(0x68BEE8u)) // "SetZoom"
    {
        g.stf(values + 4, x);
        g.stf(values + 8, z);
        g.stf(values + 0, y);
        ctx->f[0] = 0.0f;
        const uint32_t handle = g.ld32(setCC(ctx, FPU_C_LT_S(0.0f, y)) ? 0x6B44D8u : 0x6B44E0u);
        send(handle, msgAt10, values, 0x6B0000u, msgAt10);
    }
    else if (is(0x68BEF0u)) // "SetTnfAngle"
    {
        g.stf(values + 4, x);
        g.stf(values + 0, y);
        sendStored(g.ld32(0x6B44F0u), msgAt20);
    }
    else if (is(0x68BF00u)) // "SetTnfBias"
    {
        g.stf(values + 4, x);
        g.stf(values + 0, y);
        sendStored(g.ld32(0x6B44F8u), msgAt10);
    }
    else if (is(0x68BF10u)) // "SetTnfZoom"
    {
        g.stf(values + 4, x);
        g.stf(values + 0, y);
        sendStored(g.ld32(0x6B44E8u), msgAt10);
    }
    else if (is(0x68BF20u)) // "CameraShake"
    {
        const uint32_t camera = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        setReg(ctx, 5, camera); // a1
        method(camera, 0x298);
        g.stf(values + 8, z);
        g.st32(values + 0xC, 1);
        g.stf(values + 4, x);
        g.stf(values + 0, FPU_MUL_S(y, ctx->f[0]));
        if (setCC(ctx, FPU_C_LT_S(x, 0.0f)))
        {
            g.st32(values + 0xC, 0);
            g.st32(values + 4, 0x4BF099C0u); // 31536000: a year in seconds
        }
        ctx->f[0] = g.ldf(values + 8);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], 0.0f)))
        {
            ctx->f[0] = asFloat(0x3D99999Au); // 0.075
            g.stf(values + 8, ctx->f[0]);
        }
        send(g.ld32(0x6B4510u), msgAt10, values, 0x6B0000u, msgAt10);
    }
    else if (is(0x68BF30u)) // "IncrementAnger"
    {
        const uint32_t anger = g.ld32(obj + 0xDDC) + 1;
        g.st32(obj + 0xDDC, anger);
        setReg(ctx, 2, anger);
    }
    else if (is(0x68BF40u)) // "ResetAnger"
        g.st32(obj + 0xDDC, 0);
    else if (is(0x68BF50u)) // "SyncGrabPositions"
    {
        call(rdram, ctx, runtime, 0x1272E0u, {obj});
        g.st32(obj + 0x14B4, 1);
        setReg(ctx, 2, 1);
    }
    else if (is(0x68BF68u)) // "EnableEntCollision"
        g.st32(obj + 0xCD8, 0);
    else if (is(0x68BF80u)) // "CancelGrab"
        send(g.ld32(0x6B4610u), values, obj, 0x6B0000u, 0);
    else if (is(0x68BF90u)) // "SetGrabSyncStage"
    {
        const int32_t stage = cvtWS(y);
        ctx->f[0] = asFloat(static_cast<uint32_t>(stage));
        const uint32_t handle = g.ld32(0x6B4618u);
        send(handle, values, static_cast<uint32_t>(stage), handle, 0);
    }
    else if (is(0x68BFA8u)) // "GrabCameraStart"
    {
        setReg(ctx, 5, 0x690000u); // a1: the upper half of the next name, loaded either way
        const uint32_t answer = method(obj, 0x1E0);
        const uint32_t handle = g.ld32(0x6B4500u);
        send(handle, values, answer, handle, 0);
    }
    else if (is(0x68BFB8u)) // "GrabCameraEnd"
        send(g.ld32(0x6B4508u), values, 0, 0x6B0000u, 0);
    else if (is(0x68BFC8u)) // "GrabEnd"
        send(g.ld32(0x6B4608u), values, 0, 0x6B0000u, 0);
    else if (is(0x68BFD0u)) // "SyncVEToEntity"
    {
        g.st32(obj + 0x29C, 1);
        setReg(ctx, 2, 1);
    }
    else if (is(0x68BFE0u)) // "DisconnectSFX"
        call(rdram, ctx, runtime, 0x1036D8u, {obj});
    else if (is(0x68BFF0u)) // "KillSfx"
        call(rdram, ctx, runtime, 0x103750u, {obj});
    else if (is(0x68BFF8u)) // "teleportOUT"
    {
        g.st32(obj + 0xF68, 1);
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 0u});
    }
    else if (is(0x68C008u)) // "teleportIN"
    {
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 1u});
        g.st32(obj + 0xF68, 0);
    }
    else if (is(0x68C018u)) // "SetStateMode"
        g.stf(obj + 0xD14, y);
    else if (call(rdram, ctx, runtime, 0x1971F0u, {name, 0x68C028u, 9u}) != 0) // "AtomicOn." + a keyword
        atomics(9, true);
    else if (call(rdram, ctx, runtime, 0x1971F0u, {name, 0x68C038u, 10u}) != 0) // "AtomicOff." + a keyword
        atomics(10, false);
    retVoid(ctx);
}
} // namespace fn_00124920

// ===== 0x124FF0 ToWorld_124FF0 (was 00124ff0_ToWorld_124FF0.cpp) =====
// 0x124FF0 ToWorld_124FF0(obj, vec): vec is turned by the 3x3 part of the matrix (+0x40)->+0x10 (rows 0x10 bytes
// apart) and moved by the position func_13C330 (0x13C330)(obj) (read again for each axis), then func_150D68
// (0x150D68)(*0x3384FC, vec), whose result it returns.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00124ff0 {
PS2X_DECOMP(0x124FF0, ToWorld_124FF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), vec = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t out = frame.at(0);
    const uint32_t m = g.ld32(obj + 0x40) + 0x10;
    const float x = g.ldf(vec), y = g.ldf(vec + 4), z = g.ldf(vec + 8);
    for (uint32_t i = 0; i < 3; ++i)
    {
        const float a = FPU_MUL_S(x, g.ldf(m + 4 * i));
        const float b = FPU_MUL_S(y, g.ldf(m + 0x10 + 4 * i));
        const float c = FPU_MUL_S(z, g.ldf(m + 0x20 + 4 * i));
        g.stf(out + 4 * i, FPU_ADD_S(FPU_ADD_S(a, b), c));
    }
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        ctx->f[1] = g.ldf(pos + 4 * i);
        ctx->f[0] = FPU_ADD_S(g.ldf(out + 4 * i), ctx->f[1]);
        g.stf(vec + 4 * i, ctx->f[0]);
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x150D68u, {g.ld32(0x3384FCu), vec})), retVoid(ctx));
}
} // namespace fn_00124ff0

// ===== 0x1250F0 Sounds_1250F0 (was 001250f0_Sounds_1250F0.cpp) =====
// 0x1250F0 Sounds_1250F0(on, code): only for code 0xFFFF: with on set, the 16 sounds 0x6B45E0..0x6B4658 are
// loaded (func_1FEF98 (0x1FEF98)) and *0x6B4660 = func_1FC9A8 (0x1FC9A8)(0x68C4A0); with on 0 they are released last
// to first (func_1FEFB0 (0x1FEFB0)(sound, 2))
#include "ps2x_decomp.h"
namespace fn_001250f0 {
PS2X_DECOMP(0x1250F0, Sounds_1250F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t on = arg(ctx, 0), code = arg(ctx, 1);
    if (code != 0xFFFF)
    {
        ret(ctx, 0xFFFF);
        return;
    }
    if (on != 0)
    {
        for (uint32_t h = 0x6B45E0u; h <= 0x6B4658u; h += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {h});
        const uint32_t v = call(rdram, ctx, runtime, 0x1FC9A8u, {0x68C4A0u});
        g.st32(0x6B4660u, v);
        ret(ctx, v);
        return;
    }
    uint32_t v0 = 0;
    for (uint32_t h = 0x6B4658u; h >= 0x6B45E0u; h -= 8)
        v0 = call(rdram, ctx, runtime, 0x1FEFB0u, {h, 2});
    ret(ctx, v0);
}
} // namespace fn_001250f0

// ===== 0x1252E8 CallGetPart40x3_1252E8 (was 001252e8_CallGetPart40x3_1252E8.cpp) =====
// 0x1252E8 CallGetPart40x3_1252E8(obj, p): res1 = GetPart40_13C340 (0x13C340)(a0 as it came), then *p (float) =
// (*res1 (float) + obj->+0xEF0 (float)), then res2 = GetPart40_13C340 (0x13C340)(obj), then p->+4 (float) = (res2->+4
// (float) + obj->+0xEF4 (float)), then res3 = GetPart40_13C340 (0x13C340)(obj), then p->+8 (float) = (res3->+8
// (float) + obj->+0xEF8 (float)), then p->+0xC (float) = obj->+0xEFC (float), then f0 (returned) = (res3->+8 (float)
// + obj->+0xEF8 (float)); v0 stays what the last call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001252e8 {
PS2X_DECOMP(0x1252E8, CallGetPart40x3_1252E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const uint32_t res1 = call(rdram, ctx, runtime, 0x13C340u);
    const float t1 = g.ldf(obj + 0xEF0);
    const float t2 = g.ldf(res1);
    const float t3 = FPU_ADD_S(t2, t1);
    g.stf(p, t3);
    setReg64(ctx, 4, objWhole);
    const uint32_t res2 = call(rdram, ctx, runtime, 0x13C340u);
    const float t4 = g.ldf(obj + 0xEF4);
    const float t5 = g.ldf(res2 + 4);
    const float t6 = FPU_ADD_S(t5, t4);
    g.stf(p + 4, t6);
    setReg64(ctx, 4, objWhole);
    const uint32_t res3 = call(rdram, ctx, runtime, 0x13C340u);
    const float t7 = g.ldf(res3 + 8);
    const float t8 = g.ldf(obj + 0xEF8);
    const float t9 = FPU_ADD_S(t7, t8);
    g.stf(p + 8, t9);
    const float t10 = g.ldf(obj + 0xEFC);
    g.stf(p + 0xC, t10);
    ctx->f[0] = t9;
    retVoid(ctx);
}
} // namespace fn_001252e8

// ===== 0x125360 CallCurEntry98Plus4_125360 (was 00125360_CallCurEntry98Plus4_125360.cpp) =====
// 0x125360 CallCurEntry98Plus4_125360(value): CurEntry98Plus4 (0x1A0860)(value + 0x320); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00125360 {
PS2X_DECOMP(0x125360, CallCurEntry98Plus4_125360, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1A0860u, {value + 0x320});
    retVoid(ctx);
}
} // namespace fn_00125360

// ===== 0x125380 CallGetPart40Vec40Ex_125380 (was 00125380_CallGetPart40Vec40Ex_125380.cpp) =====
// 0x125380 CallGetPart40Vec40Ex_125380(obj): GetPart40Vec40 (0x13C308)(a0 as it came, a1 as it came), then obj->+4
// (float) = (obj->+4 (float) + 1.0f), then f0 (returned) = (obj->+4 (float) + 1.0f); v0 stays what that call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00125380 {
PS2X_DECOMP(0x125380, CallGetPart40Vec40Ex_125380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C308u);
    const float t1 = g.ldf(obj + 4);
    const float t2 = FPU_ADD_S(t1, 1.0f);
    g.stf(obj + 4, t2);
    ctx->f[0] = t2;
    retVoid(ctx);
}
} // namespace fn_00125380

// ===== 0x1253B8 ReturnFloat1_1253B8 (was 001253b8_ReturnFloat1_1253B8.cpp) =====
// 0x1253B8 ReturnFloat1_1253B8(): returns 1.0 in f0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001253b8 {
PS2X_DECOMP(0x1253B8, ReturnFloat1_1253B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 1.0f;
    retVoid(ctx);
}
} // namespace fn_001253b8

// ===== 0x1253C8 Return0_1253C8 (was 001253c8_Return0_1253C8.cpp) =====
// 0x1253C8 Return0_1253C8(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001253c8 {
PS2X_DECOMP(0x1253C8, Return0_1253C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001253c8

// ===== 0x1253D0 GetFieldC94_1253D0 (was 001253d0_GetFieldC94_1253D0.cpp) =====
// 0x1253D0 GetFieldC94_1253D0(obj): the word at +0xC94 of the object.
#include "ps2x_decomp.h"
namespace fn_001253d0 {
PS2X_DECOMP(0x1253D0, GetFieldC94_1253D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xC94));
}
} // namespace fn_001253d0

// ===== 0x1253D8 GetFieldBD4_1253D8 (was 001253d8_GetFieldBD4_1253D8.cpp) =====
// 0x1253D8 GetFieldBD4_1253D8(obj): the word at +0xBD4 of the object.
#include "ps2x_decomp.h"
namespace fn_001253d8 {
PS2X_DECOMP(0x1253D8, GetFieldBD4_1253D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xBD4));
}
} // namespace fn_001253d8

// ===== 0x1253E0 Return0_1253E0 (was 001253e0_Return0_1253E0.cpp) =====
// 0x1253E0 Return0_1253E0(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001253e0 {
PS2X_DECOMP(0x1253E0, Return0_1253E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001253e0

// ===== 0x1253E8 BeenGrabbedName (was 001253e8_BeenGrabbedName.cpp) =====
// 0x1253E8 BeenGrabbedName(): the string "BeenGrabbed" (0x68BBB0).
#include "ps2x_decomp.h"
namespace fn_001253e8 {
PS2X_DECOMP(0x1253E8, BeenGrabbedName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x68BBB0u);
}
} // namespace fn_001253e8

// ===== 0x1253F8 GetFieldCD8_1253F8 (was 001253f8_GetFieldCD8_1253F8.cpp) =====
// 0x1253F8 GetFieldCD8_1253F8(obj): the word at +0xCD8 of the object.
#include "ps2x_decomp.h"
namespace fn_001253f8 {
PS2X_DECOMP(0x1253F8, GetFieldCD8_1253F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xCD8));
}
} // namespace fn_001253f8

// ===== 0x125400 Return0_125400 (was 00125400_Return0_125400.cpp) =====
// 0x125400 Return0_125400(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125400 {
PS2X_DECOMP(0x125400, Return0_125400, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00125400

// ===== 0x125408 GetFloatE24_125408 (was 00125408_GetFloatE24_125408.cpp) =====
// 0x125408 GetFloatE24_125408(obj): the float at +0xE24 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_00125408 {
PS2X_DECOMP(0x125408, GetFloatE24_125408, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0xE24);
    retVoid(ctx);
}
} // namespace fn_00125408

// ===== 0x125410 SquareFloatE24 (was 00125410_SquareFloatE24.cpp) =====
// 0x125410 SquareFloatE24(obj): the float obj+0xE24 squared (f0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00125410 {
PS2X_DECOMP(0x125410, SquareFloatE24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t1 = FPU_MUL_S(g.ldf(obj + 0xE24), g.ldf(obj + 0xE24));
    ctx->f[0] = t1;
    retVoid(ctx);
}
} // namespace fn_00125410

// ===== 0x125420 ClearOut3 (was 00125420_ClearOut3.cpp) =====
// 0x125420 ClearOut3(obj): zeroes the three words at obj (the second argument).
#include "ps2x_decomp.h"
namespace fn_00125420 {
PS2X_DECOMP(0x125420, ClearOut3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    g.st32(obj, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 4, 0);
    retVoid(ctx);
}
} // namespace fn_00125420

// ===== 0x125430 GetRange1And1 (was 00125430_GetRange1And1.cpp) =====
// 0x125430 GetRange1And1(obj, p): *obj = 1.0, *p = 1.0 (the second and third arguments).
#include "ps2x_decomp.h"
namespace fn_00125430 {
PS2X_DECOMP(0x125430, GetRange1And1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    g.stf(obj, 1.0f);
    g.stf(p, 1.0f);
    ctx->f[0] = 1.0f;
    retVoid(ctx);
}
} // namespace fn_00125430

// ===== 0x125448 Return0_125448 (was 00125448_Return0_125448.cpp) =====
// 0x125448 Return0_125448(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125448 {
PS2X_DECOMP(0x125448, Return0_125448, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00125448

// ===== 0x125450 CallPartVirtual38_125450 (was 00125450_CallPartVirtual38_125450.cpp) =====
// 0x125450 CallPartVirtual38_125450(obj): the same virtual call (slot +0x38) on the part at obj + 0x44, whose
// vtable is at obj->+0x48; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00125450 {
PS2X_DECOMP(0x125450, CallPartVirtual38_125450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t part = arg(ctx, 0) + 0x44;
    const uint32_t vtable = g.ld32(arg(ctx, 0) + 0x48);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 5, static_cast<uint32_t>(delta));
    setReg(ctx, 2, method);
    setReg(ctx, 4, part + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, method);
    retVoid(ctx);
}
} // namespace fn_00125450

// ===== 0x125480 IsBDCPositiveAndF54Below3 (was 00125480_IsBDCPositiveAndF54Below3.cpp) =====
// 0x125480 IsBDCPositiveAndF54Below3(obj): 1 if the float obj+0xBDC is above 0 and obj+0xF54 < 3 (signed), else 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00125480 {
PS2X_DECOMP(0x125480, IsBDCPositiveAndF54Below3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 0.0f;
    ctx->f[0] = g.ldf(obj + 0xBDC);
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        return ret(ctx, 0);
    ret(ctx, static_cast<int32_t>(g.ld32(obj + 0xF54)) < 3 ? 1 : 0);
}
} // namespace fn_00125480

// ===== 0x1254A8 SetFlagF80 (was 001254a8_SetFlagF80.cpp) =====
// 0x1254A8 SetFlagF80(obj): obj+0xF80 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_001254a8 {
PS2X_DECOMP(0x1254A8, SetFlagF80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xF80, 1);
    ret(ctx, 1);
}
} // namespace fn_001254a8

// ===== 0x1254B8 ClearFieldF80_1254B8 (was 001254b8_ClearFieldF80_1254B8.cpp) =====
// 0x1254B8 ClearFieldF80_1254B8(obj): the word at +0xF80 of the object = 0.
#include "ps2x_decomp.h"
namespace fn_001254b8 {
PS2X_DECOMP(0x1254B8, ClearFieldF80_1254B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xF80, 0);
    retVoid(ctx);
}
} // namespace fn_001254b8

// ===== 0x1254C0 FlagB5CBit4 (was 001254c0_FlagB5CBit4.cpp) =====
// 0x1254C0 FlagB5CBit4(obj): bit 4 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_001254c0 {
PS2X_DECOMP(0x1254C0, FlagB5CBit4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 4) & 1);
}
} // namespace fn_001254c0

// ===== 0x1254D0 FlagB5CBit5 (was 001254d0_FlagB5CBit5.cpp) =====
// 0x1254D0 FlagB5CBit5(obj): bit 5 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_001254d0 {
PS2X_DECOMP(0x1254D0, FlagB5CBit5, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 5) & 1);
}
} // namespace fn_001254d0

// ===== 0x1254E0 FlagB5CBit3 (was 001254e0_FlagB5CBit3.cpp) =====
// 0x1254E0 FlagB5CBit3(obj): bit 3 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_001254e0 {
PS2X_DECOMP(0x1254E0, FlagB5CBit3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 3) & 1);
}
} // namespace fn_001254e0

// ===== 0x1254F0 FlagB5CBit8 (was 001254f0_FlagB5CBit8.cpp) =====
// 0x1254F0 FlagB5CBit8(obj): bit 8 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_001254f0 {
PS2X_DECOMP(0x1254F0, FlagB5CBit8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 8) & 1);
}
} // namespace fn_001254f0

// ===== 0x125500 FlagB5CBit7 (was 00125500_FlagB5CBit7.cpp) =====
// 0x125500 FlagB5CBit7(obj): bit 7 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_00125500 {
PS2X_DECOMP(0x125500, FlagB5CBit7, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 7) & 1);
}
} // namespace fn_00125500

// ===== 0x125510 FlagB5CBit11 (was 00125510_FlagB5CBit11.cpp) =====
// 0x125510 FlagB5CBit11(obj): bit 11 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_00125510 {
PS2X_DECOMP(0x125510, FlagB5CBit11, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 11u) & 1);
}
} // namespace fn_00125510

// ===== 0x125520 FlagB5CBit10 (was 00125520_FlagB5CBit10.cpp) =====
// 0x125520 FlagB5CBit10(obj): bit 10 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_00125520 {
PS2X_DECOMP(0x125520, FlagB5CBit10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 10u) & 1);
}
} // namespace fn_00125520

// ===== 0x125530 FlagB5CBit6 (was 00125530_FlagB5CBit6.cpp) =====
// 0x125530 FlagB5CBit6(obj): bit 6 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_00125530 {
PS2X_DECOMP(0x125530, FlagB5CBit6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 6) & 1);
}
} // namespace fn_00125530

// ===== 0x125540 GetFieldC90_125540 (was 00125540_GetFieldC90_125540.cpp) =====
// 0x125540 GetFieldC90_125540(obj): the word at +0xC90 of the object.
#include "ps2x_decomp.h"
namespace fn_00125540 {
PS2X_DECOMP(0x125540, GetFieldC90_125540, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xC90));
}
} // namespace fn_00125540

// ===== 0x125548 FlagB5CBit13 (was 00125548_FlagB5CBit13.cpp) =====
// 0x125548 FlagB5CBit13(obj): bit 13 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_00125548 {
PS2X_DECOMP(0x125548, FlagB5CBit13, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 13u) & 1);
}
} // namespace fn_00125548

// ===== 0x125558 FlagB5CBit14 (was 00125558_FlagB5CBit14.cpp) =====
// 0x125558 FlagB5CBit14(obj): bit 14 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_00125558 {
PS2X_DECOMP(0x125558, FlagB5CBit14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 14u) & 1);
}
} // namespace fn_00125558

// ===== 0x125568 FlagB5CBit17 (was 00125568_FlagB5CBit17.cpp) =====
// 0x125568 FlagB5CBit17(obj): bit 17 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"
namespace fn_00125568 {
PS2X_DECOMP(0x125568, FlagB5CBit17, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 17u) & 1);
}
} // namespace fn_00125568

// ===== 0x125578 FlagB5CBit20Clear (was 00125578_FlagB5CBit20Clear.cpp) =====
// 0x125578 FlagB5CBit20Clear(obj): 1 if bit 20 of obj+0xB5C is clear, else 0.
#include "ps2x_decomp.h"
namespace fn_00125578 {
PS2X_DECOMP(0x125578, FlagB5CBit20Clear, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (static_cast<uint32_t>(static_cast<int32_t>(g.ld32(obj + 0xB5C)) >> 20) ^ 1) & 1);
}
} // namespace fn_00125578

// ===== 0x125590 Return1_125590 (was 00125590_Return1_125590.cpp) =====
// 0x125590 Return1_125590(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125590 {
PS2X_DECOMP(0x125590, Return1_125590, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00125590

// ===== 0x125598 GetCurrentEntry98Float2C (was 00125598_GetCurrentEntry98Float2C.cpp) =====
// 0x125598 GetCurrentEntry98Float2C(value): entry value->+0xB2C (152 bytes each) of the array at (value->+0xB24)->+8:
// its float +0x2C (f0); returns the entry address.
#include "ps2x_decomp.h"
namespace fn_00125598 {
PS2X_DECOMP(0x125598, GetCurrentEntry98Float2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = (g.ld32(value + 0xB2C) * 152u) + g.ld32(g.ld32(value + 0xB24) + 8);
    ctx->f[0] = g.ldf(t1 + 0x2C);
    ret(ctx, t1);
}
} // namespace fn_00125598

// ===== 0x1255D0 GetOne_1255D0 (was 001255d0_GetOne_1255D0.cpp) =====
// 0x1255D0 GetOne_1255D0(): a method that answers 1.0 in f0 (funcs2 starts it 4 words early, dead tails).
#include "ps2x_decomp.h"
namespace fn_001255d0 {
PS2X_DECOMP(0x1255D0, GetOne_1255D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 1.0f;
    setReg(ctx, 1, 0x3F800000u);
    retVoid(ctx);
}
} // namespace fn_001255d0

// ===== 0x1255E0 GetVecE40 (was 001255e0_GetVecE40.cpp) =====
// 0x1255E0 GetVecE40(obj, p): copies the 12 bytes (3 floats) at obj+0xE40 to p (any alignment).
#include "ps2x_decomp.h"
namespace fn_001255e0 {
PS2X_DECOMP(0x1255E0, GetVecE40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(obj + 0xE40);
    const uint32_t t2 = g.ld32(obj + 0xE48);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_001255e0

// ===== 0x125600 ReturnMinus1_125600 (was 00125600_ReturnMinus1_125600.cpp) =====
// 0x125600 ReturnMinus1_125600(): returns -1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125600 {
PS2X_DECOMP(0x125600, ReturnMinus1_125600, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00125600

// ===== 0x125608 GetFieldC70_125608 (was 00125608_GetFieldC70_125608.cpp) =====
// 0x125608 GetFieldC70_125608(obj): the word at +0xC70 of the object.
#include "ps2x_decomp.h"
namespace fn_00125608 {
PS2X_DECOMP(0x125608, GetFieldC70_125608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xC70));
}
} // namespace fn_00125608

// ===== 0x125610 ReturnFloat0_125610 (was 00125610_ReturnFloat0_125610.cpp) =====
// 0x125610 ReturnFloat0_125610(): returns 0.0 in f0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125610 {
PS2X_DECOMP(0x125610, ReturnFloat0_125610, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_00125610

// ===== 0x125620 DoNothing_125620 (was 00125620_DoNothing_125620.cpp) =====
// 0x125620 DoNothing_125620(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00125620 {
PS2X_DECOMP(0x125620, DoNothing_125620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00125620

// ===== 0x125628 DoNothing_125628 (was 00125628_DoNothing_125628.cpp) =====
// 0x125628 DoNothing_125628(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00125628 {
PS2X_DECOMP(0x125628, DoNothing_125628, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00125628

// ===== 0x125630 Return0_125630 (was 00125630_Return0_125630.cpp) =====
// 0x125630 Return0_125630(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125630 {
PS2X_DECOMP(0x125630, Return0_125630, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00125630

// ===== 0x125638 Return4_125638 (was 00125638_Return4_125638.cpp) =====
// 0x125638 Return4_125638(): returns 4 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125638 {
PS2X_DECOMP(0x125638, Return4_125638, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 4);
}
} // namespace fn_00125638

// ===== 0x125640 Return5_125640 (was 00125640_Return5_125640.cpp) =====
// 0x125640 Return5_125640(): returns 5 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125640 {
PS2X_DECOMP(0x125640, Return5_125640, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 5);
}
} // namespace fn_00125640

// ===== 0x125648 DoNothing_125648 (was 00125648_DoNothing_125648.cpp) =====
// 0x125648 DoNothing_125648(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00125648 {
PS2X_DECOMP(0x125648, DoNothing_125648, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00125648

// ===== 0x125650 Return0_125650 (was 00125650_Return0_125650.cpp) =====
// 0x125650 Return0_125650(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125650 {
PS2X_DECOMP(0x125650, Return0_125650, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00125650

// ===== 0x125658 DoNothing_125658 (was 00125658_DoNothing_125658.cpp) =====
// 0x125658 DoNothing_125658(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00125658 {
PS2X_DECOMP(0x125658, DoNothing_125658, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00125658

// ===== 0x125660 ReturnFloat1_125660 (was 00125660_ReturnFloat1_125660.cpp) =====
// 0x125660 ReturnFloat1_125660(): returns 1.0 in f0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00125660 {
PS2X_DECOMP(0x125660, ReturnFloat1_125660, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 1.0f;
    retVoid(ctx);
}
} // namespace fn_00125660

// ===== 0x125670 GetRangeHalfAndTwo (was 00125670_GetRangeHalfAndTwo.cpp) =====
// 0x125670 GetRangeHalfAndTwo(obj, p): *obj = 0.5, *p = 2.0 (the second and third arguments).
#include "ps2x_decomp.h"
namespace fn_00125670 {
PS2X_DECOMP(0x125670, GetRangeHalfAndTwo, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    g.stf(obj, 0.5f);
    g.stf(p, 2.0f);
    ctx->f[0] = 0.5f;
    retVoid(ctx);
}
} // namespace fn_00125670

// ===== 0x125690 Reset_125690 (was 00125690_Reset_125690.cpp) =====
// 0x125690 Reset_125690(obj, x): func_1025D8 (0x1025D8)(obj, func_101A20 (0x101A20)(obj, 9999)) when
// +0xC4 is set; method 0x88 of obj's vtable at +0x34; func_1259D8 (0x1259D8)(obj); +0xBB0 = 0x68BB60; func_123820
// (0x123820)(obj, obj->+0xB68[obj->+0xB2C], 0, 0, 0); func_1019E0 (0x1019E0)(obj); func_100880 (0x100880)(obj, x);
// func_1671C8 (0x1671C8)(obj->+0xEAC, obj->+0xC4) when +0xEAC is set; then method 0x1D0 of the vtable
#include "ps2x_decomp.h"
namespace fn_00125690 {
PS2X_DECOMP(0x125690, Reset_125690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (g.ld32(obj + 0xC4) != 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x101A20u, {obj, 0x270F});
        call(rdram, ctx, runtime, 0x1025D8u, {obj, r});
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x88));
    const uint32_t method = g.ld32(vtable + 0x8C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    call(rdram, ctx, runtime, 0x1259D8u, {obj});
    g.st32(obj + 0xBB0, 0x68BB60u);
    const uint32_t slot = g.ld32(obj + 0xB2C) * 4 + g.ld32(obj + 0xB68);
    setReg(ctx, 2, 0x68BB60u);
    setReg(ctx, 3, obj + 0x320);
    call(rdram, ctx, runtime, 0x123820u, {obj, g.ld32(slot), 0, 0, 0, slot});
    call(rdram, ctx, runtime, 0x1019E0u, {obj});
    call(rdram, ctx, runtime, 0x100880u, {obj, x});
    if (g.ld32(obj + 0xEAC) != 0)
        call(rdram, ctx, runtime, 0x1671C8u, {g.ld32(obj + 0xEAC), g.ld32(obj + 0xC4)});
    const uint32_t vtable2 = g.ld32(obj + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x1D0));
    const uint32_t method2 = g.ld32(vtable2 + 0x1D4);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2});
    retVoid(ctx);
}
} // namespace fn_00125690

// ===== 0x125768 TryPartThenSelf_125768 (was 00125768_TryPartThenSelf_125768.cpp) =====
// 0x125768 TryPartThenSelf_125768(obj, x): func_1064A0 (0x1064A0)(obj + 0xF84, x); when that returns 0,
// func_101960 (0x101960)(obj, x); returns what the last call returned
#include "ps2x_decomp.h"
namespace fn_00125768 {
PS2X_DECOMP(0x125768, TryPartThenSelf_125768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1064A0u, {static_cast<uint32_t>(obj) + 0xF84u});
    if (reg64(ctx, 2) == 0)
    {
        setReg64(ctx, 4, obj);
        setReg64(ctx, 5, x);
        call(rdram, ctx, runtime, 0x101960u);
    }
    retVoid(ctx);
}
} // namespace fn_00125768

// ===== 0x1257B0 CopyFrom_1257B0 (was 001257b0_CopyFrom_1257B0.cpp) =====
// 0x1257B0 CopyFrom_1257B0(obj, src): the base copy func_13C488 (0x13C488)(obj, src), the 12 bytes at src +
// 0x30 to obj + 0xC40, func_24B650 (0x24B650)(obj + 0xC10), func_2ABC18 (0x2ABC18)(obj->+0xC00->+0x54, 0) when +0xC00
// is set, func_13C308 (0x13C308)(obj, obj + 0xC50), then the 12 bytes at src + 0x20 to obj + 0xCF0, + 0xCE0 and +
// 0xD00
#include "ps2x_decomp.h"
namespace fn_001257b0 {
PS2X_DECOMP(0x1257B0, CopyFrom_1257B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C488u, {obj, src});
    g.stu64(obj + 0xC40, g.ldu64(src + 0x30));
    g.st32(obj + 0xC48, g.ld32(src + 0x38));
    call(rdram, ctx, runtime, 0x24B650u, {obj + 0xC10});
    if (g.ld32(obj + 0xC00) != 0)
        call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0xC00) + 0x54), 0});
    call(rdram, ctx, runtime, 0x13C308u, {obj, obj + 0xC50});
    for (const uint32_t at : {0xCF0u, 0xCE0u, 0xD00u})
    {
        g.stu64(obj + at, g.ldu64(src + 0x20));
        g.st32(obj + at + 8, g.ld32(src + 0x28));
    }
    setReg64(ctx, 2, g.ldu64(src + 0x20));
    retVoid(ctx);
}
} // namespace fn_001257b0

// ===== 0x125870 Fill848From101BA0 (was 00125870_Fill848From101BA0.cpp) =====
// 0x125870 Fill848From101BA0(obj): list = (obj + 0x320)->+0x804; *list == 0: returns list; else for i below
// *list (unsigned, re-read each time): word i of (obj + 0x320)->+0x848 = 0x101BA0(obj, list->+8 + i * 0x98 +
// 0x30); returns 0
#include "ps2x_decomp.h"
namespace fn_00125870 {
PS2X_DECOMP(0x125870, Fill848From101BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x320;
    const uint32_t list = g.ld32(base + 0x804);
    if (g.ld32(list) == 0)
    {
        ret(ctx, list);
        return;
    }
    for (uint32_t i = 0;;)
    {
        const uint32_t entry = g.ld32(g.ld32(base + 0x804) + 8) + i * 0x98 + 0x30;
        const uint32_t r = call(rdram, ctx, runtime, 0x101BA0u, {obj, entry});
        g.st32(g.ld32(base + 0x848) + (i << 2), r);
        ++i;
        if (!(static_cast<uint64_t>(i) < sext(g.ld32(g.ld32(base + 0x804)))))
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_00125870

// ===== 0x125910 LoadParts_125910 (was 00125910_LoadParts_125910.cpp) =====
// 0x125910 LoadParts_125910(obj): for each of the m->+0x804->+0 parts (m = obj + 0x320, count re-read each
// turn): the slot m->+0x848[i] that is still -1 gets func_101BA0 (0x101BA0)(obj, m->+0x804->+8 + i * 0x98 + 0x30);
// then func_1259D8 (0x1259D8)(obj)
#include "ps2x_decomp.h"
namespace fn_00125910 {
PS2X_DECOMP(0x125910, LoadParts_125910, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t m = obj + 0x320;
    if (g.ld32(g.ld32(m + 0x804)) != 0)
    {
        for (uint32_t i = 0; i < g.ld32(g.ld32(m + 0x804)); ++i)
        {
            if (g.ld32(g.ld32(m + 0x848) + i * 4) != 0xFFFFFFFFu)
                continue;
            const uint32_t part = g.ld32(g.ld32(m + 0x804) + 8) + i * 0x98 + 0x30;
            const uint32_t r = call(rdram, ctx, runtime, 0x101BA0u, {obj, part});
            g.st32(g.ld32(m + 0x848) + i * 4, r);
        }
        setReg(ctx, 2, 0);
    }
    call(rdram, ctx, runtime, 0x1259D8u, {obj});
    retVoid(ctx);
}
} // namespace fn_00125910

// ===== 0x1259D8 LoadParts_1259D8 (was 001259d8_LoadParts_1259D8.cpp) =====
// 0x1259D8 LoadParts_1259D8(obj): for each of the obj->+0xF84 entries of 0x78 bytes whose slot (word +0x74
// of the entry, at obj + 0xFFC + i * 0x78) is still -1: its name +0x34 is formatted into a 0x20-byte buffer on the
// stack (func_313E68 (0x313E68)(buf, 0x20, 0x68BE18, name, 0x20)) and the slot gets func_101BA0 (0x101BA0)(obj, buf)
// unless that is -1
#include "ps2x_decomp.h"
namespace fn_001259d8 {
PS2X_DECOMP(0x1259D8, LoadParts_1259D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t n = g.ld32(obj + 0xF84);
    if (n == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t slot = obj + 0xFFC + i * 0x78;
        const bool inside = i < g.ld32(obj + 0xF84);
        if ((inside ? g.ld32(slot) : 0xFFFFFFFFu) != 0xFFFFFFFFu)
            continue;
        const uint32_t name = inside ? obj + 0xF84 + 4 + i * 0x78 + 0x34 : 0u;
        call(rdram, ctx, runtime, 0x313E68u, {frame.at(0), 0x20, 0x68BE18u, name, 0x20});
        const uint32_t r = call(rdram, ctx, runtime, 0x101BA0u, {obj, frame.at(0)});
        if (r != 0xFFFFFFFFu && i < g.ld32(obj + 0xF84))
            g.st32(slot, r);
    }
    ret(ctx, 0);
}
} // namespace fn_001259d8

// ===== 0x125AD0 FindRecordByName (was 00125ad0_FindRecordByName.cpp) =====
// 0x125AD0 FindRecordByName(obj, name, id): len = the length of name up to a '.' (strchr (0x3126DC)) or the end
// (strlen (0x312AE0)), at most 32; for i below GetRecord60Word58 (0x103430)(obj, id): the first record whose name
// (CallFindByKey16Ex_1657B0 (0x1657B0)(the word at 0x338668, GetRecord60Word28 (0x103448)(obj, i, id))) matches for
// len characters (strncmp (0x312DE0)) gets OrRecord60Half48 (0x103480)(obj, id, i, 1) and i is returned; else
// 0xFFFF (also for an empty name)
#include "ps2x_decomp.h"
namespace fn_00125ad0 {
PS2X_DECOMP(0x125AD0, FindRecordByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), nameWhole = reg64(ctx, 5), idWhole = reg64(ctx, 6);
    setReg64(ctx, 4, nameWhole);
    setReg(ctx, 5, '.');
    call(rdram, ctx, runtime, 0x3126DCu);
    uint64_t len = sext(reg(ctx, 2) - static_cast<uint32_t>(nameWhole));
    if (reg64(ctx, 2) == 0)
    {
        setReg64(ctx, 4, nameWhole);
        call(rdram, ctx, runtime, 0x312AE0u);
        len = reg64(ctx, 2);
    }
    if (len == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (!(static_cast<int64_t>(len) < 0x21))
        len = 0x20;
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, idWhole);
    call(rdram, ctx, runtime, 0x103430u);
    const uint64_t n = reg64(ctx, 2);
    if (n == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    for (uint64_t i = 0; i < n; ++i)
    {
        setReg64(ctx, 4, objWhole);
        setReg64(ctx, 5, i);
        setReg64(ctx, 6, idWhole);
        call(rdram, ctx, runtime, 0x103448u);
        setReg(ctx, 4, g.ld32(0x338668u));
        setReg64(ctx, 5, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1657B0u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg64(ctx, 5, nameWhole);
        setReg64(ctx, 6, len);
        call(rdram, ctx, runtime, 0x312DE0u);
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 4, objWhole);
            setReg64(ctx, 5, idWhole);
            setReg64(ctx, 6, i);
            setReg(ctx, 7, 1);
            call(rdram, ctx, runtime, 0x103480u);
            setReg64(ctx, 2, i);
            retVoid(ctx);
            return;
        }
    }
    ret(ctx, 0xFFFFu);
}
} // namespace fn_00125ad0

// ===== 0x125BE0 SetHeld_125BE0 (was 00125be0_SetHeld_125BE0.cpp) =====
// 0x125BE0 SetHeld_125BE0(obj, on): when obj->+0xC70 is set: SetActive_1058A0 (0x1058A0)(it, on), then registers
// 0x6F8888 in obj + 0x38 when on (func_1FF260 (0x1FF260)(list, 0x6F8888, 0, 0x8000)) or removes it (func_1FEC30
// (0x1FEC30))
#include "ps2x_decomp.h"
namespace fn_00125be0 {
PS2X_DECOMP(0x125BE0, SetHeld_125BE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    if (g.ld32(obj + 0xC70) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(obj + 0xC70)});
    if (on != 0)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8888u, 0, 0x8000});
    else
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
    retVoid(ctx);
}
} // namespace fn_00125be0

// ===== 0x125C50 ParseCommand_125C50 (was 00125c50_ParseCommand_125C50.cpp) =====
// 0x125C50 ParseCommand_125C50(obj, text): r = func_2018F0 (0x2018F0)(text, &word, 0, &word2) with two stack
// words; 0 when r is 0 or the word is not the string at 0x68BE38 (func_31287C (0x31287C) compare); otherwise 1, and
// when
// r->+0x18 points at the tag 0x4D494E41 func_19F368 (0x19F368)(obj + 0x320, the word after the tag)
#include "ps2x_decomp.h"
namespace fn_00125c50 {
PS2X_DECOMP(0x125C50, ParseCommand_125C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), text = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t r = call(rdram, ctx, runtime, 0x2018F0u, {text, frame.at(0), 0, frame.at(4)});
    if (r == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x31287Cu, {0x68BE38u, g.ld32(frame.at(0))}) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t tag = g.ld32(r + 0x18);
    setReg(ctx, 3, g.ld32(tag));
    if (g.ld32(tag) == 0x4D494E41u)
        call(rdram, ctx, runtime, 0x19F368u, {obj + 0x320, g.ld32(tag + 4)});
    ret(ctx, 1);
}
} // namespace fn_00125c50

// ===== 0x125CE0 Release_125CE0 (was 00125ce0_Release_125CE0.cpp) =====
// 0x125CE0 Release_125CE0(obj): when c = obj->+0xC00 is set: method 0x40 of c (vtable at +0x34) with (the
// word at obj->+0xC->+0x7C when that pointer is set, else 0), then, when +0xC00 is still set, method 8 of its part at
// +4 with (3), and +0xC00 = 0
#include "ps2x_decomp.h"
namespace fn_00125ce0 {
PS2X_DECOMP(0x125CE0, Release_125CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t c = g.ld32(obj + 0xC00);
    if (c == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vt = g.ld32(c + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x40));
    const uint32_t named = g.ld32(g.ld32(obj + 0xC) + 0x7C);
    const uint32_t x = named != 0 ? g.ld32(named) : 0u;
    setReg(ctx, 3, static_cast<uint32_t>(delta));
    setReg(ctx, 2, g.ld32(vt + 0x44));
    call(rdram, ctx, runtime, g.ld32(vt + 0x44), {c + delta, x, c, vt + 0x40});
    const uint32_t c2 = g.ld32(obj + 0xC00);
    setReg(ctx, 5, 3);
    if (c2 != 0)
    {
        const uint32_t part = c2 + 4;
        const uint32_t vtable = g.ld32(c2 + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x8));
        const uint32_t method = g.ld32(vtable + 0xC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {part + delta, 3, part});
        g.st32(obj + 0xC00, 0);
    }
    else
        g.st32(obj + 0xC00, 0);
    retVoid(ctx);
}
} // namespace fn_00125ce0

// ===== 0x125D68 GetFloat4C (was 00125d68_GetFloat4C.cpp) =====
// 0x125D68 GetFloat4C(obj): obj+0xC00 -> +0x54 -> +0x10 -> +0 -> the float at +0x4C (in f0); 0.0 when +0xC00 is 0.
#include "ps2x_decomp.h"
namespace fn_00125d68 {
PS2X_DECOMP(0x125D68, GetFloat4C, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0xC00);
    if (p == 0)
        return fret(ctx, 0.0f);
    const uint32_t q = g.ld32(g.ld32(g.ld32(p + 0x54) + 0x10));
    fret(ctx, g.ldf(q + 0x4C));
}
} // namespace fn_00125d68

// ===== 0x125D90 GetViewAxes (was 00125d90_GetViewAxes.cpp) =====
// 0x125D90 GetViewAxes(obj, fwd, right): without obj->+0xBD0: right = (1, 0, 0) and fwd = (0, 0, 1)
// (returns 0, f0 = 0.0); else v = ((0x1D8030())->+0xC)->+4 and, when there is one, right = v->+0x10 and fwd =
// v->+0x30 (12 bytes each), fwd = v->+0x20 instead when that one's y is below -0.7 or above 0.7; returns v (f0 = the
// last limit compared)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00125d90 {
PS2X_DECOMP(0x125D90, GetViewAxes, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), fwd = arg(ctx, 1), right = arg(ctx, 2);
    const uint32_t on = g.ld32(obj + 0xBD0);
    if (on == 0)
    {
        const float zero = 0.0f, one = 1.0f;
        g.stf(right + 4, zero);
        g.stf(right + 0, one);
        g.stf(right + 8, zero);
        g.stf(fwd + 0, zero);
        g.stf(fwd + 8, one);
        g.stf(fwd + 4, zero);
        ctx->f[0] = zero;
        ret(ctx, on);
        return;
    }
    const uint32_t p = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t v = g.ld32(g.ld32(p + 0xC) + 4);
    if (v == 0)
    {
        ret(ctx, v);
        return;
    }
    auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, xy);
        g.st32(to + 8, z);
    };
    copy12(right, v + 0x10);
    copy12(fwd, v + 0x30);
    const float y = g.ldf(fwd + 4);
    const float lo = asFloat(0xBF333333u), hi = asFloat(0x3F333333u);
    ctx->f[0] = lo;
    bool steep = setCC(ctx, FPU_C_LT_S(y, lo));
    if (!steep)
    {
        ctx->f[0] = hi;
        steep = setCC(ctx, FPU_C_LT_S(hi, y));
    }
    if (steep)
        copy12(fwd, v + 0x20);
    ret(ctx, v);
}
} // namespace fn_00125d90

// ===== 0x125E90 CallIfFieldC70_125E90 (was 00125e90_CallIfFieldC70_125E90.cpp) =====
// 0x125E90 CallIfFieldC70_125E90(obj): func_104738 (0x104738)(obj->+0xC70) when that is set; returns what
// that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"
namespace fn_00125e90 {
PS2X_DECOMP(0x125E90, CallIfFieldC70_125E90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t target = g.ld32(arg(ctx, 0) + 0xC70);
    setReg(ctx, 4, target);
    if (target != 0)
        call(rdram, ctx, runtime, 0x104738u);
    retVoid(ctx);
}
} // namespace fn_00125e90

// ===== 0x125EB8 CallIfReady_125EB8 (was 00125eb8_CallIfReady_125EB8.cpp) =====
// 0x125EB8 CallIfReady_125EB8(obj): when obj->+0xC70 is set and its +0x1C is set, func_104D18
// (0x104D18)(obj->+0xC70); returns what that returns, 0 when +0x1C is 0 (v0 is left as it was when +0xC70 is 0)
#include "ps2x_decomp.h"
namespace fn_00125eb8 {
PS2X_DECOMP(0x125EB8, CallIfReady_125EB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t target = g.ld32(arg(ctx, 0) + 0xC70);
    setReg(ctx, 4, target);
    if (target != 0)
    {
        const uint32_t ready = g.ld32(target + 0x1C);
        setReg(ctx, 2, ready);
        if (ready != 0)
            call(rdram, ctx, runtime, 0x104D18u);
    }
    retVoid(ctx);
}
} // namespace fn_00125eb8

// ===== 0x125EF0 Call19FF28x2_125EF0 (was 00125ef0_Call19FF28x2_125EF0.cpp) =====
// 0x125EF0 Call19FF28x2_125EF0(obj): 0x19FF28(obj + 0x320, obj + 0xDC4, 0), then 0x19FF28(obj + 0x320, obj + 0xDCC,
// 1), then obj->+0xC94 = 0, then obj->+0xBC8 = 0; returns what the last call returns
#include "ps2x_decomp.h"
namespace fn_00125ef0 {
PS2X_DECOMP(0x125EF0, Call19FF28x2_125EF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDC4, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDCC, 1});
    g.st32(obj + 0xC94, 0);
    g.st32(obj + 0xBC8, 0);
    retVoid(ctx);
}
} // namespace fn_00125ef0
