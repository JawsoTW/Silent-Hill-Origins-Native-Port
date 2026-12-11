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
