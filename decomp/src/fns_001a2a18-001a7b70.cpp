// Hand-written game functions 0x1A2A18 to 0x1A7B70 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1A2A18 HandleGroupMessage_1A2A18
//   0x1A30A0 UpdateGroup_1A30A0
//   0x1A3808 UpdateLookTarget_1A3808
//   0x1A3A58 ChaseTarget_1A3A58
//   0x1A3FC0 UpdateAttack_1A3FC0
//   0x1A46B0 Toggle6F8180Pair
//   0x1A4720 VarArgsNoop_1A4720
//   0x1A4760 IsGlobal3390A0Set
//   0x1A4770 CreateGlobal_1A4770
//   0x1A47B0 GetGlobal_1A47B0
//   0x1A47C0 DestroyManager69B128_1A47C0
//   0x1A48A0 AppendToArrayC
//   0x1A48C0 RemoveValue_At8
//   0x1A4938 AddOrUpdate_1A4938
//   0x1A4998 RemoveItem_1A4998
//   0x1A4AE8 CountActiveKind2or3
//   0x1A4B50 FindAndApply_1A4B50
//   0x1A4BA0 Choose_1A4BA0
//   0x1A4C78 Pick_1A4C78
//   0x1A4D40 FindNamed_1A4D40
//   0x1A4DC8 Clear44Bytes
//   0x1A4DE8 AppendToArray4
//   0x1A4E08 RemoveValue_At0
//   0x1A4E80 FindByName48
//   0x1A4F00 Get44Of4_1A4F00
//   0x1A4F10 GlobalCtors_1A4F10
//   0x1A4F30 GlobalDtors_1A4F30
//   0x1A4F50 Return0_1A4F50
//   0x1A4F58 ReturnZero_1A4F58
//   0x1A4F68 IsBlocked_1A4F68
//   0x1A4FF0 ReadItemSettings_1A4FF0
//   0x1A5140 StaticInit_1A5140
//   0x1A51B8 Create_1A51B8
//   0x1A5210 InitItem_1A5210
//   0x1A5268 DestroyItem69B248_1A5268
//   0x1A5308 CallDoNothing_1A5308
//   0x1A5328 AddToGlobalList_1A5328
//   0x1A5358 GlobalCtors_1A5358
//   0x1A5378 GlobalDtors_1A5378
//   0x1A5398 Clear24_RetObj
//   0x1A53B8 InitFreeList_1A53B8
//   0x1A5408 InitPool_1A5408
//   0x1A5470 PopFront_1A5470
//   0x1A54A0 PushFront_1A54A0
//   0x1A54B8 Normal2D_1A54B8
//   0x1A55D8 Intersect2D_1A55D8
//   0x1A5758 Compare_1A5758
//   0x1A57C0 SetPosition0
//   0x1A57D8 SetPosition8
//   0x1A57F0 GetPart_1A57F0
//   0x1A5828 Project_1A5828
//   0x1A58D8 SetFrameStep_1A58D8
//   0x1A5920 SetFrameStepOne_1A5920
//   0x1A5940 CentreDistance_1A5940
//   0x1A5B88 DeletingDtor_69B308_1A5B88
//   0x1A5BB8 PlaceOnFloor_1A5BB8
//   0x1A5DD0 BuildTrack_1A5DD0
//   0x1A6148 ExpandPathPolygon_1A6148
//   0x1A6818 SmoothPath_1A6818
//   0x1A6EA0 DeletingDtor_69B490_1A6EA0
//   0x1A6ED0 PlaneOf_1A6ED0
//   0x1A7028 Reset_1A7028
//   0x1A7048 SetPositionAndSetup_1A7048
//   0x1A7090 SameKey_1A7090
//   0x1A70B8 DeletingDtor_69B588_1A70B8
//   0x1A70F0 InitHandle
//   0x1A7110 DoNothing_1A7110
//   0x1A7118 ReleaseAllNodes_1A7118
//   0x1A71F8 AddNode_1A71F8
//   0x1A7288 RemoveNode_1A7288
//   0x1A7320 ClearField1000
//   0x1A7358 FindCrossedEdge_1A7358
//   0x1A7678 InsideAllEdges_1A7678
//   0x1A78A8 SlideAlongEdge_1A78A8
//   0x1A7B70 PullInsideTriangle_1A7B70

// ===== 0x1A2A18 HandleGroupMessage_1A2A18 (was 001a2a18_HandleGroupMessage_1A2A18.cpp) =====
// 0x1A2A18 HandleGroupMessage_1A2A18(group, msg): a monster group's message handler. msg +0 is the message id,
// compared with five ids the game sets at run time; msg +4 is its data. The members are group +0xC.. (count +8);
// each member's brain is at member +0x1510 (its mode at brain +0x1340). "Player" below is
// [Addr6F8948_1D8030() +0x14], its position GetPart40_13C330(player).
//   [0x6BF880]: clears group +0x470 and the global 0x33909C.
//   [0x6F8880]: StepAll_1AA2B8(GetSingleton_1A9F10(), f12 = data +8), then UpdateGroup_1A30A0(group, data +0x14).
//   [0x6B4668]: every member within the radius data +0x10 of the point data +0..+8 that is not already in mode 2 or 3
//               goes to mode 2 toward the player (SetMode_1A1768(brain, 2, player position)).
//   [0x6B4608]: the member whose +0x40 part is [0x6B4250] gives a range (+0x2820..+0x2824, default 3..4); every
//               other member's +0x285C becomes the larger of it and a random value in the range (not below 0).
//   [0x6F8180]: every member faces the player: its +0x40 part gets the matrix (right, up (0, 1, 0), direction to
//               the player flattened and normalised, member position) through its virtual slot +0x38 (vtable at
//               member +0x74), then goes to mode 2 unless already in 2 or 3.
// The game builds every vector in 12-byte stack copies; they are written the same way here (the kit hashes the
// registers they leave behind).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001a2a18 {
PS2X_DECOMP(0x1A2A18, HandleGroupMessage_1A2A18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t group = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x180);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    // a 12-byte copy (ldl/ldr + lw, sdl/sdr + sw) whose two words are left in registers lo64 and hi32
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const auto setF = [&](uint32_t at, float v) { g.stf(at, v); };
    // PS2RECOMP-QUIRK: sub.s, mul.s, add.s, div.s, sqrt.s, cvt.s.w and the compares go through the PS2 float helpers
    const auto playerPosition = [&] {
        const uint32_t players = call(rdram, ctx, runtime, 0x1D8030u, {});
        setReg(ctx, 4, players != 0u ? g.ld32(players + 0x14u) : 0u);
        return call(rdram, ctx, runtime, 0x13C330u, {arg(ctx, 0)});
    };
    const auto inAttackMode = [&](uint32_t brain) { return g.ld32(brain + 0x1340u) - 2u < 2u; };
    const auto countMembers = [&] { return g.ld32(group + 8u); };

    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    setReg(ctx, 3, 0x6C0000u);
    if (id == g.ld32(0x6BF880u))
    {
        g.st32(group + 0x470u, 0u);
        setReg(ctx, 2, 0x340000u);
        g.st32(0x33909Cu, 0u);
        return retVoid(ctx);
    }
    setReg(ctx, 3, g.ld32(0x6F8880u));
    setReg(ctx, 2, 0x6B0000u);
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t data = g.ld32(msg + 4u);
        const uint32_t which = g.ld32(data + 0x14u);
        const uint32_t singleton = call(rdram, ctx, runtime, 0x1A9F10u, {group, msg, id});
        f[12] = g.ldf(data + 8u);
        call(rdram, ctx, runtime, 0x1AA2B8u, {singleton});
        f[12] = g.ldf(data + 8u);
        call(rdram, ctx, runtime, 0x1A30A0u, {group, which});
        return retVoid(ctx);
    }
    setReg(ctx, 3, g.ld32(0x6B4668u));
    if (id == g.ld32(0x6B4668u))
    {
        // members near a point go after the player
        const uint32_t data = g.ld32(msg + 4u);
        if (data == 0u)
            return retVoid(ctx);
        const uint32_t players = call(rdram, ctx, runtime, 0x1D8030u, {group, msg, id});
        if ((players != 0u ? g.ld32(players + 0x14u) : 0u) == 0u)
            return retVoid(ctx);
        const float radius = g.ldf(data + 0x10u);
        setReg(ctx, 2, countMembers());
        const float radius2 = mul_s(radius, radius);
        f[0] = radius;
        if (countMembers() == 0u)
            return retVoid(ctx);
        for (uint32_t i = 0; i < countMembers(); ++i)
        {
            const uint32_t member = g.ld32(group + 0xCu + 4u * i);
            setReg(ctx, 4, member);
            if (member == 0u)
                continue;
            const uint32_t brain = member + 0x1510u;
            if (inAttackMode(brain))
                continue;
            const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {member + 0x40u});
            copy12(sp(0u), at, 3, 4);
            f[1] = sub_s(g.ldf(sp(0u)), g.ldf(data));
            f[2] = sub_s(g.ldf(sp(4u)), g.ldf(data + 4u));
            f[3] = sub_s(g.ldf(sp(8u)), g.ldf(data + 8u));
            setF(sp(0x20u), f[1]);
            setF(sp(0x24u), f[2]);
            setF(sp(0x28u), f[3]);
            copy12(sp(0x10u), sp(0x20u), 7, 2);
            f[0] = mul_s(g.ldf(sp(0x10u)), g.ldf(sp(0x10u)));
            f[2] = mul_s(g.ldf(sp(0x14u)), g.ldf(sp(0x14u)));
            f[1] = mul_s(g.ldf(sp(0x18u)), g.ldf(sp(0x18u)));
            f[0] = add_s(f[0], f[2]);
            f[0] = add_s(f[0], f[1]);
            if (!le_s(f[0], radius2))
                continue;
            const uint32_t target = playerPosition();
            call(rdram, ctx, runtime, 0x1A1768u, {brain, 2u, target});
        }
        setReg(ctx, 2, 0u);
        return retVoid(ctx);
    }
    setReg(ctx, 3, g.ld32(0x6B4608u));
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6B4608u))
    {
        // spread the other members' +0x285C randomly over the current member's range
        const uint32_t count = countMembers();
        uint32_t current = 0xFFFFFFFFu;
        float low = 3.0f, high = 4.0f;
        uint32_t i = 0;
        setReg(ctx, 5, 0u);
        setReg(ctx, 8, count); // t0
        if (count != 0u)
        {
            setReg(ctx, 7, count);
            setReg(ctx, 9, 0x6B4238u); // t1
            for (; i < count; ++i)
            {
                const uint32_t member = g.ld32(group + 0xCu + 4u * i);
                setReg(ctx, 4, member);
                if (member == 0u)
                    continue;
                setReg(ctx, 3, g.ld32(0x6B4250u));
                if (member + 0x40u != g.ld32(0x6B4250u))
                    continue;
                high = g.ldf(member + 0x2824u);
                current = i;
                low = g.ldf(member + 0x2820u);
            }
            setReg(ctx, 5, i);
            setReg(ctx, 6, group + 0xCu + 4u * i);
            setReg(ctx, 2, 0u);
        }
        else
            setReg(ctx, 2, 0u);
        if (count == 0u)
            return retVoid(ctx);
        const float scale = fbits(0x30000000u); // 1 / 2^31
        for (uint32_t j = 0; j < countMembers(); ++j)
        {
            const uint32_t member = g.ld32(group + 0xCu + 4u * j);
            if (member == 0u || j == current)
                continue;
            const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}));
            f[0] = cvtsw(r);
            g.st32(sp(0xC0u), 0u);
            f[2] = sub_s(high, low);
            f[1] = g.ldf(sp(0xC0u));
            f[0] = mul_s(f[0], scale);
            f[0] = mul_s(f[0], f[2]);
            f[0] = add_s(low, f[0]);
            setF(sp(0xC4u), f[0]);
            f[1] = g.ldf(lt_s(f[1], f[0]) ? sp(0xC4u) : sp(0xC0u));
            setF(sp(0xC4u), f[1]);
            const uint32_t spread = member + 0x285Cu;
            f[0] = g.ldf(spread);
            f[0] = g.ldf(lt_s(f[0], f[1]) ? sp(0xC4u) : spread);
            setF(spread, f[0]);
        }
        setReg(ctx, 2, 0u);
        return retVoid(ctx);
    }
    setReg(ctx, 3, g.ld32(0x6F8180u));
    if (id != g.ld32(0x6F8180u))
        return retVoid(ctx);

    // every member faces the player
    {
        const uint32_t players = call(rdram, ctx, runtime, 0x1D8030u, {group, msg, id});
        if ((players != 0u ? g.ld32(players + 0x14u) : 0u) == 0u)
            return retVoid(ctx);
    }
    setReg(ctx, 2, countMembers());
    if (countMembers() == 0u)
        return retVoid(ctx);
    for (uint32_t i = 0; i < countMembers(); ++i)
    {
        const uint32_t slot = group + 0xCu + 4u * i;
        if (g.ld32(slot) == 0u)
            continue;
        const uint32_t target = playerPosition();
        copy12(sp(0u), target, 5, 6);
        const uint32_t member = g.ld32(slot);
        const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {member + 0x40u});
        copy12(sp(0x10u), at, 4, 5);
        // up (0, 1, 0), forward (0, 0, 1), right (1, 0, 0)
        g.st32(sp(0x20u), 0u);
        setF(sp(0x24u), 1.0f);
        g.st32(sp(0x28u), 0u);
        g.st32(sp(0x30u), 0u);
        g.st32(sp(0x34u), 0u);
        setF(sp(0x38u), 1.0f);
        setF(sp(0x40u), 1.0f);
        g.st32(sp(0x44u), 0u);
        g.st32(sp(0x48u), 0u);
        // the direction to the player, flattened (y = 0)
        f[3] = g.ldf(sp(0x10u));
        f[1] = sub_s(g.ldf(sp(0u)), f[3]);
        f[4] = g.ldf(sp(0x14u));
        f[0] = g.ldf(sp(8u));
        f[3] = g.ldf(sp(0x18u));
        f[2] = sub_s(g.ldf(sp(4u)), f[4]);
        setF(sp(0x70u), f[1]);
        f[0] = sub_s(f[0], f[3]);
        setF(sp(0x74u), f[2]);
        setF(sp(0x78u), f[0]);
        copy12(sp(0x60u), sp(0x70u), 2, 3);
        g.st32(sp(0x70u), 0u);
        g.st32(sp(0x74u), 0u);
        setF(sp(0x78u), 1.0f);
        g.st32(sp(0x64u), 0u);
        // normalise it; a zero direction becomes (0, 0, 1)
        const float zero = g.ldf(sp(0x64u));
        f[0] = mul_s(g.ldf(sp(0x60u)), g.ldf(sp(0x60u)));
        f[1] = mul_s(g.ldf(sp(0x68u)), g.ldf(sp(0x68u)));
        f[0] = add_s(f[0], zero);
        f[0] = add_s(f[0], f[1]);
        if (eq_s(f[0], zero))
            copy12(sp(0x60u), sp(0x70u), 6, 7);
        else
        {
            call(rdram, ctx, runtime, 0x1190B0u, {sp(0x60u), sp(0x60u)}); // Dot3
            f[0] = sqrt_s(f[0]);
            f[3] = f[0];
            if (lt_s(zero, f[0]))
                f[3] = div_s(1.0f, f[0]);
            f[0] = g.ldf(sp(0x60u));
            f[1] = g.ldf(sp(0x64u));
            f[2] = g.ldf(sp(0x68u));
            f[0] = mul_s(f[0], f[3]);
            f[1] = mul_s(f[1], f[3]);
            f[2] = mul_s(f[2], f[3]);
            setF(sp(0x60u), f[0]);
            setF(sp(0x64u), f[1]);
            setF(sp(0x68u), f[2]);
        }
        copy12(sp(0x50u), sp(0x60u), 4, 5);
        copy12(sp(0x30u), sp(0x50u), 2, 3);
        // right = up x forward
        {
            const float ux = g.ldf(sp(0x20u)), uy = g.ldf(sp(0x24u)), uz = g.ldf(sp(0x28u));
            const float fx = g.ldf(sp(0x30u)), fy = g.ldf(sp(0x34u)), fz = g.ldf(sp(0x38u));
            f[7] = mul_s(uz, fy);
            f[5] = mul_s(uy, fz);
            f[0] = mul_s(ux, fy);
            f[4] = mul_s(uy, fx);
            f[2] = mul_s(uz, fx);
            f[1] = mul_s(ux, fz);
            f[3] = fx;
            f[6] = fz;
            f[5] = sub_s(f[5], f[7]);
            f[0] = sub_s(f[0], f[4]);
            f[2] = sub_s(f[2], f[1]);
            setF(sp(0x40u), f[5]);
            setF(sp(0x48u), f[0]);
            setF(sp(0x44u), f[2]);
        }
        // the matrix rows at sp +0x80: right, up, forward, position
        copy12(sp(0x90u), sp(0x20u), 6, 7);
        copy12(sp(0xA0u), sp(0x30u), 4, 5);
        copy12(sp(0x80u), sp(0x40u), 2, 3);
        copy12(sp(0xB0u), sp(0x10u), 7, 2);
        const uint32_t self = g.ld32(slot);
        const uint32_t part = self + 0x40u;
        const uint32_t vtable = g.ld32(self + 0x74u);
        const uint32_t fn = g.ld32(vtable + 0x3Cu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 7, part);
        setReg(ctx, 6, fn);
        call(rdram, ctx, runtime, fn,
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x38u))), sp(0x80u), fn, part});
        const uint32_t brain = g.ld32(slot) + 0x1510u;
        if (inAttackMode(brain))
            continue;
        const uint32_t player = playerPosition();
        call(rdram, ctx, runtime, 0x1A1768u, {brain, 2u, player});
    }
    setReg(ctx, 2, 0u);
    retVoid(ctx);
}
} // namespace fn_001a2a18

// ===== 0x1A30A0 UpdateGroup_1A30A0 (was 001a30a0_UpdateGroup_1A30A0.cpp) =====
// 0x1A30A0 UpdateGroup_1A30A0(group, target, f12 dt): one step of a group of AIs (+8 members from +0xC, each
// with its AI at +0x1510) against target (taken as none when its +0xBDC is not above 0). Sets the group's alert
// level +0x474: 1 when the thing at *0x33870C has a +0xC whose +0x88 is clear, else 2 when target's +0x1988 is set
// and its +0x198C clear, else 0. A member takes part when it has a cell (+0x1280 set, +0x1274 not 0xFFFF) or
// +0x2D5C, its +0x133C is set, its +0x84 object's +0xB0 / +0xB4 method answers 0 and *0x3390B0 is clear: then
// UpdateFlicker_1A1C18, and (seeing the target) a switch to mode 2 (chase: its +0xC7C, or IsInSenseRange_1A15A8
// when not already chasing or attacking) or, chasing / attacking without +0xC7C, back to mode 0 once
// InReach_1A24A8. Every member's facing is flattened and normalized (or (0, 0, 1)); taking part, its mode
// (+0x1340: 0 Choose_1A4BA0, 1 UpdateLookTarget_1A3808, 2 ChaseTarget_1A3A58, 3 UpdateAttack_1A3FC0) turns it and
// sets a speed, dropped to 0 for a turn sharper than cos(15 degrees) (worked out once into *0x6F8178). The result
// goes to the member's move block *(+0x2AA8): +0x78 1 or 0, +0x4C the speed, +0x3C / +0x44 the direction (x, z)
// twice. The debug-print calls (VarArgsNoop_1A4720) are kept.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a30a0 {
PS2X_DECOMP(0x1A30A0, UpdateGroup_1A30A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0);
    uint32_t target = arg(ctx, 1);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x140);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(dst + o, g.ld32(src + o));
    };
    auto part40 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C330u, {obj}); };
    auto part30 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C3C0u, {obj}); };
    // v flattened (y 0) and normalized; (0, 0, 1) (copied from fallback) when it has no length
    auto flatten = [&](uint32_t v, uint32_t fallback) {
        g.st32(fallback, 0);
        g.st32(fallback + 4, 0);
        g.stf(fallback + 8, 1.0f);
        g.st32(v + 4, 0);
        const float x = g.ldf(v), z = g.ldf(v + 8);
        if (setCC(ctx, FPU_C_EQ_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), 0.0f), FPU_MUL_S(z, z)), 0.0f)))
        {
            copy3(v, fallback);
            return;
        }
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), k));
    };
    auto debugPrint = [&](uint32_t format, uint32_t value) {
        if (g.ld32(0x3390A4u) != 0)
            call(rdram, ctx, runtime, 0x1A4720u, {format, value});
    };

    if (target != 0)
    {
        ctx->f[0] = 0.0f; // (f0 left at the 0 compared with)
        if (setCC(ctx, FPU_C_LE_S(g.ldf(target + 0xBDC), 0.0f)))
            target = 0;
    }
    g.st32(group + 0x474, 0);
    const uint32_t watcher = g.ld32(0x33870Cu), watched = watcher != 0 ? g.ld32(watcher + 0xC) : 0u;
    if (watched != 0 && g.ld32(watched + 0x88) == 0)
        g.st32(group + 0x474, 1);
    else if (target != 0 && g.ld32(target + 0x1988) != 0 && g.ld32(target + 0x198C) == 0)
        g.st32(group + 0x474, 2);
    debugPrint(0x69B0F0u, g.ld32(0x3390B8u + 4 * g.ld32(group + 0x474))); // the level's name
    for (uint32_t i = 0; i < g.ld32(group + 8); ++i)
    {
        const uint32_t member = g.ld32(group + 0xC + 4 * i), ai = member + 0x1510, body = member + 0x40;
        bool active = true;
        const bool inCell = g.ld32(ai + 0x1280) != 0 && g.ld16(ai + 0x1274) != 0xFFFF;
        if (!inCell && g.ld32(member + 0x2D5C) == 0)
        {
            debugPrint(0x69B100u, i);
            active = false;
        }
        if (g.ld32(ai + 0x133C) == 0)
            active = false;
        else
        {
            const uint32_t vtable = g.ld32(member + 0x88);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
            setReg(ctx, 5, member + 0x84);
            const uint32_t busy = call(rdram, ctx, runtime, g.ld32(vtable + 0xB4), {member + 0x84 + delta});
            if (busy != 0 || g.ld32(0x3390B0u) != 0)
                active = false;
        }
        const uint32_t myPos = at(0), dir = at(0x10), facing = at(0x20), targetPos = at(0x30), speed = at(0x70);
        if (active)
        {
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x1A1C18u, {ai, member});
            const uint32_t points = ai + 0x1E0;
            if (g.ld32(0x3390ACu) != 0) // a debug draw's set-up, with nothing drawn
                for (uint32_t k = 0; k < g.ld32(points + 0x1000); ++k)
                {
                    copy3(at(0), points + 0x10 * k);
                    g.st8(at(0x10), 0);
                    g.st8(at(0x11), 0xFF);
                    g.st8(at(0x12), 0);
                    g.st8(at(0x13), 0xFF);
                }
            copy3(myPos, part40(body));
            copy3(facing, part30(body));
            if (target != 0)
            {
                copy3(targetPos, part40(target));
                const uint32_t mode = g.ld32(ai + 0x1340);
                if (mode - 2 < 2) // chasing or attacking: back to mode 0 once in reach
                {
                    if (g.ld32(body + 0xC7C) == 0 &&
                        call(rdram, ctx, runtime, 0x1A24A8u, {ai, g.ld32(group + 0x474), myPos, targetPos}) != 0)
                        call(rdram, ctx, runtime, 0x1A1768u, {ai, 0, 0});
                }
                else
                {
                    bool sees = g.ld32(body + 0xC7C) != 0;
                    if (!sees)
                    {
                        const uint32_t scaled = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(target + 0x187C))) ? 1u : 0u;
                        sees = call(rdram, ctx, runtime, 0x1A15A8u,
                                    {ai, g.ld32(group + 0x474), myPos, facing, targetPos, scaled}) != 0;
                    }
                    if (sees)
                        call(rdram, ctx, runtime, 0x1A1768u, {ai, 2, part40(target)});
                }
            }
        }
        g.stf(speed, 0.0f);
        copy3(dir, part30(body));
        flatten(dir, facing);
        copy3(at(0), dir);
        copy3(dir, at(0));
        if (active)
        {
            const uint32_t mode = g.ld32(ai + 0x1340);
            static const uint32_t kModes[4] = {0x1A4BA0u, 0x1A3808u, 0x1A3A58u, 0x1A3FC0u};
            if (mode < 4)
            {
                ctx->f[12] = dt;
                call(rdram, ctx, runtime, kModes[mode], {group, target, member, dir, speed});
            }
            if (g.ld32(0x6F817Cu) == 0)
            {
                ctx->f[12] = asFloat(0x3E860A92u); // 15 degrees
                call(rdram, ctx, runtime, 0x26C3A0u, {});
                g.stf(0x6F8178u, ctx->f[0]);
                g.st32(0x6F817Cu, 1);
            }
            auto along = [&](uint32_t o) { return FPU_MUL_S(g.ldf(at(0) + o), g.ldf(dir + o)); };
            if (setCC(ctx, FPU_C_LT_S(FPU_ADD_S(FPU_ADD_S(along(0), along(4)), along(8)), g.ldf(0x6F8178u))))
                g.st32(speed, 0); // too sharp a turn
        }
        const uint32_t flat = at(0x50);
        copy3(flat, dir);
        flatten(flat, at(0x60));
        copy3(at(0x40), flat);
        const uint64_t firstTwo = g.ldu64(at(0x40));
        copy3(dir, at(0x40));
        g.st32(facing, g.ld32(dir));
        g.st32(facing + 4, g.ld32(dir + 8));
        const uint32_t move = g.ld32(member + 0x2AA8);
        g.stf(move + 0x78, setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(speed))) ? 1.0f : 0.0f);
        g.st32(g.ld32(member + 0x2AA8) + 0x4C, g.ld32(speed));
        for (uint32_t o : {0x3Cu, 0x44u})
        {
            const uint32_t to = g.ld32(member + 0x2AA8) + o;
            g.stu64(at(0x40), g.ldu64(facing));
            g.st32(to, g.ld32(at(0x40)));
            g.st32(to + 4, g.ld32(at(0x44)));
        }
        ctx->f[0] = g.ldf(speed);
        setReg64(ctx, 6, firstTwo); // a2 / a3 / t0: left by the copies
        setReg64(ctx, 7, g.ldu64(facing));
        setReg64(ctx, 8, g.ldu64(facing));
    }
    setReg(ctx, 2, 4 * g.ld32(group + 8)); // v0 as the game leaves it (0 with no members)
    retVoid(ctx);
}
} // namespace fn_001a30a0

// ===== 0x1A3808 UpdateLookTarget_1A3808 (was 001a3808_UpdateLookTarget_1A3808.cpp) =====
// 0x1A3808 UpdateLookTarget_1A3808(player, unused, actor, arg, out): runs the look controller actor +0x1510 with
// 0x1A1DF8(look, actor, arg) (when it reports a change, *out = 0.5). Measures from the current target *(look +0x1350)
// (position 0x13C330(target)) to the actor's +0x40 (0x13C330 again); within sqrt(2) the look time +0x1348 becomes
// a random value between the target's +0x50 and +0x54 (0x316030() * 2^-31): above 0 it starts with 0x1A1768(look,
// 0, 0). Otherwise it picks a new target with 0x1A4C78(player, look): moves the target reference counts +0x58 (the
// old one down, not below 0, the new one up) and aims at it (0x1A25A8(look, &position)); with none it stops
// (0x1A1768(look, 0, 0)) and drops the old target.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a3808 {
PS2X_DECOMP(0x1A3808, UpdateLookTarget_1A3808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), actor = arg(ctx, 2), out = arg(ctx, 4);
    Frame f(ctx, 0xA0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x80u, 0x70u, 0x60u, 0x50u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x40u), reg64(ctx, 31));
        g.stf(f.at(0x90u), ctx->f[20]);
        g.stf(f.at(0x98u), ctx->f[21]);
    }
    const uint32_t look = actor + 0x1510u;
    if (call(rdram, ctx, runtime, 0x1A1DF8u, {look, actor, arg(ctx, 3)}) != 0)
        g.stf(out, 0.5f);
    const uint32_t target = g.ld32(look + 0x1350u);
    auto copy12 = [&](uint32_t to, uint32_t from) // as ldl/ldr + lw: 8 bytes, then the last word
    {
        const uint64_t xy = g.ld64(from);
        const uint32_t z = g.ld32(from + 8u);
        g.st64(to, xy);
        g.st32(to + 8u, z);
        return std::pair<uint64_t, uint32_t>(xy, z);
    };
    uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {target});
    const auto first = copy12(f.at(0), pos);
    setReg(ctx, 5, first.second);
    pos = call(rdram, ctx, runtime, 0x13C330u, {actor + 0x40u});
    const auto second = copy12(f.at(0x10u), pos);
    g.stf(f.at(0x30u), FPU_SUB_S(g.ldf(f.at(0)), g.ldf(f.at(0x10u))));
    g.stf(f.at(0x34u), FPU_SUB_S(g.ldf(f.at(4u)), g.ldf(f.at(0x14u))));
    g.stf(f.at(0x38u), FPU_SUB_S(g.ldf(f.at(8u)), g.ldf(f.at(0x18u))));
    const auto d = copy12(f.at(0x20u), f.at(0x30u));
    const float dx = g.ldf(f.at(0x20u)), dy = g.ldf(f.at(0x24u)), dz = g.ldf(f.at(0x28u));
    const float dist2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    ctx->f[0] = dist2;
    ctx->f[1] = FPU_MUL_S(dz, dz);
    ctx->f[2] = FPU_MUL_S(dy, dy);
    ctx->f[3] = 2.0f;
    setReg64(ctx, 6, d.first);
    setReg(ctx, 7, d.second);
    setReg64(ctx, 8, second.first);
    if (!setCC(ctx, FPU_C_LE_S(dist2, 2.0f)))
    {
        retVoid(ctx); // v0 as the last 0x13C330 left it
        return;
    }
    const float lo = g.ldf(target + 0x50u), hi = g.ldf(target + 0x54u);
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}));
    const float time = FPU_ADD_S(lo, FPU_MUL_S(FPU_MUL_S(static_cast<float>(r), asFloat(0x30000000u)), FPU_SUB_S(hi, lo)));
    if (setCC(ctx, FPU_C_LT_S(0.0f, time)))
    {
        call(rdram, ctx, runtime, 0x1A1768u, {look, 0, 0});
        g.stf(look + 0x1348u, time);
        retVoid(ctx);
        return;
    }
    auto release = [&](uint32_t t) -> uint32_t
    {
        const uint32_t n = g.ld32(t + 0x58u) - 1u;
        g.st32(t + 0x58u, n);
        if (static_cast<int32_t>(n) < 0)
            g.st32(t + 0x58u, 0);
        return n;
    };
    const uint32_t next = call(rdram, ctx, runtime, 0x1A4C78u, {player, look});
    if (next == 0)
    {
        call(rdram, ctx, runtime, 0x1A1768u, {look, 0, 0});
        const uint32_t old = g.ld32(look + 0x1350u);
        if (old == 0)
        {
            g.st32(look + 0x1350u, 0);
            retVoid(ctx);
            return;
        }
        const uint32_t n = release(old);
        g.st32(look + 0x1350u, 0);
        ret(ctx, n);
        return;
    }
    if (const uint32_t old = g.ld32(look + 0x1350u); old != 0)
        release(old);
    g.st32(look + 0x1350u, next);
    g.st32(next + 0x58u, g.ld32(next + 0x58u) + 1u);
    pos = call(rdram, ctx, runtime, 0x13C330u, {next});
    const auto aim = copy12(f.at(0x30u), pos);
    setReg(ctx, 6, aim.second);
    call(rdram, ctx, runtime, 0x1A25A8u, {look, f.at(0x30u)});
    retVoid(ctx);
}
} // namespace fn_001a3808

// ===== 0x1A3A58 ChaseTarget_1A3A58 (was 001a3a58_ChaseTarget_1A3A58.cpp) =====
// 0x1A3A58 ChaseTarget_1A3A58(unused, target, self, outDir, outSpeed, f12 lead): one step of the AI (self
// +0x1510) chasing target. No target: SetMode_1A1768(ai, 0, 0). Else aims at the target's position (GetPart40),
// led (lead > 0) by half its flattened facing x +0x1500 / lead; with no spot picked (+0x1390 = -1) and no time
// left (+0x134C not > 0) picks one (ChooseSpawnPoint_1A1898 with the target's +0x178/+0x17C method's answer;
// +0x13A0 = self +0x27F0 + 0x1C x spot). While no one has done it yet (*0x33909C), a spot in range
// (InRangeXZ_1A27D8) the way to which is clear (IsBlocked_1A4F68, or self +0x2D84 = 0) starts mode 3 (+0x1394 = 1,
// *0x33909C = 1). Otherwise: within the two GetFloat4C_125D68 radii + 0.25, stops (Reset_1A2698, outDir = the way
// to the target normalized, outSpeed 0); else MoveTo_1A25A8 the target's position and, when
// GetChaseDirection_1A1DF8 gives a way, outSpeed 1. Last, a spot whose +0x12E0 is above 0 is given up when +0x13A0
// is not (RandRangeMax134C_1A2370 for spots 0..2, +0x1394 = 0, +0x1390 = -1). v0 and f0 are left as the game
// leaves them.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a3a58 {
PS2X_DECOMP(0x1A3A58, ChaseTarget_1A3A58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t target = arg(ctx, 1), self = arg(ctx, 2), outDir = arg(ctx, 3), outSpeed = arg(ctx, 4);
    const float lead = ctx->f[12];
    const Frame frame(ctx, 0x140);
    const uint32_t ai = self + 0x1510, body = self + 0x40;
    const uint32_t targetPos = frame.at(0), myPos = frame.at(0x10), myFacing = frame.at(0x20), spotAim = frame.at(0x30);
    const uint32_t aim = frame.at(0x40), v50 = frame.at(0x50), v60 = frame.at(0x60), v70 = frame.at(0x70);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto part40 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C330u, {obj}); };
    auto part30 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C3C0u, {obj}); };
    auto mode = [&]() { return g.ld32(ai + 0x1390); };
    // the end: a picked spot with a time (+0x12E0) is given up once +0x13A0 runs out
    auto finish = [&]() {
        const uint32_t spot = mode();
        if (spot == 0xFFFFFFFFu)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t entry = ai + 0x1C * spot;
        ctx->f[0] = g.ldf(entry + 0x12E0);
        if (!setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])))
        {
            ret(ctx, entry);
            return;
        }
        ctx->f[0] = g.ldf(ai + 0x13A0);
        if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])))
        {
            ret(ctx, 1);
            return;
        }
        if (spot < 3)
        {
            ctx->f[13] = g.ldf(entry + 0x12DC);
            ctx->f[12] = g.ldf(entry + 0x12D8);
            call(rdram, ctx, runtime, 0x1A2370u, {ai});
        }
        g.st32(ai + 0x1394, 0);
        g.st32(ai + 0x1390, 0xFFFFFFFFu);
        ret(ctx, 0xFFFFFFFFu);
    };

    if (target == 0)
    {
        call(rdram, ctx, runtime, 0x1A1768u, {ai, 0, 0});
        finish();
        return;
    }
    copy3(targetPos, part40(target), 3, 5);
    copy3(myPos, part40(body), 8, 3);
    copy3(myFacing, part30(body), 7, 8);
    g.stf(aim, 0.0f);
    g.stf(aim + 4, 0.0f);
    g.stf(aim + 8, 0.0f);
    copy3(aim, part40(target), 5, 6);
    if (setCC(ctx, FPU_C_LT_S(0.0f, lead))) // lead the target by half its (flattened) facing x its +0x1500 / lead
    {
        float k = g.ldf(target + 0x1500);
        copy3(v50, part30(target), 3, 4);
        k = FPU_MUL_S(k, FPU_DIV_S(1.0f, lead));
        const float x = FPU_MUL_S(g.ldf(v50), k), y = FPU_MUL_S(k, 0.0f), z = FPU_MUL_S(g.ldf(v50 + 8), k);
        g.stf(v50, x);
        g.stf(v50 + 4, y);
        g.stf(v50 + 8, z);
        g.stf(v70, FPU_MUL_S(x, 0.5f));
        g.stf(v70 + 8, FPU_MUL_S(z, 0.5f));
        g.stf(v70 + 4, FPU_MUL_S(y, 0.5f));
        copy3(v60, v70, 7, 8);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(aim + o, FPU_ADD_S(g.ldf(aim + o), g.ldf(v60 + o)));
    }
    copy3(spotAim, aim, 4, 5);
    if (mode() == 0xFFFFFFFFu && !setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(ai + 0x134C))))
    {
        const uint32_t vtable = g.ld32(target + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x178));
        const uint32_t picked = call(rdram, ctx, runtime, g.ld32(vtable + 0x17C), {target + delta});
        call(rdram, ctx, runtime, 0x1A1898u, {ai, myPos, myFacing, spotAim, picked});
        g.stf(ai + 0x13A0, g.ldf(self + 0x27F0 + 0x1C * mode()));
    }
    if (g.ld32(0x33909Cu) == 0 && call(rdram, ctx, runtime, 0x1A27D8u, {ai, mode(), myPos, spotAim}) != 0)
    {
        bool clear = true; // (no check when self +0x2D84 is 0)
        if (g.ld32(self + 0x2D84) != 0)
        {
            copy3(aim, part40(target), 5, 6);
            copy3(v50, part40(body), 3, 6);
            ctx->f[12] = 1.0f;
            clear = call(rdram, ctx, runtime, 0x1A4F68u, {aim, v50}) != 0;
        }
        if (clear)
        {
            call(rdram, ctx, runtime, 0x1A1768u, {ai, 3, spotAim});
            g.st32(ai + 0x1394, 1);
            g.st32(0x33909Cu, 1);
            finish();
            return;
        }
    }
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(v50 + o, FPU_SUB_S(g.ldf(targetPos + o), g.ldf(myPos + o)));
    copy3(aim, v50, 2, 3);
    const float x = g.ldf(aim), y = g.ldf(aim + 4), z = g.ldf(aim + 8);
    const float distSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    call(rdram, ctx, runtime, 0x125D68u, {body});
    float reach = ctx->f[0];
    call(rdram, ctx, runtime, 0x125D68u, {target});
    reach = FPU_ADD_S(FPU_ADD_S(reach, ctx->f[0]), 0.25f);
    reach = FPU_MUL_S(reach, reach);
    if (setCC(ctx, FPU_C_LE_S(distSq, reach))) // close enough: stop, facing the target
    {
        call(rdram, ctx, runtime, 0x1A2698u, {ai});
        call(rdram, ctx, runtime, 0x1190B0u, {aim, aim});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(aim + o, FPU_MUL_S(g.ldf(aim + o), k));
        ctx->f[0] = g.ldf(aim);
        copy3(outDir, aim, 6, 7);
        g.st32(outSpeed, 0);
    }
    else
    {
        copy3(v50, targetPos, 3, 6);
        call(rdram, ctx, runtime, 0x1A25A8u, {ai, v50});
        ctx->f[12] = lead;
        if (call(rdram, ctx, runtime, 0x1A1DF8u, {ai, self, outDir}) != 0)
        {
            ctx->f[0] = 1.0f;
            g.stf(outSpeed, 1.0f);
        }
    }
    finish();
}
} // namespace fn_001a3a58

// ===== 0x1A3FC0 UpdateAttack_1A3FC0 (was 001a3fc0_UpdateAttack_1A3FC0.cpp) =====
// 0x1A3FC0 UpdateAttack_1A3FC0(group, target, self, outDir, f12 lead): one step of an AI (self +0x1510)
// attacking target from its spot (+0x1390; slot 3 for spot 1, 0 for spot 2, else 2 in the table *(self +0x2AA8)
// +0x50). Writes outDir: the flattened, normalized way to the target's position, led (lead > 0) by half its
// flattened facing x +0x1500 / lead. Then by the stage (+0x1394), unless the time +0x134C is above 0 (which ends
// it): 1, in range (InRangeXZ_1A27D8) and facing (Facing_1A26C0): stage 2 (slot 1.0, group +0x470 = 1.5); not in
// range ends it. 2: when the body's +0x178/+0x17C method says so, stage 3 (slot 0, +0x1370 / +0x1380 = 0 when
// +0x1330 is set on spot 2, else the facing and outDir); otherwise group +0x470 counts down by lead and ends it at
// 0. 3: ends it, as lost, once the method says no. Ending clears the slot; lost, each group member (+0xC, +8 of
// them) gets a time of at least a random one between this spot's +0x12D8 and +0x12DC (rand_316030); else, with no
// time left, RandRangeMax134C_1A2370 for spots 0..2. Then stage 0, spot -1, SetMode_1A1768(ai, 2, the target's
// position or 0) and *0x33909C = 0. No target ends it at once (SetMode_1A1768(ai, 0, 0) first). v0 and f0 are left
// as the game leaves them.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a3fc0 {
PS2X_DECOMP(0x1A3FC0, UpdateAttack_1A3FC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0), target = arg(ctx, 1), self = arg(ctx, 2), outDir = arg(ctx, 3);
    const float lead = ctx->f[12];
    const Frame frame(ctx, 0x170);
    const uint32_t ai = self + 0x1510, body = self + 0x40;
    const uint32_t targetPos = frame.at(0), targetFacing = frame.at(0x10);
    const uint32_t myPos = frame.at(0x20), myFacing = frame.at(0x30);
    const uint32_t aim = frame.at(0x40), way = frame.at(0x50), v60 = frame.at(0x60), v70 = frame.at(0x70);
    const uint32_t v80 = frame.at(0x80), zero = frame.at(0x90), pickAt = frame.at(0x94);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto part40 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C330u, {obj}); };
    auto part30 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C3C0u, {obj}); };
    auto bodyMethod = [&]() { // the body's +0x178 / +0x17C method
        const uint32_t vtable = g.ld32(self + 0x74); // (the body's +0x34)
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x178));
        return call(rdram, ctx, runtime, g.ld32(vtable + 0x17C), {body + delta});
    };
    const uint32_t spot = g.ld32(ai + 0x1390);
    const uint32_t slot = spot == 1 ? 3u : spot == 2 ? 0u : 2u;
    const bool timed = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(ai + 0x134C)));
    bool ended = timed, lost = false;
    g.st32(frame.at(0x98), outDir);
    g.st32(frame.at(0x9C), 0);
    if (target == 0)
    {
        call(rdram, ctx, runtime, 0x1A1768u, {ai, 0, 0});
        ended = true;
    }
    else
    {
        g.st32(frame.at(0xA0), body);
        copy3(targetPos, part40(target), 3, 5);
        copy3(targetFacing, part30(target), 3, 5);
        copy3(myPos, part40(body), 3, 5);
        copy3(myFacing, part30(body), 3, 4);
        g.stf(way, 0.0f);
        g.stf(way + 4, 0.0f);
        g.stf(way + 8, 0.0f);
        copy3(way, part40(target), 7, 3);
        if (setCC(ctx, FPU_C_LT_S(0.0f, lead))) // lead the target by half its (flattened) facing x its +0x1500 / lead
        {
            float k = g.ldf(target + 0x1500);
            copy3(v60, part30(target), 6, 7);
            k = FPU_MUL_S(k, FPU_DIV_S(1.0f, lead));
            const float x = FPU_MUL_S(g.ldf(v60), k), y = FPU_MUL_S(k, 0.0f), z = FPU_MUL_S(g.ldf(v60 + 8), k);
            g.stf(v60, x);
            g.stf(v60 + 4, y);
            g.stf(v60 + 8, z);
            g.stf(v80, FPU_MUL_S(x, 0.5f));
            g.stf(v80 + 8, FPU_MUL_S(z, 0.5f));
            g.stf(v80 + 4, FPU_MUL_S(y, 0.5f));
            copy3(v70, v80, 5, 6);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(way + o, FPU_ADD_S(g.ldf(way + o), g.ldf(v70 + o)));
        }
        copy3(aim, way, 3, 4);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v60 + o, FPU_SUB_S(g.ldf(aim + o), g.ldf(myPos + o)));
        copy3(way, v60, 7, 2);
        g.stf(way + 4, 0.0f);
        call(rdram, ctx, runtime, 0x1190B0u, {way, way});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(way + o, FPU_MUL_S(g.ldf(way + o), k));
        ctx->f[0] = g.ldf(way);
        setReg(ctx, 5, outDir);
        copy3(outDir, way, 6, 7);
        if (!timed)
        {
            const uint32_t stage = g.ld32(ai + 0x1394);
            const uint32_t slotAt = g.ld32(self + 0x2AA8) + 4 * slot + 0x50;
            if (stage == 2)
            {
                setReg(ctx, 5, body);
                if (bodyMethod() != 0)
                {
                    g.st32(ai + 0x1394, 3);
                    g.st32(slotAt, 0);
                    if (g.ld32(ai + 0x1390) == 2 && g.ld32(ai + 0x1330) != 0)
                    {
                        for (uint32_t o = 0; o < 12; o += 4)
                            g.st32(v60 + o, 0);
                        copy3(ai + 0x1370, v60, 6, 7);
                        copy3(ai + 0x1380, v60, 4, 5);
                        setReg(ctx, 2, g.ld32(ai + 0x1330));
                    }
                    else
                    {
                        copy3(v60, myFacing, 2, 3);
                        copy3(ai + 0x1370, v60, 6, 7);
                        copy3(v60, way, 4, 5);
                        copy3(ai + 0x1380, v60, 2, 3); // (v0 as the game leaves it)
                    }
                }
                else
                {
                    const float left = FPU_SUB_S(g.ldf(group + 0x470), lead);
                    g.stf(group + 0x470, left);
                    ctx->f[0] = left;
                    if (setCC(ctx, FPU_C_LE_S(left, 0.0f)))
                        ended = true;
                }
            }
            else if (stage == 1)
            {
                if (call(rdram, ctx, runtime, 0x1A27D8u, {ai, g.ld32(ai + 0x1390), myPos, aim}) == 0)
                    ended = true;
                else if (call(rdram, ctx, runtime, 0x1A26C0u, {ai, g.ld32(ai + 0x1390), myPos, myFacing, aim}) != 0)
                {
                    g.st32(ai + 0x1394, 2);
                    g.stf(slotAt, 1.0f);
                    ctx->f[0] = 1.5f;
                    g.stf(group + 0x470, 1.5f);
                    setReg(ctx, 2, slotAt - 0x50);
                }
            }
            else if (stage == 3)
            {
                setReg(ctx, 6, body);
                if (bodyMethod() == 0)
                {
                    ended = lost = true;
                    g.st32(frame.at(0x9C), 1);
                }
            }
            else
                setReg(ctx, 2, static_cast<int32_t>(stage) < 3 ? 1u : 3u); // (left by the stage tests)
        }
    }
    if (!ended)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t slotAt = g.ld32(self + 0x2AA8) + 0x50 + 4 * slot;
    g.st32(slotAt, 0);
    if (lost) // every member of the group waits a random time between this spot's two
    {
        for (uint32_t i = 0; i < g.ld32(group + 8); ++i)
        {
            const uint32_t member = g.ld32(group + 0xC + 4 * i);
            if (member == 0)
                continue;
            const uint32_t entry = ai + 0x1C * g.ld32(ai + 0x1390);
            const float hi = g.ldf(entry + 0x12DC), lo = g.ldf(entry + 0x12D8);
            const float r = static_cast<float>(static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {})));
            g.st32(zero, 0);
            const float span = FPU_SUB_S(hi, lo);
            const float pick = FPU_ADD_S(lo, FPU_MUL_S(FPU_MUL_S(r, asFloat(0x30000000u)), span)); // r / 2^31
            g.stf(pickAt, pick);
            g.st32(pickAt, g.ld32(setCC(ctx, FPU_C_LT_S(g.ldf(zero), pick)) ? pickAt : zero));
            const uint32_t timeAt = member + 0x1510 + 0x134C;
            g.st32(timeAt, g.ld32(setCC(ctx, FPU_C_LT_S(g.ldf(timeAt), g.ldf(pickAt))) ? pickAt : timeAt));
        }
    }
    else if (!setCC(ctx, FPU_C_LT_S(g.ldf(slotAt), g.ldf(ai + 0x134C))) && g.ld32(ai + 0x1390) < 3)
    {
        const uint32_t entry = ai + 0x1C * g.ld32(ai + 0x1390);
        ctx->f[13] = g.ldf(entry + 0x12DC);
        ctx->f[12] = g.ldf(entry + 0x12D8);
        call(rdram, ctx, runtime, 0x1A2370u, {ai});
    }
    g.st32(ai + 0x1394, 0);
    g.st32(ai + 0x1390, 0xFFFFFFFFu);
    const uint32_t at = target != 0 ? call(rdram, ctx, runtime, 0x13C330u, {target}) : 0u;
    call(rdram, ctx, runtime, 0x1A1768u, {ai, 2, at});
    g.st32(0x33909Cu, 0);
    retVoid(ctx);
}
} // namespace fn_001a3fc0

// ===== 0x1A46B0 Toggle6F8180Pair (was 001a46b0_Toggle6F8180Pair.cpp) =====
// 0x1A46B0 Toggle6F8180Pair(on, id): only for id 0xFFFF (v0 is left as 0xFFFF otherwise): on not 0:
// 0x1FEF98(0x6F8180), 0x1FEF98(0x6F8188) and the word at 0x6F8190 = 0x1FC9A8(0x69B148); on 0:
// 0x1FEFB0(0x6F8188, 2) and 0x1FEFB0(0x6F8180, 2).
#include "ps2x_decomp.h"
namespace fn_001a46b0 {
PS2X_DECOMP(0x1A46B0, Toggle6F8180Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F8180u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F8188u});
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x69B148u});
        g.st32(0x6F8190u, reg(ctx, 2));
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F8188u, 2u});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F8180u, 2u});
    }
    retVoid(ctx);
}
} // namespace fn_001a46b0

// ===== 0x1A4720 VarArgsNoop_1A4720 (was 001a4720_VarArgsNoop_1A4720.cpp) =====
// 0x1A4720 VarArgsNoop_1A4720(...): a variadic function whose body is empty: it only spills a1-t3 (+0x48..) and
// f12/f14/f16/f18 (+0x38..) into its 0x80-byte frame, as the game does.
#include "ps2x_decomp.h"
namespace fn_001a4720 {
PS2X_DECOMP(0x1A4720, VarArgsNoop_1A4720, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x80);
    for (int r = 5; r <= 11; ++r)
        g.st64(f.at(0x48u + static_cast<uint32_t>(r - 5) * 8u), reg64(ctx, r));
    g.stf(f.at(0x38), ctx->f[12]);
    g.stf(f.at(0x3C), ctx->f[14]);
    g.stf(f.at(0x40), ctx->f[16]);
    g.stf(f.at(0x44), ctx->f[18]);
    retVoid(ctx);
}
} // namespace fn_001a4720

// ===== 0x1A4760 IsGlobal3390A0Set (was 001a4760_IsGlobal3390A0Set.cpp) =====
// 0x1A4760 IsGlobal3390A0Set(): 1 when the word at 0x3390A0 is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_001a4760 {
PS2X_DECOMP(0x1A4760, IsGlobal3390A0Set, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x3390A0u) != 0 ? 1u : 0u);
}
} // namespace fn_001a4760

// ===== 0x1A4770 CreateGlobal_1A4770 (was 001a4770_CreateGlobal_1A4770.cpp) =====
// 0x1A4770 CreateGlobal_1A4770(): *0x3390A0 = 0x1A2898(0x202160(0x478)) (allocate and construct).
#include "ps2x_decomp.h"
namespace fn_001a4770 {
PS2X_DECOMP(0x1A4770, CreateGlobal_1A4770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mem = call(rdram, ctx, runtime, 0x202160u, {0x478u});
    g.st32(0x3390A0u, call(rdram, ctx, runtime, 0x1A2898u, {mem}));
    retVoid(ctx);
}
} // namespace fn_001a4770

// ===== 0x1A47B0 GetGlobal_1A47B0 (was 001a47b0_GetGlobal_1A47B0.cpp) =====
// 0x1A47B0 GetGlobal_1A47B0(): returns *0x3390A0.
#include "ps2x_decomp.h"
namespace fn_001a47b0 {
PS2X_DECOMP(0x1A47B0, GetGlobal_1A47B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 3, 0x340000u);
    ret(ctx, g.ld32(0x3390A0u));
}
} // namespace fn_001a47b0

// ===== 0x1A47C0 DestroyManager69B128_1A47C0 (was 001a47c0_DestroyManager69B128_1A47C0.cpp) =====
// 0x1A47C0 DestroyManager69B128_1A47C0(self, flags): destructor: vtable 0x69B128 (+4), releases the two singletons
// (Release_1AA000(GetSingleton_1A9F10()), Call1A53B8(GetSingleton_1AA4A0())), lets go of the message ids
// 0x6BF880 / 0x6F8880 / 0x6B4668 / 0x6F8180 (ReleaseRef), clears the refs 0x6B4668 / 0x6B4608 / 0x6F8180 /
// 0x6F8188 (ClearRef_1FEB08) and ends in the base destructor Dtor_6A35D0(self, flags).
#include "ps2x_decomp.h"
namespace fn_001a47c0 {
PS2X_DECOMP(0x1A47C0, DestroyManager69B128_1A47C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x20}, {16, 0x40}, {17, 0x30}, {19, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg(ctx, 2, 0x69B128u);
    setReg64(ctx, 18, selfReg);
    setReg64(ctx, 19, flags);
    g.st32(self + 4u, 0x69B128u);
    call(rdram, ctx, runtime, 0x1A9F10u, {}); // GetSingleton_1A9F10()
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1AA000u, {}); // Release_1AA000(it)
    setReg(ctx, 16, 0x6B0000u);
    call(rdram, ctx, runtime, 0x1AA4A0u, {}); // GetSingleton_1AA4A0()
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1AA670u, {}); // Call1A53B8(it)
    const uint32_t ids[] = {0x6BF880u, 0x6F8880u, 0x6B4668u, 0x6F8180u};
    for (uint32_t id : ids)
    {
        if (id == 0x6B4668u)
            setReg(ctx, 16, id);
        if (id == 0x6F8180u)
            setReg(ctx, 17, id);
        setReg64(ctx, 4, selfReg);
        setReg(ctx, 5, id);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(self, id)
    }
    const uint32_t refs[] = {0x6B4668u, 0x6B4608u, 0x6F8180u, 0x6F8188u};
    for (uint32_t ref : refs)
    {
        setReg(ctx, 4, ref);
        call(rdram, ctx, runtime, 0x1FEB08u, {}); // ClearRef_1FEB08(ref)
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u, {}); // Dtor_6A35D0(self, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001a47c0

// ===== 0x1A48A0 AppendToArrayC (was 001a48a0_AppendToArrayC.cpp) =====
// 0x1A48A0 AppendToArrayC(obj, value): adds value to the array at obj+0xC (count at +8); returns the address of the
// slot minus 0xC.
#include "ps2x_decomp.h"
namespace fn_001a48a0 {
PS2X_DECOMP(0x1A48A0, AppendToArrayC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = obj + (g.ld32(obj + 8) << 2);
    g.st32(t1 + 0xC, value);
    const uint32_t t2 = g.ld32(obj + 8) + 1;
    g.st32(obj + 8, t2);
    ret(ctx, t1);
}
} // namespace fn_001a48a0

// ===== 0x1A48C0 RemoveValue_At8 (was 001a48c0_RemoveValue_At8.cpp) =====
// 0x1A48C0 RemoveValue_At8(obj, value): obj {+8 count, +0xC words}: the first word equal to value is replaced by the
// last one, the last becomes 0 and the count goes down; returns the last slot's address (0 when value is not
// there; v0 unchanged when the count is 0). The count is read again where the game does.
#include "ps2x_decomp.h"
namespace fn_001a48c0 {
PS2X_DECOMP(0x1A48C0, RemoveValue_At8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5);
    const uint32_t words = obj + 0xCu;
    uint64_t count = sext(g.ld32(obj + 8u));
    if (count == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint64_t i = 0;;)
    {
        const uint32_t slot = words + static_cast<uint32_t>(i) * 4u;
        if (sext(g.ld32(slot)) == value)
        {
            g.st32(slot, g.ld32(words + (static_cast<uint32_t>(count) - 1u) * 4u));
            const uint32_t last = words + (g.ld32(obj + 8u) - 1u) * 4u;
            g.st32(last, 0);
            g.st32(obj + 8u, g.ld32(obj + 8u) - 1u);
            ret(ctx, last);
            return;
        }
        count = sext(g.ld32(obj + 8u));
        if (!(++i < count))
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_001a48c0

// ===== 0x1A4938 AddOrUpdate_1A4938 (was 001a4938_AddOrUpdate_1A4938.cpp) =====
// 0x1A4938 AddOrUpdate_1A4938(obj, rec): e = 0x1A4D40(obj, rec+0x44); when nothing is found, e = the next of the
// 0x44-byte slots at obj+0x30 (count at obj+0x2C); then 0x1A4DE8(e, rec).
#include "ps2x_decomp.h"
namespace fn_001a4938 {
PS2X_DECOMP(0x1A4938, AddOrUpdate_1A4938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), rec = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1A4D40u, {obj, g.ld32(rec + 0x44u)});
    uint32_t e = reg(ctx, 2);
    if (reg64(ctx, 2) == 0)
    {
        const uint32_t n = g.ld32(obj + 0x2Cu);
        g.st32(obj + 0x2Cu, n + 1u);
        e = obj + n * 0x44u + 0x30u;
    }
    call(rdram, ctx, runtime, 0x1A4DE8u, {e, rec});
    retVoid(ctx);
}
} // namespace fn_001a4938

// ===== 0x1A4998 RemoveItem_1A4998 (was 001a4998_RemoveItem_1A4998.cpp) =====
// 0x1A4998 RemoveItem_1A4998(list, item): finds item's slot 0x1A4D40(list, item+0x44) and lets 0x1A4E08(slot, item)
// update it; a slot left empty (+0 = 0) is removed from the array of +0x2C 0x44-byte slots at list+0x30 by moving
// the last slot into its place, the old last slot is released (0x1A4DC8) and the count drops by one.
#include "ps2x_decomp.h"
namespace fn_001a4998 {
PS2X_DECOMP(0x1A4998, RemoveItem_1A4998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t slot = call(rdram, ctx, runtime, 0x1A4D40u, {list, g.ld32(item + 0x44u)});
    call(rdram, ctx, runtime, 0x1A4E08u, {slot, item});
    if (g.ld32(slot) != 0)
    {
        setReg(ctx, 2, g.ld32(slot));
        retVoid(ctx);
        return;
    }
    const int32_t index = static_cast<int32_t>((slot - 0x30u - list) * 0xF0F0F0F1u) >> 2;
    const uint32_t n = g.ld32(list + 0x2Cu);
    const uint32_t last = n * 0x44u + list - 0x14u;
    const uint32_t dst = static_cast<uint32_t>(index) * 0x44u + list + 0x30u;
    for (uint32_t off = 0; off < 0x40u; off += 0x20u)
    {
        uint32_t w[8];
        for (uint32_t k = 0; k < 8; ++k)
            w[k] = g.ld32(last + off + k * 4u);
        for (uint32_t k = 0; k < 8; ++k)
            g.st32(dst + off + k * 4u, w[k]);
    }
    const uint32_t tail = g.ld32(last + 0x40u);
    g.st32(dst + 0x40u, tail);
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(last + 0x28u)) | static_cast<uint64_t>(g.ld32(last + 0x2Cu)) << 32);
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(last + 0x30u)) | static_cast<uint64_t>(g.ld32(last + 0x34u)) << 32);
    setReg(ctx, 5, last + 0x40u);
    setReg(ctx, 6, tail);
    setReg(ctx, 3, dst + 0x40u);
    call(rdram, ctx, runtime, 0x1A4DC8u, {g.ld32(list + 0x2Cu) * 0x44u - 0x14u + list});
    g.st32(list + 0x2Cu, g.ld32(list + 0x2Cu) - 1u);
    setReg(ctx, 2, g.ld32(list + 0x2Cu));
    retVoid(ctx);
}
} // namespace fn_001a4998

// ===== 0x1A4AE8 CountActiveKind2or3 (was 001a4ae8_CountActiveKind2or3.cpp) =====
// 0x1A4AE8 CountActiveKind2or3(obj): counts the non-null entries of obj's array (count at +8, pointers from +0xC)
// whose float +0xC1C is > 0 and word +0x2850 is 2 or 3. f0 is left as the last float read, f1 as 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a4ae8 {
PS2X_DECOMP(0x1A4AE8, CountActiveKind2or3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 8u);
    uint32_t count = 0;
    if (n == 0)
        return ret(ctx, 0);
    ctx->f[1] = 0.0f;
    uint32_t p = obj + 0xCu;
    for (uint32_t k = 0; k < n; ++k, p += 4)
    {
        const uint32_t e = g.ld32(p);
        if (e == 0)
            continue;
        const float f = g.ldf(e + 0xC1Cu);
        ctx->f[0] = f;
        if (FPU_C_OLT_S(0.0f, f) && !(1u < g.ld32(e + 0x2850u) - 2u))
            ++count;
    }
    ret(ctx, count);
}
} // namespace fn_001a4ae8

// ===== 0x1A4B50 FindAndApply_1A4B50 (was 001a4b50_FindAndApply_1A4B50.cpp) =====
// 0x1A4B50 FindAndApply_1A4B50(a0, key, value): 0 unless key and value are set; found = 0x1A4D40(a0, key, value),
// then 0x1A4E80(found, value) when found.
#include "ps2x_decomp.h"
namespace fn_001a4b50 {
PS2X_DECOMP(0x1A4B50, FindAndApply_1A4B50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 2);
    if (reg64(ctx, 5) == 0 || reg64(ctx, 6) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1A4D40u, {arg(ctx, 0), arg(ctx, 1), value});
    const uint64_t found = reg64(ctx, 2);
    if (found == 0)
    {
        setReg(ctx, 4, 0);
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1A4E80u, {static_cast<uint32_t>(found), value});
    retVoid(ctx);
}
} // namespace fn_001a4b50

// ===== 0x1A4BA0 Choose_1A4BA0 (was 001a4ba0_Choose_1A4BA0.cpp) =====
// 0x1A4BA0 Choose_1A4BA0(table, _, base): rec = base + 0x1510; with rec+0x1290 and rec+0x1294 set and the timer at
// rec+0x1348 not above 0: p = 0x1A4C78(table, rec); when found, 0x1A1768(rec, 1, 0x13C330(p)), the old pick at
// rec+0x1350 loses one use (+0x58, not below 0), p becomes the pick and gains one.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a4ba0 {
PS2X_DECOMP(0x1A4BA0, Choose_1A4BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rec = arg(ctx, 2) + 0x1510u;
    setReg(ctx, 2, g.ld32(rec + 0x1290u));
    setReg(ctx, 3, 0);
    if (g.ld32(rec + 0x1290u) != 0)
    {
        setReg(ctx, 2, g.ld32(rec + 0x1294u));
        setReg(ctx, 3, g.ld32(rec + 0x1294u) != 0 ? 1u : 0u);
    }
    if (g.ld32(rec + 0x1290u) == 0 || g.ld32(rec + 0x1294u) == 0)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = 0.0f;
    const bool waiting = FPU_C_OLT_S(0.0f, g.ldf(rec + 0x1348u));
    setReg(ctx, 2, waiting ? 1u : 0u);
    if (waiting)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t pick = call(rdram, ctx, runtime, 0x1A4C78u, {arg(ctx, 0), rec});
    if (pick == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t id = call(rdram, ctx, runtime, 0x13C330u, {pick});
    call(rdram, ctx, runtime, 0x1A1768u, {rec, 1, id});
    const uint32_t old = g.ld32(rec + 0x1350u);
    setReg(ctx, 3, old);
    if (old != 0)
    {
        const uint32_t uses = g.ld32(old + 0x58u) - 1u;
        setReg(ctx, 2, uses);
        g.st32(old + 0x58u, uses);
        if (static_cast<int32_t>(uses) < 0)
            g.st32(old + 0x58u, 0);
    }
    g.st32(rec + 0x1350u, pick);
    setReg(ctx, 2, g.ld32(pick + 0x58u) + 1u);
    g.st32(pick + 0x58u, g.ld32(pick + 0x58u) + 1u);
    retVoid(ctx);
}
} // namespace fn_001a4ba0

// ===== 0x1A4C78 Pick_1A4C78 (was 001a4c78_Pick_1A4C78.cpp) =====
// 0x1A4C78 Pick_1A4C78(table, rec): e = 0x1A4D40(table, rec+0x1294); with e and its count (e+0): mode 1
// (rec+0x1290) picks a random one of the words after the count (0x316030() % count), otherwise
// 0x1A4E80(e, (rec+0x1350)+0x4C) when rec+0x1350 is set, or e+4. The pick is returned only when its +0x58 is 0 or
// less, otherwise 0.
#include "ps2x_decomp.h"
namespace fn_001a4c78 {
PS2X_DECOMP(0x1A4C78, Pick_1A4C78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rec = arg(ctx, 1);
    const uint32_t owner = g.ld32(rec + 0x1350u);
    const uint32_t e = call(rdram, ctx, runtime, 0x1A4D40u, {arg(ctx, 0), g.ld32(rec + 0x1294u)});
    uint32_t pick = 0;
    if (e != 0 && g.ld32(e) != 0)
    {
        if (g.ld32(rec + 0x1290u) == 1)
        {
            const uint32_t r = call(rdram, ctx, runtime, 0x316030u, {});
            const uint32_t at = e + ((r % g.ld32(e)) << 2);
            setReg(ctx, 4, at);
            pick = g.ld32(at + 4u);
        }
        else if (owner == 0)
            pick = g.ld32(e + 4u);
        else
            pick = call(rdram, ctx, runtime, 0x1A4E80u, {e, g.ld32(owner + 0x4Cu)});
    }
    if (pick != 0 && static_cast<int32_t>(g.ld32(pick + 0x58u)) >= 1)
        pick = 0;
    ret(ctx, pick);
}
} // namespace fn_001a4c78

// ===== 0x1A4D40 FindNamed_1A4D40 (was 001a4d40_FindNamed_1A4D40.cpp) =====
// 0x1A4D40 FindNamed_1A4D40(obj, name): the first of the obj+0x2C 0x44-byte slots at obj+0x30 whose name
// (0x1A4F00(slot)) equals name (0x317258 == 0), or 0.
#include "ps2x_decomp.h"
namespace fn_001a4d40 {
PS2X_DECOMP(0x1A4D40, FindNamed_1A4D40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (g.ld32(obj + 0x2Cu) != 0)
    {
        uint32_t slot = obj + 0x30u;
        for (uint32_t i = 0;;)
        {
            const uint32_t s = call(rdram, ctx, runtime, 0x1A4F00u, {slot});
            call(rdram, ctx, runtime, 0x317258u, {s, name});
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, slot);
                return;
            }
            ++i;
            if (i >= g.ld32(obj + 0x2Cu))
                break;
            slot += 0x44u;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_001a4d40

// ===== 0x1A4DC8 Clear44Bytes (was 001a4dc8_Clear44Bytes.cpp) =====
// 0x1A4DC8 Clear44Bytes(p): memset(p, 0, 0x44).
#include "ps2x_decomp.h"
namespace fn_001a4dc8 {
PS2X_DECOMP(0x1A4DC8, Clear44Bytes, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x3124F4u, {arg(ctx, 0), 0u, 0x44u});
    retVoid(ctx);
}
} // namespace fn_001a4dc8

// ===== 0x1A4DE8 AppendToArray4 (was 001a4de8_AppendToArray4.cpp) =====
// 0x1A4DE8 AppendToArray4(obj, value): adds value to the array at obj+4 (count at +0); returns the address of the
// slot minus 4.
#include "ps2x_decomp.h"
namespace fn_001a4de8 {
PS2X_DECOMP(0x1A4DE8, AppendToArray4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = obj + (g.ld32(obj) << 2);
    g.st32(t1 + 4, value);
    const uint32_t t2 = g.ld32(obj) + 1;
    g.st32(obj, t2);
    ret(ctx, t1);
}
} // namespace fn_001a4de8

// ===== 0x1A4E08 RemoveValue_At0 (was 001a4e08_RemoveValue_At0.cpp) =====
// 0x1A4E08 RemoveValue_At0(obj, value): as 0x1A48C0 with the count at +0 and the words from +4.
#include "ps2x_decomp.h"
namespace fn_001a4e08 {
PS2X_DECOMP(0x1A4E08, RemoveValue_At0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5);
    const uint32_t words = obj + 4u;
    uint64_t count = sext(g.ld32(obj));
    if (count == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint64_t i = 0;;)
    {
        const uint32_t slot = words + static_cast<uint32_t>(i) * 4u;
        if (sext(g.ld32(slot)) == value)
        {
            g.st32(slot, g.ld32(words + (static_cast<uint32_t>(count) - 1u) * 4u));
            const uint32_t last = words + (g.ld32(obj) - 1u) * 4u;
            g.st32(last, 0);
            g.st32(obj, g.ld32(obj) - 1u);
            ret(ctx, last);
            return;
        }
        count = sext(g.ld32(obj));
        if (!(++i < count))
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_001a4e08

// ===== 0x1A4E80 FindByName48 (was 001a4e80_FindByName48.cpp) =====
// 0x1A4E80 FindByName48(list, name): list = {count, item pointers...}; the first item whose name (item+0x48) gives
// 0x317258(name of item, name) == 0; 0 if none.
#include "ps2x_decomp.h"
namespace fn_001a4e80 {
PS2X_DECOMP(0x1A4E80, FindByName48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    if (g.ld32(list) == 0)
        return ret(ctx, 0);
    uint32_t s0 = list + 4u;
    for (uint64_t i = 0;;)
    {
        setReg(ctx, 4, g.ld32(g.ld32(s0) + 0x48u));
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x317258u);
        if (reg64(ctx, 2) == 0)
            return ret(ctx, g.ld32(s0));
        ++i;
        if (!(i < sext(g.ld32(list))))
            return ret(ctx, 0);
        s0 += 4u;
    }
}
} // namespace fn_001a4e80

// ===== 0x1A4F00 Get44Of4_1A4F00 (was 001a4f00_Get44Of4_1A4F00.cpp) =====
// 0x1A4F00 Get44Of4_1A4F00(obj): the word at (obj+4)+0x44.
#include "ps2x_decomp.h"
namespace fn_001a4f00 {
PS2X_DECOMP(0x1A4F00, Get44Of4_1A4F00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(g.ld32(arg(ctx, 0) + 4u) + 0x44u));
}
} // namespace fn_001a4f00

// ===== 0x1A4F10 GlobalCtors_1A4F10 (was 001a4f10_GlobalCtors_1A4F10.cpp) =====
// 0x1A4F10 GlobalCtors_1A4F10(): constructs this file's globals: Toggle6F8180Pair(1, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 1). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001a4f10 {
PS2X_DECOMP(0x1A4F10, GlobalCtors_1A4F10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A46B0u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a4f10

// ===== 0x1A4F30 GlobalDtors_1A4F30 (was 001a4f30_GlobalDtors_1A4F30.cpp) =====
// 0x1A4F30 GlobalDtors_1A4F30(): destroys this file's globals: Toggle6F8180Pair(0, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 0). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001a4f30 {
PS2X_DECOMP(0x1A4F30, GlobalDtors_1A4F30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A46B0u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a4f30

// ===== 0x1A4F50 Return0_1A4F50 (was 001a4f50_Return0_1A4F50.cpp) =====
// 0x1A4F50 Return0_1A4F50(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001a4f50 {
PS2X_DECOMP(0x1A4F50, Return0_1A4F50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001a4f50

// ===== 0x1A4F58 ReturnZero_1A4F58 (was 001a4f58_ReturnZero_1A4F58.cpp) =====
// 0x1A4F58 ReturnZero_1A4F58(): returns 0.
#include "ps2x_decomp.h"
namespace fn_001a4f58 {
PS2X_DECOMP(0x1A4F58, ReturnZero_1A4F58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001a4f58

// ===== 0x1A4F68 IsBlocked_1A4F68 (was 001a4f68_IsBlocked_1A4F68.cpp) =====
// 0x1A4F68 IsBlocked_1A4F68(a, b, f12 height): raises both points by height and asks the collision world
// (0x178E58(*(*0x33870C + 0xC))) for a clear line between them (0x218558(world, &a', &b', 0)). Returns 1 when it is
// blocked (the answer xor 1).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a4f68 {
PS2X_DECOMP(0x1A4F68, IsBlocked_1A4F68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const float height = ctx->f[12];
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20u), reg64(ctx, 31));
    const uint32_t pa = f.at(0), pb = f.at(0x10u);
    for (uint32_t k = 0; k < 12; k += 4)
    {
        g.st32(pa + k, g.ld32(a + k));
        g.st32(pb + k, g.ld32(b + k));
    }
    ctx->f[0] = FPU_ADD_S(g.ldf(pa + 4u), height);
    ctx->f[1] = FPU_ADD_S(g.ldf(pb + 4u), height);
    g.stf(pa + 4u, ctx->f[0]);
    g.stf(pb + 4u, ctx->f[1]);
    const uint32_t world = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xCu)});
    call(rdram, ctx, runtime, 0x218558u, {world, pa, pb, 0});
    setReg64(ctx, 2, reg64(ctx, 2) ^ 1u);
    retVoid(ctx);
}
} // namespace fn_001a4f68

// ===== 0x1A4FF0 ReadItemSettings_1A4FF0 (was 001a4ff0_ReadItemSettings_1A4FF0.cpp) =====
// 0x1A4FF0 ReadItemSettings_1A4FF0(obj, stream): reads obj's base records (ReadRecords_13BF68), then walks the
// setting chunks of the stream (InitPair_1FC320 with [0x6F8198], SkipToNextChunk; chunk +0 size, +4 kind, +8 value)
// until the end word: kinds 0-2 replace the strings +0x44 / +0x48 / +0x4C with a copy of the chunk's text
// (OperatorDeleteArray the old one, DuplicateString), 3 and 4 set the floats +0x50 / +0x54; other kinds are skipped.
#include "ps2x_decomp.h"
namespace fn_001a4ff0 {
PS2X_DECOMP(0x1A4FF0, ReadItemSettings_1A4FF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t objReg = reg64(ctx, 4), streamReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 16, streamReg);
    setReg64(ctx, 17, objReg);
    call(rdram, ctx, runtime, 0x13BF68u, {}); // ReadRecords_13BF68(obj, stream)
    setReg(ctx, 2, 0x700000u);
    setReg64(ctx, 5, streamReg);
    setReg(ctx, 6, g.ld32(0x6F8198u));
    setReg(ctx, 4, sp);
    call(rdram, ctx, runtime, 0x1FC700u, {}); // InitPair_1FC320(&cursor, stream, [0x6F8198])
    setReg(ctx, 3, g.ld32(sp));
    setReg(ctx, 2, g.ld32(g.ld32(sp)));
    if (g.ld32(g.ld32(sp)) != 0)
    {
        setReg(ctx, 2, g.ld32(sp));
        uint32_t kind = g.ld32(g.ld32(sp) + 4u);
        setReg(ctx, 4, kind);
        for (;;)
        {
            setReg(ctx, 3, kind < 5u ? 1u : 0u);
            setReg(ctx, 2, 0x6A0000u);
            if (kind < 5u)
            {
                setReg(ctx, 3, (kind << 2) + 0x69B210u);
                setReg(ctx, 2, 0x69B210u);
                setReg(ctx, 4, g.ld32((kind << 2) + 0x69B210u));
                if (kind < 3u)
                {
                    // A string: free the old copy, keep a copy of the chunk's text.
                    const uint32_t field = obj + 0x44u + 4u * kind;
                    const uint32_t old = g.ld32(field);
                    setReg(ctx, 4, old);
                    if (old != 0)
                        call(rdram, ctx, runtime, 0x202350u, {}); // OperatorDeleteArray(old)
                    setReg(ctx, 5, 0u);
                    setReg(ctx, 4, g.ld32(sp) + 8u);
                    call(rdram, ctx, runtime, 0x206D58u, {}); // DuplicateString(chunk+8, 0)
                    g.st32(field, static_cast<uint32_t>(reg64(ctx, 2)));
                }
                else
                {
                    const uint32_t chunk = g.ld32(sp);
                    setReg(ctx, 2, chunk);
                    ctx->f[0] = g.ldf(chunk + 8u);
                    g.stf(obj + (kind == 3u ? 0x50u : 0x54u), ctx->f[0]);
                }
            }
            const uint32_t cur = g.ld32(sp);
            setReg(ctx, 4, sp);
            setReg(ctx, 5, 1u);
            setReg(ctx, 2, g.ld32(cur));
            setReg(ctx, 3, cur + g.ld32(cur));
            g.st32(sp, cur + g.ld32(cur));
            call(rdram, ctx, runtime, 0x1FC320u, {}); // SkipToNextChunk(&cursor, 1)
            setReg(ctx, 2, g.ld32(sp));
            setReg(ctx, 3, g.ld32(g.ld32(sp)));
            if (g.ld32(g.ld32(sp)) == 0)
                break;
            kind = g.ld32(g.ld32(sp) + 4u);
            setReg(ctx, 4, kind);
        }
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx);
}
} // namespace fn_001a4ff0

// ===== 0x1A5140 StaticInit_1A5140 (was 001a5140_StaticInit_1A5140.cpp) =====
// 0x1A5140 StaticInit_1A5140(init, priority): for priority 0xFFFF: init sets *0x6F8198 = 0x1FC9A8(0x69B290) and builds
// the table at 0x6F81A0 (0x1FE1A8(table, 0x69B290, 0x1A51B8, 0x5C)); exit destroys it (0x1FD730(table, 2)).
#include "ps2x_decomp.h"
namespace fn_001a5140 {
PS2X_DECOMP(0x1A5140, StaticInit_1A5140, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) == 0)
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6F81A0u, 2});
        retVoid(ctx);
        return;
    }
    g.st32(0x6F8198u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x69B290u}));
    call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F81A0u, 0x69B290u, 0x1A51B8u, 0x5Cu});
    retVoid(ctx);
}
} // namespace fn_001a5140

// ===== 0x1A51B8 Create_1A51B8 (was 001a51b8_Create_1A51B8.cpp) =====
// 0x1A51B8 Create_1A51B8(arg): factory: allocates 0x5C bytes (0x2023C0(0x5C, 2)), builds the object in them
// (InitItem_1A5210(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_001a51b8 {
PS2X_DECOMP(0x1A51B8, Create_1A51B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0x5Cu);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x5C bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1A5210u, {}); // InitItem_1A5210(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_001a51b8

// ===== 0x1A5210 InitItem_1A5210 (was 001a5210_InitItem_1A5210.cpp) =====
// 0x1A5210 InitItem_1A5210(item): 0x13C168(item), then the vtables +0x3C = 0x69B228 and +0x34 = 0x69B248 and
// +0x44..+0x58 cleared. Returns item.
#include "ps2x_decomp.h"
namespace fn_001a5210 {
PS2X_DECOMP(0x1A5210, InitItem_1A5210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {item});
    g.st32(item + 0x3Cu, 0x69B228u);
    g.st32(item + 0x34u, 0x69B248u);
    for (uint32_t off = 0x44u; off <= 0x58u; off += 4u)
        g.st32(item + off, 0);
    setReg(ctx, 3, 0x69B228u);
    setReg(ctx, 4, 0x69B248u);
    ret(ctx, item);
}
} // namespace fn_001a5210

// ===== 0x1A5268 DestroyItem69B248_1A5268 (was 001a5268_DestroyItem69B248_1A5268.cpp) =====
// 0x1A5268 DestroyItem69B248_1A5268(self, flags): destructor: vtables 0x69B248 (+0x34) and 0x69B228 (+0x3C), takes
// self out of the global list (RemoveItem_1A4998(GetGlobal_1A47B0(), self)), frees the arrays +0x44 / +0x48 / +0x4C
// that are there (OperatorDeleteArray), then the base destructor Destroy_13C210(self, flags).
#include "ps2x_decomp.h"
namespace fn_001a5268 {
PS2X_DECOMP(0x1A5268, DestroyItem69B248_1A5268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, selfReg);
    setReg(ctx, 3, 0x69B248u);
    setReg(ctx, 2, 0x69B228u);
    setReg64(ctx, 17, flags);
    g.st32(self + 0x34u, 0x69B248u);
    g.st32(self + 0x3Cu, 0x69B228u);
    call(rdram, ctx, runtime, 0x1A47B0u, {}); // GetGlobal_1A47B0()
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, selfReg);
    call(rdram, ctx, runtime, 0x1A4998u, {}); // RemoveItem_1A4998(list, self)
    for (uint32_t at = 0x44u; at <= 0x4Cu; at += 4u)
    {
        const uint32_t array = g.ld32(self + at);
        setReg(ctx, 4, array);
        if (array != 0)
            call(rdram, ctx, runtime, 0x202350u, {}); // OperatorDeleteArray(array)
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u, {}); // Destroy_13C210(self, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001a5268

// ===== 0x1A5308 CallDoNothing_1A5308 (was 001a5308_CallDoNothing_1A5308.cpp) =====
// 0x1A5308 CallDoNothing_1A5308(): calls DoNothing_13C2F0 with the registers as they are. Reached only through a table.
#include "ps2x_decomp.h"
namespace fn_001a5308 {
PS2X_DECOMP(0x1A5308, CallDoNothing_1A5308, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x13C2F0u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    retVoid(ctx);
}
} // namespace fn_001a5308

// ===== 0x1A5328 AddToGlobalList_1A5328 (was 001a5328_AddToGlobalList_1A5328.cpp) =====
// 0x1A5328 AddToGlobalList_1A5328(item): AddOrUpdate_1A4938(GetGlobal_1A47B0(), item).
#include "ps2x_decomp.h"
namespace fn_001a5328 {
PS2X_DECOMP(0x1A5328, AddToGlobalList_1A5328, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t item = reg64(ctx, 4);
    setReg64(ctx, 16, item);
    call(rdram, ctx, runtime, 0x1A47B0u, {}); // GetGlobal_1A47B0()
    setReg64(ctx, 5, item);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1A4938u, {}); // AddOrUpdate_1A4938(list, item)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001a5328

// ===== 0x1A5358 GlobalCtors_1A5358 (was 001a5358_GlobalCtors_1A5358.cpp) =====
// 0x1A5358 GlobalCtors_1A5358(): constructs this file's globals: StaticInit_1A5140(1, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 1). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001a5358 {
PS2X_DECOMP(0x1A5358, GlobalCtors_1A5358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A5140u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a5358

// ===== 0x1A5378 GlobalDtors_1A5378 (was 001a5378_GlobalDtors_1A5378.cpp) =====
// 0x1A5378 GlobalDtors_1A5378(): destroys this file's globals: StaticInit_1A5140(0, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 0). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001a5378 {
PS2X_DECOMP(0x1A5378, GlobalDtors_1A5378, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A5140u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a5378

// ===== 0x1A5398 Clear24_RetObj (was 001a5398_Clear24_RetObj.cpp) =====
// 0x1A5398 Clear24_RetObj(obj): zeroes 6 words (+0 to +0x14); returns obj.
#include "ps2x_decomp.h"
namespace fn_001a5398 {
PS2X_DECOMP(0x1A5398, Clear24_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001a5398

// ===== 0x1A53B8 InitFreeList_1A53B8 (was 001a53b8_InitFreeList_1A53B8.cpp) =====
// 0x1A53B8 InitFreeList_1A53B8(pool): pool {+0 head, +4 buffer, +8 item size, +0xC count}: head = buffer and each
// item's first word points at the next, the last one 0. Total = size * count; items are linked while size < the
// bytes left (unsigned). v0 is left as the last item (0 if none was linked).
#include "ps2x_decomp.h"
namespace fn_001a53b8 {
PS2X_DECOMP(0x1A53B8, InitFreeList_1A53B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    const uint32_t size = g.ld32(pool + 8u);
    const uint32_t count = g.ld32(pool + 0xCu);
    const uint32_t buf = g.ld32(pool + 4u);
    uint32_t left = size * count;
    uint32_t p = buf;
    g.st32(pool, buf);
    uint32_t v0 = size < left ? 1u : 0u;
    if (v0)
    {
        bool more;
        do
        {
            const uint32_t next = p + g.ld32(pool + 8u);
            g.st32(p, next);
            const uint32_t sz = g.ld32(pool + 8u);
            left -= sz;
            more = sz < left;
            p = next;
            v0 = next;
        } while (more);
    }
    g.st32(p, 0);
    ret(ctx, v0);
}
} // namespace fn_001a53b8

// ===== 0x1A5408 InitPool_1A5408 (was 001a5408_InitPool_1A5408.cpp) =====
// 0x1A5408 InitPool_1A5408(pool, size, count, buf): pool {+0 head = buf, +4 buf, +8 size, +0xC count, +0x10 end =
// buf + size * count}; links the items into a free list as 0x1A53B8 does (while size < bytes left, unsigned; size
// compared as the whole register the first time). Returns the end.
#include "ps2x_decomp.h"
namespace fn_001a5408 {
PS2X_DECOMP(0x1A5408, InitPool_1A5408, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), buf = arg(ctx, 3);
    uint32_t left = arg(ctx, 1) * arg(ctx, 2);
    g.st32(pool + 8u, arg(ctx, 1));
    g.st32(pool + 0xCu, arg(ctx, 2));
    g.st32(pool + 4u, buf);
    g.st32(pool, buf);
    uint32_t p = buf;
    if (reg64(ctx, 5) < sext(left))
    {
        bool more;
        do
        {
            const uint32_t next = p + g.ld32(pool + 8u);
            g.st32(p, next);
            const uint32_t sz = g.ld32(pool + 8u);
            left -= sz;
            more = sz < left;
            p = next;
        } while (more);
    }
    g.st32(p, 0);
    const uint32_t cnt = g.ld32(pool + 0xCu);
    const uint32_t size = g.ld32(pool + 8u);
    const uint32_t end = g.ld32(pool + 4u) + cnt * size;
    g.st32(pool + 0x10u, end);
    ret(ctx, end);
}
} // namespace fn_001a5408

// ===== 0x1A5470 PopFront_1A5470 (was 001a5470_PopFront_1A5470.cpp) =====
// 0x1A5470 PopFront_1A5470(head): the first node of the list at *head (0 when empty), unlinked (*head = its +0).
#include "ps2x_decomp.h"
namespace fn_001a5470 {
PS2X_DECOMP(0x1A5470, PopFront_1A5470, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0);
    const uint32_t node = g.ld32(head);
    if (node != 0)
        g.st32(head, g.ld32(node));
    ret(ctx, node);
}
} // namespace fn_001a5470

// ===== 0x1A54A0 PushFront_1A54A0 (was 001a54a0_PushFront_1A54A0.cpp) =====
// 0x1A54A0 PushFront_1A54A0(head, node): node->next (+0) = *head, *head = node; returns the old head.
#include "ps2x_decomp.h"
namespace fn_001a54a0 {
PS2X_DECOMP(0x1A54A0, PushFront_1A54A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t old = g.ld32(head);
    g.st32(node, old);
    g.st32(head, node);
    ret(ctx, old);
}
} // namespace fn_001a54a0

// ===== 0x1A54B8 Normal2D_1A54B8 (was 001a54b8_Normal2D_1A54B8.cpp) =====
// 0x1A54B8 Normal2D_1A54B8(seg): seg = {a.x, a.y, b.x, b.y, n.x, n.y, flag}; the direction b - a goes to n and is
// scaled to unit length (zero stays zero; a NaN length goes through the math library's sqrtf 0x26D4B8), then n is
// turned a quarter (n = (n.y, -n.x)) and flag = 1. Returns 1, f0 = -n.x before the turn.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a54b8 {
PS2X_DECOMP(0x1A54B8, Normal2D_1A54B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t seg = arg(ctx, 0);
    const float dx = FPU_SUB_S(g.ldf(seg + 8u), g.ldf(seg));
    const float dy = FPU_SUB_S(g.ldf(seg + 0xCu), g.ldf(seg + 4u));
    g.stf(seg + 0x10u, dx);
    g.stf(seg + 0x14u, dy);
    const float len2 = FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy));
    ctx->f[12] = len2;
    if (FPU_C_EQ_S(len2, 0.0f))
    {
        g.stf(seg + 0x10u, 0.0f);
        g.stf(seg + 0x14u, 0.0f);
    }
    else
    {
        float len = FPU_SQRT_S(len2);
        if (!FPU_C_EQ_S(len, len))
        {
            ctx->f[0] = len;
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            len = ctx->f[0];
        }
        const float inv = FPU_DIV_S(1.0f, len);
        g.stf(seg + 0x10u, FPU_MUL_S(g.ldf(seg + 0x10u), inv));
        g.stf(seg + 0x14u, FPU_MUL_S(g.ldf(seg + 0x14u), inv));
    }
    const float nx = FPU_NEG_S(g.ldf(seg + 0x10u));
    const float ny = g.ldf(seg + 0x14u);
    g.st32(seg + 0x18u, 1);
    g.stf(seg + 0x10u, ny);
    g.stf(seg + 0x14u, nx);
    ctx->f[0] = nx;
    ret(ctx, 1);
}
} // namespace fn_001a54b8

// ===== 0x1A55D8 Intersect2D_1A55D8 (was 001a55d8_Intersect2D_1A55D8.cpp) =====
// 0x1A55D8 Intersect2D_1A55D8(a, b, out): where the 2D segments a and b ({x0, y0, x1, y1}) cross. Parallel: 0
// when they are on one line, else 5. Otherwise the crossing (at ua along a) goes to out when given, and the result
// is 2 when it lies on both segments, 3 when only on b, 4 when only on a, else 1.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a55d8 {
PS2X_DECOMP(0x1A55D8, Intersect2D_1A55D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), out = arg(ctx, 2);
    const float ax0 = g.ldf(a), ay0 = g.ldf(a + 4u), ax1 = g.ldf(a + 8u), ay1 = g.ldf(a + 0xCu);
    const float bx0 = g.ldf(b), by0 = g.ldf(b + 4u), bx1 = g.ldf(b + 8u), by1 = g.ldf(b + 0xCu);
    const float offY = FPU_SUB_S(ay0, by0), offX = FPU_SUB_S(ax0, bx0);
    const float dax = FPU_SUB_S(ax1, ax0), day = FPU_SUB_S(ay1, ay0);
    const float dby = FPU_SUB_S(by1, by0), dbx = FPU_SUB_S(bx1, bx0);
    const float den = FPU_SUB_S(FPU_MUL_S(dax, dby), FPU_MUL_S(day, dbx));
    const float numA = FPU_SUB_S(FPU_MUL_S(offY, dbx), FPU_MUL_S(offX, dby));
    if (FPU_C_EQ_S(den, 0.0f))
    {
        ctx->f[0] = FPU_MUL_S(offY, dbx);
        ret(ctx, FPU_C_EQ_S(numA, 0.0f) ? 0u : 5u);
        return;
    }
    const float ua = FPU_DIV_S(numA, den);
    const float ub = FPU_DIV_S(FPU_SUB_S(FPU_MUL_S(offY, dax), FPU_MUL_S(offX, day)), den);
    if (reg64(ctx, 6) != 0)
    {
        g.stf(out, FPU_ADD_S(ax0, FPU_MUL_S(ua, dax)));
        g.stf(out + 4u, FPU_ADD_S(g.ldf(a + 4u), FPU_MUL_S(ua, day)));
    }
    const bool onA = FPU_C_OLE_S(0.0f, ua) && FPU_C_OLE_S(ua, 1.0f);
    const bool onB = FPU_C_OLE_S(0.0f, ub) && FPU_C_OLE_S(ub, 1.0f);
    if (onA && onB)
    {
        ctx->f[0] = 1.0f;
        ret(ctx, 2);
        return;
    }
    if (onB)
    {
        ctx->f[0] = 1.0f;
        ret(ctx, 3);
        return;
    }
    ctx->f[0] = FPU_C_OLE_S(0.0f, ua) ? 1.0f : 0.0f;
    ret(ctx, onA ? 4u : 1u);
}
} // namespace fn_001a55d8

// ===== 0x1A5758 Compare_1A5758 (was 001a5758_Compare_1A5758.cpp) =====
// 0x1A5758 Compare_1A5758(x f12): f = 0x1A5828(); 2 when x < f, 1 when f < -x, else 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a5758 {
PS2X_DECOMP(0x1A5758, Compare_1A5758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const float x = ctx->f[12];
    call(rdram, ctx, runtime, 0x1A5828u, {});
    const float f = ctx->f[0];
    ctx->f[1] = f;
    uint32_t r = 0;
    if (FPU_C_OLT_S(x, f))
        r = 2;
    else
    {
        ctx->f[0] = -x;
        if (FPU_C_OLT_S(f, -x))
            r = 1;
    }
    ret(ctx, r);
}
} // namespace fn_001a5758

// ===== 0x1A57C0 SetPosition0 (was 001a57c0_SetPosition0.cpp) =====
// 0x1A57C0 SetPosition0(obj, p): copies 8 bytes (any alignment) from p to obj+0, obj+0x18 = 0; v0 = those 8 bytes.
#include "ps2x_decomp.h"
namespace fn_001a57c0 {
PS2X_DECOMP(0x1A57C0, SetPosition0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    g.stu64(obj, t1);
    g.st32(obj + 0x18, 0);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_001a57c0

// ===== 0x1A57D8 SetPosition8 (was 001a57d8_SetPosition8.cpp) =====
// 0x1A57D8 SetPosition8(obj, p): copies 8 bytes (any alignment) from p to obj+8, obj+0x18 = 0; v0 = those 8 bytes.
#include "ps2x_decomp.h"
namespace fn_001a57d8 {
PS2X_DECOMP(0x1A57D8, SetPosition8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    g.stu64(obj + 8, t1);
    g.st32(obj + 0x18, 0);
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_001a57d8

// ===== 0x1A57F0 GetPart_1A57F0 (was 001a57f0_GetPart_1A57F0.cpp) =====
// 0x1A57F0 GetPart_1A57F0(obj): builds it first with 0x1A54B8(obj) while obj+0x18 is 0; returns obj + 0x10.
#include "ps2x_decomp.h"
namespace fn_001a57f0 {
PS2X_DECOMP(0x1A57F0, GetPart_1A57F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x18u) == 0)
        call(rdram, ctx, runtime, 0x1A54B8u, {obj});
    ret(ctx, obj + 0x10u);
}
} // namespace fn_001a57f0

// ===== 0x1A5828 Project_1A5828 (was 001a5828_Project_1A5828.cpp) =====
// 0x1A5828 Project_1A5828(line, pt*): builds line first (0x1A54B8) while line+0x18 is 0; returns the dot product of
// (pt - line origin {+0, +4}) with the direction at line+0x10 / +0x14.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a5828 {
PS2X_DECOMP(0x1A5828, Project_1A5828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t line = arg(ctx, 0), pt = arg(ctx, 1);
    if (g.ld32(line + 0x18u) == 0)
        call(rdram, ctx, runtime, 0x1A54B8u, {line, pt});
    const float dx = FPU_SUB_S(asFloat(g.ld32(pt)), g.ldf(line));
    const float dy = FPU_SUB_S(asFloat(g.ld32(pt + 4u)), g.ldf(line + 4u));
    setReg64(ctx, 2, (static_cast<uint64_t>(asBits(dy)) << 32) | asBits(dx)); // the 8-byte copy left in v0
    const float ux = g.ldf(line + 0x10u), uy = g.ldf(line + 0x14u);
    ctx->f[1] = FPU_MUL_S(dx, ux);
    ctx->f[2] = g.ldf(line + 4u);
    ctx->f[3] = ux;
    ctx->f[4] = uy;
    fret(ctx, FPU_ADD_S(ctx->f[1], FPU_MUL_S(dy, uy)));
}
} // namespace fn_001a5828

// ===== 0x1A58D8 SetFrameStep_1A58D8 (was 001a58d8_SetFrameStep_1A58D8.cpp) =====
// 0x1A58D8 SetFrameStep_1A58D8(enable, key): for key 0xFFFF and a non-zero enable, sets 0x6F81A8 = 1 / *0x3390C8
// (the frame time). Returns 0xFFFF for another key, else 0x340000 (as the address setup leaves v0). The function
// list runs this entry on into the next functions; only this first function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a58d8 {
PS2X_DECOMP(0x1A58D8, SetFrameStep_1A58D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enable = arg(ctx, 0), key = arg(ctx, 1);
    if (key != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (enable != 0)
    {
        const float step = FPU_DIV_S(1.0f, g.ldf(0x3390C8u));
        ctx->f[0] = step;
        g.stf(0x6F81A8u, step);
    }
    ret(ctx, 0x340000u);
}
} // namespace fn_001a58d8

// ===== 0x1A5920 SetFrameStepOne_1A5920 (was 001a5920_SetFrameStepOne_1A5920.cpp) =====
// 0x1A5920 SetFrameStepOne_1A5920(): SetFrameStep_1A58D8(1, 0xFFFF) and returns what that returns. (funcs2 starts it
// 4 words early, dead tails.)
#include "ps2x_decomp.h"
namespace fn_001a5920 {
PS2X_DECOMP(0x1A5920, SetFrameStepOne_1A5920, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A58D8u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001a5920

// ===== 0x1A5940 CentreDistance_1A5940 (was 001a5940_CentreDistance_1A5940.cpp) =====
// 0x1A5940 CentreDistance_1A5940(unused, a, b): the distance between the centres of two triangles, each given as
// three points at +4, +0x10 and +0x1C: ((p0 + p1) + p2) * 0.33333 (0x3EAAAA3B) for each, then sqrt of the squared
// length of centreA - centreB, in f0. The game passes every step through 12-byte stack copies, which leave the bits
// of some values in v0 / a0 / a1 / a3; those are set the same way here.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001a5940 {
PS2X_DECOMP(0x1A5940, CentreDistance_1A5940, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 1);
    const uint32_t b = arg(ctx, 2);
    float *const f = ctx->f;
    const auto bitsOf = [](float x) { return std::bit_cast<uint32_t>(x); };
    const auto pack = [&](float x, float y) { return static_cast<uint64_t>(bitsOf(x)) | static_cast<uint64_t>(bitsOf(y)) << 32; };
    const float third = fbits(0x3EAAAA3Bu);
    // PS2RECOMP-QUIRK: add.s, mul.s, sub.s and sqrt.s go through the PS2 float helpers

    // centre of a: (p0 + p1) + p2, times a third
    float sum[3];
    sum[0] = add_s(g.ldf(a + 4u), g.ldf(a + 0x10u));
    sum[1] = add_s(g.ldf(a + 8u), g.ldf(a + 0x14u));
    sum[2] = add_s(g.ldf(a + 0xCu), g.ldf(a + 0x18u));
    f[1] = add_s(sum[0], g.ldf(a + 0x1Cu));
    f[2] = add_s(sum[1], g.ldf(a + 0x20u));
    f[3] = add_s(sum[2], g.ldf(a + 0x24u));
    float centreA[3];
    centreA[0] = mul_s(f[1], third);
    centreA[1] = mul_s(f[2], third);
    centreA[2] = mul_s(f[3], third);

    // the same for b
    sum[0] = add_s(g.ldf(b + 4u), g.ldf(b + 0x10u));
    sum[1] = add_s(g.ldf(b + 8u), g.ldf(b + 0x14u));
    sum[2] = add_s(g.ldf(b + 0xCu), g.ldf(b + 0x18u));
    setReg(ctx, 7, bitsOf(sum[2]));
    f[1] = add_s(sum[0], g.ldf(b + 0x1Cu));
    f[2] = add_s(sum[1], g.ldf(b + 0x20u));
    f[3] = add_s(sum[2], g.ldf(b + 0x24u));
    setReg(ctx, 5, bitsOf(f[3]));
    float centreB[3];
    centreB[0] = mul_s(f[1], third);
    centreB[1] = mul_s(f[2], third);
    centreB[2] = mul_s(f[3], third);
    setReg(ctx, 4, bitsOf(centreB[2]));

    // the offset between them and its length
    f[1] = sub_s(centreA[0], centreB[0]);
    f[2] = sub_s(centreA[1], centreB[1]);
    f[4] = centreB[1];
    f[3] = centreB[2];
    const float dz = sub_s(centreA[2], centreB[2]);
    setReg64(ctx, 2, pack(f[1], f[2]));
    f[0] = mul_s(f[1], f[1]);
    f[2] = mul_s(f[2], f[2]);
    f[1] = mul_s(dz, dz);
    f[0] = add_s(f[0], f[2]);
    f[0] = add_s(f[0], f[1]);
    f[0] = sqrt_s(f[0]);
    retVoid(ctx);
}
} // namespace fn_001a5940

// ===== 0x1A5B88 DeletingDtor_69B308_1A5B88 (was 001a5b88_DeletingDtor_69B308_1A5B88.cpp) =====
// 0x1A5B88 DeletingDtor_69B308_1A5B88(obj, flags): sets obj +0 (a vtable) to 0x69B308, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable.
#include "ps2x_decomp.h"
namespace fn_001a5b88 {
PS2X_DECOMP(0x1A5B88, DeletingDtor_69B308_1A5B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B308u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj, 0x69B308u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a5b88

// ===== 0x1A5BB8 PlaceOnFloor_1A5BB8 (was 001a5bb8_PlaceOnFloor_1A5BB8.cpp) =====
// 0x1A5BB8 PlaceOnFloor_1A5BB8(obj, tri, pos): finds the cell under pos with the grid's method +0x18 (grid +0x14:
// self, pos, grid) into +0xC; with none, the state is "lost" (+0x20 = 1, +0x24 = +0x28 = 0). Otherwise keeps pos at
// +0x70 and, with a triangle, its centre (sum of the three corners at +4, +0x10, +0x1C, times 1/3) at +0x60 and
// the floor found by the object's method +0x30 (self, tri, 0) at +8. No floor is "lost" too; a floor gives +0x20 = 0,
// +0x28 = 1, floor +0xC = floor +8 + 0x1A9368(obj+0x2C, *floor, cell), and the floor goes to the tracker's method
// +0x20 (tracker +0x18: self, floor, tracker). Returns 1 on the lost paths.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// Calls method `slot` of a helper whose table pointer is its first word: (self, value, helper).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a5bb8 {
PS2X_DECOMP(0x1A5BB8, PlaceOnFloor_1A5BB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tri = arg(ctx, 1), pos = arg(ctx, 2);
    Frame f(ctx, 0x80);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x70u), q[0]);
        g.st64(f.at(0x78u), q[1]);
        g.st64(f.at(0x60u), q[2]);
        g.st64(f.at(0x68u), q[3]);
        g.st64(f.at(0x50u), q[4]);
        g.st64(f.at(0x58u), q[5]);
        g.st64(f.at(0x40u), reg64(ctx, 31));
    }
    auto helperMethod = [&](uint32_t helper, uint32_t slot, uint32_t value)
    {
        const uint32_t table = g.ld32(helper);
        const uint32_t self = helper + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + slot))));
        return call(rdram, ctx, runtime, g.ld32(table + slot + 4u), {self, value, helper});
    };
    auto lost = [&]()
    {
        g.st32(obj + 0x24u, 0);
        g.st32(obj + 0x20u, 1);
        g.st32(obj + 0x28u, 0);
        setReg(ctx, 2, 1);
    };
    auto copy3 = [&](uint32_t to, uint32_t from) { for (uint32_t k = 0; k < 12; k += 4) g.st32(to + k, g.ld32(from + k)); };
    const uint32_t cell = helperMethod(g.ld32(obj + 0x14u), 0x18u, pos);
    g.st32(obj + 0xCu, cell);
    if (cell == 0)
    {
        lost();
        retVoid(ctx);
        return;
    }
    copy3(obj + 0x70u, pos);
    if (tri != 0)
    {
        // The centre goes through stack temporaries as the game does: sp+0x30 sums, then sp+0x20, sp+0x10 and sp+0.
        const uint32_t t30 = f.at(0x30u), t20 = f.at(0x20u), t10 = f.at(0x10u), t0 = f.at(0);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t30 + k, FPU_ADD_S(g.ldf(tri + 4u + k), g.ldf(tri + 0x10u + k)));
        copy3(t20, t30);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t30 + k, FPU_ADD_S(g.ldf(t20 + k), g.ldf(tri + 0x1Cu + k)));
        copy3(t10, t30);
        const float third = asFloat(0x3EAAAA3Bu);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(t30 + k, FPU_MUL_S(g.ldf(t10 + k), third));
        copy3(t0, t30);
        copy3(obj + 0x60u, t0);
    }
    g.st32(obj + 8u, 0);
    if (tri != 0)
    {
        const uint32_t table = g.ld32(obj + 0x50u);
        const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x30u))));
        g.st32(obj + 8u, call(rdram, ctx, runtime, g.ld32(table + 0x34u), {self, tri, 0}));
    }
    const uint32_t floor = g.ld32(obj + 8u);
    if (floor == 0)
    {
        g.st32(obj + 0x28u, 0);
        g.st32(obj + 0x20u, 1);
        g.st32(obj + 0x24u, 0);
        setReg(ctx, 2, 1);
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x20u, 0);
    g.st32(obj + 0x28u, 1);
    call(rdram, ctx, runtime, 0x1A9368u, {obj + 0x2Cu, g.ld32(floor), g.ld32(obj + 0xCu)});
    const uint32_t found = g.ld32(obj + 8u);
    g.stf(found + 0xCu, FPU_ADD_S(g.ldf(found + 8u), ctx->f[0]));
    helperMethod(g.ld32(obj + 0x18u), 0x20u, g.ld32(obj + 8u));
    retVoid(ctx);
}
} // namespace fn_001a5bb8

// ===== 0x1A5DD0 BuildTrack_1A5DD0 (was 001a5dd0_BuildTrack_1A5DD0.cpp) =====
// 0x1A5DD0 BuildTrack_1A5DD0(self, path): turns a found path into a track (AddTrack_1AA390 of the track singleton;
// its +0x1C = self+0x80, 0 when there is none). path is a list of nodes {+0 polygon, +4 next, +0x1C edge}; each one
// gets a point (Find_1AA770 of the singleton; +0x10 position, +0x20 polygon index, +0x22 edge) handed to the track
// (virtual +0x20 of the vtable at +0x18). The first point is self's start (+0x70) on its polygon; the others sit on
// the middle of the edge they cross (the edge's two corners of the polygon's 12-byte vertices from +4, the next one
// wrapping after 2), pushed off it (PushFromEdge_1A7E40); a node with no edge (-1) gives a point with no position
// set, also passed to virtual +0x28. A polygon index is (polygon - mesh base) / 0x30 for a polygon in the mesh
// (self+0x14: +4 count, +8 base), else 0xFFFF. Then SmoothPath_1A6818(self, track). Returns the track.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001a5dd0 {
PS2X_DECOMP(0x1A5DD0, BuildTrack_1A5DD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0xC0}, {22, 0x80}, {23, 0x70}, {30, 0x60}, {16, 0xE0}, {17, 0xD0}, {20, 0xA0}, {21, 0x90}, {19, 0xB0}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[31], 8);
    g.stf(frame.at(0xF0u), ctx->f[20]);
    const uint32_t sp = frame.at(0u);
    const uint64_t selfReg = reg64(ctx, 4), pathReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x50u)), 8);
        ctx->f[20] = g.ldf(frame.at(0xF0u));
        retVoid(ctx);
    };
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo, xy);
        setReg(ctx, hi, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const auto divu = [ctx](uint32_t a, uint32_t b) {
        ctx->lo = sext(a / b);
        ctx->hi = sext(a % b);
        return sext(a / b);
    };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    // The track's virtual function at `slot` (vtable at track+0x18) with the point.
    const auto trackCall = [&](uint64_t trackReg, uint32_t slot, uint64_t point) {
        const uint32_t track = static_cast<uint32_t>(trackReg);
        const uint32_t vtable = g.ld32(track + 0x18u);
        setReg(ctx, 2, vtable);
        setReg64(ctx, 5, point);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, track + static_cast<uint32_t>(adjust));
        call(rdram, ctx, runtime, fn, {});
    };
    setReg64(ctx, 22, selfReg);
    setReg(ctx, 23, 0u);
    setReg64(ctx, 30, pathReg);
    const uint32_t mesh = g.ld32(self + 0x14u); // {+4 count, +8 base}
    setReg(ctx, 19, mesh);
    call(rdram, ctx, runtime, 0x1AA4A0u, {}); // GetSingleton_1AA4A0()
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0u);
    call(rdram, ctx, runtime, 0x1AA390u, {}); // AddTrack_1AA390(singleton, 0, 0)
    const uint64_t trackReg = reg64(ctx, 2);
    const uint32_t track = static_cast<uint32_t>(trackReg);
    setReg64(ctx, 18, trackReg);
    setReg64(ctx, 17, pathReg);
    if (trackReg == 0)
        return finish(0);
    setReg(ctx, 2, g.ld16(self + 0x80u));
    g.st16(track + 0x1Cu, g.ld16(self + 0x80u));
    if (pathReg != 0)
    {
        ctx->f[20] = fbits(0x3F000000u); // 0.5
        setReg(ctx, 20, 0x30u);
        setReg(ctx, 21, sp + 0x10u);
        for (uint32_t node = static_cast<uint32_t>(pathReg); node != 0;)
        {
            call(rdram, ctx, runtime, 0x1AA4A0u, {}); // GetSingleton_1AA4A0()
            setReg64(ctx, 4, reg64(ctx, 2));
            setReg(ctx, 5, 0u);
            call(rdram, ctx, runtime, 0x1AA770u, {}); // Find_1AA770(singleton, 0): a new point
            const uint64_t pointReg = reg64(ctx, 2);
            const uint32_t point = static_cast<uint32_t>(pointReg);
            setReg64(ctx, 16, pointReg);
            if (sext(node) == pathReg)
            {
                // The start: self's position on its polygon.
                copy12(point + 0x10u, self + 0x70u, 2, 3);
                const uint32_t polygon = g.ld32(node);
                setReg(ctx, 3, polygon);
                uint32_t index = 0xFFFFu;
                if (polygon != 0)
                {
                    const uint32_t base = g.ld32(mesh + 8u);
                    setReg(ctx, 2, polygon - base);
                    if (base != 0)
                    {
                        const uint64_t q = divu(polygon - base, 0x30u);
                        setReg64(ctx, 3, q);
                        setReg(ctx, 2, g.ld32(mesh + 4u));
                        if (static_cast<int64_t>(q) >= 0 && q < static_cast<uint64_t>(sext(g.ld32(mesh + 4u))))
                            index = static_cast<uint32_t>(q);
                    }
                }
                setReg(ctx, 3, index);
                setReg(ctx, 2, 0xFFFFu);
                g.st16(point + 0x20u, static_cast<uint16_t>(index));
                g.st16(point + 0x22u, 0xFFFFu);
                trackCall(trackReg, 0x20u, pointReg); // track->virtual +0x20(point): add it
                node = g.ld32(node + 4u);
                setReg(ctx, 17, node);
                continue;
            }
            setReg(ctx, 2, 0xFFFFFFFFu);
            const uint32_t edge = g.ld32(node + 0x1Cu);
            setReg(ctx, 6, edge);
            setReg(ctx, 4, edge + 1u);
            bool noEdge = edge == 0xFFFFFFFFu;
            if (!noEdge)
            {
                // The middle of the edge, pushed off it.
                uint32_t next = edge + 1u;
                const bool wrap = 2u < next;
                setReg(ctx, 2, wrap ? 1u : 0u);
                setReg(ctx, 7, 0xCu);
                if (wrap)
                    next = 0;
                const uint32_t polygon = g.ld32(node);
                const uint32_t a = mult(edge, 0xCu) + polygon;
                const uint32_t b = mult(next, 0xCu) + polygon;
                setReg(ctx, 3, a);
                setReg(ctx, 4, b);
                copy12(sp + 0x10u, a + 4u, 5, 7);
                copy12(sp + 0x20u, b + 4u, 3, 5);
                ctx->f[0] = g.ldf(sp + 0x20u);
                ctx->f[2] = g.ldf(sp + 0x24u);
                ctx->f[1] = add_s(g.ldf(sp + 0x10u), ctx->f[0]);
                ctx->f[3] = g.ldf(sp + 0x28u);
                g.stf(sp + 0x40u, ctx->f[1]);
                ctx->f[0] = add_s(g.ldf(sp + 0x14u), ctx->f[2]);
                g.stf(sp + 0x44u, ctx->f[0]);
                ctx->f[1] = add_s(g.ldf(sp + 0x18u), ctx->f[3]);
                g.stf(sp + 0x48u, ctx->f[1]);
                copy12(sp + 0x30u, sp + 0x40u, 2, 3);
                ctx->f[1] = mul_s(g.ldf(sp + 0x30u), ctx->f[20]);
                ctx->f[2] = mul_s(g.ldf(sp + 0x34u), ctx->f[20]);
                ctx->f[0] = mul_s(g.ldf(sp + 0x38u), ctx->f[20]);
                g.stf(sp + 0x40u, ctx->f[1]);
                g.stf(sp + 0x44u, ctx->f[2]);
                g.stf(sp + 0x48u, ctx->f[0]);
                copy12(sp, sp + 0x40u, 7, 8);
                copy12(point + 0x10u, sp, 4, 5);
                g.st16(point + 0x22u, static_cast<uint16_t>(edge));

                // The polygon's index.
                const uint32_t poly = g.ld32(node);
                setReg(ctx, 3, poly);
                uint32_t index = 0xFFFFu;
                setReg(ctx, 2, 0xFFFFu);
                if (poly != 0)
                {
                    const uint32_t base = g.ld32(mesh + 8u);
                    setReg(ctx, 2, poly - base);
                    if (base != 0)
                    {
                        const uint64_t q = divu(poly - base, 0x30u);
                        setReg64(ctx, 3, q);
                        setReg(ctx, 2, 0xFFFFu);
                        if (static_cast<int64_t>(q) >= 0)
                        {
                            setReg(ctx, 2, g.ld32(mesh + 4u));
                            if (q < static_cast<uint64_t>(sext(g.ld32(mesh + 4u))))
                                index = static_cast<uint32_t>(q);
                        }
                    }
                }
                setReg64(ctx, 2, index == 0xFFFFu ? 0xFFFFu : reg64(ctx, 3));
                g.st16(point + 0x20u, static_cast<uint16_t>(index));
                const uint32_t base = g.ld32(mesh + 8u);
                setReg(ctx, 4, base);
                const uint32_t index16 = static_cast<uint32_t>(reg64(ctx, 2)) & 0xFFFFu;
                setReg(ctx, 3, index16);
                uint32_t polygonAt = 0;
                if (base != 0)
                {
                    const bool inMesh = static_cast<uint64_t>(index16) < static_cast<uint64_t>(sext(g.ld32(mesh + 4u)));
                    const uint32_t at = mult(index16, 0x30u);
                    setReg(ctx, 2, at);
                    if (inMesh)
                        polygonAt = at + base;
                }
                setReg(ctx, 4, polygonAt);
                const uint32_t xz = sp;
                ctx->f[1] = g.ldf(point + 0x10u);
                setReg(ctx, 5, edge);
                setReg(ctx, 6, xz);
                g.stf(xz, ctx->f[1]);
                ctx->f[0] = g.ldf(point + 0x18u);
                g.stf(xz + 4u, ctx->f[0]);
                call(rdram, ctx, runtime, 0x1A7E40u, {}); // PushFromEdge_1A7E40(polygon, edge, &(x, z))
                ctx->f[0] = g.ldf(xz);
                g.stf(point + 0x10u, ctx->f[0]);
                ctx->f[1] = g.ldf(xz + 4u);
                g.stf(point + 0x18u, ctx->f[1]);
            }
            trackCall(trackReg, 0x20u, pointReg); // track->virtual +0x20(point): add it
            if (noEdge)
            {
                setReg(ctx, 23, 1u);
                trackCall(trackReg, 0x28u, pointReg); // track->virtual +0x28(point)
            }
            node = g.ld32(node + 4u);
            setReg(ctx, 17, node);
            setReg(ctx, 23, 0u);
        }
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, trackReg);
    call(rdram, ctx, runtime, 0x1A6818u, {}); // SmoothPath_1A6818(self, track)
    finish(trackReg);
}
} // namespace fn_001a5dd0

// ===== 0x1A6148 ExpandPathPolygon_1A6148 (was 001a6148_ExpandPathPolygon_1A6148.cpp) =====
// 0x1A6148 ExpandPathPolygon_1A6148(search, node): one step of the polygon path search (the mesh at search +0x14;
// polygons are 0x30 bytes from mesh +8, count at mesh +4; each polygon has three corners at +4/+0x10/+0x1C and
// neighbour indices at +0x28/+0x2A/+0x2C, flags +0x2E: 0x8000 blocked, the low 15 bits a cost). node = {+0 polygon,
// +4 parent node, +8 cost so far, +0x1C the edge it was entered by (-1 at the start), +0x14 closed}.
// For each neighbour polygon (mesh virtual +0x28 count, +0x30 nth) that is not blocked and not the parent's
// polygon: the step length is, from the start node, the distance from the middle of the shared edge to the goal
// (search +0x60), else the distance between the middles of the entry edge and the shared edge; the cost is node's
// cost + step + flags cost * search +0x84. The record for the neighbour (virtual +0x30 of the vtable at search
// +0x50) is updated when it is new or cheaper: edge back (which of the neighbour's three sides leads here), parent,
// cost, estimate (cost + SumParts_1A9368(search +0x2C, polygon, search +0xC)); it is pushed into the open queue
// (search +0x18: virtual +0x20, then marked open) or re-sorted there (virtual +0x28) when already open. Finally node
// is closed (+0x14 = 1); returns 1.
// The game's own quirks are kept: the shared side in node's polygon is found by comparing neighbour indices, and
// when none matches it uses whatever s4 held (the caller's s4 the first time); all vectors go through 12-byte
// stack copies that leave their words in registers, set here the same way.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001a6148 {
PS2X_DECOMP(0x1A6148, ExpandPathPolygon_1A6148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t search = arg(ctx, 0);
    const uint32_t node = arg(ctx, 1);
    uint32_t side = static_cast<uint32_t>(reg64(ctx, 20)); // s4: kept from one neighbour to the next
    const Frame frame(ctx, 0x1E0);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    enum { V0 = 2, V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10, T3 = 11, T4 = 12 };
    // a 12-byte copy (ldl/ldr + lw, sdl/sdr + sw) whose words are left in registers lo64 and hi32
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const auto setF = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto mult12 = [&](uint32_t x) { // mult rd, x, 12: rd = lo = low word, hi = high word
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * 12;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto virtualCall = [&](uint32_t obj, uint32_t slot) { // obj's vtable (at obj +0) function at slot
        const uint32_t vtable = g.ld32(obj);
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        R(V1, vtable);
        R(V0, fn);
        R(A0, obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + slot))));
        return call(rdram, ctx, runtime, fn, {});
    };
    const auto next = [](uint32_t corner) { return corner + 1u > 2u ? 0u : corner + 1u; };
    // PS2RECOMP-QUIRK: add.s, sub.s, mul.s, sqrt.s, cvt.s.w and c.le.s go through the PS2 float helpers
    // (the divu by 0x30 below can't divide by zero: the game's break for that is never reached)

    // polygon's index in the mesh (0xFFFF when it is 0, the mesh has no polygons or it is out of range); lo/hi as divu
    const uint32_t mesh = g.ld32(search + 0x14u);
    const auto indexOf = [&](uint32_t polygon, int out) {
        uint32_t index = 0xFFFFu;
        if (polygon != 0u)
        {
            const uint32_t base = g.ld32(mesh + 8u);
            R(V0, polygon - base);
            if (base != 0u)
            {
                const uint32_t offset = polygon - base;
                ctx->lo = sext(offset / 0x30u);
                ctx->hi = sext(offset % 0x30u);
                const uint32_t q = offset / 0x30u;
                // bltz looks at the low word; sltu compares the sign-extended words
                if (static_cast<int32_t>(q) >= 0 && static_cast<uint64_t>(sext(q)) < static_cast<uint64_t>(sext(g.ld32(mesh + 4u))))
                    index = q;
            }
        }
        R(out, index);
        return index;
    };

    R(A1, g.ld32(node));
    const uint32_t count = virtualCall(mesh, 0x28u); // mesh->virtual +0x28(polygon): neighbour count
    g.st32(sp(0x110u), count);
    if (count != 0u)
    {
        const float half = 0.5f;
        g.st32(sp(0x114u), sp(0x30u));
        g.st32(sp(0x118u), search + 0x60u);
        g.st32(sp(0x11Cu), sp(0x90u));
        g.st32(sp(0x120u), sp(0xD0u));
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t mesh2 = g.ld32(search + 0x14u);
            R(A3, mesh2);
            R(A2, i);
            R(A1, g.ld32(node));
            const uint32_t neighbour = virtualCall(mesh2, 0x30u); // mesh->virtual +0x30(polygon, i): nth neighbour
            R(T1, neighbour);
            R(T3, count);
            if (neighbour == 0u)
                continue;
            R(V0, g.ld16(neighbour + 0x2Eu) & 0x8000u);
            if ((g.ld16(neighbour + 0x2Eu) & 0x8000u) != 0u)
                continue; // blocked
            const uint32_t parent = g.ld32(node + 4u);
            R(V0, parent);
            if (parent != 0u)
            {
                R(V0, g.ld32(parent));
                if (g.ld32(parent) == neighbour)
                    continue; // back where we came from
            }
            const uint32_t polygon = g.ld32(node);
            R(V1, polygon);
            g.st32(sp(0u), neighbour);
            g.st32(sp(4u), node);

            // which of the neighbour's sides leads back to node's polygon (+0x28 when neither of the others does)
            const uint32_t here = indexOf(polygon, A1) & 0xFFFFu;
            R(A1, here);
            const uint32_t back1 = g.ld16(neighbour + 0x2Au) ^ here, back2 = g.ld16(neighbour + 0x2Cu) ^ here;
            R(V0, back1);
            R(A0, back2);
            R(A3, 2u);
            setReg64(ctx, V1, ~0ull);
            const uint32_t backSide = back2 == 0u ? 2u : back1 == 0u ? 1u : 0u;
            const uint32_t entryEdge = g.ld32(node + 0x1Cu);
            R(A1, entryEdge);

            if (entryEdge == 0xFFFFFFFFu)
            {
                // from the start: the middle of the shared edge (corners i and the next) to the goal
                const uint32_t corner2 = next(i);
                R(A2, i + 1u);
                R(A0, 2u < i + 1u ? 1u : 0u);
                const uint32_t off1 = mult12(i);
                R(V1, off1);
                R(V0, corner2);
                R(A1, polygon);
                const uint32_t off2 = mult12(corner2);
                R(A0, off2);
                R(V1, off1 + polygon);
                R(V0, off2 + polygon);
                copy12(sp(0x30u), off1 + polygon + 4u, A1, A3);
                copy12(sp(0x40u), off2 + polygon + 4u, T3, V1);
                f[1] = g.ldf(sp(0x30u));
                f[0] = g.ldf(sp(0x40u));
                R(A3, sp(0x30u));
                f[1] = add_s(f[1], f[0]);
                f[2] = g.ldf(sp(0x44u));
                f[3] = g.ldf(sp(0x48u));
                setF(sp(0x60u), f[1]);
                f[0] = add_s(g.ldf(sp(0x34u)), f[2]);
                setF(sp(0x64u), f[0]);
                f[1] = add_s(g.ldf(sp(0x38u)), f[3]);
                setF(sp(0x68u), f[1]);
                copy12(sp(0x50u), sp(0x60u), T0, T2);
                f[1] = mul_s(g.ldf(sp(0x50u)), half);
                f[2] = mul_s(g.ldf(sp(0x54u)), half);
                f[0] = mul_s(g.ldf(sp(0x58u)), half);
                setF(sp(0x60u), f[1]);
                setF(sp(0x64u), f[2]);
                setF(sp(0x68u), f[0]);
                copy12(sp(0x20u), sp(0x60u), V1, A0);
                const uint32_t goal = search + 0x60u;
                f[1] = g.ldf(goal);
                f[0] = g.ldf(sp(0x20u));
                R(T0, goal);
                f[1] = sub_s(f[1], f[0]);
                f[2] = g.ldf(sp(0x24u));
                f[3] = g.ldf(sp(0x28u));
                setF(sp(0x40u), f[1]);
                f[0] = sub_s(g.ldf(goal + 4u), f[2]);
                setF(sp(0x44u), f[0]);
                f[1] = sub_s(g.ldf(goal + 8u), f[3]);
                setF(sp(0x48u), f[1]);
                copy12(sp(0x30u), sp(0x40u), T2, T3);
            }
            else
            {
                // entered by an edge: from the middle of that edge to the middle of the shared one
                R(T4, polygon);
                R(T0, polygon);
                const uint32_t there = indexOf(neighbour, A0);
                const uint32_t edgeOff = mult12(entryEdge);
                R(V0, edgeOff);
                const uint32_t edge2 = next(entryEdge);
                R(V1, 2u);
                const uint32_t mine = there & 0xFFFFu;
                R(A0, mine);
                const uint32_t mine2 = g.ld16(polygon + 0x2Cu) ^ mine;
                R(A1, mine2);
                R(A3, edgeOff + polygon);
                R(V0, 2u < entryEdge + 1u ? 1u : 0u);
                R(A2, edge2);
                const uint32_t mine0 = g.ld16(polygon + 0x28u) ^ mine;
                const uint32_t edge2Off = mult12(edge2);
                R(V0, edge2Off);
                R(V1, mine0);
                if (mine0 == 0u)
                    side = 0u;
                R(A2, edge2Off + polygon);
                const uint32_t mine1 = g.ld16(polygon + 0x2Au) ^ mine;
                R(V0, mine1);
                copy12(sp(0x90u), edgeOff + polygon + 4u, V1, T0);
                R(V1, 1u);
                copy12(sp(0xA0u), edge2Off + polygon + 4u, A0, A3);
                if (mine1 == 0u)
                    side = 1u;
                R(T3, 2u);
                if (mine2 == 0u)
                    side = 2u;
                // the middle of the entry edge, to sp +0x80
                f[1] = g.ldf(sp(0x90u));
                f[0] = g.ldf(sp(0xA0u));
                R(V0, sp(0x90u));
                f[1] = add_s(f[1], f[0]);
                f[2] = g.ldf(sp(0xA4u));
                f[3] = g.ldf(sp(0xA8u));
                setF(sp(0xC0u), f[1]);
                f[0] = add_s(g.ldf(sp(0x94u)), f[2]);
                setF(sp(0xC4u), f[0]);
                f[1] = add_s(g.ldf(sp(0x98u)), f[3]);
                setF(sp(0xC8u), f[1]);
                copy12(sp(0xB0u), sp(0xC0u), V1, A0);
                f[1] = mul_s(g.ldf(sp(0xB0u)), half);
                f[2] = mul_s(g.ldf(sp(0xB4u)), half);
                f[0] = mul_s(g.ldf(sp(0xB8u)), half);
                setF(sp(0xC0u), f[1]);
                setF(sp(0xC4u), f[2]);
                setF(sp(0xC8u), f[0]);
                copy12(sp(0x80u), sp(0xC0u), A3, T0);
                // the middle of the shared edge (corners side and the next), to sp +0x90
                R(A1, 2u);
                const uint32_t sideOff = mult12(side);
                R(V0, sideOff);
                const uint32_t sideNext = static_cast<uint64_t>(sext(side + 1u)) > 2u ? 0u : side + 1u;
                R(A0, sideOff + polygon);
                R(V0, static_cast<uint64_t>(sext(side + 1u)) > 2u ? 1u : 0u);
                R(V1, sideNext);
                copy12(sp(0xD0u), sideOff + polygon + 4u, A1, A2);
                const uint32_t sideNextOff = mult12(sideNext);
                R(V0, sideNextOff);
                R(V1, sideNextOff + polygon);
                copy12(sp(0xE0u), sideNextOff + polygon + 4u, T2, T3);
                f[1] = g.ldf(sp(0xD0u));
                f[0] = g.ldf(sp(0xE0u));
                R(A1, sp(0xD0u));
                f[1] = add_s(f[1], f[0]);
                f[2] = g.ldf(sp(0xE4u));
                f[3] = g.ldf(sp(0xE8u));
                setF(sp(0x100u), f[1]);
                f[0] = add_s(g.ldf(sp(0xD4u)), f[2]);
                setF(sp(0x104u), f[0]);
                f[1] = add_s(g.ldf(sp(0xD8u)), f[3]);
                setF(sp(0x108u), f[1]);
                copy12(sp(0xF0u), sp(0x100u), A2, A3);
                f[1] = mul_s(g.ldf(sp(0xF0u)), half);
                f[2] = mul_s(g.ldf(sp(0xF4u)), half);
                f[0] = mul_s(g.ldf(sp(0xF8u)), half);
                setF(sp(0x100u), f[1]);
                setF(sp(0x104u), f[2]);
                setF(sp(0x108u), f[0]);
                copy12(sp(0x90u), sp(0x100u), T3, V0);
                // their difference, to sp +0x70
                f[1] = g.ldf(sp(0x80u));
                f[3] = g.ldf(sp(0x90u));
                f[2] = g.ldf(sp(0x84u));
                f[1] = sub_s(f[1], f[3]);
                f[4] = g.ldf(sp(0x94u));
                f[0] = g.ldf(sp(0x88u));
                f[3] = g.ldf(sp(0x98u));
                f[2] = sub_s(f[2], f[4]);
                setF(sp(0xA0u), f[1]);
                f[0] = sub_s(f[0], f[3]);
                setF(sp(0xA4u), f[2]);
                setF(sp(0xA8u), f[0]);
                copy12(sp(0x70u), sp(0xA0u), A1, A2);
            }
            // the step length
            const uint32_t step = entryEdge == 0xFFFFFFFFu ? sp(0x30u) : sp(0x70u);
            f[0] = mul_s(g.ldf(step), g.ldf(step));
            f[2] = mul_s(g.ldf(step + 4u), g.ldf(step + 4u));
            f[1] = mul_s(g.ldf(step + 8u), g.ldf(step + 8u));
            f[0] = add_s(f[0], f[2]);
            f[0] = add_s(f[0], f[1]);
            f[4] = sqrt_s(f[0]);

            // the cost through node: node's cost + step + the neighbour's own cost * search +0x84
            const uint32_t own = g.ld16(neighbour + 0x2Eu) & 0x7FFFu;
            R(V0, own);
            R(A1, neighbour);
            R(A2, node);
            f[3] = g.ldf(search + 0x84u);
            f[2] = g.ldf(node + 8u);
            f[0] = cvtsw(static_cast<int32_t>(own));
            f[1] = 0.0f;
            f[0] = mul_s(f[0], f[3]);
            f[4] = add_s(f[4], f[0]);
            f[2] = add_s(f[2], f[4]);
            f[1] = add_s(f[2], f[1]);
            setF(sp(8u), f[2]);
            setF(sp(0xCu), f[1]);
            // search's virtual +0x30 (vtable at search +0x50)(neighbour, node): the neighbour's record
            const uint32_t records = g.ld32(search + 0x50u);
            R(V1, records);
            const uint32_t findFn = g.ld32(records + 0x34u);
            R(V0, findFn);
            R(A0, search + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(records + 0x30u))));
            const uint32_t record = call(rdram, ctx, runtime, findFn, {});
            R(T3, count);
            if (record == 0u)
                continue;
            const bool open = g.ld32(record + 0x10u) != 0u;
            if (open || g.ld32(record + 0x14u) != 0u)
            {
                f[1] = g.ldf(record + 8u);
                f[0] = g.ldf(sp(8u));
                if (le_s(f[1], f[0]))
                    continue; // no cheaper
            }
            g.st32(record + 0x1Cu, backSide);
            g.st32(record + 4u, node);
            f[0] = g.ldf(sp(8u));
            g.stf(record + 8u, f[0]);
            call(rdram, ctx, runtime, 0x1A9368u, {search + 0x2Cu, g.ld32(sp(0u)), g.ld32(search + 0xCu)}); // SumParts
            f[1] = add_s(g.ldf(record + 8u), f[0]);
            g.stf(record + 0xCu, f[1]);
            if (g.ld32(record + 0x14u) != 0u)
                g.st32(record + 0x14u, 0u); // not closed any more
            R(V0, g.ld32(record + 0x10u));
            R(A1, record);
            const uint32_t queue = g.ld32(search + 0x18u);
            R(A2, queue);
            if (g.ld32(record + 0x10u) != 0u)
                virtualCall(queue, 0x28u); // already open: re-sort
            else
            {
                virtualCall(queue, 0x20u); // push
                R(T2, 1u);
                g.st32(record + 0x10u, 1u);
            }
            R(T3, count);
        }
    }
    R(V0, 1u);
    g.st32(node + 0x14u, 1u); // closed
    retVoid(ctx);
}
} // namespace fn_001a6148

// ===== 0x1A6818 SmoothPath_1A6818 (was 001a6818_SmoothPath_1A6818.cpp) =====
// 0x1A6818 SmoothPath_1A6818(nav, path): pulls the path (+0xC, nodes linked by +4) tight. For each node with a
// node before and after it: its portal is the edge (+0x22, to the next corner, 0..2) of its cell (+0x20 in the
// cell table at *(nav +0x14): +4 the count, +8 the 0x30-byte cells, corners at +4 / +0xC, 0xC apart). Where the
// straight line from the node before to the node after crosses the portal (Intersect2D_1A55D8 answering 2 or 3)
// the node moves there; else to the portal's middle. Either way its height comes from the cell's plane
// (PlaneOf_1A6ED0) when that is not vertical. Then works out (and leaves on the stack) the flat directions to its
// neighbours, and SnapToFloor_1A8020 the node before in its own cell.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a6818 {
PS2X_DECOMP(0x1A6818, SmoothPath_1A6818, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t nav = arg(ctx, 0), path = arg(ctx, 1);
    const Frame frame(ctx, 0x1B0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto copy2 = [&](uint32_t dst, uint32_t src) { g.stu64(dst, g.ldu64(src)); }; // x and z (two words)
    auto cellOf = [&](uint32_t node) -> uint32_t {
        const uint32_t table = g.ld32(nav + 0x14), cells = g.ld32(table + 8), index = g.ld16(node + 0x20);
        if (cells == 0 || index >= g.ld32(table + 4))
            return 0;
        return cells + index * 0x30;
    };
    // the flat vector at v from minus from, normalized in place (0 stays 0; sqrtf only for a NaN root)
    auto flatDir = [&](uint32_t v, uint32_t scratch, uint32_t to, uint32_t from) {
        copy2(scratch, to);
        g.stf(scratch, FPU_SUB_S(g.ldf(scratch), g.ldf(from)));
        g.stf(scratch + 4, FPU_SUB_S(g.ldf(scratch + 4), g.ldf(from + 4)));
        copy2(v, scratch);
        const float x = g.ldf(v), z = g.ldf(v + 4);
        const float lenSq = FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(z, z));
        if (setCC(ctx, FPU_C_EQ_S(lenSq, 0.0f)))
        {
            g.st32(v + 4, 0);
            g.st32(v, 0);
            return;
        }
        float len = FPU_SQRT_S(lenSq);
        if (!setCC(ctx, FPU_C_EQ_S(len, len)))
        {
            ctx->f[12] = lenSq;
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            len = ctx->f[0];
        }
        const float k = FPU_DIV_S(1.0f, len);
        g.stf(v, FPU_MUL_S(g.ldf(v), k));
        g.stf(v + 4, FPU_MUL_S(g.ldf(v + 4), k));
    };

    uint32_t before = g.ld32(path + 0xC), node = g.ld32(before + 4);
    if (node == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t after = g.ld32(node + 4); after != 0; after = g.ld32(after + 4))
    {
        const uint32_t cell = cellOf(node);
        const uint32_t edge = g.ld16(node + 0x22), nextEdge = edge + 1 > 2 ? 0u : edge + 1;
        const uint32_t cornerA = cell + 4 + edge * 0xC, cornerB = cell + 4 + nextEdge * 0xC;
        const uint32_t a = at(0x20), b = at(0x30); // the portal's two ends, flat (x, z)
        g.st32(a + 4, g.ld32(cornerA + 8));
        g.st32(a, g.ld32(cornerA));
        g.st32(b, g.ld32(cornerB));
        g.st32(b + 4, g.ld32(cornerB + 8));
        copy2(at(0), a);
        copy2(at(8), b);
        g.st32(at(0x18), 0);
        copy2(a, at(0));
        copy2(b, at(8));
        const uint32_t from = at(0x60), to = at(0x70); // the line from the node before to the node after, flat
        g.st32(from, g.ld32(before + 0x10));
        g.st32(from + 4, g.ld32(before + 0x18));
        g.st32(to, g.ld32(after + 0x10));
        g.st32(to + 4, g.ld32(after + 0x18));
        copy2(at(0x40), from);
        copy2(at(0x48), to);
        g.st32(at(0x58), 0);
        const uint32_t crossing = call(rdram, ctx, runtime, 0x1A55D8u, {at(0x40), at(0), from});
        const uint32_t spot = at(0x80); // the new place (x, y, z)
        g.st32(spot, g.ld32(from));
        g.st32(spot + 8, g.ld32(from + 4));
        g.st32(spot + 4, 0);
        call(rdram, ctx, runtime, 0x1A6ED0u, {at(0x90), cell});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(at(0xB0) + o, g.ld32(at(0x90) + o));
        const float ny = g.ldf(at(0xB4)), d = g.ldf(at(0xA0));
        if (!setCC(ctx, FPU_C_EQ_S(ny, 0.0f))) // the height on the cell's plane
        {
            const float sum = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(at(0xB0)), g.ldf(spot)),
                                                  FPU_MUL_S(g.ldf(at(0xB8)), g.ldf(spot + 8))), d);
            g.stf(spot + 4, FPU_DIV_S(-sum, ny));
        }
        if (crossing - 2 >= 2) // no crossing: the portal's middle (the end facing the line is picked, then not used)
        {
            flatDir(at(0x90), at(0xA0), b, a);
            flatDir(at(0xA0), at(0xB0), from, a);
            const float side =
                FPU_ADD_S(FPU_MUL_S(g.ldf(at(0x90)), g.ldf(from)), FPU_MUL_S(g.ldf(at(0x94)), g.ldf(from + 4)));
            const uint32_t end = setCC(ctx, FPU_C_LT_S(0.0f, side)) ? b : a;
            g.st32(spot, g.ld32(end));
            g.st32(spot + 8, g.ld32(end + 4));
            g.stf(spot, FPU_MUL_S(FPU_ADD_S(g.ldf(a), g.ldf(b)), 0.5f));
            g.stf(spot + 8, FPU_MUL_S(FPU_ADD_S(g.ldf(a + 4), g.ldf(b + 4)), 0.5f));
        }
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(node + 0x10 + o, g.ld32(spot + o));
        // the flat directions from the node to its neighbours (worked out, not used)
        g.st32(at(0x90), g.ld32(before + 0x10));
        g.st32(at(0x94), g.ld32(before + 0x18));
        g.st32(at(0xA0), g.ld32(node + 0x10));
        g.st32(at(0xA4), g.ld32(node + 0x18));
        g.st32(at(0xB0), g.ld32(after + 0x10));
        g.st32(at(0xB4), g.ld32(after + 0x18));
        flatDir(at(0xC0), at(0xD0), at(0x90), at(0xA0));
        flatDir(at(0xD0), at(0xE0), at(0xB0), at(0xA0));
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(at(0xE0) + o, g.ld32(before + 0x10 + o));
        const uint32_t beforeCell = cellOf(before);
        setReg(ctx, 7, g.ld32(before + 0x18)); // a3: left by the copy
        call(rdram, ctx, runtime, 0x1A8020u, {beforeCell, at(0xE0)});
        before = node;
        node = after;
    }
    retVoid(ctx);
}
} // namespace fn_001a6818

// ===== 0x1A6EA0 DeletingDtor_69B490_1A6EA0 (was 001a6ea0_DeletingDtor_69B490_1A6EA0.cpp) =====
// 0x1A6EA0 DeletingDtor_69B490_1A6EA0(obj, flags): sets obj +0x50 (a vtable) to 0x69B490, then frees obj
// (OperatorDelete_2022E0) when bit 0 of flags is set. (funcs2 starts it 2 words early, a dead tail; it is reached
// only through a vtable.)
#include "ps2x_decomp.h"
namespace fn_001a6ea0 {
PS2X_DECOMP(0x1A6EA0, DeletingDtor_69B490_1A6EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x10);
    setReg(ctx, 2, 0x69B490u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    g.st32(obj + 0x50, 0x69B490u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a6ea0

// ===== 0x1A6ED0 PlaneOf_1A6ED0 (was 001a6ed0_PlaneOf_1A6ED0.cpp) =====
// 0x1A6ED0 PlaneOf_1A6ED0(plane, tri): the normal of the triangle at tri+4/+0x10/+0x1C, (p1 - p0) x (p2 - p0),
// scaled to length 1 when its length (sqrt of 0x1190B0(plane, plane)) is above 0, and +0x10 = -(normal . p0).
// Returns plane.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a6ed0 {
PS2X_DECOMP(0x1A6ED0, PlaneOf_1A6ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plane = arg(ctx, 0), tri = arg(ctx, 1);
    const uint32_t p0 = tri + 4u, p1 = tri + 0x10u, p2 = tri + 0x1Cu;
    Frame f(ctx, 0x50);
    g.st64(f.at(0x20u), reg64(ctx, 31)); // the prologue's saves, which 0x1190B0 sees next to the edges
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[17], 16);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
    }
    const float e1x = FPU_SUB_S(g.ldf(p1), g.ldf(p0));
    g.stf(f.at(0), e1x);
    const float e1y = FPU_SUB_S(g.ldf(p1 + 4u), g.ldf(p0 + 4u));
    g.stf(f.at(4u), e1y);
    const float e1z = FPU_SUB_S(g.ldf(p1 + 8u), g.ldf(p0 + 8u));
    g.stf(f.at(8u), e1z);
    const float e2x = FPU_SUB_S(g.ldf(p2), g.ldf(p0));
    g.stf(f.at(0x10u), e2x);
    const float e2y = FPU_SUB_S(g.ldf(p2 + 4u), g.ldf(p0 + 4u));
    g.stf(f.at(0x14u), e2y);
    const float e2z = FPU_SUB_S(g.ldf(p2 + 8u), g.ldf(p0 + 8u));
    g.stf(f.at(0x18u), e2z);
    g.stf(plane + 8u, FPU_SUB_S(FPU_MUL_S(e1x, e2y), FPU_MUL_S(e1y, e2x)));
    g.stf(plane + 4u, FPU_SUB_S(FPU_MUL_S(e1z, e2x), FPU_MUL_S(e1x, e2z)));
    g.stf(plane, FPU_SUB_S(FPU_MUL_S(e1y, e2z), FPU_MUL_S(e1z, e2y)));
    setReg(ctx, 2, p1);
    setReg(ctx, 3, p2);
    call(rdram, ctx, runtime, 0x1190B0u, {plane, plane});
    const float len = FPU_SQRT_S(ctx->f[0]);
    const float scale = FPU_C_OLT_S(0.0f, len) ? FPU_DIV_S(1.0f, len) : len;
    const float nx = FPU_MUL_S(g.ldf(plane), scale), ny = FPU_MUL_S(g.ldf(plane + 4u), scale), nz = FPU_MUL_S(g.ldf(plane + 8u), scale);
    g.stf(plane, nx);
    g.stf(plane + 4u, ny);
    g.stf(plane + 8u, nz);
    ctx->f[0] = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, g.ldf(p0)), FPU_MUL_S(ny, g.ldf(p0 + 4u))), FPU_MUL_S(nz, g.ldf(p0 + 8u))));
    g.stf(plane + 0x10u, ctx->f[0]);
    ret(ctx, plane);
}
} // namespace fn_001a6ed0

// ===== 0x1A7028 Reset_1A7028 (was 001a7028_Reset_1A7028.cpp) =====
// 0x1A7028 Reset_1A7028(obj): obj+0x84 = 0, then 0x1A9048(obj).
#include "ps2x_decomp.h"
namespace fn_001a7028 {
PS2X_DECOMP(0x1A7028, Reset_1A7028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x84u, 0);
    setReg(ctx, 2, obj);
    call(rdram, ctx, runtime, 0x1A9048u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a7028

// ===== 0x1A7048 SetPositionAndSetup_1A7048 (was 001a7048_SetPositionAndSetup_1A7048.cpp) =====
// 0x1A7048 SetPositionAndSetup_1A7048(self, a1, pos): copies the 12-byte position pos to self+0x70 (an unaligned
// 8-byte copy and a word) and goes on to Setup_1A91B0 with the same arguments.
#include "ps2x_decomp.h"
namespace fn_001a7048 {
PS2X_DECOMP(0x1A7048, SetPositionAndSetup_1A7048, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0), pos = arg(ctx, 2);
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg64(ctx, 2, reg64(ctx, 6));
    const uint64_t xy = g.ldu64(pos);
    const uint32_t z = g.ld32(pos + 8u);
    setReg64(ctx, 7, xy);
    setReg(ctx, 8, z);
    g.stu64(self + 0x70u, xy);
    g.st32(self + 0x78u, z);
    call(rdram, ctx, runtime, 0x1A91B0u, {}); // Setup_1A91B0(self, a1, pos)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001a7048

// ===== 0x1A7090 SameKey_1A7090 (was 001a7090_SameKey_1A7090.cpp) =====
// 0x1A7090 SameKey_1A7090(obj, key): 1 when the word at key equals obj +0xC, else 0. (funcs2 starts it 2 words early, a dead
// tail.)
#include "ps2x_decomp.h"
namespace fn_001a7090 {
PS2X_DECOMP(0x1A7090, SameKey_1A7090, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mine = g.ld32(arg(ctx, 0) + 0xCu);
    setReg(ctx, 3, mine);
    ret(ctx, g.ld32(arg(ctx, 1)) == mine ? 1u : 0u);
}
} // namespace fn_001a7090

// ===== 0x1A70B8 DeletingDtor_69B588_1A70B8 (was 001a70b8_DeletingDtor_69B588_1A70B8.cpp) =====
// 0x1A70B8 DeletingDtor_69B588_1A70B8(obj, flags): sets obj +0x18 (a vtable) to 0x69B588, then frees obj (OperatorDelete_2022E0) when bit 0
// of flags is set. Reached only through a vtable. (funcs2 starts it 4 words early, dead tails.)
#include "ps2x_decomp.h"
namespace fn_001a70b8 {
PS2X_DECOMP(0x1A70B8, DeletingDtor_69B588_1A70B8, ps2x_decomp::Calls)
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
} // namespace fn_001a70b8

// ===== 0x1A70F0 InitHandle (was 001a70f0_InitHandle.cpp) =====
// 0x1A70F0 InitHandle(obj): obj+0 = 0, +0x20 (16-bit) = 0xFFFF, +4 = 0, +8 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001a70f0 {
PS2X_DECOMP(0x1A70F0, InitHandle, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st16(obj + 0x20, 0xFFFFu);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001a70f0

// ===== 0x1A7110 DoNothing_1A7110 (was 001a7110_DoNothing_1A7110.cpp) =====
// 0x1A7110 DoNothing_1A7110(): an empty method.
#include "ps2x_decomp.h"
namespace fn_001a7110 {
PS2X_DECOMP(0x1A7110, DoNothing_1A7110, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001a7110

// ===== 0x1A7118 ReleaseAllNodes_1A7118 (was 001a7118_ReleaseAllNodes_1A7118.cpp) =====
// 0x1A7118 ReleaseAllNodes_1A7118(list): hands every node of the list (+0x10, linked by +8) back to the pool at
// +8 (PushFront_1A54A0), first taking the list's +0x1C off the use count of each node's handle entry (not below 0);
// then clears +0xC, +0x14 and +0x10.
#include "ps2x_decomp.h"
namespace fn_001a7118 {
PS2X_DECOMP(0x1A7118, ReleaseAllNodes_1A7118, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // the node's handle entry, or 0 when the table is missing or the handle out of range
    auto entryOf = [&](uint32_t handle) -> uint32_t {
        const uint32_t table = g.ld32(0x6F81B8u);
        if (table == 0 || handle >= g.ld32(0x6F81B4u))
            return 0;
        return table + handle * 0x30;
    };
    const uint32_t list = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    if (g.ld32(list + 0x10) == 0)
        setReg(ctx, 2, 0x700000u); // v0 as the game leaves it: the table's upper half
    for (uint32_t node = g.ld32(list + 0x10); node != 0;)
    {
        const uint32_t entry = entryOf(g.ld16(node + 0x20));
        if (entry != 0)
        {
            const uint32_t word = g.ld16(entry + 0x2E), uses = word & 0x7FFF, amount = g.ld16(list + 0x1C);
            const uint32_t left = uses < amount ? 0u : (uses - amount) & 0xFFFF;
            g.st16(entry + 0x2E, (left & 0x7FFF) | (word & 0x8000));
        }
        const uint32_t next = g.ld32(node + 8);
        call(rdram, ctx, runtime, 0x1A54A0u, {g.ld32(list + 8), node});
        node = next;
    }
    g.st32(list + 0xC, 0);
    g.st32(list + 0x14, 0);
    g.st32(list + 0x10, 0);
    retVoid(ctx);
}
} // namespace fn_001a7118

// ===== 0x1A71F8 AddNode_1A71F8 (was 001a71f8_AddNode_1A71F8.cpp) =====
// 0x1A71F8 AddNode_1A71F8(list, node): PushFrontList_1A9E00(list, node), then, when the node has a handle,
// adds the list's +0x1C to the use count of its entry (15 bits, the flag kept). A missing entry is not checked: the
// game
// then updates the halfword at address 0x2E.
#include "ps2x_decomp.h"
namespace fn_001a71f8 {
PS2X_DECOMP(0x1A71F8, AddNode_1A71F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // the node's handle entry, or 0 when the table is missing or the handle out of range
    auto entryOf = [&](uint32_t handle) -> uint32_t {
        const uint32_t table = g.ld32(0x6F81B8u);
        if (table == 0 || handle >= g.ld32(0x6F81B4u))
            return 0;
        return table + handle * 0x30;
    };
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x1A9E00u, {list, node});
    const uint32_t handle = g.ld16(node + 0x20);
    if (handle != 0xFFFF)
    {
        const uint32_t entry = entryOf(handle), word = g.ld16(entry + 0x2E);
        g.st16(entry + 0x2E, ((word & 0x7FFF) + g.ld16(list + 0x1C) & 0x7FFF) | (word & 0x8000));
        setReg(ctx, 2, word & 0x8000); // v0 as the game leaves it: the flag
    }
    else
        setReg(ctx, 2, 0x700000u); // (the table's upper half)
    retVoid(ctx);
}
} // namespace fn_001a71f8

// ===== 0x1A7288 RemoveNode_1A7288 (was 001a7288_RemoveNode_1A7288.cpp) =====
// 0x1A7288 RemoveNode_1A7288(list, node): when the node has a handle, takes the list's +0x1C off the use count
// of its entry (not below 0, the flag kept; a missing entry is not checked, so the halfword at 0x2E is used), then
// ListUnlink_1A9E38(list, node).
#include "ps2x_decomp.h"
namespace fn_001a7288 {
PS2X_DECOMP(0x1A7288, RemoveNode_1A7288, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // the node's handle entry, or 0 when the table is missing or the handle out of range
    auto entryOf = [&](uint32_t handle) -> uint32_t {
        const uint32_t table = g.ld32(0x6F81B8u);
        if (table == 0 || handle >= g.ld32(0x6F81B4u))
            return 0;
        return table + handle * 0x30;
    };
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const Frame frame(ctx, 0x10);
    const uint32_t handle = g.ld16(node + 0x20);
    if (handle != 0xFFFF)
    {
        const uint32_t entry = entryOf(handle), word = g.ld16(entry + 0x2E), uses = word & 0x7FFF;
        const uint32_t amount = g.ld16(list + 0x1C);
        const uint32_t left = uses < amount ? 0u : (uses - amount) & 0xFFFF;
        g.st16(entry + 0x2E, (left & 0x7FFF) | (word & 0x8000));
    }
    call(rdram, ctx, runtime, 0x1A9E38u, {list, node});
    retVoid(ctx);
}
} // namespace fn_001a7288

// ===== 0x1A7320 ClearField1000 (was 001a7320_ClearField1000.cpp) =====
// 0x1A7320 ClearField1000(obj): obj+0x1000 = 0 after an empty wait loop of 256 turns (the loop does nothing here);
// returns obj.
#include "ps2x_decomp.h"
namespace fn_001a7320 {
PS2X_DECOMP(0x1A7320, ClearField1000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x1000, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001a7320

// ===== 0x1A7358 FindCrossedEdge_1A7358 (was 001a7358_FindCrossedEdge_1A7358.cpp) =====
// 0x1A7358 FindCrossedEdge_1A7358(tri, seg, edgeOut, indexOut, mode): builds the floor triangle's three edges
// (A-B, B-C, C-A from the x/z pairs at +0x4/+0xC, +0x10/+0x18, +0x1C/+0x24) as 0x1C-byte records on the stack and
// tests each one against the moving segment: 0x1A5758 with the end point (seg +8) and the start point (seg), then
// 0x1A55D8 for the crossing. On a crossing (2 or 3) it stores the edge's neighbour id (+0x28 + i*2) and the edge
// number and returns 2. With no crossing it returns 1 when the end point is outside all three edges, else 0.
// The function list runs this entry on into the next functions; only this first function is written here.
// The corner words are copied as raw bits (lwc1 / swc1).
// Each record's +0x10 / +0x14 come from a temporary whose last 8 bytes are never set (stack leftovers).
// The temporaries as the copies leave them.
#include "ps2x_decomp.h"
namespace fn_001a7358 {
PS2X_DECOMP(0x1A7358, FindCrossedEdge_1A7358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), seg = arg(ctx, 1), edgeOut = arg(ctx, 2), indexOut = arg(ctx, 3);
    const uint32_t mode = static_cast<uint32_t>(reg64(ctx, 8));
    Frame f(ctx, 0x170);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x160u, 0x150u, 0x140u, 0x130u, 0x120u, 0x110u, 0x100u, 0xF0u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0xE0u), q[16]);
        g.st64(f.at(0xE8u), q[17]);
        g.st64(f.at(0xD0u), reg64(ctx, 31));
    }
    g.st32(f.at(0xC0u), indexOut);
    for (uint32_t k = 0; k < 3; ++k)
        g.st32(f.at(0x18u + k * 0x1Cu), 0);
    const uint32_t ax = g.ld32(tri + 0x4u), az = g.ld32(tri + 0xCu), bx = g.ld32(tri + 0x10u), bz = g.ld32(tri + 0x18u);
    const uint32_t cx = g.ld32(tri + 0x1Cu), cz = g.ld32(tri + 0x24u);
    const uint32_t spare0 = g.ld32(f.at(0x70u)), spare1 = g.ld32(f.at(0x74u));
    auto putEdge = [&](uint32_t e, uint32_t x0, uint32_t z0, uint32_t x1, uint32_t z1)
    {
        g.st32(e + 0x0u, x0); g.st32(e + 0x4u, z0); g.st32(e + 0x8u, x1); g.st32(e + 0xCu, z1);
        g.st32(e + 0x10u, spare0); g.st32(e + 0x14u, spare1); g.st32(e + 0x18u, 0);
    };
    putEdge(f.at(0x00u), ax, az, bx, bz);
    putEdge(f.at(0x1Cu), bx, bz, cx, cz);
    putEdge(f.at(0x38u), cx, cz, ax, az);
    const uint32_t temps[][2] = {{0x60u, cx}, {0x64u, cz}, {0x68u, ax}, {0x6Cu, az}, {0x78u, 0}, {0x80u, cx}, {0x84u, cz},
                                 {0x90u, ax}, {0x94u, az}, {0xA0u, bx}, {0xA4u, bz}, {0xB0u, cx}, {0xB4u, cz}};
    for (const auto &t : temps)
        g.st32(f.at(t[0]), t[1]);
    setReg64(ctx, 6, (static_cast<uint64_t>(az) << 32) | ax); // a2 keeps the last copied pair
    uint32_t outside = 0;
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t edge = f.at(i * 0x1Cu);
        ctx->f[12] = 0.0f;
        if (call(rdram, ctx, runtime, 0x1A5758u, {edge, seg + 8u}) == 2)
        {
            ++outside;
            continue;
        }
        ctx->f[12] = 0.0f;
        if (call(rdram, ctx, runtime, 0x1A5758u, {edge, seg}) == 1)
            continue;
        const uint32_t crossing = call(rdram, ctx, runtime, 0x1A55D8u, {seg, edge, mode});
        if (crossing - 2u < 2u)
        {
            g.st16(edgeOut, g.ld16(tri + 0x28u + i * 2u));
            g.st32(g.ld32(f.at(0xC0u)), i);
            ret(ctx, 2);
            return;
        }
    }
    ret(ctx, outside == 3 ? 1u : 0u);
}
} // namespace fn_001a7358

// ===== 0x1A7678 InsideAllEdges_1A7678 (was 001a7678_InsideAllEdges_1A7678.cpp) =====
// 0x1A7678 InsideAllEdges_1A7678(tri, point): builds the triangle's three edges on the stack (28 bytes each: from
// (x, z) = (+4, +0xC), (+0x10, +0x18), (+0x1C, +0x24) to the next corner, then 8 bytes copied from an unset stack
// slot and a 0 word) and tests point against each with 0x1A5758(edge, point, f12 = 0). Returns 1 when none of the
// three tests returned 1, else 0.
// the corners as raw float bits (the game moves them with lwc1 / swc1)
#include "ps2x_decomp.h"
namespace fn_001a7678 {
PS2X_DECOMP(0x1A7678, InsideAllEdges_1A7678, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), point = arg(ctx, 1);
    Frame f(ctx, 0x120);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0xC0u), reg64(ctx, 31));
    }
    for (uint32_t k = 0; k < 3; ++k)
        g.st32(f.at(0x18u + k * 28u), 0);
    const uint32_t x0 = g.ld32(tri + 4u), z0 = g.ld32(tri + 0xCu), x1 = g.ld32(tri + 0x10u), z1 = g.ld32(tri + 0x18u);
    auto build = [&](uint32_t to, uint32_t from, uint32_t toCorner) // the game's copies through 0x60..0x78
    {
        g.st64(f.at(0x60u), g.ld64(f.at(from)));
        const uint64_t q = g.ld64(f.at(toCorner));
        g.st64(f.at(0x68u), q);
        g.st32(f.at(0x78u), 0);
        g.st64(f.at(to), g.ld64(f.at(0x60u)));
        g.st64(f.at(to + 8u), g.ld64(f.at(0x68u)));
        g.st64(f.at(to + 0x10u), g.ld64(f.at(0x70u)));
        return q;
    };
    g.st32(f.at(0x80u), x0);
    g.st32(f.at(0x84u), z0);
    g.st32(f.at(0x90u), x1);
    g.st32(f.at(0x94u), z1);
    build(0, 0x80u, 0x90u);
    const uint32_t z2 = g.ld32(tri + 0x24u), x2 = g.ld32(tri + 0x1Cu);
    g.st32(f.at(0x18u), g.ld32(f.at(0x78u)));
    g.st32(f.at(0xA0u), x1);
    g.st32(f.at(0xA4u), z1);
    g.st32(f.at(0xB0u), x2);
    g.st32(f.at(0xB4u), z2);
    build(0x1Cu, 0xA0u, 0xB0u);
    g.st32(f.at(0x80u), x2);
    g.st32(f.at(0x34u), g.ld32(f.at(0x78u)));
    g.st32(f.at(0x84u), z2);
    g.st32(f.at(0x90u), x0);
    g.st32(f.at(0x94u), z0);
    const uint64_t last = build(0x38u, 0x80u, 0x90u);
    g.st32(f.at(0x50u), g.ld32(f.at(0x78u)));
    setReg64(ctx, 6, last);
    int32_t misses = 0;
    for (uint32_t k = 0; k < 3; ++k)
    {
        ctx->f[12] = 0.0f;
        if (call(rdram, ctx, runtime, 0x1A5758u, {f.at(k * 28u), point}) != 1)
            ++misses;
    }
    ret(ctx, misses == 3 ? 1u : 0u);
}
} // namespace fn_001a7678

// ===== 0x1A78A8 SlideAlongEdge_1A78A8 (was 001a78a8_SlideAlongEdge_1A78A8.cpp) =====
// 0x1A78A8 SlideAlongEdge_1A78A8(tri, move, edge): edge `edge` of the triangle runs from corner edge to the next
// (corners: x at +4, z at +0xC, 12 bytes apart; after corner 2 comes 0). The move's end (move+8, 2D) is projected
// onto the edge's direction from its start (move+0): end = start + dir * ((end - start) . dir), with a zero-length
// edge giving dir 0. Then 0x1A57D8(move, end) stores it, 0x1A7B70(tri, start) and 0x1A57C0(move, start) pull the
// start inside, 0x1A7E40(tri, edge, end) clips the end, and 0x1A57D8(move, end) stores it again.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// 2D vectors (x, z) live in stack pairs as in the game: sp+0x20 the direction, sp+0x30 / 0x40 / 0x50 temporaries.
// a2 / a3 / t0 still hold the offset, the direction and the end as 64-bit pairs.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a78a8 {
PS2X_DECOMP(0x1A78A8, SlideAlongEdge_1A78A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), move = arg(ctx, 1), edge = arg(ctx, 2);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0xA0u), q[0]);
        g.st64(f.at(0xA8u), q[1]);
        g.st64(f.at(0x90u), q[2]);
        g.st64(f.at(0x98u), q[3]);
        g.st64(f.at(0x80u), q[4]);
        g.st64(f.at(0x88u), q[5]);
        g.st64(f.at(0x70u), q[6]);
        g.st64(f.at(0x78u), q[7]);
        g.st64(f.at(0x60u), reg64(ctx, 31));
    }
    const uint32_t s0 = f.at(0), s8 = f.at(8u), s20 = f.at(0x20u), s30 = f.at(0x30u), s40 = f.at(0x40u), s50 = f.at(0x50u);
    auto copy2 = [&](uint32_t to, uint32_t from) { g.st32(to, g.ld32(from)); g.st32(to + 4u, g.ld32(from + 4u)); };
    const uint32_t next = edge + 1 > 2 ? 0u : edge + 1;
    const uint32_t a = tri + edge * 12u, b = tri + next * 12u;
    g.stf(s30, g.ldf(b + 4u));
    g.stf(s30 + 4u, g.ldf(b + 0xCu));
    g.stf(s20, g.ldf(a + 4u));
    g.stf(s20 + 4u, g.ldf(a + 0xCu));
    copy2(s0, s20);
    copy2(s8, s30);
    g.st32(f.at(0x18u), 0);
    copy2(s30, s8);
    g.stf(s30, FPU_SUB_S(g.ldf(s30), g.ldf(s0)));
    g.stf(s30 + 4u, FPU_SUB_S(g.ldf(s30 + 4u), g.ldf(s0 + 4u)));
    copy2(s20, s30);
    const float dx = g.ldf(s20), dz = g.ldf(s20 + 4u);
    const float length2 = FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dz, dz));
    ctx->f[12] = length2; // left in f12 for the calls below
    if (setCC(ctx, FPU_C_EQ_S(length2, 0.0f)))
    {
        g.stf(s20 + 4u, 0.0f);
        g.stf(s20, 0.0f);
    }
    else
    {
        float length = FPU_SQRT_S(length2);
        if (!setCC(ctx, FPU_C_EQ_S(length, length))) // NaN: the library sqrtf
        {
            ctx->f[12] = length2;
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            length = ctx->f[0];
        }
        const float inv = FPU_DIV_S(1.0f, length);
        g.stf(s20, FPU_MUL_S(g.ldf(s20), inv));
        g.stf(s20 + 4u, FPU_MUL_S(g.ldf(s20 + 4u), inv));
    }
    copy2(s40, move + 8u);
    g.stf(s40, FPU_SUB_S(g.ldf(s40), g.ldf(move)));
    g.stf(s40 + 4u, FPU_SUB_S(g.ldf(s40 + 4u), g.ldf(move + 4u)));
    copy2(s30, s40);
    const float along = FPU_ADD_S(FPU_MUL_S(g.ldf(s30), g.ldf(s20)), FPU_MUL_S(g.ldf(s30 + 4u), g.ldf(s20 + 4u)));
    const uint64_t dir64 = g.ld64(s20);
    copy2(s50, s20);
    g.stf(s50 + 4u, FPU_MUL_S(g.ldf(s50 + 4u), along));
    g.stf(s50, FPU_MUL_S(g.ldf(s50), along));
    const uint64_t offset64 = g.ld64(s50);
    copy2(s40, s50);
    copy2(s30, s40);
    copy2(s50, move);
    g.stf(s50, FPU_ADD_S(g.ldf(s50), g.ldf(s30)));
    g.stf(s50 + 4u, FPU_ADD_S(g.ldf(s50 + 4u), g.ldf(s30 + 4u)));
    copy2(s40, s50);
    setReg64(ctx, 6, offset64);
    setReg64(ctx, 7, dir64);
    setReg64(ctx, 8, g.ld64(s50));
    call(rdram, ctx, runtime, 0x1A57D8u, {move, s40});
    copy2(s40, move);
    setReg64(ctx, 7, g.ld64(move));
    call(rdram, ctx, runtime, 0x1A7B70u, {tri, s40});
    call(rdram, ctx, runtime, 0x1A57C0u, {move, s40});
    copy2(s40, move + 8u);
    setReg64(ctx, 7, g.ld64(move + 8u));
    call(rdram, ctx, runtime, 0x1A7E40u, {tri, edge, s40});
    call(rdram, ctx, runtime, 0x1A57D8u, {move, s40});
    retVoid(ctx);
}
} // namespace fn_001a78a8

// ===== 0x1A7B70 PullInsideTriangle_1A7B70 (was 001a7b70_PullInsideTriangle_1A7B70.cpp) =====
// 0x1A7B70 PullInsideTriangle_1A7B70(tri, pos): from the triangle's centre (the mean of its corners +4, +0x10, +0x1C)
// to pos (x at +0, z at +4) it asks 0x1A7358(tri, &segment, &t, &u, &hit) where the segment leaves the triangle.
// Result 0 moves pos to the centre; result 2 moves it from the centre toward the hit point by the hit distance less
// 1 (or 0.9 of it when it is 10 or less). Returns 1 then, 0 for any other result (pos unchanged).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a7b70 {
PS2X_DECOMP(0x1A7B70, PullInsideTriangle_1A7B70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), pos = arg(ctx, 1);
    Frame f(ctx, 0x90);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x70u), q[0]);
        g.st64(f.at(0x78u), q[1]);
        g.st64(f.at(0x60u), reg64(ctx, 31));
        g.stf(f.at(0x80u), ctx->f[20]);
    }
    auto corner = [&](uint32_t off, uint32_t k) { return g.ldf(tri + off + k * 4u); };
    float sum[3], centre[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        sum[k] = FPU_ADD_S(corner(4u, k), corner(0x10u, k));
        g.stf(f.at(0x40u + k * 4u), sum[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(f.at(0x30u + k * 4u), sum[k]);
    for (uint32_t k = 0; k < 3; ++k)
    {
        sum[k] = FPU_ADD_S(sum[k], corner(0x1Cu, k));
        g.stf(f.at(0x40u + k * 4u), sum[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(f.at(0x20u + k * 4u), sum[k]);
    const float third = asFloat(0x3EAAAA3Bu);
    for (uint32_t k = 0; k < 3; ++k)
    {
        centre[k] = FPU_MUL_S(sum[k], third);
        g.stf(f.at(0x40u + k * 4u), centre[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(f.at(0x10u + k * 4u), centre[k]);
    const float cx = centre[0], cz = centre[2];
    g.stf(f.at(0x40u), cx);
    g.stf(f.at(0x44u), cz);
    g.stf(f.at(0x20u), cx); // segment: centre (x, z) to pos
    g.stf(f.at(0x24u), cz);
    g.st64(f.at(0x28u), g.ld64(pos));
    g.st32(f.at(0x38u), 0);
    const int32_t result = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1A7358u, {tri, f.at(0x20u), f.at(0x50u), f.at(0x54u), f.at(0)}));
    if (result == 0)
    {
        g.stf(pos, cx);
        g.stf(pos + 4u, cz);
        ctx->f[0] = cz;
        ret(ctx, 1);
        return;
    }
    if (result != 2)
    {
        ret(ctx, 0);
        return;
    }
    auto checkedSqrt = [&](float v) // the recompiled sqrt.s, with the library call for a NaN result kept
    {
        float r = FPU_SQRT_S(v);
        if (!FPU_C_EQ_S(r, r))
        {
            ctx->f[12] = v;
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            r = ctx->f[0];
        }
        return r;
    };
    float dx = FPU_SUB_S(g.ldf(f.at(0)), cx);
    float dz = FPU_SUB_S(g.ldf(f.at(4u)), cz);
    g.stf(f.at(0x40u), dx);
    const float dist = checkedSqrt(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dz, dz)));
    g.stf(f.at(0x44u), dz);
    const float len2 = FPU_ADD_S(FPU_MUL_S(g.ldf(f.at(0x40u)), g.ldf(f.at(0x40u))), FPU_MUL_S(g.ldf(f.at(0x44u)), g.ldf(f.at(0x44u))));
    if (FPU_C_EQ_S(len2, 0.0f))
    {
        g.stf(f.at(0x44u), 0.0f);
        g.stf(f.at(0x40u), 0.0f);
    }
    else
    {
        const float inv = FPU_DIV_S(1.0f, checkedSqrt(len2));
        g.stf(f.at(0x40u), FPU_MUL_S(g.ldf(f.at(0x40u)), inv));
        g.stf(f.at(0x44u), FPU_MUL_S(g.ldf(f.at(0x44u)), inv));
    }
    const float step = FPU_C_LT_S(10.0f, dist) ? FPU_SUB_S(dist, 1.0f) : FPU_MUL_S(dist, asFloat(0x3F666666u));
    g.stf(f.at(0x40u), FPU_MUL_S(g.ldf(f.at(0x40u)), step));
    g.stf(f.at(0x44u), FPU_MUL_S(g.ldf(f.at(0x44u)), step));
    const float nx = FPU_ADD_S(g.ldf(f.at(0x10u)), g.ldf(f.at(0x40u)));
    const float nz = FPU_ADD_S(g.ldf(f.at(0x18u)), g.ldf(f.at(0x44u)));
    g.stf(pos, nx);
    g.stf(pos + 4u, nz);
    ctx->f[0] = nz;
    ret(ctx, 1);
}
} // namespace fn_001a7b70
