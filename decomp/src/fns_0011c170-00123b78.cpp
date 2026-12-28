// Hand-written game functions 0x11C170 to 0x123B78 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x11C170 UpdateFreeLook_11C170
//   0x11C3C8 ReadRecords_11C3C8
//   0x11C628 HandleMessage_11C628
//   0x11C7D8 FileStatics_11C7D8
//   0x11C850 New11C8A0_11C850
//   0x11C898 Return1_11C898
//   0x11C8A0 Construct_11C8A0
//   0x11C968 Destroy_11C968
//   0x11CA50 SetFlag50_11CA50
//   0x11CA60 ClearField50_11CA60
//   0x11CA68 GetRange5AndFloat44
//   0x11CA88 StaticConstructors_11CA88
//   0x11CAA8 StaticDestructors_11CAA8
//   0x11CAC8 FollowTarget_11CAC8
//   0x11D4D8 ReadRecords_11D4D8
//   0x11D748 FileStatics_11D748
//   0x11D7C0 New11D820_11D7C0
//   0x11D808 Return0_11D808
//   0x11D810 Return0_11D810
//   0x11D818 DoNothing_11D818
//   0x11D820 Construct_11D820
//   0x11D898 SetVtablesAndCall_11D898
//   0x11D8C8 Call24EAA0Ex_11D8C8
//   0x11D950 UpdateAndMarkIfMatch_11D950
//   0x11D998 StaticConstructors_11D998
//   0x11D9B8 StaticDestructors_11D9B8
//   0x11D9D8 Construct_11D9D8
//   0x11DAD0 UpdateTweens_11DAD0
//   0x11DCA8 OnMessage_11DCA8
//   0x11E0F0 Call24B670x2_11E0F0
//   0x11E270 TryStep_11E270
//   0x11E618 LookAtTarget_11E618
//   0x11E960 FileStatics_11E960
//   0x11E9D8 CallMemset_11E9D8
//   0x11E9F8 New11D9D8_11E9F8
//   0x11EA40 Return1_11EA40
//   0x11EA48 Destroy_11EA48
//   0x11EB10 ReadRecords_11EB10
//   0x11EBA8 SetFlag50_11EBA8
//   0x11EBB8 ClearField50_11EBB8
//   0x11EBC0 StepAlongIfOver
//   0x11ED08 GetFloatsD8D4
//   0x11ED20 SetView_11ED20
//   0x11EE28 SetLookA4
//   0x11EEF8 SetClampedBC
//   0x11EFA8 StaticConstructors_11EFA8
//   0x11EFC8 StaticDestructors_11EFC8
//   0x11EFE8 FindTargets_11EFE8
//   0x11F220 FileStatics_11F220
//   0x11F298 New11F2E0_11F298
//   0x11F2E0 Construct_11F2E0
//   0x11F368 Destroy_11F368
//   0x11F420 Reset_11F420
//   0x11F4A8 ResetAndSetLimits_11F4A8
//   0x11F4E8 GetPart40Of
//   0x11F518 SetIdentity_11F518
//   0x11F570 CallOnOwner_11F570
//   0x11F598 OnMessage_11F598
//   0x11F658 StartSound_11F658
//   0x11F728 StaticConstructors_11F728
//   0x11F748 StaticDestructors_11F748
//   0x11F768 ConstructCharacter_11F768
//   0x11FF30 Destruct_11FF30
//   0x120200 ReadCharacterBase_120200
//   0x120B98 LoadBlendTable_120B98
//   0x120E10 MakeShadow_120E10
//   0x120F98 OnMessage_120F98
//   0x121458 UpdatePlayer_121458
//   0x121AF0 MoveCharacter_121AF0
//   0x1229B8 HitPart_1229B8
//   0x122AE0 ThrowItem_122AE0
//   0x123028 ApplyContacts_123028
//   0x123480 UpdateActions_123480
//   0x123820 StartAction_123820
//   0x123B78 Think_123B78

// ===== 0x11C170 UpdateFreeLook_11C170 (was 0011c170_UpdateFreeLook_11C170.cpp) =====
// 0x11C170 UpdateFreeLook_11C170(cam, dt): reads three inputs through their references (func_1FF460 (0x1FF460)
// fills each value; a reference equal to the empty one at 0x701A70, or with no target, gives 0): +0xE0 above 0.5 ends
// the look (+0x110 = 1, func_1FF260 (0x1FF260)(+0x38, 0x6F8908, 0, 0x8000)). Otherwise +0xD0 and +0xD8 give the yaw
// (-value * +0xF4) and pitch (value * +0xF4) wanted; the yaw +0xF8 and pitch +0xFC move towards them by at most dt *
// +0xF0.
// The frame (+0x40) gets the base matrix +0x90 back, is turned by both (func_24B8C8 (0x24B8C8) about 0x68B398 and
// 0x68B3A8)
// and moved by +0x104 (func_24BCD0 (0x24BCD0)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011c170 {
PS2X_DECOMP(0x11C170, UpdateFreeLook_11C170, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    // each input is a (reference, value) pair on the stack
    auto readInput = [&](uint32_t pair, uint32_t ref) {
        g.st32(pair + 4, 0);
        g.st32(pair + 0, ref);
        if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {pair});
        return g.ldf(pair + 4);
    };
    const float done = readInput(frame.at(0), g.ld32(cam + 0xE0));
    ctx->f[1] = done;
    ctx->f[0] = 0.5f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], done)))
    {
        g.st32(cam + 0x110, 1);
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {cam + 0x38, 0x6F8908u, 0, 0x8000})), retVoid(ctx));
        return;
    }
    const float yawIn = readInput(frame.at(0x10), g.ld32(cam + 0xD0));
    const float pitchIn = readInput(frame.at(0x20), g.ld32(cam + 0xD8));
    const float scale = g.ldf(cam + 0xF4), yaw = g.ldf(cam + 0xF8);
    const float maxStep = FPU_MUL_S(dt, g.ldf(cam + 0xF0));
    float newYaw = FPU_MUL_S(yawIn, FPU_NEG_S(scale));
    float newPitch = FPU_MUL_S(pitchIn, scale);
    float diff = FPU_SUB_S(newYaw, yaw);
    if (setCC(ctx, FPU_C_OLT_S(maxStep, diff)))
        newYaw = FPU_ADD_S(yaw, maxStep);
    else if (setCC(ctx, FPU_C_OLT_S(diff, FPU_NEG_S(maxStep))))
        newYaw = FPU_SUB_S(yaw, maxStep);
    const float pitch = g.ldf(cam + 0xFC);
    diff = FPU_SUB_S(newPitch, pitch);
    if (setCC(ctx, FPU_C_OLT_S(maxStep, diff)))
        newPitch = FPU_ADD_S(pitch, maxStep);
    else if (setCC(ctx, FPU_C_OLT_S(diff, FPU_NEG_S(maxStep))))
        newPitch = FPU_SUB_S(pitch, maxStep);
    const uint32_t m = g.ld32(cam + 0x40) + 0x10;
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(m + i, g.ld32(cam + 0x90 + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(cam + 0xC8 + 4)) << 32 | g.ld32(cam + 0xC8)); // a3: left by the copy
    ctx->f[12] = newYaw;
    call(rdram, ctx, runtime, 0x24B8C8u, {m, 0x68B398u, 1});
    ctx->f[12] = newPitch;
    call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(cam + 0x40) + 0x10, 0x68B3A8u, 1});
    const uint32_t v0 = call(rdram, ctx, runtime, 0x24BCD0u, {g.ld32(cam + 0x40) + 0x10, cam + 0x104, 1});
    g.stf(cam + 0xFC, newPitch);
    g.stf(cam + 0xF8, newYaw);
    ret(ctx, v0);
}
} // namespace fn_0011c170

// ===== 0x11C3C8 ReadRecords_11C3C8 (was 0011c3c8_ReadRecords_11C3C8.cpp) =====
// 0x11C3C8 ReadRecords_11C3C8(cam, x): the base reader ReadRecords_111670 (0x111670), then the walk over x's
// records with the key at 0x6B4578 (func_1FC700 (0x1FC700), func_1FC320 (0x1FC320) to step), switching on the kind (a
// jump
// table at 0x68B2B0): 0 / 1 / 2 the references +0xD0 / +0xD8 / +0xE0 (func_1FF380 (0x1FF380) with 0x68B2A0), 6 +0xE8
// (with 0), 3 +0xF0, 4 +0xF4, and 5 +0x100 with the offset +0x104 = the vector at 0x68B3B8 times -value. A second
// walk (key
// 0x701A68) copies the frame's matrix (+0x40, +0x10..+0x4F) into +0x90 for each record of kind 1. Returns the cursor
// (0 with
// no records).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011c3c8 {
PS2X_DECOMP(0x11C3C8, ReadRecords_11C3C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u, {cam, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4578u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        switch (g.ld32(r + 4)) // the jump table at 0x68B2B0
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF380u, {cam + 0xD0, r + 8, 0x68B2A0u});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {cam + 0xD8, r + 8, 0x68B2A0u});
            break;
        case 2:
            call(rdram, ctx, runtime, 0x1FF380u, {cam + 0xE0, r + 8, 0x68B2A0u});
            break;
        case 3:
            g.stf(cam + 0xF0, ctx->f[0] = g.ldf(r + 8));
            break;
        case 4:
            g.stf(cam + 0xF4, ctx->f[0] = g.ldf(r + 8));
            break;
        case 5:
        {
            const float v = g.ldf(r + 8);
            g.stf(cam + 0x100, v);
            ctx->f[0] = FPU_NEG_S(v);
            g.stf(cam + 0x104, FPU_MUL_S(g.ldf(0x68B3B8u), ctx->f[0]));
            g.stf(cam + 0x10C, FPU_MUL_S(g.ldf(0x68B3C0u), ctx->f[0]));
            g.stf(cam + 0x108, FPU_MUL_S(g.ldf(0x68B3BCu), ctx->f[0]));
            break;
        }
        case 6:
            call(rdram, ctx, runtime, 0x1FF380u, {cam + 0xE8, r + 8, 0});
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0; // the cursor, as the loop test leaves it
    while (g.ld32(g.ld32(cursor2)) != 0)
    {
        const uint32_t r = g.ld32(cursor2);
        if (g.ld32(r + 4) == 1)
        {
            const uint32_t m = g.ld32(cam + 0x40) + 0x10;
            for (uint32_t i = 0; i < 0x40; i += 4)
                g.st32(cam + 0x90 + i, g.ld32(m + i));
        }
        const uint32_t at = g.ld32(cursor2);
        g.st32(cursor2, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
        v0 = g.ld32(cursor2);
    }
    ret(ctx, v0);
}
} // namespace fn_0011c3c8

// ===== 0x11C628 HandleMessage_11C628 (was 0011c628_HandleMessage_11C628.cpp) =====
// 0x11C628 HandleMessage_11C628(obj, msg): the messages obj->+0x60 and obj->+0x68 give func_1B0930
// (0x1B0930)(*0x339168, 0x1A, 0, 0, 0) and func_113BA8 (0x113BA8)(*0x33830C, obj); the message *0x6F8908 while +0x110
// is set gives func_1AFB78 (0x1AFB78)(*0x339168, 0, 0) and func_113C58 (0x113C58)(*0x33830C, obj), copies the 64-byte
// matrix +0x90 to obj->+0x40 + 0x10, clears +0xF8 and +0xFC, unregisters 0x6F8908 from obj + 0x38 (func_1FEC30
// (0x1FEC30)), sends the sounds *0x6CBCD8 and +0xE8 ({sound, 0} to func_1FF460 (0x1FF460) unless it is the "none"
// sound
// *0x701A70 or its +0 is 0) and clears +0x110
#include "ps2x_decomp.h"
namespace fn_0011c628 {
PS2X_DECOMP(0x11C628, HandleMessage_11C628, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t out = frame.at(0);
    if (g.ld32(msg) == g.ld32(obj + 0x60) || g.ld32(msg) == g.ld32(obj + 0x68))
    {
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x1A, 0, 0, 0});
        call(rdram, ctx, runtime, 0x113BA8u, {g.ld32(0x33830Cu), obj});
    }
    if (g.ld32(msg) != g.ld32(0x6F8908u))
    {
        ret(ctx, 0x700000u); // the lui of the message's address
        return;
    }
    if (g.ld32(obj + 0x110) == 0)
    {
        ret(ctx, 0x340000u); // set in the branch delay slot
        return;
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 0, 0});
    call(rdram, ctx, runtime, 0x113C58u, {g.ld32(0x33830Cu), obj});
    const uint32_t model = g.ld32(obj + 0x40);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(model + 0x10 + i, g.ldu64(obj + 0x90 + i));
    setReg64(ctx, 3, g.ldu64(obj + 0xB0)); // v1, a2, a3, t0 still hold the last four words copied
    for (int k = 0; k < 3; ++k)
        setReg64(ctx, 6 + k, g.ldu64(obj + 0xB8 + 8 * k));
    g.st32(obj + 0xF8, 0);
    g.st32(obj + 0xFC, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8908u});
    const uint32_t first = g.ld32(0x6CBCD8u);
    if (first != g.ld32(0x701A70u) && g.ld32(first) != 0)
    {
        g.st32(out, first);
        g.st32(out + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {out});
    }
    uint32_t v0 = g.ld32(0x701A70u);
    const uint32_t second = g.ld32(obj + 0xE8);
    if (second != v0)
    {
        v0 = g.ld32(second);
        if (v0 != 0)
        {
            g.st32(out, second);
            g.st32(out + 4, 0);
            v0 = call(rdram, ctx, runtime, 0x1FF460u, {out});
        }
    }
    g.st32(obj + 0x110, 0);
    ret(ctx, v0);
}
} // namespace fn_0011c628

// ===== 0x11C7D8 FileStatics_11C7D8 (was 0011c7d8_FileStatics_11C7D8.cpp) =====
// 0x11C7D8 FileStatics_11C7D8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4578 = func_1FC9A8 (0x1FC9A8)(0x68B388) and the
// pool
// at 0x6B4580 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68B388, New11C8A0_11C850 (0x11C850), 0x120));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0011c7d8 {
PS2X_DECOMP(0x11C7D8, FileStatics_11C7D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4578u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68B388u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4580u, 0x68B388u, 0x11C850u, 0x120});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4580u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0011c7d8

// ===== 0x11C850 New11C8A0_11C850 (was 0011c850_New11C8A0_11C850.cpp) =====
// 0x11C850 New11C8A0_11C850(owner): allocates 0x120 bytes (func_2023C0 (0x2023C0)(0x120, 2)),
// constructs it with func_11C8A0 (0x11C8A0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0011c850 {
PS2X_DECOMP(0x11C850, New11C8A0_11C850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x120, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x11C8A0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0011c850

// ===== 0x11C898 Return1_11C898 (was 0011c898_Return1_11C898.cpp) =====
// 0x11C898 Return1_11C898(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_0011c898 {
PS2X_DECOMP(0x11C898, Return1_11C898, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_0011c898

// ===== 0x11C8A0 Construct_11C8A0 (was 0011c8a0_Construct_11C8A0.cpp) =====
// 0x11C8A0 Construct_11C8A0(obj, x): func_111890 (0x111890)(obj, x, 1); type words +0x3C = 0x68B2D0, +0x34 =
// 0x68B2F0; the handles +0xD0..+0xE8 are made (func_1FEF98 (0x1FEF98)); +0xF0 = 5, +0xF4 = 10, +0xF8 = +0xFC = +0x110
// = 0,
// +0x100 = 0.6 and +0x104..+0x10C = the vector 0x68B3B8 times -0.6; returns obj.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011c8a0 {
PS2X_DECOMP(0x11C8A0, Construct_11C8A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x111890u, {obj, x, 1});
    g.st32(obj + 0x3C, 0x68B2D0u);
    g.st32(obj + 0x34, 0x68B2F0u);
    for (const uint32_t h : {0xD0u, 0xD8u, 0xE0u, 0xE8u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + h});
    ctx->f[0] = 5.0f;
    ctx->f[1] = 10.0f;
    ctx->f[3] = asFloat(0x3F19999Au); // 0.6
    g.stf(obj + 0xF0, ctx->f[0]);
    g.stf(obj + 0xF4, ctx->f[1]);
    g.st32(obj + 0xF8, 0);
    g.st32(obj + 0xFC, 0);
    g.stf(obj + 0x100, ctx->f[3]);
    g.st32(obj + 0x110, 0);
    ctx->f[3] = FPU_NEG_S(ctx->f[3]);
    const uint32_t v = 0x68B3B8u;
    ctx->f[0] = FPU_MUL_S(g.ldf(v), ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(g.ldf(v + 8), ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(g.ldf(v + 4), ctx->f[3]);
    g.stf(obj + 0x104, ctx->f[0]);
    g.stf(obj + 0x10C, ctx->f[1]);
    g.stf(obj + 0x108, ctx->f[2]);
    ret(ctx, obj);
}
} // namespace fn_0011c8a0

// ===== 0x11C968 Destroy_11C968 (was 0011c968_Destroy_11C968.cpp) =====
// 0x11C968 Destroy_11C968(obj, flags): a destructor: vtables +0x3C = 0x68B2D0 and +0x34 = 0x68B2F0, obj removed from
// the list *0x33830C (func_113C58 (0x113C58)) when +0x50 is set, func_1FEB08
// (0x1FEB08) on the members at +0xD0, +0xD8, +0xE0, +0xE8, the member destructors func_1FEFB0
// (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0011c968 {
PS2X_DECOMP(0x11C968, Destroy_11C968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68B2D0u);
    g.st32(obj + 0x34, 0x68B2F0u);
    if (g.ld32(obj + 0x50) != 0)
        call(rdram, ctx, runtime, 0x113C58u, {g.ld32(0x33830Cu), obj});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE8});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xE8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xE0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD0, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0011c968

// ===== 0x11CA50 SetFlag50_11CA50 (was 0011ca50_SetFlag50_11CA50.cpp) =====
// 0x11CA50 SetFlag50_11CA50(obj): obj+0x50 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_0011ca50 {
PS2X_DECOMP(0x11CA50, SetFlag50_11CA50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 1);
    ret(ctx, 1);
}
} // namespace fn_0011ca50

// ===== 0x11CA60 ClearField50_11CA60 (was 0011ca60_ClearField50_11CA60.cpp) =====
// 0x11CA60 ClearField50_11CA60(obj): the word at +0x50 of the object = 0.
#include "ps2x_decomp.h"
namespace fn_0011ca60 {
PS2X_DECOMP(0x11CA60, ClearField50_11CA60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 0);
    retVoid(ctx);
}
} // namespace fn_0011ca60

// ===== 0x11CA68 GetRange5AndFloat44 (was 0011ca68_GetRange5AndFloat44.cpp) =====
// 0x11CA68 GetRange5AndFloat44(obj, p, q): *p = 5.0, *q = the float +0x44 of obj->+0x40 (f0); returns obj->+0x40.
#include "ps2x_decomp.h"
namespace fn_0011ca68 {
PS2X_DECOMP(0x11CA68, GetRange5AndFloat44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    g.stf(p, 5.0f);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const float t2 = g.ldf(t1 + 0x44);
    g.stf(q, t2);
    ctx->f[0] = t2;
    ret(ctx, t1);
}
} // namespace fn_0011ca68

// ===== 0x11CA88 StaticConstructors_11CA88 (was 0011ca88_StaticConstructors_11CA88.cpp) =====
// 0x11CA88 StaticConstructors_11CA88(): runs the static constructors of one source file: func_11C7D8 (0x11C7D8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011ca88 {
PS2X_DECOMP(0x11CA88, StaticConstructors_11CA88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11C7D8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011ca88

// ===== 0x11CAA8 StaticDestructors_11CAA8 (was 0011caa8_StaticDestructors_11CAA8.cpp) =====
// 0x11CAA8 StaticDestructors_11CAA8(): runs the static destructors of one source file: func_11C7D8 (0x11C7D8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011caa8 {
PS2X_DECOMP(0x11CAA8, StaticDestructors_11CAA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11C7D8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011caa8

// ===== 0x11CAC8 FollowTarget_11CAC8 (was 0011cac8_FollowTarget_11CAC8.cpp) =====
// 0x11CAC8 FollowTarget_11CAC8(cam, target): a follow camera's update for a target (its +0x34 flag 1 set). The point
// followed
// is the target's position (led by its velocity +0xC times +0x138 with +0x13C and flag 2) raised by +0x48 (with
// +0x44) or +0x110, pulled to within +0x144 of the eye +0xC0 on the flat; it is kept at +0x148 and the look point
// +0x128 eases toward it (jumping there with +0x134) by 1 - (1 / (1 + d * +0x124^3) * +0x120)^(3/60), d its distance
// (at most +0x140 with +0x13C). The look direction by mode +0x114: 0 the eye-to-look direction through the matrix
// +0xD0 with its tilt kept within +0x11C (tan +0x118), then through +0x90; 1 the rows +0x90..+0xCF copied to the
// matrix; 2 as 0 with the part along the normal +0x90 taken out first; 3 flattened between the two matrices. With the
// target's flag 0x20 (and +0x38 not 1) the result blends by +0x38 toward the mode-0 direction. The matrix +0x40 is
// rebuilt from the up +0xA0 and that direction (not after mode 1 alone), then cleaned (func_24B650) and
// relinked.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011cac8 {
PS2X_DECOMP(0x11CAC8, FollowTarget_11CAC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), target = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t point = frame.at(0), gap = frame.at(0x10), dir = frame.at(0x20);
    const uint32_t flat = frame.at(0x30), other = frame.at(0x40);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    auto normalize = [&](uint32_t to, uint32_t from) { call(rdram, ctx, runtime, 0x24EA20u, {to, from}); };
    auto transform = [&](uint32_t v, uint32_t m) { call(rdram, ctx, runtime, 0x24EC28u, {v, v, m}); };
    auto dot3 = [&](uint32_t p, uint32_t q) {
        const float x = FPU_MUL_S(g.ldf(p), g.ldf(q)), y = FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 4));
        return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 8)));
    };
    // the direction from the eye +0xC0 to the look point +0x128, into v
    auto eyeToLook = [&](uint32_t v) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_SUB_S(g.ldf(cam + 0x128 + o), g.ldf(cam + 0xC0 + o)));
    };
    // v's tilt kept within +0x11C of the flat (flat = v without y, normalised); then v through the matrix +0x90
    auto limitTilt = [&](uint32_t v, uint32_t level) {
        copy3(level, v);
        g.stf(level + 4, 0.0f);
        normalize(level, level);
        if (setCC(ctx, FPU_C_LT_S(dot3(level, v), g.ldf(cam + 0x11C))))
        {
            const bool up = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(v + 4)));
            ctx->f[12] = g.ldf(cam + 0x118);
            call(rdram, ctx, runtime, 0x26C680u, {});
            g.stf(level + 4, up ? ctx->f[0] : FPU_NEG_S(ctx->f[0]));
            normalize(v, level);
        }
        transform(v, cam + 0x90);
    };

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

    // the point followed
    copy3(point, target);
    if (g.ld32(cam + 0x13C) != 0 && (flags & 2) != 0)
    {
        const float lead = g.ldf(cam + 0x138);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(point + o, FPU_ADD_S(g.ldf(point + o), FPU_MUL_S(g.ldf(target + 0xC + o), lead)));
    }
    g.stf(point + 4, FPU_ADD_S(g.ldf(point + 4), g.ld32(cam + 0x44) != 0 ? g.ldf(cam + 0x48) : g.ldf(cam + 0x110)));
    copy3(gap, point);
    g.st32(gap + 4, 0);
    copy3(dir, cam + 0xC0);
    g.st32(dir + 4, 0);
    copy3(flat, gap);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(flat + o, FPU_SUB_S(g.ldf(flat + o), g.ldf(dir + o)));
    {
        const float x = g.ldf(flat), y = g.ldf(flat + 4), z = g.ldf(flat + 8);
        const float distance = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
        if (setCC(ctx, FPU_C_LT_S(distance, g.ldf(cam + 0x144))))
        {
            // within +0x144 of the eye on the flat: out to +0x144
            call(rdram, ctx, runtime, 0x1190B0u, {flat, flat});
            const float length = FPU_SQRT_S(ctx->f[0]);
            const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
            const float reach = g.ldf(cam + 0x144);
            g.stf(flat, FPU_MUL_S(FPU_MUL_S(g.ldf(flat), scale), reach));
            g.stf(flat + 8, FPU_MUL_S(FPU_MUL_S(g.ldf(flat + 8), scale), reach));
            g.stf(flat + 4, FPU_MUL_S(FPU_MUL_S(g.ldf(flat + 4), scale), reach));
            copy3(other, dir);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(other + o, FPU_ADD_S(g.ldf(other + o), g.ldf(flat + o)));
            g.stf(point, g.ldf(other));
            g.stf(point + 8, g.ldf(other + 8));
        }
    }

    // the look point eases toward it
    if (g.ld32(cam + 0x134) != 0)
        copy3(cam + 0x128, point);
    copy3(cam + 0x148, point);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(gap + o, FPU_SUB_S(g.ldf(point + o), g.ldf(cam + 0x128 + o)));
    call(rdram, ctx, runtime, 0x24EAA0u, {gap});
    float distance = ctx->f[0];
    if (g.ld32(cam + 0x13C) != 0 && setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x140), distance)))
        distance = g.ldf(cam + 0x140);
    {
        const float k = g.ldf(cam + 0x124);
        const float damp = FPU_DIV_S(1.0f, FPU_ADD_S(FPU_MUL_S(distance, FPU_MUL_S(FPU_MUL_S(k, k), k)), 1.0f));
        const float base = FPU_MUL_S(g.ldf(cam + 0x120), damp);
        ctx->f[12] = FPU_MUL_S(base, FPU_MUL_S(base, base));
        ctx->f[13] = asFloat(0x3C888889u); // 1 / 60
        call(rdram, ctx, runtime, 0x26CFB0u, {});
        const float step = FPU_SUB_S(1.0f, ctx->f[0]);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(cam + 0x128 + o, FPU_ADD_S(g.ldf(cam + 0x128 + o), FPU_MUL_S(g.ldf(gap + o), step)));
    }

    // the look direction by mode
    const uint32_t rows = g.ld32(cam + 0x40) + 0x10;
    bool blend = false;
    int32_t mode = static_cast<int32_t>(g.ld32(cam + 0x114));
    if ((g.ld8(target + 0x34) & 0x20) != 0)
        blend = mode > 0;
    if (blend && setCC(ctx, FPU_C_EQ_S(g.ldf(target + 0x38), 1.0f)))
    {
        blend = false;
        mode = 0;
    }
    switch (mode)
    {
    case 0:
        eyeToLook(dir);
        normalize(dir, dir);
        transform(dir, cam + 0xD0);
        limitTilt(dir, flat);
        break;
    case 1:
    {
        const uint32_t m = g.ld32(cam + 0x40);
        copy3(dir, cam + 0xB0);
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.stu64(m + 0x10 + o, g.ldu64(cam + 0x90 + o));
        break;
    }
    case 2:
    {
        eyeToLook(dir);
        normalize(dir, dir);
        // the part along the normal +0x90 taken out
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        const float nx = g.ldf(cam + 0x90), ny = g.ldf(cam + 0x94), nz = g.ldf(cam + 0x98);
        const float along = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, nx), FPU_MUL_S(y, ny)), FPU_MUL_S(z, nz)));
        g.stf(dir + 8, FPU_ADD_S(z, FPU_MUL_S(nz, along)));
        g.stf(dir, FPU_ADD_S(x, FPU_MUL_S(nx, along)));
        g.stf(dir + 4, FPU_ADD_S(y, FPU_MUL_S(ny, along)));
        normalize(dir, dir);
        transform(dir, cam + 0xD0);
        limitTilt(dir, flat);
        break;
    }
    case 3:
        eyeToLook(dir);
        normalize(dir, dir);
        transform(dir, cam + 0xD0);
        g.st32(dir + 4, 0);
        normalize(dir, dir);
        transform(dir, cam + 0x90);
        break;
    default:
        break;
    }
    if (blend)
    {
        // toward the mode-0 direction by the target's +0x38
        eyeToLook(flat);
        normalize(flat, flat);
        transform(flat, cam + 0xD0);
        limitTilt(flat, other);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(other + o, FPU_SUB_S(g.ldf(flat + o), g.ldf(dir + o)));
        const float weight = g.ldf(target + 0x38);
        g.stf(dir + 8, FPU_ADD_S(g.ldf(dir + 8), FPU_MUL_S(g.ldf(other + 8), weight)));
        g.stf(dir, FPU_ADD_S(g.ldf(dir), FPU_MUL_S(g.ldf(other), weight)));
        g.stf(dir + 4, FPU_ADD_S(g.ldf(dir + 4), FPU_MUL_S(g.ldf(other + 4), weight)));
        normalize(dir, dir);
    }

    // the matrix: up +0xA0 and the direction, right = up x at, then up = at x right
    if (blend || mode != 1)
    {
        const uint32_t right = rows, up = rows + 0x10, at = rows + 0x20;
        copy3(up, cam + 0xA0);
        copy3(at, dir);
        {
            const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
            const float ax = g.ldf(at), ay = g.ldf(at + 4), az = g.ldf(at + 8);
            g.stf(right, FPU_SUB_S(FPU_MUL_S(uy, az), FPU_MUL_S(uz, ay)));
            g.stf(right + 8, FPU_SUB_S(FPU_MUL_S(ux, ay), FPU_MUL_S(uy, ax)));
            g.stf(right + 4, FPU_SUB_S(FPU_MUL_S(uz, ax), FPU_MUL_S(ux, az)));
        }
        normalize(right, right);
        const float ax = g.ldf(at), ay = g.ldf(at + 4), az = g.ldf(at + 8);
        const float rx = g.ldf(right), ry = g.ldf(right + 4), rz = g.ldf(right + 8);
        g.stf(up, FPU_SUB_S(FPU_MUL_S(ay, rz), FPU_MUL_S(az, ry)));
        g.stf(up + 8, FPU_SUB_S(FPU_MUL_S(ax, ry), FPU_MUL_S(ay, rx)));
        g.stf(up + 4, FPU_SUB_S(FPU_MUL_S(az, rx), FPU_MUL_S(ax, rz)));
    }
    if (g.ld32(cam + 0x134) != 0)
        g.st32(cam + 0x134, 0);
    call(rdram, ctx, runtime, 0x24B650u, {rows});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)});
    retVoid(ctx);
}
} // namespace fn_0011cac8

// ===== 0x11D4D8 ReadRecords_11D4D8 (was 0011d4d8_ReadRecords_11D4D8.cpp) =====
// 0x11D4D8 ReadRecords_11D4D8(cam, x): the base reader ReadRecords_111670 (0x111670), then two record walks
// (func_1FC700 (0x1FC700), func_1FC320 (0x1FC320) to step). With the key at 0x701A68 each record of kind 1 copies the
// frame's matrix (+0x40, +0x10..+0x4F) to +0x90, copies that on to +0xD0 (CopyMatrixFast_24B9F0 (0x24B9F0)) and sets
// +0x134 = 1. With the key at 0x6B4588 the kinds (a jump table at 0x68B3E0) set: 0 +0x110, 1 +0x120, 2 +0x124, 5
// +0x138, 8
// +0x144 (floats), 3 +0x114 (a word), 6 +0x13C (a flag), 4 an angle in degrees (+0x118 in radians, +0x11C its cosine,
// Cosf26C3A0 (0x26C3A0)); 7 nothing. Returns the cursor (0 with no records).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011d4d8 {
PS2X_DECOMP(0x11D4D8, ReadRecords_11D4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u, {cam, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        const uint32_t kind = g.ld32(r + 4);
        if (kind == 1)
        {
            const uint32_t m = g.ld32(cam + 0x40) + 0x10;
            for (uint32_t i = 0; i < 0x40; i += 4)
                g.st32(cam + 0x90 + i, g.ld32(m + i));
            // a2 / a3 / t0: left by the 64-bit copy
            setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(m + 0x28 + 4)) << 32 | g.ld32(m + 0x28));
            setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(m + 0x30 + 4)) << 32 | g.ld32(m + 0x30));
            setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(m + 0x38 + 4)) << 32 | g.ld32(m + 0x38));
            call(rdram, ctx, runtime, 0x24B9F0u, {cam + 0xD0, cam + 0x90});
            g.st32(cam + 0x134, kind);
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, x, g.ld32(0x6B4588u)});
    uint32_t v0 = 0; // the cursor, as the loop test leaves it
    while (g.ld32(g.ld32(cursor2)) != 0)
    {
        const uint32_t r = g.ld32(cursor2);
        switch (g.ld32(r + 4)) // the jump table at 0x68B3E0
        {
        case 0:
            g.stf(cam + 0x110, ctx->f[0] = g.ldf(r + 8));
            break;
        case 1:
            g.stf(cam + 0x120, ctx->f[0] = g.ldf(r + 8));
            break;
        case 2:
            g.stf(cam + 0x124, ctx->f[0] = g.ldf(r + 8));
            break;
        case 3:
            g.st32(cam + 0x114, g.ld32(r + 8));
            break;
        case 4:
        {
            ctx->f[1] = asFloat(0x42652EE1u); // 57.29578, degrees per radian
            ctx->f[0] = FPU_DIV_S(g.ldf(r + 8), ctx->f[1]);
            ctx->f[12] = ctx->f[0];
            g.stf(cam + 0x118, ctx->f[0]);
            call(rdram, ctx, runtime, 0x26C3A0u);
            g.stf(cam + 0x11C, ctx->f[0]);
            break;
        }
        case 5:
            g.stf(cam + 0x138, ctx->f[0] = g.ldf(r + 8));
            break;
        case 6:
            g.st32(cam + 0x13C, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        case 8:
            g.stf(cam + 0x144, ctx->f[0] = g.ldf(r + 8));
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(cursor2);
        g.st32(cursor2, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
        v0 = g.ld32(cursor2);
    }
    ret(ctx, v0);
}
} // namespace fn_0011d4d8

// ===== 0x11D748 FileStatics_11D748 (was 0011d748_FileStatics_11D748.cpp) =====
// 0x11D748 FileStatics_11D748(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4588 = func_1FC9A8 (0x1FC9A8)(0x68B4C0) and the
// pool
// at 0x6B4590 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68B4C0, New11D820_11D7C0 (0x11D7C0), 0x160));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0011d748 {
PS2X_DECOMP(0x11D748, FileStatics_11D748, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4588u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68B4C0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4590u, 0x68B4C0u, 0x11D7C0u, 0x160});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4590u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0011d748

// ===== 0x11D7C0 New11D820_11D7C0 (was 0011d7c0_New11D820_11D7C0.cpp) =====
// 0x11D7C0 New11D820_11D7C0(owner): allocates 0x160 bytes (func_2023C0 (0x2023C0)(0x160, 2)),
// constructs it with func_11D820 (0x11D820)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0011d7c0 {
PS2X_DECOMP(0x11D7C0, New11D820_11D7C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x160, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x11D820u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0011d7c0

// ===== 0x11D808 Return0_11D808 (was 0011d808_Return0_11D808.cpp) =====
// 0x11D808 Return0_11D808(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_0011d808 {
PS2X_DECOMP(0x11D808, Return0_11D808, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_0011d808

// ===== 0x11D810 Return0_11D810 (was 0011d810_Return0_11D810.cpp) =====
// 0x11D810 Return0_11D810(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_0011d810 {
PS2X_DECOMP(0x11D810, Return0_11D810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_0011d810

// ===== 0x11D818 DoNothing_11D818 (was 0011d818_DoNothing_11D818.cpp) =====
// 0x11D818 DoNothing_11D818(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0011d818 {
PS2X_DECOMP(0x11D818, DoNothing_11D818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0011d818

// ===== 0x11D820 Construct_11D820 (was 0011d820_Construct_11D820.cpp) =====
// 0x11D820 Construct_11D820(obj, a1): a constructor: func_111890 (0x111890)(obj, a1, 1), vtables +0x3C =
// 0x68B408 and +0x34 = 0x68B428, +0x138 = 1.0f, +0x13C = 1, +0x140 = 0.5f, +0x144 = 1.5f, +0x134 = 1; returns obj
#include "ps2x_decomp.h"
namespace fn_0011d820 {
PS2X_DECOMP(0x11D820, Construct_11D820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    ctx->f[1] = 1.0f;
    ctx->f[2] = 0.5f;
    ctx->f[0] = 1.5f;
    setReg(ctx, 5, 1);
    g.st32(o + 0x3C, 0x68B408u);
    g.st32(o + 0x34, 0x68B428u);
    g.stf(o + 0x138, 1.0f);
    g.st32(o + 0x13C, 1);
    g.stf(o + 0x140, 0.5f);
    g.stf(o + 0x144, 1.5f);
    g.st32(o + 0x134, 1);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0011d820

// ===== 0x11D898 SetVtablesAndCall_11D898 (was 0011d898_SetVtablesAndCall_11D898.cpp) =====
// 0x11D898 SetVtablesAndCall_11D898(obj, ...): obj->+0x3C = 0x68B408 and obj->+0x34 = 0x68B428 (its two
// vtables), then func_111978 (0x111978) with the same arguments (a destructor handing over to its base class);
// returns
// what that returns
#include "ps2x_decomp.h"
namespace fn_0011d898 {
PS2X_DECOMP(0x11D898, SetVtablesAndCall_11D898, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x68B408u);
    setReg(ctx, 3, 0x68B428u);
    g.st32(obj + 0x3C, 0x68B408u);
    g.st32(obj + 0x34, 0x68B428u);
    call(rdram, ctx, runtime, 0x111978u);
    retVoid(ctx);
}
} // namespace fn_0011d898

// ===== 0x11D8C8 Call24EAA0Ex_11D8C8 (was 0011d8c8_Call24EAA0Ex_11D8C8.cpp) =====
// 0x11D8C8 Call24EAA0Ex_11D8C8(obj, p, q): *buf (float) = (obj->+0x40 + 0x10)->+0x30 (float) - obj->+0x148 (float),
// then buf->+4 (float) = (obj->+0x40 + 0x10)->+0x34 (float) - obj->+0x14C (float), then buf->+8 (float) = (obj->+0x40
// + 0x10)->+0x38 (float) - obj->+0x150 (float), then 0x24EAA0(buf), then *p (float) = its float result, then *q
// (float) = obj->+0x110 (float), then f0 (returned) = obj->+0x110 (float); v0 stays what that call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011d8c8 {
PS2X_DECOMP(0x11D8C8, Call24EAA0Ex_11D8C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const Frame frame(ctx, 0x50); // its stack frame (buffers the callees fill)
    const uint32_t t1 = g.ld32(obj + 0x40) + 0x10;
    const float t2 = g.ldf(t1 + 0x30);
    const float t3 = g.ldf(obj + 0x148);
    const float t4 = g.ldf(obj + 0x14C);
    const float t5 = FPU_SUB_S(t2, t3);
    const float t6 = g.ldf(obj + 0x150);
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
    const float t11 = g.ldf(obj + 0x110);
    g.stf(q, t11);
    ctx->f[0] = t11;
    retVoid(ctx);
}
} // namespace fn_0011d8c8

// ===== 0x11D950 UpdateAndMarkIfMatch_11D950 (was 0011d950_UpdateAndMarkIfMatch_11D950.cpp) =====
// 0x11D950 UpdateAndMarkIfMatch_11D950(obj, key): func_111A68 (0x111A68)(obj, key); then when key->+0 is
// obj->+0x60, obj->+0x134 = 1 and returns 1; else returns obj->+0x60
#include "ps2x_decomp.h"
namespace fn_0011d950 {
PS2X_DECOMP(0x11D950, UpdateAndMarkIfMatch_11D950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x111A68u);
    const uint32_t want = g.ld32(key), have = g.ld32(obj + 0x60);
    setReg(ctx, 3, want);
    setReg(ctx, 2, have);
    if (want == have)
    {
        setReg(ctx, 2, 1);
        g.st32(obj + 0x134, 1);
    }
    retVoid(ctx);
}
} // namespace fn_0011d950

// ===== 0x11D998 StaticConstructors_11D998 (was 0011d998_StaticConstructors_11D998.cpp) =====
// 0x11D998 StaticConstructors_11D998(): runs the static constructors of one source file: func_11D748 (0x11D748)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011d998 {
PS2X_DECOMP(0x11D998, StaticConstructors_11D998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11D748u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011d998

// ===== 0x11D9B8 StaticDestructors_11D9B8 (was 0011d9b8_StaticDestructors_11D9B8.cpp) =====
// 0x11D9B8 StaticDestructors_11D9B8(): runs the static destructors of one source file: func_11D748 (0x11D748)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011d9b8 {
PS2X_DECOMP(0x11D9B8, StaticDestructors_11D9B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11D748u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011d9b8

// ===== 0x11D9D8 Construct_11D9D8 (was 0011d9d8_Construct_11D9D8.cpp) =====
// 0x11D9D8 Construct_11D9D8(obj, x): a constructor: the base constructor func_111890 (0x111890)(obj, x, 1),
// vtables +0x3C = 0x68B548 and +0x34 = 0x68B568, the parts at +0x8C, +0xA4, +0xBC set up (func_11E9D8 (0x11E9D8)),
// +0xD4, +0xD8, +0xDC, +0x118, +0x11C, +0x128 = 0, then the messages 0x6B44F0, 0x6B44F8, 0x6B44E8, 0x6B4500,
// 0x6B4508 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); returns obj
#include "ps2x_decomp.h"
namespace fn_0011d9d8 {
PS2X_DECOMP(0x11D9D8, Construct_11D9D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    g.st32(o + 0x3C, 0x68B548u);
    g.st32(o + 0x34, 0x68B568u);
    for (const uint32_t at : {0x8Cu, 0xA4u, 0xBCu})
        call(rdram, ctx, runtime, 0x11E9D8u, {o + at});
    for (const uint32_t at : {0xD8u, 0xD4u, 0xDCu, 0x118u, 0x11Cu, 0x128u})
        g.st32(o + at, 0);
    for (const uint32_t msg : {0x6B44F0u, 0x6B44F8u, 0x6B44E8u, 0x6B4500u, 0x6B4508u})
        call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, msg, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0011d9d8

// ===== 0x11DAD0 UpdateTweens_11DAD0 (was 0011dad0_UpdateTweens_11DAD0.cpp) =====
// 0x11DAD0 UpdateTweens_11DAD0(cam, f12 dt): func_11E0F0 (0x11E0F0)(cam, cam + 0xE0); then the three tweens
// +0x8C, +0xA4 and +0xBC (+4 from, +8 to, +0xC now, +0x10 length, +0x14 time) step by dt: a tween with no length or
// past
// its end lands on its target, otherwise now = from + (to - from) * time / length. When the last one (the field of
// view)
// moved, func_111B18 (0x111B18)(cam, now) sets it. Then func_11E618 (0x11E618)(cam).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011dad0 {
PS2X_DECOMP(0x11DAD0, UpdateTweens_11DAD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const float dt = ctx->f[12];
    call(rdram, ctx, runtime, 0x11E0F0u, {cam, cam + 0xE0});
    // one tween step; false when it was already at its target
    auto step = [&](uint32_t t, float zero) {
        ctx->f[1] = g.ldf(t + 8);
        ctx->f[0] = g.ldf(t + 0xC);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[1])))
            return false;
        ctx->f[3] = g.ldf(t + 0x10);
        if (!setCC(ctx, FPU_C_OLT_S(zero, ctx->f[3])))
        {
            g.stf(t + 0xC, ctx->f[1]);
            return true;
        }
        ctx->f[0] = FPU_ADD_S(g.ldf(t + 0x14), dt);
        g.stf(t + 0x14, ctx->f[0]);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[3], ctx->f[0])))
        {
            g.stf(t + 0xC, ctx->f[1]);
            g.stf(t + 0x14, ctx->f[3]);
            return true;
        }
        ctx->f[3] = FPU_SUB_S(ctx->f[3], zero);
        ctx->f[2] = g.ldf(t + 4);
        ctx->f[0] = FPU_SUB_S(ctx->f[0], zero);
        ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[2]);
        ctx->f[0] = FPU_DIV_S(ctx->f[0], ctx->f[3]);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
        ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[1]);
        g.stf(t + 0xC, ctx->f[2]);
        return true;
    };
    step(cam + 0x8C, 0.0f);
    step(cam + 0xA4, 0.0f);
    const uint32_t fov = cam + 0xBC;
    ctx->f[1] = g.ldf(fov + 8);
    ctx->f[0] = g.ldf(fov + 0xC);
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[1])))
    {
        ctx->f[12] = 0.0f; // the game uses f12 as its zero here
        step(fov, ctx->f[12]);
        ctx->f[12] = g.ldf(fov + 0xC);
        call(rdram, ctx, runtime, 0x111B18u, {cam});
    }
    call(rdram, ctx, runtime, 0x11E618u, {cam});
    retVoid(ctx);
}
} // namespace fn_0011dad0

// ===== 0x11DCA8 OnMessage_11DCA8 (was 0011dca8_OnMessage_11DCA8.cpp) =====
// 0x11DCA8 OnMessage_11DCA8(obj, msg): the link camera's message handler; msg = {id, data}. After
// HandleMessage_111A68 (0x111A68): 0x6B4500 links obj between two parts (data: part ids +0 / +4 on the objects +0x24
// /
// +0x28, CallFindIndex16_101A20 (0x101A20), Entry64AtEC_101A60 (0x101A60) into +0x120 / +0x124), steps it there
// (GetPart40_13C330 (0x13C330), GetPart30_13C3C0 (0x13C3C0), TryStep_11E270 (0x11E270)), aims it (LookAtTarget_11E618
// (0x11E618)), sets +0xD8 = the distance between +0xE0 and +0xF0, +0xDC = the angle in degrees of +0xD4 over it
// (_26C020
// (0x26C020)), +0x118 / +0x11C = the distance times the sines (Sinf26C590_26C590 (0x26C590)) of data +0x10 plus +0x1C
// /
// +0x20 degrees, sets the view, look and clamp (SetView_11ED20 (0x11ED20), SetLookA4_11EE28 (0x11EE28),
// SetClampedBC_11EEF8 (0x11EEF8)) from data +0x10 / +0x14 / +0x18, calls its vtable +0x34 slot 0x40 method (0, 0.0),
// joins the list at 0x33830C (Add_113BA8 (0x113BA8)) and sets +0x128 = 1. 0x6B4508 unlinks (Remove_113C58 (0x113C58),
// three 0x18-byte clears, memset_3124F4 (0x3124F4)); 0x6B44F0 / 0x6B44F8 / 0x6B44E8 set the view / look / clamp (the
// clamp only when its first value is above 0) from the two floats at data. Leaves v0 as the original does.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011dca8 {
PS2X_DECOMP(0x11DCA8, OnMessage_11DCA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    call(rdram, ctx, runtime, 0x111A68u, {obj, msg});
    const uint32_t id = g.ld32(msg + 0);
    const uint32_t kList = 0x33830Cu;
    if (id == g.ld32(0x6B4500u))
    {
        const uint32_t link = g.ld32(msg + 4);
        if (link == 0 || g.ld32(link + 0x24) == 0)
        {
            ret(ctx, 0x6B0000u); // v0: left from a lui
            return;
        }
        if (g.ld32(link + 0x28) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t first = call(rdram, ctx, runtime, 0x101A20u, {g.ld32(link + 0x24), g.ld32(link + 0)});
        const uint32_t second = call(rdram, ctx, runtime, 0x101A20u, {g.ld32(link + 0x28) + 0x40, g.ld32(link + 4)});
        g.st32(obj + 0x120, call(rdram, ctx, runtime, 0x101A60u, {g.ld32(link + 0x24), first}));
        const uint32_t secondEntry = call(rdram, ctx, runtime, 0x101A60u, {g.ld32(link + 0x28) + 0x40, second});
        g.st32(obj + 0x124, secondEntry);
        if (g.ld32(obj + 0x120) == 0 || secondEntry == 0)
        {
            ret(ctx, g.ld32(obj + 0x120));
            return;
        }
        g.st32(obj + 0x110, g.ld32(link + 0x24));
        g.st32(obj + 0x114, g.ld32(link + 0x28));
        // three points (12 bytes each) on the stack, then copied once more for the step
        auto keep = [&](uint32_t at, uint32_t from) {
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(at + o, g.ld32(from + o));
        };
        keep(frame.at(0x00), call(rdram, ctx, runtime, 0x13C330u, {g.ld32(link + 0x24)}));
        keep(frame.at(0x10), call(rdram, ctx, runtime, 0x13C3C0u, {g.ld32(link + 0x24)}));
        setReg64(ctx, 7, g.ld64(frame.at(0x10))); // a3 / t0: left by the copy
        setReg(ctx, 8, g.ld32(frame.at(0x18)));
        keep(frame.at(0x20), call(rdram, ctx, runtime, 0x13C330u, {g.ld32(link + 0x28) + 0x40}));
        keep(frame.at(0x30), frame.at(0x00));
        keep(frame.at(0x40), frame.at(0x10));
        keep(frame.at(0x50), frame.at(0x20));
        setReg(ctx, 8, g.ld32(frame.at(0x58)));
        ctx->f[12] = g.ldf(link + 0x8);
        ctx->f[13] = g.ldf(link + 0xC);
        if (call(rdram, ctx, runtime, 0x11E270u, {obj, frame.at(0x30), frame.at(0x40), frame.at(0x50)}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        call(rdram, ctx, runtime, 0x11E618u, {obj});
        // the distance from +0xE0 to +0xF0
        const uint32_t gap = frame.at(0x40), gapCopy = frame.at(0x30);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(gap + o, FPU_SUB_S(g.ldf(obj + 0xF0 + o), g.ldf(obj + 0xE0 + o)));
        keep(gapCopy, gap);
        const float x = g.ldf(gapCopy + 0), y = g.ldf(gapCopy + 4), z = g.ldf(gapCopy + 8);
        const float dist = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
        g.stf(obj + 0xD8, dist);
        if (dist == 0.0f)
            ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
        ctx->f[12] = FPU_DIV_S(g.ldf(obj + 0xD4), dist);
        setReg64(ctx, 4, g.ld64(gap)); // a0 / a1: left by the copy
        setReg(ctx, 5, g.ld32(gap + 8));
        call(rdram, ctx, runtime, 0x26C020u);
        g.stf(obj + 0xDC, FPU_MUL_S(ctx->f[0], asFloat(0x42652EE0u))); // to degrees
        const float kToRadians = asFloat(0x3C8EFA35u);
        const float base = g.ldf(link + 0x10);
        const float second2 = FPU_ADD_S(base, g.ldf(link + 0x20));
        ctx->f[12] = FPU_MUL_S(FPU_ADD_S(base, g.ldf(link + 0x1C)), kToRadians);
        call(rdram, ctx, runtime, 0x26C590u);
        const float sin1 = ctx->f[0];
        ctx->f[12] = FPU_MUL_S(second2, kToRadians);
        g.stf(obj + 0x118, FPU_MUL_S(g.ldf(obj + 0xD8), sin1));
        call(rdram, ctx, runtime, 0x26C590u);
        g.stf(obj + 0x11C, FPU_MUL_S(g.ldf(obj + 0xD8), ctx->f[0]));
        ctx->f[12] = g.ldf(link + 0x10);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x11ED20u, {obj});
        ctx->f[12] = g.ldf(link + 0x14);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x11EE28u, {obj});
        ctx->f[12] = g.ldf(link + 0x18);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x11EEF8u, {obj});
        ctx->f[12] = 0.0f;
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0});
        call(rdram, ctx, runtime, 0x113BA8u, {g.ld32(kList), obj});
        g.st32(obj + 0x128, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(0x6B4508u))
    {
        if (g.ld32(obj + 0x128) == 0)
        {
            ret(ctx, 0x340000u); // v0: left from a lui
            return;
        }
        call(rdram, ctx, runtime, 0x113C58u, {g.ld32(kList), obj});
        for (uint32_t o : {0x8Cu, 0xA4u, 0xBCu})
            call(rdram, ctx, runtime, 0x3124F4u, {obj + o, 0, 0x18});
        for (uint32_t o : {0x128u, 0x118u, 0x11Cu, 0x120u, 0x124u})
            g.st32(obj + o, 0);
        retVoid(ctx);
        return;
    }
    // the three setters: two floats at data
    const uint32_t setter = id == g.ld32(0x6B44F0u) ? 0x11ED20u
                            : id == g.ld32(0x6B44F8u) ? 0x11EE28u
                            : id == g.ld32(0x6B44E8u) ? 0x11EEF8u : 0u;
    const uint32_t values = g.ld32(msg + 4);
    if (setter == 0 || values == 0)
    {
        ret(ctx, 0x6B0000u); // v0: left from a lui
        return;
    }
    ctx->f[12] = g.ldf(values + 0);
    if (setter == 0x11EEF8u)
    {
        ctx->f[0] = 0.0f;
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], ctx->f[12])))
        {
            ret(ctx, 0x6B0000u);
            return;
        }
    }
    ctx->f[13] = g.ldf(values + 4);
    call(rdram, ctx, runtime, setter, {obj});
    retVoid(ctx);
}
} // namespace fn_0011dca8

// ===== 0x11E0F0 Call24B670x2_11E0F0 (was 0011e0f0_Call24B670x2_11E0F0.cpp) =====
// 0x11E0F0 Call24B670x2_11E0F0(obj, p): calls 0x24B670 with float vector math on its stack frame in between (see the
// code: it follows the game step by step)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011e0f0 {
PS2X_DECOMP(0x11E0F0, Call24B670x2_11E0F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const Frame frame(ctx, 0x100); // its stack frame (buffers the callees fill)
    call(rdram, ctx, runtime, 0x24B670u, {frame.at(0), g.ld32(obj + 0x120), g.ld32(g.ld32(obj + 0x110) + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x24B670u, {frame.at(0x40), g.ld32(obj + 0x124), g.ld32(g.ld32(obj + 0x114) + 0x80) + 0x10});
    const uint64_t t1 = g.ldu64(frame.at(0x30));
    const uint32_t t2 = g.ld32(frame.at(0x38));
    g.stu64(frame.at(0x80), t1);
    g.st32(frame.at(0x88), t2);
    const uint64_t t3 = g.ldu64(frame.at(0x70));
    const uint32_t t4 = g.ld32(frame.at(0x78));
    g.stu64(frame.at(0x90), t3);
    g.st32(frame.at(0x98), t4);
    const float t5 = g.ldf(frame.at(0x90));
    const float t6 = g.ldf(frame.at(0x80));
    const float t7 = g.ldf(frame.at(0x94));
    const float t8 = FPU_SUB_S(t5, t6);
    const float t9 = g.ldf(frame.at(0x84));
    const float t10 = g.ldf(frame.at(0x98));
    const float t11 = g.ldf(frame.at(0x88));
    const float t12 = FPU_SUB_S(t7, t9);
    g.stf(frame.at(0xC0), t8);
    const float t13 = FPU_SUB_S(t10, t11);
    g.stf(frame.at(0xC4), t12);
    g.stf(frame.at(0xC8), t13);
    const uint64_t t14 = g.ldu64(frame.at(0xC0));
    const uint32_t t15 = g.ld32(frame.at(0xC8));
    g.stu64(frame.at(0xB0), t14);
    g.st32(frame.at(0xB8), t15);
    const float t16 = g.ldf(frame.at(0xB0));
    const float t17 = g.ldf(frame.at(0xB4));
    const float t18 = FPU_MUL_S(t16, 0.5f);
    const float t19 = g.ldf(frame.at(0xB8));
    const float t20 = FPU_MUL_S(t17, 0.5f);
    const float t21 = FPU_MUL_S(t19, 0.5f);
    g.stf(frame.at(0xC0), t18);
    g.stf(frame.at(0xC4), t20);
    g.stf(frame.at(0xC8), t21);
    const uint64_t t22 = g.ldu64(frame.at(0xC0));
    const uint32_t t23 = g.ld32(frame.at(0xC8));
    g.stu64(frame.at(0xA0), t22);
    g.st32(frame.at(0xA8), t23);
    const float t24 = g.ldf(frame.at(0x80));
    const float t25 = g.ldf(frame.at(0xA0));
    const float t26 = g.ldf(frame.at(0x84));
    const float t27 = FPU_ADD_S(t24, t25);
    const float t28 = g.ldf(frame.at(0xA4));
    const float t29 = g.ldf(frame.at(0x88));
    const float t30 = g.ldf(frame.at(0xA8));
    const float t31 = FPU_ADD_S(t26, t28);
    g.stf(frame.at(0xC0), t27);
    const float t32 = FPU_ADD_S(t29, t30);
    g.stf(frame.at(0xC4), t31);
    g.stf(frame.at(0xC8), t32);
    const uint64_t t33 = g.ldu64(frame.at(0xC0));
    const uint32_t t34 = g.ld32(frame.at(0xC8));
    g.stu64(frame.at(0xB0), t33);
    g.st32(frame.at(0xB8), t34);
    const uint64_t t35 = g.ldu64(frame.at(0xB0));
    const uint32_t t36 = g.ld32(frame.at(0xB8));
    g.stu64(p, t35);
    g.st32(p + 8, t36);
    ctx->f[0] = t32;
    ret(ctx, 1);
}
} // namespace fn_0011e0f0

// ===== 0x11E270 TryStep_11E270 (was 0011e270_TryStep_11E270.cpp) =====
// 0x11E270 TryStep_11E270(cam, from, fallback, to, f12, f13): tries to move the camera along the flat direction
// from from to to. Unless Call24B670x2_11E0F0 (0x11E0F0) on its point +0xE0 says no (0 is returned), the flat
// direction
// (+0x100; fallback when under 0.0001 long) is normalised, its side (up x it, normalised) is kept with the point at
// 0x6B45A0 / 0x6B45B0, and StepAlongIfOver_11EBC0 (0x11EBC0) is tried along the side, then (with 0x6B45A0 the other
// way)
// along the other side. Returns 1 when a step was taken, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011e270 {
PS2X_DECOMP(0x11E270, TryStep_11E270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), from = arg(ctx, 1), fallback = arg(ctx, 2), to = arg(ctx, 3);
    const float a = ctx->f[12], b = ctx->f[13];
    const Frame frame(ctx, 0xB0);
    const uint32_t side = frame.at(0), up = frame.at(0x10), step = frame.at(0x20), flip = frame.at(0x30);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    if (call(rdram, ctx, runtime, 0x11E0F0u, {cam, cam + 0xE0}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t dir = cam + 0x100;
    g.stf(up + 8, FPU_SUB_S(g.ldf(to + 8), g.ldf(from + 8)));
    g.stf(up + 0, FPU_SUB_S(g.ldf(to + 0), g.ldf(from + 0)));
    g.stf(up + 4, FPU_SUB_S(g.ldf(to + 4), g.ldf(from + 4)));
    copy3(side, up);
    copy3(dir, side);
    g.st32(dir + 4, 0);
    const float dx = g.ldf(dir), dy = g.ldf(dir + 4), dz = g.ldf(dir + 8);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    if (setCC(ctx, FPU_C_LT_S(len2, asFloat(0x38D1B717u)))) // 0.0001
    {
        copy3(dir, fallback);
        g.st32(dir + 4, 0);
    }
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
    float k = ctx->f[1];
    if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
        k = FPU_DIV_S(1.0f, ctx->f[1]);
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
    // side = up x dir, with up (0, 1, 0)
    const float one = 1.0f;
    g.stf(up + 4, one);
    g.st32(up + 0, 0);
    g.st32(up + 8, 0);
    const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
    const float nx = g.ldf(dir + 0), ny = g.ldf(dir + 4), nz = g.ldf(dir + 8);
    g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(uy, nz), FPU_MUL_S(ny, uz)));
    g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, ny), FPU_MUL_S(uy, nx)));
    g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(nx, uz), FPU_MUL_S(ux, nz)));
    call(rdram, ctx, runtime, 0x1190B0u, {side, side});
    ctx->f[0] = FPU_SQRT_S(ctx->f[0]);
    float k2 = ctx->f[0];
    if (setCC(ctx, FPU_C_LT_S(uz, ctx->f[0])))
        k2 = FPU_DIV_S(one, ctx->f[0]);
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(side + c, FPU_MUL_S(g.ldf(side + c), k2));
    copy3(0x6B45B0u, cam + 0xE0);
    copy3(0x6B45A0u, side);
    copy3(step, side);
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(side + 4)) << 32 | g.ld32(side));
    setReg(ctx, 7, g.ld32(side + 8));
    ctx->f[12] = a;
    ctx->f[13] = b;
    const uint32_t first = call(rdram, ctx, runtime, 0x11EBC0u, {cam, step});
    ctx->f[0] = g.ldf(side);
    if (first != 0)
    {
        ret(ctx, 1);
        return;
    }
    // the other side
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(flip + c, FPU_NEG_S(g.ldf(side + c)));
    copy3(step, flip);
    copy3(0x6B45A0u, step);
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(flip + c, FPU_NEG_S(g.ldf(side + c)));
    copy3(step, flip);
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(flip + 4)) << 32 | g.ld32(flip));
    setReg(ctx, 7, g.ld32(flip + 8));
    ctx->f[12] = a;
    ctx->f[13] = b;
    ret(ctx, call(rdram, ctx, runtime, 0x11EBC0u, {cam, step}) != 0 ? 1u : 0u);
}
} // namespace fn_0011e270

// ===== 0x11E618 LookAtTarget_11E618 (was 0011e618_LookAtTarget_11E618.cpp) =====
// 0x11E618 LookAtTarget_11E618(cam): places the camera from the player's speed ratio (Ratio28Over40_1086E0
// (0x1086E0) on 0x6B4238, mapped from -1..1 to 0..1): the eye is the target +0xF0 raised by +0x11C + (+0x118 -
// +0x11C) *
// ratio + +0x98, plus the offset +0x100 scaled by +0xB0. The camera looks at +0xE0: forward is the normalised
// direction,
// right = (0, 1, 0) x forward and up = forward x right (both normalised the same way, Dot3_1190B0 (0x1190B0) and a
// square
// root, a zero length left as it is). The matrix (right, up, forward, eye) goes to method 0x38 of the vtable +0x34,
// and
// the frame +0x40 is marked changed (LinkIntoList731084_2264B8 (0x2264B8)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011e618 {
PS2X_DECOMP(0x11E618, LookAtTarget_11E618, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const Frame frame(ctx, 0xC0);
    const uint32_t m = frame.at(0), eye = frame.at(0x30), raised = frame.at(0x40), right = frame.at(0x50);
    const uint32_t up = frame.at(0x60), forward = frame.at(0x70), toward = frame.at(0x80);
    auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(to + i, g.ld32(from + i));
    };
    call(rdram, ctx, runtime, 0x1086E0u, {0x6B4238u});
    const float ratio = FPU_DIV_S(FPU_SUB_S(ctx->f[0], -1.0f), 2.0f);
    copy12(raised, cam + 0xF0);
    const float low = g.ldf(cam + 0x11C);
    const float between = FPU_ADD_S(low, FPU_MUL_S(FPU_SUB_S(g.ldf(cam + 0x118), low), ratio));
    const float lift = FPU_ADD_S(between, g.ldf(cam + 0x98));
    g.stf(raised + 4, FPU_ADD_S(g.ldf(raised + 4), lift));
    const float scale = g.ldf(cam + 0xB0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(up + i, FPU_MUL_S(g.ldf(cam + 0x100 + i), scale));
    copy12(right, up);
    const uint64_t offsetBits = static_cast<uint64_t>(g.ld32(right + 4)) << 32 | g.ld32(right);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(raised + i, FPU_ADD_S(g.ldf(raised + i), g.ldf(right + i)));
    copy12(eye, raised);
    const float one = 1.0f, zero = 0.0f;
    g.st32(right + 4, 0);
    g.stf(right + 0, one);
    g.st32(right + 8, 0);
    g.st32(up + 0, 0);
    g.stf(up + 4, one);
    g.st32(up + 8, 0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(toward + i, FPU_SUB_S(g.ldf(cam + 0xE0 + i), g.ldf(eye + i)));
    copy12(forward, toward);
    // normalises v in place: 1 / its length, a zero (or NaN) length kept as it is
    auto normalise = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        ctx->f[0] = zero;
        ctx->f[0] = setCC(ctx, FPU_C_OLT_S(zero, ctx->f[1])) ? FPU_DIV_S(one, ctx->f[1]) : ctx->f[1];
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.stf(v + i, FPU_MUL_S(g.ldf(v + i), ctx->f[0]));
    };
    // a2 / a3: left by the copies
    setReg(ctx, 6, g.ld32(eye + 8));
    setReg64(ctx, 7, offsetBits);
    normalise(forward);
    // a x b, each part as the game works it out
    auto cross = [&](uint32_t out, uint32_t a, uint32_t b) {
        const float ax = g.ldf(a), ay = g.ldf(a + 4), az = g.ldf(a + 8);
        const float bx = g.ldf(b), by = g.ldf(b + 4), bz = g.ldf(b + 8);
        g.stf(out + 8, FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx)));
        g.stf(out + 4, FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz)));
        g.stf(out + 0, FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by)));
    };
    cross(right, up, forward);
    normalise(right);
    cross(up, forward, right);
    copy12(m + 0, right);
    copy12(m + 0x10, up);
    copy12(m + 0x20, forward);
    // a2 / a3: left by the copies
    setReg(ctx, 6, g.ld32(up + 8));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(right + 4)) << 32 | g.ld32(right));
    const uint32_t vtable = g.ld32(cam + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {cam + delta, m});
    (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)})), retVoid(ctx));
}
} // namespace fn_0011e618

// ===== 0x11E960 FileStatics_11E960 (was 0011e960_FileStatics_11E960.cpp) =====
// 0x11E960 FileStatics_11E960(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B45C0 = func_1FC9A8 (0x1FC9A8)(0x68B600) and the
// pool
// at 0x6B45C8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68B600, New11D9D8_11E9F8 (0x11E9F8), 0x130));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0011e960 {
PS2X_DECOMP(0x11E960, FileStatics_11E960, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B45C0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68B600u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B45C8u, 0x68B600u, 0x11E9F8u, 0x130});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B45C8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0011e960

// ===== 0x11E9D8 CallMemset_11E9D8 (was 0011e9d8_CallMemset_11E9D8.cpp) =====
// 0x11E9D8 CallMemset_11E9D8(): memset (0x3124F4)(a0 as it came, 0, 24); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011e9d8 {
PS2X_DECOMP(0x11E9D8, CallMemset_11E9D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 24u);
    call(rdram, ctx, runtime, 0x3124F4u);
    retVoid(ctx);
}
} // namespace fn_0011e9d8

// ===== 0x11E9F8 New11D9D8_11E9F8 (was 0011e9f8_New11D9D8_11E9F8.cpp) =====
// 0x11E9F8 New11D9D8_11E9F8(owner): allocates 0x130 bytes (func_2023C0 (0x2023C0)(0x130, 2)),
// constructs it with func_11D9D8 (0x11D9D8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0011e9f8 {
PS2X_DECOMP(0x11E9F8, New11D9D8_11E9F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x130, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x11D9D8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0011e9f8

// ===== 0x11EA40 Return1_11EA40 (was 0011ea40_Return1_11EA40.cpp) =====
// 0x11EA40 Return1_11EA40(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_0011ea40 {
PS2X_DECOMP(0x11EA40, Return1_11EA40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_0011ea40

// ===== 0x11EA48 Destroy_11EA48 (was 0011ea48_Destroy_11EA48.cpp) =====
// 0x11EA48 Destroy_11EA48(obj, flags): a destructor: vtables +0x3C = 0x68B548 and +0x34 = 0x68B568, the
// item +0x128 removed (func_113C58 (0x113C58)(*0x33830C, obj)) and cleared when set, func_1FEC30 (0x1FEC30)(obj +
// 0x38, message) for the messages 0x6B44E8, 0x6B44F0, 0x6B44F8, 0x6B4500, 0x6B4508, then the base destructor
// func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0011ea48 {
PS2X_DECOMP(0x11EA48, Destroy_11EA48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68B548u);
    g.st32(obj + 0x34, 0x68B568u);
    if (g.ld32(obj + 0x128) != 0)
    {
        call(rdram, ctx, runtime, 0x113C58u, {g.ld32(0x33830Cu), obj});
        g.st32(obj + 0x128, 0);
    }
    for (const uint32_t msg : {0x6B44E8u, 0x6B44F0u, 0x6B44F8u, 0x6B4500u, 0x6B4508u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, msg});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0011ea48

// ===== 0x11EB10 ReadRecords_11EB10 (was 0011eb10_ReadRecords_11EB10.cpp) =====
// 0x11EB10 ReadRecords_11EB10(obj, x): the base call func_111670 (0x111670)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B45C0) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 sets the float obj->+0xD4 from r->+8
#include "ps2x_decomp.h"
namespace fn_0011eb10 {
PS2X_DECOMP(0x11EB10, ReadRecords_11EB10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B45C0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0xD4, ctx->f[0]);
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0011eb10

// ===== 0x11EBA8 SetFlag50_11EBA8 (was 0011eba8_SetFlag50_11EBA8.cpp) =====
// 0x11EBA8 SetFlag50_11EBA8(obj): obj+0x50 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_0011eba8 {
PS2X_DECOMP(0x11EBA8, SetFlag50_11EBA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 1);
    ret(ctx, 1);
}
} // namespace fn_0011eba8

// ===== 0x11EBB8 ClearField50_11EBB8 (was 0011ebb8_ClearField50_11EBB8.cpp) =====
// 0x11EBB8 ClearField50_11EBB8(obj): the word at +0x50 of the object = 0.
#include "ps2x_decomp.h"
namespace fn_0011ebb8 {
PS2X_DECOMP(0x11EBB8, ClearField50_11EBB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 0);
    retVoid(ctx);
}
} // namespace fn_0011ebb8

// ===== 0x11EBC0 StepAlongIfOver (was 0011ebc0_StepAlongIfOver.cpp) =====
// 0x11EBC0 StepAlongIfOver(obj, dir, limit f12, y f13): with copies of obj->+0xE0 and dir on its stack,
// z = 0x17AC68((*0x33870C)->+0xC, &first, &second, y in f12); when limit < z: obj->+0xF0 = obj->+0xE0 + dir * z
// and returns 1; else 0 (f0 = z or the last sum)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011ebc0 {
PS2X_DECOMP(0x11EBC0, StepAlongIfOver, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const float limit = farg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t who = g.ld32(g.ld32(0x33870Cu) + 0xC);
    ctx->f[12] = farg(ctx, 1);
    const uint64_t a = g.ldu64(obj + 0xE0);
    const uint32_t a2 = g.ld32(obj + 0xE8);
    g.stu64(frame.at(0), a);
    g.st32(frame.at(8), a2);
    const uint64_t b = g.ldu64(dir);
    const uint32_t b2 = g.ld32(dir + 8);
    g.stu64(frame.at(0x10), b);
    g.st32(frame.at(0x18), b2);
    call(rdram, ctx, runtime, 0x17AC68u, {who, frame.at(0), frame.at(0x10)});
    const float z = ctx->f[0];
    if (!setCC(ctx, FPU_C_LT_S(limit, z)))
    {
        ret(ctx, 0);
        return;
    }
    const float sz = FPU_MUL_S(g.ldf(dir + 8), z);
    const float sx = FPU_MUL_S(g.ldf(dir + 0), z);
    const float sy = FPU_MUL_S(g.ldf(dir + 4), z);
    const float x = FPU_ADD_S(g.ldf(obj + 0xE0), sx);
    const float y = FPU_ADD_S(g.ldf(obj + 0xE4), sy);
    const float zz = FPU_ADD_S(g.ldf(obj + 0xE8), sz);
    g.stf(obj + 0xF0, x);
    g.stf(obj + 0xF4, y);
    g.stf(obj + 0xF8, zz);
    ctx->f[0] = y;
    ret(ctx, 1);
}
} // namespace fn_0011ebc0

// ===== 0x11ED08 GetFloatsD8D4 (was 0011ed08_GetFloatsD8D4.cpp) =====
// 0x11ED08 GetFloatsD8D4(obj, p, q): *p = the float obj+0xD8, *q = obj+0xD4 (f0 = the first).
#include "ps2x_decomp.h"
namespace fn_0011ed08 {
PS2X_DECOMP(0x11ED08, GetFloatsD8D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const float t1 = g.ldf(obj + 0xD8);
    g.stf(p, t1);
    const float t2 = g.ldf(obj + 0xD4);
    g.stf(q, t2);
    ctx->f[0] = t1;
    retVoid(ctx);
}
} // namespace fn_0011ed08

// ===== 0x11ED20 SetView_11ED20 (was 0011ed20_SetView_11ED20.cpp) =====
// 0x11ED20 SetView_11ED20(obj, f12, f13): the view (*0x33870C)->+0xC gets the angle f12 (degrees):
// f20 = +0xD8 times func_26C590 (0x26C590)(f12 in radians)'s float, then func_17AC68 (0x17AC68)(view, +0xF0..+0xF8,
// up
// (0, 1, 0), f12 = f20); unless f20 and f13 match +0x8C and +0x9C already, +0x8C = f20, +0x90 = +0x98 = the old
// +0x90,
// +0x94 = that call's float, +0x9C = f13 and +0xA0 = 0. Returns obj + 0x8C.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011ed20 {
PS2X_DECOMP(0x11ED20, SetView_11ED20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t up = frame.at(0), eye = frame.at(0x10), up2 = frame.at(0x20);
    const float second = ctx->f[13];
    const uint32_t view = g.ld32(g.ld32(0x33870Cu) + 0xC);
    ctx->f[12] = FPU_MUL_S(ctx->f[12], asFloat(0x3C8EFA35u)); // pi / 180
    ctx->f[1] = 1.0f;
    g.stf(up + 4, ctx->f[1]);
    g.st32(up, 0);
    g.st32(up + 8, 0);
    call(rdram, ctx, runtime, 0x26C590u, {obj});
    ctx->f[1] = g.ldf(obj + 0xD8);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(eye + i, g.ld32(obj + 0xF0 + i));
    const float scaled = FPU_MUL_S(ctx->f[1], ctx->f[0]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(up2 + i, g.ld32(up + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(up + 4)) << 32 | g.ld32(up)); // a3 / t0: left by the 64-bit copy
    setReg(ctx, 8, g.ld32(up + 8));
    ctx->f[12] = scaled;
    call(rdram, ctx, runtime, 0x17AC68u, {view, eye, up2});
    ctx->f[2] = ctx->f[0];
    const uint32_t cam = obj + 0x8C;
    ctx->f[0] = g.ldf(cam);
    const bool same = setCC(ctx, FPU_C_EQ_S(scaled, ctx->f[0]));
    ctx->f[1] = g.ldf(cam + 4);
    if (same)
    {
        ctx->f[0] = g.ldf(cam + 0x10);
        if (setCC(ctx, FPU_C_EQ_S(second, ctx->f[0])))
        {
            ret(ctx, cam);
            return;
        }
    }
    g.stf(cam, scaled);
    g.stf(cam + 8, ctx->f[2]);
    g.stf(cam + 0xC, ctx->f[1]);
    g.stf(cam + 0x10, second);
    g.st32(cam + 0x14, 0);
    g.stf(cam + 4, ctx->f[1]);
    ret(ctx, cam);
}
} // namespace fn_0011ed20

// ===== 0x11EE28 SetLookA4 (was 0011ee28_SetLookA4.cpp) =====
// 0x11EE28 SetLookA4(obj, x f12, y f13): with copies of the vectors obj->+0xF0 and obj->+0x100 on its stack,
// z = 0x17AC68((*0x33870C)->+0xC, &first, &second, -x in f12, y in f13 as it came); unless obj->+0xA4 == x and
// obj->+0xB4 == y already: obj->+0xA4 = x, +0xAC = z, +0xB0 and +0xA8 = the old +0xA8, +0xB4 = y, +0xB8 = 0;
// returns obj + 0xA4 (f0 = the last field it compared)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011ee28 {
PS2X_DECOMP(0x11EE28, SetLookA4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0), y = farg(ctx, 1);
    float z;
    {
        const Frame frame(ctx, 0x50);
        const uint32_t who = g.ld32(g.ld32(0x33870Cu) + 0xC);
        const uint64_t a = g.ldu64(obj + 0xF0);
        const uint32_t a2 = g.ld32(obj + 0xF8);
        g.stu64(frame.at(0), a);
        g.st32(frame.at(8), a2);
        const uint64_t b = g.ldu64(obj + 0x100);
        const uint32_t b2 = g.ld32(obj + 0x108);
        g.stu64(frame.at(0x10), b);
        g.st32(frame.at(0x18), b2);
        ctx->f[12] = FPU_NEG_S(x);
        call(rdram, ctx, runtime, 0x17AC68u, {who, frame.at(0), frame.at(0x10)});
        z = ctx->f[0];
    }
    const float cur = g.ldf(obj + 0xA4);
    const float old = g.ldf(obj + 0xA8);
    ctx->f[0] = cur;
    if (setCC(ctx, FPU_C_EQ_S(x, cur)))
    {
        const float curY = g.ldf(obj + 0xB4);
        ctx->f[0] = curY;
        if (setCC(ctx, FPU_C_EQ_S(y, curY)))
        {
            ret(ctx, obj + 0xA4);
            return;
        }
    }
    g.stf(obj + 0xA4, x);
    g.stf(obj + 0xAC, z);
    g.stf(obj + 0xB0, old);
    g.stf(obj + 0xB4, y);
    g.st32(obj + 0xB8, 0);
    g.stf(obj + 0xA8, old);
    ret(ctx, obj + 0xA4);
}
} // namespace fn_0011ee28

// ===== 0x11EEF8 SetClampedBC (was 0011eef8_SetClampedBC.cpp) =====
// 0x11EEF8 SetClampedBC(obj, x f12, y f13): x is clamped to 0.1 .. 2.0 (0.1 unless 0.1 < x, then 2.0
// unless it is < 2.0); unless obj->+0xBC == x and obj->+0xCC == y already: obj->+0xBC = x, +0xC4 = x * obj->+0xDC,
// +0xC8 and +0xC0 = obj->+0x58, +0xCC = y, +0xD0 = 0; returns obj + 0xBC (f0 = the last field it compared)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011eef8 {
PS2X_DECOMP(0x11EEF8, SetClampedBC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0), y = farg(ctx, 1);
    const float lo = asFloat(0x3DCCCCCDu), hi = 2.0f;
    float v = setCC(ctx, FPU_C_LT_S(lo, x)) ? x : lo;
    if (!setCC(ctx, FPU_C_LT_S(v, hi)))
        v = hi;
    const float cur = g.ldf(obj + 0xBC);
    const float scaled = FPU_MUL_S(v, g.ldf(obj + 0xDC));
    const float base = g.ldf(obj + 0x58);
    ctx->f[0] = cur;
    if (setCC(ctx, FPU_C_EQ_S(v, cur)))
    {
        const float curY = g.ldf(obj + 0xCC);
        ctx->f[0] = curY;
        if (setCC(ctx, FPU_C_EQ_S(y, curY)))
        {
            ret(ctx, obj + 0xBC);
            return;
        }
    }
    g.stf(obj + 0xBC, v);
    g.stf(obj + 0xC4, scaled);
    g.stf(obj + 0xC8, base);
    g.stf(obj + 0xCC, y);
    g.st32(obj + 0xD0, 0);
    g.stf(obj + 0xC0, base);
    ret(ctx, obj + 0xBC);
}
} // namespace fn_0011eef8

// ===== 0x11EFA8 StaticConstructors_11EFA8 (was 0011efa8_StaticConstructors_11EFA8.cpp) =====
// 0x11EFA8 StaticConstructors_11EFA8(): runs the static constructors of one source file: func_11E960 (0x11E960)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011efa8 {
PS2X_DECOMP(0x11EFA8, StaticConstructors_11EFA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11E960u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011efa8

// ===== 0x11EFC8 StaticDestructors_11EFC8 (was 0011efc8_StaticDestructors_11EFC8.cpp) =====
// 0x11EFC8 StaticDestructors_11EFC8(): runs the static destructors of one source file: func_11E960 (0x11E960)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011efc8 {
PS2X_DECOMP(0x11EFC8, StaticDestructors_11EFC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11E960u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011efc8

// ===== 0x11EFE8 FindTargets_11EFE8 (was 0011efe8_FindTargets_11EFE8.cpp) =====
// 0x11EFE8 FindTargets_11EFE8(obj, x): as FindTargets_13A648 with its lists in records: func_1285A8 (0x1285A8)(obj,
// x); the bytes +0x2D98..+0x2D9B are cleared; the records of func_1FC700 (0x1FC700)(&c, x, *0x6B45D0) give the two
// lists
// (kind 0: +0x2D90 = r + 8, kind 1: +0x2D94 = r + 8); then for each record r with r->+4 = 0 that func_1FC700(&cursor,
// x,
// *0x701A68) finds, whose name func_2018F0 (0x2018F0)(r + 8, &key, 0, &id) splits, the hook *(0x73108C +
// 0x24)(0x68B670,
// key) says no to and whose id is set: for both lists that func_1971A0 (0x1971A0)(list, id) finds it in (+0x2D9B = 1
// before the second), func_163568 (0x163568)(*0x338668, r + 8, +0x124 ? +0x118 : 0, obj + 0x2D98, 1) gives a target
// t,
// and t->+0x40 goes to +0x2D9C / +0x2DA0 when t and t->+0x660 are set
#include "ps2x_decomp.h"
namespace fn_0011efe8 {
PS2X_DECOMP(0x11EFE8, FindTargets_11EFE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const uint32_t first = frame.at(0), cursor = frame.at(0x10), key = frame.at(0x20), id = frame.at(0x24);
    call(rdram, ctx, runtime, 0x1285A8u, {obj, x});
    g.st8(obj + 0x2D98, 0);
    g.st8(obj + 0x2D9B, 0);
    g.st8(obj + 0x2D9A, 0);
    g.st8(obj + 0x2D99, 0);
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x6B45D0u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        const uint32_t r = g.ld32(first);
        if (g.ld32(r + 4) == 0)
            g.st32(obj + 0x2D90, r + 8);
        else if (g.ld32(r + 4) == 1)
            g.st32(obj + 0x2D94, r + 8);
        const uint32_t cur = g.ld32(first);
        g.st32(first, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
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
            if (call(rdram, ctx, runtime, hook, {0x68B670u, g.ld32(key)}) == 0 && g.ld32(id) != 0)
            {
                for (uint32_t k = 0; k < 2; ++k)
                {
                    if (k == 1)
                        g.st8(obj + 0x2D9B, 1);
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(obj + 0x2D90 + 4 * k), g.ld32(id)}) == 0)
                        continue;
                    const uint32_t finder = g.ld32(0x338668u);
                    const uint32_t user = g.ld32(obj + 0x124) != 0 ? g.ld32(obj + 0x118) : 0u;
                    const uint32_t t = call(rdram, ctx, runtime, 0x163568u, {finder, r + 8, user, obj + 0x2D98, 1});
                    if (t != 0 && g.ld32(t + 0x660) != 0)
                        g.st32(obj + 0x2D9C + 4 * k, g.ld32(t + 0x40));
                }
            }
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
} // namespace fn_0011efe8

// ===== 0x11F220 FileStatics_11F220 (was 0011f220_FileStatics_11F220.cpp) =====
// 0x11F220 FileStatics_11F220(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B45D0 = func_1FC9A8 (0x1FC9A8)(0x68BB40) and the
// pool
// at 0x6B45D8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68BB40, New11F2E0_11F298 (0x11F298), 0x2DC0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0011f220 {
PS2X_DECOMP(0x11F220, FileStatics_11F220, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B45D0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68BB40u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B45D8u, 0x68BB40u, 0x11F298u, 0x2DC0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B45D8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0011f220

// ===== 0x11F298 New11F2E0_11F298 (was 0011f298_New11F2E0_11F298.cpp) =====
// 0x11F298 New11F2E0_11F298(owner): allocates 0x2DC0 bytes (func_2023C0 (0x2023C0)(0x2DC0, 2)),
// constructs it with func_11F2E0 (0x11F2E0)(it, owner) and returns a pointer to its base part (+0x44), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0011f298 {
PS2X_DECOMP(0x11F298, New11F2E0_11F298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x2DC0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x11F2E0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x44u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0011f298

// ===== 0x11F2E0 Construct_11F2E0 (was 0011f2e0_Construct_11F2E0.cpp) =====
// 0x11F2E0 Construct_11F2E0(obj): a constructor: the base constructor func_127718 (0x127718)(obj), then the
// vtables +0x7C = 0x68B7F8, +0x88 = 0x68B6D8, +0xC4 = 0x68B698, +0x354 = 0x68B680, +0x74 = 0x68B818, +0x30 =
// 0x68BAD8, and +0x2D9C, +0x2DA0, +0x2DA4, +0x2D90, +0x2D94, +0x2DAC = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0011f2e0 {
PS2X_DECOMP(0x11F2E0, Construct_11F2E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x127718u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x7C, 0x68B7F8u);
    g.st32(o + 0x88, 0x68B6D8u);
    g.st32(o + 0xC4, 0x68B698u);
    g.st32(o + 0x354, 0x68B680u);
    g.st32(o + 0x74, 0x68B818u);
    g.st32(o + 0x30, 0x68BAD8u);
    g.st32(o + 0x2D9C, 0);
    g.st32(o + 0x2DA0, 0);
    g.st32(o + 0x2DA4, 0);
    g.st32(o + 0x2D90, 0);
    g.st32(o + 0x2D94, 0);
    g.st32(o + 0x2DAC, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0011f2e0

// ===== 0x11F368 Destroy_11F368 (was 0011f368_Destroy_11F368.cpp) =====
// 0x11F368 Destroy_11F368(obj, flags): a destructor: the vtables +0x7C = 0x68B7F8, +0x88 = 0x68B6D8, +0xC4 =
// 0x68B698, +0x354 = 0x68B680, +0x74 = 0x68B818, +0x30 = 0x68BAD8,
// the handle +0x2DAC released when set (func_164248 (0x164248)(*0x338668, it) when +0x2DB0 is set, else func_165AF8
// (0x165AF8)(*0x338668, it)) and cleared, then the base destructor func_127D80 (0x127D80)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0011f368 {
PS2X_DECOMP(0x11F368, Destroy_11F368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t h = g.ld32(obj + 0x2DAC);
    g.st32(obj + 0x7C, 0x68B7F8u);
    g.st32(obj + 0x88, 0x68B6D8u);
    g.st32(obj + 0xC4, 0x68B698u);
    g.st32(obj + 0x354, 0x68B680u);
    g.st32(obj + 0x74, 0x68B818u);
    g.st32(obj + 0x30, 0x68BAD8u);
    setReg(ctx, 6, 0x68B680u); // a2-t1 still hold vtables (and the handle) at the call, as in the game
    setReg(ctx, 7, 0x68B818u);
    setReg(ctx, 8, 0x68BAD8u);
    setReg(ctx, 9, h);
    if (h != 0)
    {
        const uint32_t fn = g.ld32(obj + 0x2DB0) != 0 ? 0x164248u : 0x165AF8u;
        call(rdram, ctx, runtime, fn, {g.ld32(0x338668u), h});
        g.st32(obj + 0x2DAC, 0);
    }
    call(rdram, ctx, runtime, 0x127D80u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0011f368

// ===== 0x11F420 Reset_11F420 (was 0011f420_Reset_11F420.cpp) =====
// 0x11F420 Reset_11F420(obj): func_12B1C8 (0x12B1C8)(obj), then when the float at +0xC1C is 0:
// func_11F658 (0x11F658)(obj, 1), with m = obj + 0x40 func_13BBC0 (0x13BBC0)(m, m->+0xC4, 0) and func_126EB8
// (0x126EB8)(m, 0), and func_1672B8 (0x1672B8)(obj->+0xEEC, 0) when that is set.
// PS2RECOMP-QUIRK: the compare with 0 follows IEEE rules as PS2Recomp's c.eq.s does (NaN never equal, denormals not
// 0); the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011f420 {
PS2X_DECOMP(0x11F420, Reset_11F420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x12B1C8u, {obj});
    const float v = g.ldf(obj + 0xC1C);
    ctx->f[1] = v;
    ctx->f[0] = 0.0f;
    if (!FPU_C_EQ_S(v, 0.0f))
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x11F658u, {obj, 1});
    const uint32_t m = obj + 0x40;
    call(rdram, ctx, runtime, 0x13BBC0u, {m, g.ld32(m + 0xC4), 0});
    call(rdram, ctx, runtime, 0x126EB8u, {m, 0});
    if (g.ld32(obj + 0xEEC) != 0)
        call(rdram, ctx, runtime, 0x1672B8u, {g.ld32(obj + 0xEEC), 0});
    retVoid(ctx);
}
} // namespace fn_0011f420

// ===== 0x11F4A8 ResetAndSetLimits_11F4A8 (was 0011f4a8_ResetAndSetLimits_11F4A8.cpp) =====
// 0x11F4A8 ResetAndSetLimits_11F4A8(obj): func_12BB30 (0x12BB30)(obj), func_11F658 (0x11F658)(obj, 0), then
// obj->+0x2DA8 = 0xFF and obj->+0x2DA4 = 1; returns 0xFF
#include "ps2x_decomp.h"
namespace fn_0011f4a8 {
PS2X_DECOMP(0x11F4A8, ResetAndSetLimits_11F4A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x12BB30u);
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x11F658u);
    setReg(ctx, 3, 1);
    g.st32(static_cast<uint32_t>(obj) + 0x2DA8, 0xFF);
    g.st32(static_cast<uint32_t>(obj) + 0x2DA4, 1);
    ret(ctx, 0xFF);
}
} // namespace fn_0011f4a8

// ===== 0x11F4E8 GetPart40Of (was 0011f4e8_GetPart40Of.cpp) =====
// 0x11F4E8 GetPart40Of(owner, part): GetPart40Matrix10 (0x13C3F8)(part ? part : 0x40, owner (the whole
// register), a2 and a3 as they came) (part - 0x40 + 0x40, as the game works it out); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011f4e8 {
PS2X_DECOMP(0x11F4E8, GetPart40Of, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t ownerWhole = reg64(ctx, 4), partWhole = reg64(ctx, 5);
    const uint32_t base = partWhole == 0 ? 0u : arg(ctx, 1) - 0x40u;
    setReg(ctx, 4, base + 0x40u);
    setReg64(ctx, 5, ownerWhole);
    call(rdram, ctx, runtime, 0x13C3F8u);
    retVoid(ctx);
}
} // namespace fn_0011f4e8

// ===== 0x11F518 SetIdentity_11F518 (was 0011f518_SetIdentity_11F518.cpp) =====
// 0x11F518 SetIdentity_11F518(unused, m): makes the 4x4 float matrix m the identity on its upper 3x4
// (1.0 on the diagonal at +0, +0x14, +0x28; 0 at +4, +8, +0x10, +0x18, +0x20, +0x24, +0x30, +0x34, +0x38) and sets
// bits
// 0x20003 in its flags word at +0xC
#include "ps2x_decomp.h"
namespace fn_0011f518 {
PS2X_DECOMP(0x11F518, SetIdentity_11F518, ps2x_decomp::Leaf)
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
} // namespace fn_0011f518

// ===== 0x11F570 CallOnOwner_11F570 (was 0011f570_CallOnOwner_11F570.cpp) =====
// 0x11F570 CallOnOwner_11F570(unused, member): func_11F658 (0x11F658)(member - 0x40, or 0 when member is
// 0, 1): from a pointer to the part at +0x40 back to its owner; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011f570 {
PS2X_DECOMP(0x11F570, CallOnOwner_11F570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t member = reg64(ctx, 5);
    setReg(ctx, 4, member != 0 ? static_cast<uint32_t>(member) - 0x40u : 0u);
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x11F658u);
    retVoid(ctx);
}
} // namespace fn_0011f570

// ===== 0x11F598 OnMessage_11F598 (was 0011f598_OnMessage_11F598.cpp) =====
// 0x11F598 OnMessage_11F598(obj, msg): func_1291D0 (0x1291D0)(obj, msg); for the message *0x6F8880 while
// +0x2DA4 is set: +0x2DA8 -= 2, and when it goes below 0 both are cleared and func_13BBC0 (0x13BBC0)(obj + 0x40,
// +0x104,
// 0) and func_1672B8 (0x1672B8)(+0xEEC, 0) run; then, with +0xEEC set, func_167328 (0x167328)(+0xEEC, f12 = +0x2DA8 /
// 256) and always func_1DD808 (0x1DD808)(+0x104, +0x2DA8), whose result it returns.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0011f598 {
PS2X_DECOMP(0x11F598, OnMessage_11F598, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1291D0u, {obj, msg});
    const uint32_t want = g.ld32(0x6F8880u);
    if (g.ld32(msg) != want)
    {
        ret(ctx, want);
        return;
    }
    if (g.ld32(obj + 0x2DA4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const int32_t left = static_cast<int32_t>(g.ld32(obj + 0x2DA8)) - 2;
    g.st32(obj + 0x2DA8, static_cast<uint32_t>(left));
    if (left < 0)
    {
        g.st32(obj + 0x2DA8, 0);
        g.st32(obj + 0x2DA4, 0);
        call(rdram, ctx, runtime, 0x13BBC0u, {obj + 0x40, g.ld32(obj + 0x104), 0});
        if (g.ld32(obj + 0xEEC) != 0)
            call(rdram, ctx, runtime, 0x1672B8u, {g.ld32(obj + 0xEEC), 0});
    }
    if (g.ld32(obj + 0xEEC) != 0)
    {
        ctx->f[0] = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(obj + 0x2DA8)));
        ctx->f[12] = FPU_MUL_S(ctx->f[0], asFloat(0x3B800000u)); // 1/256
        call(rdram, ctx, runtime, 0x167328u, {g.ld32(obj + 0xEEC)});
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1DD808u, {g.ld32(obj + 0x104), g.ld32(obj + 0x2DA8)})), retVoid(ctx));
}
} // namespace fn_0011f598

// ===== 0x11F658 StartSound_11F658 (was 0011f658_StartSound_11F658.cpp) =====
// 0x11F658 StartSound_11F658(obj, which): fills a request on the stack (method 0xA8 of the vtable at +0x74
// of the part at obj + 0x40, then the callbacks 0x11F4E8, 0x11F518 and, for which 0, 0x11F570; +0x1C = obj + 0x40);
// for which 1 the handle +0x2DAC is cleared first; starts the sound obj->+0x2D9C[which] with func_165AB8 (0x165AB8)
// (*0x338668, it, obj->+0x4C, request, 5 for which 1 else 0, 0) and, when the result's +0x20 is set, keeps its +0 in
// +0x2DAC and (which == 1) in +0x2DB0; returns which == 1
#include "ps2x_decomp.h"
namespace fn_0011f658 {
PS2X_DECOMP(0x11F658, StartSound_11F658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), which = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t part = obj + 0x40;
    const uint32_t vtable = g.ld32(obj + 0x74);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {part + delta, frame.at(0), part});
    g.st32(frame.at(0), 0x11F4E8u);
    g.st32(frame.at(4), 0x11F518u);
    const uint32_t sounds = g.ld32(0x338668u);
    if (which == 0)
        g.st32(frame.at(0xC), 0x11F570u);
    else
        g.st32(obj + 0x2DAC, 0);
    const uint32_t other = which ^ 1;
    g.st32(frame.at(0x1C), part);
    const uint32_t sound = g.ld32(obj + which * 4 + 0x2D9C);
    const uint32_t mode = other != 0 ? 0u : 5u;
    const uint32_t r = call(rdram, ctx, runtime, 0x165AB8u, {sounds, sound, g.ld32(obj + 0x4C), frame.at(0), mode, 0});
    if (g.ld32(r + 0x20) != 0)
    {
        g.st32(obj + 0x2DB0, other == 0 ? 1u : 0u);
        g.st32(obj + 0x2DAC, g.ld32(r));
    }
    ret(ctx, other == 0 ? 1u : 0u);
}
} // namespace fn_0011f658

// ===== 0x11F728 StaticConstructors_11F728 (was 0011f728_StaticConstructors_11F728.cpp) =====
// 0x11F728 StaticConstructors_11F728(): runs the static constructors of one source file: func_11F220 (0x11F220)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011f728 {
PS2X_DECOMP(0x11F728, StaticConstructors_11F728, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11F220u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011f728

// ===== 0x11F748 StaticDestructors_11F748 (was 0011f748_StaticDestructors_11F748.cpp) =====
// 0x11F748 StaticDestructors_11F748(): runs the static destructors of one source file: func_11F220 (0x11F220)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0011f748 {
PS2X_DECOMP(0x11F748, StaticDestructors_11F748, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x11F220u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0011f748

// ===== 0x11F768 ConstructCharacter_11F768 (was 0011f768_ConstructCharacter_11F768.cpp) =====
// 0x11F768 ConstructCharacter_11F768(ch, chunks): the constructor of a fighting character (the base under the
// player and the enemies). Base Construct_100000, the part at +0x310 (InitVtable68A2D0_10F140, later given the
// "rwID_AUDIOCUES" chunk: FindInChunks_1FE338, SetIfEmpty_10F1C8), the vtables 0x68C1C0 / 0x68C0A0 / 0x68C060 /
// 0x68C048 / 0x68C1E0; refs +0xBF0 / +0xBF8 cleared (ClearRef_1FEF98), the state fields set (most 0; 1 at +0xBD0,
// +0xBD4, +0xC8C, +0xCA4, +0xCDC, +0xD10, +0xDF0, +0xE5C, +0xE84, +0xF34; 1.0 at +0xCF8, +0xE08, +0xE24, +0xE80,
// +0xF5C, +0xF60; 100 at +0xBD8 / +0xBDC; -10 at +0xE18; -1 at +0xCA8; four {-1, -1.0, 0} at +0xF00; 16 at +0xF7C),
// the 10 slots at +0xF84 (Init10Slots_1063B8 with +0xC4) and the 23 state variable names at +0xD1C (8 apart:
// "CurrentHealth" .. "StruggleLost"). It listens (+0x38, Call1FECD8IfNot701A70_1FF260, 0x8000) to *0x6BF888,
// *0x6BF880, *0x6F86C8, *0x6F86D0, "FMASetState" (0x6BF948), "MsgGrabCancel", "MsgSetGrabSyncState" and the
// IGCInfo messages 0x6CBCF0 / 0x6CBCF8 / 0x6CBD00, names "PauseEnemies", "MsgGrabStarted", "MsgGrabFinished"
// (RefSetString_1FE690), takes a group (NewGroup_141060 into +0xF6C) and a free node for +0x44 (TakeFreeNode2
// _151360 in *0x3384FC), makes its 0x74-byte helper (_202160, Construct_165EF0 into +0xEAC; SetFloat54AtMost1
// _167328 1, SetPoint4C50_1672F0 (0.6, 0.6)) and clears +0x144C.., +0xE88 (0x20), +0x1460 (0x40), +0x14A0 (0x10).
// Returns ch.
#include "ps2x_decomp.h"
namespace fn_0011f768 {
PS2X_DECOMP(0x11F768, ConstructCharacter_11F768, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ch = arg(ctx, 0), chunks = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t listener = ch + 0x38;
    auto zero = [&](std::initializer_list<uint32_t> offsets) {
        for (uint32_t o : offsets)
            g.st32(ch + o, 0);
    };
    auto listen = [&](uint32_t id, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FF260u, {listener, id, type, 0x8000});
    };
    auto name = [&](uint32_t id, uint32_t text, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FE690u, {id, text, type});
    };

    g.st32(frame.at(0), chunks);
    call(rdram, ctx, runtime, 0x100000u, {ch});
    call(rdram, ctx, runtime, 0x10F140u, {ch + 0x310});
    g.st32(ch + 0x3C, 0x68C1C0u);
    g.st32(ch + 0x48, 0x68C0A0u);
    g.st32(ch + 0x84, 0x68C060u);
    g.st32(ch + 0x314, 0x68C048u);
    g.st32(ch + 0x34, 0x68C1E0u);
    zero({0xB4C, 0xB24, 0xB2C, 0xB6C, 0xB40, 0xB3C, 0xB48});
    call(rdram, ctx, runtime, 0x1FEF98u, {ch + 0xBF0});
    call(rdram, ctx, runtime, 0x1FEF98u, {ch + 0xBF8});
    for (uint32_t o = 0xD1C; o <= 0xDD0; o += 4)
        g.st32(ch + o, 0);
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st32(ch + 0xF00 + 12 * i, 0xFFFFFFFFu);
        g.stf(ch + 0xF04 + 12 * i, -1.0f);
        g.st32(ch + 0xF08 + 12 * i, 0);
    }
    g.st32(ch + 0xF78, 0);
    g.st32(ch + 0xF7C, 0x10);
    call(rdram, ctx, runtime, 0x1063B8u, {ch + 0xF84, g.ld32(ch + 0xC4)});
    g.st32(frame.at(0xC), ch + 0x44);
    g.st32(frame.at(8), ch + 0x1460);
    g.st32(frame.at(4), ch + 0x14A0);

    // the state
    zero({0xC70, 0xC78, 0xF54, 0xF58, 0xCC4, 0xCC8, 0xCC0, 0xCF4, 0xCF8});
    g.stf(ch + 0xCF8, 1.0f);
    zero({0xCF0, 0xD04, 0xD08, 0xD00, 0xBB8, 0xCE4, 0xCE8, 0xCE0, 0xE34, 0xE38, 0xE30, 0xE44, 0xE48, 0xE40, 0xC64,
          0xC68, 0xC60, 0xEC8, 0xECC, 0xED0, 0xC7C, 0xC90, 0xC98, 0xC80, 0xC84, 0xC88, 0xE50, 0xE54, 0xE58, 0xE64,
          0xC94, 0xCD8, 0xE20, 0xE1C, 0xE14, 0xC54, 0xC58, 0xC50, 0xDEC, 0xC00, 0xD18, 0xCD4, 0xC9C, 0xE60, 0xCB4,
          0xCB8, 0xCB0, 0xCD0, 0xBE0, 0xBE4, 0xBE8, 0xBEC, 0xBC4, 0xBC0, 0x14B4, 0xF64, 0xF68});
    for (uint32_t o : {0xBD0u, 0xE84u, 0xD10u, 0xBD4u, 0xE5Cu, 0xC8Cu, 0xDF0u, 0xCDCu})
        g.st32(ch + o, 1);
    for (uint32_t o : {0xE80u, 0xE24u, 0xF5Cu, 0xF60u})
        g.stf(ch + o, 1.0f);
    g.stf(ch + 0xE18, -10.0f);
    g.stf(ch + 0xBDC, 100.0f);
    g.stf(ch + 0xBD8, 100.0f);
    g.st32(ch + 0xCA8, 0xFFFFFFFFu);

    // t0-t3 are left pointing at state fields by the game
    setReg(ctx, 8, ch + 0xCC0);
    setReg(ctx, 9, ch + 0xCF0);
    setReg(ctx, 10, ch + 0xD00);
    setReg(ctx, 11, ch + 0xCE0);
    listen(0x6BF888u, 0);
    listen(0x6BF880u, 0);
    listen(0x6F86C8u, 0);
    listen(0x6F86D0u, 0);
    name(0x6BF948u, 0x68BBC0u, 0x68BBD0u); // "FMASetState", "RwChar*"
    listen(0x6BF948u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {ch + 0xE88, 0, 0x20}); // memset

    zero({0xEA8, 0xE10, 0xE04, 0xE08, 0xE00});
    g.st32(ch + 0xF34, 1);
    const float none = g.ldf(ch + 0xE00); // 0
    g.stf(ch + 0xE08, 1.0f);
    g.st32(ch + 0xCA4, 1);
    for (uint32_t o : {0xF48u, 0xF44u, 0xF40u})
        g.stf(ch + o, none);
    zero({0xEB8, 0xEBC, 0xEC0, 0xEC4, 0xF6C, 0xBBC, 0xF80, 0xF30, 0xF50});
    const uint32_t cues = call(rdram, ctx, runtime, 0x1FE338u, {g.ld32(frame.at(0)), 0x68BBD8u}); // "rwID_AUDIOCUES"
    call(rdram, ctx, runtime, 0x10F1C8u, {ch + 0x310, cues});

    // the state variable names ("CurrentHealth" .. "StruggleLost")
    static const uint32_t kVariables[23] = {
        0x68BBE8u, 0x68BBF8u, 0x68BC08u, 0x68BC18u, 0x68BC28u, 0x68BC38u, 0x68BC50u, 0x68BC60u,
        0x68BC70u, 0x68BC80u, 0x68BC90u, 0x68BCA0u, 0x68BCB0u, 0x68BCC0u, 0x68BCD0u, 0x68BCD8u,
        0x68BCE8u, 0x68BD08u, 0x68BD28u, 0x68BD38u, 0x68BD48u, 0x68BD58u, 0x68BD68u};
    for (uint32_t i = 0; i < 23; ++i)
        g.st32(ch + 0xD1C + 8 * i, kVariables[i]);
    g.stf(ch + 0xD14, none);
    for (uint32_t o : {0xEF8u, 0xEF4u, 0xEF0u, 0xEFCu})
        g.stf(ch + o, none);
    zero({0xCA0, 0xDDC, 0xDE0, 0xDE4, 0xDE8, 0xF70});
    g.stf(ch + 0xEB4, none);
    zero({0xF74, 0xEAC, 0xBC8});
    name(0x6B45F8u, 0x68BD78u, 0);          // "PauseEnemies"
    name(0x6B4600u, 0x68BD88u, 0x68BD98u);  // "MsgGrabStarted", "CEnemyBehaviour*"
    name(0x6B4608u, 0x68BDB0u, 0);          // "MsgGrabFinished"
    name(0x6B4610u, 0x68BDC0u, 0x68BDD0u);  // "MsgGrabCancel", "CCharacterBehaviour*"
    listen(0x6B4610u, 0);
    name(0x6B4618u, 0x68BDE8u, 0x68BE00u);  // "MsgSetGrabSyncState", "RwInt32"
    listen(0x6B4618u, 0);
    g.st32(ch + 0xF6C, call(rdram, ctx, runtime, 0x141060u, {g.ld32(ch + 0xC4)}));
    listen(0x6CBCF0u, 0x68BE08u); // "IGCInfo*"
    listen(0x6CBCF8u, 0x68BE08u);
    listen(0x6CBD00u, 0);
    call(rdram, ctx, runtime, 0x151360u, {g.ld32(0x3384FCu), g.ld32(frame.at(0xC))});

    // the helper
    const uint32_t memory = call(rdram, ctx, runtime, 0x202160u, {0x74});
    const uint32_t helper = call(rdram, ctx, runtime, 0x165EF0u, {memory, g.ld32(frame.at(0)), g.ld32(ch + 0xC4)});
    g.st32(ch + 0xEAC, helper);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x167328u, {helper});
    ctx->f[12] = asFloat(0x3F19999Au); // 0.6
    ctx->f[13] = ctx->f[12];
    call(rdram, ctx, runtime, 0x1672F0u, {g.ld32(ch + 0xEAC)});
    zero({0x144C, 0x1450, 0x1454, 0x1458, 0x145C, 0x14B0});
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(frame.at(8)), 0, 0x40});
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(frame.at(4)), 0, 0x10});
    setReg(ctx, 2, ch);
    retVoid(ctx);
}
} // namespace fn_0011f768

// ===== 0x11FF30 Destruct_11FF30 (was 0011ff30_Destruct_11FF30.cpp) =====
// 0x11FF30 Destruct_11FF30(obj, flags): the destructor. Puts back the class's vtables (+0x3C 0x68C1C0, +0x48
// 0x68C0A0, +0x84 0x68C060, +0x314 0x68C048, +0x34 0x68C1E0), unhooks +0x44 (ReleaseNode2894_1513F8 (0x1513F8) on the
// list
// at 0x3384FC), frees +0xF6C (Destroy_140F40 (0x140F40)), +0xF70 and +0xF74 (OperatorDelete_2022E0 (0x2022E0)),
// clears
// the shared references at 0x6B45F8 / 0x6B4600 / 0x6B4610 / 0x6B4618 / 0x6BF948 and its own at +0xBF0 / +0xBF8
// (ClearRef_1FEB08 (0x1FEB08)) and drops the message ids it listens to from its set +0x38 (ReleaseRef_1FEC30
// (0x1FEC30)),
// lets go of the blend table +0xC70 (SetHeld_125BE0 (0x125BE0), Free_104320 (0x104320)), Release_125CE0 (0x125CE0),
// frees
// +0xEAC (Destroy_167018 (0x167018)), CallIfBit0_106478 (0x106478)(+0xF84, 2), destroys the four slots +0xF00 ..
// +0xF2C
// from the last (Destroy_150158 (0x150158), each marked 0xDEADFACE), then the members (DeletingDtor_1FEFB0
// (0x1FEFB0),
// Destruct_19FD90 (0x19FD90), Destroy_10F158 (0x10F158)) and the base (Destruct_100340 (0x100340)(obj, flags)).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0011ff30 {
PS2X_DECOMP(0x11FF30, Destruct_11FF30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    g.st32(obj + 0x3C, 0x68C1C0u);
    g.st32(obj + 0x48, 0x68C0A0u);
    g.st32(obj + 0x84, 0x68C060u);
    g.st32(obj + 0x314, 0x68C048u);
    g.st32(obj + 0x34, 0x68C1E0u);
    // a2 / a3 / t0: the vtable addresses, still in their registers
    setReg(ctx, 6, 0x68C060u);
    setReg(ctx, 7, 0x68C048u);
    setReg(ctx, 8, 0x68C1E0u);
    call(rdram, ctx, runtime, 0x1513F8u, {g.ld32(0x3384FCu), obj + 0x44});
    if (g.ld32(obj + 0xF6C) != 0)
    {
        call(rdram, ctx, runtime, 0x140F40u, {g.ld32(obj + 0xF6C), 3});
        g.st32(obj + 0xF6C, 0);
    }
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xF70)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xF74)});
    const uint32_t ids = obj + 0x38;
    auto clearRef = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FEB08u, {ref}); };
    auto release = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FEC30u, {ids, id}); };
    clearRef(0x6B45F8u);
    clearRef(0x6B4600u);
    release(0x6B4610u);
    clearRef(0x6B4610u);
    release(0x6B4618u);
    clearRef(0x6B4618u);
    release(0x6F8880u);
    release(0x6BF880u);
    release(0x6BF888u);
    release(0x6BF948u);
    clearRef(obj + 0xBF0);
    clearRef(obj + 0xBF8);
    clearRef(0x6BF948u);
    release(0x6F86C8u);
    release(0x6F86D0u);
    if (g.ld32(obj + 0xC70) != 0)
    {
        call(rdram, ctx, runtime, 0x125BE0u, {obj, 0});
        if (g.ld32(obj + 0xC70) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(obj + 0xC70), 3});
        g.st32(obj + 0xC70, 0);
    }
    release(0x6CBCF0u);
    release(0x6CBCF8u);
    release(0x6CBD00u);
    call(rdram, ctx, runtime, 0x125CE0u, {obj});
    if (g.ld32(obj + 0xEAC) != 0)
    {
        call(rdram, ctx, runtime, 0x167018u, {g.ld32(obj + 0xEAC), 3});
        g.st32(obj + 0xEAC, 0);
    }
    call(rdram, ctx, runtime, 0x106478u, {obj + 0xF84, 2});
    for (uint32_t slot = obj + 0xF30; slot != obj + 0xF00;)
    {
        slot -= 0xC;
        const uint32_t item = g.ld32(slot + 8);
        setReg(ctx, 4, item);
        if (item != 0)
            call(rdram, ctx, runtime, 0x150158u, {item, 3});
        g.st32(slot + 8, 0xDEADFACEu);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xBF8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xBF0, 2});
    call(rdram, ctx, runtime, 0x19FD90u, {obj + 0x320, 2});
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x310, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x100340u, {obj, flags})), retVoid(ctx));
}
} // namespace fn_0011ff30

// ===== 0x120200 ReadCharacterBase_120200 (was 00120200_ReadCharacterBase_120200.cpp) =====
// 0x120200 ReadCharacterBase_120200(character, x): the base settings reader of a character, after ReadRecords_1004C8.
// Under the key
// *0x701A68: each record of kind 1 is a matrix (+8, 64 bytes) made orthonormal (func_24B6F0) and given to the method
// +0x38; each of kind 0 names a part: a blend table is loaded for it (LoadBlendTable_120B98, when *0x338BC4's +0x5B0
// is set and +0xC70 is not), and unless AddEntry_1064A0 takes it into +0xF84, ParseCommand_125C50 may make it an
// attachment: for each entry of the list +0x320 (Entry98_1A05E8, its name +0x30 found by FindEntry60ByName_101BA0)
// and each of its sub-entries (FindSubName98_1A04C8), with the three records its names give
// (FindRecordByName_125AD0),
// a new attachment object (func_2023C0 0xB0 bytes, InitObject1500B0) at +0xF00 + 12 * n gets the sub-entry's
// values; up to four (entry, records) are kept on the stack and their records removed afterwards (RemovePairFromSlot
// _102890 / RemoveRecord60Item_1034B0). Under *0x6B4660 the kinds set flags and values (+0xC74.., +0xD18, +0xDD8,
// +0xE14.., names by FindEntry38ByName_10F398, func_1FF380 with type "CCharacterBehavi..." at 0x68BDD0). Then
// MakeShadow_120E10 unless +0xC00,
// and kind 7 under *0x6BEE88 gives +0xD14. Returns the last record walk's cursor (0 for none).
#include "ps2x_decomp.h"
namespace fn_00120200 {
PS2X_DECOMP(0x120200, ReadCharacterBase_120200, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x220);
    const uint32_t cursor = frame.at(0), matrix = frame.at(0x10), made = frame.at(0x50);
    const uint32_t table = frame.at(0x10), entry = frame.at(0x90), entryName = frame.at(0xC0);
    const uint32_t list = obj + 0x320;
    g.st32(frame.at(0x130), x);
    // the records func_1FC700 finds under a key, one by one (func_1FC320 to the next)
    auto walk = [&](uint32_t key, auto &&body) {
        call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, key});
        uint32_t v0 = g.ld32(g.ld32(cursor));
        while (g.ld32(g.ld32(cursor)) != 0)
        {
            body(g.ld32(cursor));
            const uint32_t r = g.ld32(cursor);
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
            v0 = g.ld32(cursor);
        }
        return v0;
    };
    auto isSet = [&](uint32_t r) { return g.ld32(r + 8) != 0 ? 1u : 0u; };

    call(rdram, ctx, runtime, 0x1004C8u, {obj, x});

    // kind 1: a matrix, made orthonormal, for the method +0x38
    walk(g.ld32(0x701A68u), [&](uint32_t r) {
        if (g.ld32(r + 4) != 1)
            return;
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.stu64(matrix + o, g.ldu64(r + 8 + o));
        setReg64(ctx, 7, g.ldu64(r + 0x38));
        setReg64(ctx, 8, g.ldu64(r + 0x40));
        call(rdram, ctx, runtime, 0x24B6F0u, {made, matrix});
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
        const uint32_t fn = g.ld32(vtable + 0x3C);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {obj + delta, made});
    });

    // kind 0: a part's name
    walk(g.ld32(0x701A68u), [&](uint32_t r) {
        if (g.ld32(r + 4) != 0)
            return;
        const uint32_t name = r + 8;
        if (g.ld32(g.ld32(0x338BC4u) + 0x5B0) != 0 && g.ld32(obj + 0xC70) == 0)
            call(rdram, ctx, runtime, 0x120B98u, {obj, name});
        if (call(rdram, ctx, runtime, 0x1064A0u, {obj + 0xF84, name}) != 0)
            return;
        if (call(rdram, ctx, runtime, 0x125C50u, {obj, name}) == 0)
            return;

        // the attachments: up to four (entry, record, record, record) kept in the table (+0 = entry, -1 for free)
        g.st32(frame.at(0x148), table);
        g.st32(frame.at(0x14C), list);
        uint32_t attached = 0;
        for (int row = 3; row >= 0; --row)
            g.st32(table + 0x10 * row, 0xFFFFFFFFu);
        g.st32(frame.at(0x134), g.ld32(g.ld32(list + 0x804)));
        auto count = [&] { return static_cast<int32_t>(g.ld32(frame.at(0x134))); };
        for (int32_t i = 0; i < count(); i = static_cast<int32_t>(g.ld32(frame.at(0x140))))
        {
            const uint32_t from = call(rdram, ctx, runtime, 0x1A05E8u, {list, static_cast<uint32_t>(i)});
            g.st32(frame.at(0x140), static_cast<uint32_t>(i + 1));
            for (uint32_t o = 0; o < 0x98; o += 8)
                g.stu64(entry + o, g.ldu64(from + o));
            g.st32(frame.at(0x138), 1);
            uint32_t sub = call(rdram, ctx, runtime, 0x1A04C8u, {list, 0, 0, static_cast<uint32_t>(i)});
            const uint32_t id = call(rdram, ctx, runtime, 0x101BA0u, {obj, entryName});
            if (id == 0xFFFFFFFFu || sub == 0)
                continue;
            do
            {
                g.st32(frame.at(0x144), g.ld32(frame.at(0x138)) + 1);
                const uint32_t first = call(rdram, ctx, runtime, 0x125AD0u, {obj, sub, id});
                const uint32_t second = call(rdram, ctx, runtime, 0x125AD0u, {obj, sub + 0x20, id});
                const uint32_t third = call(rdram, ctx, runtime, 0x125AD0u, {obj, sub + 0x40, id});
                if (first != 0xFFFF && second != 0xFFFF)
                {
                    g.st32(frame.at(0x13C), 0);
                    const uint32_t slot = obj + 0xF00 + 12 * attached;
                    const uint32_t block = call(rdram, ctx, runtime, 0x2023C0u, {0xB0, 2});
                    g.st32(slot + 8, call(rdram, ctx, runtime, 0x1500B0u, {block}));
                    call(rdram, ctx, runtime, 0x1A0630u, {list, slot, static_cast<uint32_t>(i)});
                    g.st32(obj + 0xF50, g.ld32(obj + 0xF50) + 1);
                    const uint32_t word = call(rdram, ctx, runtime, 0x103448u, {obj, second, id});
                    if (third != 0xFFFF)
                        g.st32(frame.at(0x13C), call(rdram, ctx, runtime, 0x103448u, {obj, third, id}));
                    attached = (attached + 1) & 0xFF;
                    // kept in the table: stop at this entry, or take the first free row
                    if (id != g.ld32(table))
                        for (uint32_t row = table; row < table + 0x40; row += 0x10)
                        {
                            if (g.ld32(row) == 0xFFFFFFFFu)
                            {
                                g.st32(row, id);
                                g.st32(row + 0xC, third);
                                g.st32(row + 8, second);
                                g.st32(row + 4, first);
                                break;
                            }
                            if (row + 0x10 < table + 0x40 && g.ld32(row + 0x10) == id)
                                break;
                        }
                    g.st32(slot, first);
                    const uint32_t att = g.ld32(slot + 8);
                    g.st32(slot + 4, g.ld32(sub + 0xA0));
                    g.st32(att, word);
                    g.st32(att + 4, g.ld32(frame.at(0x13C)));
                    const uint32_t copies[][2] = {{0xA8, 0x3C}, {0xB0, 0x44}, {0xB4, 0x48}, {0xA4, 0x38}, {0xAC, 0x4C},
                                                  {0xB8, 0x50}, {0xC8, 0x60}, {0xBC, 0x54}, {0xC0, 0x58}, {0xC4, 0x34}};
                    for (const auto &c : copies)
                        g.st32(att + c[1], g.ld32(sub + c[0]));
                    g.st32(att + 0x74, g.ld16(sub + 0xCC));
                    g.st32(att + 0x94, (g.ld32(sub + 0xCC) & 0xFFFF0000u) != 0 ? 1u : 0u);
                    g.st32(att + 0x64, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, sub + 0x60}));
                    g.st32(att + 0x68, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, sub + 0x80}));
                    const uint32_t bits = g.ld32(sub + 0xD8);
                    g.st32(att + 0x98, bits & 1);
                    g.st32(att + 0x9C, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(sub + 0xD8)) >> 1) & 1);
                    g.st32(att + 0xA0, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(sub + 0xD8)) >> 2) & 1);
                }
                const uint32_t index = g.ld32(frame.at(0x138));
                g.st32(frame.at(0x138), g.ld32(frame.at(0x144)));
                sub = call(rdram, ctx, runtime, 0x1A04C8u, {list, 0, index, static_cast<uint32_t>(i)});
            } while (sub != 0);
        }

        // the kept records go again
        for (uint32_t row = table; row < table + 0x40; row += 0x10)
        {
            const uint32_t id = g.ld32(row);
            if (id == 0xFFFFFFFFu)
                continue;
            const uint32_t second = g.ld32(row + 8);
            if (second != 0xFFFF && second != g.ld32(row + 4))
            {
                if (g.ld32(row + 0xC) != 0xFFFF)
                    call(rdram, ctx, runtime, 0x102890u, {obj, second, g.ld32(row + 0xC), id});
                else
                    call(rdram, ctx, runtime, 0x1034B0u, {obj, second, id});
            }
            else if (g.ld32(row + 0xC) != 0xFFFF)
                call(rdram, ctx, runtime, 0x1034B0u, {obj, g.ld32(row + 0xC), g.ld32(row)});
        }
    });

    // flags and values
    walk(g.ld32(0x6B4660u), [&](uint32_t r) {
        switch (g.ld32(r + 4))
        {
        case 0: g.st32(obj + 0xE14, g.ld32(r + 8)); break;
        case 1: g.st32(obj + 0xC9C, g.ld32(r + 8) == 0 ? 1u : 0u); break;
        case 2: g.st32(obj + 0xE84, isSet(r)); break;
        case 4: g.st32(obj + 0xD18, g.ld32(r + 8)); break;
        case 5: g.st32(obj + 0xC74, isSet(r)); break;
        case 6: g.st32(obj + 0xC78, isSet(r)); break;
        case 8:
            g.st32(obj + 0xBD8, g.ld32(r + 8));
            if (g.ld32(obj + 0x44) == 2)
                g.st32(obj + 0xBDC, g.ld32(r + 8));
            break;
        case 9: g.st32(obj + 0xEB8, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8})); break;
        case 0xA: g.st32(obj + 0xEBC, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8})); break;
        case 0xB: g.st32(obj + 0xEC0, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8})); break;
        case 0xC: g.st32(obj + 0xEC4, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x310, r + 8})); break;
        case 0xD: g.st32(obj + 0xC90, isSet(r)); break;
        case 0xE: g.st32(obj + 0xE24, g.ld32(r + 8)); break;
        case 0xF: g.st32(obj + 0xCA4, g.ld32(r + 8)); break;
        case 0x10: g.st32(obj + 0xDD8, g.ld32(r + 8)); break;
        case 0x11: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xBF0, r + 8, 0x68BDD0u}); break;
        case 0x12: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xBF8, r + 8, 0x68BDD0u}); break;
        case 0x13: g.st32(obj + 0xC98, isSet(r)); break;
        case 0x14:
            if (g.ld32(obj + 0xF6C) != 0)
                call(rdram, ctx, runtime, 0x1411D0u, {g.ld32(obj + 0xF6C), isSet(r)});
            break;
        case 0x15:
            if (g.ld32(obj + 0xEAC) != 0)
            {
                ctx->f[12] = g.ldf(r + 8);
                ctx->f[13] = ctx->f[12];
                call(rdram, ctx, runtime, 0x1672F0u, {g.ld32(obj + 0xEAC)});
            }
            break;
        default:
            break;
        }
    });
    if (g.ld32(obj + 0xC00) == 0)
        call(rdram, ctx, runtime, 0x120E10u, {obj, x});

    // kind 7: +0xD14
    ret(ctx, walk(g.ld32(0x6BEE88u), [&](uint32_t r) {
        if (g.ld32(r + 4) == 7)
            g.st32(obj + 0xD14, g.ld32(r + 8));
    }));
}
} // namespace fn_00120200

// ===== 0x120B98 LoadBlendTable_120B98 (was 00120b98_LoadBlendTable_120B98.cpp) =====
// 0x120B98 LoadBlendTable_120B98(obj, name): finds the resource (FindByKey16_2018F0 (0x2018F0)(name, &kind, 0,
// &extra)); when its kind is the string at 0x68BE20 (strcmp_31287C (0x31287C)), builds the blend table +0xC70
// (func_2023C0 (0x2023C0)(0x2C, 2), ClearSix_RetObj_105568 (0x105568)) from its rows (+0x18: count, then rows of 0x20
// bytes:
// two animation names, a group key, two floats, the rest). The groups are runs of rows with the same key; the table
// gets
// their number (InitTable_105588 (0x105588)(table, groups, frame + 0x10, obj), +0xEC kept on the stack) and, for each
// group, its size (SetBuffer_1055F0 (0x1055F0)) and one item per row (AddItem_105650 (0x105650)(table, &anims[from],
// &anims[to], row + 0x14, from, the answers of methods 0x1E8 / 0x1F0 of the vtable +0x34) with the row's two floats;
// the
// animations are found by name (CallFindIndex16_101A20 (0x101A20)), a missing from being 0 and a missing to 1), then
// AdvanceField10By12_105820 (0x105820). Ends with ClearFields28And10_105838 (0x105838)(table), whose answer it
// returns.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00120b98 {
PS2X_DECOMP(0x120B98, LoadBlendTable_120B98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t kind = frame.at(0), anims = frame.at(8), answer1 = frame.at(0xC), answer2 = frame.at(0x10);
    const uint32_t groupAt = frame.at(0x14);
    const uint32_t res = call(rdram, ctx, runtime, 0x2018F0u, {name, kind, 0, frame.at(4)});
    if (res == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t differs = call(rdram, ctx, runtime, 0x31287Cu, {0x68BE20u, g.ld32(kind)});
    if (differs != 0)
    {
        ret(ctx, differs);
        return;
    }
    const uint32_t rows = g.ld32(res + 0x18);
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x2C, 2});
    g.st32(obj + 0xC70, call(rdram, ctx, runtime, 0x105568u, {mem}));
    // the groups: runs of rows with the same key (+8)
    uint32_t groups = 0;
    {
        const int32_t n = static_cast<int32_t>(g.ld32(rows));
        uint32_t last = 0xFFFFFFFFu;
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t key = g.ld32(g.ld32(rows + 4) + 8 + 0x20 * i);
            if (key != last)
            {
                last = key;
                ++groups;
            }
        }
    }
    g.st32(anims, g.ld32(obj + 0xEC));
    call(rdram, ctx, runtime, 0x105588u, {g.ld32(obj + 0xC70), groups, g.ld32(obj + 0x40) + 0x10, obj});
    const uint32_t vtableA = g.ld32(obj + 0x34);
    const int32_t deltaA = static_cast<int16_t>(g.ld16(vtableA + 0x1E8));
    const uint32_t methodA = g.ld32(vtableA + 0x1EC);
    setReg(ctx, 3, vtableA);
    setReg(ctx, 2, methodA);
    call(rdram, ctx, runtime, methodA, {obj + deltaA});
    g.st32(answer1, reg(ctx, 2));
    const uint32_t vtableB = g.ld32(obj + 0x34);
    const int32_t deltaB = static_cast<int16_t>(g.ld16(vtableB + 0x1F0));
    const uint32_t methodB = g.ld32(vtableB + 0x1F4);
    setReg(ctx, 3, vtableB);
    setReg(ctx, 2, methodB);
    call(rdram, ctx, runtime, methodB, {obj + deltaB});
    g.st32(answer2, reg(ctx, 2));
    int32_t row = 0; // the next row
    for (uint32_t group = 0; group < groups;)
    {
        g.st32(groupAt, ++group);
        const uint32_t base = g.ld32(rows + 4);
        const int32_t n = static_cast<int32_t>(g.ld32(rows));
        const uint32_t key = g.ld32(base + 0x20 * row + 8);
        int32_t end = row;
        if (row < n)
        {
            end = row + 1;
            while (end < n && g.ld32(base + 0x20 * end + 8) == key)
                ++end;
        }
        const int32_t size = end - row;
        setReg(ctx, 6, key);
        setReg(ctx, 7, static_cast<uint32_t>(n));
        call(rdram, ctx, runtime, 0x1055F0u, {g.ld32(obj + 0xC70), static_cast<uint32_t>(size)});
        for (int32_t k = 0; k < size; ++k, ++row)
        {
            const int32_t from = static_cast<int32_t>(
                call(rdram, ctx, runtime, 0x101A20u, {obj, g.ld32(g.ld32(rows + 4) + 0x20 * row)}));
            const int32_t to = static_cast<int32_t>(
                call(rdram, ctx, runtime, 0x101A20u, {obj, g.ld32(g.ld32(rows + 4) + 0x20 * row + 4)}));
            const uint32_t fromIndex = from >= 0 ? static_cast<uint32_t>(from) : 0u;
            const uint32_t toIndex = to >= 0 ? static_cast<uint32_t>(to) : 1u;
            const uint32_t r = g.ld32(rows + 4) + 0x20 * row;
            const uint32_t list = g.ld32(g.ld32(anims) + 8);
            ctx->f[12] = g.ldf(r + 0xC);
            ctx->f[13] = g.ldf(r + 0x10);
            call(rdram, ctx, runtime, 0x105650u,
                 {g.ld32(obj + 0xC70), list + (fromIndex << 6), list + (toIndex << 6), r + 0x14, fromIndex,
                  g.ld32(answer1), g.ld32(answer2)});
        }
        call(rdram, ctx, runtime, 0x105820u, {g.ld32(obj + 0xC70)});
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x105838u, {g.ld32(obj + 0xC70)})), retVoid(ctx));
}
} // namespace fn_00120b98

// ===== 0x120E10 MakeShadow_120E10 (was 00120e10_MakeShadow_120E10.cpp) =====
// 0x120E10 MakeShadow_120E10(obj, x): when +0xE84 is set and there is no shadow yet (+0xC9C): +0xC00 = s =
// func_146F80 (0x146F80)(func_2023C0 (0x2023C0)(100, 2), x) with s->+0x5C = obj->+0x40 + 0x10 and s->+0x50 = obj +
// 0x44; the 64 bytes at obj->+0x40 + 0x10 are copied to +0xC10, which s->+0x54->+0x10->+8 then points at;
// func_2ABC18 (0x2ABC18)(s->+0x54, 0) twice; the 12 bytes at q + 0x30 (or at address 0x30 when q->+0x5C->+0x40 has
// bit 2, as the game has it) go to +0xEF0 and q->+0x4C to +0xEFC, for q = s->+0x54->+0x10->+0; returns q
#include "ps2x_decomp.h"
namespace fn_00120e10 {
PS2X_DECOMP(0x120E10, MakeShadow_120E10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    setReg(ctx, 2, g.ld32(obj + 0xE84));
    if (g.ld32(obj + 0xE84) == 0)
    {
        retVoid(ctx);
        return;
    }
    if (g.ld32(obj + 0xC9C) != 0)
    {
        ret(ctx, g.ld32(obj + 0xC9C));
        return;
    }
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x64, 2});
    const uint32_t shadow = call(rdram, ctx, runtime, 0x146F80u, {mem, x});
    g.st32(obj + 0xC00, shadow);
    g.st32(shadow + 0x5C, g.ld32(obj + 0x40) + 0x10);
    g.st32(g.ld32(obj + 0xC00) + 0x50, obj + 0x44);
    const uint32_t from = g.ld32(obj + 0x40) + 0x10;
    g.stu64(obj + 0xC10 + 0x0, g.ldu64(from + 0x0));
    g.stu64(obj + 0xC10 + 0x8, g.ldu64(from + 0x8));
    g.stu64(obj + 0xC10 + 0x10, g.ldu64(from + 0x10));
    g.stu64(obj + 0xC10 + 0x18, g.ldu64(from + 0x18));
    g.stu64(obj + 0xC10 + 0x20, g.ldu64(from + 0x20));
    g.stu64(obj + 0xC10 + 0x28, g.ldu64(from + 0x28));
    g.stu64(obj + 0xC10 + 0x30, g.ldu64(from + 0x30));
    g.stu64(obj + 0xC10 + 0x38, g.ldu64(from + 0x38));
    g.st32(g.ld32(g.ld32(g.ld32(obj + 0xC00) + 0x54) + 0x10) + 8, obj + 0xC10);
    setReg(ctx, 6, obj + 0xC10);
    setReg64(ctx, 7, g.ldu64(from + 0x30)); // a3 and t0 still hold the last two words copied
    setReg64(ctx, 8, g.ldu64(from + 0x38));
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0xC00) + 0x54), 0});
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(obj + 0xC00) + 0x54), 0});
    const uint32_t q = g.ld32(g.ld32(g.ld32(g.ld32(obj + 0xC00) + 0x54) + 0x10));
    const uint32_t src = (g.ld32(g.ld32(q + 0x5C) + 0x40) & 2) != 0 ? 0x30u : q + 0x30;
    g.stu64(obj + 0xEF0, g.ldu64(src));
    g.st32(obj + 0xEF8, g.ld32(src + 8));
    const uint32_t q2 = g.ld32(g.ld32(g.ld32(g.ld32(obj + 0xC00) + 0x54) + 0x10));
    ctx->f[0] = g.ldf(q2 + 0x4C);
    g.stf(obj + 0xEFC, ctx->f[0]);
    ret(ctx, q2);
}
} // namespace fn_00120e10

// ===== 0x120F98 OnMessage_120F98 (was 00120f98_OnMessage_120F98.cpp) =====
// 0x120F98 OnMessage_120F98(obj, msg): the player's message handler; msg = {id, data}. After HandleMessage_101908
// (0x101908): 0x6F8880 calls the vtable (+0x34) slot 0x228 method with data +8; 0x6F8888 (while +0xC70 is set) calls
// CallIfReady_125EB8 (0x125EB8); 0x6F86C8 / 0x6F86D0 call slots 0x1D8 / 0x1D0; 0x6BF880 steps (NextStep_1269C0
// (0x1269C0) unless +0xF54) and, with +0xE4 and without +0xC70, loads the blend tables of the records +0x218 names
// (InitPair_1FC320_1FC700 (0x1FC700), LoadBlendTable_120B98 (0x120B98) for each record with +4 = 0,
// SkipToNextChunk_1FC320
// (0x1FC320)); 0x6BF948 (while alive, +0xBDC > 0) passes data to slot 0xB0; 0x6B4610 for data 0 or obj sets +0xC94 =
// 0,
// +0xDE0 = 1; 0x6B4618 sets +0xDD4 = data. IGCStart (0x6CBCF0) plays the cutscene motion data +0 names
// (SelectByName_106820 (0x106820), FindByName_101C50 (0x101C50); slot 0xB0 with the name at 0x338330, slot 0x1C0 with
// an
// identity matrix, +0x1C0 = 1, StartMotion_101D38 (0x101D38), SetFieldCDC_126EB8 (0x126EB8)); IGCInfo (0x6CBD00) sets
// +0x144C and, when the current entry is the cutscene's (CurEntry98Plus4_1A0860 (0x1A0860), StrEqualNoCase_1971A0
// (0x1971A0)) and +0x1C8 is set, stops (SetState4B8To3If1or2_106AD8 (0x106AD8)) and either clears the motion
// (ClearFields1C8To208_1019F0 (0x1019F0)) or, with data +0xC, steps it to 0.01 before its time
// (GetCurrentFloatC_102578
// (0x102578), CallWithField198_102020 (0x102020), UpdateMotion_101008 (0x101008)) and passes the frame matrix
// (GetPart40Matrix10_13C3F8 (0x13C3F8)) moved by +0x200 to slot 0x38; IGCEnd (0x6CBCF8) clears +0x144C, sets +0x1454
// for
// the cutscene's entry (SetField1454_126EA8 (0x126EA8)) and passes the position to slot 0xA0. Leaves v0 as the
// original.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00120f98 {
PS2X_DECOMP(0x120F98, OnMessage_120F98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t cursor = frame.at(0), matrix = frame.at(0x10), moved = frame.at(0x50);
    call(rdram, ctx, runtime, 0x101908u, {obj, msg});
    const uint32_t id = g.ld32(msg + 0);
    const uint32_t kCutsceneName = 0x338330u;
    if (id == g.ld32(0x6F8880u))
    {
        // slot 0x228 with the method left in a1
        const uint32_t vtable = g.ld32(obj + 0x34), data = g.ld32(msg + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x228));
        const uint32_t method = g.ld32(vtable + 0x22C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, data);
        setReg(ctx, 5, method);
        ctx->f[12] = g.ldf(data + 8);
        call(rdram, ctx, runtime, method, {obj + delta});
        retVoid(ctx);
        return;
    }
    if (g.ld32(obj + 0xC70) != 0 && id == g.ld32(0x6F8888u))
    {
        call(rdram, ctx, runtime, 0x125EB8u, {obj});
        retVoid(ctx);
        return;
    }
    if (g.ld32(msg + 0) == g.ld32(0x6F86C8u))
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1D8));
        const uint32_t method = g.ld32(vtable + 0x1DC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F86D0u))
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1D0));
        const uint32_t method = g.ld32(vtable + 0x1D4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6BF880u))
    {
        if (g.ld32(obj + 0xF54) == 0)
            call(rdram, ctx, runtime, 0x1269C0u, {obj});
        if (g.ld32(obj + 0xE4) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(obj + 0xC70) != 0)
        {
            ret(ctx, g.ld32(obj + 0xC70));
            return;
        }
        call(rdram, ctx, runtime, 0x1FC700u, {cursor, g.ld32(obj + 0x218), g.ld32(0x701A68u)});
        uint32_t v0 = 0;
        if (g.ld32(g.ld32(cursor)) != 0)
        {
            do
            {
                const uint32_t r = g.ld32(cursor);
                if (g.ld32(r + 4) == 0)
                    call(rdram, ctx, runtime, 0x120B98u, {obj, r + 8});
                g.st32(cursor, r + g.ld32(r));
                call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
            } while (g.ld32(g.ld32(cursor)) != 0);
            v0 = g.ld32(cursor);
        }
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(0x6BF948u))
    {
        ctx->f[0] = 0.0f;
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], g.ldf(obj + 0xBDC)))) // not alive
        {
            ret(ctx, 0x6B0000u); // v0: left from a lui
            return;
        }
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
        const uint32_t method = g.ld32(vtable + 0xB4);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, g.ld32(msg + 4)});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4610u))
    {
        const uint32_t who = g.ld32(msg + 4);
        if (who == 0 || who == obj)
        {
            g.st32(obj + 0xC94, 0);
            g.st32(obj + 0xDE0, 1);
        }
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(0x6B4618u))
    {
        g.st32(obj + 0xDD4, g.ld32(msg + 4));
        ret(ctx, g.ld32(msg + 4));
        return;
    }
    if (id == g.ld32(0x6CBCF0u)) // IGCStart
    {
        const uint32_t info = g.ld32(msg + 4);
        if (info == 0 || g.ld32(info) == 0)
        {
            ret(ctx, 0x6D0000u); // v0: left from a lui
            return;
        }
        call(rdram, ctx, runtime, 0x106820u, {obj + 0xF84, g.ld32(info)});
        const uint32_t motion = call(rdram, ctx, runtime, 0x101C50u, {obj, g.ld32(info)});
        if (motion == 0xFFFFFFFFu)
        {
            ret(ctx, 0x340000u); // v0: left from a lui
            return;
        }
        const uint32_t vtableName = g.ld32(obj + 0x34);
        const int32_t deltaName = static_cast<int16_t>(g.ld16(vtableName + 0xB0));
        const uint32_t methodName = g.ld32(vtableName + 0xB4);
        setReg(ctx, 3, vtableName);
        setReg(ctx, 2, methodName);
        call(rdram, ctx, runtime, methodName, {obj + deltaName, g.ld32(kCutsceneName)});
        // an identity matrix
        g.st32(matrix + 0xC, g.ld32(matrix + 0xC) | 0x20003u);
        for (uint32_t o : {0x30u, 0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(matrix + o, 0.0f);
        for (uint32_t o : {0x28u, 0x14u, 0x0u})
            g.stf(matrix + o, 1.0f);
        const uint32_t vtablePlace = g.ld32(obj + 0x34);
        const int32_t deltaPlace = static_cast<int16_t>(g.ld16(vtablePlace + 0x1C0));
        const uint32_t methodPlace = g.ld32(vtablePlace + 0x1C4);
        setReg(ctx, 2, vtablePlace);
        setReg(ctx, 3, methodPlace);
        call(rdram, ctx, runtime, methodPlace, {obj + deltaPlace, matrix});
        g.stf(obj + 0x1C0, 1.0f);
        call(rdram, ctx, runtime, 0x101D38u, {obj, motion, 0, 0, 1, 0, 0});
        call(rdram, ctx, runtime, 0x126EB8u, {obj, 0});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6CBD00u)) // IGCInfo
    {
        g.st32(obj + 0x144C, 1);
        const uint32_t entry = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
        if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(kCutsceneName), entry}) == 0 || g.ld32(obj + 0x1C8) == 0)
        {
            ret(ctx, 0);
            return;
        }
        call(rdram, ctx, runtime, 0x106AD8u, {obj + 0xF84});
        const uint32_t info = g.ld32(msg + 4);
        if (info == 0 || g.ld32(info + 0xC) == 0)
        {
            call(rdram, ctx, runtime, 0x1019F0u, {obj});
            retVoid(ctx);
            return;
        }
        const float kStep = asFloat(0x3C23D70Au); // 0.01
        call(rdram, ctx, runtime, 0x102578u, {obj});
        ctx->f[12] = FPU_SUB_S(ctx->f[0], kStep);
        call(rdram, ctx, runtime, 0x102020u, {obj});
        ctx->f[12] = kStep;
        call(rdram, ctx, runtime, 0x101008u, {obj});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(cursor + o, g.ld32(obj + 0x200 + o));
        call(rdram, ctx, runtime, 0x13C3F8u, {obj, moved});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(moved + 0x30 + o, FPU_ADD_S(g.ldf(moved + 0x30 + o), g.ldf(cursor + o)));
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
        const uint32_t method = g.ld32(vtable + 0x3C);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, moved});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6CBCF8u)) // IGCEnd
    {
        if (g.ld32(obj + 0x144C) != 0)
            g.st32(obj + 0x144C, 0);
        const uint32_t entry = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
        if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(kCutsceneName), entry}) != 0)
            call(rdram, ctx, runtime, 0x126EA8u, {obj, 1});
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(cursor + o, g.ld32(pos + o));
        setReg64(ctx, 8, g.ld64(pos)); // t0: left by the copy
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA0));
        const uint32_t method = g.ld32(vtable + 0xA4);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, cursor});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0x6D0000u); // v0: left from a lui
}
} // namespace fn_00120f98

// ===== 0x121458 UpdatePlayer_121458 (was 00121458_UpdatePlayer_121458.cpp) =====
// 0x121458 UpdatePlayer_121458(obj, f12 = dt): the player's update for a frame. When Link_127638 says so the
// sound handle *0x6B4600 is let go (NotifyAndRelease_1FF460, unless it is *0x701A70 or empty); +0x14B4 counts down to
// AimAtPart_1272E0; the timer +0xBC4 counts down by dt and at 0 calls method 0x2A0 (with +0xBC0). The links are
// pulled
// (StretchLinks_104738 and ApplyGroupMask_104498 on +0xC70, with the animation's +0xB58 when method 0x48 of the +0x44
// part says so). The animation values at +0x320 get the floats (GetFloatOf198_102530, GetFloat4Of19C_102540,
// GetCurrentFloatC_102578, the old ones kept 4 later), +0xB B4 = +0x1A4 is not -1, the named slots
// (GetOrAddNamedSlot1/2
// _19FF28/_19FFF0, SetEntryValueByName_1A00B8 with the names at +0xD1C .. +0xDBC and the values at +0xDD4 .. +0xDEC,
// +0xBDC, +0xD14; +0xDE0 .. +0xDE8 cleared after). Then Reset_125FA0 (with +0xC9C) or _121AF0 moves it; the facing
// +0xD00 goes through method 0x208 (with +0xC8C or +0xE64) and TakeResult_126878, which when it takes it also sets
// +0xCF0 and +0xCE0 and for each of the +0x25C sound ids at +0x21C turns a playing one (2, GetCurrentSlotByte_165730
// of
// *0x338668) to stopping (OrHalf34_165878). The facing is normalised (Dot3_1190B0 and the square root; zero stays
// zero) into GetPart30_13C3C0 and +0xD00, with its side (0, 1, 0) x facing into GetPart10_13C350. If +0x180's +0x34
// the
// frame +0x40 is turned about (0, 1, 0) by +0x2B0 (MatrixRotate24B8C8_24B8C8, LinkIntoList731084_2264B8) and its
// position copied to +0xCF0, +0xCE0 and +0xD00; else with +0x30 method 0x38 gets the +0x40 part's matrix
// (GetPart40Matrix10_13C3F8) moved by +0x200; else the frame's flags are cleared (ClearFlags20003_24B650). Last more
// named slots (+0x1C8 and +0x1CC are 0, +0x1D8, +0x1DC, +0xC80, +0xC84, +0xDDC; the animation's +0x810 and the two
// floats again), HitPart_1229B8 and the effect at +0xF84 (StepEffect_106178 with dt).PS2RECOMP-QUIRK: the compares
// follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00121458 {
PS2X_DECOMP(0x121458, UpdatePlayer_121458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x170);
    const uint32_t up = frame.at(0), facing = frame.at(0x10), side = frame.at(0x20), axis = frame.at(0x30);
    const uint32_t offset = frame.at(0x40), part = frame.at(0x50);
    const uint32_t anim = obj + 0x320;
    // a method of obj's vtable at +0x34
    auto method = [&](uint32_t slot) {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {obj + delta});
    };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    auto slot1 = [&](uint32_t name, uint32_t value) { call(rdram, ctx, runtime, 0x19FF28u, {anim, name, value}); };
    auto slot2 = [&](uint32_t name, uint32_t value) { call(rdram, ctx, runtime, 0x19FFF0u, {anim, name, value}); };
    auto setValue = [&](uint32_t name, float value) {
        ctx->f[12] = value;
        call(rdram, ctx, runtime, 0x1A00B8u, {anim, name});
    };

    // let go of the sound handle
    bool a1IsHandle = false; // a1 still holds it at method 0x2A0
    uint32_t handle = 0;
    if (call(rdram, ctx, runtime, 0x127638u, {obj}) != 0)
    {
        handle = g.ld32(0x6B4600u);
        a1IsHandle = true;
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), obj);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            a1IsHandle = false;
        }
    }
    const uint32_t aimWait = g.ld32(obj + 0x14B4);
    if (aimWait != 0)
    {
        g.st32(obj + 0x14B4, aimWait - 1);
        call(rdram, ctx, runtime, 0x1272E0u, {obj});
        a1IsHandle = false;
    }
    // the timer: at 0, method 0x2A0
    const float timer = g.ldf(obj + 0xBC4);
    if (setCC(ctx, FPU_C_LT_S(0.0f, timer)))
    {
        const float left = FPU_SUB_S(timer, dt);
        g.stf(obj + 0xBC4, left);
        if (setCC(ctx, FPU_C_LE_S(left, 0.0f)))
        {
            g.stf(obj + 0xBC4, 0.0f);
            if (a1IsHandle)
                setReg(ctx, 5, handle);
            ctx->f[12] = g.ldf(obj + 0xBC0);
            method(0x2A0);
        }
    }
    g.st32(up + 0, 0);
    g.stf(up + 4, 1.0f);
    g.st32(up + 8, 0);

    // pull the links
    if (g.ld32(obj + 0xC70) != 0)
        call(rdram, ctx, runtime, 0x104738u, {g.ld32(obj + 0xC70)});
    const uint32_t sub = obj + 0x44, subVtable = g.ld32(sub + 4);
    setReg(ctx, 5, sub); // a1
    const uint32_t useMask = call(rdram, ctx, runtime, g.ld32(subVtable + 0x4C),
                                  {sub + static_cast<int16_t>(g.ld16(subVtable + 0x48))});
    const uint32_t mask = useMask != 0 ? g.ld32(anim + 0x838) : 0u;
    if (g.ld32(obj + 0xC70) != 0)
        call(rdram, ctx, runtime, 0x104498u, {g.ld32(obj + 0xC70), mask});

    // the animation's values
    call(rdram, ctx, runtime, 0x102530u, {obj});
    g.stf(anim + 0x820, g.ldf(anim + 0x81C));
    g.stf(anim + 0x81C, ctx->f[0]);
    call(rdram, ctx, runtime, 0x102540u, {obj});
    g.stf(anim + 0x82C, g.ldf(anim + 0x828));
    g.stf(anim + 0x828, ctx->f[0]);
    g.st32(anim + 0x894, g.ld32(obj + 0x1A4) != 0xFFFFFFFFu ? 1u : 0u);
    call(rdram, ctx, runtime, 0x102578u, {obj});
    g.stf(anim + 0x824, ctx->f[0]);
    slot1(obj + 0xD94, g.ld32(obj + 0xDE0));
    slot1(obj + 0xD9C, g.ld32(obj + 0xDE4));
    slot1(obj + 0xDA4, g.ld32(obj + 0xDE8));
    slot2(obj + 0xDAC, g.ld32(obj + 0xDD4));
    slot1(obj + 0xDB4, g.ld32(obj + 0xDEC));
    setValue(obj + 0xD1C, g.ldf(obj + 0xBDC));
    setValue(obj + 0xDBC, g.ldf(obj + 0xD14));
    g.st32(obj + 0xDE0, 0);
    g.st32(obj + 0xDE4, 0);
    g.st32(obj + 0xDE8, 0);

    // move
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, g.ld32(obj + 0xC9C) != 0 ? 0x125FA0u : 0x121AF0u, {obj});
    copy3(facing, obj + 0xD00);
    if (g.ld32(obj + 0xC8C) != 0 || g.ld32(obj + 0xE64) != 0)
    {
        setReg(ctx, 5, facing); // a1
        method(0x208);
    }
    if (call(rdram, ctx, runtime, 0x126878u, {obj, facing}) != 0)
    {
        copy3(obj + 0xCF0, facing);
        copy3(obj + 0xCE0, facing);
        copy3(obj + 0xD00, facing);
        // its sounds that are playing start stopping
        for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
        {
            const uint32_t id = g.ld32(obj + 0x21C + 4 * i);
            if (call(rdram, ctx, runtime, 0x165730u, {g.ld32(0x338668u), id}) == 2)
                call(rdram, ctx, runtime, 0x165878u, {g.ld32(0x338668u), id, 2u});
        }
    }

    // the facing, normalised (a zero one stays zero), and its side
    call(rdram, ctx, runtime, 0x1190B0u, {facing, facing});
    const float length = FPU_SQRT_S(ctx->f[0]);
    float scale = length;
    if (setCC(ctx, FPU_C_LT_S(0.0f, length)))
        scale = FPU_DIV_S(1.0f, length);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(facing + o, FPU_MUL_S(g.ldf(facing + o), scale));
    const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
    const float fx = g.ldf(facing + 0), fy = g.ldf(facing + 4), fz = g.ldf(facing + 8);
    g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, fy), FPU_MUL_S(uy, fx)));
    g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(uz, fx), FPU_MUL_S(ux, fz)));
    g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(uy, fz), FPU_MUL_S(uz, fy)));
    copy3(call(rdram, ctx, runtime, 0x13C3C0u, {obj}), facing);
    copy3(call(rdram, ctx, runtime, 0x13C350u, {obj}), side);
    copy3(obj + 0xD00, facing);

    const uint32_t mode = g.ld32(obj + 0x180);
    if (g.ld32(mode + 0x34) != 0)
    {
        // turn the frame about (0, 1, 0)
        const uint32_t frameAt = g.ld32(obj + 0x40);
        g.st32(axis + 0, 0);
        g.stf(axis + 4, 1.0f);
        g.st32(axis + 8, 0);
        ctx->f[12] = g.ldf(obj + 0x2B0);
        call(rdram, ctx, runtime, 0x24B8C8u, {frameAt + 0x10, axis, 1u});
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
        copy3(obj + 0xCF0, frameAt + 0x30);
        copy3(obj + 0xCE0, frameAt + 0x30);
        copy3(obj + 0xD00, frameAt + 0x30);
    }
    else if (g.ld32(mode + 0x30) != 0)
    {
        copy3(offset, obj + 0x200);
        setReg(ctx, 6, g.ld32(obj + 0x208)); // a2, a3: left from the copies
        setReg(ctx, 7, g.ld32(side + 8));
        call(rdram, ctx, runtime, 0x13C3F8u, {obj, part});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(part + 0x30 + o, FPU_ADD_S(g.ldf(part + 0x30 + o), g.ldf(offset + o)));
        setReg(ctx, 5, part); // a1
        method(0x38);
    }
    else
    {
        call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    }

    // more named slots
    slot1(obj + 0xD2C, g.ld32(obj + 0x1C8) == 0 ? 1u : 0u);
    slot1(obj + 0xD34, g.ld32(obj + 0x1CC) == 0 ? 1u : 0u);
    slot1(obj + 0xD3C, g.ld32(obj + 0x1D8));
    slot1(obj + 0xD44, g.ld32(obj + 0x1DC));
    setValue(obj + 0xD4C, g.ldf(anim + 0x810));
    call(rdram, ctx, runtime, 0x102530u, {obj});
    setValue(obj + 0xD54, ctx->f[0]);
    call(rdram, ctx, runtime, 0x102540u, {obj});
    setValue(obj + 0xD5C, ctx->f[0]);
    slot1(obj + 0xD64, g.ld32(obj + 0xC80));
    slot1(obj + 0xD6C, g.ld32(obj + 0xC84));
    slot2(obj + 0xD8C, g.ld32(obj + 0xDDC));
    call(rdram, ctx, runtime, 0x1229B8u, {obj});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x106178u, {obj + 0xF84});
    retVoid(ctx);
}
} // namespace fn_00121458

// ===== 0x121AF0 MoveCharacter_121AF0 (was 00121af0_MoveCharacter_121AF0.cpp) =====
// 0x121AF0 MoveCharacter_121AF0(character, f12 = dt): moves a character by its animation and physics. The gravity
// +0xE1C comes from
// the current animation entry's kind (CurEntry98Kind_1A0BA0: kind 1 or kind 2 without +0xE50 gives +0xE14, kind 2
// with +0xE50 gives +0xE18, others 0). The animation's motion (CurEntry98GetVec5C_1A08C0, or Entry98GetVec5C_1A09B8
// for the entry the method +0xE8 names when the animation's flag bit 19 is set) is turned into the world through the
// forward +0xCF0 (from the stick direction +0xCE0, which the method +0x208 can replace while +0xC8C, when +0x44 is 2
// or the turn rate (method +0x218) is over 0.2) and its side (up x forward), scaled by +0xE80 times +0x300 and the
// method +0x198, and falls with the gravity (+0xE20). The velocity +0xE30 times dt is +0xE40 (cleared when the
// method +0x120 says so), plus the pushes of the body (+0x1F0 times its axes +0x2C0.. or GetPart40Vec10/20/30) and
// the knock-back +0xEE0 (+0xED0 growing by +0xEC8 while +0xECC lasts). The new position +0xC50 is the body's
// position plus that move (or the target +0xCB0 once it is closer, while +0xCD0), told to the method +0xA0. With the
// world collision (GetField80_178E58), each wall contact +0x1460.. (+0x14B0 of them) is tested again by a segment
// (QuerySegmentBsp_218558) and dropped when it no longer touches; a downward segment finds the floor height (+0xC54)
// where its normal is steep enough; the move is pushed out of every wall still touching, and the velocity is written
// to the model's node. Ends by telling the animation the turn rate (SetEntryValueByName_1A00B8 with
// +0xD24).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00121af0 {
PS2X_DECOMP(0x121AF0, MoveCharacter_121AF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x210);
    const uint32_t anim = self + 0x320, velocity = self + 0xE30, move = self + 0xE40, position = self + 0xC50;
    const uint32_t up = frame.at(0), motion = frame.at(0x10), stick = frame.at(0x20), forward = frame.at(0x30);
    const uint32_t side = frame.at(0x40);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto method = [&](uint32_t slot, std::initializer_list<uint32_t> more = {}) {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        uint32_t a = 5;
        for (const uint32_t v : more)
            setReg(ctx, a++, v);
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {self + delta});
    };
    auto scale3 = [&](uint32_t v, float by) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), by));
    };
    auto add3 = [&](uint32_t dst, uint32_t a, uint32_t b) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + o, FPU_ADD_S(g.ldf(a + o), g.ldf(b + o)));
    };
    auto sub3 = [&](uint32_t dst, uint32_t a, uint32_t b) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + o, FPU_SUB_S(g.ldf(a + o), g.ldf(b + o)));
    };
    // v scaled to length 1 (left as it is when its length is not above 0), through Dot3_1190B0
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = FPU_SQRT_S(ctx->f[0]);
        scale3(v, setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length);
    };
    // the side: up x forward
    auto cross = [&] {
        const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        const float dx = g.ldf(forward), dy = g.ldf(forward + 4), dz = g.ldf(forward + 8);
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, dy), FPU_MUL_S(uy, dx)));
        g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(uz, dx), FPU_MUL_S(ux, dz)));
        g.stf(side, FPU_SUB_S(FPU_MUL_S(uy, dz), FPU_MUL_S(uz, dy)));
    };
    auto animFlag19 = [&] { return ((g.ld32(anim + 0x83C) >> 19) & 1) != 0; };
    const uint32_t turnName = self + 0xD24;
    // the end: the turn rate to the animation
    auto finish = [&](float turn) {
        ctx->f[12] = turn;
        call(rdram, ctx, runtime, 0x1A00B8u, {anim, turnName});
        retVoid(ctx);
    };

    g.st32(up, 0);
    g.stf(up + 4, 1.0f);
    g.st32(up + 8, 0);
    // gravity by the kind of animation
    const int32_t kind = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1A0BA0u, {anim}));
    if (kind == 1 || (kind == 2 && g.ld32(self + 0xE50) == 0))
        g.stf(self + 0xE1C, g.ldf(self + 0xE14));
    else if (kind == 2)
        g.stf(self + 0xE1C, g.ldf(self + 0xE18));
    else
        g.st32(self + 0xE1C, 0);

    // the animation's motion
    const uint32_t animAt = frame.at(0x130);
    g.st32(animAt, anim);
    call(rdram, ctx, runtime, 0x1A08C0u, {anim, motion});
    if (animFlag19())
    {
        const uint32_t entry = method(0xE8);
        call(rdram, ctx, runtime, 0x1A09B8u, {g.ld32(animAt), entry, motion});
    }
    g.st32(velocity + 4, 0);
    g.st32(velocity + 8, 0);
    g.st32(velocity, 0);
    method(0x218);
    float turn = ctx->f[0];
    method(0x220);
    const bool steered = g.ld32(self + 0xC8C) != 0;
    copy3(stick, self + 0xCE0, 3, 4);
    if (steered)
        method(0x208, {stick});
    else
        copy3(stick, self + 0xCE0, 7, 8);
    copy3(self + 0xCE0, stick, 4, 5);

    // forward and side
    for (uint32_t o = 0; o < 12; o += 4)
    {
        g.st32(forward + o, 0);
        g.st32(side + o, 0);
    }
    if (g.ld32(self + 0x44) == 2 || setCC(ctx, FPU_C_LT_S(asFloat(0x3E4CCCCDu), FPU_ABS_S(turn)))) // 0.2
    {
        copy3(forward, stick, 8, 2);
        normalize(forward);
    }
    else
        copy3(forward, self + 0xCF0, 6, 7);
    cross();
    normalize(side);
    if (animFlag19())
    {
        method(0x200, {forward});
        g.st32(side + 8, 0);
        g.st32(side + 4, 0);
        g.st32(side, 0);
    }
    copy3(self + 0xCF0, forward, 4, 5);
    g.st32(frame.at(0x134), turnName);
    setReg(ctx, 8, turnName);
    if (g.ld32(self + 0xC00) == 0 || g.ld32(self + 0xCDC) == 0)
    {
        finish(turn);
        return;
    }
    ctx->f[12] = turn; // (as the game leaves it for the end)
    if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(turn), asFloat(0x3DCCCCCDu)))) // 0.1
        turn = 0.0f;

    // the velocity: the motion through forward, side and up
    const uint32_t f50 = frame.at(0x50), f60 = frame.at(0x60), f70 = frame.at(0x70);
    for (uint32_t o = 0; o < 12; o += 4)
    {
        g.stf(f50 + o, FPU_MUL_S(g.ldf(forward + o), g.ldf(motion + 8)));
        g.stf(f60 + o, FPU_MUL_S(g.ldf(side + o), g.ldf(motion)));
        g.stf(f70 + o, FPU_MUL_S(g.ldf(up + o), g.ldf(motion + 4)));
    }
    float sum[3];
    for (uint32_t i = 0; i < 3; ++i)
        sum[i] = FPU_ADD_S(FPU_ADD_S(g.ldf(f50 + i * 4), g.ldf(f60 + i * 4)), g.ldf(f70 + i * 4));
    g.stf(velocity + 4, sum[1]);
    const float speed = FPU_MUL_S(g.ldf(self + 0xE80), g.ldf(self + 0x300));
    g.stf(velocity + 8, FPU_MUL_S(sum[2], speed));
    g.stf(velocity, FPU_MUL_S(sum[0], speed));
    method(0x198);
    const float factor = ctx->f[0];
    g.stf(velocity, FPU_MUL_S(g.ldf(velocity), factor));
    const float vy = FPU_MUL_S(g.ldf(velocity + 4), factor);
    g.stf(velocity + 4, vy);
    const float gravity = g.ldf(self + 0xE1C);
    if (!setCC(ctx, FPU_C_EQ_S(gravity, 0.0f)))
    {
        const float fall = FPU_ADD_S(g.ldf(self + 0xE20), FPU_MUL_S(gravity, dt));
        g.stf(self + 0xE20, fall);
        g.stf(velocity + 4, FPU_ADD_S(vy, fall));
    }
    if (g.ld32(self + 0xE58) != 0 && setCC(ctx, FPU_C_LT_S(g.ldf(velocity + 4), 0.0f)))
    {
        g.st32(self + 0xE58, 0);
        g.st32(self + 0xE5C, 1);
    }
    copy3(move, velocity, 2, 3);
    scale3(move, dt);
    if (method(0x120) != 0)
    {
        g.st32(move + 8, 0);
        g.st32(move + 4, 0);
        g.st32(move, 0);
    }

    // the body's pushes
    const uint32_t push = frame.at(0x80), ax = frame.at(0x90), ay = frame.at(0xA0), az = frame.at(0xB0);
    const uint32_t body = g.ld32(self + 0x180);
    copy3(push, self + 0x1F0, 6, 7);
    if (g.ld32(body + 0x34) != 0)
    {
        copy3(ax, self + 0x2C0, 3, 4);
        copy3(ay, self + 0x2D0, 7, 8);
        copy3(az, self + 0x2E0, 4, 5);
    }
    else
    {
        call(rdram, ctx, runtime, 0x13C360u, {self, ax});
        call(rdram, ctx, runtime, 0x13C398u, {self, ay});
        call(rdram, ctx, runtime, 0x13C3D0u, {self, az});
    }
    scale3(ax, g.ldf(push));
    scale3(ay, g.ldf(push + 4));
    scale3(az, g.ldf(push + 8));
    add3(move, move, ax);
    add3(move, move, ay);
    add3(move, move, az);
    // the knock-back
    const uint32_t knock = frame.at(0xC0);
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0xECC))))
    {
        const float strength = g.ldf(self + 0xED0);
        copy3(knock, self + 0xEE0, 8, 2);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(knock + o, FPU_MUL_S(FPU_MUL_S(g.ldf(knock + o), strength), dt));
        add3(move, move, knock);
        g.stf(self + 0xED0, FPU_ADD_S(g.ldf(self + 0xED0), FPU_MUL_S(g.ldf(self + 0xEC8), dt)));
        g.stf(self + 0xECC, FPU_SUB_S(g.ldf(self + 0xECC), dt));
    }

    // the new position
    call(rdram, ctx, runtime, 0x13C308u, {self, position});
    add3(position, position, move);
    const uint32_t delta = frame.at(0xD0), now = frame.at(0xE0), f100 = frame.at(0x100), fF0 = frame.at(0xF0);
    if (g.ld32(self + 0xCD0) != 0)
    {
        // stop at the target +0xCB0 once it is closer (on the ground plane) than the new position
        call(rdram, ctx, runtime, 0x13C308u, {self, now});
        sub3(f100, position, now);
        copy3(fF0, f100, 5, 6);
        copy3(knock, fF0, 3, 4);
        sub3(f100, self + 0xCB0, now);
        copy3(fF0, f100, 7, 8);
        copy3(delta, fF0, 4, 5);
        g.stf(delta + 4, 0.0f);
        const float cx = g.ldf(knock), cz = g.ldf(knock + 8), dx = g.ldf(delta), dz = g.ldf(delta + 8);
        const float there = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(cx, cx), 0.0f), FPU_MUL_S(cz, cz));
        const float target = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), 0.0f), FPU_MUL_S(dz, dz));
        g.stf(knock + 4, 0.0f);
        if (setCC(ctx, FPU_C_LT_S(target, there)))
        {
            copy3(position, self + 0xCB0, 8, 2);
            g.st32(self + 0xCD0, 0);
        }
    }
    method(0xA0, {position});
    const uint32_t model = g.ld32(self + 0xC00);
    const uint32_t node = g.ld32(model + 0x54);
    const uint32_t bits = g.ld32(node + 0x24);
    if (bits != 0)
        call(rdram, ctx, runtime, 0x2AD0B8u, {bits, node, 1});
    g.st32(frame.at(0x134), turnName);
    const uint32_t frameRef = g.ld32(g.ld32(g.ld32(g.ld32(self + 0xC00) + 0x54) + 0x10) + 4);
    if (frameRef == 0)
    {
        finish(turn);
        return;
    }

    // the walls (+0x14B0 contacts: normals +0x1460, heights +0x14A0) and the floor, with the world's collision
    const uint32_t contacts = self + 0x1460, heights = self + 0x14A0;
    const uint32_t from = fF0, to = f100, step = frame.at(0x110), hit = knock;
    const uint32_t worldRef = g.ld32(g.ld32(0x33870Cu) + 0xC);
    const uint32_t world = g.ld32(self + 0x1458) != 0 && g.ld32(self + 0xCDC) != 0 && worldRef != 0
                               ? call(rdram, ctx, runtime, 0x178E58u, {worldRef})
                               : 0;
    if (world != 0)
    {
        const uint32_t m = g.ld32(self + 0xC00);
        const float size = m != 0 ? g.ldf(g.ld32(g.ld32(g.ld32(m + 0x54) + 0x10)) + 0x4C) : 0.0f;
        const float reach = FPU_ADD_S(size, asFloat(0x3DA3D70Au)); // + 0.08
        g.st32(frame.at(0x138), step);
        g.st32(frame.at(0x134), turnName);
        copy3(from, self + 0xC40, 8, 3);
        // each wall still touched by a segment from the old position along its normal; the others are dropped
        // (the last one moved into the gap)
        uint32_t heightAt = heights, normalAt = contacts;
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(self + 0x14B0)); ++i, heightAt += 4, normalAt += 0x10)
        {
            const float top = FPU_SUB_S(g.ldf(heightAt), asFloat(0x3D4CCCCDu)); // - 0.05
            const float floor = g.ldf(self + 0xC44);
            g.stf(from + 4, top);
            if (setCC(ctx, FPU_C_LT_S(FPU_SUB_S(top, floor), asFloat(0x3E19999Au)))) // 0.15
                g.stf(from + 4, FPU_ADD_S(floor, asFloat(0x3E19999Au)));
            copy3(to, from, 6, 7);
            const uint32_t out = frame.at(0x120);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(out + o, FPU_MUL_S(g.ldf(normalAt + o), reach));
            copy3(step, out, 3, 4);
            add3(to, to, step);
            if (call(rdram, ctx, runtime, 0x218558u, {world, from, to, hit}) != 0)
                continue;
            const int32_t last = static_cast<int32_t>(g.ld32(self + 0x14B0)) - 1;
            g.st32(self + 0x14B0, static_cast<uint32_t>(last));
            if (i == last)
                continue;
            copy3(normalAt, contacts + static_cast<uint32_t>(last) * 0x10, 7, 8);
            g.stf(heightAt, g.ldf(heights + static_cast<uint32_t>(last) * 4));
            --i;
            heightAt -= 4;
            normalAt -= 0x10;
        }
        // the floor: a segment from 1 above the floor height to 2 below it, at the new position
        const float above = FPU_ADD_S(g.ldf(self + 0xC44), 1.0f);
        copy3(step, position, 7, 8);
        copy3(to, step, 7, 8);
        g.stf(to + 4, above);
        g.stf(step + 4, FPU_SUB_S(above, 3.0f));
        if (call(rdram, ctx, runtime, 0x218558u, {world, to, step, hit}) == 1 &&
            setCC(ctx, FPU_C_LT_S(asFloat(0x3F19999Au), g.ldf(hit + 0x14)))) // a normal steeper than 0.6
            g.stf(self + 0xC54, g.ldf(hit + 4));
    }

    // out of every wall still touched
    copy3(hit, self + 0xC40, 4, 5);
    copy3(delta, position, 8, 2);
    sub3(delta, delta, hit);
    bool pushed = false;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(self + 0x14B0)); ++i)
    {
        const uint32_t n = contacts + static_cast<uint32_t>(i) * 0x10;
        const float nx = g.ldf(n), ny = g.ldf(n + 4), nz = g.ldf(n + 8);
        const float into = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(delta), nx), FPU_MUL_S(g.ldf(delta + 4), ny)),
                                     FPU_MUL_S(g.ldf(delta + 8), nz));
        if (!setCC(ctx, FPU_C_LT_S(0.0f, into)))
            continue;
        const float back = FPU_NEG_S(into);
        g.stf(fF0, FPU_MUL_S(nx, back));
        g.stf(fF0 + 8, FPU_MUL_S(nz, back));
        g.stf(fF0 + 4, FPU_MUL_S(ny, back));
        copy3(now, fF0, 6, 7);
        add3(delta, delta, now);
        pushed = true;
    }
    if (pushed)
    {
        add3(fF0, hit, delta);
        copy3(now, fF0, 3, 4);
        copy3(position, now, 7, 8);
    }
    // the velocity this frame, into the model's node
    scale3(delta, FPU_DIV_S(1.0f, dt));
    if (g.ld32(self + 0xE54) != 0 && g.ld32(self + 0x145C) != 0)
        g.stf(delta + 4, FPU_MUL_S(g.ldf(0x338334u), dt));
    const uint32_t nodes = g.ld32(g.ld32(g.ld32(frameRef) + 0x10) + 8);
    copy3(nodes + g.ld32(frameRef + 4) * 32, delta, 4, 5);
    finish(turn);
}
} // namespace fn_00121af0

// ===== 0x1229B8 HitPart_1229B8 (was 001229b8_HitPart_1229B8.cpp) =====
// 0x1229B8 HitPart_1229B8(obj): the hit h = func_1A0610 (0x1A0610)(obj + 0x320, -1); when its time h->+4 is
// between 0 and func_102530 (0x102530)(obj)'s float, the part id = func_103448 (0x103448)(obj, h->+0, -1) is looked
// up
// among the +0x25C handles at +0x21C (func_165870 (0x165870)(*0x338668, handle)), and for the first that matches the
// method +0x34/+0x2A8 (obj, handle, h) runs and its result is returned (else the count times 4).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001229b8 {
PS2X_DECOMP(0x1229B8, HitPart_1229B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t hit = call(rdram, ctx, runtime, 0x1A0610u, {obj + 0x320, 0xFFFFFFFFu});
    if (hit == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x102530u, {obj});
    ctx->f[2] = ctx->f[0];
    ctx->f[1] = g.ldf(hit + 4);
    ctx->f[0] = 0.0f;
    if (!setCC(ctx, FPU_C_OLE_S(ctx->f[0], ctx->f[1])) || !setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[2])))
    {
        ret(ctx, v0);
        return;
    }
    const uint32_t part = call(rdram, ctx, runtime, 0x103448u, {obj, g.ld32(hit), 0xFFFFFFFFu});
    uint32_t i = 0;
    for (; i < g.ld32(obj + 0x25C); i = (i + 1) & 0xFF)
    {
        const uint32_t handle = g.ld32(obj + 0x21C + 4 * i);
        if (call(rdram, ctx, runtime, 0x165870u, {g.ld32(0x338668u), handle}) != part)
            continue;
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2A8));
        const uint32_t method = g.ld32(vtable + 0x2AC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        (static_cast<void>(call(rdram, ctx, runtime, method, {obj + delta, handle, hit})), retVoid(ctx));
        return;
    }
    ret(ctx, i << 2); // the delay slot of the loop branch leaves i * 4 in v0
}
} // namespace fn_001229b8

// ===== 0x122AE0 ThrowItem_122AE0 (was 00122ae0_ThrowItem_122AE0.cpp) =====
// 0x122AE0 ThrowItem_122AE0(player, id, item): throws the carried item: the thrown thing (item +8) starts at the hand
// (GetField24_165870 (0x165870), GetField4IfField0_165850 (0x165850) on the inventory 0x338668, its +4 +0x40), with
// the speed from the body's (+0x44) method 0xA0 (+0x5C), the body (+0x6C), the world (+0x70), 1 (+0x84) and +0xF34
// (+0x8C).
// With an aim point (+0xF30, the point +0xF40) it flies straight at it (Vec3Normalize_24EA20 (0x24EA20)). Otherwise
// it
// flies at the one in view (Addr6F8948_1D8030 (0x1D8030) +0x14, GetPart40_13C330 (0x13C330)), aimed at its height
// when that
// is up to 1.8 above, else 1 above; when that flat direction is more than about 45 degrees off the player's facing
// (GetPart30_13C3C0 (0x13C3C0), Dot3_1190B0 (0x1190B0) dot below 0.7) it flies along the facing turned 45 degrees
// toward
// it instead (GetPart10_13C350 (0x13C350) picks the side, MatrixRotate24B8C8 (0x24B8C8) about 0x68C4F8). +0x40 gets
// the
// flat length of the aim (sqrtf _26D4B8 (0x26D4B8) when sqrt.s gives NaN). The aim is cleared, the hand's link
// (0x6BEFB8, not when it is 0x701A70) released when set (NotifyAndRelease_1FF460 (0x1FF460) on {it, thing}), and the
// item taken out of the inventory (Remove_164248 (0x164248), RemoveId21C_103880 (0x103880)).PS2RECOMP-QUIRK: the
// compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00122ae0 {
PS2X_DECOMP(0x122AE0, ThrowItem_122AE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), id = arg(ctx, 1), item = arg(ctx, 2);
    const Frame frame(ctx, 0x100);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    const uint32_t body = player + 0x44;
    call(rdram, ctx, runtime, 0x165870u, {g.ld32(0x338668u), id, item});
    const uint32_t hand = call(rdram, ctx, runtime, 0x165850u, {g.ld32(0x338668u), id});
    const uint32_t thing = g.ld32(item + 8), pos = thing + 0x10, aim = thing + 0x20;
    copy3(pos, g.ld32(hand + 4) + 0x40);
    const uint32_t vtable = g.ld32(body + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA0));
    const uint32_t method = g.ld32(vtable + 0xA4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {body + delta});
    g.stf(thing + 0x5C, ctx->f[0]);
    g.st32(thing + 0x6C, body);
    g.st32(thing + 0x70, g.ld32(player + 0xC));
    g.st32(thing + 0x84, 1);
    g.st32(thing + 0x8C, g.ld32(player + 0xF34));
    const uint32_t dir = frame.at(0), target = frame.at(0x10), tmp = frame.at(0x20), flat = frame.at(0x30);
    setReg(ctx, 7, 1); // a3: left
    call(rdram, ctx, runtime, 0x3124F4u, {dir, 0, 0xC});
    if (g.ld32(player + 0xF30) != 0)
    {
        // straight at the aim point
        const uint32_t point = player + 0xF40;
        g.stf(tmp + 0, FPU_SUB_S(g.ldf(point + 0), g.ldf(pos + 0)));
        g.stf(tmp + 4, FPU_SUB_S(g.ldf(point + 4), g.ldf(pos + 4)));
        g.stf(tmp + 8, FPU_SUB_S(g.ldf(point + 8), g.ldf(pos + 8)));
        copy3(target, tmp);
        copy3(dir, target);
        setReg64(ctx, 6, g.ld64(target)); // a2 / a3: left by the copy
        setReg(ctx, 7, g.ld32(target + 8));
        call(rdram, ctx, runtime, 0x24EA20u, {aim, dir});
    }
    else
    {
        // at the one in view, at its height when up to 1.8 above, else 1 above
        const uint32_t view = call(rdram, ctx, runtime, 0x1D8030u);
        copy3(target, call(rdram, ctx, runtime, 0x13C330u, {g.ld32(view + 0x14)}));
        const float from = g.ldf(pos + 4), to = g.ldf(target + 4);
        if (FPU_C_LT_S(to, from) && FPU_C_LT_S(from, FPU_ADD_S(to, asFloat(0x3FE66666u))))
            g.stf(target + 4, from);
        else
            g.stf(target + 4, FPU_ADD_S(g.ldf(target + 4), 1.0f));
        g.stf(flat + 0, FPU_SUB_S(g.ldf(target + 0), g.ldf(pos + 0)));
        g.stf(flat + 4, FPU_SUB_S(g.ldf(target + 4), g.ldf(pos + 4)));
        g.stf(flat + 8, FPU_SUB_S(g.ldf(target + 8), g.ldf(pos + 8)));
        copy3(tmp, flat);
        copy3(dir, tmp);
        copy3(aim, dir);
        setReg(ctx, 6, g.ld32(dir + 8)); // a2 / a3: left by the copies
        setReg(ctx, 7, g.ld32(tmp + 8));
        call(rdram, ctx, runtime, 0x24EA20u, {aim, aim});
        // how far that is off the facing, flat
        const uint32_t facing = tmp;
        copy3(facing, call(rdram, ctx, runtime, 0x13C3C0u, {player}));
        copy3(flat, aim);
        setReg64(ctx, 7, g.ld64(aim)); // a3: left by the copy
        g.st32(flat + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {flat, flat});
        const float len = FPU_SQRT_S(ctx->f[0]);
        float k = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            k = FPU_DIV_S(1.0f, len);
        const float fx = FPU_MUL_S(g.ldf(flat + 0), k);
        const float fy = FPU_MUL_S(g.ldf(flat + 4), k);
        const float fz = FPU_MUL_S(g.ldf(flat + 8), k);
        g.stf(flat + 0, fx);
        g.stf(flat + 4, fy);
        g.stf(flat + 8, fz);
        const float xy = FPU_ADD_S(FPU_MUL_S(fx, g.ldf(facing + 0)), FPU_MUL_S(fy, g.ldf(facing + 4)));
        const float along = FPU_ADD_S(xy, FPU_MUL_S(fz, g.ldf(facing + 8)));
        if (setCC(ctx, FPU_C_LT_S(along, asFloat(0x3F333333u))))
        {
            // more than about 45 degrees off: the facing turned 45 degrees toward it
            const uint32_t side = frame.at(0x40), m = frame.at(0x50);
            copy3(side, call(rdram, ctx, runtime, 0x13C350u, {player}));
            const float sxy = FPU_ADD_S(FPU_MUL_S(fx, g.ldf(side + 0)), FPU_MUL_S(fy, g.ldf(side + 4)));
            const float toSide = FPU_ADD_S(sxy, FPU_MUL_S(fz, g.ldf(side + 8)));
            g.stf(m + 0x00, 1.0f);
            g.stf(m + 0x28, 1.0f);
            g.st32(m + 0x0C, g.ld32(m + 0x0C) | 0x20003u);
            g.stf(m + 0x14, 1.0f);
            for (uint32_t o : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
                g.stf(m + o, 0.0f);
            ctx->f[12] = setCC(ctx, FPU_C_LT_S(0.0f, toSide)) ? 45.0f : -45.0f;
            call(rdram, ctx, runtime, 0x24B8C8u, {m, 0x68C4F8u, 0});
            for (uint32_t c = 0; c < 12; c += 4)
            {
                const float a = FPU_MUL_S(g.ldf(facing + 0), g.ldf(m + 0x00 + c));
                const float b = FPU_MUL_S(g.ldf(facing + 4), g.ldf(m + 0x10 + c));
                const float d = FPU_MUL_S(g.ldf(facing + 8), g.ldf(m + 0x20 + c));
                g.stf(aim + c, FPU_ADD_S(FPU_ADD_S(a, b), d));
            }
        }
    }
    // the flat length of the aim
    const float x = g.ldf(dir + 0), z = g.ldf(dir + 8);
    ctx->f[12] = FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(z, z));
    float speed = FPU_SQRT_S(ctx->f[12]);
    if (!setCC(ctx, FPU_C_EQ_S(speed, speed)))
    {
        call(rdram, ctx, runtime, 0x26D4B8u);
        speed = ctx->f[0];
    }
    g.stf(thing + 0x40, speed);
    g.stf(player + 0xF40, 0.0f);
    g.st32(player + 0xF30, 0);
    g.stf(player + 0xF48, 0.0f);
    g.stf(player + 0xF44, 0.0f);
    // let go of the hand's link
    const uint32_t link = frame.at(0x10);
    g.st32(link + 4, thing);
    const uint32_t held = g.ld32(0x6BEFB8u);
    g.st32(link, held);
    if (held != g.ld32(0x701A70u) && g.ld32(held) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {link});
    call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), id});
    call(rdram, ctx, runtime, 0x103880u, {player, id});
    retVoid(ctx);
}
} // namespace fn_00122ae0

// ===== 0x123028 ApplyContacts_123028 (was 00123028_ApplyContacts_123028.cpp) =====
// 0x123028 ApplyContacts_123028(obj, unused, contacts, f12 = dt): takes this frame's collision contacts (a list
// through +0x28; +0 the normal, +0x10 a value). After GetPart40Vec30_13C3D0 (0x13C3D0)(obj, stack) and +0xE50 =
// +0x145C
// = 0: a contact whose normal y is below -0.6 is ground (+0xE50 = 1, +0xE20 / +0xE58 / +0xE5C = 0, +0xEB4 = its
// value,
// GetOrAddNamedSlot1_19FF28 (0x19FF28)(obj + 0x320, obj + 0xD74, 1); steep when y is above -0.95); any other is a
// wall
// (+0x145C = 1) and, when +0x1458 is set and the normal is level (|y| < 0.1), is kept among up to 4 wall normals
// (+0x1460, 0x10 apart, values at +0x14A0, count +0x14B0): one within 0.99 (dot product) of a kept one replaces it.
// +0xE54 = steep. Unless the vtable +0x34 slot 0x120 method says otherwise (then +0xCD4 = 0 and both flags off), the
// position (GetPart40_13C330 (0x13C330)) goes back to +0xC40 after a wall or +0xCD4, else to +0xC50. With +0x1458 and
// +0xCDC (and the ground steep, or no ground) a ray 1 above to 2 below the position through the scene's world
// (GetField80_178E58 (0x178E58), QuerySegmentBsp_218558 (0x218558)) that hits ground (normal y above 0.6) puts it on
// the hit; otherwise ground puts its y back to +0xC44. Then the vtable slot 0x290 method (0, dt),
// ClearFlags20003_24B650
// (0x24B650) on the frame matrix and LinkIntoList731084_2264B8 (0x2264B8).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00123028 {
PS2X_DECOMP(0x123028, ApplyContacts_123028, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), contacts = arg(ctx, 2);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    const uint32_t normal = frame.at(0x10), hit = frame.at(0x10), from = frame.at(0x40), to = frame.at(0x50);
    call(rdram, ctx, runtime, 0x13C3D0u, {obj, frame.at(0)});
    g.st32(obj + 0xE50, 0);
    g.st32(obj + 0x145C, 0);
    bool wall = false, ground = false, steep = false, anyGround = false;
    const uint32_t kNormals = obj + 0x1460, kValues = obj + 0x14A0;
    // copies 12 bytes
    auto copy3 = [&](uint32_t to3, uint32_t from3) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to3 + o, g.ld32(from3 + o));
    };
    for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0x28))
    {
        if (setCC(ctx, FPU_C_LT_S(g.ldf(c + 4), asFloat(0xBF19999Au)))) // below -0.6: ground
        {
            ground = true;
            g.st32(obj + 0xE20, 0);
            g.st32(obj + 0xE5C, 0);
            g.st32(obj + 0xE50, 1);
            g.st32(obj + 0xE58, 0);
            g.stf(obj + 0xEB4, g.ldf(c + 0x10));
            call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD74, 1});
            if (setCC(ctx, FPU_C_LT_S(asFloat(0xBF733333u), g.ldf(c + 4)))) // above -0.95
                steep = true;
            anyGround = true;
            continue;
        }
        wall = true;
        g.st32(obj + 0x145C, 1);
        if (g.ld32(obj + 0x1458) == 0)
            continue;
        if (!setCC(ctx, FPU_C_LT_S(FPU_ABS_S(g.ldf(c + 4)), asFloat(0x3DCCCCCDu)))) // not level
            continue;
        const int32_t kept = static_cast<int32_t>(g.ld32(obj + 0x14B0));
        if (kept >= 4)
            continue;
        copy3(normal, c);
        setReg(ctx, 5, 0); // a1 / t0 / a3: as the original leaves them
        setReg64(ctx, 8, g.ld64(c));
        setReg(ctx, 7, 0);
        bool replaced = false;
        if (kept > 0)
        {
            setReg(ctx, 6, static_cast<uint32_t>(kept));
            const float nx = g.ldf(normal + 0), ny = g.ldf(normal + 4), nz = g.ldf(normal + 8);
            int32_t k = 0;
            for (; k < kept; ++k)
            {
                const uint32_t e = kNormals + 0x10 * k;
                const float dx = FPU_MUL_S(g.ldf(e + 0), nx), dy = FPU_MUL_S(g.ldf(e + 4), ny);
                const float dot = FPU_ADD_S(FPU_ADD_S(dx, dy), FPU_MUL_S(g.ldf(e + 8), nz));
                if (setCC(ctx, FPU_C_LT_S(asFloat(0x3F7D70A4u), dot))) // within 0.99: the same wall
                {
                    copy3(kNormals + 0x10 * k, normal);
                    g.stf(kValues + 4 * k, g.ldf(c + 0x10));
                    setReg64(ctx, 4, g.ld64(normal));
                    setReg(ctx, 5, g.ld32(normal + 8));
                    setReg(ctx, 7, 1);
                    replaced = true;
                    break;
                }
            }
            if (!replaced)
            {
                setReg(ctx, 4, kNormals + 0x10 * k);
                setReg(ctx, 5, static_cast<uint32_t>(k));
            }
        }
        if (!replaced)
        {
            const uint32_t n = g.ld32(obj + 0x14B0);
            copy3(kNormals + 0x10 * n, normal);
            setReg64(ctx, 7, g.ld64(normal));
            setReg(ctx, 8, g.ld32(normal + 8));
            g.stf(kValues + 4 * g.ld32(obj + 0x14B0), g.ldf(c + 0x10));
            g.st32(obj + 0x14B0, g.ld32(obj + 0x14B0) + 1);
        }
    }
    g.st32(obj + 0xE54, steep ? 1u : 0u);
    const uint32_t vtableCheck = g.ld32(obj + 0x34);
    const int32_t deltaCheck = static_cast<int16_t>(g.ld16(vtableCheck + 0x120));
    const uint32_t methodCheck = g.ld32(vtableCheck + 0x124);
    setReg(ctx, 3, vtableCheck);
    setReg(ctx, 2, methodCheck);
    call(rdram, ctx, runtime, methodCheck, {obj + deltaCheck});
    if (reg(ctx, 2) != 0) // the method said so
    {
        g.st32(obj + 0xCD4, 0);
        wall = false;
        ground = false;
    }
    // the position back to where it was
    if (wall || g.ld32(obj + 0xCD4) != 0)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        copy3(pos, obj + 0xC40);
        if (wall)
        {
            setReg64(ctx, 5, g.ld64(obj + 0xC40)); // a1 / a2: left by the copy
            setReg(ctx, 6, g.ld32(obj + 0xC48));
        }
        else
        {
            setReg(ctx, 4, g.ld32(obj + 0xC48)); // a0: left by the copy
        }
    }
    else
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        copy3(pos, obj + 0xC50);
        setReg64(ctx, 7, g.ld64(obj + 0xC50)); // a3 / t0: left by the copy
        setReg(ctx, 8, g.ld32(obj + 0xC58));
    }
    bool probe = g.ld32(obj + 0x1458) != 0 && g.ld32(obj + 0xCDC) != 0;
    if (probe && anyGround && g.ld32(obj + 0xE54) == 0)
        probe = false;
    if (probe)
    {
        const uint32_t scene = g.ld32(g.ld32(0x33870Cu) + 0xC);
        const uint32_t world = scene != 0 ? call(rdram, ctx, runtime, 0x178E58u, {scene}) : 0u;
        if (world != 0)
        {
            // a ray from 1 above the position to 2 below it
            copy3(to, call(rdram, ctx, runtime, 0x13C330u, {obj}));
            copy3(from, to);
            g.stf(from + 4, FPU_ADD_S(g.ldf(from + 4), 1.0f));
            g.stf(to + 4, FPU_SUB_S(g.ldf(to + 4), 2.0f));
            if (call(rdram, ctx, runtime, 0x218558u, {world, from, to, hit}) == 1 &&
                setCC(ctx, FPU_C_LT_S(asFloat(0x3F19999Au), g.ldf(hit + 0x14)))) // ground: normal y above 0.6
            {
                const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
                ctx->f[0] = g.ldf(hit + 4);
                g.stf(pos + 4, ctx->f[0]);
            }
        }
    }
    else if (ground)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        ctx->f[0] = g.ldf(obj + 0xC44);
        g.stf(pos + 4, ctx->f[0]);
    }
    ctx->f[12] = dt;
    const uint32_t vtableStep = g.ld32(obj + 0x34);
    const int32_t deltaStep = static_cast<int16_t>(g.ld16(vtableStep + 0x290));
    const uint32_t methodStep = g.ld32(vtableStep + 0x294);
    setReg(ctx, 3, vtableStep);
    setReg(ctx, 2, methodStep);
    call(rdram, ctx, runtime, methodStep, {obj + deltaStep, 0});
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
} // namespace fn_00123028

// ===== 0x123480 UpdateActions_123480 (was 00123480_UpdateActions_123480.cpp) =====
// 0x123480 UpdateActions_123480(obj, dt, force): runs obj's action state machine (the entry at obj+0x320) for a
// frame.
// The entry ticks (Tick_1A0650 (0x1A0650), _19F830 (0x19F830), UpdateParts_19FBF8 (0x19FBF8), _19F9F0 (0x19F9F0));
// then,
// while a transition fires (PickTransitionByConditions_19F630 (0x19F630)) or force is set (once), the new action
// starts:
// Call19FF28Then19FF28_126170 (0x126170), obj's method +0x280 may pick the motion (else the entry's table +0x848 at
// +0x80C; a picked one equal to +0x1A0 is none), StartAction_123820 (0x123820); mode 2 marks the range from
// GetFloatOf198_102530 (0x102530) / GetFloat4Of19C_102540 (0x102540) (MarkInRange_1A0278 (0x1A0278)); method +0xB8
// (1 for mode 2); the entry's times are kept (GetCurrentFloatC_102578 (0x102578)); after 50 rounds method +0xB0 is
// told
// 0x68BE50. With no new action method +0x280 may still switch the motion. Then method +0x288 (dt), +0xE64 / +0xC80
// when
// an action started, and the action's +0x830 compared with +0xCA8 and the answer of +0x44's method +0x48 against
// +0xCA0
// (ClearFields_126248 (0x126248)); last Aim_126098 (0x126098) with dt.
#include "ps2x_decomp.h"
namespace fn_00123480 {
PS2X_DECOMP(0x123480, UpdateActions_123480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t force = arg(ctx, 1);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xC0);
    const uint32_t picked = frame.at(0), switched = frame.at(4);
    const uint32_t entry = obj + 0x320;
    bool started = false;
    int32_t rounds = 0;
    call(rdram, ctx, runtime, 0x1A0650u, {entry});
    call(rdram, ctx, runtime, 0x19F830u, {entry, 0});
    call(rdram, ctx, runtime, 0x19FBF8u, {entry, obj});
    call(rdram, ctx, runtime, 0x19F9F0u, {entry, obj});
    for (;;)
    {
        const bool fire = call(rdram, ctx, runtime, 0x19F630u, {obj + 0x320}) != 0 || force != 0;
        if (!fire)
            break;
        call(rdram, ctx, runtime, 0x126170u, {obj});
        started = true;
        force = 0;
        g.st32(picked, 0xFFFFFFFFu);
        ++rounds;
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x280));
        const uint32_t method = g.ld32(vtable + 0x284);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, picked});
        const uint32_t chosen = reg(ctx, 2) != 0 ? 1u : 0u;
        uint32_t motion = g.ld32(picked);
        if (chosen == 0)
            motion = g.ld32(g.ld32(entry + 0x848) + g.ld32(entry + 0x80C) * 4);
        else if (g.ld32(obj + 0x1A0) == motion)
            motion = 0xFFFFFFFFu;
        call(rdram, ctx, runtime, 0x123820u, {obj, motion, chosen, 0, chosen});
        if (g.ld32(entry + 0x834) == 2)
        {
            call(rdram, ctx, runtime, 0x102530u, {obj});
            const float from = ctx->f[0];
            call(rdram, ctx, runtime, 0x102540u, {obj});
            ctx->f[13] = ctx->f[0];
            ctx->f[12] = from;
            call(rdram, ctx, runtime, 0x1A0278u, {entry});
            const uint32_t vtable2 = g.ld32(obj + 0x34);
            const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xB8));
            const uint32_t method2 = g.ld32(vtable2 + 0xBC);
            setReg(ctx, 2, vtable2);
            setReg(ctx, 3, method2);
            call(rdram, ctx, runtime, method2, {obj + delta2, 1});
        }
        else
        {
            const uint32_t vtable3 = g.ld32(obj + 0x34);
            const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0xB8));
            const uint32_t method3 = g.ld32(vtable3 + 0xBC);
            setReg(ctx, 2, vtable3);
            setReg(ctx, 3, method3);
            call(rdram, ctx, runtime, method3, {obj + delta3, 0});
        }
        call(rdram, ctx, runtime, 0x102530u, {obj});
        const float before1 = g.ldf(entry + 0x81C);
        g.stf(entry + 0x81C, ctx->f[0]);
        g.stf(entry + 0x820, before1);
        call(rdram, ctx, runtime, 0x102540u, {obj});
        const float before2 = g.ldf(entry + 0x828);
        g.stf(entry + 0x828, ctx->f[0]);
        g.stf(entry + 0x82C, before2);
        call(rdram, ctx, runtime, 0x102578u, {obj});
        g.stf(entry + 0x824, ctx->f[0]);
        call(rdram, ctx, runtime, 0x19FBF8u, {entry, obj});
        call(rdram, ctx, runtime, 0x19F830u, {entry, 0});
        if (rounds >= 50)
        {
            const uint32_t vtable4 = g.ld32(obj + 0x34);
            const int32_t delta4 = static_cast<int16_t>(g.ld16(vtable4 + 0xB0));
            const uint32_t method4 = g.ld32(vtable4 + 0xB4);
            setReg(ctx, 3, vtable4);
            setReg(ctx, 2, method4);
            call(rdram, ctx, runtime, method4, {obj + delta4, 0x68BE50u});
        }
    }
    if (!started)
    {
        g.st32(switched, 0xFFFFFFFFu);
        const uint32_t vtable5 = g.ld32(obj + 0x34);
        const int32_t delta5 = static_cast<int16_t>(g.ld16(vtable5 + 0x280));
        const uint32_t method5 = g.ld32(vtable5 + 0x284);
        setReg(ctx, 3, vtable5);
        setReg(ctx, 2, method5);
        call(rdram, ctx, runtime, method5, {obj + delta5, switched});
        const uint32_t found = reg(ctx, 2);
        const uint32_t motion = g.ld32(switched);
        setReg(ctx, 5, motion);
        if (found != 0 && g.ld32(obj + 0x1A0) != motion)
        {
            setReg(ctx, 6, 1);
            if (motion != 0xFFFFFFFFu)
            {
                call(rdram, ctx, runtime, 0x123820u, {obj, motion, 1, 1, 1});
                call(rdram, ctx, runtime, 0x102530u, {obj});
                const float before1 = g.ldf(entry + 0x81C);
                g.stf(entry + 0x81C, ctx->f[0]);
                g.stf(entry + 0x820, before1);
                call(rdram, ctx, runtime, 0x102540u, {obj});
                const float before2 = g.ldf(entry + 0x828);
                g.stf(entry + 0x828, ctx->f[0]);
                g.stf(entry + 0x82C, before2);
                call(rdram, ctx, runtime, 0x102578u, {obj});
                g.stf(entry + 0x824, ctx->f[0]);
                call(rdram, ctx, runtime, 0x19FBF8u, {entry, obj});
            }
        }
    }
    ctx->f[12] = dt;
    const uint32_t vtable6 = g.ld32(obj + 0x34);
    const int32_t delta6 = static_cast<int16_t>(g.ld16(vtable6 + 0x288));
    const uint32_t method6 = g.ld32(vtable6 + 0x28C);
    setReg(ctx, 2, vtable6);
    setReg(ctx, 3, method6);
    call(rdram, ctx, runtime, method6, {obj + delta6});
    if (started)
    {
        g.st32(obj + 0xE64, 0);
        if (g.ld32(entry + 0x83C) >> 2 & 1)
            g.st32(obj + 0xE64, 1);
        g.st32(obj + 0xC80, 0);
    }
    const uint32_t action = g.ld32(entry + 0x830);
    const uint32_t vtable7 = g.ld32(obj + 0x44 + 0x4);
    const int32_t delta7 = static_cast<int16_t>(g.ld16(vtable7 + 0x48));
    const uint32_t method7 = g.ld32(vtable7 + 0x4C);
    setReg(ctx, 3, vtable7);
    setReg(ctx, 2, method7);
    call(rdram, ctx, runtime, method7, {obj + 0x44 + delta7, obj + 0x44});
    const uint32_t busy = reg(ctx, 2);
    if (action != g.ld32(obj + 0xCA8))
    {
        g.st32(obj + 0xCA8, action);
        call(rdram, ctx, runtime, 0x126248u, {obj});
    }
    if (busy != 0)
    {
        if (g.ld32(obj + 0xCA0) == 0)
            g.st32(obj + 0xCA0, 1);
    }
    else if (g.ld32(obj + 0xCA0) != 0)
    {
        g.st32(obj + 0xCA0, 0);
        call(rdram, ctx, runtime, 0x126248u, {obj});
        g.st32(obj + 0xCA8, 0xFFFFFFFFu);
    }
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x126098u, {obj});
    retVoid(ctx);
}
} // namespace fn_00123480

// ===== 0x123820 StartAction_123820 (was 00123820_StartAction_123820.cpp) =====
// 0x123820 StartAction_123820(obj, motion, noMode, keep, flag): starts obj's motion for its current action entry
// (obj+0x320, the CurEntry98 helpers at 0x1A0808..0x1A08A0). When obj's method +0x1A8 answers under 10, the entry's
// name
// (CurEntry98Sub32_1A0828 (0x1A0828)) is looked up (FindEntry60ByName_101BA0 (0x101BA0)): an entry whose +0x5C is set
// becomes the follow-up motion, else it replaces motion (when found). With a motion the entry's speed goes to +0x1C0,
// its
// flags to +0xC88 / +0xC8C, and by its mode (+0xB54, 0 when noMode is set) it starts with _100A10 (0x100A10, mode 0),
// StartMotion_101D38 (0x101D38, mode 1) or SetField1E0_101D28 (0x101D28, mode 2); a flag bit sends obj to the lock at
// 0x6B4238 (SetField1CAndNotify_108908 (0x108908) / SetField18ClearField28_1088F8 (0x1088F8) with obj's method
// +0x140's
// two floats), and the sound entry for motion (FindEntry_106690 (0x106690) in +0xF84) is started (0x106AD0, 0x106928,
// 0x106930). A follow-up motion, unless keep is set, is started too (SetField1E4_102008 (0x102008),
// PlayAnimation_100E50
// (0x100E50) or SetAnim_101F38 (0x101F38) by the mode), its speed going to +0x1C4.
#include "ps2x_decomp.h"
namespace fn_00123820 {
PS2X_DECOMP(0x123820, StartAction_123820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), motion = arg(ctx, 1), noMode = arg(ctx, 2), keep = arg(ctx, 3);
    const uint32_t flag = arg(ctx, 4); // t0
    const Frame frame(ctx, 0xC0);
    const uint32_t entry = obj + 0x320;
    uint32_t start = motion, next = 0xFFFFFFFFu;
    g.st32(frame.at(8), keep);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1A8));
    const uint32_t method = g.ld32(vtable + 0x1AC);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t kind = reg(ctx, 2);
    setReg(ctx, 5, kind);
    if (kind < 10)
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x1A0828u, {entry});
        if (name != 0)
        {
            const uint32_t index = call(rdram, ctx, runtime, 0x101BA0u, {obj, name});
            const uint32_t record = g.ld32(obj + 0xD8) + index * 0x60;
            const uint32_t follow = index < g.ld32(obj + 0xE4) ? g.ld32(record + 0x5C) : 0u;
            if (follow != 0)
                next = index;
            else
                start = index != 0xFFFFFFFFu ? index : motion;
        }
    }
    if (start != 0xFFFFFFFFu)
    {
        const uint32_t word = call(rdram, ctx, runtime, 0x1A08A0u, {entry});
        const float time = g.ldf(entry + 0x818);
        call(rdram, ctx, runtime, 0x1A0880u, {entry});
        const float speed = ctx->f[0];
        call(rdram, ctx, runtime, 0x1A0808u, {entry});
        const int32_t mode = noMode != 0 ? 0 : static_cast<int32_t>(g.ld32(entry + 0x834));
        const uint32_t blend = (word == 1 && flag == 0) ? 0u : 1u;
        g.stf(obj + 0x1C0, speed);
        const uint32_t loop = g.ld32(entry + 0x83C) >> 1 & 1;
        g.st32(obj + 0xC88, loop);
        const uint32_t hold = g.ld32(entry + 0x83C) >> 21 & 1;
        const uint32_t chained = next != 0xFFFFFFFFu ? 1u : 0u;
        // the registers each mode's call takes, left as the game leaves them for the others
        setReg(ctx, 5, start);
        setReg(ctx, 6, blend);
        setReg(ctx, 7, loop);
        setReg(ctx, 9, chained);
        setReg(ctx, 10, hold);
        if (mode == 1)
        {
            call(rdram, ctx, runtime, 0x101D38u, {obj, start, blend, loop, 0, chained, hold});
        }
        else if (mode == 0)
        {
            ctx->f[12] = time;
            call(rdram, ctx, runtime, 0x100A10u, {obj, start, blend, loop, 0, chained, hold});
        }
        else if (mode == 2)
        {
            call(rdram, ctx, runtime, 0x101D28u, {obj});
        }
        g.st32(obj + 0xC8C, (g.ld32(entry + 0x83C) >> 9 & 1) ^ 1);
        if (g.ld16(entry + 0x83E) & 1)
        {
            const uint32_t lock = 0x6B4238u;
            const uint32_t state = g.ld32(obj + 0x44);
            if (state == 1)
            {
                call(rdram, ctx, runtime, 0x108908u, {lock, obj});
            }
            else if (state == 2)
            {
                call(rdram, ctx, runtime, 0x1088F8u, {lock, obj});
                const uint32_t vtable2 = g.ld32(obj + 0x34);
                const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x140));
                const uint32_t method2 = g.ld32(vtable2 + 0x144);
                setReg(ctx, 3, vtable2);
                setReg(ctx, 2, method2);
                call(rdram, ctx, runtime, method2, {obj + delta2, frame.at(0), frame.at(4)});
                ctx->f[0] = g.ldf(frame.at(4));
                g.stf(lock + 0x30, ctx->f[0]);
                g.stf(lock + 0x2C, g.ldf(frame.at(0)));
            }
        }
        const uint32_t sounds = obj + 0xF84;
        const uint32_t found = call(rdram, ctx, runtime, 0x106690u, {sounds, motion});
        ctx->f[12] = speed;
        if (found != 0)
        {
            call(rdram, ctx, runtime, 0x106AD0u, {sounds});
            call(rdram, ctx, runtime, 0x106928u, {sounds, word == 1 ? 0u : 1u});
            call(rdram, ctx, runtime, 0x106930u, {sounds});
        }
    }
    if (next == 0xFFFFFFFFu || g.ld32(frame.at(8)) != 0)
    {
        ret(ctx, g.ld32(frame.at(8)));
        return;
    }
    const uint32_t word2 = call(rdram, ctx, runtime, 0x1A08A0u, {entry});
    call(rdram, ctx, runtime, 0x1A0880u, {entry});
    g.stf(obj + 0x1C4, ctx->f[0]);
    const uint32_t blend2 = (word2 ^ 1) != 0 ? 1u : 0u;
    const uint32_t mode2 = g.ld32(entry + 0x834);
    setReg(ctx, 6, blend2);
    if (mode2 == 2)
    {
        call(rdram, ctx, runtime, 0x102008u, {obj, next, blend2});
    }
    else if (mode2 == 0)
    {
        ctx->f[12] = g.ldf(entry + 0x818);
        call(rdram, ctx, runtime, 0x100E50u, {obj, next, blend2});
    }
    else
    {
        call(rdram, ctx, runtime, 0x101F38u, {obj, next, blend2});
    }
    retVoid(ctx);
}
} // namespace fn_00123820

// ===== 0x123B78 Think_123B78 (was 00123b78_Think_123B78.cpp) =====
// 0x123B78 Think_123B78(obj): the AI at obj + 0x320: with the current goal g (its list +0x848 at index +0x80C)
// and the mode from the method at vtable +0x1A8 below 10, a target t = func_101BA0 (0x101BA0)(obj, func_1A0828
// (0x1A0828)(ai)) takes the goal's place (or, when obj->+0xD8 entry t (0x60 bytes) has +0x5C set, becomes the other
// choice); when the goal differs from +0x1A0 or the choice differs from +0x1A8: func_123820 (0x123820)(obj, goal, 1,
// 0, 0)
// and the three times from func_102530 (0x102530), func_102540 (0x102540), func_102578 (0x102578) move along (+0x81C
// ->
// +0x820, +0x828 -> +0x82C, +0x824)
#include "ps2x_decomp.h"
namespace fn_00123b78 {
PS2X_DECOMP(0x123B78, Think_123B78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t ai = obj + 0x320;
    const uint32_t none = 0xFFFFFFFFu;
    uint32_t goal = g.ld32(g.ld32(ai + 0x848) + g.ld32(ai + 0x80C) * 4);
    uint32_t choice = none;
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1A8));
    const uint32_t method = g.ld32(vtable + 0x1AC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 5, vtable);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t mode = static_cast<uint32_t>(reg(ctx, 2));
    setReg(ctx, 5, mode);
    setReg(ctx, 2, mode < 10 ? 1u : 0u);
    if (mode < 10)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1A0828u, {ai});
        if (found != 0)
        {
            const uint32_t t = call(rdram, ctx, runtime, 0x101BA0u, {obj, found});
            uint32_t flag = 0;
            if (t < g.ld32(obj + 0xE4))
                flag = g.ld32(g.ld32(obj + 0xD8) + t * 0x60 + 0x5C);
            setReg(ctx, 2, ~t);
            if (flag != 0)
                choice = t;
            else if (t != none)
                goal = t;
        }
    }
    bool act = false;
    if (goal != none)
    {
        setReg(ctx, 2, g.ld32(obj + 0x1A0));
        act = goal != g.ld32(obj + 0x1A0);
    }
    if (!act)
    {
        if (choice == none)
        {
            retVoid(ctx);
            return;
        }
        setReg(ctx, 2, g.ld32(obj + 0x1A8));
        if (choice == g.ld32(obj + 0x1A8))
        {
            retVoid(ctx);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x123820u, {obj, g.ld32(g.ld32(ai + 0x848) + g.ld32(ai + 0x80C) * 4), 1, 0, 0});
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
    retVoid(ctx);
}
} // namespace fn_00123b78
