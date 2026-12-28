// Hand-written game functions 0x1B9368 to 0x1BE5A0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1B9368 StartEntryMove_1B9368
//   0x1B93D0 InitScreenObject_1B93D0
//   0x1B9528 ResolvePicture_1B9528
//   0x1B9658 DrawPicture_1B9658
//   0x1B97A8 SetField268
//   0x1B97B0 SetFloat26C
//   0x1B97B8 SetFloat270
//   0x1B97C0 DestroyObject69D058_1B97C0
//   0x1B9818 FreeBuffers_1B9818
//   0x1B9878 StepResourceUse_1B9878
//   0x1B98E8 SetResource_1B98E8
//   0x1B9930 DrawFlash_1B9930
//   0x1B9B78 InitLiftObject_1B9B78
//   0x1B9C40 Dtor_69D1B0
//   0x1B9CA8 Start_1B9CA8
//   0x1B9D00 Stop_1B9D00
//   0x1B9D48 Start_1B9D48
//   0x1B9DD0 SelectSlot_1B9DD0
//   0x1B9EA8 Forward_1B9EA8
//   0x1B9EC8 StartAnim_1B9EC8
//   0x1B9F48 StepFadeMenu_1B9F48
//   0x1BA040 ConstructStyleMenu_1BA040
//   0x1BA468 DestroyLabelMenu_1BA468
//   0x1BA5F8 OpenLabelPanel_1BA5F8
//   0x1BA830 DrawLabelMenu_1BA830
//   0x1BAD68 DrawCharge_1BAD68
//   0x1BAF48 StepLabelMenu_1BAF48
//   0x1BB078 ShowGauge_1BB078
//   0x1BB1D8 FadeLight_1BB1D8
//   0x1BB378 HandleLabelInput_1BB378
//   0x1BB4F0 Select_1BB4F0
//   0x1BB5B0 FillRow_1BB5B0
//   0x1BB6E0 ShiftSlots5
//   0x1BB8B0 PickNeighbour_1BB8B0
//   0x1BBAB0 ShowDetail_1BBAB0
//   0x1BBC00 StepList_1BBC00
//   0x1BBD18 UseItem_1BBD18
//   0x1BBEC0 Open_1BBEC0
//   0x1BBF88 Confirm_1BBF88
//   0x1BC0A8 Choose_1BC0A8
//   0x1BC1E0 PlaySelect_1BC1E0
//   0x1BC300 Advance_1BC300
//   0x1BC3D0 Leave_1BC3D0
//   0x1BC490 OpenChoiceMenu_1BC490
//   0x1BC758 DrawChoiceLabels_1BC758
//   0x1BCA28 CountDown2C_1FF460
//   0x1BCAB8 NextStep_1BCAB8
//   0x1BCB70 DrawLabelRow_1BCB70
//   0x1BCFD8 BlendLabelBoxes_1BCFD8
//   0x1BD470 DrawLabelPair_1BD470
//   0x1BD758 Clear_1BD758
//   0x1BD860 UpdateDust_1BD860
//   0x1BDA20 SpawnDust_1BDA20
//   0x1BDBA8 DrawSparkles_1BDBA8
//   0x1BDCE8 Reset_1BDCE8
//   0x1BDD08 Update_1BDD08
//   0x1BDD50 Stop_1BDD50
//   0x1BDE00 Stop_1BDE00
//   0x1BDE88 Start_1BDE88
//   0x1BDF10 Start298_1BDF10
//   0x1BDF28 HandleMessage_1BDF28
//   0x1BDF70 Key_1BDF70
//   0x1BE038 Update_1BE038
//   0x1BE078 StepState2AC
//   0x1BE128 CopyList_1BE128
//   0x1BE1D0 FreeList_1BE1D0
//   0x1BE250 FindListPos_320
//   0x1BE2D0 NthNode_2DC
//   0x1BE310 PlayInFreeSlot_1BE310
//   0x1BE3C0 Pick_1BE3C0
//   0x1BE428 Dispatch_1BE428
//   0x1BE4B0 CallHandler258_C4
//   0x1BE4E0 Construct_1BE4E0
//   0x1BE570 Dtor_69D6E8
//   0x1BE5A0 Max5_2174A8

// ===== 0x1B9368 StartEntryMove_1B9368 (was 001b9368_StartEntryMove_1B9368.cpp) =====
// 0x1B9368 StartEntryMove_1B9368(obj, which): entry = obj + which * 0x14: entry+0x2C4 = 1, +0x2C8 = 0, and both
// +0x2CC and +0x2D4 = entry+0x2D0 - 10 for which 0 or 2, + 10 otherwise. A leaf; returns the entry (v0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b9368 {
PS2X_DECOMP(0x1B9368, StartEntryMove_1B9368, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), which = arg(ctx, 1);
    const uint32_t entry = obj + which * 0x14u;
    g.st32(entry + 0x2C4u, 1);
    g.st32(entry + 0x2C8u, 0);
    const float from = g.ldf(entry + 0x2D0u);
    const float to = (which == 0 || which == 2) ? sub_s(from, 10.0f) : add_s(from, 10.0f);
    g.stf(entry + 0x2CCu, to);
    g.stf(entry + 0x2D4u, to);
    ctx->f[0] = to;
    ret(ctx, entry);
}
} // namespace fn_001b9368

// ===== 0x1B93D0 InitScreenObject_1B93D0 (was 001b93d0_InitScreenObject_1B93D0.cpp) =====
// 0x1B93D0 InitScreenObject_1B93D0(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69D058, clears
// +0x260 .. +0x280. Looks up the name under key 0x69CFD0 (0x206D58(name, 0)) into +0x260; when that name has an
// extension (0x317420(name, '.')) that matches 0x69CFE0 or 0x69CFE8 (0x317258 compares) sets +0x280 = 1. Reads five numbers (0x197BA0, keys 0x69CFF0 .. 0x69D030) into +0x26C .. +0x27C. Returns obj. The
// function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001b93d0 {
PS2X_DECOMP(0x1B93D0, InitScreenObject_1B93D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0xC0);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0xB0u, 0xA0u, 0x90u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x80u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    for (uint32_t off = 0x260u; off <= 0x280u; off += 4u)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69D058u);
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69CFD0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x206D58u, {name, 0});
        g.st32(obj + 0x260u, found);
        const uint32_t ext = call(rdram, ctx, runtime, 0x317420u, {found, 0x2Eu});
        if (ext != 0)
        {
            if (call(rdram, ctx, runtime, 0x317258u, {ext, 0x69CFE0u}) == 0 ||
                call(rdram, ctx, runtime, 0x317258u, {ext, 0x69CFE8u}) == 0)
                g.st32(obj + 0x280u, 1);
        }
    }
    const uint32_t keys[5] = {0x69CFF0u, 0x69D000u, 0x69D010u, 0x69D020u, 0x69D030u};
    for (uint32_t k = 0; k < 5; ++k)
        call(rdram, ctx, runtime, 0x197BA0u, {cfg, keys[k], obj + 0x26Cu + k * 4u});
    ret(ctx, obj);
}
} // namespace fn_001b93d0

// ===== 0x1B9528 ResolvePicture_1B9528 (was 001b9528_ResolvePicture_1B9528.cpp) =====
// 0x1B9528 ResolvePicture_1B9528(obj): UpdateFlag14From17E428(obj). A name at +0x260 is copied (DuplicateString(name,
// 0)) to +0x264; a '*' in it becomes 'n' and the next character 'w' when Global33830CHas198() says so, else '4'.
// With a copy: when +0x280 is clear, +0x268 = the first word of FindResource_1B44D0(copy). Otherwise +0x268 = the
// first of Load_1B42C0(table, copy) found for the tables 0x69D040, 0x69D050, (*0x339168)->+0x148 and, when
// (*0x33870C)->+0xC is set, GetField8Then4(that); none -> +0x268 = 0x1B4390(copy, 0).
#include "ps2x_decomp.h"
namespace fn_001b9528 {
PS2X_DECOMP(0x1B9528, ResolvePicture_1B9528, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u);
    if (const uint32_t name = g.ld32(obj + 0x260u))
    {
        const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {name, 0u});
        g.st32(obj + 0x264u, copy);
        if (const uint32_t star = call(rdram, ctx, runtime, 0x3126DCu, {copy, '*'}))
        {
            g.st8(star, 'n');
            const uint32_t wide = call(rdram, ctx, runtime, 0x1B22E8u); // a0 / a1 as strchr left them
            g.st8(star + 1u, wide != 0 ? 'w' : '4');
        }
    }
    const uint32_t copy = g.ld32(obj + 0x264u);
    if (copy == 0)
        return retVoid(ctx);
    if (g.ld32(obj + 0x280u) == 0)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1B44D0u, {copy, copy}); // a1 still holds the copy
        g.st32(obj + 0x268u, g.ld32(found));
        return retVoid(ctx);
    }
    auto tryLoad = [&](uint32_t table) {
        const uint32_t r = call(rdram, ctx, runtime, 0x1B42C0u, {table, g.ld32(obj + 0x264u)});
        g.st32(obj + 0x268u, r);
        return r != 0;
    };
    if (tryLoad(0x69D040u) || tryLoad(0x69D050u) || tryLoad(g.ld32(g.ld32(0x339168u) + 0x148u)))
        return retVoid(ctx);
    if (const uint32_t scene = g.ld32(g.ld32(0x33870Cu) + 0xCu))
        tryLoad(call(rdram, ctx, runtime, 0x178960u, {scene}));
    if (const uint32_t r = g.ld32(obj + 0x268u))
        return ret(ctx, r);
    g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x1B4390u, {g.ld32(obj + 0x264u), 0u}));
    retVoid(ctx);
}
} // namespace fn_001b9528

// ===== 0x1B9658 DrawPicture_1B9658 (was 001b9658_DrawPicture_1B9658.cpp) =====
// 0x1B9658 DrawPicture_1B9658(obj, view): ForEach_1AF040(obj, view); without +0x20 that is all. Sets the texture
// (render hook *0x730FE8(1, +0x268)), fills the quad at +0x150 (SetSpriteQuad_1B38A8(quad, +0x250, 0, f12-f15 =
// rect +0..+0xC, f16 = z *0x730FE0, f17 = 1 / view+0x80, f18 / f19 = u, v +0x26C / +0x270, stack: +0x274 / +0x278)),
// turns it by +0x27C (RotateQuad_1B3490(quad, 0, angle, 0, 0)) unless that is 0, scales it to the screen
// (ScaleScreenPoints4) unless +0x2C is set, and draws it (CallHook730FF8_4(quad, 4)). With +0x28 it is drawn once
// more between the hook calls (0xA, 5) (0xB, 2) and (0xA, 5) (0xB, 6). Returns the last result.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b9658 {
PS2X_DECOMP(0x1B9658, DrawPicture_1B9658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60); // two float arguments at +0 and +8
    constexpr uint32_t kHooks = 0x730FD8u; // +8 z, +0x10 the render-state hook
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1), quad = obj + 0x150u;
    call(rdram, ctx, runtime, 0x1AF040u);
    if (g.ld32(obj + 0x20u) == 0)
        return ret(ctx, 0x730000u); // v0: the hooks' address half, loaded in the branch's delay slot
    auto hook = [&](uint32_t a, uint32_t b) { call(rdram, ctx, runtime, g.ld32(kHooks + 0x10u), {a, b}); };
    hook(1, g.ld32(obj + 0x268u));
    ctx->f[17] = div_s(1.0f, g.ldf(view + 0x80u));
    ctx->f[12] = g.ldf(obj);
    ctx->f[13] = g.ldf(obj + 4u);
    ctx->f[14] = g.ldf(obj + 8u);
    ctx->f[15] = g.ldf(obj + 0xCu);
    ctx->f[16] = g.ldf(kHooks + 8u);
    ctx->f[18] = g.ldf(obj + 0x26Cu);
    ctx->f[19] = g.ldf(obj + 0x270u);
    g.st32(frame.at(0), g.ld32(obj + 0x274u));
    g.st32(frame.at(8), g.ld32(obj + 0x278u));
    call(rdram, ctx, runtime, 0x1B38A8u, {quad, obj + 0x250u, 0u});
    const float angle = g.ldf(obj + 0x27Cu);
    ctx->f[12] = angle;
    ctx->f[13] = 0.0f;
    if (!eq_s(angle, 0.0f))
    {
        ctx->f[14] = 0.0f;
        call(rdram, ctx, runtime, 0x1B3490u, {quad, 0u});
    }
    if (g.ld32(obj + 0x2Cu) == 0)
        call(rdram, ctx, runtime, 0x1B3EE0u, {quad});
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4u});
    if (g.ld32(obj + 0x28u) == 0)
        return ret(ctx, 0);
    hook(0xA, 5);
    hook(0xB, 2);
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4u});
    hook(0xA, 5);
    hook(0xB, 6);
    retVoid(ctx);
}
} // namespace fn_001b9658

// ===== 0x1B97A8 SetField268 (was 001b97a8_SetField268.cpp) =====
// 0x1B97A8 SetField268(obj, ...): the word +0x268 = value (a1)
#include "ps2x_decomp.h"
namespace fn_001b97a8 {
PS2X_DECOMP(0x1B97A8, SetField268, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x268u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001b97a8

// ===== 0x1B97B0 SetFloat26C (was 001b97b0_SetFloat26C.cpp) =====
// 0x1B97B0 SetFloat26C(obj, ...): the float +0x26C = f12
#include "ps2x_decomp.h"
namespace fn_001b97b0 {
PS2X_DECOMP(0x1B97B0, SetFloat26C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x26Cu, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_001b97b0

// ===== 0x1B97B8 SetFloat270 (was 001b97b8_SetFloat270.cpp) =====
// 0x1B97B8 SetFloat270(obj, ...): the float +0x270 = f12
#include "ps2x_decomp.h"
namespace fn_001b97b8 {
PS2X_DECOMP(0x1B97B8, SetFloat270, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x270u, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_001b97b8

// ===== 0x1B97C0 DestroyObject69D058_1B97C0 (was 001b97c0_DestroyObject69D058_1B97C0.cpp) =====
// 0x1B97C0 DestroyObject69D058_1B97C0(self, flags): destructor: vtable (+0x258) 0x69D058, frees the buffer +0x260
// (and clears it) when there is one, then the base destructor Destroy_1AEEA0(self, flags).
#include "ps2x_decomp.h"
namespace fn_001b97c0 {
PS2X_DECOMP(0x1B97C0, DestroyObject69D058_1B97C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg(ctx, 2, 0x69D058u);
    setReg64(ctx, 16, selfReg);
    g.st32(self + 0x258u, 0x69D058u);
    const uint32_t buffer = g.ld32(self + 0x260u);
    setReg(ctx, 4, buffer);
    setReg64(ctx, 17, flags);
    if (buffer != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(buffer)
        g.st32(self + 0x260u, 0u);
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {}); // Destroy_1AEEA0(self, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001b97c0

// ===== 0x1B9818 FreeBuffers_1B9818 (was 001b9818_FreeBuffers_1B9818.cpp) =====
// 0x1B9818 FreeBuffers_1B9818(self): clears +0x20, frees the buffer +0x264 when there is one (and clears it),
// destroys the raster +0x268 when self owns it (+0x280) and there is one (RwRasterDestroy), and clears +0x268.
#include "ps2x_decomp.h"
namespace fn_001b9818 {
PS2X_DECOMP(0x1B9818, FreeBuffers_1B9818, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    g.st32(self + 0x20u, 0u);
    const uint32_t buffer = g.ld32(self + 0x264u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(buffer)
        g.st32(self + 0x264u, 0u);
    }
    setReg(ctx, 2, g.ld32(self + 0x280u));
    if (g.ld32(self + 0x280u) != 0)
    {
        const uint32_t raster = g.ld32(self + 0x268u);
        setReg(ctx, 4, raster);
        if (raster != 0)
            call(rdram, ctx, runtime, 0x228388u, {}); // RwRasterDestroy(raster)
    }
    g.st32(self + 0x268u, 0u);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001b9818

// ===== 0x1B9878 StepResourceUse_1B9878 (was 001b9878_StepResourceUse_1B9878.cpp) =====
// 0x1B9878 StepResourceUse_1B9878(obj, up): with a resource name at +0x260, FindResource_1B44D0(it); when found,
// obj+0x268 = its first word and its count +0x54 goes up by one (up != 0) or down by one. Returns the new count
// (or 0 when not found; v0 unchanged without a name).
#include "ps2x_decomp.h"
namespace fn_001b9878 {
PS2X_DECOMP(0x1B9878, StepResourceUse_1B9878, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), up = arg(ctx, 1);
    const uint32_t name = g.ld32(obj + 0x260u);
    if (name == 0)
        return retVoid(ctx);
    const uint32_t res = call(rdram, ctx, runtime, 0x1B44D0u, {name});
    if (res == 0)
        return retVoid(ctx); // v0 = 0
    g.st32(obj + 0x268u, g.ld32(res));
    const uint32_t count = g.ld32(res + 0x54u) + (up != 0 ? 1u : 0xFFFFFFFFu);
    g.st32(res + 0x54u, count);
    ret(ctx, count);
}
} // namespace fn_001b9878

// ===== 0x1B98E8 SetResource_1B98E8 (was 001b98e8_SetResource_1B98E8.cpp) =====
// 0x1B98E8 SetResource_1B98E8(self, name): +0x268 = the resource named name (FindResource_1B44D0(name), its first
// word), or 0 when there is no name or no such resource.
#include "ps2x_decomp.h"
namespace fn_001b98e8 {
PS2X_DECOMP(0x1B98E8, SetResource_1B98E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg64(ctx, 4, reg64(ctx, 5));
    uint32_t resource = 0;
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1B44D0u, {}); // FindResource_1B44D0(name)
        const uint32_t entry = static_cast<uint32_t>(reg64(ctx, 2));
        if (entry != 0)
        {
            resource = g.ld32(entry);
            setReg(ctx, 2, resource);
        }
    }
    g.st32(self + 0x268u, resource);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001b98e8

// ===== 0x1B9930 DrawFlash_1B9930 (was 001b9930_DrawFlash_1B9930.cpp) =====
// 0x1B9930 DrawFlash_1B9930(obj, f12 t): saves render states 9, 2, 0xE, 6, 8, 0xC, 7 through the renderer table at
// 0x730FD8 (+0x14 = get, +0x10 = set), sets 9 = 2, 2 = 3, 0xE = 0, 6 = 0, 8 = 0, 0xC = 1, 7 = 2, 0xA = 5, 0xB = 6,
// 1 = 0; builds the quad +0x150 with 0x1B38A8(quad, colour, 0, f12-f15 = the rectangle +0..+0xC, f16 = *0x730FE0,
// f17 = t, f18 = f19 = 0; stack words 1.0) from a black colour whose alpha is (int)(+0x253 * +0x284), draws it
// (0x1B3FE0(quad, 4)) and puts back states 2, 0xE, 6, 8, 0xC, 7 (not 9).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b9930 {
PS2X_DECOMP(0x1B9930, DrawFlash_1B9930, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = ctx->f[12];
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
    }
    const uint32_t table = 0x730FD8u, quad = obj + 0x150u;
    auto set = [&](uint32_t state, uint32_t value) { call(rdram, ctx, runtime, g.ld32(table + 0x10u), {state, value}); };
    const uint32_t saved[7] = {9u, 2u, 0xEu, 6u, 8u, 0xCu, 7u};
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(table + 0x14u), {saved[k], f.at(0x20u + k * 4u)});
    const uint32_t values[10][2] = {{9u, 2u}, {2u, 3u}, {0xEu, 0}, {6u, 0}, {8u, 0}, {0xCu, 1u}, {7u, 2u}, {0xAu, 5u}, {0xBu, 6u}, {1u, 0}};
    for (const auto &v : values)
        set(v[0], v[1]);
    const uint32_t colour = f.at(0x10u);
    call(rdram, ctx, runtime, 0x3124F4u, {colour, 0, 4u});
    const float alpha = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld8(obj + 0x253u))), g.ldf(obj + 0x284u));
    ctx->f[17] = t;
    ctx->f[15] = g.ldf(obj + 0xCu);
    ctx->f[12] = g.ldf(obj);
    ctx->f[13] = g.ldf(obj + 4u);
    ctx->f[14] = g.ldf(obj + 8u);
    ctx->f[16] = g.ldf(table + 8u);
    g.stf(f.at(8u), 1.0f);
    g.stf(f.at(0), 1.0f);
    const int32_t a = cvtWS(alpha);
    ctx->f[0] = alpha;
    std::memcpy(&ctx->f[1], &a, 4);
    ctx->f[18] = 0.0f;
    g.st8(colour + 3u, static_cast<uint8_t>(a));
    ctx->f[19] = 0.0f;
    call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0});
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4u});
    for (uint32_t k = 1; k < 7; ++k)
        set(saved[k], g.ld32(f.at(0x20u + k * 4u)));
    retVoid(ctx);
}
} // namespace fn_001b9930

// ===== 0x1B9B78 InitLiftObject_1B9B78 (was 001b9b78_InitLiftObject_1B9B78.cpp) =====
// 0x1B9B78 InitLiftObject_1B9B78(obj, cfg): base setup 0x1AE5A0(obj, cfg), then the type table +0x258 = 0x69D1B0,
// clears +0x260 .. +0x26C and +0x274 .. +0x27C, +0x284, sets +0x280 = 5.0. Reads a name from cfg (key 0x69D1A0) into
// a 0x80-byte stack buffer (0x3124F4 then 0x197CB0); a non-empty one is looked up with 0x197100(name, -1) into
// +0x260. Creates its part 0x1B4BD0(0x2023C0(0x40, 2)) into +0x270. Returns obj. The function list runs this entry
// on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001b9b78 {
PS2X_DECOMP(0x1B9B78, InitLiftObject_1B9B78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0xA0u), q[0]);
        g.st64(f.at(0xA8u), q[1]);
        g.st64(f.at(0x90u), q[2]);
        g.st64(f.at(0x98u), q[3]);
        g.st64(f.at(0x80u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    const uint32_t cleared[8] = {0x260u, 0x264u, 0x268u, 0x26Cu, 0x274u, 0x278u, 0x27Cu, 0x284u};
    for (const uint32_t off : cleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69D1B0u);
    g.stf(obj + 0x280u, 5.0f);
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69D1A0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu}));
    const uint32_t block = call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2});
    g.st32(obj + 0x270u, call(rdram, ctx, runtime, 0x1B4BD0u, {block}));
    ret(ctx, obj);
}
} // namespace fn_001b9b78

// ===== 0x1B9C40 Dtor_69D1B0 (was 001b9c40_Dtor_69D1B0.cpp) =====
// 0x1B9C40 Dtor_69D1B0(obj, flags): destructor of the class with vtable 0x69D1B0 (at +0x258): the object at +0x270
// (if any) is destroyed through its own vtable (word at +0x3C, slot +0x8/+0xC, with flags 3) and cleared, then the
// base destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001b9c40 {
PS2X_DECOMP(0x1B9C40, Dtor_69D1B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    setReg(ctx, 2, 0x69D1B0u);
    g.st32(obj + 0x258u, 0x69D1B0u);
    const uint32_t part = g.ld32(obj + 0x270u);
    setReg(ctx, 6, part);
    if (part != 0)
    {
        const uint32_t vtable = g.ld32(part + 0x3Cu);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x8u));
        const uint32_t method = g.ld32(vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {part + static_cast<uint32_t>(adjust), 3u});
        g.st32(obj + 0x270u, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
} // namespace fn_001b9c40

// ===== 0x1B9CA8 Start_1B9CA8 (was 001b9ca8_Start_1B9CA8.cpp) =====
// 0x1B9CA8 Start_1B9CA8(obj): runs 0x1AEF80(obj), then 0x1B4548(+0x270's object, 0, 1, 45.0f); +0x274 = +0x278 = 1
// and the floats +0x284 = +0x27C = 0. v0 = 1, f0 = 0.
#include "ps2x_decomp.h"
namespace fn_001b9ca8 {
PS2X_DECOMP(0x1B9CA8, Start_1B9CA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    setReg(ctx, 1, 0x42340000u);
    ctx->f[12] = asFloat(0x42340000u); // 45.0
    call(rdram, ctx, runtime, 0x1B4548u, {g.ld32(obj + 0x270u), 0u, 1u});
    ctx->f[0] = 0.0f;
    g.st32(obj + 0x274u, 1);
    g.stf(obj + 0x284u, ctx->f[0]);
    g.st32(obj + 0x278u, 1);
    g.stf(obj + 0x27Cu, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_001b9ca8

// ===== 0x1B9D00 Stop_1B9D00 (was 001b9d00_Stop_1B9D00.cpp) =====
// 0x1B9D00 Stop_1B9D00(obj): +0x20 = 0; 0x1B4C98(+0x270's object); with a sound playing (+0x26C) it is stopped,
// 0x190318(the word at 0x338B2C, id at +0x268), and +0x26C cleared.
#include "ps2x_decomp.h"
namespace fn_001b9d00 {
PS2X_DECOMP(0x1B9D00, Stop_1B9D00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    call(rdram, ctx, runtime, 0x1B4C98u, {g.ld32(obj + 0x270u)});
    const uint32_t playing = g.ld32(obj + 0x26Cu);
    setReg(ctx, 2, 0x340000u); // lui in the branch delay slot
    if (playing != 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0x268u));
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu)});
        g.st32(obj + 0x26Cu, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001b9d00

// ===== 0x1B9D48 Start_1B9D48 (was 001b9d48_Start_1B9D48.cpp) =====
// 0x1B9D48 Start_1B9D48(obj, params): +0x268 = params' sound id (word 0), +0x26C = 0x1902E0(the word at 0x338B2C,
// that id); +0x264 = 0x1B25F0(+0x44's, +0x260's); then two virtuals of that object (vtable at +0x258): slot
// +0xC0/+0xC4 with params' word 4, and slot +0xF8/+0xFC with 0.
#include "ps2x_decomp.h"
namespace fn_001b9d48 {
PS2X_DECOMP(0x1B9D48, Start_1B9D48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), params = arg(ctx, 1);
    const uint32_t sound = g.ld32(params);
    g.st32(obj + 0x268u, sound);
    setReg(ctx, 2, 0x340000u);
    const uint32_t handle = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu), sound});
    const uint32_t state = g.ld32(obj + 0x44u), id = g.ld32(obj + 0x260u);
    g.st32(obj + 0x26Cu, handle);
    const uint32_t part = call(rdram, ctx, runtime, 0x1B25F0u, {state, id});
    g.st32(obj + 0x264u, part);
    {
        const uint32_t vtable = g.ld32(part + 0x258u);
        const uint32_t value = g.ld32(params + 4u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0xC0u));
        const uint32_t method = g.ld32(vtable + 0xC4u);
        setReg(ctx, 3, vtable);
        setReg(ctx, 6, method);
        call(rdram, ctx, runtime, method, {part + static_cast<uint32_t>(adjust), value});
    }
    {
        const uint32_t self = g.ld32(obj + 0x264u);
        const uint32_t vtable = g.ld32(self + 0x258u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0xF8u));
        const uint32_t method = g.ld32(vtable + 0xFCu);
        setReg(ctx, 7, self);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {self + static_cast<uint32_t>(adjust), 0u});
    }
    retVoid(ctx);
}
} // namespace fn_001b9d48

// ===== 0x1B9DD0 SelectSlot_1B9DD0 (was 001b9dd0_SelectSlot_1B9DD0.cpp) =====
// 0x1B9DD0 SelectSlot(menu, slot, f12 value): picks a slot of a menu. When the slot is one of the two current ones
// (Global339230 0x1B3888, Global339234 0x1B3898) and the menu isn't open yet (+0x274), it opens it: +0x274 = 1,
// +0x278 / +0x27C cleared, the owner +0x264 told through its vtable (+0x258: halfword +0xF8, method +0xFC, with 0),
// and the handle [0x6B43B8], unless it is [0x701A70] or empty, released (NotifyAndRelease 0x1FF460 on {handle, 0}).
// Otherwise the slot is used (UseSlot_1AE9B0 with menu, slot, f12). Returns what the last call returned, the empty
// handle's 0, or [0x701A70].
#include "ps2x_decomp.h"
namespace fn_001b9dd0 {
PS2X_DECOMP(0x1B9DD0, SelectSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), slot = arg(ctx, 1);
    const float value = ctx->f[12];
    const Frame frame(ctx, 0x50);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    g.stf(frame.at(0x40u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        ctx->f[20] = g.ldf(frame.at(0x40u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    ctx->f[20] = value;

    const bool current = slot == callAt(0x1B3888u) || slot == callAt(0x1B3898u); // Global339230 / Global339234
    if (!current || g.ld32(menu + 0x274u) != 0)
    {
        setReg(ctx, 4, menu);
        setReg(ctx, 5, slot);
        ctx->f[12] = value;
        return finish(callAt(0x1AE9B0u)); // UseSlot_1AE9B0
    }
    g.st32(menu + 0x278u, 0u);
    g.st32(menu + 0x274u, 1u);
    g.st32(menu + 0x27Cu, 0u);
    const uint32_t owner = g.ld32(menu + 0x264u);
    const uint32_t vtable = g.ld32(owner + 0x258u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, owner);
    setReg(ctx, 4, owner + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0xF8u)))));
    callAt(g.ld32(vtable + 0xFCu));
    const uint32_t handle = g.ld32(0x6B43B8u), none = g.ld32(0x701A70u);
    if (handle == none)
        return finish(none);
    if (g.ld32(handle) == 0)
        return finish(0u);
    g.st32(sp, handle);
    g.st32(sp + 4u, 0u);
    setReg(ctx, 4, sp);
    return finish(callAt(0x1FF460u)); // NotifyAndRelease
}
} // namespace fn_001b9dd0

// ===== 0x1B9EA8 Forward_1B9EA8 (was 001b9ea8_Forward_1B9EA8.cpp) =====
// 0x1B9EA8 Forward_1B9EA8(...): calls 0x1AF040 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_001b9ea8 {
PS2X_DECOMP(0x1B9EA8, Forward_1B9EA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1AF040u, {});
    retVoid(ctx);
}
} // namespace fn_001b9ea8

// ===== 0x1B9EC8 StartAnim_1B9EC8 (was 001b9ec8_StartAnim_1B9EC8.cpp) =====
// 0x1B9EC8 StartAnim_1B9EC8(obj, anim): when 0x224E88(anim) says the animation is there, 0x1B9930(obj, 1.0 / its
// float at +0x80) and 0x224E68(anim); then 0x1B4718(+0x270's object, +0x26C's, 0, float +0x284, 1.0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b9ec8 {
PS2X_DECOMP(0x1B9EC8, StartAnim_1B9EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), anim = arg(ctx, 1);
    if (call(rdram, ctx, runtime, 0x224E88u, {anim}) != 0)
    {
        ctx->f[0] = g.ldf(anim + 0x80u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[12] = FPU_DIV_S(asFloat(0x3F800000u), ctx->f[0]);
        call(rdram, ctx, runtime, 0x1B9930u, {obj});
        call(rdram, ctx, runtime, 0x224E68u, {anim});
    }
    ctx->f[12] = g.ldf(obj + 0x284u);
    setReg(ctx, 6, 0);
    const uint32_t target = g.ld32(obj + 0x270u);
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[13] = asFloat(0x3F800000u); // 1.0
    call(rdram, ctx, runtime, 0x1B4718u, {target, g.ld32(obj + 0x26Cu)});
    retVoid(ctx);
}
} // namespace fn_001b9ec8

// ===== 0x1B9F48 StepFadeMenu_1B9F48 (was 001b9f48_StepFadeMenu_1B9F48.cpp) =====
// 0x1B9F48 StepFadeMenu(menu, step): steps a menu that fades in or out. After the children (ForEachChild24_1AEFE0
// with menu, step) and its waves (StepWaves_1B4DA8 on +0x270, f12 the step's +4), a fading menu (+0x274) steps its
// fade (StepClampLerp 0x1B4078: value +0x27C, position +0x284; f12 the step's +4, f13 0.2, f14 +0x280, toward 1
// when fading in (+0x278), else toward 0). It keeps fading while that answers non-zero; once done a fade-in tells
// the owner +0x264 (vtable +0x258: halfword +0xF8, method +0xFC, with 1) and a fade-out ends the action [0x339168]
// (EndAction_1AFB78 with 0, 1). Returns 0 when not fading, 1 while fading, else what the last call returned.
#include "ps2x_decomp.h"
namespace fn_001b9f48 {
PS2X_DECOMP(0x1B9F48, StepFadeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const int saves[3][2] = {{16, 0x20}, {17, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    callAt(0x1AEFE0u); // ForEachChild24_1AEFE0 (menu, step)
    setReg(ctx, 4, g.ld32(menu + 0x270u));
    ctx->f[12] = g.ldf(step + 4u);
    callAt(0x1B4DA8u); // StepWaves_1B4DA8
    if (g.ld32(menu + 0x274u) == 0)
        return finish(0u);
    const bool fadeIn = g.ld32(menu + 0x278u) != 0;
    setReg(ctx, 4, menu + 0x27Cu);
    setReg(ctx, 5, menu + 0x284u);
    ctx->f[12] = g.ldf(step + 4u);
    ctx->f[13] = std::bit_cast<float>(0x3E4CCCCDu);
    ctx->f[14] = g.ldf(menu + 0x280u);
    ctx->f[15] = fadeIn ? 0.0f : 1.0f;
    ctx->f[16] = fadeIn ? 1.0f : 0.0f;
    const uint32_t fading = callAt(0x1B4078u) != 0 ? 1u : 0u; // StepClampLerp
    g.st32(menu + 0x274u, fading);
    if (fading != 0)
        return finish(1u);
    if (fadeIn)
    {
        const uint32_t owner = g.ld32(menu + 0x264u);
        const uint32_t vtable = g.ld32(owner + 0x258u);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, owner);
        setReg(ctx, 4, owner + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0xF8u)))));
        return finish(callAt(g.ld32(vtable + 0xFCu)));
    }
    setReg(ctx, 4, g.ld32(0x339168u));
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 1u);
    return finish(callAt(0x1AFB78u)); // EndAction_1AFB78
}
} // namespace fn_001b9f48

// ===== 0x1BA040 ConstructStyleMenu_1BA040 (was 001ba040_ConstructStyleMenu_1BA040.cpp) =====
// 0x1BA040 ConstructStyleMenu(obj, reader): constructor of a styled menu object. After the base constructor
// (0x1AE5A0) it sets the vtable +0x258 = 0x69D5D8, +0x2A4 = 20, +0x2EC = 0x699500, clears its fields and the blocks
// +0x2B0 (0x18), +0x33C (0x14), +0x308 (4), +0x368 (0x30) and +0x2A8 (4) (memset 0x3124F4). From the reader it takes
// the ids of the texts 0x69D4B8 / C8 / D8 / E8 / F8 into +0x260..+0x270 and 0x69D520 / 30 into +0x274 / +0x278
// (IdHash 0x197100 with -1), a copy of 0x69D508 into +0x338 and of the six texts keyed by 0x339410.. into +0x2B0..
// (DuplicateString 0x206D58), each left as it is when empty and read into a cleared 0x80-byte buffer (ReadQuotedText
// 0x197CB0). Then it makes its style +0x35C (0xFC bytes from 0x2023C0, InitStyle_1BE7F0), +0x360 (0x70 bytes,
// Construct_1BE4E0) and +0x364 (0x44 bytes, InitObject69D7E0 0x1BE9F0). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001ba040 {
PS2X_DECOMP(0x1BA040, ConstructStyleMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t sp = frame.at(0);
    const int saves[6][2] = {{16, 0xD0}, {20, 0x90}, {17, 0xC0}, {18, 0xB0}, {19, 0xA0}, {31, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kMemset = 0x3124F4u;
    const auto read = [&](uint32_t key) {
        args({sp, 0u, 0x80u});
        callAt(kMemset);
        args({reader, key, sp, 0x80u});
        callAt(0x197CB0u); // ReadQuotedText
        setReg(ctx, 4, sp);
        return static_cast<int8_t>(g.ld8(sp)) != 0;
    };
    const auto copyText = [&](uint32_t key, uint32_t to) {
        if (read(key))
        {
            args({sp, 0u});
            g.st32(to, callAt(0x206D58u)); // DuplicateString
        }
    };
    const auto readId = [&](uint32_t key, uint32_t to) {
        if (read(key))
        {
            args({sp, ~0u});
            g.st32(to, callAt(0x197100u)); // IdHash
        }
    };
    const auto make = [&](uint32_t size, uint32_t init, uint32_t to) {
        args({size, 2u});
        const uint32_t block = callAt(0x2023C0u);
        args({block});
        g.st32(obj + to, callAt(init));
    };

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    g.st32(obj + 0x258u, 0x69D5D8u);
    ctx->f[0] = 20.0f;
    g.stf(obj + 0x2A4u, 20.0f);
    for (uint32_t off = 0x260u; off <= 0x2A0u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x2ACu, 0x2C8u, 0x2CCu, 0x2D0u, 0x2D4u, 0x2D8u})
        g.st32(obj + off, 0u);
    g.st32(obj + 0x2ECu, 0x699500u);
    for (uint32_t off : {0x2E0u, 0x2E8u, 0x2E4u})
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x320u; off <= 0x338u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x350u, 0x354u, 0x358u, 0x398u})
        g.st32(obj + off, 0u);
    args({obj + 0x2B0u, 0u, 0x18u, 0x699500u});
    callAt(kMemset);
    const uint32_t blocks[4][2] = {{0x33Cu, 0x14u}, {0x308u, 4u}, {0x368u, 0x30u}, {0x2A8u, 4u}};
    for (const auto &b : blocks)
    {
        args({obj + b[0], 0u, b[1]});
        callAt(kMemset);
    }
    for (uint32_t off = 0x300u; off >= 0x2F0u; off -= 4u)
        g.st32(obj + off, 0u);
    g.st32(obj + 0x304u, 0u);
    const uint32_t ids[5][2] = {{0x69D4B8u, 0x260u}, {0x69D4C8u, 0x264u}, {0x69D4D8u, 0x268u}, {0x69D4E8u, 0x26Cu}, {0x69D4F8u, 0x270u}};
    for (const auto &id : ids)
        readId(id[0], obj + id[1]);
    copyText(0x69D508u, obj + 0x338u);
    readId(0x69D520u, obj + 0x274u);
    readId(0x69D530u, obj + 0x278u);
    for (uint32_t i = 0; i < 6u; ++i)
        copyText(g.ld32(0x339410u + 4u * i), obj + 0x2B0u + 4u * i);
    make(0xFCu, 0x1BE7F0u, 0x35Cu); // InitStyle_1BE7F0
    make(0x70u, 0x1BE4E0u, 0x360u); // Construct_1BE4E0
    make(0x44u, 0x1BE9F0u, 0x364u); // InitObject69D7E0
    return finish(obj);
}
} // namespace fn_001ba040

// ===== 0x1BA468 DestroyLabelMenu_1BA468 (was 001ba468_DestroyLabelMenu_1BA468.cpp) =====
// 0x1BA468 DestroyLabelMenu(menu, flags): destructor of a label menu. Sets the vtable +0x258 = 0x69D5D8, deletes
// (OperatorDelete 0x2022E0) the six buffers +0x2B0..+0x2C4 and +0x338, destroys the label box +0x35C (its vtable
// +0xF8 slot +8) and the capture +0x360 (its vtable +0x6C slot +8) with 3, the dust +0x364 (Destroy_1BEA48 with 3),
// and for a name +0x398 deselects it ([0x338B2C], SelectByName_190338) and deletes it. The node list +0x2E0
// ({count, head +4, tail +8, vtable +0xC = 0x699500}) is emptied from the head: each node ({+4 next, +8 prev}) is
// unlinked and deleted and the count lowered. Ends with the base destructor (Destroy_1AEEA0 with menu, flags), whose
// answer it returns.
#include "ps2x_decomp.h"
namespace fn_001ba468 {
PS2X_DECOMP(0x1BA468, DestroyLabelMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{17, 0x30}, {16, 0x40}, {18, 0x20}, {19, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kDelete = 0x2022E0u;
    setReg(ctx, 17, menu);
    setReg64(ctx, 19, flags);

    g.st32(menu + 0x258u, 0x69D5D8u);
    for (uint32_t i = 0; i < 6u; ++i)
    {
        const uint32_t slot = menu + 0x2B0u + 4u * i;
        setReg(ctx, 16, slot);
        setReg(ctx, 18, 4u - i); // the count-down register, already lowered
        const uint32_t buffer = g.ld32(slot);
        setReg(ctx, 4, buffer);
        if (buffer != 0)
        {
            callAt(kDelete);
            g.st32(slot, 0u);
        }
    }
    setReg(ctx, 16, menu + 0x2C8u);
    const uint32_t extra = g.ld32(menu + 0x338u);
    setReg(ctx, 4, extra);
    if (extra != 0)
    {
        callAt(kDelete);
        g.st32(menu + 0x338u, 0u);
    }
    // the label box and the capture: method +8 of their vtables, with 3
    const uint32_t parts[2][2] = {{0x35Cu, 0xF8u}, {0x360u, 0x6Cu}};
    for (const auto &p : parts)
    {
        const uint32_t part = g.ld32(menu + p[0]);
        setReg(ctx, 6, part);
        setReg(ctx, 5, 3u);
        if (part == 0)
            continue;
        const uint32_t vt = g.ld32(part + p[1]);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0xCu));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
        callAt(g.ld32(vt + 0xCu));
        g.st32(menu + p[0], 0u);
    }
    const uint32_t dust = g.ld32(menu + 0x364u);
    setReg(ctx, 4, dust);
    if (dust != 0)
    {
        setReg(ctx, 5, 3u);
        callAt(0x1BEA48u); // Destroy_1BEA48
        g.st32(menu + 0x364u, 0u);
    }
    const uint32_t name = g.ld32(menu + 0x398u);
    setReg(ctx, 5, name);
    setReg(ctx, 2, 0x340000u);
    if (name != 0)
    {
        setReg(ctx, 4, g.ld32(0x338B2Cu));
        callAt(0x190338u); // SelectByName_190338
        setReg(ctx, 4, g.ld32(menu + 0x398u));
        callAt(kDelete);
        g.st32(menu + 0x398u, 0u);
    }
    const uint32_t list = menu + 0x2E0u;
    setReg(ctx, 16, list);
    setReg(ctx, 2, 0x699500u);
    setReg(ctx, 3, g.ld32(list + 4u));
    g.st32(list + 0xCu, 0x699500u);
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t after = g.ld32(node + 4u), before = g.ld32(node + 8u);
        if (after == 0)
            g.st32(list + 8u, before);
        else
            g.st32(after + 8u, before);
        setReg(ctx, 4, node);
        callAt(kDelete);
        g.st32(list, g.ld32(list) - 1u);
    }
    setReg(ctx, 4, menu);
    setReg64(ctx, 5, flags);
    const uint32_t v0 = callAt(0x1AEEA0u); // Destroy_1AEEA0
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, v0);
}
} // namespace fn_001ba468

// ===== 0x1BA5F8 OpenLabelPanel_1BA5F8 (was 001ba5f8_OpenLabelPanel_1BA5F8.cpp) =====
// 0x1BA5F8 OpenLabelPanel(menu): sets up a label menu's panel. After UpdateFlag14From17E428 the seven texts
// +0x260..+0x278 are sent to the block +0x44 (SendTo_1B25F0) into +0x27C..+0x294; the last two answers get the menu's
// +0x10 (their vtable +0x258 slot +0xF8). The resources named [0x339324] / [0x339328] go into +0x330 / +0x334
// (FindResource_1B44D0); the part +0x288 gets the block's field (GetField210_1B2B98, its slot +0xD8) and +0x28 = 1
// when [[0x33870C]+0xC]+0x88 is set, else 0. Slots_1AF560(1); the six entries 0..5 (GetEntry_1B2300) go into the
// 8-byte slots at +0x368 (cleared first); the label box +0x35C loads (LoadTwo_1BE938), the dust +0x364 gets the icon
// +0x338 at the part's four floats (SetIcon_1BEAF8) and the menu is updated (Update_1BE038). +0x2D0..+0x2D8 = the
// hashes of [0x33930C], [0x339310], [0x3392B8] (HashNameNoCase_1F36B8), +0x328 = 0, and the word +0x2A8 is cleared
// and handed to the part +0x28C (slot +0xD0), whose answer it returns.
#include "ps2x_decomp.h"
namespace fn_001ba5f8 {
PS2X_DECOMP(0x1BA5F8, OpenLabelPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{18, 0x20}, {16, 0x40}, {17, 0x30}, {19, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // obj's method at vtable (+0x258) slot: a0 = obj + the slot's offset half, the function after it
    const auto method = [&](uint32_t obj, uint32_t slot) {
        const uint32_t vt = g.ld32(obj + 0x258u);
        setReg(ctx, 3, vt);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + slot))));
        return vt;
    };
    setReg(ctx, 18, menu);

    setReg(ctx, 4, menu);
    callAt(0x1AEF80u); // UpdateFlag14From17E428
    uint32_t text = 0;
    for (uint32_t i = 0; i < 6u; ++i)
    {
        setReg(ctx, 4, g.ld32(menu + 0x44u));
        setReg(ctx, 5, g.ld32(menu + 0x260u + 4u * i));
        text = callAt(0x1B25F0u); // SendTo_1B25F0
        g.st32(menu + 0x27Cu + 4u * i, text);
    }
    const auto tellOwner = [&](uint32_t obj) {
        setReg(ctx, 5, g.ld32(menu + 0x10u));
        const uint32_t vt = method(obj, 0xF8u);
        setReg(ctx, 6, g.ld32(vt + 0xFCu));
        callAt(g.ld32(vt + 0xFCu));
    };
    tellOwner(text);
    setReg(ctx, 4, g.ld32(menu + 0x44u));
    setReg(ctx, 5, g.ld32(menu + 0x278u));
    text = callAt(0x1B25F0u); // SendTo_1B25F0
    g.st32(menu + 0x294u, text);
    tellOwner(text);
    setReg(ctx, 4, g.ld32(0x339324u));
    g.st32(menu + 0x330u, callAt(0x1B44D0u)); // FindResource_1B44D0
    setReg(ctx, 4, g.ld32(0x339328u));
    g.st32(menu + 0x334u, callAt(0x1B44D0u));

    const uint32_t part = g.ld32(menu + 0x288u);
    const uint32_t vt = g.ld32(part + 0x258u);
    const uint32_t self = part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xD8u)));
    setReg(ctx, 17, self);
    setReg(ctx, 16, vt + 0xD8u);
    setReg(ctx, 4, g.ld32(menu + 0x44u));
    const uint32_t field = callAt(0x1B2B98u); // GetField210_1B2B98
    setReg(ctx, 3, g.ld32(vt + 0xDCu));
    setReg(ctx, 4, self);
    setReg(ctx, 5, field);
    callAt(g.ld32(vt + 0xDCu)); // part's slot +0xD8 (field)
    const uint32_t screen = g.ld32(0x33870Cu);
    const uint32_t view = g.ld32(screen + 0xCu);
    setReg(ctx, 4, view);
    setReg(ctx, 2, 1u);
    if (g.ld32(view + 0x88u) != 0)
    {
        setReg(ctx, 3, g.ld32(menu + 0x288u));
        g.st32(g.ld32(menu + 0x288u) + 0x28u, 1u);
    }
    else
    {
        setReg(ctx, 2, g.ld32(menu + 0x288u));
        g.st32(g.ld32(menu + 0x288u) + 0x28u, 0u);
    }
    setReg(ctx, 4, 1u);
    callAt(0x1AF560u); // Slots_1AF560
    const uint32_t slots = menu + 0x368u;
    setReg(ctx, 4, slots);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x30u);
    callAt(0x3124F4u); // memset(slots, 0, 0x30)
    setReg(ctx, 19, menu + 0x2A8u);
    for (uint32_t i = 0; i < 6u; ++i)
    {
        setReg(ctx, 16, i);
        setReg(ctx, 17, slots + 8u * i);
        setReg(ctx, 4, i);
        g.st32(slots + 8u * i, callAt(0x1B2300u)); // GetEntry_1B2300
    }
    setReg(ctx, 16, 6u);
    setReg(ctx, 17, slots + 0x30u);
    setReg(ctx, 4, g.ld32(menu + 0x35Cu));
    callAt(0x1BE938u); // LoadTwo_1BE938
    const uint32_t pos = g.ld32(menu + 0x288u);
    setReg(ctx, 2, pos);
    setReg(ctx, 5, g.ld32(menu + 0x338u));
    ctx->f[15] = g.ldf(pos + 0xCu);
    ctx->f[12] = g.ldf(pos);
    ctx->f[13] = g.ldf(pos + 4u);
    ctx->f[14] = g.ldf(pos + 8u);
    setReg(ctx, 4, g.ld32(menu + 0x364u));
    callAt(0x1BEAF8u); // SetIcon_1BEAF8
    setReg(ctx, 4, menu);
    callAt(0x1BE038u); // Update_1BE038
    const uint32_t names[3][2] = {{0x33930Cu, 0x2D0u}, {0x339310u, 0x2D4u}, {0x3392B8u, 0x2D8u}};
    for (const auto &n : names)
    {
        setReg(ctx, 5, 0u);
        setReg(ctx, 4, g.ld32(n[0]));
        const uint32_t hash = callAt(0x1F3648u); // HashNameNoCase_1F36B8
        if (n[1] == 0x2D8u)
            g.st32(menu + 0x328u, 0u);
        g.st32(menu + n[1], hash);
    }
    const uint32_t word = menu + 0x2A8u;
    setReg(ctx, 4, word);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 4u);
    callAt(0x3124F4u); // memset(word, 0, 4)
    const uint32_t list = g.ld32(menu + 0x28Cu);
    setReg(ctx, 6, list);
    setReg(ctx, 5, word);
    const uint32_t lvt = g.ld32(list + 0x258u);
    setReg(ctx, 2, lvt);
    setReg(ctx, 3, g.ld32(lvt + 0xD4u));
    setReg(ctx, 4, list + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(lvt + 0xD0u))));
    const uint32_t v0 = callAt(g.ld32(lvt + 0xD4u)); // part +0x28C's slot +0xD0 (word)
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, v0);
}
} // namespace fn_001ba5f8

// ===== 0x1BA830 DrawLabelMenu_1BA830 (was 001ba830_DrawLabelMenu_1BA830.cpp) =====
// 0x1BA830 DrawLabelMenu_1BA830(menu, view): draws a label menu. After its parts (ForEach_1AF040) and sparkles
// (DrawSparkles_1BDBA8(+0x364)) it draws either its title (+0x32C set: ApplyWithTag of +0x2D8 at the place
// 0x69D540, size 12) or the row of labels (DrawLabelRow_1BCB70 with the label list +0x368 and its current entry
// +0x350). When the menu has entries (+0x324 > 0) and its box +0x35C is not busy (+0xDC), the current entry
// (NthNode_2DC) is shown by kind +0x2AC: kinds 1 and 3 print a number (+0x58, or +0x64 when +0x60 is not 999999,
// else the "--" text 0x221E) at the place 0x3392D0 (20 to the left unless Global33830CHas198); kind 2 draws the
// charge (DrawCharge_1BAD68 with 1 / view+0x80); kind 0 with +0x300 draws the entry's name (+0x2D0, or +0x2D4 when
// the entry's +0x68 is 0) at the same place, the colour 0x69D7A0 dimmed (alpha 0x4B) unless the hook at 0x7310B0
// says yes or [0x338474] / [0x338478] is set. Then, with a text set and the box not busy, the menu's caption +0x2C8
// goes in the damped box 0x3392D8 at size 12, or 8 if it does not fit in one line, or in the box 0x3392E8 if it
// still does not fit. Last the choice labels +0x360 (DrawChoiceLabels_1BC758) when it has any.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001ba830 {
PS2X_DECOMP(0x1BA830, DrawLabelMenu_1BA830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t menuReg = reg64(ctx, 4), viewReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x100);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0xD0}, {22, 0x80}, {16, 0xE0}, {18, 0xC0}, {19, 0xB0}, {20, 0xA0}, {21, 0x90}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x70u)), &ctx->r[31], 8);
    g.stf(frame.at(0xF0u), ctx->f[20]);
    setReg64(ctx, 17, menuReg);
    setReg64(ctx, 22, viewReg);
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto copy16 = [&](uint32_t dst, uint32_t src, int r0, int r1) {
        const uint64_t a = g.ldu64(src), b = g.ldu64(src + 8u);
        setReg64(ctx, r0, a);
        setReg64(ctx, r1, b);
        g.stu64(dst, a);
        g.stu64(dst + 8u, b);
    };
    const auto current = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x44u));
        setReg(ctx, 4, g.ld32(g.ld32(menu + 0x44u) + 0x144u));
        return static_cast<uint32_t>(callAt(0x216EA0u)); // GetCurrent702D34(owner+0x144)
    };
    const auto nthNode = [&]() {
        setReg64(ctx, 4, menuReg);
        return callAt(0x1BE2D0u); // NthNode_2DC(menu)
    };
    // the place at 0x3392D0 copied to `at`, damped (DampPair_1B22E8, result kept at `keep`), its x 20 to the left
    // unless Global33830CHas198
    const auto placeText = [&](uint32_t at, uint32_t keep, uint32_t copyAt) {
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, 0x3392D0u);
        const uint64_t xy = g.ldu64(0x3392D0u);
        setReg64(ctx, 8, xy);
        g.stu64(at, xy);
        g.stu64(copyAt, g.ldu64(at));
        const uint64_t lo = g.ld32(copyAt), hi = g.ld32(copyAt + 4u);
        setReg64(ctx, 2, lo);
        setReg64(ctx, 4, hi << 32 | lo);
        const uint64_t pair = callAt(0x1B37C0u); // DampPair_1B22E8(x, y)
        setReg64(ctx, 3, pair & 0xFFFFFFFFu);
        setReg64(ctx, 2, pair >> 32);
        g.st32(keep, static_cast<uint32_t>(pair));
        g.st32(keep + 4u, static_cast<uint32_t>(pair >> 32));
        ctx->f[20] = g.ldf(at);
        const uint64_t has = callAt(0x1B22E8u); // Global33830CHas198()
        ctx->f[0] = 0.0f;
        if (has == 0)
        {
            setReg(ctx, 1, 0x41A00000u);
            ctx->f[0] = 20.0f;
        }
        ctx->f[0] = sub_s(ctx->f[20], ctx->f[0]);
        g.stf(at, ctx->f[0]);
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    setReg(ctx, 4, g.ld32(menu + 0x364u));
    setReg64(ctx, 5, viewReg);
    callAt(0x1BDBA8u); // DrawSparkles_1BDBA8(sparkles, view)
    setReg(ctx, 2, g.ld32(menu + 0x32Cu));
    const bool title = g.ld32(menu + 0x32Cu) != 0;
    setReg(ctx, 2, 0x6A0000u);
    if (title)
    {
        setReg(ctx, 3, g.ld32(menu + 0x44u));
        setReg(ctx, 7, 0x69D540u);
        copy16(sp + 0x20u, 0x69D540u, 4, 5);
        setReg(ctx, 16, sp + 0x20u);
        setReg(ctx, 4, g.ld32(g.ld32(menu + 0x44u) + 0x144u));
        const uint64_t text = callAt(0x216EA0u); // GetCurrent702D34(owner+0x144)
        setReg(ctx, 5, g.ld32(menu + 0x2D8u));
        setReg(ctx, 1, 0x41400000u);
        ctx->f[12] = 12.0f;
        setReg64(ctx, 4, text);
        setReg(ctx, 6, sp + 0x20u);
        setReg(ctx, 7, 0x69D768u);
        setReg(ctx, 8, 1u);
        callAt(0x2173B0u); // ApplyWithTag(text, +0x2D8, place, 0x69D768, 1, 12)
    }
    else
    {
        const uint32_t list = menu + 0x368u;
        setReg(ctx, 16, list);
        const uint32_t node = g.ld32(list + (g.ld32(menu + 0x350u) << 3));
        setReg(ctx, 2, node);
        setReg(ctx, 18, 0u);
        if (node != 0)
            setReg(ctx, 18, g.ld32(node + 8u));
        const uint32_t label = static_cast<uint32_t>(reg64(ctx, 18));
        const uint64_t nth = nthNode();
        g.st32(sp, g.ld32(menu + 0x354u));
        g.st32(sp + 8u, g.ld32(menu + 0x358u));
        g.st32(sp + 0x10u, label);
        setReg(ctx, 12, g.ld32(menu + 0x354u));
        setReg(ctx, 7, list);
        setReg(ctx, 3, g.ld32(menu + 0x358u));
        setReg64(ctx, 9, nth);
        setReg(ctx, 4, g.ld32(menu + 0x35Cu));
        setReg64(ctx, 5, viewReg);
        setReg(ctx, 8, g.ld32(menu + 0x324u));
        setReg(ctx, 6, menu + 0x33Cu);
        setReg(ctx, 10, g.ld32(menu + 0x2DCu));
        setReg(ctx, 11, g.ld32(menu + 0x10u));
        callAt(0x1BCB70u); // DrawLabelRow_1BCB70(box, view, menu+0x33C, list, count, entry, +0x2DC, +0x10)
    }

    setReg(ctx, 2, g.ld32(menu + 0x324u));
    if (static_cast<int32_t>(g.ld32(menu + 0x324u)) > 0)
    {
        const uint32_t text = current();
        setReg(ctx, 18, text);
        const uint32_t entry = g.ld32(static_cast<uint32_t>(nthNode()));
        setReg(ctx, 19, entry);
        setReg(ctx, 2, g.ld32(menu + 0x35Cu));
        setReg(ctx, 3, g.ld32(g.ld32(menu + 0x35Cu) + 0xDCu));
        bool caption = true;
        if (g.ld32(g.ld32(menu + 0x35Cu) + 0xDCu) == 0)
        {
            setReg(ctx, 21, 1u);
            if (text == 0)
                caption = false;
            else
            {
                const uint32_t kind = g.ld32(menu + 0x2ACu);
                setReg(ctx, 3, kind);
                if (kind == 1u || kind == 3u)
                {
                    setReg(ctx, 2, 3u);
                    const uint32_t buf = sp + 0x30u;
                    setReg(ctx, 4, buf);
                    setReg(ctx, 5, 0u);
                    setReg(ctx, 16, buf);
                    setReg(ctx, 6, 0x20u);
                    callAt(0x3124F4u); // memset(buf, 0, 0x20)
                    setReg(ctx, 3, g.ld32(menu + 0x2ACu));
                    setReg(ctx, 2, 0xF0000u);
                    bool number = true;
                    if (g.ld32(menu + 0x2ACu) == 1u)
                        setReg(ctx, 6, g.ld32(entry + 0x58u));
                    else
                    {
                        setReg(ctx, 3, g.ld32(entry + 0x60u));
                        setReg(ctx, 2, 999999u);
                        if (g.ld32(entry + 0x60u) == 999999u)
                            number = false;
                        else
                            setReg(ctx, 6, g.ld32(entry + 0x64u));
                    }
                    setReg(ctx, 4, buf);
                    if (number)
                        setReg(ctx, 5, 0x69D550u);
                    else
                    {
                        setReg(ctx, 5, 0x69D558u);
                        setReg(ctx, 6, 0x221Eu);
                    }
                    callAt(0x314E00u); // sprintfWide(buf, fmt, value)
                    placeText(sp + 0x20u, sp + 0x50u, sp + 0x60u);
                    setReg(ctx, 1, 0x41400000u);
                    ctx->f[12] = 12.0f;
                    setReg(ctx, 5, buf);
                    setReg(ctx, 7, 0x69D7A0u);
                    setReg(ctx, 4, text);
                    setReg(ctx, 6, sp + 0x20u);
                    callAt(0x2172B0u); // DrawTextAt_2172B0(text, buf, place, 0x69D7A0, 12)
                }
                else if (kind == 2u)
                {
                    setReg(ctx, 2, 2u);
                    setReg(ctx, 5, entry);
                    setReg(ctx, 1, 0x3F800000u);
                    ctx->f[0] = g.ldf(view + 0x80u);
                    ctx->f[12] = div_s(1.0f, ctx->f[0]);
                    setReg64(ctx, 4, menuReg);
                    callAt(0x1BAD68u); // DrawCharge_1BAD68(menu, entry, 1 / view+0x80)
                }
                else
                {
                    setReg(ctx, 2, 2u);
                    setReg(ctx, 5, entry);
                    if (kind == 0)
                    {
                        setReg(ctx, 2, g.ld32(menu + 0x300u));
                        const bool named = g.ld32(menu + 0x300u) != 0;
                        setReg(ctx, 2, 0x6A0000u);
                        if (named)
                        {
                            setReg(ctx, 16, 0x73108Cu);
                            setReg(ctx, 3, 0x69D7A0u);
                            setReg(ctx, 8, g.ld32(0x69D7A0u));
                            g.st32(sp + 0x20u, g.ld32(0x69D7A0u));
                            setReg(ctx, 20, 0u);
                            const uint32_t first = g.ld32(static_cast<uint32_t>(nthNode()));
                            setReg(ctx, 3, 0x340000u);
                            const uint32_t hook = g.ld32(0x7310B0u);
                            setReg(ctx, 6, hook);
                            setReg(ctx, 4, first);
                            setReg(ctx, 5, g.ld32(0x33932Cu));
                            const uint64_t yes = callAt(hook); // hook(first entry, [0x33932C])
                            setReg(ctx, 2, 0x340000u);
                            uint32_t dim = 0;
                            if (yes == 0)
                            {
                                setReg(ctx, 3, g.ld32(0x338474u));
                                setReg(ctx, 4, 1u);
                                if (g.ld32(0x338474u) == 0)
                                {
                                    setReg(ctx, 3, 0x340000u);
                                    setReg(ctx, 2, g.ld32(0x338478u));
                                    setReg(ctx, 4, g.ld32(0x338478u) == 0 ? 0u : 1u);
                                }
                                dim = static_cast<uint32_t>(reg64(ctx, 4)) ^ 1u;
                                setReg(ctx, 20, dim);
                            }
                            setReg(ctx, 2, 0x4Bu);
                            if (dim != 0)
                                g.st8(sp + 0x23u, 0x4Bu);
                            setReg(ctx, 7, 0x3392D0u);
                            setReg64(ctx, 4, g.ldu64(0x3392D0u));
                            placeText(sp + 0x30u, sp + 0x40u, sp + 0x50u);
                            setReg(ctx, 2, g.ld32(entry + 0x68u));
                            setReg(ctx, 5, g.ld32(entry + 0x68u) == 0 ? g.ld32(menu + 0x2D4u) : g.ld32(menu + 0x2D0u));
                            setReg(ctx, 1, 0x41400000u);
                            ctx->f[12] = 12.0f;
                            setReg(ctx, 4, text);
                            setReg(ctx, 6, sp + 0x30u);
                            setReg(ctx, 7, sp + 0x20u);
                            callAt(0x2172B0u); // DrawTextAt_2172B0(text, name, place, colour, 12)
                        }
                    }
                }
            }
        }
        if (caption)
        {
            if (text == 0)
                caption = false;
            else
            {
                setReg(ctx, 2, g.ld32(menu + 0x35Cu));
                setReg(ctx, 3, g.ld32(g.ld32(menu + 0x35Cu) + 0xDCu));
                if (g.ld32(g.ld32(menu + 0x35Cu) + 0xDCu) != 0)
                    caption = false;
            }
        }
        if (caption)
        {
            const uint32_t box = sp + 0x20u, wide = sp + 0x30u;
            setReg(ctx, 16, box);
            copy16(box, 0x3392D8u, 4, 5);
            setReg(ctx, 7, 0x3392D8u);
            setReg(ctx, 19, wide);
            setReg(ctx, 2, 0x3392E8u);
            copy16(wide, 0x3392E8u, 8, 9);
            setReg(ctx, 3, 0x340000u);
            setReg(ctx, 4, box);
            setReg(ctx, 5, box + 4u);
            setReg(ctx, 6, box + 8u);
            setReg(ctx, 7, box + 0xCu);
            callAt(0x1B3680u); // DampFloats4_1B22E8(box)
            setReg(ctx, 1, 0x41400000u);
            ctx->f[20] = 12.0f;
            setReg(ctx, 4, wide);
            setReg(ctx, 5, wide + 4u);
            setReg(ctx, 6, wide + 8u);
            setReg(ctx, 7, wide + 0xCu);
            callAt(0x1B3680u); // DampFloats4_1B22E8(wide box)
            const auto lines = [&](float size) {
                setReg(ctx, 5, g.ld32(menu + 0x2C8u));
                setReg(ctx, 4, text);
                setReg(ctx, 6, box);
                ctx->f[12] = size;
                const bool fits = static_cast<int64_t>(callAt(0x217510u)) < 2; // Start2157B8At(text, caption, box, size)
                setReg(ctx, 2, fits ? 1u : 0u);
                setReg(ctx, 7, 0x6A0000u);
                return fits;
            };
            uint32_t place = box;
            if (!lines(12.0f))
            {
                setReg(ctx, 1, 0x41000000u);
                ctx->f[20] = 8.0f;
                if (!lines(8.0f))
                    place = wide;
            }
            setReg(ctx, 5, g.ld32(menu + 0x2C8u));
            setReg(ctx, 4, text);
            setReg(ctx, 6, place);
            ctx->f[12] = ctx->f[20];
            setReg(ctx, 7, 0x69D790u);
            setReg(ctx, 8, 1u);
            callAt(0x2173B0u); // ApplyWithTag(text, caption, place, 0x69D790, 1, size)
        }
    }

    const uint32_t choices = g.ld32(menu + 0x360u);
    setReg(ctx, 4, choices);
    setReg(ctx, 2, g.ld32(choices));
    if (g.ld32(choices) != 0)
    {
        setReg64(ctx, 5, viewReg);
        callAt(0x1BC758u); // DrawChoiceLabels_1BC758(choices, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x70u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xF0u));
    retVoid(ctx);
}
} // namespace fn_001ba830

// ===== 0x1BAD68 DrawCharge_1BAD68 (was 001bad68_DrawCharge_1BAD68.cpp) =====
// 0x1BAD68 DrawCharge_1BAD68(obj, item, size): picks the bar colour from the word at 0x69D560 (alpha 0xFF when +0x10
// is set, else 0x80): item type 10 (+0x54) is gold (EC D1 1B) with style 0x1B4010(+0x334); otherwise the charge
// +0x58 / +0x304 as a percent is green (1D CC 00) from 80, amber (B7 75 28) from 30, else red (A6 35 35), with style
// 0x1B4010(+0x330). Then draws it: clears a 0x100-byte command at sp+0x20, 0x1B38A8(cmd, colour, 1) with
// f12/f13 = the point at 0x69D788, f14/f15 = 16, f16 = the scale at 0x730FE0, f17 = size, f18/f19 = 0 and 1.0 at
// sp+0 and sp+8, and 0x1B3FE0(cmd, 4).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The style call sees a2 = obj, a3 = the colour word and t2 = its address, left over from the colour copy.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bad68 {
PS2X_DECOMP(0x1BAD68, DrawCharge_1BAD68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const float size = ctx->f[12];
    Frame f(ctx, 0x150);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x130u), q[0]);
        g.st64(f.at(0x138u), q[1]);
        g.st64(f.at(0x120u), reg64(ctx, 31));
        g.stf(f.at(0x140u), ctx->f[20]);
    }
    const uint32_t colour = f.at(0x10u);
    const uint32_t baseColour = g.ld32(0x69D560u);
    g.st32(colour, baseColour);
    g.st8(colour + 3u, g.ld32(obj + 0x10u) != 0 ? 0xFFu : 0x80u);
    auto setRgb = [&](uint8_t r, uint8_t gr, uint8_t b) { g.st8(colour, r); g.st8(colour + 1u, gr); g.st8(colour + 2u, b); };
    setReg(ctx, 10, 0x69D560u);
    if (g.ld32(item + 0x54u) == 10)
    {
        setRgb(0xEC, 0xD1, 0x1B);
        call(rdram, ctx, runtime, 0x1B4010u, {g.ld32(obj + 0x334u), 0x1Bu, obj, baseColour});
    }
    else
    {
        const float charge = static_cast<float>(static_cast<int32_t>(g.ld32(item + 0x58u)));
        const float full = static_cast<float>(g.ld32(obj + 0x304u));
        const float percent = FPU_MUL_S(FPU_DIV_S(charge, full), 100.0f);
        if (setCC(ctx, FPU_C_LE_S(80.0f, percent)))
            setRgb(0x1D, 0xCC, 0x00);
        else if (setCC(ctx, FPU_C_LT_S(percent, 80.0f)) && setCC(ctx, FPU_C_LE_S(30.0f, percent)))
            setRgb(0xB7, 0x75, 0x28);
        else
            setRgb(0xA6, 0x35, 0x35);
        call(rdram, ctx, runtime, 0x1B4010u, {g.ld32(obj + 0x330u), item, obj, baseColour});
    }
    const uint32_t cmd = f.at(0x20u);
    call(rdram, ctx, runtime, 0x3124F4u, {cmd, 0, 0x100u});
    g.stf(f.at(0x8u), 1.0f);
    g.stf(f.at(0x0u), 1.0f);
    ctx->f[12] = g.ldf(0x69D788u);
    ctx->f[13] = g.ldf(0x69D78Cu);
    ctx->f[14] = 16.0f;
    ctx->f[15] = 16.0f;
    ctx->f[16] = g.ldf(0x730FE0u);
    ctx->f[17] = size;
    ctx->f[18] = 0.0f;
    ctx->f[19] = 0.0f;
    call(rdram, ctx, runtime, 0x1B38A8u, {cmd, colour, 1});
    call(rdram, ctx, runtime, 0x1B3FE0u, {cmd, 4});
    retVoid(ctx);
}
} // namespace fn_001bad68

// ===== 0x1BAF48 StepLabelMenu_1BAF48 (was 001baf48_StepLabelMenu_1BAF48.cpp) =====
// 0x1BAF48 StepLabelMenu(menu, args): steps a label menu. When its label box (+0x35C) is blending (+0xDC) and the
// blend (BlendLabelBoxes_1BCFD8(box, args, args+4 as f12)) has just ended, the slots shift one way (+0xE0 set:
// +0x320 up, ShiftSlots5(menu, 1, 0)) or the other (+0x320 down, ShiftSlots5(menu, 0, 0)), the 64 bytes at block
// +0x44 +0xF8 are set to 1, the detail is shown (ShowDetail_1BBAB0), the current node (NthNode_2DC 0x1BE2D0) is kept
// in +0x308[+0x2AC] and +0x354 is cleared. Then the gauge is shown (ShowGauge_1BB078(menu, args)); the capture
// +0x360, when it has a first word, captures the current node (Capture_1BE628), else a set +0x328 is cleared and
// handled (CallHandler258_C4 0x1BE4B0). Last the dust +0x364 is updated (UpdateDust_1BD860) with args+4 and the
// two floats at +0xBD8 / +0xBDC of args+0x14; returns what that returned.
#include "ps2x_decomp.h"
namespace fn_001baf48 {
PS2X_DECOMP(0x1BAF48, StepLabelMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 17, args);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    const uint32_t box = g.ld32(menu + 0x35Cu);
    setReg(ctx, 4, box);
    setReg(ctx, 2, g.ld32(box + 0xDCu));
    if (g.ld32(box + 0xDCu) != 0)
    {
        ctx->f[12] = g.ldf(args + 4u);
        const uint32_t busy = callAt(0x1BCFD8u); // BlendLabelBoxes_1BCFD8
        setReg(ctx, 4, menu);
        if (busy == 0)
        {
            const uint32_t box2 = g.ld32(menu + 0x35Cu);
            setReg(ctx, 2, box2);
            setReg(ctx, 3, g.ld32(box2 + 0xE0u));
            setReg(ctx, 6, 0u);
            const bool up = g.ld32(box2 + 0xE0u) != 0;
            const uint32_t count = g.ld32(menu + 0x320u) + (up ? 1u : 0xFFFFFFFFu);
            setReg(ctx, 2, count);
            setReg(ctx, 5, up ? 1u : 0u);
            g.st32(menu + 0x320u, count);
            callAt(0x1BB6E0u); // ShiftSlots5
            setReg(ctx, 4, g.ld32(menu + 0x44u) + 0xF8u);
            setReg(ctx, 5, 1u);
            setReg(ctx, 6, 0x40u);
            callAt(0x3124F4u); // memset(block + 0xF8, 1, 64)
            setReg(ctx, 4, menu);
            callAt(0x1BBAB0u); // ShowDetail_1BBAB0
            setReg(ctx, 4, menu);
            const uint32_t node = callAt(0x1BE2D0u); // NthNode_2DC
            const uint32_t index = g.ld32(menu + 0x2ACu);
            setReg(ctx, 4, g.ld32(node));
            setReg(ctx, 3, menu + (index << 2));
            g.st32(menu + (index << 2) + 0x308u, g.ld32(node));
            g.st32(menu + 0x354u, 0u);
        }
    }
    setReg(ctx, 4, menu);
    setReg(ctx, 5, args);
    callAt(0x1BB078u); // ShowGauge_1BB078

    const uint32_t capture = g.ld32(menu + 0x360u);
    setReg(ctx, 2, capture);
    setReg(ctx, 3, g.ld32(capture));
    if (g.ld32(capture) != 0)
    {
        setReg(ctx, 4, menu);
        const uint32_t node = callAt(0x1BE2D0u); // NthNode_2DC
        setReg(ctx, 5, g.ld32(node));
        setReg(ctx, 4, g.ld32(menu + 0x360u));
        ctx->f[12] = g.ldf(args + 4u);
        callAt(0x1BE628u); // Capture_1BE628
    }
    else if (g.ld32(menu + 0x328u) != 0)
    {
        g.st32(menu + 0x328u, 0u);
        setReg(ctx, 4, menu);
        callAt(0x1BE4B0u); // CallHandler258_C4
    }
    const uint32_t info = g.ld32(args + 0x14u);
    setReg(ctx, 2, info);
    setReg(ctx, 4, g.ld32(menu + 0x364u));
    ctx->f[12] = g.ldf(args + 4u);
    ctx->f[14] = g.ldf(info + 0xBD8u);
    ctx->f[13] = g.ldf(info + 0xBDCu);
    const uint32_t v0 = callAt(0x1BD860u); // UpdateDust_1BD860
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    ret(ctx, v0);
}
} // namespace fn_001baf48

// ===== 0x1BB078 ShowGauge_1BB078 (was 001bb078_ShowGauge_1BB078.cpp) =====
// 0x1BB078 ShowGauge_1BB078(gauge, src): 0x1BB1D8(gauge, src) with f12 = src+4, f13 = the current value and f14 =
// the maximum (+0xBDC / +0xBD8 of src+0x14); then sets the colour of its sprite (+0x284, method +0xD0/+0xD4 of
// its vtable +0x258): 0x69D7D0 when it is full (max - current < 0.01), else 0x69D7D8 with its alpha raised by up
// to half when the current value is at most half of the maximum, else 0x69D780.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bb078 {
PS2X_DECOMP(0x1BB078, ShowGauge_1BB078, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gauge = arg(ctx, 0), src = arg(ctx, 1);
    Frame f(ctx, 0x40);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which the colour method sees next to the colour
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
    }
    g.stf(f.at(0x38u), ctx->f[21]);
    g.stf(f.at(0x30u), ctx->f[20]);
    const uint32_t values = g.ld32(src + 0x14u);
    const float max = g.ldf(values + 0xBD8u), cur = g.ldf(values + 0xBDCu);
    ctx->f[12] = g.ldf(src + 4u);
    ctx->f[14] = max;
    ctx->f[13] = cur;
    call(rdram, ctx, runtime, 0x1BB1D8u, {gauge, src});
    auto setColour = [&](uint32_t colour)
    {
        const uint32_t sprite = g.ld32(gauge + 0x284u);
        const uint32_t vt = g.ld32(sprite + 0x258u);
        const uint32_t self = sprite + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xD0u)));
        call(rdram, ctx, runtime, g.ld32(vt + 0xD4u), {self, colour, sprite});
    };
    const float gap = FPU_SUB_S(max, cur);
    if (FPU_C_OLT_S(gap, 0.01f))
    {
        setColour(0x69D7D0u);
        retVoid(ctx);
        return;
    }
    const float percent = FPU_MUL_S(FPU_DIV_S(cur, max), 100.0f);
    ctx->f[13] = 50.0f;
    if (!FPU_C_OLE_S(percent, 50.0f))
    {
        setColour(0x69D780u);
        retVoid(ctx);
        return;
    }
    g.st32(f.at(0), g.ld32(0x69D7D8u));
    const float boost = FPU_DIV_S(FPU_SUB_S(50.0f, percent), 50.0f);
    const float half = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld8(f.at(3u)))), 0.5f);
    const float alpha = FPU_ADD_S(half, FPU_MUL_S(half, boost));
    g.st8(f.at(3u), static_cast<uint8_t>(cvtWS(alpha)));
    setColour(f.at(0));
    retVoid(ctx);
}
} // namespace fn_001bb078

// ===== 0x1BB1D8 FadeLight_1BB1D8 (was 001bb1d8_FadeLight_1BB1D8.cpp) =====
// 0x1BB1D8 FadeLight_1BB1D8(light, f12 = dt, f13, f14): the two colours are the word at 0x69D770 with alpha 0 and
// with alpha 0xC3. While fading (+0x298) it moves the colour +0x2A0 from one to the other (toward the bright one
// when +0x29C is set) with 0x1B4198(+0x2A0, from, to, state +0x2A8, f12 = dt, f13 = 0.05, f14 = +0x2A4), keeps
// +0x298 = still moving, passes the state to the part +0x28C's virtual +0xD0 (table part +0x258, function +0xD4)
// and, once done while +0x29C is set, calls 0x1BDF10(light, 0). When not fading it passes the dark colour to the
// part when f14 - f13 < 0.01. Returns +0x298 while still fading. The function list runs this entry on into the next functions; only this first
// function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bb1d8 {
PS2X_DECOMP(0x1BB1D8, FadeLight_1BB1D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t light = arg(ctx, 0);
    Frame f(ctx, 0x80);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x70u), q[0]);
        g.st64(f.at(0x78u), q[1]);
        g.st64(f.at(0x60u), q[2]);
        g.st64(f.at(0x68u), q[3]);
        g.st64(f.at(0x50u), reg64(ctx, 31));
    }
    const uint32_t base = g.ld32(0x69D770u);
    const uint32_t dark = f.at(0), bright = f.at(0x10u);
    g.st32(dark, base);
    g.st8(dark + 3u, 0);
    g.st32(bright, base);
    g.st8(bright + 3u, 0xC3u);
    auto partCall = [&](uint32_t value)
    {
        const uint32_t part = g.ld32(light + 0x28Cu);
        const uint32_t table = g.ld32(part + 0x258u);
        const uint32_t self = part + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0xD0u))));
        call(rdram, ctx, runtime, g.ld32(table + 0xD4u), {self, value, part});
    };
    if (g.ld32(light + 0x298u) == 0)
    {
        const float gap = FPU_SUB_S(ctx->f[14], ctx->f[13]);
        const float limit = asFloat(0x3C23D70Au); // 0.01
        ctx->f[1] = gap;
        ctx->f[0] = limit;
        if (setCC(ctx, FPU_C_LT_S(gap, limit)))
        {
            setReg(ctx, 7, base); // a3 still holds the colour word
            partCall(dark);
            retVoid(ctx);
            return;
        }
        ret(ctx, 0x6A0000u); // as the address setup leaves v0
        return;
    }
    const uint32_t state = light + 0x2A8u;
    uint32_t from, to;
    if (g.ld32(light + 0x29Cu) != 0)
    {
        g.st32(f.at(0x20u), g.ld32(dark));
        g.st32(f.at(0x30u), g.ld32(bright));
        from = g.ld32(f.at(0x20u));
        to = g.ld32(f.at(0x30u));
    }
    else
    {
        const uint32_t t0 = g.ld32(bright);
        g.st32(f.at(0x20u), t0);
        g.st32(f.at(0x40u), g.ld32(dark));
        from = g.ld32(f.at(0x20u));
        to = g.ld32(f.at(0x40u));
        setReg(ctx, 8, t0); // left in t0
    }
    ctx->f[13] = asFloat(0x3D4CCCCDu); // 0.05
    ctx->f[14] = g.ldf(light + 0x2A4u);
    setReg64(ctx, 5, static_cast<uint64_t>(from));
    setReg64(ctx, 6, static_cast<uint64_t>(to));
    setReg(ctx, 7, state);
    const uint32_t moving = call(rdram, ctx, runtime, 0x1B4198u, {light + 0x2A0u}) != 0 ? 1u : 0u;
    g.st32(light + 0x298u, moving);
    partCall(state);
    if (g.ld32(light + 0x298u) != 0)
    {
        ret(ctx, g.ld32(light + 0x298u));
        return;
    }
    if (g.ld32(light + 0x29Cu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1BDF10u, {light, 0});
    retVoid(ctx);
}
} // namespace fn_001bb1d8

// ===== 0x1BB378 HandleLabelInput_1BB378 (was 001bb378_HandleLabelInput_1BB378.cpp) =====
// 0x1BB378 HandleLabelInput(menu, button, amount f12): handles a button on a label menu. While the capture +0x360
// has a first word, the button goes to it: the toggle button (Global339230 0x1B3888) confirms (Confirm_1BE6C0),
// the current one (Global339234 0x1B3898) releases (Call1FF460_6B43C8 0x1BE7A8), 4 counts down (CountDown2C 0x1BCA28)
// and 5 steps on (NextStep_1BCAB8). Otherwise, unless the label box +0x35C is blending (+0xDC), the slot is used
// (UseSlot_1AE9B0) for buttons 4 and 5 and the current one, and buttons 0..11 go through the table at 0x69D570:
// 0 picks (Pick_1BE3C0), 6 leaves (Leave_1BC3D0), 7 advances (Advance_1BC300), 10 / 11 are keys (Key_1BDF70).
#include "ps2x_decomp.h"
namespace fn_001bb378 {
PS2X_DECOMP(0x1BB378, HandleLabelInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t button = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    g.stf(frame.at(0x30u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg64(ctx, 16, button);
    setReg(ctx, 17, menu);
    ctx->f[20] = ctx->f[12];
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ctx->f[20] = g.ldf(frame.at(0x30u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto onCapture = [&](uint32_t fn) {
        setReg(ctx, 4, g.ld32(menu + 0x360u));
        callAt(fn);
    };

    bool toCapture = g.ld32(g.ld32(menu + 0x360u)) != 0;
    setReg(ctx, 3, g.ld32(menu + 0x360u));
    setReg(ctx, 2, g.ld32(g.ld32(menu + 0x360u)));
    if (!toCapture)
    {
        const uint32_t box = g.ld32(menu + 0x35Cu);
        setReg(ctx, 2, box);
        setReg(ctx, 3, g.ld32(box + 0xDCu));
        if (g.ld32(box + 0xDCu) != 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x360u));
            setReg(ctx, 3, g.ld32(g.ld32(menu + 0x360u)));
            return finish(); // the capture has no first word here
        }
        // buttons 4 and 5 by the low word only (addiu then sltiu)
        const bool fourOrFive = static_cast<uint32_t>(button) - 4u < 2u;
        ctx->f[12] = ctx->f[20];
        bool useSlot = fourOrFive;
        if (!fourOrFive)
            useSlot = button == callAt(0x1B3898u); // Global339234
        if (useSlot)
        {
            ctx->f[12] = ctx->f[20];
            setReg(ctx, 4, menu);
            setReg64(ctx, 5, button);
            callAt(0x1AE9B0u); // UseSlot_1AE9B0
        }
        setReg(ctx, 2, 0x6A0000u);
        if (button >= 12u)
            return finish();
        const uint32_t entry = 0x69D570u + (static_cast<uint32_t>(button) << 2);
        setReg(ctx, 2, 0x69D570u);
        setReg(ctx, 3, entry);
        setReg(ctx, 4, g.ld32(entry));
        setReg(ctx, 4, menu);
        switch (button)
        {
        case 0: callAt(0x1BE3C0u); break; // Pick_1BE3C0
        case 6: callAt(0x1BC3D0u); break; // Leave_1BC3D0
        case 7: callAt(0x1BC300u); break; // Advance_1BC300
        case 10: setReg(ctx, 5, 0xAu); callAt(0x1BDF70u); break; // Key_1BDF70
        case 11: setReg(ctx, 5, 0xBu); callAt(0x1BDF70u); break;
        default: setReg(ctx, 4, g.ld32(entry)); break; // the table's own exit
        }
        return finish();
    }

    // the capture has the buttons
    if (button == callAt(0x1B3888u)) // Global339230
        onCapture(0x1BE6C0u);         // Confirm_1BE6C0
    else if (button == callAt(0x1B3898u)) // Global339234
        onCapture(0x1BE7A8u);              // Call1FF460_6B43C8
    else if (setReg(ctx, 2, 4u), button == 4u)
        onCapture(0x1BCA28u); // CountDown2C
    else if (setReg(ctx, 2, 5u), button == 5u)
        onCapture(0x1BCAB8u); // NextStep_1BCAB8
    finish();
}
} // namespace fn_001bb378

// ===== 0x1BB4F0 Select_1BB4F0 (was 001bb4f0_Select_1BB4F0.cpp) =====
// 0x1BB4F0 Select_1BB4F0(obj): obj+0x27C's method 0xBC (vtable at +0x258) with the word at obj+0x2B0 + mode*4 (mode
// at +0x2AC); then +0x2DC = a list of the game state *0x338B2C by mode (a jump table at 0x69D5A0: +0x1C, +0x2C, a
// copy by 0x1BE128, +0x4C, unchanged, +0xC); +0x324 = the list's first word and +0x32C = whether it is 0.
#include "ps2x_decomp.h"
namespace fn_001bb4f0 {
PS2X_DECOMP(0x1BB4F0, Select_1BB4F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t item = g.ld32(obj + 0x27Cu);
    const uint32_t vt = g.ld32(item + 0x258u);
    const uint32_t fn = g.ld32(vt + 0xBCu);
    setReg(ctx, 6, fn);
    setReg(ctx, 7, item);
    call(rdram, ctx, runtime, fn,
         {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xB8u)))),
          g.ld32(obj + (g.ld32(obj + 0x2ACu) << 2) + 0x2B0u)});
    const uint32_t mode = g.ld32(obj + 0x2ACu);
    const uint32_t game = g.ld32(0x338B2Cu);
    setReg(ctx, 4, mode);
    setReg(ctx, 5, game);
    switch (mode < 6u ? mode : 4u)
    {
    case 0: g.st32(obj + 0x2DCu, game + 0x1Cu); break;
    case 1: g.st32(obj + 0x2DCu, game + 0x2Cu); break;
    case 2: call(rdram, ctx, runtime, 0x1BE128u, {obj, game}); break;
    case 3: g.st32(obj + 0x2DCu, game + 0x4Cu); break;
    case 5: g.st32(obj + 0x2DCu, game + 0xCu); break;
    default: break;
    }
    const uint32_t list = g.ld32(obj + 0x2DCu);
    const uint32_t first = g.ld32(list);
    g.st32(obj + 0x324u, first);
    g.st32(obj + 0x32Cu, first == 0 ? 1u : 0u);
    setReg(ctx, 3, first);
    setReg(ctx, 4, first == 0 ? 1u : 0u);
    ret(ctx, list);
}
} // namespace fn_001bb4f0

// ===== 0x1BB5B0 FillRow_1BB5B0 (was 001bb5b0_FillRow_1BB5B0.cpp) =====
// 0x1BB5B0 FillRow_1BB5B0(menu): clears the five slots +0x33C..+0x34C and the words +0x36C..+0x394 (8 apart); with
// items (+0x324) the selected one (+0x320 into the list *(+0x2DC)) goes to +0x344 through 0x1BE310(menu, item), the
// two before it (chain +8) to +0x340 and +0x33C and the two after it (chain +4) to +0x348 and +0x34C.
#include "ps2x_decomp.h"
namespace fn_001bb5b0 {
PS2X_DECOMP(0x1BB5B0, FillRow_1BB5B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {menu + 0x33Cu, 0, 0x14u});
    for (uint32_t off = 0x394u; off >= 0x36Cu; off -= 8u)
        g.st32(menu + off, 0);
    if (g.ld32(menu + 0x324u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t sel = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (sel != 0)
    {
        const uint32_t want = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != want; ++i)
        {
            sel = g.ld32(sel + 4u);
            if (sel == 0)
                break;
        }
    }
    uint32_t last = call(rdram, ctx, runtime, 0x1BE310u, {menu, sel});
    g.st32(menu + 0x344u, last);
    uint32_t n = g.ld32(sel + 8u);
    for (uint32_t k = 0; k < 2 && n != 0; ++k, n = g.ld32(n + 8u))
    {
        last = call(rdram, ctx, runtime, 0x1BE310u, {menu, n});
        g.st32(menu + 0x340u - k * 4u, last);
    }
    n = g.ld32(sel + 4u);
    for (uint32_t k = 0; k < 2 && n != 0; ++k)
    {
        last = call(rdram, ctx, runtime, 0x1BE310u, {menu, n});
        g.st32(menu + 0x348u + k * 4u, last);
        n = g.ld32(n + 4u);
        if (n != 0 && k == 1)
            last = 0;
    }
    ret(ctx, last);
}
} // namespace fn_001bb5b0

// ===== 0x1BB6E0 ShiftSlots5 (was 001bb6e0_ShiftSlots5.cpp) =====
// 0x1BB6E0 ShiftSlots5(obj, back, clear): moves the 5 slot numbers at obj+0x33C..+0x34C along by one (the old values
// are read first). Forward (back == 0): slot i = old slot i-1, slot 0 = obj->+0x350 when obj->+0x354 is set; with
// clear set slots 3 and 4 stay. Back: slot i = old slot i+1, slot 4 = obj->+0x350 when +0x354 is set; with clear set
// slots 0 and 1 stay. The 8-byte entries at obj+0x36C (indexed by slot number) of a slot pushed out get +0 = 0 in
// some cases; with clear set, the entry of old slot 2 (whose address is returned; else 0).
#include "ps2x_decomp.h"
namespace fn_001bb6e0 {
PS2X_DECOMP(0x1BB6E0, ShiftSlots5, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const bool back = arg(ctx, 1) != 0, clear = arg(ctx, 2) != 0;
    const uint32_t slots = o + 0x33C, entries = o + 0x36C;
    uint32_t old[5];
    for (int i = 0; i < 5; ++i)
        old[i] = g.ld32(slots + i * 4);
    uint32_t kept = 0;
    for (uint32_t i = 0; i < 5; ++i)
    {
        const bool on = g.ld32(o + 0x354) != 0;
        if (!back)
        {
            if (i == 0)
            {
                if (on)
                    g.st32(slots, g.ld32(o + 0x350));
            }
            else
            {
                if (i == 4 && !clear &&
                    !(static_cast<int32_t>(g.ld32(o + 0x324) - g.ld32(o + 0x320)) < 4))
                    g.st32(entries + g.ld32(o + 0x34C) * 8, 0);
                if (i < 3 || !clear)
                    g.st32(slots + i * 4, old[i - 1]);
            }
        }
        else if (i == 4)
        {
            if (on)
                g.st32(o + 0x34C, g.ld32(o + 0x350));
        }
        else if (clear)
        {
            if (i >= 2)
                g.st32(slots + i * 4, old[i + 1]);
        }
        else
        {
            if (i == 0 && !(static_cast<int32_t>(g.ld32(o + 0x320)) < 3))
                g.st32(entries + g.ld32(o + 0x33C) * 8, 0);
            g.st32(slots + i * 4, old[i + 1]);
        }
        if (i == 2 && clear)
            kept = old[2];
    }
    if (clear)
        g.st32(o + kept * 8 + 0x36C, 0);
    ret(ctx, clear ? o + kept * 8 : 0u);
}
} // namespace fn_001bb6e0

// ===== 0x1BB8B0 PickNeighbour_1BB8B0 (was 001bb8b0_PickNeighbour_1BB8B0.cpp) =====
// 0x1BB8B0 PickNeighbour_1BB8B0(menu, forward, fromHere): finds entry +0x320 in the list *(+0x2DC) +4 (next links at
// +4, back links at +8) and moves two entries on (forward) or back from it (or from its neighbour when fromHere is
// 0). With an entry there it sets +0x354 = 1, +0x358 = 1 going back (0 going forward), takes the first free one of the
// six slots at +0x36C (8 bytes each; -1 when all are used), shows the entry's item there (0x1F1078(slot's +0x368
// word, item, menu + 0x368, f12 = 35, f13 = 1.5443)), marks the slot used and sets +0x350 = the slot. Returns
// 0x1F1078's result, else 1 going forward or the found entry (0 when none) going back.
#include "ps2x_decomp.h"
namespace fn_001bb8b0 {
PS2X_DECOMP(0x1BB8B0, PickNeighbour_1BB8B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), forward = arg(ctx, 1), fromHere = arg(ctx, 2);
    uint32_t found = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (found != 0)
    {
        const uint32_t want = g.ld32(menu + 0x320u);
        if (forward != 0)
            setReg(ctx, 4, want);
        for (uint32_t i = 0; i != want; ++i)
        {
            found = g.ld32(found + 4u);
            if (found == 0)
                break;
        }
    }
    auto show = [&](uint32_t entry, uint32_t back)
    {
        g.st32(menu + 0x354u, 1);
        g.st32(menu + 0x358u, back);
        const uint32_t item = g.ld32(entry);
        int32_t slot = 0;
        if (g.ld32(menu + 0x36Cu) != 0)
        {
            slot = -1;
            for (int32_t k = 1; k < 6; ++k)
                if (g.ld32(menu + 0x36Cu + static_cast<uint32_t>(k) * 8u) == 0)
                {
                    slot = k;
                    break;
                }
        }
        const uint32_t at = static_cast<uint32_t>(slot) * 8u;
        ctx->f[12] = 35.0f;
        ctx->f[13] = asFloat(0x3FC5ABBFu);
        call(rdram, ctx, runtime, 0x1F1078u, {g.ld32(menu + 0x368u + at), item, menu + 0x368u});
        g.st32(menu + 0x36Cu + at, 1);
        g.st32(menu + 0x350u, static_cast<uint32_t>(slot));
        retVoid(ctx);
    };
    if (forward != 0)
    {
        uint32_t entry = fromHere != 0 ? found : g.ld32(found + 4u);
        setReg(ctx, 7, 3);
        if (entry == 0)
        {
            setReg(ctx, 5, 0);
            ret(ctx, 1);
            return;
        }
        for (uint32_t step = 3; step != 5; )
        {
            entry = g.ld32(entry + 4u);
            ++step;
            setReg(ctx, 7, step);
            if (entry == 0)
            {
                setReg(ctx, 5, 0);
                ret(ctx, 1);
                return;
            }
        }
        show(entry, 0);
        return;
    }
    uint32_t entry = fromHere != 0 ? found : g.ld32(found + 8u);
    setReg(ctx, 4, 1);
    if (entry == 0)
    {
        setReg(ctx, 5, 0);
        ret(ctx, found);
        return;
    }
    for (int32_t left = 1; ; --left)
    {
        entry = g.ld32(entry + 8u);
        if (left == 0)
        {
            if (entry == 0)
            {
                setReg(ctx, 4, 0);
                setReg(ctx, 5, 0);
                ret(ctx, found);
                return;
            }
            show(entry, 1);
            return;
        }
        if (entry == 0)
        {
            setReg(ctx, 4, static_cast<uint32_t>(left - 1));
            setReg(ctx, 5, 0);
            ret(ctx, found);
            return;
        }
    }
}
} // namespace fn_001bb8b0

// ===== 0x1BBAB0 ShowDetail_1BBAB0 (was 001bbab0_ShowDetail_1BBAB0.cpp) =====
// 0x1BBAB0 ShowDetail_1BBAB0(menu): clears the detail words +0x2F0..+0x304; with items (+0x324) it releases the old
// entry +0x398 (0x190338(*0x338B2C, it) and 0x2022E0), takes the selected item's entry 0x206D58(item, 0) into
// +0x398 and its details 0x18D538(*0x338B2C, entry): two text ids (0x1F3648 of its +0x4C and +0x58) to +0x2C8/
// +0x2CC and its words +0x70/+0x74/+0x78/+0x7C/+0x80/+0x9C to +0x2F0..+0x304 (+0x7C only for kind 5 in mode 1
// at *0x3384D8); without items +0x2C8/+0x2CC are cleared. Then 0x1BE4B0(menu).
#include "ps2x_decomp.h"
namespace fn_001bbab0 {
PS2X_DECOMP(0x1BBAB0, ShowDetail_1BBAB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t kMenus = 0x338B2Cu;
    for (uint32_t off = 0x300u; off >= 0x2F0u; off -= 4u)
        g.st32(menu + off, 0);
    g.st32(menu + 0x304u, 0);
    const int32_t items = static_cast<int32_t>(g.ld32(menu + 0x324u));
    setReg(ctx, 2, static_cast<uint32_t>(items));
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (items <= 0)
    {
        g.st32(menu + 0x2C8u, 0);
        g.st32(menu + 0x2CCu, 0);
        call(rdram, ctx, runtime, 0x1BE4B0u, {menu});
        retVoid(ctx);
        return;
    }
    const uint32_t old = g.ld32(menu + 0x398u);
    if (old != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(kMenus), old});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(menu + 0x398u)});
        g.st32(menu + 0x398u, 0);
    }
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != sel; ++i)
        {
            node = g.ld32(node + 4u);
            if (node == 0)
                break;
        }
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x206D58u, {g.ld32(node), 0});
    g.st32(menu + 0x398u, entry);
    const uint32_t info = call(rdram, ctx, runtime, 0x18D538u, {g.ld32(kMenus), entry});
    g.st32(menu + 0x2C8u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(info + 0x4Cu), 0}));
    g.st32(menu + 0x2CCu, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(info + 0x58u), 0}));
    g.st32(menu + 0x2F0u, g.ld32(info + 0x70u));
    g.st32(menu + 0x2F4u, g.ld32(info + 0x74u));
    g.st32(menu + 0x2F8u, g.ld32(info + 0x78u));
    const bool showCount = g.ld32(0x3384D8u) != 1u || g.ld32(info + 0x44u) == 5u;
    g.st32(menu + 0x2FCu, showCount ? g.ld32(info + 0x7Cu) : 0u);
    g.st32(menu + 0x300u, g.ld32(info + 0x80u));
    g.st32(menu + 0x304u, g.ld32(info + 0x9Cu));
    setReg(ctx, 2, g.ld32(info + 0x80u));
    setReg(ctx, 3, g.ld32(info + 0x9Cu));
    call(rdram, ctx, runtime, 0x1BE4B0u, {menu});
    retVoid(ctx);
}
} // namespace fn_001bbab0

// ===== 0x1BBC00 StepList_1BBC00 (was 001bbc00_StepList_1BBC00.cpp) =====
// 0x1BBC00 StepList_1BBC00(menu): clears *(+0x360) and copies the item count (*(+0x2DC)) to +0x324. With no items
// +0x32C = 1 (0 for a negative count) and 0x1BBAB0(menu). Otherwise, with the step counter +0x320 at 0 it redraws
// (0x1BB8B0 and 0x1BB6E0 with (menu, 1, 1)) from the first item; else it counts +0x320 down, walks that many items on
// (node +4 = next, stopping at the end), redraws with (menu, 0, 1) (0x1BB8B0 only while the counter is still 2 or
// more), then 0x1BBAB0(menu), puts the item's first word in the slot +0x308[+0x2AC] and clears +0x354.
#include "ps2x_decomp.h"
namespace fn_001bbc00 {
PS2X_DECOMP(0x1BBC00, StepList_1BBC00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    g.st32(g.ld32(menu + 0x360u), 0);
    const uint32_t list = g.ld32(menu + 0x2DCu);
    const int32_t count = static_cast<int32_t>(g.ld32(list));
    g.st32(menu + 0x324u, static_cast<uint32_t>(count));
    if (count <= 0)
    {
        g.st32(menu + 0x32Cu, count == 0 ? 1u : 0u);
        setReg(ctx, 2, count == 0 ? 1u : 0u);
        call(rdram, ctx, runtime, 0x1BBAB0u, {menu});
        retVoid(ctx);
        return;
    }
    const int32_t step = static_cast<int32_t>(g.ld32(menu + 0x320u));
    uint32_t item = g.ld32(list + 4u);
    const uint32_t slots = menu + 0x308u;
    if (step == 0)
    {
        call(rdram, ctx, runtime, 0x1BB8B0u, {menu, 1, 1});
        call(rdram, ctx, runtime, 0x1BB6E0u, {menu, 1, 1});
    }
    else
    {
        const int32_t left = step - 1;
        g.st32(menu + 0x320u, static_cast<uint32_t>(left));
        if (item != 0 && left != 0)
        {
            item = g.ld32(item + 4u);
            int32_t n = 0;
            for (;;)
            {
                ++n;
                if (item == 0 || n == left)
                    break;
                item = g.ld32(item + 4u);
            }
        }
        if (static_cast<int32_t>(g.ld32(menu + 0x320u)) >= 2)
            call(rdram, ctx, runtime, 0x1BB8B0u, {menu, 0, 1});
        call(rdram, ctx, runtime, 0x1BB6E0u, {menu, 0, 1});
    }
    call(rdram, ctx, runtime, 0x1BBAB0u, {menu});
    const uint32_t sel = g.ld32(menu + 0x2ACu);
    const uint32_t first = g.ld32(item);
    setReg(ctx, 3, first);
    setReg(ctx, 2, slots + (sel << 2));
    g.st32(slots + (sel << 2), first);
    g.st32(menu + 0x354u, 0);
    retVoid(ctx);
}
} // namespace fn_001bbc00

// ===== 0x1BBD18 UseItem_1BBD18 (was 001bbd18_UseItem_1BBD18.cpp) =====
// 0x1BBD18 UseItem_1BBD18(menu): takes the selected item (+0x320 along the list +0x2DC; read from address 0 when
// there is none, as the game does), its entry 0x206DE0(item, 0), and asks 0x18F138(*0x338B2C, &item) whether it
// can be used. No: the handle *0x6B43C0 goes through 0x1FF460 (unless the global *0x701A70 or empty), the menu's
// box +0x280 shows message *0x339318 (method +0xB8/+0xBC) and +0x328 = 1. Yes: item kind (+0x50) 0 =
// 0x1AFB78(*0x339168, 1, 1); kind 1 with +0x54 = 2 releases the handle *0x6B4470 the same way. When the item word
// came back 0, 0x1BBC00(menu, entry); then the entry is freed (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001bbd18 {
PS2X_DECOMP(0x1BBD18, UseItem_1BBD18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0x70);
    g.st64(f.at(0x20u), reg64(ctx, 31)); // the prologue's saves, which 0x18F138 and 0x1FF460 see next to the item
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x60u, 0x50u, 0x40u, 0x30u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
    }
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        uint32_t i = 0;
        while (i != sel)
        {
            node = g.ld32(node + 4u);
            ++i;
            if (node == 0)
                break;
        }
        setReg(ctx, 3, i);
    }
    else
        setReg(ctx, 3, 0);
    const uint32_t item = g.ld32(node);
    const uint32_t itemAt = f.at(0x10u);
    g.st32(itemAt, item);
    const uint32_t entry = call(rdram, ctx, runtime, 0x206DE0u, {item, 0});
    const uint32_t used = g.ld32(itemAt);
    const uint32_t useKind = g.ld32(used + 0x54u);
    const uint32_t kind = g.ld32(used + 0x50u);
    auto release = [&](uint32_t handleAt)
    {
        const uint32_t h = g.ld32(handleAt);
        setReg(ctx, 5, h);
        if (h == g.ld32(0x701A70u) || g.ld32(h) == 0)
            return;
        g.st32(f.at(0), h);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    if (call(rdram, ctx, runtime, 0x18F138u, {g.ld32(0x338B2Cu), itemAt}) == 0)
    {
        release(0x6B43C0u);
        const uint32_t box = g.ld32(menu + 0x280u);
        const uint32_t vt = g.ld32(box + 0x258u);
        const uint32_t fn = g.ld32(vt + 0xBCu);
        call(rdram, ctx, runtime, fn, {box + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xB8u))), g.ld32(0x339318u), fn, box});
        g.st32(menu + 0x328u, 1);
    }
    else if (kind == 0)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1, 1});
    }
    else if (kind == 1 && useKind == 2)
    {
        release(0x6B4470u);
    }
    if (g.ld32(itemAt) == 0)
        call(rdram, ctx, runtime, 0x1BBC00u, {menu, entry});
    if (entry == 0)
    {
        if (g.ld32(itemAt) != 0)
            ret(ctx, g.ld32(itemAt));
        else
            retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x2022E0u, {entry});
    retVoid(ctx);
}
} // namespace fn_001bbd18

// ===== 0x1BBEC0 Open_1BBEC0 (was 001bbec0_Open_1BBEC0.cpp) =====
// 0x1BBEC0 Open_1BBEC0(obj): sound *0x6B43B8 plays (0x1FF460 on {sound, 0}) unless it is the current one (*0x701A70)
// or its first word is 0; w = 0x1B2650(obj+0x44, 0x69D5B8) gets method 0xCC (vtable at +0x258) with the first word
// of entry +0x320 in the list at obj+0x2DC (next at +4), or the word at 0 when there is no such entry; then
// 0x1AE9B0(obj, 8, 1.0f).
#include "ps2x_decomp.h"
namespace fn_001bbec0 {
PS2X_DECOMP(0x1BBEC0, Open_1BBEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t q[2];
    std::memcpy(q, &ctx->r[16], 16);
    g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to {sound, 0}
    g.st64(f.at(0x28u), q[1]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t sound = g.ld32(0x6B43B8u);
    setReg(ctx, 5, sound);
    setReg(ctx, 2, g.ld32(0x701A70u));
    setReg(ctx, 3, 0x700000u);
    if (sound != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    const uint32_t w = call(rdram, ctx, runtime, 0x1B2650u, {g.ld32(obj + 0x44u), 0x69D5B8u});
    const uint32_t vt = g.ld32(w + 0x258u);
    const uint32_t self = w + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xC8u))));
    uint32_t node = g.ld32(g.ld32(obj + 0x2DCu) + 4u);
    uint32_t index = 0;
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xC8u)))));
    if (node != 0)
    {
        const uint32_t want = g.ld32(obj + 0x320u);
        setReg(ctx, 3, want);
        while (index != want)
        {
            node = g.ld32(node + 4u);
            ++index;
            if (node == 0)
                break;
        }
    }
    setReg(ctx, 6, index);
    setReg(ctx, 7, vt + 0xC8u);
    const uint32_t fn = g.ld32(vt + 0xCCu);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {self, g.ld32(node)});
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x1AE9B0u, {obj, 8});
    retVoid(ctx);
}
} // namespace fn_001bbec0

// ===== 0x1BBF88 Confirm_1BBF88 (was 001bbf88_Confirm_1BBF88.cpp) =====
// 0x1BBF88 Confirm_1BBF88(menu): takes the selected item (+0x320 into the list *(+0x2DC), node +0 = item, +4 = next),
// gets its entry 0x206DE0(item, 0) and asks 0x18F840(*0x338B2C, &item); plays the sound 0x6B4468 when that agrees,
// else 0x6B43C0, through 0x1FF460({sound, 0}) unless it is the one already playing (*0x701A70) or empty. Then
// 0x1BBC00(menu, entry) and the entry is freed (0x2022E0) when there is one.
#include "ps2x_decomp.h"
namespace fn_001bbf88 {
PS2X_DECOMP(0x1BBF88, Confirm_1BBF88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0x70);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x60u), q[0]); // the prologue's saves, which the callees see next to the item and the request
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), q[4]);
        g.st64(f.at(0x48u), q[5]);
        g.st64(f.at(0x30u), q[6]);
        g.st64(f.at(0x38u), q[7]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != sel; ++i)
        {
            node = g.ld32(node + 4u);
            if (node == 0)
                break;
        }
    }
    const uint32_t item = g.ld32(node);
    const uint32_t pick = f.at(0x10u);
    g.st32(pick, item);
    const uint32_t entry = call(rdram, ctx, runtime, 0x206DE0u, {item, 0});
    const uint32_t sound = g.ld32(call(rdram, ctx, runtime, 0x18F840u, {g.ld32(0x338B2Cu), pick}) != 0 ? 0x6B4468u : 0x6B43C0u);
    const uint32_t playing = g.ld32(0x701A70u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 3, playing);
    if (sound != playing && g.ld32(sound) != 0)
    {
        g.st32(f.at(0), sound);
        g.st32(f.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    }
    call(rdram, ctx, runtime, 0x1BBC00u, {menu, entry});
    if (entry != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {entry});
    retVoid(ctx);
}
} // namespace fn_001bbf88

// ===== 0x1BC0A8 Choose_1BC0A8 (was 001bc0a8_Choose_1BC0A8.cpp) =====
// 0x1BC0A8 Choose_1BC0A8(menu): for the selected item (+0x320 into the list *(+0x2DC), node +0 = item, +4 = next):
// kind 5/14 (+0x50/+0x54) toggles through 0x191148(*0x338B2C, item) and 0x1911B0(*0x338B2C, item, it), others are
// picked with 0x18F520(*0x338B2C, item) (on: the item was already the current one, +0x6C). When that works it plays
// 0x6B4458 (on) or 0x6B4460 (off) through 0x1FF460({sound, 0}) unless it is already playing (*0x701A70) or empty.
#include "ps2x_decomp.h"
namespace fn_001bc0a8 {
PS2X_DECOMP(0x1BC0A8, Choose_1BC0A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t kMenus = 0x338B2Cu;
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != sel; ++i)
        {
            node = g.ld32(node + 4u);
            if (node == 0)
                break;
        }
    }
    const uint32_t item = g.ld32(node);
    uint32_t on, done;
    if (g.ld32(item + 0x50u) == 5u && g.ld32(item + 0x54u) == 0xEu)
    {
        on = call(rdram, ctx, runtime, 0x191148u, {g.ld32(kMenus), item});
        done = call(rdram, ctx, runtime, 0x1911B0u, {g.ld32(kMenus), item, on});
    }
    else
    {
        const uint32_t m = g.ld32(kMenus);
        on = g.ld32(m + 0x6Cu) == item ? 1u : 0u;
        done = call(rdram, ctx, runtime, 0x18F520u, {m, item});
    }
    if (done == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t sound = g.ld32(on != 0 ? 0x6B4458u : 0x6B4460u), playing = g.ld32(0x701A70u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 3, playing);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    if (sound != playing)
    {
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001bc0a8

// ===== 0x1BC1E0 PlaySelect_1BC1E0 (was 001bc1e0_PlaySelect_1BC1E0.cpp) =====
// 0x1BC1E0 PlaySelect_1BC1E0(menu): the selected item (+0x320 into the list *(+0x2DC), node +0 = item, +4 = next)
// is checked with 0x18FAE8(*0x338B2C, item); for kind +0x54 12 or 13 (with or without +0x68) it plays the sound
// 0x6B4478/0x6B4480/0x6B4448/0x6B4450 through 0x1FF460({sound, 0}) unless it is the one already playing (*0x701A70)
// or empty.
#include "ps2x_decomp.h"
namespace fn_001bc1e0 {
PS2X_DECOMP(0x1BC1E0, PlaySelect_1BC1E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0x40);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != sel; ++i)
        {
            node = g.ld32(node + 4u);
            if (node == 0)
                break;
        }
    }
    const uint32_t item = g.ld32(node);
    const uint32_t big = g.ld32(item + 0x68u);
    if (call(rdram, ctx, runtime, 0x18FAE8u, {g.ld32(0x338B2Cu), item}) == 0)
    {
        setReg(ctx, 2, 0xCu);
        retVoid(ctx);
        return;
    }
    const uint32_t kind = g.ld32(item + 0x54u);
    uint32_t sound;
    if (kind == 0xCu)
        sound = g.ld32(big != 0 ? 0x6B4480u : 0x6B4478u);
    else if (kind == 0xDu)
        sound = g.ld32(big != 0 ? 0x6B4450u : 0x6B4448u);
    else
    {
        setReg(ctx, 2, 0xDu);
        retVoid(ctx);
        return;
    }
    const uint32_t playing = g.ld32(0x701A70u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 3, playing);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    if (sound == playing)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(sound));
    if (g.ld32(sound) == 0)
    {
        setReg(ctx, 4, f.at(0));
        retVoid(ctx);
        return;
    }
    g.st32(f.at(0), sound);
    g.st32(f.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
    retVoid(ctx);
}
} // namespace fn_001bc1e0

// ===== 0x1BC300 Advance_1BC300 (was 001bc300_Advance_1BC300.cpp) =====
// 0x1BC300 Advance_1BC300(obj): while +0x320 < +0x324 - 1: 0x1BE978(+0x35C, 1), 0x40 bytes at (+0x44)+0xF8 cleared,
// sound *0x6B43E8 plays and 0x1BB8B0(obj, 1, 0); otherwise only sound *0x6B43F0 plays. A sound plays (0x1FF460 on
// {sound, 0}) unless it is the current one (*0x701A70) or its first word is 0.
#include "ps2x_decomp.h"
namespace fn_001bc300 {
PS2X_DECOMP(0x1BC300, Advance_1BC300, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t q[2];
    std::memcpy(q, &ctx->r[16], 16);
    g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to {sound, 0}
    g.st64(f.at(0x28u), q[1]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    if (static_cast<int32_t>(g.ld32(obj + 0x320u)) < static_cast<int32_t>(g.ld32(obj + 0x324u) - 1u))
    {
        call(rdram, ctx, runtime, 0x1BE978u, {g.ld32(obj + 0x35Cu), 1});
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44u) + 0xF8u, 0, 0x40u});
        const uint32_t sound = g.ld32(0x6B43E8u);
        setReg(ctx, 3, sound);
        setReg(ctx, 2, g.ld32(0x701A70u));
        if (sound != g.ld32(0x701A70u))
        {
            setReg(ctx, 2, g.ld32(sound));
            if (g.ld32(sound) != 0)
            {
                g.st32(f.at(0), sound);
                g.st32(f.at(4u), 0);
                call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
            }
        }
        call(rdram, ctx, runtime, 0x1BB8B0u, {obj, 1, 0});
        retVoid(ctx);
        return;
    }
    const uint32_t sound = g.ld32(0x6B43F0u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    setReg(ctx, 3, g.ld32(0x701A70u));
    if (sound != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001bc300

// ===== 0x1BC3D0 Leave_1BC3D0 (was 001bc3d0_Leave_1BC3D0.cpp) =====
// 0x1BC3D0 Leave_1BC3D0(obj): with +0x320 > 0: 0x1BE978(+0x35C, 0), 0x40 bytes at (+0x44)+0xF8 cleared, sound
// *0x6B43E8 plays and 0x1BB8B0(obj, 0, 0); otherwise only sound *0x6B43F0 plays. A sound plays (0x1FF460 on {sound,
// 0}) unless it is the current one (*0x701A70) or its first word is 0.
#include "ps2x_decomp.h"
namespace fn_001bc3d0 {
PS2X_DECOMP(0x1BC3D0, Leave_1BC3D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t q[2];
    std::memcpy(q, &ctx->r[16], 16);
    g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to {sound, 0}
    g.st64(f.at(0x28u), q[1]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    auto play = [&](uint32_t sound)
    {
        if (sound == g.ld32(0x701A70u))
            return;
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) == 0)
            return;
        g.st32(f.at(0), sound);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    if (static_cast<int32_t>(g.ld32(obj + 0x320u)) > 0)
    {
        call(rdram, ctx, runtime, 0x1BE978u, {g.ld32(obj + 0x35Cu), 0});
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44u) + 0xF8u, 0, 0x40u});
        setReg(ctx, 4, obj);
        play(g.ld32(0x6B43E8u));
        call(rdram, ctx, runtime, 0x1BB8B0u, {obj, 0, 0});
    }
    else
    {
        setReg(ctx, 2, 0x6B0000u);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, g.ld32(0x6B43F0u));
        play(g.ld32(0x6B43F0u));
    }
    retVoid(ctx);
}
} // namespace fn_001bc3d0

// ===== 0x1BC490 OpenChoiceMenu_1BC490 (was 001bc490_OpenChoiceMenu_1BC490.cpp) =====
// 0x1BC490 OpenChoiceMenu_1BC490(menu, player, labels, owner): first releases the current entry at *0x6B43B8
// (0x1FF460) when it is not the one at *0x701A70 and is in use. Marks the four choice states +0x1C..+0x28 as 6
// (hidden), clears and then copies the five label words to +0x8. With no label at all it returns 0. Otherwise it
// looks up +0x5C (0x18F650, when the third label is set), +0x60 (0x191148 when the fourth label is set and the
// player's +0x54 is 14, else whether the player is the one at *0x338B2C + 0x6C) and +0x64 (the player's +0x68,
// when the fifth label is set), stores the owner at +0x38, sets +0x0 = 1 and +0x2C = 0, and sets +0x4 when the
// check at *0x7310B0 fails and both 0x338474 and 0x338478 are 0. The states of the shown choices are then the
// numbers of the labels that are set (count at +0x30), +0x68 gets the owner's text window (0x216EA0), +0x3C..+0x58
// get the eight strings from 0x3392F8 (0x1F3648), +0x34 gets 0x1BE5A0's width, and it returns 1.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001bc490 {
PS2X_DECOMP(0x1BC490, OpenChoiceMenu_1BC490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), player = arg(ctx, 1), labels = arg(ctx, 2), owner = arg(ctx, 3);
    Frame f(ctx, 0x70);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t slots[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t current = g.ld32(0x6B43B8u);
    setReg(ctx, 8, current); // t0 keeps the entry
    if (current != g.ld32(0x701A70u) && g.ld32(current) != 0)
    {
        const uint32_t handle = f.at(0);
        g.st32(handle, current);
        g.st32(handle + 4u, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {handle});
    }
    g.st32(menu + 0x1Cu, 6);
    g.st32(menu + 0x28u, 6);
    g.st32(menu + 0x24u, 6);
    g.st32(menu + 0x20u, 6);
    const uint32_t shown = menu + 0x8u;
    call(rdram, ctx, runtime, 0x3124F4u, {shown, 0, 0x14u});
    for (uint32_t k = 0; k < 5; ++k)
        g.st32(shown + k * 4u, g.ld32(labels + k * 4u));
    setReg(ctx, 6, labels + 0x14u); // a2 keeps the copy loop's source pointer
    const uint32_t third = g.ld32(menu + 0x10u);
    if (g.ld32(menu + 0x8u) == 0 && g.ld32(menu + 0xCu) == 0 && third == 0 && g.ld32(menu + 0x14u) == 0 &&
        g.ld32(menu + 0x18u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (third != 0)
        g.st32(menu + 0x5Cu, call(rdram, ctx, runtime, 0x18F650u, {g.ld32(0x338B2Cu), player}));
    if (g.ld32(menu + 0x14u) != 0)
    {
        if (g.ld32(player + 0x54u) == 0xEu)
            g.st32(menu + 0x60u, call(rdram, ctx, runtime, 0x191148u, {g.ld32(0x338B2Cu), player}));
        else
            g.st32(menu + 0x60u, g.ld32(g.ld32(0x338B2Cu) + 0x6Cu) == player ? 1u : 0u);
    }
    if (g.ld32(menu + 0x18u) != 0)
        g.st32(menu + 0x64u, g.ld32(player + 0x68u));
    g.st32(menu + 0x38u, owner);
    g.st32(menu + 0x0u, 1);
    g.st32(menu + 0x2Cu, 0);
    if (call(rdram, ctx, runtime, g.ld32(0x7310B0u), {player, g.ld32(0x33932Cu)}) != 0)
        g.st32(menu + 0x4u, 0);
    else
        g.st32(menu + 0x4u, g.ld32(0x338474u) == 0 && g.ld32(0x338478u) == 0 ? 1u : 0u);
    uint32_t count = 0;
    for (uint32_t i = 0; i < 5; ++i)
        if (g.ld32(shown + i * 4u) != 0)
            g.st32(menu + 0x1Cu + 4u * count++, i);
    g.st32(menu + 0x30u, count);
    setReg(ctx, 5, 5); // a1 / a2 keep the loop's counters
    setReg(ctx, 6, count);
    g.st32(menu + 0x68u, call(rdram, ctx, runtime, 0x216EA0u, {g.ld32(g.ld32(g.ld32(menu + 0x38u) + 0x44u) + 0x144u)}));
    for (uint32_t k = 0; k < 8; ++k)
        g.st32(menu + 0x3Cu + k * 4u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x3392F8u + k * 4u), 0}));
    call(rdram, ctx, runtime, 0x1BE5A0u, {menu});
    g.stf(menu + 0x34u, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_001bc490

// ===== 0x1BC758 DrawChoiceLabels_1BC758 (was 001bc758_DrawChoiceLabels_1BC758.cpp) =====
// 0x1BC758 DrawChoiceLabels_1BC758(menu): when the menu has a text window (+0x68) it draws its four choices.
// Choice i is placed at the position stored at 0x69D798 moved down by i * 15 (0x1B37C0 turns it into screen
// space, 0x1B22E8 says whether to keep x or move it 20 left) and is skipped while its state (+0x1C + i*4) is 6.
// State 4 draws +0x54 or +0x50 (by +0x64), state 3 draws +0x58 or +0x48 (by +0x60), any other state draws the
// string listed at +0x3C + state*4. The colour comes from 0x69D7A0.. (the highlighted choice +0x2C gets the
// first colour of each pair); a state 4 choice is drawn with alpha 0x40 when +0x4 is set. Text goes out
// through 0x2172B0 at size 12.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bc758 {
PS2X_DECOMP(0x1BC758, DrawChoiceLabels_1BC758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0xD0);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t slots[8] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x30u), reg64(ctx, 31));
        g.stf(f.at(0xC0u), ctx->f[20]);
    }
    if (g.ld32(menu + 0x68u) != 0)
    {
        const uint32_t pos = f.at(0), colour = f.at(0x10u), packed = f.at(0x20u);
        for (uint32_t i = 0; i < 4; ++i)
        {
            const float step = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(i)), 15.0f);
            g.st64(pos, g.ld64(0x69D798u));
            g.stf(pos + 4u, FPU_ADD_S(g.ldf(pos + 4u), step));
            const uint64_t xy = g.ld64(pos);
            g.st64(packed, xy);
            setReg64(ctx, 4, xy);
            setReg(ctx, 5, 0x69D798u);
            setReg64(ctx, 6, xy);
            call(rdram, ctx, runtime, 0x1B37C0u, {});
            const uint64_t screen = reg64(ctx, 2);
            g.st32(colour, static_cast<uint32_t>(screen));
            g.st32(colour + 4u, static_cast<uint32_t>(screen >> 32));
            ctx->f[20] = g.ldf(pos);
            const uint32_t keepX = call(rdram, ctx, runtime, 0x1B22E8u, {});
            ctx->f[0] = FPU_SUB_S(ctx->f[20], keepX != 0 ? 0.0f : 20.0f); // f0 keeps it when the choice is skipped
            g.stf(pos, ctx->f[0]);
            const uint32_t stateAddr = menu + 0x1Cu + i * 4u;
            if (g.ld32(stateAddr) == 6)
                continue;
            const uint32_t state = g.ld32(stateAddr);
            const bool lit = g.ld32(menu + 0x2Cu) == i;
            ctx->f[12] = 12.0f;
            if (state == 4)
            {
                const uint32_t text = g.ld32(menu + 0x64u) != 0 ? g.ld32(menu + 0x54u) : g.ld32(menu + 0x50u);
                const uint32_t from = lit ? 0x69D7A0u : 0x69D7A8u;
                g.st32(colour, g.ld32(from));
                if (g.ld32(menu + 0x4u) != 0)
                    g.st8(colour + 3u, 0x40u);
                call(rdram, ctx, runtime, 0x2172B0u, {g.ld32(menu + 0x68u), text, pos, colour});
            }
            else if (state == 3)
            {
                const uint32_t text = g.ld32(menu + 0x60u) != 0 ? g.ld32(menu + 0x58u) : g.ld32(menu + 0x48u);
                const uint32_t from = lit ? 0x69D7C0u : 0x69D7C8u;
                const uint32_t c = g.ld32(from);
                g.st32(colour, c);
                setReg(ctx, 10, c); // t2 keeps the copied colour
                call(rdram, ctx, runtime, 0x2172B0u, {g.ld32(menu + 0x68u), text, pos, colour});
            }
            else
            {
                const uint32_t from = state == 2 ? (lit ? 0x69D7B0u : 0x69D7B8u) : (lit ? 0x69D7A0u : 0x69D7A8u);
                const uint32_t window = g.ld32(menu + 0x68u);
                const uint32_t c = g.ld32(from);
                g.st32(colour, c);
                setReg(ctx, 10, c);
                const uint32_t text = g.ld32(menu + 0x3Cu + g.ld32(stateAddr) * 4u);
                call(rdram, ctx, runtime, 0x2172B0u, {window, text, pos, colour});
            }
        }
    }
    setReg(ctx, 2, 0); // the last loop test leaves v0 = 0
    retVoid(ctx);
}
} // namespace fn_001bc758

// ===== 0x1BCA28 CountDown2C_1FF460 (was 001bca28_CountDown2C_1FF460.cpp) =====
// 0x1BCA28 CountDown2C_1FF460(obj): the counter at obj+0x2C goes down by 1; when it drops below 0 it is set to 0 and
// the handle at 0x6B43B0 is used, otherwise the one at 0x6B4390: unless the handle is the word at 0x701A70 or its
// first word is 0, 0x1FF460(&{handle, 0}) (the pair on the stack: 0x20-byte frame, return address at +0x10). v0 is
// left as 0x6B0000 or 0 when nothing is called, as in the game.
#include "ps2x_decomp.h"
namespace fn_001bca28 {
PS2X_DECOMP(0x1BCA28, CountDown2C_1FF460, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x2Cu)) - 1;
    g.st32(obj + 0x2Cu, static_cast<uint32_t>(count));
    uint32_t handleAt = 0x6B4390u;
    if (count < 0)
    {
        g.st32(obj + 0x2Cu, 0);
        handleAt = 0x6B43B0u;
    }
    const uint32_t h = g.ld32(handleAt);
    setReg(ctx, 5, h);
    setReg(ctx, 4, 0x700000u);
    if (h == g.ld32(0x701A70u))
    {
        ret(ctx, 0x6B0000u);
        return;
    }
    setReg(ctx, 4, f.at(0));
    if (g.ld32(h) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0), h);
    g.st32(f.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
} // namespace fn_001bca28

// ===== 0x1BCAB8 NextStep_1BCAB8 (was 001bcab8_NextStep_1BCAB8.cpp) =====
// 0x1BCAB8 NextStep_1BCAB8(obj): the step index at +0x2C moves on; when the new step's kind (words at +0x20) is 6, or
// 4 while +4 is set, the index goes back and the sound *0x6B43B0 plays, otherwise *0x6B4398 plays. A sound plays
// (0x1FF460 on {sound, 0}) unless it is the current one (*0x701A70) or its first word is 0.
#include "ps2x_decomp.h"
namespace fn_001bcab8 {
PS2X_DECOMP(0x1BCAB8, NextStep_1BCAB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's save, which 0x1FF460 sees next to {sound, 0}
    const uint32_t old = g.ld32(obj + 0x2Cu);
    const uint32_t step = old + 1u;
    g.st32(obj + 0x2Cu, step);
    const uint32_t kind = g.ld32(obj + (step << 2) + 0x1Cu);
    uint32_t sound;
    if (kind == 6 || (kind == 4 && g.ld32(obj + 4u) != 0))
    {
        g.st32(obj + 0x2Cu, old);
        sound = g.ld32(0x6B43B0u);
    }
    else
        sound = g.ld32(0x6B4398u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    setReg(ctx, 6, old);
    setReg(ctx, 3, g.ld32(0x701A70u));
    if (sound != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001bcab8

// ===== 0x1BCB70 DrawLabelRow_1BCB70 (was 001bcb70_DrawLabelRow_1BCB70.cpp) =====
// 0x1BCB70 DrawLabelRow(boxes, view, ids, table, on, node, mode, grey, top, above, topName): draws a row of up to five
// menu labels around the current node with DrawLabelPair_1BD470 (scale 1 / view+0x80). Nothing when on is 0. A label
// is highlighted when its node's item (+0x54 == 14: IsTarget1B88 0x191148 in [0x338B2C]) is the target, else when it
// is [0x338B2C]+0x6C. With [mode] == 1 only the centre label (row 2, the name of ids[2]) is drawn. Otherwise, when top
// is set, the top label (topName, from the table) is drawn first for the node two back (above) or two ahead (row 4)
// of the current one; then the two nodes back (+8 chain, rows 1 and 0) and the two ahead (+4 chain, rows 3 and 4) are
// drawn (row 4 before 3) with the names of ids[row] (table entries of 8 bytes, name at +8), and the centre last.
// Returns what the last DrawLabelPair returned (v0 as it was, f0 = 1, when on is 0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001bcb70 {
PS2X_DECOMP(0x1BCB70, DrawLabelRow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t boxes = arg(ctx, 0), view = arg(ctx, 1), on = arg(ctx, 4), node = arg(ctx, 5);
    const uint32_t modeAt = arg(ctx, 6), grey = arg(ctx, 7);
    const uint32_t callerSp = static_cast<uint32_t>(reg64(ctx, 29));
    const uint32_t top = g.ld32(callerSp), above = g.ld32(callerSp + 8u), topName = g.ld32(callerSp + 0x10u);
    const Frame frame(ctx, 0x100);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{16, 0xE0}, {21, 0x90}, {22, 0x80}, {23, 0x70}, {17, 0xD0},
                              {18, 0xC0}, {19, 0xB0}, {20, 0xA0}, {30, 0x60}, {31, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xF0u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xF0u));
        retVoid(ctx); // v0 as the last call (or the caller) left it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kItem = 0x338B2Cu, kIsTarget = 0x191148u, kDraw = 0x1BD470u;
    g.st32(sp + 0x40u, arg(ctx, 2));
    g.st32(sp + 0x44u, arg(ctx, 3));
    ctx->f[0] = 1.0f;
    // PS2RECOMP-QUIRK: div.s (by a zero view+0x80) with host float rules
    const float scale = div_s(1.0f, g.ldf(view + 0x80u));
    if (on == 0)
        return finish();

    // IsTarget1B88 on the node's item
    const auto isTarget = [&](uint32_t cur) {
        setReg(ctx, 4, g.ld32(kItem));
        setReg(ctx, 5, cur);
        return callAt(kIsTarget);
    };
    const auto highlight = [&](uint32_t cur) { // t0: the call's answer, or 1 / 0 by the plain compare
        if (g.ld32(cur + 0x54u) == 0xEu)
            return isTarget(cur);
        return g.ld32(g.ld32(kItem) + 0x6Cu) == cur ? 1u : 0u;
    };
    const auto nameOf = [&](uint32_t id) { // the table entry's name, or 0
        const uint32_t e = g.ld32(id * 8u + g.ld32(sp + 0x44u));
        return e != 0 ? g.ld32(e + 8u) : 0u;
    };
    const auto draw = [&](uint32_t name, uint32_t row, uint32_t lit, uint32_t fromTable) {
        setReg(ctx, 4, boxes);
        setReg(ctx, 5, name);
        setReg(ctx, 6, row);
        setReg(ctx, 7, grey);
        setReg(ctx, 8, lit);
        setReg(ctx, 9, fromTable);
        ctx->f[12] = scale;
        callAt(kDraw);
    };

    setReg(ctx, 9, 1u);
    if (g.ld32(modeAt) == 1u) // the centre only
    {
        const uint32_t lit = highlight(g.ld32(node));
        draw(nameOf(g.ld32(g.ld32(sp + 0x40u) + 8u)), 2u, lit, 0u);
        return finish();
    }
    if (top != 0) // the top label, for the node two back or two ahead
    {
        const uint32_t chain = above != 0 ? 8u : 4u;
        const uint32_t far = g.ld32(g.ld32(g.ld32(node + chain) + chain) + chain);
        uint32_t lit = 0;
        if (far != 0)
            lit = highlight(g.ld32(far));
        draw(topName, above != 0 ? 0u : 4u, lit, 1u);
    }
    setReg(ctx, 4, sp);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x14u);
    callAt(0x3124F4u); // memset: the drawn flags sp+0..
    setReg(ctx, 4, sp + 0x20u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x14u);
    callAt(0x3124F4u); // and the highlights sp+0x20..
    // the chain at +8 (back) fills rows 1 then 0, the one at +4 (ahead) rows 3 then 4
    const auto walk = [&](uint32_t link, int32_t row, int32_t step, int32_t stop) {
        uint32_t at = g.ld32(node + link);
        if (at == 0)
            return;
        g.st32(sp + 4u * static_cast<uint32_t>(row), 1u);
        for (;;)
        {
            const uint32_t cur = g.ld32(at);
            if (g.ld32(cur + 0x54u) == 0xEu)
                g.st32(sp + 0x20u + 4u * static_cast<uint32_t>(row), isTarget(cur));
            else if (g.ld32(g.ld32(kItem) + 0x6Cu) == cur)
                g.st32(sp + 0x20u + 4u * static_cast<uint32_t>(row), 1u);
            at = g.ld32(at + link);
            row += step;
            if (at == 0 || row == stop)
                return;
            g.st32(sp + 4u * static_cast<uint32_t>(row), 1u);
        }
    };
    walk(8u, 1, -1, -1);
    for (uint32_t row = 0; row < 2u; ++row)
        if (g.ld32(sp + 4u * row) != 0)
        {
            const uint32_t name = nameOf(g.ld32(g.ld32(sp + 0x40u) + 4u * row));
            draw(name, row, g.ld32(sp + 0x20u + 4u * row), 0u);
            g.st32(sp + 4u * row, 0u);
            g.st32(sp + 0x20u + 4u * row, 0u);
        }
    walk(4u, 3, 1, 5);
    for (uint32_t row = 4; row >= 3u; --row)
        if (g.ld32(sp + 4u * row) != 0)
        {
            const uint32_t name = nameOf(g.ld32(g.ld32(sp + 0x40u) + 4u * row));
            draw(name, row, g.ld32(sp + 0x20u + 4u * row), 0u);
        }
    const uint32_t lit = highlight(g.ld32(node));
    draw(nameOf(g.ld32(g.ld32(sp + 0x40u) + 8u)), 2u, lit, 0u);
    return finish();
}
} // namespace fn_001bcb70

// ===== 0x1BCFD8 BlendLabelBoxes_1BCFD8 (was 001bcfd8_BlendLabelBoxes_1BCFD8.cpp) =====
// 0x1BCFD8 BlendLabelBoxes(boxes, f12 dt): moves the five label boxes of a menu between layouts. Each box is a row of
// 0x2C bytes (8 floats, then +0x20 the layout it comes from and +0x28 the one it goes to, -1 for none); each float is
// stepped by StepClampLerp 0x1B4078 (a0 = a stack word holding the time +0xE4, a1 = the float, f12 dt, f13 / f14
// +0xE8 / +0xEC, f15 / f16 the same float of the from / to layout in the 0x2C-byte table at 0x339330). +0xDC records
// whether the last float stepped still moves. When nothing moves the first 0xDC bytes are reset from the table's
// first layout. Either way the time +0xE4 moves on by dt. Returns +0xDC (f0 the new time).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001bcfd8 {
PS2X_DECOMP(0x1BCFD8, BlendLabelBoxes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t boxes = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{17, 0xA0}, {20, 0x70}, {19, 0x80}, {21, 0x60}, {22, 0x50},
                              {23, 0x40}, {30, 0x30}, {16, 0xB0}, {18, 0x90}, {31, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xC0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xC0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kLayouts = 0x339330u, kStep = 0x1B4078u;
    // madd rd = lo after (hi:lo) += x * y, with lo set to base first (mtlo), as the recompiler does it
    const auto madd = [&](uint32_t base, uint32_t x, uint32_t y) {
        ctx->lo = base;
        const uint64_t acc = static_cast<uint64_t>(static_cast<uint32_t>(ctx->hi)) << 32 | static_cast<uint32_t>(ctx->lo);
        const int64_t r = static_cast<int64_t>(acc) + static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(r));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(r) >> 32));
        return static_cast<uint32_t>(r);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    // the stack: +4 rows left, +8 / +0xC / +0x10 / +0x14 the row's floats 7 6 5 4, +0x18 the row's offset
    g.st32(sp + 8u, boxes + 0x1Cu);
    g.st32(sp + 0xCu, boxes + 0x18u);
    g.st32(sp + 0x10u, boxes + 0x14u);
    g.st32(sp + 0x14u, boxes + 0x10u);
    g.st32(sp + 0x18u, 0u);
    g.st32(sp + 4u, 4u);
    setReg(ctx, 4, boxes + 0x18u);
    setReg(ctx, 5, boxes + 0x14u);
    setReg(ctx, 6, boxes + 0x10u);
    setReg(ctx, 7, 4u);
    for (uint32_t row = boxes;; row += 0x2Cu)
    {
        const uint32_t off = g.ld32(sp + 0x18u);
        setReg(ctx, 8, off);
        const uint32_t toAt = boxes + 0x28u + off, fromAt = boxes + 0x20u + off;
        if (g.ld32(toAt) != 0xFFFFFFFFu)
        {
            for (uint32_t k = 0; k < 8u; ++k)
            {
                uint32_t fromEntry, toEntry;
                if (k == 0)
                {
                    toEntry = mult(g.ld32(toAt), 0x2Cu) + kLayouts;
                    fromEntry = mult(g.ld32(fromAt), 0x2Cu) + kLayouts;
                }
                else
                {
                    fromEntry = madd(kLayouts + 4u * k, g.ld32(fromAt), 0x2Cu);
                    toEntry = madd(kLayouts + 4u * k, g.ld32(toAt), 0x2Cu);
                }
                const uint32_t field = k < 4u ? row + 4u * k : g.ld32(sp + 0x14u - 4u * (k - 4u));
                g.stf(sp, g.ldf(boxes + 0xE4u));
                ctx->f[0] = g.ldf(boxes + 0xE4u);
                ctx->f[12] = dt;
                ctx->f[13] = g.ldf(boxes + 0xE8u);
                ctx->f[14] = g.ldf(boxes + 0xECu);
                ctx->f[15] = g.ldf(fromEntry);
                ctx->f[16] = g.ldf(toEntry);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, field);
                const uint32_t moving = callAt(kStep); // StepClampLerp
                if (k == 7u)
                    g.st32(boxes + 0xDCu, moving != 0 ? 1u : 0u);
            }
        }
        // the next row
        const uint32_t f7 = g.ld32(sp + 8u) + 0x2Cu, f6 = g.ld32(sp + 0xCu) + 0x2Cu, f5 = g.ld32(sp + 0x10u) + 0x2Cu;
        const uint32_t f4 = g.ld32(sp + 0x14u) + 0x2Cu, next = g.ld32(sp + 0x18u) + 0x2Cu, left = g.ld32(sp + 4u) - 1u;
        setReg(ctx, 6, f7);
        setReg(ctx, 7, f6);
        setReg(ctx, 8, f5);
        setReg(ctx, 4, next);
        setReg(ctx, 5, left);
        g.st32(sp + 8u, f7);
        g.st32(sp + 0xCu, f6);
        g.st32(sp + 0x10u, f5);
        g.st32(sp + 0x14u, f4);
        g.st32(sp + 0x18u, next);
        g.st32(sp + 4u, left);
        if (static_cast<int32_t>(left) < 0)
            break;
    }
    const uint32_t moving = g.ld32(boxes + 0xDCu);
    if (moving == 0) // settled: back to the first layout
        for (uint32_t k = 0; k < 0xDCu; k += 4u)
            g.st32(boxes + k, g.ld32(kLayouts + k));
    // PS2RECOMP-QUIRK: add.s with host float rules
    const float t = add_s(g.ldf(boxes + 0xE4u), dt);
    g.stf(boxes + 0xE4u, t);
    ctx->f[0] = t;
    return finish(moving);
}
} // namespace fn_001bcfd8

// ===== 0x1BD470 DrawLabelPair_1BD470 (was 001bd470_DrawLabelPair_1BD470.cpp) =====
// 0x1BD470 DrawLabelPair(boxes, second, row, grey, highlight, fromTable, f12 scale): draws the two parts of a menu
// label. Each part is sent with Submit_1B4010 (first the one at boxes+0xF0, then second) and drawn into a zeroed
// 0x100-byte command block by 0x1B38A8 and sent by CallHook730FF8_4 0x1B3FE0 (4). The colour starts as the 4 bytes at
// 0x69D5C8; grey copies its alpha byte into r, g and b. For the first part only, highlight sets the colour to
// 0xCD 0xB2 0x69 (grey) or 0xA3 0x8A 0x48. The rectangle (x y w h at +0 / +0x10) comes from the row's 0x2C-byte entry
// of the table at 0x339330 when fromTable is set, else from boxes; f16 is [0x730FE0], f17 the scale, f18 f19 0, and
// the stack words +0 / +8 1.0. Returns what the last hook returned.
#include "ps2x_decomp.h"
namespace fn_001bd470 {
PS2X_DECOMP(0x1BD470, DrawLabelPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t boxes = arg(ctx, 0), second = arg(ctx, 1), row = arg(ctx, 2), grey = arg(ctx, 3);
    const uint32_t highlight = arg(ctx, 4), fromTable = arg(ctx, 5);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x1E0);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{17, 0x1B0}, {18, 0x1A0}, {23, 0x150}, {21, 0x170}, {22, 0x160},
                              {30, 0x140}, {16, 0x1C0}, {19, 0x190}, {20, 0x180}, {31, 0x130}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x1D0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0x1D0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kColour = 0x69D5C8u, kTable = 0x339330u;
    const uint32_t block = sp + 0x20u;
    const auto colour = [&](uint32_t at) { // the colour, grey: alpha into r g b
        for (uint32_t k = 0; k < 4u; ++k)
            g.st8(at + k, g.ld8(kColour + k));
        if (grey != 0)
        {
            const uint8_t a = g.ld8(at + 3u);
            g.st8(at, a);
            g.st8(at + 2u, a);
            g.st8(at + 1u, a);
        }
    };
    // one part: the rectangle at +off of the row's entry, drawn and sent
    const auto draw = [&](uint32_t off, uint32_t colourAt) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(row)) * 0x2C;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        const uint32_t rect = (fromTable != 0 ? kTable : boxes) + static_cast<uint32_t>(p);
        if (off != 0)
            setReg(ctx, 7, rect);
        ctx->f[16] = g.ldf(0x730FC8u + 0x18u);
        ctx->f[17] = scale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        ctx->f[12] = g.ldf(rect + off);
        ctx->f[13] = g.ldf(rect + off + 4u);
        ctx->f[14] = g.ldf(rect + off + 8u);
        ctx->f[15] = g.ldf(rect + off + 0xCu);
        ctx->f[0] = 1.0f;
        g.stf(sp + 8u, 1.0f);
        g.stf(sp, 1.0f);
        args({block, colourAt, 1u});
        callAt(0x1B38A8u);
        args({block, 4u});
        return callAt(0x1B3FE0u); // CallHook730FF8_4
    };

    setReg(ctx, 6, kColour);
    colour(sp + 0x10u);
    if (highlight != 0)
    {
        const uint8_t rgb[2][3] = {{0xA3, 0x8A, 0x48}, {0xCD, 0xB2, 0x69}};
        for (uint32_t k = 0; k < 3u; ++k)
            g.st8(sp + 0x10u + k, rgb[grey != 0][k]);
    }
    args({g.ld32(boxes + 0xF0u)});
    callAt(0x1B4010u); // Submit_1B4010
    args({block, 0u, 0x100u});
    callAt(0x3124F4u); // memset
    if (fromTable != 0)
        setReg(ctx, 7, 0x730000u); // a3 before the rectangle
    draw(0u, sp + 0x10u);
    setReg(ctx, 5, kColour);
    colour(sp + 0x120u);
    args({second});
    callAt(0x1B4010u);
    return finish(draw(0x10u, sp + 0x120u));
}
} // namespace fn_001bd470

// ===== 0x1BD758 Clear_1BD758 (was 001bd758_Clear_1BD758.cpp) =====
// 0x1BD758 Clear_1BD758(obj): the list at obj+0x1C {count, head, tail} (node: +0 next, +4 prev) gives up and frees
// (0x2022E0) each node from the head; nodes still linked after that are unlinked without freeing; then +0x10 = 0.
#include "ps2x_decomp.h"
namespace fn_001bd758 {
PS2X_DECOMP(0x1BD758, Clear_1BD758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t list = obj + 0x1Cu;
    auto unlink = [&](uint32_t node)
    {
        if (g.ld32(node + 4u) != 0)
            g.st32(g.ld32(node + 4u), g.ld32(node));
        else
            g.st32(list + 4u, g.ld32(node));
        if (g.ld32(node) == 0)
            g.st32(list + 8u, g.ld32(node + 4u));
        else
            g.st32(g.ld32(node) + 4u, g.ld32(node + 4u));
        g.st32(list, g.ld32(list) - 1u);
    };
    uint32_t node = g.ld32(list + 4u);
    setReg(ctx, 5, list);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node);
        unlink(node);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        node = next;
    }
    setReg(ctx, 5, list);
    while (g.ld32(list + 4u) != 0)
        unlink(g.ld32(list + 4u));
    setReg(ctx, 2, 0);
    g.st32(obj + 0x10u, 0);
    retVoid(ctx);
}
} // namespace fn_001bd758

// ===== 0x1BD860 UpdateDust_1BD860 (was 001bd860_UpdateDust_1BD860.cpp) =====
// 0x1BD860 UpdateDust_1BD860(area, f12 dt, f13 low, f14 high): sets the wanted particle count +0x14 to
// ceil-ish 0x26C2C8((high - low) / 10) truncated (0 when high - low is under 0.01; +0x18 says which). Ages every
// particle of the list +0x1C (count +0x1C, head +0x20, tail +0x24; nodes +0 next, +4 previous, +0x14 life, +0x18
// age) by dt and unlinks and frees (0x2022E0) the ones whose age reached their life (+0x10 counts down). The
// spawn timer +0x30 runs up to +0x34 and then sets the ready flag +0x2C; while ready and under the wanted count it
// spawns one (0x1BDA20) and draws the next wait, (0x316030() % trunc(low)) / 1000. Returns that random value,
// else 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The game traps on trunc(low) == 0 (break 7); PS2Recomp goes on with the dividend as the remainder.
// PS2RECOMP-QUIRK: PS2Recomp's div by 0 leaves the dividend in HI and its break 7 does not stop the game; the PS2
// traps on the game's own divide-by-zero check.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bd860 {
PS2X_DECOMP(0x1BD860, UpdateDust_1BD860, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t area = arg(ctx, 0);
    const float dt = ctx->f[12], low = ctx->f[13];
    auto rem = [](int32_t a, int32_t b) { return b == 0 ? a : b == -1 ? 0 : a % b; };
    auto setBits = [&](int k, int32_t v) { std::memcpy(&ctx->f[k], &v, 4); };
    const float range = FPU_SUB_S(ctx->f[14], low);
    ctx->f[14] = range;
    ctx->f[0] = asFloat(0x3C23D70Au); // 0.01
    if (FPU_C_OLT_S(range, ctx->f[0]))
    {
        g.st32(area + 0x14u, 0);
        g.st32(area + 0x18u, 0);
    }
    else
    {
        ctx->f[12] = FPU_MUL_S(range, asFloat(0x3DCCCCCDu));
        call(rdram, ctx, runtime, 0x26C2C8u, {});
        const int32_t wanted = cvtWS(ctx->f[0]);
        setBits(1, wanted);
        g.st32(area + 0x14u, static_cast<uint32_t>(wanted));
        g.st32(area + 0x18u, 1);
    }
    const uint32_t list = area + 0x1Cu;
    if (g.ld32(list) != 0 && g.ld32(list + 4u) != 0)
    {
        uint32_t node = g.ld32(list + 4u);
        while (node != 0)
        {
            const uint32_t next = g.ld32(node);
            const float age = FPU_ADD_S(g.ldf(node + 0x18u), dt);
            ctx->f[0] = age;
            ctx->f[1] = g.ldf(node + 0x14u);
            g.stf(node + 0x18u, age);
            if (FPU_C_OLE_S(ctx->f[1], age))
            {
                const uint32_t prev = g.ld32(node + 4u);
                if (prev != 0)
                    g.st32(prev, next);
                else
                    g.st32(list + 4u, next);
                const uint32_t after = g.ld32(node);
                if (after == 0)
                    g.st32(list + 8u, g.ld32(node + 4u));
                else
                    g.st32(after + 4u, g.ld32(node + 4u));
                g.st32(list, g.ld32(list) - 1u);
                call(rdram, ctx, runtime, 0x2022E0u, {node});
                g.st32(area + 0x10u, g.ld32(area + 0x10u) - 1u);
            }
            node = next;
            setReg(ctx, 4, node);
        }
    }
    if (g.ld32(area + 0x2Cu) == 0)
    {
        const float timer = FPU_ADD_S(g.ldf(area + 0x30u), dt);
        ctx->f[0] = timer;
        ctx->f[1] = g.ldf(area + 0x34u);
        g.stf(area + 0x30u, timer);
        if (FPU_C_OLE_S(ctx->f[1], timer))
            g.st32(area + 0x2Cu, 1);
    }
    if (!(static_cast<int32_t>(g.ld32(area + 0x10u)) < static_cast<int32_t>(g.ld32(area + 0x14u))))
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1BDA20u, {area});
    g.st32(area + 0x2Cu, 0);
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}));
    const int32_t lowWhole = cvtWS(low);
    const int32_t wait = rem(r, lowWhole);
    setReg(ctx, 3, static_cast<uint32_t>(lowWhole));
    setReg(ctx, 4, static_cast<uint32_t>(wait));
    g.st32(area + 0x30u, 0);
    ctx->f[1] = asFloat(0x3A83126Fu); // 0.001
    ctx->f[0] = FPU_MUL_S(static_cast<float>(wait), ctx->f[1]);
    g.stf(area + 0x34u, ctx->f[0]);
    retVoid(ctx); // v0 keeps 0x316030's value
}
} // namespace fn_001bd860

// ===== 0x1BDA20 SpawnDust_1BDA20 (was 001bda20_SpawnDust_1BDA20.cpp) =====
// 0x1BDA20 SpawnDust_1BDA20(area): a new 0x1C-byte particle (0x2023C0) at a random x below the area's width (+8)
// and y below its height (+0xC), size 8..38 and speed 0.02..0.11 (all from 0x316030), set up by
// 0x1BEC10(area, &size, speed % 10) with f12 = x, is appended to the list +0x1C (count +0x1C, head +0x20, tail
// +0x24; nodes +0 next, +4 previous) and +0x10 counts up. Returns the new list count.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The game traps on a width or height of 0 (break 7); PS2Recomp goes on with the dividend as the remainder.
// PS2RECOMP-QUIRK: PS2Recomp's div by 0 leaves the dividend in HI and its break 7 does not stop the game; the PS2
// traps on the game's own divide-by-zero check.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bda20 {
PS2X_DECOMP(0x1BDA20, SpawnDust_1BDA20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t area = arg(ctx, 0);
    auto rem = [](int32_t a, int32_t b) { return b == 0 ? a : b == -1 ? 0 : a % b; };
    Frame f(ctx, 0x50);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1BEC10 sees next to the size
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
    }
    g.stf(f.at(0x40u), ctx->f[22]);
    g.stf(f.at(0x38u), ctx->f[21]);
    g.stf(f.at(0x30u), ctx->f[20]);
    int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}));
    const int32_t xi = rem(r, cvtWS(g.ldf(area + 8u)));
    const float x = static_cast<float>(xi);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {static_cast<uint32_t>(xi)}));
    const int32_t yi = rem(r, cvtWS(g.ldf(area + 0xCu)));
    const float y = static_cast<float>(yi);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {static_cast<uint32_t>(yi)}));
    const int32_t size = rem(r, 31) + 8;
    g.stf(f.at(0), static_cast<float>(size));
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {static_cast<uint32_t>(size)}));
    const int32_t tenth = rem(r, 10);
    const float speed = FPU_ADD_S(FPU_DIV_S(static_cast<float>(tenth), 100.0f), 0.02f);
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x1BEC10u, {area, f.at(0), static_cast<uint32_t>(tenth)});
    const uint32_t dust = call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2});
    ctx->f[0] = g.ldf(f.at(0));
    g.st32(dust, 0);
    g.st32(dust + 4u, 0);
    g.stf(dust + 8u, x);
    g.stf(dust + 0x10u, ctx->f[0]);
    g.stf(dust + 0xCu, y);
    g.stf(dust + 0x14u, speed);
    g.st32(dust + 0x18u, 0);
    const uint32_t list = area + 0x1Cu;
    g.st32(dust, 0);
    g.st32(dust + 4u, g.ld32(list + 8u));
    if (g.ld32(list + 8u) != 0)
        g.st32(g.ld32(list + 8u), dust);
    if (g.ld32(list + 4u) == 0)
        g.st32(list + 4u, dust);
    g.st32(list + 8u, dust);
    const uint32_t count = g.ld32(area + 0x1Cu) + 1u;
    g.st32(area + 0x1Cu, count);
    g.st32(area + 0x10u, g.ld32(area + 0x10u) + 1u);
    setReg(ctx, 3, g.ld32(area + 0x10u));
    ret(ctx, count);
}
} // namespace fn_001bda20

// ===== 0x1BDBA8 DrawSparkles_1BDBA8 (was 001bdba8_DrawSparkles_1BDBA8.cpp) =====
// 0x1BDBA8 DrawSparkles_1BDBA8(obj, camera): when +0x18 is set, binds the texture +0x40 (renderer 0x730FD8 +0x10:
// set(1, texture)) and draws each sparkle of the list +0x20 (next +0) as a 0.15-wide sprite at obj +0 / +4 plus the
// sparkle's +8 / +0xC with size +0x10, colour (0xB4, 0xB4, 0xB4, the alpha byte of 0x69D5D0) and the screen depth
// 1 / camera +0x80: 0x1B38A8(packet, colour, 1, ...) and 0x1B3FE0(packet, 4) on a 0x100-byte stack packet (cleared
// with 0x3124F4). The function list runs this entry on into the next functions; only this first function is
// written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bdba8 {
PS2X_DECOMP(0x1BDBA8, DrawSparkles_1BDBA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), camera = arg(ctx, 1);
    Frame f(ctx, 0x180);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x150u, 0x140u, 0x130u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x120u), reg64(ctx, 31));
        g.stf(f.at(0x170u), ctx->f[22]);
        g.stf(f.at(0x168u), ctx->f[21]);
        g.stf(f.at(0x160u), ctx->f[20]);
    }
    if (g.ld32(obj + 0x18u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, g.ld32(0x730FD8u + 0x10u), {1, g.ld32(obj + 0x40u)});
    const float depth = FPU_DIV_S(1.0f, g.ldf(camera + 0x80u));
    const uint32_t packet = f.at(0x10u), colour = f.at(0x110u);
    call(rdram, ctx, runtime, 0x3124F4u, {packet, 0, 0x100u});
    uint32_t sparkle = g.ld32(obj + 0x20u);
    g.st32(colour, g.ld32(0x69D5D0u));
    g.st8(colour, 0xB4u);
    g.st8(colour + 2u, 0xB4u);
    g.st8(colour + 1u, 0xB4u);
    if (sparkle == 0)
    {
        ret(ctx, 0xB4u);
        return;
    }
    bool first = true;
    while (sparkle != 0)
    {
        ctx->f[12] = FPU_ADD_S(g.ldf(obj), g.ldf(sparkle + 8u));
        ctx->f[13] = FPU_ADD_S(g.ldf(obj + 4u), g.ldf(sparkle + 0xCu));
        ctx->f[14] = g.ldf(sparkle + 0x10u);
        ctx->f[15] = 1.0f;
        ctx->f[16] = g.ldf(0x730FC8u + 0x18u);
        ctx->f[17] = depth;
        ctx->f[18] = 0.0f;
        ctx->f[19] = asFloat(0x3E19999Au); // 0.15
        g.stf(f.at(0), 1.0f);
        g.stf(f.at(8u), asFloat(0x3F333333u)); // 0.7
        if (first) // a3 still holds the colour source address on the first call
            call(rdram, ctx, runtime, 0x1B38A8u, {packet, colour, 1, 0x69D5D0u});
        else
            call(rdram, ctx, runtime, 0x1B38A8u, {packet, colour, 1});
        first = false;
        call(rdram, ctx, runtime, 0x1B3FE0u, {packet, 4});
        sparkle = g.ld32(sparkle);
    }
    retVoid(ctx);
}
} // namespace fn_001bdba8

// ===== 0x1BDCE8 Reset_1BDCE8 (was 001bdce8_Reset_1BDCE8.cpp) =====
// 0x1BDCE8 Reset_1BDCE8(obj, ...): the word at obj+0x2AC = 0, then the base 0x1AF388 with the same arguments.
#include "ps2x_decomp.h"
namespace fn_001bdce8 {
PS2X_DECOMP(0x1BDCE8, Reset_1BDCE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    st32(rdram, obj + 0x2ACu, 0);
    call(rdram, ctx, runtime, 0x1AF388u, {});
    retVoid(ctx);
}
} // namespace fn_001bdce8

// ===== 0x1BDD08 Update_1BDD08 (was 001bdd08_Update_1BDD08.cpp) =====
// 0x1BDD08 Update_1BDD08(obj, arg): runs 0x1AF2B8(obj, arg) and, when obj has a part at +0x364, 0x1BEBA8(part, arg).
#include "ps2x_decomp.h"
namespace fn_001bdd08 {
PS2X_DECOMP(0x1BDD08, Update_1BDD08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5); // passed on as the whole register
    call(rdram, ctx, runtime, 0x1AF2B8u, {});
    const uint32_t part = g.ld32(obj + 0x364u);
    if (part != 0)
    {
        setReg(ctx, 4, part);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1BEBA8u, {});
    }
    retVoid(ctx);
}
} // namespace fn_001bdd08

// ===== 0x1BDD50 Stop_1BDD50 (was 001bdd50_Stop_1BDD50.cpp) =====
// 0x1BDD50 Stop_1BDD50(obj): +0x20 = 0; 0x1AF560(0); a sound handle at +0x398 is released (0x190338(the word at
// 0x338B2C, it)), freed (0x2022E0) and cleared; 0x1BD758(+0x364's part); the slot word at +0x308 + 4 * index(+0x2AC)
// = the first word of what 0x1BE2D0(obj) returns (0 for none); index 2 also runs 0x1BE1D0(obj); finally the word
// that +0x360 points at is cleared when set.
#include "ps2x_decomp.h"
namespace fn_001bdd50 {
PS2X_DECOMP(0x1BDD50, Stop_1BDD50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    call(rdram, ctx, runtime, 0x1AF560u, {0u});
    const uint32_t sound = g.ld32(obj + 0x398u);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 5, sound);
    if (sound != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(0x338B2Cu)});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x398u)});
        g.st32(obj + 0x398u, 0);
    }
    call(rdram, ctx, runtime, 0x1BD758u, {g.ld32(obj + 0x364u)});
    const uint32_t found = call(rdram, ctx, runtime, 0x1BE2D0u, {obj});
    const uint32_t slot = obj + (g.ld32(obj + 0x2ACu) << 2);
    g.st32(slot + 0x308u, found != 0 ? g.ld32(found) : 0u);
    const uint32_t index = g.ld32(obj + 0x2ACu);
    setReg(ctx, 3, index);
    setReg(ctx, 2, 2);
    if (index == 2)
        call(rdram, ctx, runtime, 0x1BE1D0u, {obj});
    const uint32_t flag = g.ld32(obj + 0x360u);
    setReg(ctx, 4, flag);
    const uint32_t value = g.ld32(flag);
    if (value != 0)
        g.st32(flag, 0);
    ret(ctx, value);
}
} // namespace fn_001bdd50

// ===== 0x1BDE00 Stop_1BDE00 (was 001bde00_Stop_1BDE00.cpp) =====
// 0x1BDE00 Stop_1BDE00(obj): clears the state's +0x2C (state at +0x44); 0x1AF120(obj); the object at +0x27C (if
// any) gets its virtual at slot +0xD0/+0xD4 with 0x69D778; the objects at +0x290 and +0x294 get slot +0xF8/+0xFC
// with 1.
#include "ps2x_decomp.h"
namespace fn_001bde00 {
static void callSlot(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                     uint32_t object, uint32_t slot, uint32_t value, int fnReg, int vtReg)
{
    using namespace ps2x_decomp;
    const uint32_t vtable = g.ld32(object + 0x258u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
    const uint32_t method = g.ld32(vtable + slot + 4u);
    setReg(ctx, 6, object);
    setReg(ctx, vtReg, vtable);
    setReg(ctx, fnReg, method);
    call(rdram, ctx, runtime, method, {object + static_cast<uint32_t>(adjust), value});
}

PS2X_DECOMP(0x1BDE00, Stop_1BDE00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = g.ld32(obj + 0x44u);
    setReg(ctx, 2, state);
    g.st32(state + 0x2Cu, 0);
    call(rdram, ctx, runtime, 0x1AF120u, {});
    const uint32_t first = g.ld32(obj + 0x27Cu);
    setReg(ctx, 6, first);
    setReg(ctx, 5, 0x6A0000u);
    if (first != 0)
        callSlot(g, rdram, ctx, runtime, first, 0xD0u, 0x69D778u, 2, 3);
    callSlot(g, rdram, ctx, runtime, g.ld32(obj + 0x290u), 0xF8u, 1u, 3, 2);
    callSlot(g, rdram, ctx, runtime, g.ld32(obj + 0x294u), 0xF8u, 1u, 3, 2);
    retVoid(ctx);
}
} // namespace fn_001bde00

// ===== 0x1BDE88 Start_1BDE88 (was 001bde88_Start_1BDE88.cpp) =====
// 0x1BDE88 Start_1BDE88(obj): 0x1AF170(obj); the object at +0x27C (if any) gets its virtual at slot +0xD0/+0xD4
// with the state's +0x140 (state at +0x44; skipped without a state); the objects at +0x290 and +0x294 get slot
// +0xF8/+0xFC with 0.
#include "ps2x_decomp.h"
namespace fn_001bde88 {
static void callSlot(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                     uint32_t object, uint32_t slot, uint32_t value)
{
    using namespace ps2x_decomp;
    const uint32_t vtable = g.ld32(object + 0x258u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
    const uint32_t method = g.ld32(vtable + slot + 4u);
    setReg(ctx, 6, object);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {object + static_cast<uint32_t>(adjust), value});
}

PS2X_DECOMP(0x1BDE88, Start_1BDE88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF170u, {});
    const uint32_t first = g.ld32(obj + 0x27Cu);
    if (first != 0)
    {
        const uint32_t state = g.ld32(obj + 0x44u);
        setReg(ctx, 6, first);
        setReg(ctx, 5, state + 0x140u);
        if (state != 0)
            callSlot(g, rdram, ctx, runtime, first, 0xD0u, state + 0x140u);
    }
    callSlot(g, rdram, ctx, runtime, g.ld32(obj + 0x290u), 0xF8u, 0u);
    callSlot(g, rdram, ctx, runtime, g.ld32(obj + 0x294u), 0xF8u, 0u);
    retVoid(ctx);
}
} // namespace fn_001bde88

// ===== 0x1BDF10 Start298_1BDF10 (was 001bdf10_Start298_1BDF10.cpp) =====
// 0x1BDF10 Start298_1BDF10(obj, v): obj {+0x29C v, +0x298 1, +0x2A0 0}; returns 1.
#include "ps2x_decomp.h"
namespace fn_001bdf10 {
PS2X_DECOMP(0x1BDF10, Start298_1BDF10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x29Cu, arg(ctx, 1));
    g.st32(obj + 0x298u, 1);
    g.st32(obj + 0x2A0u, 0);
    ret(ctx, 1);
}
} // namespace fn_001bdf10

// ===== 0x1BDF28 HandleMessage_1BDF28 (was 001bdf28_HandleMessage_1BDF28.cpp) =====
// 0x1BDF28 HandleMessage_1BDF28(obj, msg): messages 0x30 and 0x31 set +0x29C and +0x298 to 1 and clear +0x2A0
// (v0 = 1); anything else goes to the base handler 0x1AF418(obj, msg).
#include "ps2x_decomp.h"
namespace fn_001bdf28 {
PS2X_DECOMP(0x1BDF28, HandleMessage_1BDF28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t id = g.ld32(arg(ctx, 1));
    setReg(ctx, 3, id);
    if (id == 0x30u || id == 0x31u)
    {
        g.st32(obj + 0x2A0u, 0);
        g.st32(obj + 0x29Cu, 1);
        g.st32(obj + 0x298u, 1);
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 2, 0x31u);
    call(rdram, ctx, runtime, 0x1AF418u, {});
    retVoid(ctx);
}
} // namespace fn_001bdf28

// ===== 0x1BDF70 Key_1BDF70 (was 001bdf70_Key_1BDF70.cpp) =====
// 0x1BDF70 Key_1BDF70(obj, key): in mode 2 (+0x2AC) 0x1BE1D0(obj) runs first; key 10 moves the mode down
// (0x1BE078(obj, 0)) and key 11 up (0x1BE078(obj, 1)); then sound *0x6B4400 plays (0x1FF460 on {sound, 0}) unless
// it is the current one (*0x701A70) or its first word is 0, and 0x1BE038(obj) runs.
#include "ps2x_decomp.h"
namespace fn_001bdf70 {
PS2X_DECOMP(0x1BDF70, Key_1BDF70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5);
    Frame f(ctx, 0x40);
    uint64_t q[4];
    std::memcpy(q, &ctx->r[16], 32);
    g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x1FF460 sees next to {sound, 0}
    g.st64(f.at(0x38u), q[1]);
    g.st64(f.at(0x20u), q[2]);
    g.st64(f.at(0x28u), q[3]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    setReg(ctx, 2, 2);
    if (g.ld32(obj + 0x2ACu) == 2)
        call(rdram, ctx, runtime, 0x1BE1D0u, {obj});
    setReg(ctx, 2, 0xB);
    if (key == 10)
    {
        g.st32(obj + 0x2ACu, g.ld32(obj + 0x2ACu) - 1u);
        call(rdram, ctx, runtime, 0x1BE078u, {obj, 0});
    }
    else if (key == 11)
    {
        g.st32(obj + 0x2ACu, g.ld32(obj + 0x2ACu) + 1u);
        call(rdram, ctx, runtime, 0x1BE078u, {obj, 1});
    }
    const uint32_t sound = g.ld32(0x6B4400u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    setReg(ctx, 3, g.ld32(0x701A70u));
    if (sound != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    call(rdram, ctx, runtime, 0x1BE038u, {obj});
    retVoid(ctx);
}
} // namespace fn_001bdf70

// ===== 0x1BE038 Update_1BE038 (was 001be038_Update_1BE038.cpp) =====
// 0x1BE038 Update_1BE038(obj): 0x1BB4F0, 0x1BE250, 0x1BBAB0 and 0x1BB5B0 on obj, in that order.
#include "ps2x_decomp.h"
namespace fn_001be038 {
PS2X_DECOMP(0x1BE038, Update_1BE038, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t fn : {0x1BB4F0u, 0x1BE250u, 0x1BBAB0u, 0x1BB5B0u})
        call(rdram, ctx, runtime, fn, {obj});
    retVoid(ctx);
}
} // namespace fn_001be038

// ===== 0x1BE078 StepState2AC (was 001be078_StepState2AC.cpp) =====
// 0x1BE078 StepState2AC(obj, flag): state = obj+0x2AC: 6 and up -> 0, below 0 -> 5; state 4 -> 5 when flag is set,
// else 3; state 5: if 0x17E428(9) (f0) < 1.0, state = flag ? 0 : 3. Returns 5 or 3 as the game leaves it.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001be078 {
PS2X_DECOMP(0x1BE078, StepState2AC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const uint64_t flag = reg64(ctx, 5);
    const int32_t s = static_cast<int32_t>(g.ld32(o + 0x2ACu));
    if (!(s < 6))
        g.st32(o + 0x2ACu, 0);
    else if (s < 0)
        g.st32(o + 0x2ACu, 5);
    setReg(ctx, 2, 4);
    if (g.ld32(o + 0x2ACu) == 4u)
    {
        const uint32_t v = flag != 0 ? 5u : 3u;
        setReg(ctx, 2, v);
        g.st32(o + 0x2ACu, v);
    }
    setReg(ctx, 2, 5);
    if (g.ld32(o + 0x2ACu) != 5u)
        return retVoid(ctx);
    setReg(ctx, 4, 9);
    call(rdram, ctx, runtime, 0x17E428u);
    ctx->f[1] = 1.0f;
    setReg(ctx, 2, 3);
    if (FPU_C_OLT_S(ctx->f[0], 1.0f))
    {
        const uint32_t v = flag != 0 ? 0u : 3u;
        setReg(ctx, 2, v);
        g.st32(o + 0x2ACu, v);
    }
    retVoid(ctx);
}
} // namespace fn_001be078

// ===== 0x1BE128 CopyList_1BE128 (was 001be128_CopyList_1BE128.cpp) =====
// 0x1BE128 CopyList_1BE128(obj, src): appends a node for each item of the list at (src+0x40)+4 (+0 item, +4 next) to
// the list at obj+0x2E0 {count, head, tail}, then obj+0x2DC = obj + 0x2E0.
#include "ps2x_decomp.h"
namespace fn_001be128 {
PS2X_DECOMP(0x1BE128, CopyList_1BE128, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t list = obj + 0x2E0u;
    for (uint32_t s = g.ld32(g.ld32(arg(ctx, 1) + 0x40u) + 4u); s != 0; s = g.ld32(s + 4u))
    {
        const uint32_t item = g.ld32(s);
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        g.st32(node, item);
        const uint32_t oldTail = g.ld32(list + 8u);
        g.st32(node + 4u, 0);
        g.st32(node + 8u, oldTail);
        if (const uint32_t tail = g.ld32(list + 8u))
            g.st32(tail + 4u, node);
        if (g.ld32(list + 4u) == 0)
            g.st32(list + 4u, node);
        g.st32(list + 8u, node);
        g.st32(list, g.ld32(list) + 1u);
        setReg(ctx, 3, node);
    }
    g.st32(obj + 0x2DCu, list);
    ret(ctx, list);
}
} // namespace fn_001be128

// ===== 0x1BE1D0 FreeList_1BE1D0 (was 001be1d0_FreeList_1BE1D0.cpp) =====
// 0x1BE1D0 FreeList_1BE1D0(obj): empties the list at obj+0x2E0 {count, head, tail; nodes +4 next, +8 prev}, unlinking
// and freeing (0x2022E0) the head node each time.
#include "ps2x_decomp.h"
namespace fn_001be1d0 {
PS2X_DECOMP(0x1BE1D0, FreeList_1BE1D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0) + 0x2E0u;
    while (const uint32_t node = g.ld32(list + 4u))
    {
        const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
        if (prev != 0)
            g.st32(prev + 4u, next);
        else
            g.st32(list + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
        if (next2 != 0)
            g.st32(next2 + 8u, prev2);
        else
            g.st32(list + 8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
    ret(ctx, 0);
}
} // namespace fn_001be1d0

// ===== 0x1BE250 FindListPos_320 (was 001be250_FindListPos_320.cpp) =====
// 0x1BE250 FindListPos_320(obj): key = word obj+0x308 + 4 * (word at obj+0x2AC) (read again for each node); walks
// the list at (word at obj+0x2DC)+4 (nodes {value, next}) and sets obj+0x320 = how many nodes come before the one
// whose value is key, or 0 if key is 0 or not found. v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_001be250 {
PS2X_DECOMP(0x1BE250, FindListPos_320, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t idx = g.ld32(obj + 0x2ACu);
    uint32_t v0 = obj + (idx << 2);
    const uint32_t key = g.ld32(v0 + 0x308u);
    uint32_t pos = 0;
    bool found = false;
    if (key != 0)
    {
        v0 = g.ld32(obj + 0x2DCu);
        uint32_t node = g.ld32(v0 + 4u);
        if (node != 0)
        {
            v0 = g.ld32(node);
            if (key == v0)
                found = true;
            else
            {
                uint32_t next = g.ld32(node + 4u);
                for (;;)
                {
                    ++pos;
                    node = next;
                    if (next == 0)
                        break;
                    v0 = obj + (idx << 2);
                    const uint32_t val = g.ld32(next);
                    const uint32_t k = g.ld32(v0 + 0x308u);
                    if (k == val)
                    {
                        found = true;
                        break;
                    }
                    next = g.ld32(node + 4u);
                }
            }
        }
    }
    g.st32(obj + 0x320u, found ? pos : 0u);
    ret(ctx, v0);
}
} // namespace fn_001be250

// ===== 0x1BE2D0 NthNode_2DC (was 001be2d0_NthNode_2DC.cpp) =====
// 0x1BE2D0 NthNode_2DC(obj): node number (obj+0x320) of the list from (obj+0x2DC)->+4, linked by +4; 0 when the
// list is shorter (or the number is below 0).
#include "ps2x_decomp.h"
namespace fn_001be2d0 {
PS2X_DECOMP(0x1BE2D0, NthNode_2DC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t node = g.ld32(g.ld32(obj + 0x2DCu) + 4u);
    const int64_t n = static_cast<int32_t>(g.ld32(obj + 0x320u));
    for (int64_t i = 0; node != 0; ++i)
    {
        if (i == n)
            break;
        node = g.ld32(node + 4u);
    }
    ret(ctx, node);
}
} // namespace fn_001be2d0

// ===== 0x1BE310 PlayInFreeSlot_1BE310 (was 001be310_PlayInFreeSlot_1BE310.cpp) =====
// 0x1BE310 PlayInFreeSlot_1BE310(obj, sound*): s = the first free of the 6 slots at obj+0x368 {handle, busy}, or -1;
// 0x1F1078(slot handle, *sound, scan index, 35.0f, 1.5443f); the slot becomes busy and s is returned.
#include "ps2x_decomp.h"
namespace fn_001be310 {
PS2X_DECOMP(0x1BE310, PlayInFreeSlot_1BE310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t sound = g.ld32(arg(ctx, 1));
    const uint32_t slots = obj + 0x36Cu;
    int32_t s = -1;
    uint32_t i = 0;
    if (g.ld32(slots) == 0)
        s = 0;
    else
    {
        for (i = 1; i < 6u; ++i)
            if (g.ld32(slots + i * 8u) == 0)
            {
                s = static_cast<int32_t>(i);
                break;
            }
    }
    const uint32_t off = static_cast<uint32_t>(s) << 3;
    ctx->f[12] = asFloat(0x420C0000u);
    ctx->f[13] = asFloat(0x3FC5ABBFu);
    call(rdram, ctx, runtime, 0x1F1078u, {g.ld32(obj + off + 0x368u), sound, i});
    g.st32(slots + off, 1);
    ret(ctx, static_cast<uint32_t>(s));
}
} // namespace fn_001be310

// ===== 0x1BE3C0 Pick_1BE3C0 (was 001be3c0_Pick_1BE3C0.cpp) =====
// 0x1BE3C0 Pick_1BE3C0(obj): with +0x324 > 0: 0x1BC490(+0x360, the first word of entry +0x320 in the list at
// obj+0x2DC (next at +4), or the word at 0 when there is no such entry, obj+0x2F0).
#include "ps2x_decomp.h"
namespace fn_001be3c0 {
PS2X_DECOMP(0x1BE3C0, Pick_1BE3C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 7, obj);
    setReg(ctx, 2, g.ld32(obj + 0x324u));
    setReg(ctx, 3, 0);
    if (static_cast<int32_t>(g.ld32(obj + 0x324u)) <= 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x2DCu));
    uint32_t node = g.ld32(g.ld32(obj + 0x2DCu) + 4u);
    uint32_t index = 0;
    if (node != 0)
    {
        const uint32_t want = g.ld32(obj + 0x320u);
        setReg(ctx, 2, want);
        while (index != want)
        {
            node = g.ld32(node + 4u);
            ++index;
            if (node == 0)
                break;
        }
    }
    setReg(ctx, 3, index);
    call(rdram, ctx, runtime, 0x1BC490u, {g.ld32(obj + 0x360u), g.ld32(node), obj + 0x2F0u});
    retVoid(ctx);
}
} // namespace fn_001be3c0

// ===== 0x1BE428 Dispatch_1BE428 (was 001be428_Dispatch_1BE428.cpp) =====
// 0x1BE428 Dispatch_1BE428(obj, mode): a switch on mode (jump table at 0x69D730): 0 -> 0x1BBD18(obj),
// 1 -> 0x1BBEC0(obj), 2 -> 0x1BBF88(obj), 3 -> 0x1BC0A8(obj), 4 -> 0x1BC1E0(obj); other modes do nothing (v0 = 0).
#include "ps2x_decomp.h"
namespace fn_001be428 {
PS2X_DECOMP(0x1BE428, Dispatch_1BE428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 5);
    setReg(ctx, 6, obj);
    if (mode >= 5)
    {
        ret(ctx, 0);
        return;
    }
    static const uint32_t kHandlers[5] = {0x1BBD18u, 0x1BBEC0u, 0x1BBF88u, 0x1BC0A8u, 0x1BC1E0u};
    const uint32_t slot = 0x69D730u + (static_cast<uint32_t>(mode) << 2);
    (void)g.ld32(slot); // the game jumps through the table; its entries are the five cases below in order
    setReg(ctx, 3, slot);
    call(rdram, ctx, runtime, kHandlers[mode], {obj});
    retVoid(ctx);
}
} // namespace fn_001be428

// ===== 0x1BE4B0 CallHandler258_C4 (was 001be4b0_CallHandler258_C4.cpp) =====
// 0x1BE4B0 CallHandler258_C4(obj): o = obj+0x280; calls o's handler (method at (o+0x258)+0xC4, this-offset the s16
// at +0xC0) with (o + offset, obj+0x2CC, o).
#include "ps2x_decomp.h"
namespace fn_001be4b0 {
PS2X_DECOMP(0x1BE4B0, CallHandler258_C4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t o = g.ld32(obj + 0x280u);
    const uint32_t cls = g.ld32(o + 0x258u);
    const uint32_t fn = g.ld32(cls + 0xC4u);
    setReg(ctx, 6, o);
    setReg(ctx, 5, g.ld32(obj + 0x2CCu));
    setReg(ctx, 2, cls);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0xC0u)))));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001be4b0

// ===== 0x1BE4E0 Construct_1BE4E0 (was 001be4e0_Construct_1BE4E0.cpp) =====
// 0x1BE4E0 Construct_1BE4E0(obj): clears +0, +4, +0x2C..+0x34 and +0x50..+0x68, vtable 0x69D6E8 at +0x6C, 0x10
// bytes at +0x1C set to 6, 0x14 bytes at +8 and 0xA at +0x3C cleared (0x3124F4). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001be4e0 {
PS2X_DECOMP(0x1BE4E0, Construct_1BE4E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t off : {0x0u, 0x4u, 0x2Cu, 0x30u, 0x34u, 0x50u, 0x54u, 0x58u, 0x5Cu, 0x60u, 0x64u, 0x68u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x6Cu, 0x69D6E8u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x1Cu, 6, 0x10u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8u, 0, 0x14u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x3Cu, 0, 0xAu});
    ret(ctx, obj);
}
} // namespace fn_001be4e0

// ===== 0x1BE570 Dtor_69D6E8 (was 001be570_Dtor_69D6E8.cpp) =====
// 0x1BE570 Dtor_69D6E8(obj, flags): destructor of a class whose vtable word is at +0x6C: puts back 0x69D6E8, and
// frees obj (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001be570 {
PS2X_DECOMP(0x1BE570, Dtor_69D6E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x69D6E8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    st32(rdram, obj + 0x6Cu, 0x69D6E8u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {});
    retVoid(ctx);
}
} // namespace fn_001be570

// ===== 0x1BE5A0 Max5_2174A8 (was 001be5a0_Max5_2174A8.cpp) =====
// 0x1BE5A0 Max5_2174A8(obj): the largest (start -10000.0) of 0x2174A8(12.0, 0.0, obj+0x68, obj+0x3C+4k) for
// k = 0..4, returned in f0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001be5a0 {
PS2X_DECOMP(0x1BE5A0, Max5_2174A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    float best;
    {
        const uint32_t bits = 0xC61C3C00u;
        std::memcpy(&best, &bits, 4);
    }
    uint32_t s0 = o + 0x3Cu;
    for (int k = 4; k >= 0; --k)
    {
        setReg(ctx, 4, g.ld32(o + 0x68u));
        ctx->f[12] = 12.0f;
        ctx->f[13] = 0.0f;
        setReg(ctx, 5, g.ld32(s0));
        call(rdram, ctx, runtime, 0x2174A8u);
        if (FPU_C_OLT_S(best, ctx->f[0]))
            best = ctx->f[0];
        s0 += 4u;
    }
    ctx->f[0] = best;
    retVoid(ctx);
}
} // namespace fn_001be5a0
