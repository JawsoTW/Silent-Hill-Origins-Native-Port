// Hand-written game functions 0x1429C0 to 0x148630 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1429C0 ReadRecords_1429C0
//   0x142D58 Update_142D58
//   0x142E80 RenderShadowMap_142E80
//   0x143268 AssignSlots_143268
//   0x143430 DrawShadowPass_143430
//   0x1436F0 DrawLightOnAtomic_1436F0
//   0x143F48 RenderLightView_143F48
//   0x144740 DrawLightCone_144740
//   0x144CC0 BuildViewVolume_144CC0
//   0x1451B0 DrawWithState_1451B0
//   0x145418 DrawSunGlare_145418
//   0x1459D0 DrawScreenOverlays_1459D0
//   0x1461D8 MakeRamps_1461D8
//   0x146310 ReadRecords_146310
//   0x146498 DrawClumpPackets_146498
//   0x146678 FileStatics_146678
//   0x146730 New142130_146730
//   0x146780 Create_146780
//   0x1467D0 UpdateFlag100
//   0x146850 ResetField114
//   0x146860 SetGlobals338474
//   0x146878 DoNothing_146878
//   0x146880 UpdateAll_146880
//   0x146940 ResetAll_146940
//   0x1469C8 ResetAll_1469C8
//   0x146A70 DoNothing_146A70
//   0x146A78 SetGlobal338484
//   0x146A88 Construct_146A88
//   0x146B38 Destroy_146B38
//   0x146BC0 CallOnScene_146BC0
//   0x146BF0 UpdateAll_146BF0
//   0x146C68 CallWithZeroReturnFirst_146C68
//   0x146C98 StartSlotOnOwnerReturnFirst_146C98
//   0x146CD0 StaticConstructors_146CD0
//   0x146CF0 StaticDestructors_146CF0
//   0x146D10 ReadRecords_146D10
//   0x146EB8 FileStatics_146EB8
//   0x146F30 New146F80_146F30
//   0x146F80 Construct_146F80
//   0x147078 Destroy_147078
//   0x147128 OnMessage_147128
//   0x147258 SetTreeFloats4C
//   0x1472B8 CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8
//   0x147318 Attach_147318
//   0x1473F0 FreeNode_1473F0
//   0x147438 SetShown_147438
//   0x1474C8 StaticConstructors_1474C8
//   0x1474E8 StaticDestructors_1474E8
//   0x147508 ReadRecords_147508
//   0x147648 FileStatics_147648
//   0x1476C0 New147708_1476C0
//   0x147708 Construct_147708
//   0x147768 Destroy_147768
//   0x1477F8 SetOwnerIfId_1477F8
//   0x147838 StaticConstructors_147838
//   0x147858 StaticDestructors_147858
//   0x147878 ReadRecords_147878
//   0x147920 FileStatics_147920
//   0x147960 Construct_147960
//   0x1479C0 SetVtables_1479C0
//   0x147A10 Call13BA18_147A10
//   0x147A30 RefreshThenFinish_147A30
//   0x147A68 StaticConstructors_147A68
//   0x147A88 Destruct_147A88
//   0x147C18 ReadRecords_147C18
//   0x147DB0 UpdateHoming_147DB0
//   0x148148 FileStatics_148148
//   0x1481C8 New148210_1481C8
//   0x148210 Construct_148210
//   0x1482D8 HandleMessage_1482D8
//   0x148398 Start_148398
//   0x148470 InitPart38_148470
//   0x1484A8 PlayPart38_1484A8
//   0x1484E8 AimVelocityAt
//   0x148630 IsNearPart40

// ===== 0x1429C0 ReadRecords_1429C0 (was 001429c0_ReadRecords_1429C0.cpp) =====
// 0x1429C0 ReadRecords_1429C0(obj, x): the shadow/spot-light camera's record reader. After the base reader
// (ReadRecords_13BF68 (0x13BF68)) and the record walk over what func_1FC700 (0x1FC700) found for the key at 0x6B4880,
// each record (kind +4, value +8) sets: 0 the ref +0x48 (AssignRef1FECD8_1FF3D0 (0x1FF3D0) with 0x690D50), 2 the cone
// in
// degrees (+0x170; radians +0x174 to RpLightSetConeAngle_257550 (0x257550); the view window is tan of it,
// TanF_26C680 (0x26C680), RwCameraSetViewWindow_225158 (0x225158)), 5 the light switch (+0x104; when +0x100 is on the
// light's +2 by 0x338474 / 0x338478 and +0x108), 6 / 13 / 15 the pointers +0x1AC / +0x1B0 / +0x1B4, 7 the distance
// +0x184,
// 8 on / off (+0x100, UpdateFlag100_1467D0 (0x1467D0) / ResetField114_146850 (0x146850)), 9..11 the refs +0x50 /
// +0x58 /
// +0x60, 14 +0x178, and kinds 0x10..0x2F the four words of the eight 16-byte entries at +0x68. Then the near clip
// +0x17C = +0x184 / tan(+0x174) (+0x180 the same, but at least 0.1) goes to RwCameraSetNearClipPlane_224EF0
// (0x224EF0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001429c0 {
PS2X_DECOMP(0x1429C0, ReadRecords_1429C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0), window = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4880u)});
    auto light = [&]() { return g.ld32(obj + 0x114); };
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        const uint32_t kind = g.ld32(r + 4);
        switch (kind) // the jump table at 0x690D60 (kinds under 0x10)
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x48, r + 8, 0x690D50u});
            break;
        case 2:
        {
            const float degrees = g.ldf(r + 8);
            const float radians = FPU_DIV_S(degrees, asFloat(0x42652EEDu)); // 57.29578
            g.stf(obj + 0x170, degrees);
            g.stf(obj + 0x174, radians);
            ctx->f[12] = radians;
            call(rdram, ctx, runtime, 0x257550u, {light()});
            ctx->f[12] = g.ldf(obj + 0x174);
            call(rdram, ctx, runtime, 0x26C680u);
            g.stf(window + 0, ctx->f[0]);
            g.stf(window + 4, ctx->f[0]);
            call(rdram, ctx, runtime, 0x225158u, {g.ld32(obj + 0x11C), window});
            break;
        }
        case 5:
        {
            const uint32_t on = g.ld32(r + 8) != 0 ? 1u : 0u;
            g.st32(obj + 0x104, on);
            if (g.ld32(obj + 0x100) != 0 && g.ld32(0x338474u) != 0)
            {
                g.st8(light() + 2, on == 0 ? 0 : g.ld32(obj + 0x108) != 0 ? 1 : 3);
                g.st32(obj + 0x100, 1);
            }
            else if (g.ld32(obj + 0x100) != 0 && g.ld32(0x338478u) != 0)
            {
                g.st8(light() + 2, 0);
                g.st32(obj + 0x100, 1);
            }
            else
            {
                g.st8(light() + 2, 0);
                g.st32(obj + 0x100, 0);
            }
            break;
        }
        case 6:
            g.st32(obj + 0x1AC, r + 8);
            break;
        case 7:
            g.stf(obj + 0x184, g.ldf(r + 8));
            break;
        case 8:
            if (g.ld32(r + 8) != 0)
            {
                if (g.ld32(obj + 0x100) != 1)
                {
                    g.st32(obj + 0x100, 1);
                    call(rdram, ctx, runtime, 0x1467D0u, {obj});
                }
            }
            else if (g.ld32(obj + 0x100) != 0)
            {
                g.st32(obj + 0x100, 0);
                call(rdram, ctx, runtime, 0x146850u, {obj});
            }
            break;
        case 9:
        case 10:
        case 11:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x50 + 8 * (kind - 9), r + 8, 0});
            break;
        case 13:
            g.st32(obj + 0x1B0, r + 8);
            break;
        case 14:
            g.stf(obj + 0x178, g.ldf(r + 8));
            break;
        case 15:
            g.st32(obj + 0x1B4, r + 8);
            break;
        default:
            if (kind - 0x10 < 0x20) // kinds 0x10..0x2F: entry (kind - 0x10) / 4, word (kind - 0x10) % 4
            {
                const uint32_t entry = obj + 0x10 * ((kind - 0x10) >> 2);
                g.st32(entry + 0x68 + 4 * ((kind - 0x10) & 3), g.ld32(r + 8));
            }
            break;
        }
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    ctx->f[12] = g.ldf(obj + 0x174);
    call(rdram, ctx, runtime, 0x26C680u);
    if (ctx->f[0] == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    const float clip = FPU_DIV_S(g.ldf(obj + 0x184), ctx->f[0]);
    const float nearest = asFloat(0x3DCCCCCDu); // 0.1
    g.stf(obj + 0x17C, clip);
    g.stf(obj + 0x180, clip);
    if (setCC(ctx, FPU_C_LT_S(clip, nearest)))
        g.stf(obj + 0x180, nearest);
    ctx->f[12] = g.ldf(obj + 0x180);
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(obj + 0x11C)});
    retVoid(ctx);
}
} // namespace fn_001429c0

// ===== 0x142D58 Update_142D58 (was 00142d58_Update_142D58.cpp) =====
// 0x142D58 Update_142D58(obj): the three names +0x1AC/+0x1B0/+0x1B4 (when set) are looked up with func_1FC8A0
// (0x1FC8A0)(obj + 4, name) into +0x1B8/+0x1BC/+0x1C0; when +0x1BC or +0x1C0 is found: +0xE8 = m = func_2552E0
// (0x2552E0)(), func_255FC0 (0x255FC0)(m, +0x120), func_17B9D8 (0x17B9D8)(*0x33870C, m, +0xC), func_1DCF10
// (0x1DCF10)(m, obj + 0x44) and m->+0x1C..+0x28 = 0, 0, 0, 1.0f; then when +0x50 is *0x6B46F8 and the handle
// *0x6B4708 is not *0x701A70 and still live, func_1FF460 (0x1FF460)(&{handle, 0})
#include "ps2x_decomp.h"
namespace fn_00142d58 {
PS2X_DECOMP(0x142D58, Update_142D58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t names[] = {0x1ACu, 0x1B0u, 0x1B4u};
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t name = g.ld32(obj + names[i]);
        if (name != 0)
            g.st32(obj + 0x1B8 + i * 4, call(rdram, ctx, runtime, 0x1FC8A0u, {obj + 4, name}));
    }
    if (g.ld32(obj + 0x1BC) != 0 || g.ld32(obj + 0x1C0) != 0)
    {
        const uint32_t m = call(rdram, ctx, runtime, 0x2552E0u);
        g.st32(obj + 0xE8, m);
        call(rdram, ctx, runtime, 0x255FC0u, {m, g.ld32(obj + 0x120)});
        call(rdram, ctx, runtime, 0x17B9D8u, {g.ld32(0x33870Cu), g.ld32(obj + 0xE8), g.ld32(obj + 0xC)});
        call(rdram, ctx, runtime, 0x1DCF10u, {g.ld32(obj + 0xE8), obj + 0x44});
        ctx->f[0] = 1.0f;
        g.st32(g.ld32(obj + 0xE8) + 0x1C, 0);
        g.st32(g.ld32(obj + 0xE8) + 0x20, 0);
        g.st32(g.ld32(obj + 0xE8) + 0x24, 0);
        g.stf(g.ld32(obj + 0xE8) + 0x28, ctx->f[0]);
    }
    setReg(ctx, 2, 0x6B0000u);
    if (g.ld32(obj + 0x50) == g.ld32(0x6B46F8u))
    {
        const uint32_t handle = g.ld32(0x6B4708u);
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
    }
    retVoid(ctx);
}
} // namespace fn_00142d58

// ===== 0x142E80 RenderShadowMap_142E80 (was 00142e80_RenderShadowMap_142E80.cpp) =====
// 0x142E80 RenderShadowMap_142E80(obj, cam): renders the shadow / spot-light camera's view when it is on (+0x1B8; 0
// is
// returned when off). The camera +0x11C is cleared to black (RwCameraClear_225070 (0x225070)) and started
// (RwCameraBeginUpdate_224E88 (0x224E88), ResetPad_1D8340 (0x1D8340)); the ambient light +0x118 is on unless
// 0x3384B0.
// The light's projection is built from the spot frame +0x12C (CopyMatrixFast_24B9F0 (0x24B9F0), the cone's tan,
// TanF_26C680 (0x26C680), _2977F0 (0x2977F0)) and set (SetGlobals33E974_1F3028 (0x1F3028)), the world +0xF0 measured
// (MeasureObject252B00_252B00 (0x252B00)) and drawn (SetGlobal33E970_1F3018 (0x1F3018), WorldForAllWithStats25EA78
// (0x25EA78) with 0x32B or 0x28; ForEachInClassMask25ECA0 (0x25ECA0) of class 0x18 with mask 7, or 6 with bit 0x80 of
// 0x6B3510 set around it). Without 0x3384B0 a white 256 x 256 quad at cam's near plane (+0xC's +0x80) is drawn with
// the
// render states the engine table at 0x730FD8 sets (+0x10) and its 2D draw (+0x20), the texture being 0x338488 or
// +0x1B8.
// Then PacketClearStrips247AA8 (0x247AA8), RwCameraEndUpdate_224E68 (0x224E68) and +0x1A0 = 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00142e80 {
PS2X_DECOMP(0x142E80, RenderShadowMap_142E80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cam = arg(ctx, 1);
    if (g.ld32(obj + 0x1B8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x240);
    const uint32_t black = frame.at(0), proj = frame.at(0x10), spot = frame.at(0x50), shape = frame.at(0x90);
    const uint32_t quad = frame.at(0xD0);
    for (uint32_t c = 0; c < 4; ++c)
        g.st8(black + c, 0);
    call(rdram, ctx, runtime, 0x225070u, {g.ld32(obj + 0x11C), black, 7});
    call(rdram, ctx, runtime, 0x224E88u, {g.ld32(obj + 0x11C)});
    call(rdram, ctx, runtime, 0x1D8340u);
    g.st8(g.ld32(obj + 0x118) + 2, g.ld32(0x3384B0u) != 0 ? 0 : 1);
    const float zero = 0.0f, one = 1.0f;
    call(rdram, ctx, runtime, 0x24B9F0u, {spot, g.ld32(obj + 0x12C)});
    ctx->f[12] = g.ldf(obj + 0x174);
    for (uint32_t o : {0x2Cu, 0x1Cu, 0xCu})
        g.stf(spot + o, zero);
    g.stf(spot + 0x3C, one);
    call(rdram, ctx, runtime, 0x26C680u);
    // the ones and zeros of the 4x4 at +0x90
    static const uint8_t kShape[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0};
    for (uint32_t i = 0; i < 16; ++i)
        g.stf(shape + 4 * i, kShape[i] ? one : zero);
    call(rdram, ctx, runtime, 0x2977F0u, {proj, shape, spot});
    call(rdram, ctx, runtime, 0x1F3028u, {proj, 0});
    const uint32_t camera = g.ld32(obj + 0x11C);
    call(rdram, ctx, runtime, 0x252B00u, {g.ld32(obj + 0xF0), g.ld32(camera + 4) + 0x40});
    const bool noQuad = g.ld32(0x3384B0u) != 0;
    call(rdram, ctx, runtime, 0x1F3018u, {noQuad ? 0u : 1u});
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(obj + 0xF0), noQuad ? 0x32Bu : 0x28u, 0});
    if (g.ld32(0x3384B0u) != 0)
    {
        call(rdram, ctx, runtime, 0x25ECA0u, {0x18, 7, 0});
    }
    else
    {
        g.st64(0x6B3510u, g.ld64(0x6B3510u) | 0x80);
        call(rdram, ctx, runtime, 0x25ECA0u, {0x18, 6, 0});
        g.st64(0x6B3510u, g.ld64(0x6B3510u) & ~0x80ull);
    }
    call(rdram, ctx, runtime, 0x1F3028u, {0, 0});
    if (g.ld32(0x3384B0u) == 0)
    {
        const float depth = g.ldf(g.ld32(cam + 0xC) + 0x80);
        if (depth == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        const float rhw = FPU_DIV_S(one, depth);
        const uint32_t texture = g.ld32(0x338488u) != 0 ? g.ld32(0x338488u) : g.ld32(obj + 0x1B8);
        const float white = 255.0f, size = 256.0f;
        // the four corners (x, y, u, v): a white quad over the whole 256 x 256 view
        static const uint8_t kCorner[4][4] = {{0, 0, 0, 0}, {1, 0, 1, 0}, {1, 1, 1, 1}, {0, 1, 0, 1}};
        for (uint32_t i = 0; i < 4; ++i)
        {
            const uint32_t v = quad + 0x40 * i;
            g.stf(v + 0, kCorner[i][0] ? size : zero);
            g.stf(v + 4, kCorner[i][1] ? size : zero);
            g.stf(v + 8, depth);
            g.stf(v + 0x18, rhw);
            g.stf(v + 0x10, kCorner[i][2] ? one : zero);
            g.stf(v + 0x14, kCorner[i][3] ? one : zero);
            for (uint32_t c = 0x20; c < 0x30; c += 4)
                g.stf(v + c, white);
        }
        const uint32_t engine = 0x730FD8u;
        auto state = [&](uint32_t which, uint32_t value) {
            const uint32_t set = g.ld32(engine + 0x10);
            setReg(ctx, 2, set);
            call(rdram, ctx, runtime, set, {which, value});
        };
        setReg(ctx, 6, quad + 0xC0);
        state(6, 0);
        state(8, 0);
        state(7, 2);
        state(9, 2);
        state(0xC, 1);
        state(0x14, 1);
        state(1, texture);
        call(rdram, ctx, runtime, 0x2312A8u, {2, 0x84});
        const uint32_t draw = g.ld32(engine + 0x20);
        setReg(ctx, 2, draw);
        call(rdram, ctx, runtime, draw, {5, quad, 4});
        state(6, 1);
        state(8, 1);
        state(0xA, 5);
        state(0xB, 6);
    }
    call(rdram, ctx, runtime, 0x247AA8u, {0});
    call(rdram, ctx, runtime, 0x224E68u, {g.ld32(obj + 0x11C)});
    g.st32(obj + 0x1A0, 1);
    retVoid(ctx);
}
} // namespace fn_00142e80

// ===== 0x143268 AssignSlots_143268 (was 00143268_AssignSlots_143268.cpp) =====
// 0x143268 AssignSlots_143268(obj): *0x338480 = 0; with a scene *0x33870C whose +0xC and +0x28 are set: the
// level *0x33849C is clamped to the five-entry table at 0x690DA0, the nearest entry found, and the level moved to the
// entry below it when it is lower than that entry or the one above when higher (as the game has it); every node of
// the
// list *0x33847C (linked by +0xEC) gets +0x1A0 = 0 and +0x1C4 = 1, and each one with +0x100 set the next bit 1, 2, 4,
// .. in +0x19C; when the scene's +0xC->+0xC0 is 2 those nodes also get func_142E80 (0x142E80)(node, obj); last
// *0x338488 = *0x338484
#include "ps2x_decomp.h"
namespace fn_00143268 {
PS2X_DECOMP(0x143268, AssignSlots_143268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t levels = frame.at(0);
    const uint32_t scene = g.ld32(0x33870Cu);
    g.st32(0x338480u, 0);
    if (scene == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t view = g.ld32(scene + 0xC);
    if (view == 0)
    {
        ret(ctx, scene);
        return;
    }
    if (g.ld32(scene + 0x28) == 0)
    {
        ret(ctx, 0x690000u); // set in the branch delay slot
        return;
    }
    for (uint32_t i = 0; i < 0x10; i += 8)
        g.stu64(levels + i, g.ldu64(0x690DA0u + i));
    g.st32(levels + 0x10, g.ld32(0x690DB0u));
    const auto level = [&](int32_t i) { return static_cast<int32_t>(g.ld32(levels + 4 * static_cast<uint32_t>(i))); };
    if (static_cast<int32_t>(g.ld32(0x33849Cu)) < level(0))
        g.st32(0x33849Cu, static_cast<uint32_t>(level(0)));
    if (level(4) < static_cast<int32_t>(g.ld32(0x33849Cu)))
        g.st32(0x33849Cu, static_cast<uint32_t>(level(4)));
    const int32_t now = static_cast<int32_t>(g.ld32(0x33849Cu));
    int32_t best = 9999999, nearest = -1;
    for (int32_t i = 0; i < 5; ++i)
    {
        int32_t d = level(i) - now;
        if (d < 0)
            d = -d;
        if (d < best)
        {
            best = d;
            nearest = i;
        }
    }
    const int32_t at = static_cast<int32_t>(g.ld32(0x33849Cu));
    if (at < level(nearest))
        g.st32(0x33849Cu, static_cast<uint32_t>(level(nearest - 1)));
    else if (level(nearest) < at)
        g.st32(0x33849Cu, static_cast<uint32_t>(level(nearest + 1)));
    uint32_t bit = 1;
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
    {
        const uint32_t active = g.ld32(node + 0x100);
        g.st32(node + 0x1A0, 0);
        g.st32(node + 0x1C4, 1);
        if (active != 0)
        {
            g.st32(node + 0x19C, bit);
            bit <<= 1;
        }
    }
    // a3, t0-t3 are left as the level search had them: the callee below sees them
    setReg(ctx, 7, 5);
    setReg(ctx, 8, static_cast<uint32_t>(best));
    setReg(ctx, 9, 0x340000u);
    setReg(ctx, 10, static_cast<uint32_t>(nearest));
    setReg(ctx, 11, static_cast<uint32_t>(now));
    if (g.ld32(view + 0xC0) == 2)
    {
        for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
        {
            if (g.ld32(node + 0x100) != 0)
                call(rdram, ctx, runtime, 0x142E80u, {node, obj});
        }
    }
    g.st32(0x338488u, g.ld32(0x338484u));
    ret(ctx, 0x340000u);
}
} // namespace fn_00143268

// ===== 0x143430 DrawShadowPass_143430 (was 00143430_DrawShadowPass_143430.cpp) =====
// 0x143430 DrawShadowPass_143430(obj): with a target to draw (+0x1B8) renders it into the light's view: +0x110
// is 1 for the object at 0x338480, else func_1451B0 (0x1451B0)'s answer. The raster is +0x1B8, or 0x338488 when set,
// or
// 0x33848C when 0x3384B0 is clear (render states through the function at 0x730FE8: 1 = raster, 6 / 8 = 1, 2 = 3, 10 =
// 7, 11 = 2; func_247F70 (0x247F70)(0xFF000000) first). The light's colour is the negated +0x20 / +0x24 / +0x28 of
// the
// camera +0x12C (func_1F3028 (0x1F3028)(+0x130, colours)); the view (+0x130) is built from the camera's matrix, a
// projection with 1 / tan(+0x174) and a fixed offset / half-scale matrix (func_2977F0 (0x2977F0) twice); then the
// world
// +0xF0 and the classes 8 / 7 are drawn (func_25EA78 (0x25EA78), func_25ECA0 (0x25ECA0)) with func_1F3018
// (0x1F3018)(4),
// the colours cleared and render state 2 set back to 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00143430 {
PS2X_DECOMP(0x143430, DrawShadowPass_143430, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x160);
    if (g.ld32(obj + 0x1B8) == 0)
    {
        ret(ctx, 0x340000u); // the lui of the globals' address, left in v0
        return;
    }
    if (g.ld32(0x338480u) == obj)
        g.st32(obj + 0x110, 1);
    else
        g.st32(obj + 0x110, call(rdram, ctx, runtime, 0x1451B0u));
    uint32_t raster = g.ld32(obj + 0x1B8);
    if (g.ld32(0x338488u) != 0)
        raster = g.ld32(0x338488u);
    if (g.ld32(0x3384B0u) == 0)
        raster = g.ld32(0x33848Cu);
    const uint32_t view = obj + 0x130;
    call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
    auto renderState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(0x730FE8u), {state, value});
    };
    renderState(1, raster);
    renderState(6, 1);
    renderState(8, 1);
    renderState(2, 3);
    renderState(10, 7);
    renderState(11, 2);
    const float zero = 0.0f, one = 1.0f;
    const uint32_t colours = frame.at(0);
    g.stf(colours + 0x30, zero);
    g.stf(colours + 0x34, zero);
    g.stf(colours + 0x38, zero);
    const uint32_t camera = g.ld32(obj + 0x12C);
    for (uint32_t c = 0; c < 3; ++c)
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.stf(colours + 0x10 * c + i, FPU_NEG_S(g.ldf(camera + 0x20 + 4 * c)));
    call(rdram, ctx, runtime, 0x1F3028u, {view, colours});
    const uint32_t matrix = frame.at(0x40), scale = frame.at(0x80), projection = frame.at(0xC0);
    call(rdram, ctx, runtime, 0x24B9F0u, {matrix, g.ld32(obj + 0x12C)});
    const float half = 0.5f, minusHalf = -0.5f;
    ctx->f[12] = g.ldf(obj + 0x174);
    // the matrix's free words, then the offset / half-scale matrix (rows of four)
    g.stf(matrix + 0x2C, zero);
    g.stf(matrix + 0x1C, zero);
    g.stf(matrix + 0xC, zero);
    g.stf(matrix + 0x3C, one);
    const float offsetRows[16] = {minusHalf, 0, 0, 0, 0, minusHalf, 0, 0, 0, 0, 0, one, half, half, one, 0};
    for (uint32_t i = 0; i < 16; ++i)
        g.stf(scale + 4 * i, offsetRows[i]);
    call(rdram, ctx, runtime, 0x26C680u);
    if (ctx->f[0] == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    ctx->f[0] = FPU_DIV_S(one, ctx->f[0]);
    const float projectionRows[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, one, one, 0, 0, 0, 0};
    for (uint32_t i = 0; i < 16; ++i)
        g.stf(projection + 4 * i, projectionRows[i]);
    g.stf(projection + 0x14, ctx->f[0]);
    g.stf(projection + 0, ctx->f[0]);
    call(rdram, ctx, runtime, 0x2977F0u, {view, projection, matrix});
    call(rdram, ctx, runtime, 0x2977F0u, {view, scale, view});
    call(rdram, ctx, runtime, 0x1F3018u, {4});
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(obj + 0xF0), 0xB, 0});
    call(rdram, ctx, runtime, 0x25ECA0u, {8, 7, 0});
    call(rdram, ctx, runtime, 0x1F3028u, {0, 0});
    (static_cast<void>(call(rdram, ctx, runtime, g.ld32(0x730FE8u), {2, 1})), retVoid(ctx));
}
} // namespace fn_00143430

// ===== 0x1436F0 DrawLightOnAtomic_1436F0 (was 001436f0_DrawLightOnAtomic_1436F0.cpp) =====
// 0x1436F0 DrawLightOnAtomic_1436F0(light, atomic): draws the light's (torch / projector) pool on one atomic as
// a projected-texture polygon. With a texture (+0x1B8, or the override *0x338488): one face of the atomic's
// bounding box (GetPluginCounter_21B3A8 of its geometry +0x18: the corners min, (min x, max y, min z), max,
// (max x, min y, max z)) put in the world by its frame's LTM (RwFrameGetLTM_226528, after UpdateKeyframe
// 254B80 when +0x4C bit 1; ModuleHookC_24EBE8 = transform points) is clipped (ClipPolygonToPlane_203488) to the
// plane in front of the light (+0x12C's at through +0x128's position), the camera frustum *0x730FC8 +0x94 (six
// planes, the first two pulled in by 0.01) and the light's cone (8 planes from its fov +0x174 (TanF_26C680)
// through rays every pi/4 from pi/8, Sinf26C590 / Cosf26C3A0, turned by CallCurrentHandler14_24EC68 into +0x12C's
// space). What is left (CopyRecords12_2036C0) is put into the camera's screen (fp +0x20: x * 512, y * 448 about
// the centre (2048), z 65535 from the near / far planes +0x80 / +0x84) and the light's texture space (+0x130,
// divided by depth) and sent as a GS triangle fan (PacketBegin_1E73E8, PacketAddQword_1E7438: PRIM 0x55, TEX1,
// then ST, RGBAQ (0x80404040, Q) and XYZ2 per vertex; FlushPacket_1E7280) with the render states saved and set
// through RwRenderStateGet / Set (*0x730FEC / *0x730FE8) and put back.PS2RECOMP-QUIRK: the compares follow IEEE rules
// as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001436f0 {
PS2X_DECOMP(0x1436F0, DrawLightOnAtomic_1436F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t light = arg(ctx, 0), atomic = arg(ctx, 1);
    const Frame frame(ctx, 0x540);
    const uint32_t corners = frame.at(0), points = frame.at(0x30), poly = frame.at(0xF0), plane = frame.at(0x1C0);
    const uint32_t edge = frame.at(0x1D0), rays = frame.at(0x200), dirs = frame.at(0x260), screen = frame.at(0x2C0);
    const uint32_t texSpace = frame.at(0x380), saved = frame.at(0x440), texAt = frame.at(0x460);
    const uint32_t device = 0x730FD8u;
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    auto clip = [&](uint32_t by) { call(rdram, ctx, runtime, 0x203488u, {poly, by}); };
    auto qword = [&](uint32_t reg, uint64_t data) {
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };

    uint32_t texture = g.ld32(light + 0x1B8);
    if (texture == 0)
    {
        retVoid(ctx);
        return;
    }
    if (g.ld32(0x338488u) != 0)
        texture = g.ld32(0x338488u);
    g.st32(texAt, texture);
    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {g.ld32(atomic + 4)});
    if ((g.ld32(atomic + 0x4C) & 2) != 0)
        call(rdram, ctx, runtime, 0x254B80u, {atomic});

    // one face of the bounding box, in the world
    const uint32_t box = call(rdram, ctx, runtime, 0x21B3A8u, {g.ld32(atomic + 0x18)});
    copy3(corners + 0x00, box + 4);
    g.stf(corners + 0x0C, g.ldf(box + 4));
    g.stf(corners + 0x10, g.ldf(box + 0x14));
    g.stf(corners + 0x14, g.ldf(box + 0xC));
    copy3(corners + 0x18, box + 0x10);
    g.stf(corners + 0x24, g.ldf(box + 0x10));
    g.stf(corners + 0x28, g.ldf(box + 8));
    g.stf(corners + 0x2C, g.ldf(box + 0x18));
    setReg64(ctx, 8, g.ldu64(box + 0x10)); // t0, t1: left from the copies
    setReg(ctx, 9, g.ld32(box + 0x18));
    call(rdram, ctx, runtime, 0x24EBE8u, {points, corners, 4, ltm});
    // the polygon to clip: four points, then the count at +0xC0
    for (uint32_t k = 0; k < 4; ++k)
        copy3(frame.at(0x1C0 + 0x10 * k), points + 0xC * k);
    g.st32(poly + 0xC0, 4);
    for (uint32_t k = 0; k < 4; ++k)
        copy3(poly + 0xC * k, frame.at(0x1C0 + 0x10 * k));

    // in front of the light
    const uint32_t at = g.ld32(light + 0x12C) + 0x20, from = g.ld32(light + 0x128) + 0x30;
    copy3(plane, at);
    {
        const float dx = FPU_MUL_S(g.ldf(plane), g.ldf(from)), dy = FPU_MUL_S(g.ldf(plane + 4), g.ldf(from + 4));
        const float d = FPU_ADD_S(FPU_ADD_S(dx, dy), FPU_MUL_S(g.ldf(plane + 8), g.ldf(from + 8)));
        g.stf(plane + 0xC, FPU_NEG_S(d));
    }
    clip(plane);
    // the camera frustum
    const uint32_t camera = g.ld32(0x730FC8u);
    g.st32(frame.at(0x464), dirs);
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t p = camera + 0x94 + 0x14 * i;
        g.stf(edge + 0, FPU_NEG_S(g.ldf(p + 0)));
        g.stf(edge + 4, FPU_NEG_S(g.ldf(p + 4)));
        g.stf(edge + 8, FPU_NEG_S(g.ldf(p + 8)));
        g.stf(edge + 0xC, g.ldf(p + 0xC));
        if (i < 2)
            g.stf(edge + 0xC, FPU_SUB_S(g.ldf(p + 0xC), asFloat(0x3C23D70Au))); // 0.01
        clip(edge);
    }

    // the light's cone: 8 rays every pi/4 from pi/8, scaled to the edge of its fov
    float angle = asFloat(0x3EC90FDAu); // pi/8
    const float step = asFloat(0x3F490FDAu); // pi/4
    ctx->f[12] = angle;
    call(rdram, ctx, runtime, 0x26C3A0u); // Cosf
    const float toEdge = FPU_DIV_S(1.0f, ctx->f[0]);
    ctx->f[12] = g.ldf(light + 0x174);
    call(rdram, ctx, runtime, 0x26C680u); // TanF
    const float spread = FPU_MUL_S(ctx->f[0], toEdge);
    for (uint32_t i = 0; i < 8; ++i)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C590u); // Sinf
        const float s = ctx->f[0];
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u); // Cosf
        angle = FPU_SUB_S(angle, step);
        g.stf(rays + 0xC * i + 0, FPU_MUL_S(s, spread));
        g.stf(rays + 0xC * i + 4, FPU_MUL_S(ctx->f[0], spread));
        g.stf(rays + 0xC * i + 8, 1.0f);
    }
    call(rdram, ctx, runtime, 0x24EC68u, {g.ld32(frame.at(0x464)), rays, 8, g.ld32(light + 0x12C)});
    for (uint32_t i = 0; i < 8; ++i)
    {
        // the plane through the light and two neighbouring rays (a x b)
        const uint32_t a = dirs + 0xC * i, b = dirs + 0xC * ((i + 1) % 8);
        const float nx = FPU_SUB_S(FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 8)), FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 4)));
        g.stf(edge + 0, nx);
        const float ny = FPU_SUB_S(FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 0)), FPU_MUL_S(g.ldf(a + 0), g.ldf(b + 8)));
        g.stf(edge + 4, ny);
        const float nz = FPU_SUB_S(FPU_MUL_S(g.ldf(a + 0), g.ldf(b + 4)), FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 0)));
        g.stf(edge + 8, nz);
        const uint32_t pos = g.ld32(light + 0x12C) + 0x30;
        const float d = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, g.ldf(pos)), FPU_MUL_S(ny, g.ldf(pos + 4))),
                                  FPU_MUL_S(nz, g.ldf(pos + 8)));
        g.stf(edge + 0xC, FPU_NEG_S(d));
        clip(edge);
    }
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2036C0u, {poly, points}));
    if (count == 0)
    {
        retVoid(ctx);
        return;
    }

    // render states: save, set
    static const uint32_t kStates[8] = {8, 6, 7, 9, 12, 20, 10, 11};
    for (uint32_t k = 0; k < 8; ++k)
        call(rdram, ctx, runtime, g.ld32(device + 0x14), {kStates[k], saved + 4 * k}); // RwRenderStateGet
    static const uint32_t kValues[8] = {0, 1, 2, 2, 1, 1, 2, 2};
    for (uint32_t k = 0; k < 8; ++k)
        call(rdram, ctx, runtime, g.ld32(device + 0x10), {kStates[k], kValues[k]}); // RwRenderStateSet
    call(rdram, ctx, runtime, g.ld32(device + 0x10), {1, g.ld32(texAt)});

    // to the screen and to the light's texture space
    call(rdram, ctx, runtime, 0x24EBE8u, {screen, points, static_cast<uint32_t>(count), camera + 0x20});
    call(rdram, ctx, runtime, 0x24EBE8u, {texSpace, points, static_cast<uint32_t>(count), light + 0x130});
    const float nearInv = FPU_DIV_S(1.0f, g.ldf(camera + 0x80));
    const float farInv = FPU_DIV_S(1.0f, g.ldf(camera + 0x84));
    if (count > 0)
    {
        const float range = FPU_SUB_S(farInv, nearInv);
        for (int32_t k = 0; k < count; ++k)
        {
            const uint32_t v = screen + 0xC * k, t = texSpace + 0xC * k;
            const float rz = FPU_DIV_S(1.0f, g.ldf(v + 8));
            const float x = FPU_SUB_S(FPU_MUL_S(g.ldf(v), rz), 0.5f);
            const float depth = FPU_DIV_S(FPU_SUB_S(rz, nearInv), range);
            g.stf(v, FPU_MUL_S(x, 512.0f));
            g.stf(v + 8, FPU_MUL_S(FPU_SUB_S(1.0f, depth), asFloat(0x477FFF00u))); // 65535
            g.stf(v + 4, FPU_MUL_S(FPU_SUB_S(FPU_MUL_S(g.ldf(v + 4), rz), 0.5f), 448.0f));
            g.stf(v, FPU_ADD_S(g.ldf(v), 2048.0f));
            g.stf(v + 4, FPU_ADD_S(g.ldf(v + 4), 2048.0f));
            g.stf(t, FPU_MUL_S(g.ldf(t), rz));
            g.stf(t + 4, FPU_MUL_S(g.ldf(t + 4), rz));
            g.stf(t + 8, FPU_MUL_S(g.ldf(t + 8), rz));
        }
    }

    // the GS triangle fan
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x00, 0x55);
    qword(0x14, 0x261);
    for (int32_t k = 0; k < count; ++k)
    {
        const uint32_t v = screen + 0xC * k, t = texSpace + 0xC * k;
        qword(0x02, static_cast<uint64_t>(g.ld32(t + 4)) << 32 | g.ld32(t));
        qword(0x01, static_cast<uint64_t>(g.ld32(t + 8)) << 32 | 0x80404040u);
        const int64_t z = cvtWS(g.ldf(v + 8));
        const int64_t y = cvtWS(FPU_MUL_S(g.ldf(v + 4), 16.0f));
        const int64_t x = cvtWS(FPU_MUL_S(g.ldf(v), 16.0f));
        qword(0x05, static_cast<uint64_t>(x) | static_cast<uint64_t>(y) << 16 | static_cast<uint64_t>(z) << 32);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    for (uint32_t k = 0; k < 8; ++k)
        call(rdram, ctx, runtime, g.ld32(device + 0x10), {kStates[k], g.ld32(saved + 4 * k)});
    retVoid(ctx);
}
} // namespace fn_001436f0

// ===== 0x143F48 RenderLightView_143F48 (was 00143f48_RenderLightView_143F48.cpp) =====
// 0x143F48 RenderLightView_143F48(light): draws the world as the light (a torch / projector, +0x12C its frame
// matrix, +0x174 its fov) sees it into a texture and post-processes it with GS packets. Only with +0x1A0 and
// *0x3384B0. Render states set through the device's RwRenderStateSet (*0x730FE8), SetGlobal33E970_1F3018 (3),
// SetDisplayParam247F70 (0xFF000000), SetGlobals33E974_1F3028. Pass 1: from the light's matrix nudged 0.005 along
// its at, flattened onto a plane (_2977F0 with the projection at sp+0xC0), the world is drawn (WorldForAllWithStats
// _25EA78, 3) into the raster *0x33848C (render state 1), whose CLUT is uploaded (GetPairAt6B416C_247788,
// PacketUploadClut247CF8, 0x6B51C0). Pass 2: with a perspective 1 / tan(fov / 2 style) (TanF_26C680) and the
// (-0.5, 0.5) bias matrix the world is drawn again and DrawWithState_1451B0 into +0x110. Then three GS packet
// passes over 16 strips of 0x200 (PacketBegin_1E73E8, PacketAddQword_1E7438 to the GS registers, FlushPacket
// _1E7280, PacketClearStrips247AA8) built from the frame registers at 0x6B34C0 / 0x6B34C8 / 0x6B34D8 / 0x6B34E0 /
// 0x6B3500, the states put back and *0x338480 = light.PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's
// FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00143f48 {
PS2X_DECOMP(0x143F48, RenderLightView_143F48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t light = arg(ctx, 0);
    const Frame frame(ctx, 0x200);
    const uint32_t view = frame.at(0), matrix = frame.at(0x40), bias = frame.at(0x80), project = frame.at(0xC0);
    const uint32_t lightFrame = frame.at(0x100), clut = frame.at(0x140);
    if (g.ld32(light + 0x1A0) == 0 || g.ld32(0x3384B0u) == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t device = 0x730FD8u;
    auto renderState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(device + 0x10), {state, value}); // RwRenderStateSet
    };
    // one GS register write: a1 holds the 64-bit data
    auto qword = [&](uint32_t reg, uint64_t data) {
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    auto put = [&](uint32_t at, std::initializer_list<float> values) {
        for (float v : values)
        {
            g.stf(at, v);
            at += 4;
        }
    };
    const uint64_t kTop = 0xFF00000000000000ull;

    call(rdram, ctx, runtime, 0x1F3018u, {3});
    call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
    renderState(6, 1);
    renderState(8, 1);
    renderState(2, 3);
    renderState(10, 5);
    renderState(11, 6);
    renderState(9, 2);
    renderState(1, g.ld32(0x338494u));
    call(rdram, ctx, runtime, 0x1F3028u, {view, 0});

    // pass 1: the light's matrix, nudged 0.005 along its at
    const uint32_t source = g.ld32(light + 0x12C);
    for (uint32_t o = 0; o < 0x40; o += 8)
        g.stu64(lightFrame + o, g.ldu64(source + o));
    const float k = asFloat(0x3BA3D70Au);
    const float ax = FPU_MUL_S(g.ldf(lightFrame + 0x20), k), ay = FPU_MUL_S(g.ldf(lightFrame + 0x24), k);
    const float az = FPU_MUL_S(g.ldf(lightFrame + 0x28), k);
    g.stf(lightFrame + 0x30, FPU_ADD_S(g.ldf(lightFrame + 0x30), ax));
    g.stf(lightFrame + 0x34, FPU_ADD_S(g.ldf(lightFrame + 0x34), ay));
    g.stf(lightFrame + 0x38, FPU_ADD_S(g.ldf(lightFrame + 0x38), az));
    call(rdram, ctx, runtime, 0x24B9F0u, {matrix, lightFrame});
    g.st32(frame.at(0x14C), 0x200);
    g.stf(matrix + 0x2C, 0.0f);
    g.stf(matrix + 0x1C, 0.0f);
    g.stf(matrix + 0x0C, 0.0f);
    g.stf(matrix + 0x3C, 1.0f);
    put(project, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f});
    g.st32(frame.at(0x148), 0x208);
    call(rdram, ctx, runtime, 0x2977F0u, {view, project, matrix});
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(light + 0xF0), 3, 0});
    renderState(9, 1);
    renderState(1, g.ld32(0x33848Cu));
    call(rdram, ctx, runtime, 0x2312A8u, {2, 0x42});
    call(rdram, ctx, runtime, 0x247788u, {g.ld32(0x33848Cu), clut, clut + 4});
    call(rdram, ctx, runtime, 0x247CF8u, {0x6B51C0u, g.ld32(clut) >> 5 & 0x3FFF, 0x100});

    // pass 2: the perspective and the texture bias
    call(rdram, ctx, runtime, 0x24B9F0u, {matrix, g.ld32(light + 0x12C)});
    ctx->f[12] = g.ldf(light + 0x174);
    g.stf(matrix + 0x2C, 0.0f);
    g.stf(matrix + 0x1C, 0.0f);
    g.stf(matrix + 0x0C, 0.0f);
    g.stf(matrix + 0x3C, 1.0f);
    put(bias, {-0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f, 1.0f, 0.0f});
    call(rdram, ctx, runtime, 0x26C680u); // TanF
    const float scale = FPU_DIV_S(1.0f, ctx->f[0]);
    ctx->f[0] = scale;
    put(project, {scale, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f});
    call(rdram, ctx, runtime, 0x2977F0u, {view, project, matrix});
    call(rdram, ctx, runtime, 0x2977F0u, {view, bias, view});
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(light + 0xF0), 3, 0});
    const uint32_t drawn = call(rdram, ctx, runtime, 0x1451B0u, {light});
    g.st32(light + 0x110, drawn);

    // GS pass 1 over 16 strips
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x4C, static_cast<uint64_t>(g.ld32(0x6B34C8u)) | kTop); // lwu: zero-extended
    qword(0x18, 0);
    qword(0x40, 0x01C0000002000000ull);
    qword(0x4E, g.ldu64(0x6B34C0u) | 0x100000000ull);
    qword(0x06, (g.ldu64(0x6B34C8u) & 0x1FF) << 5 | 0x1E64020000ull);
    qword(0x14, 0x261);
    qword(0x47, 0x30009);
    qword(0x00, 0x116);
    qword(0x01, 0x80000000ull);
    for (uint32_t i = 0; i < 16; ++i)
    {
        qword(0x03, 8 + 0x200 * i | 0x80000);
        qword(0x05, i << 9);
        const uint32_t a = g.ld32(frame.at(0x148));
        g.st32(frame.at(0x148), a + 0x200);
        qword(0x03, a | 0x1C080000u);
        const uint32_t b = g.ld32(frame.at(0x14C));
        g.st32(frame.at(0x14C), b + 0x200);
        qword(0x05, b | 0x1C000000u);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    call(rdram, ctx, runtime, 0x247AA8u, {0});

    // GS pass 2
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x4C, static_cast<uint64_t>(g.ld32(0x6B34C8u)) | kTop);
    qword(0x18, 0);
    qword(0x40, 0x01C0000002000000ull);
    qword(0x4E, g.ldu64(0x6B34C0u) | 0x100000000ull);
    qword(0x47, 0x30002);
    qword(0x00, 0x106);
    qword(0x01, 0x80808080ull);
    for (uint32_t i = 0; i < 16; ++i)
    {
        qword(0x05, i << 9);
        qword(0x05, (0x200 + 0x200 * i) | 0x1C000000u);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});

    // GS pass 3
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x06, (g.ldu64(0x6B34C8u) & 0x1FF) << 5 | 0x664020000ull);
    qword(0x14, 0x261);
    qword(0x47, 0x3000D);
    qword(0x00, 0x116);
    qword(0x01, 0x80000000ull);
    for (uint32_t i = 0; i < 16; ++i)
    {
        qword(0x03, (8 + 0x200 * i) | 0x80000);
        qword(0x05, i << 9);
        qword(0x03, (0x208 + 0x200 * i) | 0x1C080000u);
        qword(0x05, (0x200 + 0x200 * i) | 0x1C000000u);
    }
    qword(0x4A, 0);
    qword(0x4C, g.ld32(0x6B34C8u));
    qword(0x4E, g.ldu64(0x6B34C0u));
    qword(0x42, g.ldu64(0x6B3500u));
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    call(rdram, ctx, runtime, 0x247AA8u, {0});

    // put the frame back
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x4A, 0);
    qword(0x4C, static_cast<uint64_t>(g.ld32(0x6B34C8u)) | 0xFF000000ull);
    qword(0x4E, g.ldu64(0x6B34C0u));
    qword(0x42, g.ldu64(0x6B3500u));
    qword(0x18, g.ldu64(0x6B34D8u));
    qword(0x40, g.ldu64(0x6B34E0u));
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    renderState(1, g.ld32(0x338494u));
    renderState(1, 0);
    call(rdram, ctx, runtime, 0x1F3028u, {0, 0});
    renderState(2, 1);
    renderState(9, 2);
    g.st32(0x338480u, light);
    retVoid(ctx);
}
} // namespace fn_00143f48

// ===== 0x144740 DrawLightCone_144740 (was 00144740_DrawLightCone_144740.cpp) =====
// 0x144740 DrawLightCone_144740(cam, light): draws the light's cone as seen by the camera (only with +0x100 set and a
// texture at +0x1BC): a fan of 18 vertices (0x24 apart on the stack: position, colour bytes at +0xC, uv at +0x1C)
// from the
// light's position out 16 steps of pi/8 around, radius = sin(+0x174) * +0x178 at depth cos(+0x174) * +0x178, uv on a
// circle
// of 0.5 around (0.5, 0.5). The fan's grey is 255 * |the camera's "at" . the way to the light| (cvt.w.s), drawn twice
// (SendPacketToGs_247FA8 (0x247FA8), 0x12 vertices, kind 0x19; on failure _248250 (0x248250, 5) and
// ClearCurrentRecord48_248058 (0x248058)): once in the camera's matrix (+0x128) with that grey, once in the light's
// matrix
// moved to the camera's position with 255 minus it. The render states 8, 6, 7, 9, 0xC, 0x14, 0xA, 0xB are saved
// (*(0x730FD8 + 0x14)), set for the draw (*(0x730FD8 + 0x10)), with state 1 = the texture, and put
// back.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not
// 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00144740 {
PS2X_DECOMP(0x144740, DrawLightCone_144740, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), light = arg(ctx, 1);
    const Frame frame(ctx, 0x3E0);
    if (g.ld32(cam + 0x100) == 0 || g.ld32(cam + 0x1BC) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t verts = frame.at(0), dir = frame.at(0x290), grey = frame.at(0x2A0), dark = frame.at(0x2B0);
    const uint32_t tmp = frame.at(0x2C0), matrix = frame.at(0x2D0), saved = frame.at(0x310);
    const uint32_t lightM = g.ld32(light + 4) + 0x10;
    // how straight the camera looks at the light
    {
        const uint32_t view = g.ld32(cam + 0x128);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dir + o, FPU_SUB_S(g.ldf(lightM + 0x30 + o), g.ldf(view + 0x30 + o)));
    }
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const uint32_t view = g.ld32(cam + 0x128);
    const float dx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(view + 0x20)), dy = FPU_MUL_S(g.ldf(dir + 4), g.ldf(view + 0x24));
    const float dz = FPU_MUL_S(g.ldf(dir + 8), g.ldf(view + 0x28));
    float facing = FPU_MUL_S(FPU_ADD_S(FPU_ADD_S(dx, dy), dz), 255.0f);
    if (setCC(ctx, FPU_C_LT_S(facing, 0.0f)))
        facing = FPU_NEG_S(facing);
    const int32_t light8 = cvtWS(facing), dark8 = cvtWS(FPU_SUB_S(255.0f, facing));
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st8(grey + i, static_cast<uint8_t>(light8));
        g.st8(dark + i, static_cast<uint8_t>(dark8));
    }
    // save the render states, then set them for the draw
    const uint32_t states = 0x730FD8u;
    static const uint32_t kStates[8] = {8, 6, 7, 9, 0xC, 0x14, 0xA, 0xB};
    static const uint32_t kValues[8] = {0, 1, 2, 2, 1, 1, 2, 2};
    setReg(ctx, 6, static_cast<uint32_t>(light8)); // a2: left
    for (uint32_t i = 0; i < 8; ++i)
        call(rdram, ctx, runtime, g.ld32(states + 0x14), {kStates[i], saved + 4 * i});
    for (uint32_t i = 0; i < 8; ++i)
        call(rdram, ctx, runtime, g.ld32(states + 0x10), {kStates[i], kValues[i]});
    call(rdram, ctx, runtime, g.ld32(states + 0x10), {1, g.ld32(cam + 0x1BC)});
    // the fan's centre
    g.stf(tmp + 0, 0.0f);
    g.stf(tmp + 4, 0.0f);
    g.stf(tmp + 8, 0.0f);
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(verts + o, g.ld32(tmp + o));
    const float kHalf = 0.5f, kStep = asFloat(0x3EC90FDAu);
    g.stf(verts + 0x1C, kHalf);
    g.stf(verts + 0x20, kHalf);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(verts + 0xC + i, g.ld8(grey + i));
    const float spread = g.ldf(cam + 0x174);
    ctx->f[12] = spread;
    call(rdram, ctx, runtime, 0x26C590u);
    const float radius = FPU_MUL_S(ctx->f[0], g.ldf(cam + 0x178));
    ctx->f[12] = spread;
    call(rdram, ctx, runtime, 0x26C3A0u);
    const float depth = FPU_MUL_S(ctx->f[0], g.ldf(cam + 0x178));
    float angle = FPU_MUL_S(g.ldf(view + 0x24), 7.5f), uvAngle = 0.0f;
    // the 17 rim vertices
    for (uint32_t k = 0; k < 17; ++k)
    {
        const uint32_t v = verts + 0x24 + 0x24 * k;
        ctx->f[12] = angle;
        uvAngle = FPU_ADD_S(uvAngle, kStep);
        call(rdram, ctx, runtime, 0x26C590u);
        const float s = ctx->f[0];
        ctx->f[12] = angle;
        angle = FPU_ADD_S(angle, kStep);
        call(rdram, ctx, runtime, 0x26C3A0u);
        g.stf(tmp + 0, FPU_MUL_S(s, radius));
        g.stf(tmp + 8, depth);
        g.stf(tmp + 4, FPU_MUL_S(ctx->f[0], radius));
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(v + o, g.ld32(tmp + o));
        setReg64(ctx, 6, g.ld64(tmp)); // a2 / a3: left by the copy
        setReg(ctx, 7, g.ld32(tmp + 8));
        ctx->f[12] = uvAngle;
        call(rdram, ctx, runtime, 0x26C590u);
        const float us = ctx->f[0];
        ctx->f[12] = uvAngle;
        call(rdram, ctx, runtime, 0x26C3A0u);
        g.stf(v + 0x1C, FPU_ADD_S(FPU_MUL_S(us, kHalf), kHalf));
        g.stf(v + 0x20, FPU_ADD_S(FPU_MUL_S(ctx->f[0], kHalf), kHalf));
        for (uint32_t i = 0; i < 4; ++i)
            g.st8(v + 0xC + i, g.ld8(grey + i));
    }
    // once in the camera's matrix
    if (call(rdram, ctx, runtime, 0x247FA8u, {verts, 0x12, g.ld32(cam + 0x128), 0x19}) != 0)
    {
        call(rdram, ctx, runtime, 0x248250u, {5});
        call(rdram, ctx, runtime, 0x248058u);
    }
    // once in the light's matrix at the camera's position, darker
    {
        const uint32_t eye = g.ld32(cam + 0x128);
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.st64(matrix + o, g.ld64(lightM + o));
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(matrix + 0x30 + o, g.ld32(eye + 0x30 + o));
        setReg64(ctx, 8, g.ld64(eye + 0x30)); // t0: left by the copy
        for (uint32_t k = 0; k < 18; ++k)
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(verts + 0xC + 0x24 * k + i, g.ld8(dark + i));
    }
    if (call(rdram, ctx, runtime, 0x247FA8u, {verts, 0x12, matrix, 0x19}) != 0)
    {
        call(rdram, ctx, runtime, 0x248250u, {5});
        call(rdram, ctx, runtime, 0x248058u);
    }
    // put the render states back
    for (uint32_t i = 0; i < 8; ++i)
        call(rdram, ctx, runtime, g.ld32(states + 0x10), {kStates[i], g.ld32(saved + 4 * i)});
    retVoid(ctx);
}
} // namespace fn_00144740

// ===== 0x144CC0 BuildViewVolume_144CC0 (was 00144cc0_BuildViewVolume_144CC0.cpp) =====
// 0x144CC0 BuildViewVolume_144CC0(cam): builds the camera's view volume as a mesh in a builder on the stack
// (ResetBuffers_1F2330 (0x1F2330) ... DtorKeepMaxima_33E954_1F2360 (0x1F2360, 2)): an 8-sided cone from the camera
// position (the matrix at +0x12C, position +0x30) out to 20 units, its width from the angle at +0x174
// (TanF_26C680 (0x26C680) / Cosf26C3A0_26C3A0 (0x26C3A0) of pi/8, Sinf26C590_26C590 (0x26C590)), its 8 rim points
// moved
// by the camera matrix (ModuleHookC_24EBE8 (0x24EBE8)) and added as vertices (FindNearOr1F24F8_1F2460 (0x1F2460)), 8
// side faces and the rim as one face (TakeBlock1D10_1F2608 (0x1F2608), AddUnique_1F2558_1F2280 (0x1F2280)); then cut
// by
// planes (0x1F1C98): the near plane (the matrix's "at" through the point at +0x128 +0x30), the 6 planes whose normals
// are
// at 0x690DB8 and distances at the room's (0x33870C +0xC) +0x114, each pushed out by 0.05, and the 6 planes of the
// view
// at 0x730FC8 +0x94 (0x14 apart) turned around, the first two pulled in by 0.01. BuildMesh_1F18B8_1F18B8 (0x1F18B8)
// writes the result (0x6B55C8, 0x3384C0, 0x6BE268, 0x3384C4). Then +0x1C4 is cleared when +0x1D0 is set, else
// +0x1A8.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not
// 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00144cc0 {
PS2X_DECOMP(0x144CC0, BuildViewVolume_144CC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const Frame frame(ctx, 0x2960);
    const uint32_t mesh = frame.at(0);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    call(rdram, ctx, runtime, 0x1F2330u, {mesh});
    const float kEighth = asFloat(0x3EC90FDAu), kQuarter = asFloat(0x3F490FDAu), kFar = 20.0f;
    // the rim's radius at 20 units: tan(the angle) / cos(pi/8) * 20
    ctx->f[12] = kEighth;
    call(rdram, ctx, runtime, 0x26C3A0u);
    if (ctx->f[0] == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float invCos = FPU_DIV_S(1.0f, ctx->f[0]);
    ctx->f[12] = g.ldf(cam + 0x174);
    call(rdram, ctx, runtime, 0x26C680u);
    const float radius = FPU_MUL_S(FPU_MUL_S(ctx->f[0], invCos), kFar);
    // 8 rim points, from pi/8 on in steps of -pi/4
    const uint32_t rim = frame.at(0x2730), moved = frame.at(0x2790), ids = frame.at(0x27F0);
    float angle = kEighth;
    for (uint32_t i = 0; i < 8; ++i)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C590u);
        const float s = ctx->f[0];
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u);
        const float c = ctx->f[0];
        angle = FPU_SUB_S(angle, kQuarter);
        g.stf(rim + 12 * i + 0, FPU_MUL_S(s, radius));
        g.stf(rim + 12 * i + 4, FPU_MUL_S(c, radius));
        g.stf(rim + 12 * i + 8, kFar);
    }
    call(rdram, ctx, runtime, 0x24EBE8u, {moved, rim, 8, g.ld32(cam + 0x12C)});
    const uint32_t apex = call(rdram, ctx, runtime, 0x1F2460u, {mesh, g.ld32(cam + 0x12C) + 0x30});
    for (uint32_t i = 0; i < 8; ++i)
        g.st32(ids + 4 * i, call(rdram, ctx, runtime, 0x1F2460u, {mesh, moved + 12 * i}));
    // the sides: apex, rim i, rim i + 1
    for (int32_t i = 0; i < 8; ++i)
    {
        const int32_t next = (i + 1) % 8;
        const uint32_t face = call(rdram, ctx, runtime, 0x1F2608u, {mesh});
        call(rdram, ctx, runtime, 0x1F2280u, {face, apex, g.ld32(ids + 4 * i)});
        call(rdram, ctx, runtime, 0x1F2280u, {face, g.ld32(ids + 4 * i), g.ld32(ids + 4 * next)});
        call(rdram, ctx, runtime, 0x1F2280u, {face, g.ld32(ids + 4 * next), apex});
    }
    // the far end: the rim backwards
    const uint32_t end = call(rdram, ctx, runtime, 0x1F2608u, {mesh});
    for (int32_t i = 7; i >= 0; --i)
    {
        const int32_t prev = i - 1 >= 0 ? i - 1 : 7;
        call(rdram, ctx, runtime, 0x1F2280u, {end, g.ld32(ids + 4 * i), g.ld32(ids + 4 * prev)});
    }
    // the near plane: the camera's "at" through the point at +0x128 +0x30
    const uint32_t nearPlane = frame.at(0x2810), plane = frame.at(0x2820), pushed = frame.at(0x2870);
    g.st32(frame.at(0x2880), nearPlane);
    g.st32(frame.at(0x2884), plane);
    {
        const uint32_t m = g.ld32(cam + 0x12C), from = g.ld32(cam + 0x128);
        copy3(nearPlane, m + 0x20);
        setReg(ctx, 7, g.ld32(m + 0x28)); // a3: left by the copy
        const float px = g.ldf(from + 0x30), py = g.ldf(from + 0x34), pz = g.ldf(from + 0x38);
        const float xy = FPU_ADD_S(FPU_MUL_S(g.ldf(nearPlane + 0), px), FPU_MUL_S(g.ldf(nearPlane + 4), py));
        const float d = FPU_ADD_S(xy, FPU_MUL_S(g.ldf(nearPlane + 8), pz));
        g.stf(nearPlane + 0xC, FPU_NEG_S(d));
        call(rdram, ctx, runtime, 0x1F1C98u, {mesh, g.ld32(frame.at(0x2880)), 0});
    }
    // the room's 6 planes, each pushed out by 0.05
    const uint32_t room = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (room != 0)
    {
        // 0x48 bytes of normals (0x690DB8 is 8-byte aligned, so the original's unaligned copy never runs)
        const uint32_t normals = 0x690DB8u, to = g.ld32(frame.at(0x2884));
        for (uint32_t o = 0; o < 0x48; o += 8)
            g.st64(to + o, g.ld64(normals + o));
        setReg64(ctx, 7, g.ld64(normals + 0x28)); // a3: left by the copy
        const uint32_t dist = room + 0x114;
        for (uint32_t k = 0; k < 6; ++k)
        {
            copy3(pushed, plane + 12 * k);
            setReg64(ctx, 8, g.ld64(pushed)); // t0 / t1: left by the copy
            setReg(ctx, 9, g.ld32(pushed + 8));
            g.stf(pushed + 0xC, FPU_ADD_S(g.ldf(dist + 4 * k), asFloat(0x3D4CCCCDu)));
            call(rdram, ctx, runtime, 0x1F1C98u, {mesh, pushed, 0});
        }
    }
    // the view's 6 planes turned around, the first two pulled in by 0.01
    const uint32_t view = g.ld32(0x730FC8u) + 0x94;
    for (uint32_t k = 0; k < 6; ++k)
    {
        const uint32_t from = view + 0x14 * k;
        g.stf(plane + 0x0, FPU_NEG_S(g.ldf(from + 0x0)));
        g.stf(plane + 0x4, FPU_NEG_S(g.ldf(from + 0x4)));
        g.stf(plane + 0x8, FPU_NEG_S(g.ldf(from + 0x8)));
        const float d = g.ldf(from + 0xC);
        g.stf(plane + 0xC, d);
        if (k < 2)
            g.stf(plane + 0xC, FPU_SUB_S(d, asFloat(0x3C23D70Au)));
        call(rdram, ctx, runtime, 0x1F1C98u, {mesh, g.ld32(frame.at(0x2884)), 0});
    }
    call(rdram, ctx, runtime, 0x1F18B8u, {mesh, 0x6B55C8u, 0x3384C0u, 0x6BE268u, 0x3384C4u});
    if (g.ld32(cam + 0x1D0) != 0)
        g.st32(cam + 0x1C4, 0);
    else
        g.st32(cam + 0x1A8, 0);
    call(rdram, ctx, runtime, 0x1F2360u, {mesh, 2});
    retVoid(ctx);
}
} // namespace fn_00144cc0

// ===== 0x1451B0 DrawWithState_1451B0 (was 001451b0_DrawWithState_1451B0.cpp) =====
// 0x1451B0 DrawWithState_1451B0(): the render states 8, 6, 0x14, 0xA and 0xB are saved (*(0x730FD8 + 0x14)(state,
// &slot)) and set for the draw (*(0x730FD8 + 0x10): 8 = 0, 6 = 1, 7 = 2, 9 = 2, 0xC = 1, 0x14 = 2, 0xA = 2, 0xB = 2,
// 1 = 0,
// 0x14 = 2); func_247F70 (0x247F70)(0xFFFFFF); the *0x3384C0 records 0x6B55C8 are drawn (func_247FA8
// (0x247FA8)(0x6B55C8,
// n, 0, 0x18), then, when that says yes, func_2480A8 (0x2480A8)(3, 0x6BE268, *0x3384C4) and func_248058 (0x248058));
// their
// +0xC words (0x24 apart) are cleared, state 0x14 = 3 and they are drawn again; the saved states are put back;
// returns 0
#include "ps2x_decomp.h"
namespace fn_001451b0 {
PS2X_DECOMP(0x1451B0, DrawWithState_1451B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t saved = frame.at(0);
    const uint32_t table = 0x730FD8u, records = 0x6B55C8u;
    auto get = [&](uint32_t state, uint32_t slot)
    {
        const uint32_t hook = g.ld32(table + 0x14);
        setReg(ctx, 2, hook);
        call(rdram, ctx, runtime, hook, {state, slot});
    };
    auto set = [&](uint32_t state, uint32_t value)
    {
        const uint32_t hook = g.ld32(table + 0x10);
        setReg(ctx, 2, hook);
        call(rdram, ctx, runtime, hook, {state, value});
    };
    auto draw = [&]()
    {
        if (call(rdram, ctx, runtime, 0x247FA8u, {records, g.ld32(0x3384C0u), 0, 0x18}) != 0)
        {
            call(rdram, ctx, runtime, 0x2480A8u, {3, 0x6BE268u, g.ld32(0x3384C4u)});
            call(rdram, ctx, runtime, 0x248058u);
        }
    };
    get(8, saved);
    get(6, saved + 4);
    get(0x14, saved + 8);
    get(0xA, saved + 0xC);
    get(0xB, saved + 0x10);
    set(8, 0);
    set(6, 1);
    set(7, 2);
    set(9, 2);
    set(0xC, 1);
    set(0x14, 2);
    set(0xA, 2);
    set(0xB, 2);
    set(1, 0);
    set(0x14, 2);
    call(rdram, ctx, runtime, 0x247F70u, {0xFFFFFFu});
    draw();
    const int32_t n = static_cast<int32_t>(g.ld32(0x3384C0u));
    for (int32_t i = 0; i < n; ++i)
        for (uint32_t b = 0; b < 4; ++b)
            g.st8(records + 0xC + 0x24 * i + b, 0);
    set(0x14, 3);
    draw();
    set(8, g.ld32(saved));
    set(6, g.ld32(saved + 4));
    set(0x14, g.ld32(saved + 8));
    set(0xA, g.ld32(saved + 0xC));
    set(0xB, g.ld32(saved + 0x10));
    ret(ctx, 0);
}
} // namespace fn_001451b0

// ===== 0x145418 DrawSunGlare_145418 (was 00145418_DrawSunGlare_145418.cpp) =====
// 0x145418 DrawSunGlare_145418(cam): the sun's glare (only with +0x100 and +0x1C0 set). +0x18C (how straight the
// camera
// looks at the sun) starts at 0. The sun is the view's (0x730FC8) object +4; when the camera's "at" (+0x128 +0x20)
// points at
// it by more than 0.001, the camera position goes through the camera matrix and the view's (+0x20) to the screen
// (ModuleHook8_24EBA8 (0x24EBA8)): +0x194 / +0x198 = x * 512 / depth, y * 448 / depth. On screen (0..512, 0..448,
// depth at
// least 0.01) +0x18C keeps the dot, and with render states set (*(0x730FD8 + 0x10): 8 = 0, 7 = 2, 9 = 2, 0xC = 1,
// 0x14 = 1,
// 0xA = 2, 0xB = 2, 1 = 0, 6 = 0) a quad round the sun (its right and up times depth * 0.03, from the camera
// position) is
// drawn twice (SendPacketToGs_247FA8 (0x247FA8), 4 vertices, kind 0x18; on failure _248250 (0x248250, 5) and
// ClearCurrentRecord48_248058 (0x248058)): black and clear, then with state 6 = 1 black and solid. Then the glare
// itself
// (DrawFullScreen_1E7AA8_1E7AA8 (0x1E7AA8) with 0x33E780 and +0x10C at that screen point) and the states put back
// (8 = 1, 6 = 1, 7 = 2, 9 = 2, 0xA = 5, 0xB = 6).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00145418 {
PS2X_DECOMP(0x145418, DrawSunGlare_145418, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const Frame frame(ctx, 0x190);
    g.st32(cam + 0x18C, 0);
    if (g.ld32(cam + 0x100) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(cam + 0x1C0) == 0)
    {
        ret(ctx, 0x730000u); // v0: left from a lui
        return;
    }
    const uint32_t view = g.ld32(0x730FC8u), sun = g.ld32(view + 4), sunM = sun + 0x10;
    const uint32_t dir = frame.at(0), origin = frame.at(0x10), world = frame.at(0x20), screen = frame.at(0x30);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(dir + o, FPU_SUB_S(g.ldf(sunM + 0x30 + o), g.ldf(g.ld32(cam + 0x128) + 0x30 + o)));
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const uint32_t camM = g.ld32(cam + 0x128);
    const float dx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(camM + 0x20)), dy = FPU_MUL_S(g.ldf(dir + 4), g.ldf(camM + 0x24));
    const float dz = FPU_MUL_S(g.ldf(dir + 8), g.ldf(camM + 0x28));
    const float facing = FPU_ADD_S(FPU_ADD_S(dx, dy), dz);
    ctx->f[0] = dz; // f0: left
    if (setCC(ctx, FPU_C_LE_S(facing, asFloat(0x3A83126Fu))))
    {
        retVoid(ctx);
        return;
    }
    // to the screen
    g.stf(origin + 8, 0.0f);
    g.stf(origin + 4, 0.0f);
    g.stf(origin + 0, 0.0f);
    call(rdram, ctx, runtime, 0x24EBA8u, {world, origin, camM});
    call(rdram, ctx, runtime, 0x24EBA8u, {screen, world, view + 0x20});
    const float depth = g.ldf(screen + 8);
    ctx->f[0] = asFloat(0x3C23D70Au); // f0: left
    if (setCC(ctx, FPU_C_LT_S(depth, ctx->f[0])))
    {
        g.stf(cam + 0x18C, 0.0f);
        retVoid(ctx);
        return;
    }
    const float inv = FPU_DIV_S(1.0f, depth);
    float sx = FPU_MUL_S(FPU_MUL_S(g.ldf(screen + 0), inv), 256.0f);
    float sy = FPU_MUL_S(FPU_MUL_S(g.ldf(screen + 4), inv), 224.0f);
    sx = FPU_ADD_S(sx, sx);
    sy = FPU_ADD_S(sy, sy);
    ctx->f[0] = 224.0f; // f0: left
    g.stf(cam + 0x194, sx);
    g.stf(cam + 0x198, sy);
    if (setCC(ctx, FPU_C_LT_S(sx, 0.0f)) || setCC(ctx, FPU_C_LT_S(sy, 0.0f)))
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = 512.0f;
    if (setCC(ctx, FPU_C_LE_S(512.0f, sx)))
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = 448.0f;
    if (setCC(ctx, FPU_C_LE_S(448.0f, sy)))
    {
        retVoid(ctx);
        return;
    }
    g.stf(cam + 0x18C, facing);
    const uint32_t states = 0x730FD8u;
    auto state = [&](uint32_t which, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(states + 0x10), {which, value});
    };
    state(8, 0);
    state(7, 2);
    state(9, 2);
    state(0xC, 1);
    state(0x14, 1);
    state(0xA, 2);
    state(0xB, 2);
    state(1, 0);
    state(6, 0);
    // a quad round the sun: up, right, down, left of the camera position
    const float size = FPU_MUL_S(g.ldf(screen + 8), asFloat(0x3CF5C28Fu));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(origin + o, g.ld32(g.ld32(cam + 0x128) + 0x30 + o));
    const uint32_t right = frame.at(0xD0), up = frame.at(0xE0), tmp = frame.at(0xF0), quad = frame.at(0x40);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(right + o, FPU_MUL_S(g.ldf(sunM + o), size));
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(up + o, FPU_MUL_S(g.ldf(sunM + 0x10 + o), size));
    auto corner = [&](uint32_t k, uint32_t by, bool add) {
        for (uint32_t o = 0; o < 12; o += 4)
        {
            const float a = g.ldf(origin + o), b = g.ldf(by + o);
            g.stf(tmp + o, add ? FPU_ADD_S(a, b) : FPU_SUB_S(a, b));
        }
        const uint32_t v = quad + 0x24 * k;
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(v + o, g.ld32(tmp + o));
        for (uint32_t i = 0; i < 4; ++i)
            g.st8(v + 0xC + i, 0);
    };
    corner(0, up, true);
    corner(1, right, true);
    corner(2, up, false);
    corner(3, right, false);
    auto draw = [&]() {
        if (call(rdram, ctx, runtime, 0x247FA8u, {quad, 4, 0, 0x18}) != 0)
        {
            call(rdram, ctx, runtime, 0x248250u, {5});
            call(rdram, ctx, runtime, 0x248058u);
        }
    };
    draw();
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t c = quad + 0x24 * k + 0xC;
        g.st8(c + 0, 0);
        g.st8(c + 1, 0);
        g.st8(c + 2, 0);
        g.st8(c + 3, 0xFF);
    }
    state(6, 1);
    draw();
    ctx->f[13] = g.ldf(cam + 0x198);
    ctx->f[12] = g.ldf(cam + 0x194);
    call(rdram, ctx, runtime, 0x1E7AA8u, {g.ld32(0x33E780u), g.ld32(cam + 0x10C)});
    state(8, 1);
    state(6, 1);
    state(7, 2);
    state(9, 2);
    state(0xA, 5);
    state(0xB, 6);
    retVoid(ctx);
}
} // namespace fn_00145418

// ===== 0x1459D0 DrawScreenOverlays_1459D0 (was 001459d0_DrawScreenOverlays_1459D0.cpp) =====
// 0x1459D0 DrawScreenOverlays_1459D0(fx, camera): draws the screen-space overlays as RwIm2D quads (0x40-byte
// vertices on the stack: x, y, z = the camera's near plane +0x80, u, v, 1/z, r, g, b, a). 1. The lens flare, while
// +0x18C > 0: each of its 8 elements (+0x68 + 0x10 i: offset, texture slot, size, alpha) with alpha * 255 * +0x18C
// over 0 is a quad along the line from the screen centre (256, 224) through the light's screen point +0x194 /
// +0x198, its size * 50 * 1.647 high and 0.857 (0.643 when the camera manager *0x33830C +0x198) of that wide, the
// slot picking a quarter of the texture, its alpha clamped to 255. They are drawn twice by RwIm2DRenderIndexed
// Primitive (*0x730FFC, triangles): first as a mask (texture *0x33E730 via Global33E730_1E4788, each vertex given
// v = (+0x10C + 0.5) / 8, 0.5 and black) and then with the texture +0x1C0 (SetDisplayParam247F70 0xFF000000 around
// it). 2. With *0x3384A8 the full-screen 256 x 256 quad of the raster *0x33848C (its CLUT uploaded first:
// GetPairAt6B416C_247788, PacketUploadClut247CF8). 3. With *0x3384AC the 128 x 64 quad at (16, 32) of
// *0x33E730. Each sets its render states through RwRenderStateSet (*0x730FE8) and draws with RwIm2DRender
// Primitive (*0x730FF8, a strip of 4).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN
// never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001459d0 {
PS2X_DECOMP(0x1459D0, DrawScreenOverlays_1459D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0), camera = arg(ctx, 1);
    const Frame frame(ctx, 0x1130);
    const uint32_t quads = frame.at(0), copy = frame.at(0x800), indices = frame.at(0x1000), clut = frame.at(0x1060);
    const uint32_t device = 0x730FD8u;
    auto renderState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(device + 0x10), {state, value}); // RwRenderStateSet
    };
    // one vertex: x, y, z, u, v, 1/z, the colour (r = g = b) and a
    auto vertex = [&](uint32_t at, float x, float y, float z, float u, float v, float rz, float c, float a) {
        g.stf(at + 0, x);
        g.stf(at + 4, y);
        g.stf(at + 8, z);
        g.stf(at + 0x10, u);
        g.stf(at + 0x14, v);
        g.stf(at + 0x18, rz);
        g.stf(at + 0x20, c);
        g.stf(at + 0x24, c);
        g.stf(at + 0x28, c);
        g.stf(at + 0x2C, a);
    };
    auto commonStates = [&]() {
        renderState(6, 0);
        renderState(8, 0);
        renderState(7, 2);
        renderState(9, 2);
        renderState(12, 1);
        renderState(20, 1);
    };

    // 1. the lens flare
    ctx->f[0] = 0.0f;
    const float strength = g.ldf(fx + 0x18C);
    if (setCC(ctx, FPU_C_LT_S(0.0f, strength)))
    {
        const float nearZ = g.ldf(g.ld32(camera + 0xC) + 0x80);
        const float alphaScale = FPU_MUL_S(strength, 255.0f);
        const float rz = FPU_DIV_S(1.0f, nearZ);
        const float cx = 256.0f, cy = 224.0f;
        const float aspect = g.ld32(g.ld32(0x33830Cu) + 0x198) != 0 ? asFloat(0x3F24924Au) : asFloat(0x3F5B6DB7u);
        const float height = asFloat(0x3FD2D2D3u);
        // the game leaves these in f11..f19 for the render state calls
        ctx->f[12] = 0.25f;
        ctx->f[13] = 1.0f;
        ctx->f[14] = cy;
        ctx->f[15] = cx;
        ctx->f[16] = aspect;
        ctx->f[17] = alphaScale;
        ctx->f[18] = height;
        ctx->f[19] = 50.0f;
        uint32_t count = 0, at = quads, index = indices, first = 0;
        for (uint32_t i = 0; i < 8; ++i)
        {
            const uint32_t e = fx + 0x68 + 0x10 * i;
            ctx->f[0] = FPU_MUL_S(alphaScale, g.ldf(e + 0xC));
            int32_t alpha = cvtWS(ctx->f[0]);
            if (alpha <= 0)
                continue;
            if (alpha >= 0x100)
                alpha = 0xFF;
            const float along = FPU_NEG_S(g.ldf(e));
            const float slot = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(e + 4)));
            const float x = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(g.ldf(fx + 0x194), cx), along), cx);
            const float y = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(g.ldf(fx + 0x198), cy), along), cy);
            const float h = FPU_MUL_S(FPU_MUL_S(g.ldf(e + 8), 50.0f), height);
            const float w = FPU_MUL_S(h, aspect);
            const float u0 = FPU_MUL_S(slot, 0.25f), u1 = FPU_ADD_S(u0, 0.25f);
            const float top = FPU_SUB_S(y, h), left = FPU_SUB_S(x, w);
            const float right = FPU_ADD_S(x, w), bottom = FPU_ADD_S(y, h);
            const float c = FPU_CVT_S_W(alpha);
            ctx->f[0] = c;
            // u runs 0..1 across, v picks the slot (a quarter of the texture)
            vertex(at + 0x00, left, top, nearZ, 0.0f, u0, rz, c, 255.0f);
            vertex(at + 0x40, right, top, nearZ, 1.0f, u0, rz, c, 255.0f);
            vertex(at + 0x80, right, bottom, nearZ, 1.0f, u1, rz, c, 255.0f);
            vertex(at + 0xC0, left, bottom, nearZ, 0.0f, u1, rz, c, 255.0f);
            at += 0x100;
            const uint16_t ix[6] = {0, 1, 2, 0, 2, 3};
            for (uint32_t k = 0; k < 6; ++k)
                g.st16(index + 2 * k, static_cast<uint16_t>(first + ix[k]));
            index += 0xC;
            first += 4;
            ++count;
        }
        // registers the loop leaves for the first render state call
        setReg(ctx, 6, index);
        setReg(ctx, 7, fx + 0xF0);
        setReg(ctx, 8, first);
        setReg(ctx, 9, fx + 0xEC);
        setReg(ctx, 10, fx + 0xF4);
        setReg(ctx, 11, 8);
        if (count != 0)
        {
            const uint32_t vertices = count * 4, triangles = count * 6;
            commonStates();
            renderState(10, 2);
            renderState(11, 2);
            renderState(1, call(rdram, ctx, runtime, 0x1E4788u));
            for (uint32_t o = 0; o < 0x800; o += 8)
                g.stu64(copy + o, g.ldu64(quads + o));
            // the mask pass: black, v from +0x10C
            const float v = FPU_MUL_S(FPU_ADD_S(FPU_CVT_S_W(static_cast<int32_t>(g.ld32(fx + 0x10C))), 0.5f), 0.125f);
            ctx->f[0] = v;
            for (uint32_t k = 0; k < vertices; ++k)
            {
                const uint32_t p = copy + 0x40 * k;
                g.stf(p + 0x10, v);
                g.stf(p + 0x14, 0.5f);
                g.st32(p + 0x20, 0);
                g.st32(p + 0x24, 0);
                g.st32(p + 0x28, 0);
                g.stf(p + 0x2C, 255.0f);
            }
            setReg64(ctx, 6, g.ldu64(quads + 0x7F0)); // a2: the last 16-byte copy leaves the vertices' end there
            renderState(10, 5);
            call(rdram, ctx, runtime, g.ld32(device + 0x24), {3, copy, vertices, indices, triangles});
            call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
            renderState(10, 7);
            renderState(11, 2);
            renderState(1, g.ld32(fx + 0x1C0));
            call(rdram, ctx, runtime, g.ld32(device + 0x24), {3, quads, vertices, indices, triangles});
            call(rdram, ctx, runtime, 0x247F70u, {0});
        }
    }

    // 2. the full-screen raster
    if (g.ld32(0x3384A8u) != 0)
    {
        const float nearZ = g.ldf(g.ld32(camera + 0xC) + 0x80);
        call(rdram, ctx, runtime, 0x247788u, {g.ld32(0x33848Cu), clut, clut + 4});
        const float rz = FPU_DIV_S(1.0f, nearZ);
        call(rdram, ctx, runtime, 0x247CF8u, {0x6B51C0u, g.ld32(clut) >> 5 & 0x3FFF, 0x100});
        vertex(quads + 0x00, 0.0f, 0.0f, nearZ, 0.0f, 0.0f, rz, 256.0f, 255.0f);
        vertex(quads + 0x40, 256.0f, 0.0f, nearZ, 1.0f, 0.0f, rz, 256.0f, 255.0f);
        vertex(quads + 0x80, 256.0f, 256.0f, nearZ, 1.0f, 1.0f, rz, 256.0f, 255.0f);
        vertex(quads + 0xC0, 0.0f, 256.0f, nearZ, 0.0f, 1.0f, rz, 256.0f, 255.0f);
        commonStates();
        renderState(10, 5);
        renderState(11, 6);
        renderState(1, g.ld32(0x33848Cu));
        call(rdram, ctx, runtime, g.ld32(device + 0x20), {5, quads, 4});
    }

    // 3. the small quad of *0x33E730
    if (g.ld32(0x3384ACu) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const float nearZ = g.ldf(g.ld32(camera + 0xC) + 0x80);
    const float rz = FPU_DIV_S(1.0f, nearZ);
    vertex(quads + 0x00, 16.0f, 32.0f, nearZ, 0.0f, 0.0f, rz, 256.0f, 255.0f);
    vertex(quads + 0x40, 144.0f, 32.0f, nearZ, 1.0f, 0.0f, rz, 256.0f, 255.0f);
    vertex(quads + 0x80, 144.0f, 96.0f, nearZ, 1.0f, 1.0f, rz, 256.0f, 255.0f);
    vertex(quads + 0xC0, 16.0f, 96.0f, nearZ, 0.0f, 1.0f, rz, 256.0f, 255.0f);
    commonStates();
    renderState(10, 5);
    renderState(11, 6);
    renderState(1, call(rdram, ctx, runtime, 0x1E4788u));
    call(rdram, ctx, runtime, g.ld32(device + 0x20), {5, quads, 4});
    retVoid(ctx);
}
} // namespace fn_001459d0

// ===== 0x1461D8 MakeRamps_1461D8 (was 001461d8_MakeRamps_1461D8.cpp) =====
// 0x1461D8 MakeRamps_1461D8(): two grey ramp textures: *0x33848C = func_2286C0 (0x2286C0)(256, 256, 8, 0x2505)
// whose 256 palette entries (func_2284C0 (0x2284C0)(it, 1), locked and unlocked with func_228340 (0x228340)) get
// {i, i, i, 0x80}, func_247148 (0x247148)(it, 1), *0x338490 = func_22AD40 (0x22AD40)(it); then *0x338494 =
// func_2286C0(64, 1, 32, 0x504) (only while *0x33848C is set) gets 64 entries {4i, 4i, 4i, 0x80} through func_2287C8
// (0x2287C8)(it, 0, 1) and func_2282C0 (0x2282C0)(it), and *0x338498 = func_22AD40(it)
#include "ps2x_decomp.h"
namespace fn_001461d8 {
PS2X_DECOMP(0x1461D8, MakeRamps_1461D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t big = call(rdram, ctx, runtime, 0x2286C0u, {0x100, 0x100, 8, 0x2505});
    setReg(ctx, 2, 0x340000u);
    g.st32(0x33848Cu, big);
    if (big == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t p = call(rdram, ctx, runtime, 0x2284C0u, {big, 1});
    if (p != 0)
    {
        for (uint32_t i = 0; i < 0x100; ++i, p += 4)
        {
            g.st8(p + 0, static_cast<uint8_t>(i));
            g.st8(p + 1, static_cast<uint8_t>(i));
            g.st8(p + 2, static_cast<uint8_t>(i));
            g.st8(p + 3, 0x80);
        }
        setReg(ctx, 5, 0x80);
        call(rdram, ctx, runtime, 0x228340u, {g.ld32(0x33848Cu)});
    }
    call(rdram, ctx, runtime, 0x247148u, {g.ld32(0x33848Cu), 1});
    g.st32(0x338490u, call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(0x33848Cu)}));
    const uint32_t small = call(rdram, ctx, runtime, 0x2286C0u, {0x40, 1, 0x20, 0x504});
    g.st32(0x338494u, small);
    if (g.ld32(0x33848Cu) == 0) // the game checks the first texture again here, not the new one
    {
        ret(ctx, 0);
        return;
    }
    p = call(rdram, ctx, runtime, 0x2287C8u, {small, 0, 1});
    if (p != 0)
    {
        for (uint32_t i = 0; i < 0x100; i += 4, p += 4)
        {
            g.st8(p + 0, static_cast<uint8_t>(i));
            g.st8(p + 1, static_cast<uint8_t>(i));
            g.st8(p + 2, static_cast<uint8_t>(i));
            g.st8(p + 3, 0x80);
        }
        setReg(ctx, 5, 0x80);
        call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(0x338494u)});
    }
    const uint32_t id = call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(0x338494u)});
    g.st32(0x338498u, id);
    ret(ctx, id);
}
} // namespace fn_001461d8

// ===== 0x146310 ReadRecords_146310 (was 00146310_ReadRecords_146310.cpp) =====
// 0x146310 ReadRecords_146310(obj, x): the base reader func_13BF68 (0x13BF68)(obj, x); x's records from
// func_1FC700 (0x1FC700)(&cursor, x, *0x6B488C) of kind 0 set the float +0x48 from r->+8, then those from func_1FC700
// (&cursor2, x, *0x701A68) of kind 1 copy their 64 bytes at r + 8 to obj->+0x54
#include "ps2x_decomp.h"
namespace fn_00146310 {
PS2X_DECOMP(0x146310, ReadRecords_146310, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B488Cu)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 0)
        {
            ctx->f[0] = g.ldf(r + 8);
            g.stf(obj + 0x48, ctx->f[0]);
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor2)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor2);
            if (g.ld32(r + 4) == 1)
            {
                const uint32_t to = g.ld32(obj + 0x54);
                g.stu64(to + 0x0, g.ldu64((r + 8) + 0x0));
                g.stu64(to + 0x8, g.ldu64((r + 8) + 0x8));
                g.stu64(to + 0x10, g.ldu64((r + 8) + 0x10));
                g.stu64(to + 0x18, g.ldu64((r + 8) + 0x18));
                g.stu64(to + 0x20, g.ldu64((r + 8) + 0x20));
                g.stu64(to + 0x28, g.ldu64((r + 8) + 0x28));
                g.stu64(to + 0x30, g.ldu64((r + 8) + 0x30));
                g.stu64(to + 0x38, g.ldu64((r + 8) + 0x38));
            }
            const uint32_t at = g.ld32(cursor2);
            g.st32(cursor2, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
        } while (g.ld32(g.ld32(cursor2)) != 0);
        v0 = g.ld32(cursor2);
    }
    ret(ctx, v0);
}
} // namespace fn_00146310

// ===== 0x146498 DrawClumpPackets_146498 (was 00146498_DrawClumpPackets_146498.cpp) =====
// 0x146498 DrawClumpPackets_146498(): while the object *0x3384C8 is set, draws it into a 512 x 512 area through GS
// packets (PacketBegin_1E73E8 / PacketAddQword_1E7438 / FlushPacket_1E7280): a setup packet (FRAME from 0x6B34C8,
// TEST, XYOFFSET, ZBUF from 0x6B34C0 masked off, SCISSOR 0x30002, PRIM, the colour 0x808080 and 16 vertical strips of
// 32 x 512, then the frame registers back from 0x6B34D8 / 0x6B34C0), its atomics (RpClumpForAllAtomics_255168 with
// the callback 0x146C68), then the closing registers (0x6B34C8, 0x6B34C0, 0x6B3500). Returns 0x80, or 0 with no
// object. (The GS register names are from the register numbers: 0x4C FRAME_1, 0x18 XYOFFSET_1, 0x40 SCISSOR..., as a
// guess.)
#include "ps2x_decomp.h"
namespace fn_00146498 {
PS2X_DECOMP(0x146498, DrawClumpPackets_146498, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    if (g.ld32(0x3384C8u) == 0)
    {
        setReg(ctx, 3, 0x340000u); // (the game's lui)
        ret(ctx, 0);
        return;
    }
    auto begin = [&] { call(rdram, ctx, runtime, 0x1E73E8u, {1}); };
    auto add = [&](uint32_t reg, uint64_t value) { // one register write: a0 = register, a1 = the 64-bit value
        setReg(ctx, 4, reg);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u);
    };
    auto flush = [&] { call(rdram, ctx, runtime, 0x1E7280u, {0}); };
    auto word = [&](uint32_t at) { return static_cast<uint64_t>(g.ld32(at)); };
    const uint64_t kHigh = 0x100000000ull;
    begin();
    add(0x4C, word(0x6B34C8u) | 0x00FFFFFF00000000ull);
    add(0x18, 0);
    add(0x40, 0x01C0000002000000ull);
    add(0x4E, g.ldu64(0x6B34C0u) | kHigh);
    add(0x47, 0x30002);
    add(0, 0x146);
    add(1, 0x808080);
    for (uint32_t i = 0; i < 16; ++i) // two corners per strip
    {
        add(5, i << 9);
        add(5, (0x200u * (i + 1)) | 0x1C000000u);
    }
    add(0x18, g.ldu64(0x6B34D8u));
    add(0x4E, g.ldu64(0x6B34C0u));
    add(0x4A, 1);
    add(0x4E, g.ldu64(0x6B34C0u) | kHigh);
    flush();
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(g.ld32(0x3384C8u) + 0x4C), 0x146C68u, 0});
    begin();
    add(0x4A, 0);
    add(0x4C, word(0x6B34C8u));
    add(0x4E, g.ldu64(0x6B34C0u));
    add(0x42, g.ldu64(0x6B3500u));
    flush();
    ret(ctx, 0x80);
}
} // namespace fn_00146498

// ===== 0x146678 FileStatics_146678 (was 00146678_FileStatics_146678.cpp) =====
// 0x146678 FileStatics_146678(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x690FC8 -> 0x6B4880, pool
// 0x6B4888,
// New142130_146730 (0x146730), 0x1F0; 0x690FD8 -> 0x6B488C, pool 0x6B4890, func_146780 (0x146780), 0x58; else both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00146678 {
PS2X_DECOMP(0x146678, FileStatics_146678, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4880u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690FC8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4888u, 0x690FC8u, 0x146730u, 0x1F0});
            g.st32(0x6B488Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690FD8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4890u, 0x690FD8u, 0x146780u, 0x58});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4890u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4888u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00146678

// ===== 0x146730 New142130_146730 (was 00146730_New142130_146730.cpp) =====
// 0x146730 New142130_146730(owner): allocates 0x1F0 bytes (func_2023C0 (0x2023C0)(0x1F0, 2)),
// constructs it with func_142130 (0x142130)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00146730 {
PS2X_DECOMP(0x146730, New142130_146730, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x1F0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x142130u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00146730

// ===== 0x146780 Create_146780 (was 00146780_Create_146780.cpp) =====
// 0x146780 Create_146780(owner): makes a new 0x58-byte object (_2023C0 kind 2) constructed for owner
// (Construct_146A88); returns the object + 4 (its interface), or 0 when it could not. Reached through the addiu at
// 0x1466EC (funcs2 starts it 2 words early, a dead tail).
#include "ps2x_decomp.h"
namespace fn_00146780 {
PS2X_DECOMP(0x146780, Create_146780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t owner = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x58, 2});
    const uint32_t obj = call(rdram, ctx, runtime, 0x146A88u, {memory, owner});
    const uint32_t result = obj != 0 ? obj + 4 : 0;
    setReg(ctx, 3, result);
    ret(ctx, result);
}
} // namespace fn_00146780

// ===== 0x1467D0 UpdateFlag100 (was 001467d0_UpdateFlag100.cpp) =====
// 0x1467D0 UpdateFlag100(obj): sets obj->+0x100 and the mode byte (obj->+0x114)->+2 from the globals at 0x338474 /
// 0x338478 and obj->+0x104 / +0x108: with 0x338474 set: +0x100 = 1, mode = 0 (no +0x104), 1 (+0x108 set) or 3;
// else +0x100 = (0x338478 != 0), mode = 0. Returns 1, or obj->+0x114 when 0x338474 is clear.
#include "ps2x_decomp.h"
namespace fn_001467d0 {
PS2X_DECOMP(0x1467D0, UpdateFlag100, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(0x338474u) == 0)
    {
        const uint32_t on = g.ld32(0x338478u) != 0;
        const uint32_t mode = g.ld32(obj + 0x114);
        g.st8(mode + 2, 0);
        g.st32(obj + 0x100, on);
        return ret(ctx, mode);
    }
    uint8_t m = 0;
    if (g.ld32(obj + 0x104) != 0)
        m = g.ld32(obj + 0x108) != 0 ? 1 : 3;
    g.st8(g.ld32(obj + 0x114) + 2, m);
    g.st32(obj + 0x100, 1);
    ret(ctx, 1);
}
} // namespace fn_001467d0

// ===== 0x146850 ResetField114 (was 00146850_ResetField114.cpp) =====
// 0x146850 ResetField114(obj): byte +2 of what obj+0x114 points to = 0, obj+0x100 = 0; returns that pointer.
#include "ps2x_decomp.h"
namespace fn_00146850 {
PS2X_DECOMP(0x146850, ResetField114, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x114);
    g.st8(t1 + 2, 0);
    g.st32(obj + 0x100, 0);
    ret(ctx, t1);
}
} // namespace fn_00146850

// ===== 0x146860 SetGlobals338474 (was 00146860_SetGlobals338474.cpp) =====
// 0x146860 SetGlobals338474(value, value2): the words at 0x338474 / 0x338478 = a, b (v0 keeps the upper half of the
// address).
#include "ps2x_decomp.h"
namespace fn_00146860 {
PS2X_DECOMP(0x146860, SetGlobals338474, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    g.st32(0x338474u, value);
    g.st32(0x338478u, value2);
    ret(ctx, 0x340000u);
}
} // namespace fn_00146860

// ===== 0x146878 DoNothing_146878 (was 00146878_DoNothing_146878.cpp) =====
// 0x146878 DoNothing_146878(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00146878 {
PS2X_DECOMP(0x146878, DoNothing_146878, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00146878

// ===== 0x146880 UpdateAll_146880 (was 00146880_UpdateAll_146880.cpp) =====
// 0x146880 UpdateAll_146880(x): for the node list at *0x33847C (next at +0xEC): func_146A70 (0x146A70)(node)
// on each when *0x3384B4 is set, then func_145418 (0x145418)(node, x) on each, then func_1459D0 (0x1459D0)(node, x)
// on
// each
#include "ps2x_decomp.h"
namespace fn_00146880 {
PS2X_DECOMP(0x146880, UpdateAll_146880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(0x3384B4u) != 0)
        for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
            call(rdram, ctx, runtime, 0x146A70u, {node});
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
        call(rdram, ctx, runtime, 0x145418u, {node, x});
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
        call(rdram, ctx, runtime, 0x1459D0u, {node, x});
    retVoid(ctx);
}
} // namespace fn_00146880

// ===== 0x146940 ResetAll_146940 (was 00146940_ResetAll_146940.cpp) =====
// 0x146940 ResetAll_146940(): when the player object at *0x33870C has a +0xC object in state 2 (its
// +0xC0): for each node of the list at *0x33847C (next at +0xEC) whose +0x100 is set: func_25EBA0 (0x25EBA0)(node->
// +0x11C, 0), func_144CC0 (0x144CC0)(node) and func_143F48 (0x143F48)(node)
#include "ps2x_decomp.h"
namespace fn_00146940 {
PS2X_DECOMP(0x146940, ResetAll_146940, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sub = g.ld32(g.ld32(0x33870Cu) + 0xC);
    setReg(ctx, 2, sub);
    if (sub == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(sub + 0xC0) ^ 2);
    if (g.ld32(sub + 0xC0) != 2)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
    {
        setReg(ctx, 2, g.ld32(node + 0x100));
        if (g.ld32(node + 0x100) == 0)
            continue;
        call(rdram, ctx, runtime, 0x25EBA0u, {g.ld32(node + 0x11C), 0});
        call(rdram, ctx, runtime, 0x144CC0u, {node});
        call(rdram, ctx, runtime, 0x143F48u, {node});
    }
    retVoid(ctx);
}
} // namespace fn_00146940

// ===== 0x1469C8 ResetAll_1469C8 (was 001469c8_ResetAll_1469C8.cpp) =====
// 0x1469C8 ResetAll_1469C8(): for each node of the list at *0x33847C (next at +0xEC) whose +0x100 is set:
// func_25EBA0 (0x25EBA0)(node->+0x11C, 0) and func_143430 (0x143430)(node, node->+0x1A0 != 0); then the function at
// *0x730FE8 with (10, 5) and with (11, 6)
#include "ps2x_decomp.h"
namespace fn_001469c8 {
PS2X_DECOMP(0x1469C8, ResetAll_1469C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
    {
        if (g.ld32(node + 0x100) == 0)
            continue;
        call(rdram, ctx, runtime, 0x25EBA0u, {g.ld32(node + 0x11C), 0});
        call(rdram, ctx, runtime, 0x143430u, {node, g.ld32(node + 0x1A0) != 0 ? 1u : 0u});
    }
    const uint32_t table = 0x730FD8u;
    setReg(ctx, 2, g.ld32(table + 0x10));
    call(rdram, ctx, runtime, g.ld32(table + 0x10), {10, 5});
    setReg(ctx, 2, g.ld32(table + 0x10));
    call(rdram, ctx, runtime, g.ld32(table + 0x10), {11, 6});
    retVoid(ctx);
}
} // namespace fn_001469c8

// ===== 0x146A70 DoNothing_146A70 (was 00146a70_DoNothing_146A70.cpp) =====
// 0x146A70 DoNothing_146A70(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00146a70 {
PS2X_DECOMP(0x146A70, DoNothing_146A70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00146a70

// ===== 0x146A78 SetGlobal338484 (was 00146a78_SetGlobal338484.cpp) =====
// 0x146A78 SetGlobal338484(value): the word at 0x338484 = value.
#include "ps2x_decomp.h"
namespace fn_00146a78 {
PS2X_DECOMP(0x146A78, SetGlobal338484, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x338484u, arg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_00146a78

// ===== 0x146A88 Construct_146A88 (was 00146a88_Construct_146A88.cpp) =====
// 0x146A88 Construct_146A88(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x),
// +0x4C, +0x50, +0x54 = 0, vtables +0x3C = 0x690EC8, +0x44 = 0x690F30, +0x34 = 0x690EE8, +0x4C = func_200F70
// (0x200F70)(x, obj + 0x38) and when that is set +0x50 = its +4, +0x54 = that + 0x10 and func_255168 (0x255168)(it,
// the callback 0x146C98, obj); *0x3384C8 = obj when it is 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00146a88 {
PS2X_DECOMP(0x146A88, Construct_146A88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x54, 0);
    g.st32(o + 0x3C, 0x690EC8u);
    g.st32(o + 0x44, 0x690F30u);
    g.st32(o + 0x34, 0x690EE8u);
    const uint32_t r = call(rdram, ctx, runtime, 0x200F70u, {x, o + 0x38, 0x690EE8u});
    g.st32(o + 0x4C, r);
    if (r != 0)
    {
        const uint32_t v = g.ld32(r + 4);
        g.st32(o + 0x50, v);
        g.st32(o + 0x54, v + 0x10);
        call(rdram, ctx, runtime, 0x255168u, {r, 0x146C98u, o});
    }
    if (g.ld32(0x3384C8u) == 0)
        g.st32(0x3384C8u, o);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00146a88

// ===== 0x146B38 Destroy_146B38 (was 00146b38_Destroy_146B38.cpp) =====
// 0x146B38 Destroy_146B38(obj, flags): a destructor: vtables +0x3C = 0x690EC8, +0x44 = 0x690F30, +0x34 =
// 0x690EE8, func_17BA68 (0x17BA68)(the player object at *0x33870C, obj->+0x4C) when that is set, *0x3384C8 = 0
// when it is obj, then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00146b38 {
PS2X_DECOMP(0x146B38, Destroy_146B38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t item = g.ld32(obj + 0x4C);
    g.st32(obj + 0x3C, 0x690EC8u);
    g.st32(obj + 0x44, 0x690F30u);
    g.st32(obj + 0x34, 0x690EE8u);
    if (item != 0)
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), item, item});
    if (g.ld32(0x3384C8u) == obj)
        g.st32(0x3384C8u, 0);
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00146b38

// ===== 0x146BC0 CallOnScene_146BC0 (was 00146bc0_CallOnScene_146BC0.cpp) =====
// 0x146BC0 CallOnScene_146BC0(obj): scene = the word at 0x33870C; CallOnOwnerList_17BA40 (0x17BA40)(scene,
// obj->+0x4C, scene->+0xC); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00146bc0 {
PS2X_DECOMP(0x146BC0, CallOnScene_146BC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = g.ld32(0x33870Cu);
    setReg(ctx, 3, scene);
    setReg(ctx, 5, g.ld32(arg(ctx, 0) + 0x4C));
    setReg(ctx, 4, scene);
    setReg(ctx, 6, g.ld32(scene + 0xC));
    call(rdram, ctx, runtime, 0x17BA40u);
    retVoid(ctx);
}
} // namespace fn_00146bc0

// ===== 0x146BF0 UpdateAll_146BF0 (was 00146bf0_UpdateAll_146BF0.cpp) =====
// 0x146BF0 UpdateAll_146BF0(a, ?, x): with f = the float at a->+0x48, for each node of the list at
// *0x33847C (next at +0xEC) whose +0x100 and +0x1B8 are both set: func_1436F0 (0x1436F0)(node, x, f)
#include "ps2x_decomp.h"
namespace fn_00146bf0 {
PS2X_DECOMP(0x146BF0, UpdateAll_146BF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), x = arg(ctx, 2);
    const float f = g.ldf(a + 0x48);
    setReg(ctx, 2, 0x340000u);
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
    {
        setReg(ctx, 2, g.ld32(node + 0x100));
        if (g.ld32(node + 0x100) == 0)
            continue;
        setReg(ctx, 2, g.ld32(node + 0x1B8));
        if (g.ld32(node + 0x1B8) == 0)
            continue;
        ctx->f[12] = f;
        call(rdram, ctx, runtime, 0x1436F0u, {node, x});
    }
    retVoid(ctx);
}
} // namespace fn_00146bf0

// ===== 0x146C68 CallWithZeroReturnFirst_146C68 (was 00146c68_CallWithZeroReturnFirst_146C68.cpp) =====
// 0x146C68 CallWithZeroReturnFirst_146C68(obj): func_25EDD0 (0x25EDD0)(obj, 0); returns obj
#include "ps2x_decomp.h"
namespace fn_00146c68 {
PS2X_DECOMP(0x146C68, CallWithZeroReturnFirst_146C68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x25EDD0u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00146c68

// ===== 0x146C98 StartSlotOnOwnerReturnFirst_146C98 (was 00146c98_StartSlotOnOwnerReturnFirst_146C98.cpp) =====
// 0x146C98 StartSlotOnOwnerReturnFirst_146C98(slot, member): StartSlotMode4_1DCF10 (0x1DCF10)(slot,
// member + 0x44, or 0 when member is 0); returns slot
#include "ps2x_decomp.h"
namespace fn_00146c98 {
PS2X_DECOMP(0x146C98, StartSlotOnOwnerReturnFirst_146C98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t slot = reg64(ctx, 4), member = reg64(ctx, 5);
    setReg(ctx, 5, member != 0 ? static_cast<uint32_t>(member) + 0x44u : 0u);
    call(rdram, ctx, runtime, 0x1DCF10u);
    setReg64(ctx, 2, slot);
    retVoid(ctx);
}
} // namespace fn_00146c98

// ===== 0x146CD0 StaticConstructors_146CD0 (was 00146cd0_StaticConstructors_146CD0.cpp) =====
// 0x146CD0 StaticConstructors_146CD0(): runs the static constructors of one source file: func_146678 (0x146678)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00146cd0 {
PS2X_DECOMP(0x146CD0, StaticConstructors_146CD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x146678u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00146cd0

// ===== 0x146CF0 StaticDestructors_146CF0 (was 00146cf0_StaticDestructors_146CF0.cpp) =====
// 0x146CF0 StaticDestructors_146CF0(): runs the static destructors of one source file: func_146678 (0x146678)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00146cf0 {
PS2X_DECOMP(0x146CF0, StaticDestructors_146CF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x146678u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00146cf0

// ===== 0x146D10 ReadRecords_146D10 (was 00146d10_ReadRecords_146D10.cpp) =====
// 0x146D10 ReadRecords_146D10(obj, x): each record of kind 1 that func_1FC700 (0x1FC700)(&c, x, *0x701A68)
// finds restarts the model m = +0x54: func_2AD448 (0x2AD448)(m->+0x24, m), func_2ABC18 (0x2ABC18)(m, 0), func_2D6C00
// (0x2D6C00)(m), func_2AD0B8 (0x2AD0B8)(m->+0x24, m, 0), func_2AD350 (0x2AD350)(m->+0x24, m), func_2AD0B8(m->+0x24,
// m, 1);
// then for each record of func_1FC700(&cursor, x, *0x6BEE40): kind 0 the flag +0x40 (r->+8 != 0), 1 the float +0x44,
// 2
// the flag +0x48, 3 the float +0x4C, and after every record (any kind) func_147258 (0x147258)(obj)
#include "ps2x_decomp.h"
namespace fn_00146d10 {
PS2X_DECOMP(0x146D10, ReadRecords_146D10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t first = frame.at(0), cursor = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        const uint32_t r = g.ld32(first);
        if (g.ld32(r + 4) == 1)
        {
            call(rdram, ctx, runtime, 0x2AD448u, {g.ld32(g.ld32(obj + 0x54) + 0x24), g.ld32(obj + 0x54)});
            call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x54), 0});
            call(rdram, ctx, runtime, 0x2D6C00u, {g.ld32(obj + 0x54)});
            call(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(g.ld32(obj + 0x54) + 0x24), g.ld32(obj + 0x54), 0});
            call(rdram, ctx, runtime, 0x2AD350u, {g.ld32(g.ld32(obj + 0x54) + 0x24), g.ld32(obj + 0x54)});
            call(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(g.ld32(obj + 0x54) + 0x24), g.ld32(obj + 0x54), 1});
        }
        const uint32_t cur = g.ld32(first);
        g.st32(first, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE40u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4))
            {
            case 0:
                g.st32(obj + 0x40, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 1:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x44, ctx->f[0]);
                break;
            case 2:
                g.st32(obj + 0x48, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x4C, ctx->f[0]);
                break;
            default:
                break;
            }
            call(rdram, ctx, runtime, 0x147258u, {obj});
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_00146d10

// ===== 0x146EB8 FileStatics_146EB8 (was 00146eb8_FileStatics_146EB8.cpp) =====
// 0x146EB8 FileStatics_146EB8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BEE40 = func_1FC9A8 (0x1FC9A8)(0x691070) and the
// pool
// at 0x6BEE48 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x691070, New146F80_146F30 (0x146F30), 0x64));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00146eb8 {
PS2X_DECOMP(0x146EB8, FileStatics_146EB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BEE40u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x691070u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEE48u, 0x691070u, 0x146F30u, 0x64});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BEE48u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00146eb8

// ===== 0x146F30 New146F80_146F30 (was 00146f30_New146F80_146F30.cpp) =====
// 0x146F30 New146F80_146F30(owner): allocates 0x64 bytes (func_2023C0 (0x2023C0)(0x64, 2)),
// constructs it with func_146F80 (0x146F80)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00146f30 {
PS2X_DECOMP(0x146F30, New146F80_146F30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x64, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x146F80u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00146f30

// ===== 0x146F80 Construct_146F80 (was 00146f80_Construct_146F80.cpp) =====
// 0x146F80 Construct_146F80(obj, x): a constructor: the words +4 .. +0x30 and +0x44, +0x50, +0x5C, +0x60 = 0,
// +0x20 = 0x68F7A8, vtables +0x34 = 0x691020 and +0x3C = 0x691000 (the game first writes 0x6A32D0 and 0x6A35D0 there,
// then the final ones), +0x38 = +0x40 = +0x48 = 1, +0x4C = 1.0f, +0x54 = func_200FB8 (0x200FB8)(x), the message
// 0x6F8888 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); returns obj
#include "ps2x_decomp.h"
namespace fn_00146f80 {
PS2X_DECOMP(0x146F80, Construct_146F80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    g.st32(o + 0x34, 0x6A32D0u);
    for (const uint32_t at : {4u, 0x10u, 8u, 0xCu})
        g.st32(o + at, 0);
    g.st32(o + 0x20, 0x68F7A8u);
    for (const uint32_t at : {0x14u, 0x1Cu, 0x18u, 0x24u, 0x30u, 0x28u, 0x2Cu})
        g.st32(o + at, 0);
    g.st32(o + 0x3C, 0x6A35D0u);
    ctx->f[0] = 1.0f;
    g.st32(o + 0x44, 0);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x5C, 0);
    g.st32(o + 0x34, 0x691020u);
    g.stf(o + 0x4C, 1.0f);
    g.st32(o + 0x3C, 0x691000u);
    g.st32(o + 0x48, 1);
    g.st32(o + 0x38, 1);
    g.st32(o + 0x40, 1);
    setReg(ctx, 3, 0x691020u);
    const uint32_t r = call(rdram, ctx, runtime, 0x200FB8u, {x, x, 0x691000u, o + 0x24, 0x6A35D0u});
    g.st32(o + 0x60, 0);
    g.st32(o + 0x54, r);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6F8888u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00146f80

// ===== 0x147078 Destroy_147078 (was 00147078_Destroy_147078.cpp) =====
// 0x147078 Destroy_147078(obj, flags): a destructor: vtables +0x3C = 0x691000 and +0x34 = 0x691020; when
// obj->+0x54 is set func_199668 (0x199668)(*0x338BC4, it) and func_2D6E18 (0x2D6E18)(it); func_1FEC30 (0x1FEC30)(obj
// +
// 0x38, 0x6F8888), func_1FF188 (0x1FF188)(obj + 0x38, 0), func_1FC470 (0x1FC470)(obj + 4, 0), and frees obj
// (func_2022E0 (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"
namespace fn_00147078 {
PS2X_DECOMP(0x147078, Destroy_147078, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x691000u);
    g.st32(obj + 0x34, 0x691020u);
    const uint32_t item = g.ld32(obj + 0x54);
    if (item != 0)
    {
        call(rdram, ctx, runtime, 0x199668u, {g.ld32(0x338BC4u), item});
        call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0x54)});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
    call(rdram, ctx, runtime, 0x1FF188u, {obj + 0x38, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    setReg(ctx, 2, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00147078

// ===== 0x147128 OnMessage_147128 (was 00147128_OnMessage_147128.cpp) =====
// 0x147128 OnMessage_147128(obj, msg): for the message *0x6F8888 with a model +0x54: the first frame's position
// (if its +0x10->+4 hierarchy has one) is zeroed (func_3124F4 (0x3124F4) memset), the frame +0x10->+8 takes the
// position of
// +0x5C (+0x20, with y = 0), normalised (func_24EA20 (0x24EA20)), up = (0, 1, 0) and its side = up x position (as the
// game
// works it out), then func_24B650 (0x24B650)(frame) and func_2ABC18 (0x2ABC18)(model, 0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00147128 {
PS2X_DECOMP(0x147128, OnMessage_147128, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t zero = frame.at(0);
    const uint32_t type = g.ld32(msg);
    if (type != g.ld32(0x6F8888u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    if (g.ld32(obj + 0x54) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x3124F4u, {zero, 0, 0xC});
    const uint32_t tree = g.ld32(g.ld32(g.ld32(obj + 0x54) + 0x10) + 4);
    if (tree != 0)
    {
        const uint32_t at = (g.ld32(tree + 4) << 5) + g.ld32(g.ld32(g.ld32(tree) + 0x10) + 8);
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(at + 0x10 + i, g.ld32(zero + i));
    }
    const uint32_t from = g.ld32(obj + 0x5C);
    const uint32_t m = g.ld32(g.ld32(g.ld32(obj + 0x54) + 0x10) + 8);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(m + 0x20 + i, g.ld32(from + 0x20 + i));
    // a3: left by the 64-bit copy
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(from + 0x20 + 4)) << 32 | g.ld32(from + 0x20));
    g.st32(m + 0x24, 0);
    call(rdram, ctx, runtime, 0x24EA20u, {m + 0x20, m + 0x20});
    ctx->f[1] = 1.0f;
    g.st32(m + 0x10, 0);
    g.stf(m + 0x14, ctx->f[1]);
    g.st32(m + 0x18, 0);
    ctx->f[5] = g.ldf(m + 0x28);
    ctx->f[1] = g.ldf(m + 0x10);
    ctx->f[3] = g.ldf(m + 0x20);
    ctx->f[0] = g.ldf(m + 0x24);
    ctx->f[4] = FPU_MUL_S(ctx->f[5], ctx->f[1]);
    ctx->f[2] = FPU_MUL_S(ctx->f[3], ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[4]);
    ctx->f[3] = FPU_SUB_S(ctx->f[0], ctx->f[3]);
    ctx->f[5] = FPU_SUB_S(ctx->f[5], ctx->f[0]);
    g.stf(m + 4, ctx->f[2]);
    g.stf(m + 8, ctx->f[3]);
    g.stf(m + 0, ctx->f[5]);
    call(rdram, ctx, runtime, 0x24B650u, {m});
    (static_cast<void>(call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x54), 0})), retVoid(ctx));
}
} // namespace fn_00147128

// ===== 0x147258 SetTreeFloats4C (was 00147258_SetTreeFloats4C.cpp) =====
// 0x147258 SetTreeFloats4C(obj): node = obj->+0x54->+0x10->+0; with obj->+0x40 set:
// SetTreeFloat50 (0x2A9DE8)(node, f12 = 0.0); obj->+0x48 is 0: returns 0; else returns
// SetTreeFloat54 (0x2A9D58)(node, f12 = obj->+0x4C (float))
#include "ps2x_decomp.h"
namespace fn_00147258 {
PS2X_DECOMP(0x147258, SetTreeFloats4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = g.ld32(obj + 0x40);
    const uint32_t node = g.ld32(g.ld32(g.ld32(obj + 0x54) + 0x10));
    if (on != 0)
    {
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x2A9DE8u, {node});
    }
    if (g.ld32(obj + 0x48) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = g.ldf(obj + 0x4C);
    call(rdram, ctx, runtime, 0x2A9D58u, {node});
    retVoid(ctx);
}
} // namespace fn_00147258

// ===== 0x1472B8 CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8 (was 001472b8_CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8.cpp) =====
// 0x1472B8 CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8(obj, value): res1 = Call2B7CE8Id
// (0x2AD5C8)(obj->+0x54->+0x24, obj->+0x54), then obj->+0x60 = value, then SetItemFlag2ACEE0
// (0x2ACEE0)(obj->+0x54->+0x24, obj->+0x54, value & 0xFFFF), then returns res1
#include "ps2x_decomp.h"
namespace fn_001472b8 {
PS2X_DECOMP(0x1472B8, CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x54);
    const uint32_t res1 = call(rdram, ctx, runtime, 0x2AD5C8u, {g.ld32(t1 + 0x24), t1});
    const uint32_t t2 = g.ld32(obj + 0x54);
    g.st32(obj + 0x60, value);
    call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(t2 + 0x24), t2, value & 0xFFFFu});
    ret(ctx, res1);
}
} // namespace fn_001472b8

// ===== 0x147318 Attach_147318 (was 00147318_Attach_147318.cpp) =====
// 0x147318 Attach_147318(obj, x, flag): func_199548 (0x199548)(*0x338BC4, x, obj->+0x54, -1, 7), obj->
// +0x54->+0x28 = obj->+0x50, func_198C60 (0x198C60)(*0x338BC4, obj->+0x54, obj->+0x50), +0x60 = 3 when flag is set
// else 2, func_2ACEE0 (0x2ACEE0)(obj->+0x54->+0x24, obj->+0x54, that as an unsigned short); then on the model
// obj->+0x54->+0x10->+0: func_2A9DE8 (0x2A9DE8) with 0.0f when +0x40 is set and func_2A9D58 (0x2A9D58) with the float
// +0x4C when +0x48 is set; +0x58 = obj->+0x54->+0x24; returns obj->+0x54
#include "ps2x_decomp.h"
namespace fn_00147318 {
PS2X_DECOMP(0x147318, Attach_147318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1), flag = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x199548u, {g.ld32(0x338BC4u), x, g.ld32(obj + 0x54), 0xFFFFFFFFu, 7});
    g.st32(g.ld32(obj + 0x54) + 0x28, g.ld32(obj + 0x50));
    call(rdram, ctx, runtime, 0x198C60u, {g.ld32(0x338BC4u), g.ld32(obj + 0x54), g.ld32(obj + 0x50)});
    g.st32(obj + 0x60, flag != 0 ? 3u : 2u);
    const uint32_t item = g.ld32(obj + 0x54);
    call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(item + 0x24), item, g.ld16(obj + 0x60)});
    const uint32_t model = g.ld32(g.ld32(g.ld32(obj + 0x54) + 0x10));
    if (g.ld32(obj + 0x40) != 0)
    {
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x2A9DE8u, {model});
    }
    if (g.ld32(obj + 0x48) != 0)
    {
        ctx->f[12] = g.ldf(obj + 0x4C);
        call(rdram, ctx, runtime, 0x2A9D58u, {model});
    }
    const uint32_t item2 = g.ld32(obj + 0x54);
    g.st32(obj + 0x58, g.ld32(item2 + 0x24));
    ret(ctx, item2);
}
} // namespace fn_00147318

// ===== 0x1473F0 FreeNode_1473F0 (was 001473f0_FreeNode_1473F0.cpp) =====
// 0x1473F0 FreeNode_1473F0(obj): a method (vtable 0x691064; funcs2 starts it 2 words early, a dead tail): frees
// obj's node +0x54 in the pool *0x338BC4 (FreeNodeFor_199448, then Call199028_199668) and clears +0x58.
#include "ps2x_decomp.h"
namespace fn_001473f0 {
PS2X_DECOMP(0x1473F0, FreeNode_1473F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x199448u, {g.ld32(0x338BC4u), g.ld32(obj + 0x54)});
    call(rdram, ctx, runtime, 0x199668u, {g.ld32(0x338BC4u), g.ld32(obj + 0x54)});
    g.st32(obj + 0x58, 0);
    retVoid(ctx);
}
} // namespace fn_001473f0

// ===== 0x147438 SetShown_147438 (was 00147438_SetShown_147438.cpp) =====
// 0x147438 SetShown_147438(obj, on): with the item i = obj->+0x54: on -> unless i->+0x24 is already set,
// func_199510 (0x199510)(*0x338BC4, obj->+0x58, i, -1, 7) and func_2ACEE0 (0x2ACEE0)(i->+0x24, i, the halfword at
// obj + 0x60); off -> when i->+0x24 is set, func_2ACEE0(it, i, 0) and func_199668 (0x199668)(*0x338BC4, i)
#include "ps2x_decomp.h"
namespace fn_00147438 {
PS2X_DECOMP(0x147438, SetShown_147438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        const uint32_t item = g.ld32(obj + 0x54);
        setReg(ctx, 2, g.ld32(item + 0x24));
        if (g.ld32(item + 0x24) != 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x199510u, {g.ld32(0x338BC4u), g.ld32(obj + 0x58), item, 0xFFFFFFFFu, 7});
        const uint32_t i2 = g.ld32(obj + 0x54);
        call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(i2 + 0x24), i2, g.ld16(obj + 0x60)});
        retVoid(ctx);
        return;
    }
    const uint32_t item = g.ld32(obj + 0x54);
    if (g.ld32(item + 0x24) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(item + 0x24), item, 0});
    call(rdram, ctx, runtime, 0x199668u, {g.ld32(0x338BC4u), g.ld32(obj + 0x54)});
    retVoid(ctx);
}
} // namespace fn_00147438

// ===== 0x1474C8 StaticConstructors_1474C8 (was 001474c8_StaticConstructors_1474C8.cpp) =====
// 0x1474C8 StaticConstructors_1474C8(): runs the static constructors of one source file: func_146EB8 (0x146EB8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001474c8 {
PS2X_DECOMP(0x1474C8, StaticConstructors_1474C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x146EB8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001474c8

// ===== 0x1474E8 StaticDestructors_1474E8 (was 001474e8_StaticDestructors_1474E8.cpp) =====
// 0x1474E8 StaticDestructors_1474E8(): runs the static destructors of one source file: func_146EB8 (0x146EB8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001474e8 {
PS2X_DECOMP(0x1474E8, StaticDestructors_1474E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x146EB8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001474e8

// ===== 0x147508 ReadRecords_147508 (was 00147508_ReadRecords_147508.cpp) =====
// 0x147508 ReadRecords_147508(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEE50) after func_13BF68 (0x13BF68)(obj,
// x)):
// kind 0 gives func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44, r + 8, 0x6910A0), kinds 1 and 2 replace the names +0x4C
// /
// +0x50 (the old one freed with func_2022E0 (0x2022E0), the new one from func_206D58 (0x206D58)(r + 8, 0)), kinds 3-5
// the floats +0x54, +0x58, +0x5C
#include "ps2x_decomp.h"
namespace fn_00147508 {
PS2X_DECOMP(0x147508, ReadRecords_147508, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE50u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x6910B0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, r + 8, 0x6910A0u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x4C)});
                g.st32(obj + 0x4C, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
                break;
            case 2:
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x50)});
                g.st32(obj + 0x50, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x54, ctx->f[0]);
                break;
            case 4:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x58, ctx->f[0]);
                break;
            case 5:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x5C, ctx->f[0]);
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
} // namespace fn_00147508

// ===== 0x147648 FileStatics_147648 (was 00147648_FileStatics_147648.cpp) =====
// 0x147648 FileStatics_147648(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BEE50 = func_1FC9A8 (0x1FC9A8)(0x691130) and the
// pool
// at 0x6BEE58 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x691130, New147708_1476C0 (0x1476C0), 0x60));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00147648 {
PS2X_DECOMP(0x147648, FileStatics_147648, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BEE50u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x691130u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEE58u, 0x691130u, 0x1476C0u, 0x60});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BEE58u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00147648

// ===== 0x1476C0 New147708_1476C0 (was 001476c0_New147708_1476C0.cpp) =====
// 0x1476C0 New147708_1476C0(owner): allocates 0x60 bytes (func_2023C0 (0x2023C0)(0x60, 2)),
// constructs it with func_147708 (0x147708)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001476c0 {
PS2X_DECOMP(0x1476C0, New147708_1476C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x60, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x147708u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001476c0

// ===== 0x147708 Construct_147708 (was 00147708_Construct_147708.cpp) =====
// 0x147708 Construct_147708(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6910C8 and +0x34 = 0x6910E8, the members at +0x44 set up (func_1FEF98 (0x1FEF98)); +0x4C, +0x50,
// +0x54, +0x58, +0x5C = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00147708 {
PS2X_DECOMP(0x147708, Construct_147708, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6910C8u);
    g.st32(o + 0x34, 0x6910E8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 0);
    g.st32(o + 0x54, 0);
    g.st32(o + 0x58, 0);
    g.st32(o + 0x5C, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00147708

// ===== 0x147768 Destroy_147768 (was 00147768_Destroy_147768.cpp) =====
// 0x147768 Destroy_147768(obj, flags): a destructor: vtables +0x3C = 0x6910C8 and +0x34 = 0x6910E8,
// func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x44), func_1FEB08 (0x1FEB08)(obj + 0x44), frees +0x4C and +0x50
// (func_2022E0 (0x2022E0)), the member destructor func_1FEFB0 (0x1FEFB0)(obj + 0x44, 2), then the base destructor
// func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00147768 {
PS2X_DECOMP(0x147768, Destroy_147768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x6910C8u);
    g.st32(obj + 0x34, 0x6910E8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x4C)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x50)});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00147768

// ===== 0x1477F8 SetOwnerIfId_1477F8 (was 001477f8_SetOwnerIfId_1477F8.cpp) =====
// 0x1477F8 SetOwnerIfId_1477F8(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; then
// p->+4 = obj when *p == obj->+0x44; returns *p
#include "ps2x_decomp.h"
namespace fn_001477f8 {
PS2X_DECOMP(0x1477F8, SetOwnerIfId_1477F8, ps2x_decomp::Calls)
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
} // namespace fn_001477f8

// ===== 0x147838 StaticConstructors_147838 (was 00147838_StaticConstructors_147838.cpp) =====
// 0x147838 StaticConstructors_147838(): runs the static constructors of one source file: func_147648 (0x147648)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00147838 {
PS2X_DECOMP(0x147838, StaticConstructors_147838, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x147648u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00147838

// ===== 0x147858 StaticDestructors_147858 (was 00147858_StaticDestructors_147858.cpp) =====
// 0x147858 StaticDestructors_147858(): runs the static destructors of one source file: func_147648 (0x147648)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00147858 {
PS2X_DECOMP(0x147858, StaticDestructors_147858, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x147648u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00147858

// ===== 0x147878 ReadRecords_147878 (was 00147878_ReadRecords_147878.cpp) =====
// 0x147878 ReadRecords_147878(obj, x): the base call func_13B438 (0x13B438)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6BEE60) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 sets obj->+0xDC = (r->+8 != 0)
#include "ps2x_decomp.h"
namespace fn_00147878 {
PS2X_DECOMP(0x147878, ReadRecords_147878, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE60u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
                g.st32(obj + 0xDC, g.ld32(r + 8) != 0 ? 1u : 0u);
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_00147878

// ===== 0x147920 FileStatics_147920 (was 00147920_FileStatics_147920.cpp) =====
// 0x147920 FileStatics_147920(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6BEE60 = func_1FC9A8 (0x1FC9A8)(0x691350); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_00147920 {
PS2X_DECOMP(0x147920, FileStatics_147920, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x691350u});
        g.st32(0x6BEE60u, made);
    }
    retVoid(ctx);
}
} // namespace fn_00147920

// ===== 0x147960 Construct_147960 (was 00147960_Construct_147960.cpp) =====
// 0x147960 Construct_147960(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), vtables
// +0x3C = 0x6912A0, +0x48 = 0x691180, +0x84 = 0x691140, +0x34 = 0x6912C0; +0xD8 = +0xDC = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00147960 {
PS2X_DECOMP(0x147960, Construct_147960, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6912A0u);
    g.st32(o + 0x48, 0x691180u);
    g.st32(o + 0x84, 0x691140u);
    g.st32(o + 0x34, 0x6912C0u);
    g.st32(o + 0xD8, 0);
    g.st32(o + 0xDC, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00147960

// ===== 0x1479C0 SetVtables_1479C0 (was 001479c0_SetVtables_1479C0.cpp) =====
// 0x1479C0 SetVtables_1479C0(obj): part of a destructor: sets its vtables, +0x3C = 0x6912A0, +0x48 = 0x691180,
// +0x84 = 0x691140 and +0x34 = 0x6912C0, then hands over to func_13B858 (0x13B858)(obj)
#include "ps2x_decomp.h"
namespace fn_001479c0 {
PS2X_DECOMP(0x1479C0, SetVtables_1479C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x6912A0u);
    setReg(ctx, 6, 0x691180u);
    setReg(ctx, 7, 0x691140u);
    setReg(ctx, 8, 0x6912C0u);
    g.st32(obj + 0x3C, 0x6912A0u);
    g.st32(obj + 0x48, 0x691180u);
    g.st32(obj + 0x84, 0x691140u);
    g.st32(obj + 0x34, 0x6912C0u);
    call(rdram, ctx, runtime, 0x13B858u);
    retVoid(ctx);
}
} // namespace fn_001479c0

// ===== 0x147A10 Call13BA18_147A10 (was 00147a10_Call13BA18_147A10.cpp) =====
// 0x147A10 Call13BA18_147A10(a0, a1, a2, a3): func_13BA18 (0x13BA18) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00147a10 {
PS2X_DECOMP(0x147A10, Call13BA18_147A10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13BA18u);
    retVoid(ctx);
}
} // namespace fn_00147a10

// ===== 0x147A30 RefreshThenFinish_147A30 (was 00147a30_RefreshThenFinish_147A30.cpp) =====
// 0x147A30 RefreshThenFinish_147A30(obj): CallIfFieldC_13B928 (0x13B928)(obj); then when obj->+0xDC is set,
// func_107C40 (0x107C40)(obj + 0x4C) and returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_00147a30 {
PS2X_DECOMP(0x147A30, RefreshThenFinish_147A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13B928u);
    const uint32_t count = g.ld32(obj + 0xDC);
    setReg(ctx, 2, count);
    if (count != 0)
        call(rdram, ctx, runtime, 0x107C40u, {obj + 0x4C});
    retVoid(ctx);
}
} // namespace fn_00147a30

// ===== 0x147A68 StaticConstructors_147A68 (was 00147a68_StaticConstructors_147A68.cpp) =====
// 0x147A68 StaticConstructors_147A68(): runs the static constructors of one source file: func_147920 (0x147920)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00147a68 {
PS2X_DECOMP(0x147A68, StaticConstructors_147A68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x147920u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00147a68

// ===== 0x147A88 Destruct_147A88 (was 00147a88_Destruct_147A88.cpp) =====
// 0x147A88 Destruct_147A88(obj, x): the destructor body: the vtables 0x691508 (+0x3C), 0x6913E8 (+0x48),
// 0x6913A8 (+0x84) and 0x691528 (+0x34) go back in, the ids +0xE0, +0xE8, +0xF0, +0x108, +0x110, +0x118 are freed
// (func_1FEB08 (0x1FEB08)), +0xF8, +0x100 and 0x6F8880 are taken off the listener list +0x38 (func_1FEC30 (0x1FEC30))
// and
// the first two freed, then func_1FEFB0 (0x1FEFB0)(id, 2) for all eight in reverse and the base destructor
// func_1479C0
// (0x1479C0)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00147a88 {
PS2X_DECOMP(0x147A88, Destruct_147A88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x691508u);
    g.st32(obj + 0x48, 0x6913E8u);
    g.st32(obj + 0x84, 0x6913A8u);
    g.st32(obj + 0x34, 0x691528u);
    const uint32_t list = obj + 0x38;
    const uint32_t freed[] = {0xE0u, 0xE8u, 0xF0u, 0x108u, 0x110u, 0x118u};
    for (const uint32_t off : freed)
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x100});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    const uint32_t ids[] = {0x118u, 0x110u, 0x108u, 0x100u, 0xF8u, 0xF0u, 0xE8u, 0xE0u};
    for (const uint32_t off : ids)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1479C0u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_00147a88

// ===== 0x147C18 ReadRecords_147C18 (was 00147c18_ReadRecords_147C18.cpp) =====
// 0x147C18 ReadRecords_147C18(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEE68) after func_147878 (0x147878)(obj,
// x)):
// kinds 0, 1 give func_1FF380 (0x1FF380)(obj + 0xE0 / + 0xF0, r + 8, 0x691360), kinds 2, 3 func_1FF3D0 (0x1FF3D0)(obj
// +
// 0x38, obj + 0xF8 / + 0x100, r + 8, 0), kinds 4-6 func_1FF380(obj + 0x108 / + 0x110 / + 0x118, r + 8, 0x691370),
// kinds 7, 8 the flags +0x130 / +0x134 (r->+8 != 0), kind 9 the float +0x138
#include "ps2x_decomp.h"
namespace fn_00147c18 {
PS2X_DECOMP(0x147C18, ReadRecords_147C18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x147878u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x691380
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xE0, r + 8, 0x691360u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xF0, r + 8, 0x691360u});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF8, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x100, r + 8, 0});
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x108, r + 8, 0x691370u});
                break;
            case 5:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x110, r + 8, 0x691370u});
                break;
            case 6:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x118, r + 8, 0x691370u});
                break;
            case 7:
                g.st32(obj + 0x130, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 8:
                g.st32(obj + 0x134, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 9:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x138, ctx->f[0]);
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
} // namespace fn_00147c18

// ===== 0x147DB0 UpdateHoming_147DB0 (was 00147db0_UpdateHoming_147DB0.cpp) =====
// 0x147DB0 UpdateHoming_147DB0(obj, dt): moves a homing object (a moth / flying item) along its path of targets. A
// pause (+0x140, +0x144 counting down by dt) holds it. Otherwise, by the leg it is on (+0x13C), reaching the end
// point
// +0x12C (outbound) or +0x120 (back) (IsNearPart40_148630 (0x148630)) sends the handle +0x110 / +0x118 a message
// (when
// its count +0x116 / +0x11E is above 0, NotifyAndRelease_1FF460 (0x1FF460)) and flips the leg when +0x130 allows it
// (else InitPart38_148470 (0x148470)). Reaching the current target +0x128 tells the handle +0x108 (count +0x10E),
// makes
// it the last target (+0x124), starts its pause (its +0x54), and takes its next target (+0x4C outbound, +0x50 back)
// by
// name into +0xE8 (Call1FEB08Then1FE690_1FF380 (0x1FF380) with 0x691360; the handle's answer), aiming at it
// (AimVelocityAt_1484E8 (0x1484E8)) or, with none, InitPart38. Between targets it flies on at its velocity +0x148
// (its
// length times dt a step; the last step lands on the target, the velocity then being the gap over dt, else it is
// re-aimed), moving its frame (GetPart40_13C330 (0x13C330), ClearFlags20003_24B650 (0x24B650),
// LinkIntoList731084_2264B8 (0x2264B8)). Returns what the game leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00147db0 {
PS2X_DECOMP(0x147DB0, UpdateHoming_147DB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t msg = frame.at(0), gap = frame.at(0x10);
    const uint32_t kNone = 0x701A70u; // the empty handle
    if (g.ld32(obj + 0x140) != 0)
    {
        const uint32_t paused = g.ld32(obj + 0x140);
        ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x144), dt);
        g.stf(obj + 0x144, ctx->f[0]);
        if (!setCC(ctx, FPU_C_LE_S(ctx->f[0], 0.0f)))
        {
            ret(ctx, paused);
            return;
        }
        g.st32(obj + 0x140, 0);
    }
    // a message {handle, obj} when the count (a halfword) is above 0
    auto tell = [&](uint32_t countAt, uint32_t handleAt) {
        if (static_cast<int16_t>(g.ld16(obj + countAt)) <= 0)
            return;
        const uint32_t handle = g.ld32(obj + handleAt);
        g.st32(msg, handle);
        g.st32(msg + 4, obj);
        if (handle != g.ld32(kNone) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
    };
    uint32_t v0 = g.ld32(obj + 0x13C);
    if (v0 == 0)
    {
        const uint32_t end = g.ld32(obj + 0x12C);
        if (end != 0 && call(rdram, ctx, runtime, 0x148630u, {obj, end}) != 0)
        {
            tell(0x116, 0x110);
            if (g.ld32(obj + 0x130) == 0)
            {
                call(rdram, ctx, runtime, 0x148470u, {obj});
                retVoid(ctx);
                return;
            }
            g.st32(obj + 0x13C, 1);
            ret(ctx, 1);
            return;
        }
        v0 = 0;
    }
    else
    {
        const uint32_t start = g.ld32(obj + 0x120);
        if (start != 0)
        {
            v0 = call(rdram, ctx, runtime, 0x148630u, {obj, start});
            if (v0 != 0)
            {
                tell(0x11E, 0x118);
                const uint32_t allow = g.ld32(obj + 0x130);
                if (allow == 0)
                {
                    call(rdram, ctx, runtime, 0x148470u, {obj});
                    retVoid(ctx);
                    return;
                }
                g.st32(obj + 0x13C, 0);
                ret(ctx, allow);
                return;
            }
        }
    }
    const uint32_t target = g.ld32(obj + 0x128);
    if (target == 0)
    {
        ret(ctx, v0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x148630u, {obj, target}) != 0)
    {
        tell(0x10E, 0x108);
        const uint32_t reached = g.ld32(obj + 0x128);
        g.st32(obj + 0x124, reached);
        const float pause = g.ldf(reached + 0x54);
        ctx->f[0] = 0.0f;
        if (setCC(ctx, FPU_C_LT_S(0.0f, pause)))
        {
            g.stf(obj + 0x144, pause);
            g.st32(obj + 0x140, 1);
        }
        bool aimed = false;
        const uint32_t name = g.ld32(g.ld32(obj + 0x128) + (g.ld32(obj + 0x13C) != 0 ? 0x50 : 0x4C));
        setReg(ctx, 5, name);
        if (name != 0)
        {
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xE8, name, 0x691360u});
            const uint32_t handle = g.ld32(obj + 0xE8);
            g.st32(msg, handle);
            g.st32(msg + 4, 0);
            if (handle != g.ld32(kNone) && g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {msg});
            const uint32_t next = g.ld32(msg + 4);
            if (next != 0)
            {
                g.st32(obj + 0x128, next);
                aimed = true;
            }
        }
        else
        {
            setReg(ctx, 6, 0x690000u); // a2: left from a lui
        }
        if (aimed)
            call(rdram, ctx, runtime, 0x1484E8u, {obj, g.ld32(obj + 0x124), g.ld32(obj + 0x128)});
        else
            call(rdram, ctx, runtime, 0x148470u, {obj});
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x24EAA0u, {obj + 0x148});
    const float step = FPU_MUL_S(ctx->f[0], dt);
    for (uint32_t c = 0; c < 0xC; c += 4)
    {
        const uint32_t to = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(obj + 0x128)});
        const uint32_t from = call(rdram, ctx, runtime, 0x13C330u, {obj});
        g.stf(gap + c, FPU_SUB_S(g.ldf(to + c), g.ldf(from + c)));
    }
    call(rdram, ctx, runtime, 0x24EAA0u, {gap});
    if (setCC(ctx, FPU_C_LT_S(ctx->f[0], step)))
    {
        if (dt == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        const float k = FPU_DIV_S(1.0f, dt);
        g.stf(obj + 0x148, FPU_MUL_S(g.ldf(gap + 0), k));
        g.stf(obj + 0x150, FPU_MUL_S(g.ldf(gap + 8), k));
        g.stf(obj + 0x14C, FPU_MUL_S(g.ldf(gap + 4), k));
    }
    else
    {
        call(rdram, ctx, runtime, 0x1484E8u, {obj, g.ld32(obj + 0x124), g.ld32(obj + 0x128)});
    }
    for (uint32_t c = 0; c < 0xC; c += 4)
    {
        const uint32_t p = call(rdram, ctx, runtime, 0x13C330u, {obj});
        g.stf(p + c, FPU_ADD_S(g.ldf(p + c), FPU_MUL_S(g.ldf(obj + 0x148 + c), dt)));
    }
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
} // namespace fn_00147db0

// ===== 0x148148 FileStatics_148148 (was 00148148_FileStatics_148148.cpp) =====
// 0x148148 FileStatics_148148(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BEE68 = func_1FC9A8 (0x1FC9A8)(0x6915B8) and the
// pool
// at 0x6BEE70 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6915B8, New148210_1481C8 (0x1481C8), 0x154));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00148148 {
PS2X_DECOMP(0x148148, FileStatics_148148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BEE68u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6915B8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEE70u, 0x6915B8u, 0x1481C8u, 0x154});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BEE70u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00148148

// ===== 0x1481C8 New148210_1481C8 (was 001481c8_New148210_1481C8.cpp) =====
// 0x1481C8 New148210_1481C8(owner): allocates 0x154 bytes (func_2023C0 (0x2023C0)(0x154, 2)),
// constructs it with func_148210 (0x148210)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001481c8 {
PS2X_DECOMP(0x1481C8, New148210_1481C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x154, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x148210u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001481c8

// ===== 0x148210 Construct_148210 (was 00148210_Construct_148210.cpp) =====
// 0x148210 Construct_148210(obj): a constructor: the base constructor func_147960 (0x147960)(obj), vtables
// +0x3C = 0x691508, +0x84 = 0x6913A8, +0x34 = 0x691528, +0x48 = 0x6913E8, the members at +0xE0, +0xE8, +0xF0, +0xF8,
// +0x100, +0x108, +0x110, +0x118 set up (func_1FEF98 (0x1FEF98)), +0x138 = 1.0f, and +0x120 .. +0x134, +0x13C ..
// +0x144 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00148210 {
PS2X_DECOMP(0x148210, Construct_148210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x147960u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x691508u);
    g.st32(o + 0x84, 0x6913A8u);
    g.st32(o + 0x34, 0x691528u);
    g.st32(o + 0x48, 0x6913E8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xE0, 0x6913A8u, 0x691528u});
    for (uint32_t at = 0xE8; at <= 0x118; at += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    ctx->f[0] = 1.0f;
    g.st32(o + 0x120, 0);
    g.stf(o + 0x138, 1.0f);
    for (const uint32_t at : {0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u, 0x13Cu, 0x140u, 0x144u})
        g.st32(o + at, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00148210

// ===== 0x1482D8 HandleMessage_1482D8 (was 001482d8_HandleMessage_1482D8.cpp) =====
// 0x1482D8 HandleMessage_1482D8(obj, msg): the base handler func_147A10 (0x147A10)(obj, msg); then while
// obj->+0xD8 is 0: the message obj->+0xF8 -> func_148398 (0x148398)(obj) when +0x128 is 0, else func_1484A8
// (0x1484A8)(obj); once +0xD8 is set: the message obj->+0x100 -> func_148470 (0x148470)(obj), the one at *0x6F8880 ->
// method 0x80 of obj's vtable at +0x34 with the float at msg->+4->+8
#include "ps2x_decomp.h"
namespace fn_001482d8 {
PS2X_DECOMP(0x1482D8, HandleMessage_1482D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x147A10u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (g.ld32(obj + 0xD8) == 0)
    {
        setReg(ctx, 2, g.ld32(obj + 0xF8));
        if (id != g.ld32(obj + 0xF8))
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, g.ld32(obj + 0x128) == 0 ? 0x148398u : 0x1484A8u, {obj});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x100))
    {
        call(rdram, ctx, runtime, 0x148470u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id != g.ld32(0x6F8880u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vt = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x80));
    const uint32_t method = g.ld32(vt + 0x84);
    setReg(ctx, 2, vt);
    ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
    call(rdram, ctx, runtime, method, {obj + delta, method});
    retVoid(ctx);
}
} // namespace fn_001482d8

// ===== 0x148398 Start_148398 (was 00148398_Start_148398.cpp) =====
// 0x148398 Start_148398(obj): asks the sound obj->+0xE0 for a word ({handle, 0} on the stack given to
// func_1FF460 (0x1FF460) unless the handle is the "none" handle *0x701A70 or its word +0 is 0, the answer in the
// second word); a nonzero answer goes to +0x120 and +0x128, gives func_1484E8 (0x1484E8)(obj, 0, it), registers the
// message 0x6F8880 on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)) and sets +0xD8 = 1; then the same ask of the
// sound +0xF0 when set, a nonzero answer going to +0x12C
#include "ps2x_decomp.h"
namespace fn_00148398 {
PS2X_DECOMP(0x148398, Start_148398, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t handle = g.ld32(obj + 0xE0);
    g.st32(frame.at(0x4), 0);
    g.st32(frame.at(0x0), handle);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x0)});
    const uint32_t answer = g.ld32(frame.at(4));
    setReg(ctx, 2, answer);
    if (answer != 0)
    {
        g.st32(obj + 0x120, answer);
        g.st32(obj + 0x128, answer);
        call(rdram, ctx, runtime, 0x1484E8u, {obj, 0, answer});
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
        g.st32(obj + 0xD8, 1);
        setReg(ctx, 2, 1);
    }
    const uint32_t handle2 = g.ld32(obj + 0xF0);
    if (handle2 == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(frame.at(0x4), 0);
    g.st32(frame.at(0x0), handle2);
    if (handle2 != g.ld32(0x701A70u) && g.ld32(handle2) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x0)});
    const uint32_t answer2 = g.ld32(frame.at(4));
    if (answer2 != 0)
        g.st32(obj + 0x12C, answer2);
    ret(ctx, answer2);
}
} // namespace fn_00148398

// ===== 0x148470 InitPart38_148470 (was 00148470_InitPart38_148470.cpp) =====
// 0x148470 InitPart38_148470(obj): func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880), then obj->+0xD8 = 0;
// returns what the call returned
#include "ps2x_decomp.h"
namespace fn_00148470 {
PS2X_DECOMP(0x148470, InitPart38_148470, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    g.st32(obj + 0xD8, 0);
    retVoid(ctx);
}
} // namespace fn_00148470

// ===== 0x1484A8 PlayPart38_1484A8 (was 001484a8_PlayPart38_1484A8.cpp) =====
// 0x1484A8 PlayPart38_1484A8(obj): Call1FECD8IfNot701A70_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000),
// then obj->+0xD8 = 1; returns 1
#include "ps2x_decomp.h"
namespace fn_001484a8 {
PS2X_DECOMP(0x1484A8, PlayPart38_1484A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0xD8, 1);
    ret(ctx, 1);
}
} // namespace fn_001484a8

// ===== 0x1484E8 AimVelocityAt (was 001484e8_AimVelocityAt.cpp) =====
// 0x1484E8 AimVelocityAt(obj, src, target): speed = obj->+0x138, or with a src (all 64 bits) and
// obj->+0x134 set: src->+0x58 (src->+0x5C when obj->+0x13C is set), back to obj->+0x138 when that is 0 or less;
// obj->+0x148 = GetPart40 (0x13C330)(target) - GetPart40(obj) (called again for each of x, y, z), and unless that is
// 0 it is made unit length (Vec3Normalize (0x24EA20)) and scaled by the speed; returns what the last call returned

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001484e8 {
PS2X_DECOMP(0x1484E8, AimVelocityAt, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4), targetWhole = reg64(ctx, 6);
    float speed;
    if (reg64(ctx, 5) == 0 || g.ld32(obj + 0x134) == 0)
        speed = g.ldf(obj + 0x138);
    else
    {
        const uint32_t src = arg(ctx, 1);
        speed = g.ld32(obj + 0x13C) == 0 ? g.ldf(src + 0x58) : g.ldf(src + 0x5C);
        if (setCC(ctx, FPU_C_LE_S(speed, 0.0f)))
            speed = g.ldf(obj + 0x138);
    }
    float d = 0.0f;
    for (uint32_t k = 0; k < 12; k += 4)
    {
        setReg64(ctx, 4, targetWhole);
        const uint32_t to = call(rdram, ctx, runtime, 0x13C330u);
        setReg64(ctx, 4, objWhole);
        const uint32_t from = call(rdram, ctx, runtime, 0x13C330u);
        d = FPU_SUB_S(g.ldf(to + k), g.ldf(from + k));
        g.stf(obj + 0x148 + k, d);
    }
    const float x = g.ldf(obj + 0x148), y = g.ldf(obj + 0x14C);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(d, d));
    if (setCC(ctx, FPU_C_EQ_S(len2, 0.0f)))
    {
        ctx->f[0] = len2;
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x148, obj + 0x148});
    const float nx = FPU_MUL_S(g.ldf(obj + 0x148), speed);
    const float ny = FPU_MUL_S(g.ldf(obj + 0x14C), speed);
    const float nz = FPU_MUL_S(g.ldf(obj + 0x150), speed);
    g.stf(obj + 0x148, nx);
    g.stf(obj + 0x14C, ny);
    g.stf(obj + 0x150, nz);
    ctx->f[0] = nz;
    retVoid(ctx);
}
} // namespace fn_001484e8

// ===== 0x148630 IsNearPart40 (was 00148630_IsNearPart40.cpp) =====
// 0x148630 IsNearPart40(a, b): 1 if the squared distance between the points at +0x40 of a->+0x40 and of b->+0x40 is
// below 0.0001 (the difference goes to a 16-byte stack frame), else 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00148630 {
PS2X_DECOMP(0x148630, IsNearPart40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x10;
    const uint32_t pa = g.ld32(arg(ctx, 0) + 0x40) + 0x10, pb = g.ld32(arg(ctx, 1) + 0x40) + 0x10;
    ctx->f[2] = g.ldf(pa + 0x30);
    ctx->f[0] = g.ldf(pb + 0x30);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
    g.stf(sp, ctx->f[2]);
    ctx->f[0] = g.ldf(pb + 0x34);
    ctx->f[3] = g.ldf(pa + 0x34);
    ctx->f[3] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
    g.stf(sp + 4, ctx->f[3]);
    ctx->f[1] = g.ldf(pa + 0x38);
    ctx->f[0] = g.ldf(pb + 0x38);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
    g.stf(sp + 8, ctx->f[1]);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[2]);
    ctx->f[0] = asFloat(0x38D1B717u); // 0.0001
    ctx->f[3] = FPU_MUL_S(ctx->f[3], ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[3]);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[1]);
    const bool near = setCC(ctx, FPU_C_LT_S(ctx->f[2], ctx->f[0]));
    setReg(ctx, 29, sp + 0x10);
    ret(ctx, near ? 1 : 0);
}
} // namespace fn_00148630
