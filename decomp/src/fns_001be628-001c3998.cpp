// Hand-written game functions 0x1BE628 to 0x1C3998 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1BE628 Capture_1BE628
//   0x1BE6C0 Confirm_1BE6C0
//   0x1BE7A8 Call1FF460_6B43C8
//   0x1BE7F0 InitStyle_1BE7F0
//   0x1BE908 Dtor_69D700
//   0x1BE938 LoadTwo_1BE938
//   0x1BE978 InitOrder4
//   0x1BE9F0 InitObject69D7E0
//   0x1BEA48 Destroy_1BEA48
//   0x1BEAF8 SetIcon_1BEAF8
//   0x1BEBA8 LoadRes_1BEBA8
//   0x1BEC10 Overshoot_1BEC10
//   0x1BEC50 Dtor_69D7E0
//   0x1BECE8 ConstructSpriteMenu_1BECE8
//   0x1BEFE8 OpenLabelMenu_1BEFE8
//   0x1BF158 OpenEntry_1BF158
//   0x1BF368 PickDirection_1BF368
//   0x1BF600 RefreshSpriteMenu_1BF600
//   0x1BF938 DrawSpriteMenu_1BF938
//   0x1BFBA0 DrawLinkArrows_1BFBA0
//   0x1BFF38 StepSpriteMenu_1BFF38
//   0x1C0160 StepTabMenu_1C0160
//   0x1C02C0 Toggle_1C02C0
//   0x1C03E8 ZoomRect_1C03E8
//   0x1C0598 FitRect_1C0598
//   0x1C0738 ScalePairs_1C0738
//   0x1C07C0 DrawPanelPart_1C07C0
//   0x1C09B8 RebuildSpriteList_1C09B8
//   0x1C0CC8 FitScreenSprite_1C0CC8
//   0x1C0EB8 SpreadPanel_1C0EB8
//   0x1C0FE8 Dtor_69DD20
//   0x1C1098 DestroyListMenu_1C1098
//   0x1C1178 Start_1C1178
//   0x1C11E8 Forward2C8_1C11E8
//   0x1C1208 FindEntry_1C1208
//   0x1C12B8 LookupValue_1C12B8
//   0x1C1348 Call1B40B8_2DC
//   0x1C1380 Call1B4198At2A0
//   0x1C13F0 Start_1C13F0
//   0x1C1480 Place_1C1480
//   0x1C14E8 SetScaled_1C14E8
//   0x1C1548 SetScaled_1C1548
//   0x1C15A8 MoveX_1C15A8
//   0x1C1608 MoveY_1C1608
//   0x1C1670 ClampView_1C1670
//   0x1C1750 DuplicateHalves4
//   0x1C1750 DuplicateRows_1C1750
//   0x1C1780 FreeItems_1C1780
//   0x1C1838 DrawItems_1C1838
//   0x1C18E8 ScalePairsList318
//   0x1C1940 DuplicateHalvesList318
//   0x1C1988 Call1C07C0WithTag
//   0x1C19F0 InitLeverObject_1C19F0
//   0x1C1BF8 ResetIconList_1C1BF8
//   0x1C1E30 DrawIconList_1C1E30
//   0x1C2180 HandleIconListInput_1C2180
//   0x1C2490 ScrollIcons_1C2490
//   0x1C2698 Dtor_69DE18
//   0x1C26C0 SyncParts_1C26C0
//   0x1C26F8 StepSlidePair_1C26F8
//   0x1C27C8 Lookup_1C27C8
//   0x1C2830 ConstructGaugeMenu_1C2830
//   0x1C2C08 OpenStatMenu_1C2C08
//   0x1C2D98 DrawStatList_1C2D98
//   0x1C3080 StepStatBars_1C3080
//   0x1C3228 InitOptions_1C3228
//   0x1C33D0 FormatReading_1C33D0
//   0x1C3578 HandleCountInput_1C3578
//   0x1C3690 Dtor_69E0F8
//   0x1C3740 Start_1C3740
//   0x1C3798 SetColor_1C3798
//   0x1C3838 LookupNamed_1C3838
//   0x1C38A8 SumAtLeast250
//   0x1C3930 SetLimit_1C3930
//   0x1C3998 Start_1C3998

// ===== 0x1BE628 Capture_1BE628 (was 001be628_Capture_1BE628.cpp) =====
// 0x1BE628 Capture_1BE628(obj, x): by the flags at obj+0x10 / +0x14 / +0x18: +0x5C = 0x18F650(*0x338B2C); +0x60 =
// 0x191148(*0x338B2C, x) when x+0x54 is 14, else whether (*0x338B2C)+0x6C is x; +0x64 = x+0x68.
#include "ps2x_decomp.h"
namespace fn_001be628 {
PS2X_DECOMP(0x1BE628, Capture_1BE628, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (g.ld32(obj + 0x10u) != 0)
        g.st32(obj + 0x5Cu, call(rdram, ctx, runtime, 0x18F650u, {g.ld32(0x338B2Cu)}));
    if (g.ld32(obj + 0x14u) != 0)
    {
        if (g.ld32(x + 0x54u) == 14u)
            g.st32(obj + 0x60u, call(rdram, ctx, runtime, 0x191148u, {g.ld32(0x338B2Cu), x}));
        else
        {
            const uint32_t w = g.ld32(0x338B2Cu);
            setReg(ctx, 4, w);
            g.st32(obj + 0x60u, g.ld32(w + 0x6Cu) == x ? 1u : 0u);
        }
    }
    const uint32_t f = g.ld32(obj + 0x18u);
    setReg(ctx, 2, f);
    if (f != 0)
    {
        const uint32_t v = g.ld32(x + 0x68u);
        g.st32(obj + 0x64u, v);
        setReg(ctx, 2, v);
    }
    retVoid(ctx);
}
} // namespace fn_001be628

// ===== 0x1BE6C0 Confirm_1BE6C0 (was 001be6c0_Confirm_1BE6C0.cpp) =====
// 0x1BE6C0 Confirm_1BE6C0(obj): step +0x2C's kind (words at +0x1C): 4 flips +0x64; then by kind (a jump table at
// 0x69D750) the menu at +0x38 runs 0x1BBD18, 0x1BBEC0, 0x1BBF88, 0x1BC0A8 or 0x1BC1E0; kind 1 (read again) clears +0.
#include "ps2x_decomp.h"
namespace fn_001be6c0 {
PS2X_DECOMP(0x1BE6C0, Confirm_1BE6C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    static const uint32_t kActions[5] = {0x1BBD18u, 0x1BBEC0u, 0x1BBF88u, 0x1BC0A8u, 0x1BC1E0u};
    const uint32_t kinds = obj + 0x1Cu;
    setReg(ctx, 6, kinds);
    if (g.ld32(kinds + (g.ld32(obj + 0x2Cu) << 2)) == 4)
        g.st32(obj + 0x64u, g.ld32(obj + 0x64u) ^ 1u);
    const uint32_t kind = g.ld32(kinds + (g.ld32(obj + 0x2Cu) << 2));
    const uint32_t menu = g.ld32(obj + 0x38u);
    setReg(ctx, 4, kind);
    setReg(ctx, 5, menu);
    setReg(ctx, 3, kind < 5u ? 1u : 0u);
    if (kind < 5u)
    {
        setReg(ctx, 2, 0x69D750u);
        setReg(ctx, 3, (kind << 2) + 0x69D750u);
        call(rdram, ctx, runtime, kActions[kind], {menu});
    }
    const uint32_t at = obj + (g.ld32(obj + 0x2Cu) << 2);
    setReg(ctx, 2, at);
    setReg(ctx, 3, g.ld32(at + 0x1Cu));
    setReg(ctx, 4, 1);
    if (g.ld32(at + 0x1Cu) == 1)
        g.st32(obj, 0);
    retVoid(ctx);
}
} // namespace fn_001be6c0

// ===== 0x1BE7A8 Call1FF460_6B43C8 (was 001be7a8_Call1FF460_6B43C8.cpp) =====
// 0x1BE7A8 Call1FF460_6B43C8(out): *out = 0; h = word at 0x6B43C8; unless h is the word at 0x701A70 or *h is 0,
// 0x1FF460(&{h, 0}) with the pair on the stack (0x20-byte frame, the return address at +0x10). v0 is left as
// 0x6B0000 or *h when nothing is called, as in the game.
#include "ps2x_decomp.h"
namespace fn_001be7a8 {
PS2X_DECOMP(0x1BE7A8, Call1FF460_6B43C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(arg(ctx, 0), 0);
    const uint32_t h = g.ld32(0x6B43C8u);
    if (h == g.ld32(0x701A70u))
    {
        ret(ctx, 0x6B0000u);
        return;
    }
    setReg(ctx, 5, h);
    const uint32_t first = g.ld32(h);
    setReg(ctx, 4, f.at(0));
    if (first == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0), h);
    g.st32(f.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
} // namespace fn_001be7a8

// ===== 0x1BE7F0 InitStyle_1BE7F0 (was 001be7f0_InitStyle_1BE7F0.cpp) =====
// 0x1BE7F0 InitStyle_1BE7F0(style): vtable +0xF8 = 0x69D700, +0xE8 = 0.2, +0xEC = 5.0, +0xDC/+0xE0/+0xE4/+0xF0
// cleared, and the first 0xDC bytes copied from the defaults at 0x339330. Returns style (f0 = 0.2).
#include "ps2x_decomp.h"
namespace fn_001be7f0 {
PS2X_DECOMP(0x1BE7F0, InitStyle_1BE7F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t style = arg(ctx, 0);
    const uint32_t kDefaults = 0x339330u;
    g.st32(style + 0xF8u, 0x69D700u);
    g.stf(style + 0xE8u, asFloat(0x3E4CCCCDu));
    g.stf(style + 0xECu, 5.0f);
    g.st32(style + 0xDCu, 0);
    g.st32(style + 0xE0u, 0);
    g.st32(style + 0xE4u, 0);
    g.st32(style + 0xF0u, 0);
    for (uint32_t k = 0; k < 0xDCu; k += 4)
        g.st32(style + k, g.ld32(kDefaults + k));
    ctx->f[0] = asFloat(0x3E4CCCCDu);
    ctx->f[1] = 5.0f;
    setReg64(ctx, 3, g.ld64(kDefaults + 0xC0u));
    ret(ctx, style);
}
} // namespace fn_001be7f0

// ===== 0x1BE908 Dtor_69D700 (was 001be908_Dtor_69D700.cpp) =====
// 0x1BE908 Dtor_69D700(obj, flags): destructor of a class whose vtable word is at +0xF8: puts back 0x69D700, and
// frees obj (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001be908 {
PS2X_DECOMP(0x1BE908, Dtor_69D700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x69D700u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    st32(rdram, obj + 0xF8u, 0x69D700u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {});
    retVoid(ctx);
}
} // namespace fn_001be908

// ===== 0x1BE938 LoadTwo_1BE938 (was 001be938_LoadTwo_1BE938.cpp) =====
// 0x1BE938 LoadTwo_1BE938(obj): obj+0xF0 / +0xF4 = 0x1B44D0 of the names at 0x33931C / 0x339320.
#include "ps2x_decomp.h"
namespace fn_001be938 {
PS2X_DECOMP(0x1BE938, LoadTwo_1BE938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xF0u, call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x33931Cu)}));
    setReg(ctx, 2, 0x340000u);
    g.st32(obj + 0xF4u, call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x339320u)}));
    retVoid(ctx);
}
} // namespace fn_001be938

// ===== 0x1BE978 InitOrder4 (was 001be978_InitOrder4.cpp) =====
// 0x1BE978 InitOrder4(obj, up): obj->+0xE0 = up, +0xDC = 1, +0xE4 = 0, then numbers the four 0x2C-byte records:
// up: +0x54/+0x80/+0xAC/+0xD8 = 0..3 and +0x28 = -1; else +0xAC/+0x80/+0x54/+0x28 = 4..1 and +0xD8 = -1.
// Returns -1.
#include "ps2x_decomp.h"
namespace fn_001be978 {
PS2X_DECOMP(0x1BE978, InitOrder4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), up = arg(ctx, 1);
    g.st32(obj + 0xE0, up);
    g.st32(obj + 0xDC, 1);
    g.st32(obj + 0xE4, 0);
    if (up != 0)
    {
        for (uint32_t i = 0; i < 4; ++i)
            g.st32(obj + 0x54 + i * 0x2C, i);
        g.st32(obj + 0x28, 0xFFFFFFFFu);
    }
    else
    {
        for (uint32_t i = 0; i < 4; ++i)
            g.st32(obj + 0xAC - i * 0x2C, 4 - i);
        g.st32(obj + 0xD8, 0xFFFFFFFFu);
    }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001be978

// ===== 0x1BE9F0 InitObject69D7E0 (was 001be9f0_InitObject69D7E0.cpp) =====
// 0x1BE9F0 InitObject69D7E0(obj): zeroes obj+0 to +0x40 except +0x28 = 0x69D7E0 (a table of methods); returns obj.
#include "ps2x_decomp.h"
namespace fn_001be9f0 {
PS2X_DECOMP(0x1BE9F0, InitObject69D7E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x28, 0x69D7E0u);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x40, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001be9f0

// ===== 0x1BEA48 Destroy_1BEA48 (was 001bea48_Destroy_1BEA48.cpp) =====
// 0x1BEA48 Destroy_1BEA48(obj, flags): base destructor 0x1BD758(obj); the list at obj+0x1C {count, head, tail, vtable
// 0x69D7E0 at +0xC; nodes +0 next, +4 prev} is unlinked node by node; obj is freed (0x2022E0) for flags bit 0.
#include "ps2x_decomp.h"
namespace fn_001bea48 {
PS2X_DECOMP(0x1BEA48, Destroy_1BEA48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1BD758u, {obj, flags});
    const uint32_t list = obj + 0x1Cu;
    setReg(ctx, 5, list);
    g.st32(list + 0xCu, 0x69D7E0u);
    while (const uint32_t node = g.ld32(list + 4u))
    {
        const uint32_t prev = g.ld32(node + 4u), next = g.ld32(node);
        if (prev != 0)
            g.st32(prev, next);
        else
            g.st32(list + 4u, next);
        const uint32_t next2 = g.ld32(node), prev2 = g.ld32(node + 4u);
        if (next2 != 0)
            g.st32(next2 + 4u, prev2);
        else
            g.st32(list + 8u, prev2);
        g.st32(list, g.ld32(list) - 1u);
        setReg(ctx, 3, node);
        setReg(ctx, 4, next2);
    }
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001bea48

// ===== 0x1BEAF8 SetIcon_1BEAF8 (was 001beaf8_SetIcon_1BEAF8.cpp) =====
// 0x1BEAF8 SetIcon_1BEAF8(obj, name, x f12, y f13, x2 f14, y2 f15): obj+0x38 = name, its resource loaded once
// (0x1B44D0) into +0x3C (+0x40 = its first word); the rectangle {x, y + 9, x2, y2 - 12} at obj+0 and +0x14 = +0x18 = 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001beaf8 {
PS2X_DECOMP(0x1BEAF8, SetIcon_1BEAF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const float x = ctx->f[12], y = ctx->f[13], x2 = ctx->f[14], y2 = ctx->f[15];
    g.st32(obj + 0x38u, name);
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 2, g.ld32(obj + 0x3Cu));
        if (g.ld32(obj + 0x3Cu) == 0)
        {
            const uint32_t res = call(rdram, ctx, runtime, 0x1B44D0u, {name});
            g.st32(obj + 0x3Cu, res);
            setReg(ctx, 3, g.ld32(res));
            g.st32(obj + 0x40u, g.ld32(res));
        }
    }
    ctx->f[0] = FPU_ADD_S(y, 9.0f);
    ctx->f[1] = FPU_SUB_S(y2, 12.0f);
    g.stf(obj, x);
    g.stf(obj + 8u, x2);
    g.st32(obj + 0x18u, 0);
    g.stf(obj + 4u, ctx->f[0]);
    g.stf(obj + 0xCu, ctx->f[1]);
    g.st32(obj + 0x14u, 0);
    retVoid(ctx);
}
} // namespace fn_001beaf8

// ===== 0x1BEBA8 LoadRes_1BEBA8 (was 001beba8_LoadRes_1BEBA8.cpp) =====
// 0x1BEBA8 LoadRes_1BEBA8(obj, hold): when obj+0x38 names something, obj+0x3C = res = 0x1B44D0(it), obj+0x40 =
// res[0], and res's use count (+0x54) goes up for hold and down otherwise.
#include "ps2x_decomp.h"
namespace fn_001beba8 {
PS2X_DECOMP(0x1BEBA8, LoadRes_1BEBA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t hold = reg64(ctx, 5);
    if (const uint32_t name = g.ld32(obj + 0x38u))
    {
        const uint32_t res = call(rdram, ctx, runtime, 0x1B44D0u, {name});
        g.st32(obj + 0x3Cu, res);
        const uint32_t first = g.ld32(res);
        g.st32(obj + 0x40u, first);
        setReg(ctx, 2, first);
        setReg(ctx, 3, res);
        if (res != 0)
        {
            const uint32_t n = g.ld32(res + 0x54u) + (hold != 0 ? 1u : 0xFFFFFFFFu);
            g.st32(res + 0x54u, n);
            setReg(ctx, 2, n);
        }
    }
    retVoid(ctx);
}
} // namespace fn_001beba8

// ===== 0x1BEC10 Overshoot_1BEC10 (was 001bec10_Overshoot_1BEC10.cpp) =====
// 0x1BEC10 Overshoot_1BEC10(range, pos, d f12): the span {x +0, w +8}; f0 = x + d + *pos - (x + w); when it is above
// 0, *pos = *pos - f0 (stored and returned in f0).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bec10 {
PS2X_DECOMP(0x1BEC10, Overshoot_1BEC10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t range = arg(ctx, 0), pos = arg(ctx, 1);
    const float x = g.ldf(range), p = g.ldf(pos), w = g.ldf(range + 8u);
    const float end = FPU_ADD_S(FPU_ADD_S(x, ctx->f[12]), p);
    const float over = FPU_SUB_S(end, FPU_ADD_S(x, w));
    ctx->f[12] = end;
    ctx->f[0] = over;
    if (FPU_C_OLT_S(0.0f, over))
    {
        ctx->f[0] = FPU_SUB_S(p, over);
        g.stf(pos, ctx->f[0]);
    }
    retVoid(ctx);
}
} // namespace fn_001bec10

// ===== 0x1BEC50 Dtor_69D7E0 (was 001bec50_Dtor_69D7E0.cpp) =====
// 0x1BEC50 Dtor_69D7E0(list, flags): destructor of a linked list {count, tail, head} with its vtable word at +0xC
// (0x69D7E0): unlinks the tail node {prev, next} until the list is empty (the nodes are not freed), then frees the
// list (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001bec50 {
PS2X_DECOMP(0x1BEC50, Dtor_69D7E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xCu, 0x69D7E0u);
    uint32_t node = g.ld32(list + 4u); // v1: the last node unlinked (0 when the list was empty)
    if (node != 0)
    {
        do
        {
            node = g.ld32(list + 4u);
            const uint32_t next = g.ld32(node + 4u);
            const uint32_t prev = g.ld32(node);
            if (next != 0)
                g.st32(next, prev);
            else
                g.st32(list + 4u, prev);
            const uint32_t before = g.ld32(node);
            const uint32_t after = g.ld32(node + 4u);
            if (before != 0)
                g.st32(before + 4u, after);
            else
                g.st32(list + 8u, after);
            setReg(ctx, 6, before);
            g.st32(list, g.ld32(list) - 1u);
        } while (g.ld32(list + 4u) != 0);
    }
    setReg(ctx, 3, node);
    setReg64(ctx, 2, flags & 1u);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {});
    retVoid(ctx);
}
} // namespace fn_001bec50

// ===== 0x1BECE8 ConstructSpriteMenu_1BECE8 (was 001bece8_ConstructSpriteMenu_1BECE8.cpp) =====
// 0x1BECE8 ConstructSpriteMenu(obj, reader): constructor of a menu object that keeps sprite quads. After the base
// constructor (0x1AE5A0) it sets the vtable +0x258 = 0x69DC10, +0x2E0 = 1.4285715, +0x2B0 = 4, +0x2C8 = +0x274 = 1,
// clears its fields, sets the sprite list +0x314 {count, head, tail, +0xC = 0x69DD20} empty, and clears the two
// 38-word name tables +0x324 / +0x3BC and the small blocks +0x2A0 +0x2A4 +0x2A8 (4) +0x458 (8) +0x2B4 (16) (memset
// 0x3124F4). From the reader it takes the text 0x69DB78 (copied with DuplicateString 0x206D58 into +0x278 when not
// empty), the floats 0x69DB88.. into +0x28C..+0x298 (ReadQuotedFloat_197BA0), the values 0x69DBC8 / D0 / D8 into
// +0x280..+0x288 (ReadQuotedValue 0x197F00) and the 38 names keyed by the table at 0x339440 into +0x324.. (each read
// into a cleared 0x80-byte buffer by ReadQuotedText 0x197CB0, empty ones left 0). Last it allocates the 0x50-byte
// quad +0x454 (0x2023C0, 2) and returns obj.
#include "ps2x_decomp.h"
namespace fn_001bece8 {
PS2X_DECOMP(0x1BECE8, ConstructSpriteMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0x180);
    const uint32_t sp = frame.at(0);
    const int saves[8][2] = {{16, 0x170}, {19, 0x140}, {17, 0x160}, {18, 0x150},
                             {20, 0x130}, {21, 0x120}, {22, 0x110}, {31, 0x100}};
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
    constexpr uint32_t kMemset = 0x3124F4u, kReadText = 0x197CB0u, kDuplicate = 0x206D58u;
    constexpr uint32_t kReadFloat = 0x197BA0u, kReadValue = 0x197F00u;
    const auto clear = [&](uint32_t at, uint32_t bytes) {
        args({at, 0u, bytes});
        callAt(kMemset);
    };
    // the text under key into buf; a copy of it when not empty, else nothing
    const auto readText = [&](uint32_t key, uint32_t buf, uint32_t to) {
        args({reader, key, buf, 0x80u});
        callAt(kReadText);
        if (static_cast<int8_t>(g.ld8(buf)) != 0)
        {
            args({buf, 0u});
            g.st32(to, callAt(kDuplicate));
        }
        else
            setReg(ctx, 4, buf);
    };

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    g.stf(obj + 0x2E0u, std::bit_cast<float>(0x3FB6DB6Eu));
    g.stf(obj + 0x2B0u, 4.0f);
    g.st32(obj + 0x258u, 0x69DC10u);
    g.st32(obj + 0x2C8u, 1u);
    g.st32(obj + 0x274u, 1u);
    for (uint32_t off = 0x260u; off <= 0x270u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x278u; off <= 0x29Cu; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x2ACu, 0x2C4u, 0x2CCu, 0x2D0u, 0x2D4u, 0x2D8u, 0x2DCu})
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x2F4u; off <= 0x310u; off += 4u)
        g.st32(obj + off, 0u);
    g.st32(obj + 0x320u, 0x69DD20u);
    g.st32(obj + 0x314u, 0u);
    g.st32(obj + 0x31Cu, 0u);
    g.st32(obj + 0x318u, 0u);
    g.st32(obj + 0x454u, 0u);
    setReg(ctx, 7, 0x69DD20u);
    clear(obj + 0x324u, 0x98u);
    clear(obj + 0x3BCu, 0x98u);
    clear(obj + 0x2A0u, 4u);
    clear(obj + 0x2A4u, 4u);
    clear(obj + 0x2A8u, 4u);
    clear(obj + 0x458u, 8u);
    clear(obj + 0x2B4u, 0x10u);
    ctx->f[0] = 0.0f;
    for (uint32_t off : {0x2ECu, 0x2E8u, 0x2E4u, 0x2F0u})
        g.stf(obj + off, 0.0f);
    clear(sp, 0x80u);
    readText(0x69DB78u, sp, obj + 0x278u);
    const uint32_t floats[4][2] = {{0x69DB88u, 0x28Cu}, {0x69DB98u, 0x290u}, {0x69DBA8u, 0x294u}, {0x69DBB8u, 0x298u}};
    for (const auto &fl : floats)
    {
        args({reader, fl[0], obj + fl[1]});
        callAt(kReadFloat);
    }
    const uint32_t values[3][2] = {{0x69DBC8u, 0x280u}, {0x69DBD0u, 0x284u}, {0x69DBD8u, 0x288u}};
    for (const auto &vl : values)
    {
        args({reader, vl[0], obj + vl[1]});
        callAt(kReadValue);
    }
    const uint32_t buf = sp + 0x80u;
    clear(buf, 0x80u);
    for (uint32_t i = 0; i < 38u; ++i)
    {
        clear(buf, 0x80u);
        readText(g.ld32(0x339440u + 4u * i), buf, obj + 0x324u + 4u * i);
    }
    args({0x50u, 2u});
    g.st32(obj + 0x454u, callAt(0x2023C0u));
    return finish(obj);
}
} // namespace fn_001bece8

// ===== 0x1BEFE8 OpenLabelMenu_1BEFE8 (was 001befe8_OpenLabelMenu_1BEFE8.cpp) =====
// 0x1BEFE8 OpenLabelMenu(menu): sets up a label menu as it opens. The block +0x44's kind +0x150 picks the mode:
// 0x1B clears +0x2F8 and +0x2FC, 1 sets +0x2F8, 2 sets +0x2FC. +0x27C = the hash of the name [0x33943C]
// (HashNameNoCase_1F36B8 0x1F3648); with no resource yet (+0x29C) the one named +0x278, if any, is found
// (FindResource_1B44D0). After UpdateFlag14From17E428, InitTextures_196780 and Global33898C_17F648
// (kept in +0x2C8) the state words are cleared, +0x2A3 = 0xFF, and without +0x2FC the entry +0x2C8 is opened
// (OpenEntry_1BF158(menu, 0, entry)). The block's +0x1E0..+0x1EC are cleared, the 38 names +0x324.. are looked up into
// +0x3BC.. (skipping empty ones) and the block's +0x1D0 is cleared. Returns the block.
#include "ps2x_decomp.h"
namespace fn_001befe8 {
PS2X_DECOMP(0x1BEFE8, OpenLabelMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 16, menu);

    const uint32_t kind = g.ld32(g.ld32(menu + 0x44u) + 0x150u);
    setReg(ctx, 3, 1u);
    if (kind == 0x1Bu)
    {
        g.st32(menu + 0x2F8u, 0u);
        g.st32(menu + 0x2FCu, 0u);
    }
    else if (setReg(ctx, 2, 2u), kind == 1u)
    {
        g.st32(menu + 0x2F8u, 1u);
        g.st32(menu + 0x2FCu, 0u);
    }
    else if (kind == 2u)
    {
        g.st32(menu + 0x2FCu, 1u);
        g.st32(menu + 0x2F8u, 0u);
    }
    setReg(ctx, 4, g.ld32(0x33943Cu));
    setReg(ctx, 5, 0u);
    const uint32_t v0 = callAt(0x1F3648u); // HashNameNoCase_1F36B8
    g.st32(menu + 0x27Cu, v0);
    setReg(ctx, 3, g.ld32(menu + 0x29Cu));
    if (g.ld32(menu + 0x29Cu) == 0)
    {
        const uint32_t name = g.ld32(menu + 0x278u);
        setReg(ctx, 4, name);
        if (name != 0)
            g.st32(menu + 0x29Cu, callAt(0x1B44D0u)); // FindResource_1B44D0
    }
    setReg(ctx, 4, menu);
    callAt(0x1AEF80u); // UpdateFlag14From17E428
    callAt(0x196780u); // InitTextures_196780
    g.st32(menu + 0x2C8u, callAt(0x17F648u)); // Global33898C_17F648
    setReg(ctx, 3, g.ld32(menu + 0x44u));
    setReg(ctx, 4, 0xFFu);
    for (uint32_t off : {0x30Cu, 0x300u, 0x2C4u, 0x2CCu, 0x2F4u})
        g.st32(menu + off, 0u);
    g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 0u);
    g.st8(menu + 0x2A3u, 0xFFu);
    setReg(ctx, 2, g.ld32(menu + 0x2FCu));
    if (g.ld32(menu + 0x2FCu) == 0)
    {
        setReg(ctx, 6, g.ld32(menu + 0x2C8u));
        setReg(ctx, 4, menu);
        setReg(ctx, 5, 0u);
        callAt(0x1BF158u); // OpenEntry_1BF158
    }
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(menu + 0x44u) + 4u * i + 0x1D0u, 0u);
    setReg(ctx, 5, 8u);
    setReg(ctx, 6, menu + 0x324u);
    for (int i = 0x25; i >= 0; --i)
    {
        const uint32_t k = static_cast<uint32_t>(0x25 - i);
        setReg(ctx, 18, menu + 0x324u + 4u * k);
        setReg(ctx, 17, menu + 0x3BCu + 4u * k);
        setReg(ctx, 19, static_cast<uint32_t>(i));
        const uint32_t name = g.ld32(menu + 0x324u + 4u * k);
        setReg(ctx, 4, name);
        if (name != 0)
            g.st32(menu + 0x3BCu + 4u * k, callAt(0x1B44D0u)); // FindResource_1B44D0
    }
    const uint32_t block = g.ld32(menu + 0x44u);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    g.st32(block + 0x1D0u, 0u);
    ret(ctx, block);
}
} // namespace fn_001befe8

// ===== 0x1BF158 OpenEntry_1BF158 (was 001bf158_OpenEntry_1BF158.cpp) =====
// 0x1BF158 OpenEntry_1BF158(view, key, centre): looks the entry up (0x1C1208(view, key, centre)). Not found (-1):
// +0x274 = 0 and the cancel sound *0x6B43B8 plays (0x1FF460(&{sound, 0})) unless it is the null sound *0x701A70 or
// empty. Found: +0x260 = +0x264 = +0x268 = the index, +0x274 = 1, the counter 4 goes up by one (0x17E440(4, f12 =
// (int)0x17E428(4) + 1)) and the open sound *0x6B4430 plays the same way; from the entry's row of the table at
// 0x3394D8 (28 bytes each) +0x270 = whether either id (+0x14, else +0x18) is set and +0x26C = that id; with centre
// set the view is centred on the row's point (+4 / +8): +8 / +0xC = the point, +0 / +4 = (512 - x) / 2, (448 - y) /
// 2, else +8 / +0xC = 512 / 448, +0x2C8 = +0 = +4 = 0. Then, both ways, with +0x2F8 set: +0x310 = 0 and (found)
// 0x1BF600(view) or (not found) +0x30C = 1 and returns 1; else 0x1C13F0(view, 1, 1, f12 = 2.5).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001bf158 {
PS2X_DECOMP(0x1BF158, OpenEntry_1BF158, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), centre = arg(ctx, 2);
    Frame f(ctx, 0x40);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t sound = f.at(0);
    auto play = [&](uint32_t which, bool withA1)
    {
        if (which == g.ld32(0x701A70u) || g.ld32(which) == 0)
            return;
        g.st32(sound, which);
        g.st32(sound + 4u, 0);
        if (withA1)
            call(rdram, ctx, runtime, 0x1FF460u, {sound, which});
        else
            call(rdram, ctx, runtime, 0x1FF460u, {sound});
    };
    auto rest = [&]()
    {
        ctx->f[12] = 2.5f;
        call(rdram, ctx, runtime, 0x1C13F0u, {view, 1, 1});
        retVoid(ctx);
    };
    const uint32_t index = call(rdram, ctx, runtime, 0x1C1208u, {view, arg(ctx, 1), centre});
    if (index == 0xFFFFFFFFu)
    {
        g.st32(view + 0x274u, 0);
        const uint32_t cancel = g.ld32(0x6B43B8u);
        setReg(ctx, 5, cancel);
        play(cancel, true);
        if (g.ld32(view + 0x2F8u) != 0)
        {
            g.st32(view + 0x310u, 0);
            g.st32(view + 0x30Cu, 1);
            ret(ctx, 1);
            return;
        }
        rest();
        return;
    }
    g.st32(view + 0x268u, index);
    g.st32(view + 0x264u, index);
    g.st32(view + 0x260u, index);
    g.st32(view + 0x274u, 1);
    call(rdram, ctx, runtime, 0x17E428u, {4});
    const int32_t count = static_cast<int32_t>(static_cast<uint32_t>(cvtWS(ctx->f[0])) + 1u);
    ctx->f[12] = static_cast<float>(count);
    call(rdram, ctx, runtime, 0x17E440u, {4});
    play(g.ld32(0x6B4430u), false);
    const uint32_t table = 0x3394D8u;
    const uint32_t rowOff = g.ld32(view + 0x268u) * 28u;
    const uint32_t first = table + rowOff + 0x14u;
    if (g.ld32(first) != 0xFFFFFFFFu || g.ld32(table + rowOff + 0x18u) != 0xFFFFFFFFu)
    {
        g.st32(view + 0x270u, 1);
        const uint32_t id = g.ld32(first);
        g.st32(view + 0x26Cu, id != 0xFFFFFFFFu ? id : g.ld32(table + rowOff + 0x18u));
    }
    else
        g.st32(view + 0x270u, 0);
    if (centre != 0)
    {
        const uint32_t row = table + g.ld32(view + 0x260u) * 28u;
        const float x = g.ldf(row + 4u);
        g.stf(view + 8u, x);
        const float y = g.ldf(row + 8u);
        g.stf(view + 0xCu, y);
        g.stf(view, FPU_MUL_S(FPU_SUB_S(512.0f, x), 0.5f));
        g.stf(view + 4u, FPU_MUL_S(FPU_SUB_S(448.0f, y), 0.5f));
    }
    else
    {
        g.stf(view + 8u, 512.0f);
        g.stf(view + 0xCu, 448.0f);
        g.st32(view + 0x2C8u, 0);
        g.st32(view, 0);
        g.st32(view + 4u, 0);
    }
    setReg(ctx, 5, first);
    setReg(ctx, 6, table);
    setReg(ctx, 7, 0xFFFFFFFFu);
    setReg(ctx, 8, 0x340000u);
    if (g.ld32(view + 0x2F8u) != 0)
    {
        g.st32(view + 0x310u, 0);
        call(rdram, ctx, runtime, 0x1BF600u, {view});
        retVoid(ctx);
        return;
    }
    rest();
}
} // namespace fn_001bf158

// ===== 0x1BF368 PickDirection_1BF368 (was 001bf368_PickDirection_1BF368.cpp) =====
// 0x1BF368 PickDirection_1BF368(dial, direction): ignored while +0x308 or +0x310 is set (returns it). Directions 4,
// 5, 6 and 7 are allowed by the flags +0x2B4, +0x2B8, +0x2BC and +0x2C0: an allowed one plays the move sound
// *0x6B4430, takes the target from row +0x260 (0x1C bytes) of the table at 0x3394D8 (fields +0xC, +0x10, +0x14,
// +0x18) into +0x264 and starts the turn with 0x1C13F0(dial, 1, 1, row * 0x1C, f12 = 5.0); a refused one plays
// *0x6B43B0. Sounds go through 0x1FF460 unless empty or already the current one *0x701A70 (then v0 = 0 or
// 0x6B0000 when refused). Other directions return at once.
// plays the sound unless it is empty or the current one; returns false when it was the current one
#include "ps2x_decomp.h"
namespace fn_001bf368 {
PS2X_DECOMP(0x1BF368, PickDirection_1BF368, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dial = arg(ctx, 0), direction = arg(ctx, 1);
    Frame f(ctx, 0x30);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    if (g.ld32(dial + 0x308u) != 0)
    {
        ret(ctx, g.ld32(dial + 0x308u));
        return;
    }
    if (g.ld32(dial + 0x310u) != 0)
    {
        ret(ctx, g.ld32(dial + 0x310u));
        return;
    }
    const int32_t d = static_cast<int32_t>(direction);
    if (d < 4 || d > 7)
    {
        ret(ctx, d < 6 ? 4u : 7u); // the last compare constant
        return;
    }
    const uint32_t k = static_cast<uint32_t>(d - 4);
    auto play = [&](uint32_t sound) -> int
    {
        if (sound == g.ld32(0x701A70u))
            return 0;
        if (g.ld32(sound) == 0)
            return 1;
        g.st32(f.at(0), sound);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
        return 2;
    };
    if (g.ld32(dial + 0x2B4u + k * 4u) == 0)
    {
        const int r = play(g.ld32(0x6B43B0u));
        if (r == 0)
            ret(ctx, 0x6B0000u);
        else if (r == 1)
            ret(ctx, 0);
        else
            retVoid(ctx);
        return;
    }
    play(g.ld32(0x6B4430u));
    const uint32_t row = g.ld32(dial + 0x260u) * 0x1Cu;
    g.st32(dial + 0x264u, g.ld32(0x3394D8u + row + 0xCu + k * 4u));
    ctx->f[12] = 5.0f;
    call(rdram, ctx, runtime, 0x1C13F0u, {dial, 1, 1, row});
    retVoid(ctx);
}
} // namespace fn_001bf368

// ===== 0x1BF600 RefreshSpriteMenu_1BF600 (was 001bf600_RefreshSpriteMenu_1BF600.cpp) =====
// 0x1BF600 RefreshSpriteMenu(obj): brings a sprite menu up to date. Clears the four "set" flags +0x2B4.. (memset
// 0x3124F4); if the menu is live (+0x274) it takes the wanted entry +0x264 as the current one (+0x260) and loads its
// font (LoadFont_196698 with the name of the 0x1C-byte entry of 0x3394D8). For each of the entry's four links
// (+0xC..+0x18, skipped when negative) it formats the linked entry's name with 0x69DBE8 (sprintf 0x313F10) and asks
// the option store (FindOrCreate_6B4144, FindOrAddByName in key [0x339428], Call1F5340Kind1 0x1F4D20) for its value;
// a non-zero value sets the flag. Then it refits the sprite when +0x268 is the current entry (FitScreenSprite_1C0CC8),
// takes the quad's centre (+0x454's +0x40) as both +0x2E4 and +0x2EC the first time (+0x2F4), places the menu
// (Place_1C1480) and rebuilds its sprites (RebuildSpriteList_1C09B8). Always ends with +0x30C = 1 and returns 1.
#include "ps2x_decomp.h"
namespace fn_001bf600 {
PS2X_DECOMP(0x1BF600, RefreshSpriteMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    const uint32_t sp = frame.at(0);
    const int saves[5][2] = {{17, 0xC0}, {16, 0xD0}, {18, 0xB0}, {19, 0xA0}, {31, 0x90}};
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
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint32_t kEntries = 0x3394D8u; // 0x1C bytes each: name, ..., links +0xC..+0x18

    args({obj + 0x2B4u, 0u, 0x10u});
    callAt(0x3124F4u); // memset
    if (g.ld32(obj + 0x274u) != 0)
    {
        const uint32_t want = g.ld32(obj + 0x264u);
        const uint32_t at = mult(want, 0x1Cu);
        g.st32(obj + 0x260u, want);
        args({g.ld32(kEntries + at)});
        callAt(0x196698u); // LoadFont_196698
        for (uint32_t k = 0; k < 4u; ++k)
        {
            const uint32_t link = g.ld32(kEntries + mult(g.ld32(obj + 0x260u), 0x1Cu) + 0xCu + 4u * k);
            if (k == 0)
                mult(link, 0x1Cu); // the branch's delay slot
            else
            {
                setReg(ctx, 4, 0x1Cu);
                setReg(ctx, 6, 0x80u);
            }
            if (static_cast<int32_t>(link) < 0)
                continue;
            const uint32_t value = sp + 0x80u + 4u * k;
            const uint32_t name = g.ld32(kEntries + mult(link, 0x1Cu));
            g.st32(value, 0u);
            args({sp, 0u, 0x80u});
            callAt(0x3124F4u);
            args({sp, 0x69DBE8u, name});
            callAt(0x313F10u); // sprintf
            const uint32_t key = g.ld32(0x339428u);
            const uint32_t root = callAt(0x1F48D0u); // FindOrCreate_6B4144
            if (root != 0)
            {
                args({root, key, 0u});
                const uint32_t entry = callAt(0x1F4F58u); // FindOrAddByName
                if (entry != 0)
                {
                    args({entry, sp, value});
                    callAt(0x1F4D20u); // Call1F5340Kind1
                }
            }
            if (g.ld32(value) != 0)
                g.st32(obj + 0x2B4u + 4u * k, 1u);
        }
        if (g.ld32(obj + 0x268u) == g.ld32(obj + 0x260u))
        {
            args({obj});
            callAt(0x1C0CC8u); // FitScreenSprite_1C0CC8
        }
        setReg(ctx, 4, 1u);
        if (g.ld32(obj + 0x2F4u) == 0) // the first time: the quad's centre
        {
            const uint32_t quad = g.ld32(obj + 0x454u);
            uint64_t centre = static_cast<uint64_t>(g.ld32(quad + 0x40u)) | static_cast<uint64_t>(g.ld32(quad + 0x44u)) << 32;
            g.st32(obj + 0x2E4u, static_cast<uint32_t>(centre));
            g.st32(obj + 0x2E8u, static_cast<uint32_t>(centre >> 32));
            const uint32_t again = g.ld32(obj + 0x454u);
            centre = static_cast<uint64_t>(g.ld32(again + 0x40u)) | static_cast<uint64_t>(g.ld32(again + 0x44u)) << 32;
            g.st32(obj + 0x2ECu, static_cast<uint32_t>(centre));
            g.st32(obj + 0x2F0u, static_cast<uint32_t>(centre >> 32));
            setReg64(ctx, 6, centre);
            g.st32(obj + 0x2F4u, 1u);
        }
        args({obj});
        callAt(0x1C1480u); // Place_1C1480
        args({obj});
        callAt(0x1C09B8u); // RebuildSpriteList_1C09B8
    }
    g.st32(obj + 0x30Cu, 1u);
    return finish(1u);
}
} // namespace fn_001bf600

// ===== 0x1BF938 DrawSpriteMenu_1BF938 (was 001bf938_DrawSpriteMenu_1BF938.cpp) =====
// 0x1BF938 DrawSpriteMenu(menu, args): draws a sprite menu. After ForEach_1AF040, with args and +0x30C set: scale
// = 1 / args+0x80, the device's state 0x14 is read ([0x730FEC]) and set to 1 ([0x730FE8]). A map menu (+0x274) draws
// the map (DrawMapView_195C18 at -x / z', -y / z', z' and z' / aspect, with z' = +8 / 1920 and the aspect 0.857 or,
// when [0x33830C]+0x198 is set, 0.643), its items (DrawItems_1C1838), the tagged item (Call1C07C0WithTag 0x1C1988:
// tag 0 when +0x268 is +0x260, tag 1 when +0x26C is and +0x270 is set) and, with +0x2A3, the link arrows
// (DrawLinkArrows_1BFBA0). Otherwise the device gets (1, 0), the quad +0x150 is set to 512x448 at scale
// (SetSpriteQuad_1B38A8 with 0x69DD48, CallHook730FF8_4) and the text +0x27C is drawn (ApplyWithTag 0x2173B0 on
// GetCurrent702D34(0) with the 16 bytes at 0x69DBF0, 0x69DD40, 1, 10.0). Last state 0x14 is put back.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001bf938 {
PS2X_DECOMP(0x1BF938, DrawSpriteMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const int saves[5][2] = {{16, 0x70}, {17, 0x60}, {18, 0x50}, {19, 0x40}, {31, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x88u), ctx->f[21]);
    g.stf(frame.at(0x80u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[21] = g.ldf(frame.at(0x88u));
        ctx->f[20] = g.ldf(frame.at(0x80u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 16, args);
    setReg(ctx, 17, menu);

    callAt(0x1AF040u); // ForEach_1AF040 (menu, args)
    if (args == 0)
        return finish();
    setReg(ctx, 2, 0x730000u);
    if (g.ld32(menu + 0x30Cu) == 0)
        return finish();
    const uint32_t state = frame.at(0x20u);
    setReg(ctx, 18, 0x730FD8u);
    setReg(ctx, 19, 0x730000u);
    ctx->f[0] = g.ldf(args + 0x80u);
    ctx->f[21] = 1.0f;
    ctx->f[20] = div_s(1.0f, ctx->f[0]);
    setReg(ctx, 2, g.ld32(0x730FECu));
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 5, state);
    callAt(g.ld32(0x730FECu)); // read state 0x14
    setReg(ctx, 2, g.ld32(0x730FE8u));
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 5, 1u);
    callAt(g.ld32(0x730FE8u)); // state 0x14 = 1

    setReg(ctx, 3, g.ld32(menu + 0x274u));
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(menu + 0x274u) != 0)
    {
        const uint32_t view = g.ld32(0x33830Cu);
        setReg(ctx, 3, view);
        setReg(ctx, 4, g.ld32(view + 0x198u));
        float aspect;
        uint32_t bits = g.ld32(view + 0x198u) != 0 ? 0x3F24924Au : 0x3F5B6DB7u;
        std::memcpy(&aspect, &bits, 4);
        ctx->f[2] = aspect;
        ctx->f[1] = 1920.0f;
        const float z = div_s(g.ldf(menu + 8u), 1920.0f);
        const float negX = -g.ldf(menu), negY = -g.ldf(menu + 4u);
        ctx->f[0] = negY;
        ctx->f[14] = z;
        ctx->f[12] = div_s(negX, z);
        ctx->f[13] = div_s(negY, z);
        ctx->f[15] = div_s(z, aspect);
        callAt(0x195C18u); // DrawMapView_195C18
        setReg(ctx, 4, menu);
        setReg(ctx, 5, args);
        ctx->f[12] = ctx->f[20];
        callAt(0x1C1838u); // DrawItems_1C1838
        const uint32_t current = g.ld32(menu + 0x260u);
        setReg(ctx, 3, current);
        setReg(ctx, 2, g.ld32(menu + 0x268u));
        const auto tagged = [&](uint32_t tag) {
            setReg(ctx, 5, args);
            setReg(ctx, 4, menu);
            ctx->f[12] = ctx->f[20];
            setReg(ctx, 6, tag);
            callAt(0x1C1988u); // Call1C07C0WithTag
        };
        if (g.ld32(menu + 0x268u) == current)
            tagged(0u);
        else if (setReg(ctx, 2, g.ld32(menu + 0x26Cu)), g.ld32(menu + 0x26Cu) == current)
        {
            setReg(ctx, 2, g.ld32(menu + 0x270u));
            setReg(ctx, 5, args);
            if (g.ld32(menu + 0x270u) != 0)
                tagged(1u);
        }
        setReg(ctx, 2, g.ld8(menu + 0x2A3u));
        setReg(ctx, 4, menu);
        if (g.ld8(menu + 0x2A3u) != 0)
        {
            ctx->f[12] = ctx->f[20];
            callAt(0x1BFBA0u); // DrawLinkArrows_1BFBA0
        }
    }
    else
    {
        const uint32_t quad = menu + 0x150u;
        setReg(ctx, 2, g.ld32(0x730FE8u));
        setReg(ctx, 5, 0u);
        setReg(ctx, 4, 1u);
        setReg(ctx, 16, quad);
        callAt(g.ld32(0x730FE8u)); // (1, 0)
        ctx->f[12] = 0.0f;
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[14] = 512.0f;
        ctx->f[18] = 0.0f;
        ctx->f[15] = 448.0f;
        ctx->f[19] = 0.0f;
        ctx->f[13] = 0.0f;
        ctx->f[17] = ctx->f[20];
        g.stf(frame.at(8u), 1.0f);
        g.stf(frame.at(0u), 1.0f);
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 0x69DD48u);
        setReg(ctx, 6, 0u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4
        const uint32_t local = frame.at(0x10u);
        setReg(ctx, 16, local);
        const uint64_t w0 = g.ldu64(0x69DBF0u), w1 = g.ldu64(0x69DBF8u);
        setReg64(ctx, 3, w0);
        setReg64(ctx, 5, w1);
        setReg(ctx, 7, 0x69DBF0u);
        g.stu64(local, w0);
        g.stu64(local + 8u, w1);
        setReg(ctx, 4, 0u);
        const uint32_t target = callAt(0x216EA0u); // GetCurrent702D34
        setReg(ctx, 5, g.ld32(menu + 0x27Cu));
        ctx->f[12] = 10.0f;
        setReg(ctx, 4, target);
        setReg(ctx, 6, local);
        setReg(ctx, 7, 0x69DD40u);
        setReg(ctx, 8, 1u);
        callAt(0x2173B0u); // ApplyWithTag
    }
    setReg(ctx, 3, 0x730FD8u);
    setReg(ctx, 5, g.ld32(state));
    setReg(ctx, 2, g.ld32(0x730FE8u));
    setReg(ctx, 4, 0x14u);
    callAt(g.ld32(0x730FE8u)); // state 0x14 back
    finish();
}
} // namespace fn_001bf938

// ===== 0x1BFBA0 DrawLinkArrows_1BFBA0 (was 001bfba0_DrawLinkArrows_1BFBA0.cpp) =====
// 0x1BFBA0 DrawLinkArrows(menu, f12 scale): draws the arrows of a sprite menu toward the current entry's links. After
// sending +0x29C (Submit_1B4010), for each of the four links (+0xC..+0x18 of the 0x1C-byte entry +0x260 of 0x3394D8)
// that is not negative it sets the quad at +0x150 (SetSpriteQuad_1B38A8: colour +0x2A0, its alpha +0x2A3 0xFF when
// the link's flag +0x2B4.. is set, else 0x41; f12 / f13 the position, f14 / f15 the size +0x280 / +0x284 as ints,
// f16 [0x730FE0], f17 the scale, f18 / f19 +0x28C / +0x290, stack +0 / +8 +0x294 / +0x298) and sends it
// (CallHook730FF8_4 0x1B3FE0). Up: x (0x200 - w) / 2, y +0x288. Down: y 0x1C0 - h - +0x284, v flipped. Left / right:
// y (0x1C0 - w) / 2, x +0x288 or (0x200 - w) - +0x288, turned by -pi/2 / +pi/2 (RotateQuad_1B3490). Returns what the
// last call returned, or 0x1C0 when the last link is negative.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001bfba0 {
PS2X_DECOMP(0x1BFBA0, DrawLinkArrows, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    const int saves[4][2] = {{17, 0x30}, {18, 0x20}, {16, 0x40}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x50u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0x50u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto link = [&](uint32_t k) { // the current entry's link k (lo / hi from the index * 0x1C)
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(g.ld32(menu + 0x260u))) * 0x1C;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return g.ld32(0x3394D8u + static_cast<uint32_t>(p) + 0xCu + 4u * k);
    };
    const auto asFloat = [&](uint32_t at) { return cvtsw(static_cast<int32_t>(g.ld32(at))); };
    const uint32_t quad = menu + 0x150u;
    const auto alpha = [&](uint32_t k) { g.st8(menu + 0x2A3u, g.ld32(menu + 0x2B4u + 4u * k) != 0 ? 0xFFu : 0x41u); };
    // the quad with f12 / f13 the position and stack +0 / +8 as given, then sent (turned first when angle != 0)
    const auto drawQuad = [&](float x, float y, float s0, float s8, uint32_t angleBits) {
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = asFloat(menu + 0x280u);
        ctx->f[15] = asFloat(menu + 0x284u);
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = scale;
        ctx->f[18] = g.ldf(menu + 0x28Cu);
        ctx->f[19] = g.ldf(menu + 0x290u);
        g.stf(sp, s0);
        g.stf(sp + 8u, s8);
        args({quad, menu + 0x2A0u, 0u});
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
        if (angleBits != 0)
        {
            ctx->f[12] = std::bit_cast<float>(angleBits);
            ctx->f[13] = 0.0f;
            ctx->f[14] = 0.0f;
            args({quad, 0u});
            callAt(0x1B3490u); // RotateQuad_1B3490
        }
        args({quad, 4u});
        return callAt(0x1B3FE0u); // CallHook730FF8_4
    };

    args({g.ld32(menu + 0x29Cu)});
    uint32_t v0 = callAt(0x1B4010u); // Submit_1B4010
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / add.s / neg.s with host float rules
    if (static_cast<int32_t>(link(0)) >= 0) // up
    {
        const uint32_t w = g.ld32(menu + 0x280u);
        const float x = mul_s(cvtsw(static_cast<int32_t>(0x200u - w)), 0.5f);
        alpha(0);
        v0 = drawQuad(x, asFloat(menu + 0x288u), g.ldf(menu + 0x294u), g.ldf(menu + 0x298u), 0u);
    }
    if (static_cast<int32_t>(link(1)) >= 0) // down
    {
        const uint32_t w = g.ld32(menu + 0x280u), h = g.ld32(menu + 0x288u), sh = g.ld32(menu + 0x284u);
        const float x = mul_s(cvtsw(static_cast<int32_t>(0x200u - w)), 0.5f);
        const float y = cvtsw(static_cast<int32_t>(0x1C0u - h - sh));
        alpha(1);
        const float v = g.ldf(menu + 0x298u);
        ctx->f[19] = add_s(g.ldf(menu + 0x290u), v);
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = cvtsw(static_cast<int32_t>(w));
        ctx->f[15] = cvtsw(static_cast<int32_t>(sh));
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = scale;
        ctx->f[18] = g.ldf(menu + 0x28Cu);
        g.stf(sp, g.ldf(menu + 0x294u));
        g.stf(sp + 8u, neg_s(v));
        args({quad, menu + 0x2A0u, 0u});
        callAt(0x1B38A8u);
        args({quad, 4u});
        v0 = callAt(0x1B3FE0u);
    }
    if (static_cast<int32_t>(link(2)) >= 0) // left
    {
        const uint32_t w = g.ld32(menu + 0x280u);
        const float y = mul_s(cvtsw(static_cast<int32_t>(0x1C0u - w)), 0.5f);
        alpha(2);
        v0 = drawQuad(asFloat(menu + 0x288u), y, g.ldf(menu + 0x294u), g.ldf(menu + 0x298u), 0xBFC90FDBu);
    }
    if (static_cast<int32_t>(link(3)) < 0) // right
        return finish(0x1C0u);
    const uint32_t w = g.ld32(menu + 0x280u);
    const float y = mul_s(cvtsw(static_cast<int32_t>(0x1C0u - w)), 0.5f);
    const float right = cvtsw(static_cast<int32_t>(0x200u - w));
    alpha(3);
    v0 = drawQuad(sub_s(right, asFloat(menu + 0x288u)), y, g.ldf(menu + 0x294u), g.ldf(menu + 0x298u), 0x3FC90FDBu);
    return finish(v0);
}
} // namespace fn_001bfba0

// ===== 0x1BFF38 StepSpriteMenu_1BFF38 (was 001bff38_StepSpriteMenu_1BFF38.cpp) =====
// 0x1BFF38 StepSpriteMenu(menu, args): steps a sprite menu. A pending refresh (+0x310) refreshes and restarts it
// (RefreshSpriteMenu_1BF600, Start_1C13F0(menu, 0, 0, 2.5)). A pending open (+0x308) waits until no window is up
// (HasNonZero10_6B4120 0x1EF8E0), then sets 64 bytes at block +0x44 +0xF8 to 1 and either finishes a pending
// refresh request (+0x304: clears [0x33870C]'s +0x2C via SetField2C when its +0x28 is set, and sets +0x310) or
// closes a pending window (+0x300: CloseWindow_1EFD78([0x6B4120], 0, 1, 0, 2.5), EndAction_1AFB78([0x339168], 0, 1)).
// While +0x2CC is set and nothing is pending it zooms: +0x2CC = Call1B40B8_2DC(menu, args+4), ZoomRect_1C03E8(menu,
// 1, +0x2D0); a zoom within 0.25 of 0.7 (+0x2DC) marks +0x2C4 (unless +0x2A3 is 0xFF); when the zoom ends the block is
// refilled and, with +0x2C8, the halves are copied (DuplicateHalves4, DuplicateHalvesList318) and +8 / +0xC set from
// the 0x1C-byte entry [0x3394D8 + 0x1C * +0x260]. Last, a set +0x2C4 is stepped (Call1B4198At2A0, kept in +0x2C4).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001bff38 {
PS2X_DECOMP(0x1BFF38, StepSpriteMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto fillBlock = [&]() {
        setReg(ctx, 4, g.ld32(menu + 0x44u) + 0xF8u);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, 0x40u);
        callAt(0x3124F4u); // memset(block + 0xF8, 1, 64)
    };
    // EE mult: the low 32 bits of the product (sign-extended) in lo, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    setReg(ctx, 16, menu);
    setReg(ctx, 17, args);

    if (g.ld32(menu + 0x310u) != 0)
    {
        g.st32(menu + 0x310u, 0u);
        setReg(ctx, 4, menu);
        callAt(0x1BF600u); // RefreshSpriteMenu_1BF600
        ctx->f[12] = 2.5f;
        setReg(ctx, 4, menu);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0u);
        callAt(0x1C13F0u); // Start_1C13F0
    }
    if (g.ld32(menu + 0x308u) != 0 && callAt(0x1EF8E0u) == 0) // HasNonZero10_6B4120
    {
        g.st32(menu + 0x308u, 0u);
        fillBlock();
        setReg(ctx, 2, 0x340000u);
        if (g.ld32(menu + 0x304u) != 0)
        {
            g.st32(menu + 0x304u, 0u);
            const uint32_t screen = g.ld32(0x33870Cu);
            setReg(ctx, 4, screen);
            setReg(ctx, 3, g.ld32(screen + 0x28u));
            setReg(ctx, 2, 1u);
            if (g.ld32(screen + 0x28u) != 0)
            {
                setReg(ctx, 5, 0u);
                callAt(0x17BB88u); // SetField2C
                setReg(ctx, 2, 1u);
            }
            g.st32(menu + 0x310u, 1u);
        }
        else if (setReg(ctx, 2, 0x6B0000u), g.ld32(menu + 0x300u) != 0)
        {
            g.st32(menu + 0x300u, 0u);
            ctx->f[12] = 2.5f;
            setReg(ctx, 4, g.ld32(0x6B4120u));
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 1u);
            setReg(ctx, 7, 0u);
            callAt(0x1EFD78u); // CloseWindow_1EFD78
            setReg(ctx, 2, 0x340000u);
            setReg(ctx, 4, g.ld32(0x339168u));
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 1u);
            callAt(0x1AFB78u); // EndAction_1AFB78
        }
    }

    if (g.ld32(menu + 0x2CCu) != 0 && g.ld32(menu + 0x308u) == 0 && g.ld32(menu + 0x310u) == 0)
    {
        ctx->f[12] = g.ldf(args + 4u);
        setReg(ctx, 4, menu);
        const uint32_t zooming = callAt(0x1C1348u); // Call1B40B8_2DC
        ctx->f[12] = g.ldf(menu + 0x2D0u);
        setReg(ctx, 4, menu);
        setReg(ctx, 5, 1u);
        g.st32(menu + 0x2CCu, zooming);
        callAt(0x1C03E8u); // ZoomRect_1C03E8
        if (g.ld32(menu + 0x2C8u) == 0 && g.ld32(menu + 0x2C4u) == 0)
        {
            ctx->f[0] = g.ldf(menu + 0x2DCu);
            ctx->f[2] = 0.25f;
            ctx->f[1] = sub_s(0.7f, ctx->f[0]);
            setReg(ctx, 3, 0xFFu);
            if (le_s(ctx->f[1], ctx->f[2]))
            {
                setReg(ctx, 2, g.ld8(menu + 0x2A3u));
                if (g.ld8(menu + 0x2A3u) != 0xFFu)
                {
                    setReg(ctx, 2, 1u);
                    g.st8(menu + 0x2A7u, 0xFFu);
                    g.st32(menu + 0x2C4u, 1u);
                    g.st32(menu + 0x2ACu, 0u);
                    g.st8(menu + 0x2ABu, 0u);
                }
                else
                    setReg(ctx, 2, 1u);
            }
        }
        if (g.ld32(menu + 0x2CCu) == 0)
        {
            fillBlock();
            setReg(ctx, 3, g.ld32(menu + 0x2C8u));
            if (g.ld32(menu + 0x2C8u) != 0)
            {
                setReg(ctx, 4, menu);
                setReg(ctx, 5, g.ld32(menu + 0x454u));
                callAt(0x1C1750u); // DuplicateHalves4
                setReg(ctx, 4, menu);
                callAt(0x1C1940u); // DuplicateHalvesList318
                const uint32_t entry = 0x3394D8u + mult(g.ld32(menu + 0x260u), 0x1Cu);
                setReg(ctx, 3, entry - 0x3394D8u);
                setReg(ctx, 4, entry);
                setReg(ctx, 2, entry);
                ctx->f[0] = g.ldf(entry + 4u);
                g.stf(menu + 8u, ctx->f[0]);
                ctx->f[1] = g.ldf(entry + 8u);
                g.stf(menu + 0xCu, ctx->f[1]);
            }
        }
    }
    const uint32_t stepping = g.ld32(menu + 0x2C4u);
    if (stepping == 0)
        return finish(0u);
    ctx->f[12] = g.ldf(args + 4u);
    setReg(ctx, 4, menu);
    const uint32_t v0 = callAt(0x1C1380u); // Call1B4198At2A0
    g.st32(menu + 0x2C4u, v0);
    finish(v0);
}
} // namespace fn_001bff38

// ===== 0x1C0160 StepTabMenu_1C0160 (was 001c0160_StepTabMenu_1C0160.cpp) =====
// 0x1C0160 StepTabMenu(menu, step, amount f12): handles a step on a tab menu. When the step is the current one
// (Global339234 0x1B3898): with +0x2F8 set the part +0x40 is told (method at vtable +0x258 slot +0x50, step, 1.0);
// otherwise a window is opened (OpenWindow_1EFC50([0x6B4120], 0, 0, 1, 0, 2.5)), +0x304 = 0, +0x308 = +0x300 = 1 and
// 64 bytes at block +0x44 +0xF8 are cleared. Then the handle [0x6B4430] (or [0x6B43B8] when +0x274 is clear), unless
// it is the empty one [0x701A70] or has no first word, is released (NotifyAndRelease 0x1FF460 with {handle, 0}).
// For any other step, when +0x274 is set: the slot is used (UseSlot_1AE9B0), and the step is either the toggle one
// (Global339230 0x1B3888, Toggle_1C02C0) or, when 4..7, a direction (PickDirection_1BF368(menu, step)).
#include "ps2x_decomp.h"
namespace fn_001c0160 {
PS2X_DECOMP(0x1C0160, StepTabMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t step = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    g.stf(frame.at(0x40u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg64(ctx, 16, step);
    setReg(ctx, 17, menu);
    ctx->f[20] = ctx->f[12];
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        ctx->f[20] = g.ldf(frame.at(0x40u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };

    const uint64_t current = callAt(0x1B3898u); // Global339234
    if (step == current)
    {
        setReg64(ctx, 5, step);
        if (g.ld32(menu + 0x2F8u) != 0)
        {
            const uint32_t part = g.ld32(menu + 0x40u);
            setReg(ctx, 6, part);
            ctx->f[12] = 1.0f;
            const uint32_t vt = g.ld32(part + 0x258u);
            setReg(ctx, 2, vt);
            setReg(ctx, 3, g.ld32(vt + 0x54u));
            setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
            callAt(g.ld32(vt + 0x54u)); // part's method +0x50 (step, 1.0)
        }
        else
        {
            ctx->f[12] = 2.5f;
            setReg(ctx, 2, 0x6B0000u);
            setReg(ctx, 4, g.ld32(0x6B4120u));
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, 1u);
            setReg(ctx, 8, 0u);
            setReg(ctx, 16, 1u);
            callAt(0x1EFC50u); // OpenWindow_1EFC50
            g.st32(menu + 0x304u, 0u);
            g.st32(menu + 0x308u, 1u);
            setReg(ctx, 4, g.ld32(menu + 0x44u) + 0xF8u);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0x40u);
            callAt(0x3124F4u); // memset(block + 0xF8, 0, 64)
            g.st32(menu + 0x300u, 1u);
        }
        const uint32_t handle = g.ld32(menu + 0x274u) != 0 ? g.ld32(0x6B4430u) : g.ld32(0x6B43B8u);
        setReg(ctx, 2, 0x6B0000u);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, handle);
        setReg(ctx, 3, g.ld32(0x701A70u));
        if (handle == g.ld32(0x701A70u))
            return finish();
        setReg(ctx, 2, g.ld32(handle));
        setReg(ctx, 4, frame.at(0u));
        if (g.ld32(handle) == 0)
            return finish();
        g.st32(frame.at(0u), handle);
        g.st32(frame.at(4u), 0u);
        callAt(0x1FF460u); // NotifyAndRelease
        return finish();
    }

    setReg(ctx, 2, g.ld32(menu + 0x274u));
    ctx->f[12] = ctx->f[20];
    if (g.ld32(menu + 0x274u) == 0)
        return finish();
    setReg(ctx, 4, menu);
    setReg64(ctx, 5, step);
    callAt(0x1AE9B0u); // UseSlot_1AE9B0
    const uint64_t toggle = callAt(0x1B3888u); // Global339230
    // PS2RECOMP-QUIRK: the step range tests are signed 64-bit (slti on the whole register).
    const int64_t s = static_cast<int64_t>(step);
    if (step == toggle)
    {
        setReg(ctx, 2, s < 8 ? 1u : 0u);
        setReg(ctx, 4, menu);
        callAt(0x1C02C0u); // Toggle_1C02C0
        return finish();
    }
    setReg(ctx, 2, s < 4 ? 1u : 0u);
    if (s >= 8 || s < 4)
        return finish();
    setReg(ctx, 4, menu);
    setReg64(ctx, 5, step);
    callAt(0x1BF368u); // PickDirection_1BF368
    finish();
}
} // namespace fn_001c0160

// ===== 0x1C02C0 Toggle_1C02C0 (was 001c02c0_Toggle_1C02C0.cpp) =====
// 0x1C02C0 Toggle_1C02C0(obj): +0x2CC = 1, +0x2DC = 0 and the flag +0x2C8 flips (^1). Turned on it plays 0x6B4438
// (unless already playing at *0x701A70, or empty) through 0x1FF460({sound, 0}), sets +0x2D8 = 512.0 and +0x2D4 = the
// float +4 of row +0x260 of the 0x1C-byte table at 0x3394D8; turned off it plays 0x6B4440 the same way, with +0x2D4 =
// 512.0 and +0x2D8 = that float. Either way the 0x40 bytes at *(+0x44)+0xF8 are cleared (0x3124F4).
#include "ps2x_decomp.h"
namespace fn_001c02c0 {
PS2X_DECOMP(0x1C02C0, Toggle_1C02C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    g.st32(obj + 0x2CCu, 1);
    const uint32_t on = g.ld32(obj + 0x2C8u) ^ 1u;
    g.st32(obj + 0x2DCu, 0);
    g.st32(obj + 0x2C8u, on);
    const uint32_t sound = g.ld32(on != 0 ? 0x6B4438u : 0x6B4440u);
    if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
    {
        g.st32(f.at(0), sound);
        g.st32(f.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
    }
    const uint32_t row = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(obj + 0x260u)) * 0x1C);
    const float pos = g.ldf(0x3394D8u + row + 4u);
    g.stf(on != 0 ? obj + 0x2D8u : obj + 0x2D4u, 512.0f);
    g.stf(on != 0 ? obj + 0x2D4u : obj + 0x2D8u, pos);
    setReg(ctx, 3, row);
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44u) + 0xF8u, 0, 0x40u});
    retVoid(ctx);
}
} // namespace fn_001c02c0

// ===== 0x1C03E8 ZoomRect_1C03E8 (was 001c03e8_ZoomRect_1C03E8.cpp) =====
// 0x1C03E8 ZoomRect_1C03E8(rect, scaleParts, size f12): zooms the {x, y, w, h} rectangle about the screen centre
// (256, 224) by trunc(size) / w when that is above 0 and fits it on screen (0x1C0598). With scaleParts set it
// then hands the scale w / 1920 to 0x1C18E8 and 0x1C0EB8 and scales two float pairs by it: the one at
// *(rect + 0x454) + 0x40 into rect + 0x458 and the one at rect + 0x2EC into rect + 0x2E4. When rect + 0x2C8 is
// set the rectangle is moved to (256, 224) minus the pair at 0x2E4 (or at 0x2EC when rect + 0x2CC is 0) and fitted
// again.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c03e8 {
PS2X_DECOMP(0x1C03E8, ZoomRect_1C03E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rect = arg(ctx, 0), scaleParts = arg(ctx, 1);
    const float size = static_cast<float>(cvtWS(ctx->f[12]));
    const float width = g.ldf(rect + 8u);
    const float ratio = FPU_DIV_S(size, width);
    ctx->f[1] = 0.0f;
    ctx->f[4] = width;
    ctx->f[6] = ratio;
    if (FPU_C_OLT_S(0.0f, ratio))
    {
        const float x = g.ldf(rect), y = g.ldf(rect + 4u), h = g.ldf(rect + 0xCu);
        const float left = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(x, 256.0f), ratio), 256.0f);
        const float top = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(y, 224.0f), ratio), 224.0f);
        const float right = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(FPU_ADD_S(x, width), 256.0f), ratio), 256.0f);
        const float bottom = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(FPU_ADD_S(y, h), 224.0f), ratio), 224.0f);
        g.stf(rect, left);
        g.stf(rect + 4u, top);
        g.stf(rect + 8u, FPU_SUB_S(right, left));
        g.stf(rect + 0xCu, FPU_SUB_S(bottom, top));
        call(rdram, ctx, runtime, 0x1C0598u, {rect});
    }
    ctx->f[1] = g.ldf(rect + 8u);
    ctx->f[0] = 1920.0f;
    const float scale = FPU_DIV_S(ctx->f[1], 1920.0f);
    if (scaleParts != 0)
    {
        auto scalePair = [&](uint32_t to, uint32_t from)
        {
            g.st32(to, g.ld32(from)); // an unaligned 8-byte copy in the game (ldl/ldr, sdl/sdr)
            g.st32(to + 4u, g.ld32(from + 4u));
            ctx->f[0] = FPU_MUL_S(g.ldf(to), scale);
            ctx->f[1] = FPU_MUL_S(g.ldf(to + 4u), scale);
            g.stf(to, ctx->f[0]);
            g.stf(to + 4u, ctx->f[1]);
        };
        ctx->f[12] = scale;
        call(rdram, ctx, runtime, 0x1C18E8u, {rect});
        ctx->f[12] = scale;
        call(rdram, ctx, runtime, 0x1C0EB8u, {rect});
        scalePair(rect + 0x458u, g.ld32(rect + 0x454u) + 0x40u);
        scalePair(rect + 0x2E4u, rect + 0x2ECu);
    }
    setReg(ctx, 4, rect);
    if (g.ld32(rect + 0x2C8u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const bool own = g.ld32(rect + 0x2CCu) != 0;
    const uint32_t offset = own ? rect + 0x2E4u : rect + 0x2ECu;
    ctx->f[3] = g.ldf(offset);
    ctx->f[2] = g.ldf(offset + 4u);
    ctx->f[1] = FPU_SUB_S(256.0f, ctx->f[3]);
    ctx->f[0] = FPU_SUB_S(224.0f, ctx->f[2]);
    g.stf(rect, ctx->f[1]);
    g.stf(rect + 4u, ctx->f[0]);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1C0598u, {rect})), retVoid(ctx));
}
} // namespace fn_001c03e8

// ===== 0x1C0598 FitRect_1C0598 (was 001c0598_FitRect_1C0598.cpp) =====
// 0x1C0598 FitRect_1C0598(rect): keeps a {x, y, w, h} rectangle on the 512x448 screen: when the width scaled by
// 1088/1920 and the aspect (0.857, or 0.643 when *(*0x33830C + 0x198) is set) reaches 448 it pulls y up so the
// height fits and then, as the game does, clears any y above 0; else centres it, y = (448 - scaled) / 2. x is
// kept left of 512 - w and likewise cleared above 0. All four end up truncated to whole numbers. Returns y.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c0598 {
PS2X_DECOMP(0x1C0598, FitRect_1C0598, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rect = arg(ctx, 0);
    const bool wide = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0;
    const float aspect = asFloat(wide ? 0x3F24924Au : 0x3F5B6DB7u);
    const float scaled = FPU_MUL_S(FPU_DIV_S(FPU_DIV_S(g.ldf(rect + 8u), 1920.0f), aspect), 1088.0f);
    if (FPU_C_OLE_S(448.0f, scaled))
    {
        const float top = FPU_DIV_S(FPU_SUB_S(448.0f, g.ldf(rect + 0xCu)), aspect);
        if (FPU_C_OLT_S(g.ldf(rect + 4u), top))
            g.stf(rect + 4u, top);
        if (FPU_C_OLT_S(0.0f, g.ldf(rect + 4u)))
            g.stf(rect + 4u, 0.0f);
    }
    else
    {
        g.stf(rect + 4u, FPU_MUL_S(FPU_SUB_S(448.0f, scaled), 0.5f));
    }
    const float left = FPU_SUB_S(512.0f, g.ldf(rect + 8u));
    if (FPU_C_OLT_S(g.ldf(rect), left))
        g.stf(rect, left);
    if (FPU_C_OLT_S(0.0f, g.ldf(rect)))
        g.stf(rect, 0.0f);
    const int32_t x = cvtWS(g.ldf(rect)), y = cvtWS(g.ldf(rect + 4u));
    const int32_t w = cvtWS(g.ldf(rect + 8u)), h = cvtWS(g.ldf(rect + 0xCu));
    ctx->f[0] = static_cast<float>(x);
    ctx->f[1] = static_cast<float>(y);
    ctx->f[2] = static_cast<float>(w);
    ctx->f[3] = static_cast<float>(h);
    g.stf(rect, ctx->f[0]);
    g.stf(rect + 4u, ctx->f[1]);
    g.stf(rect + 8u, ctx->f[2]);
    g.stf(rect + 0xCu, ctx->f[3]);
    ctx->f[4] = aspect;
    setReg(ctx, 5, static_cast<uint32_t>(x));
    setReg(ctx, 3, static_cast<uint32_t>(w));
    setReg(ctx, 4, static_cast<uint32_t>(h));
    setReg(ctx, 6, rect);
    ret(ctx, static_cast<uint32_t>(y));
}
} // namespace fn_001c0598

// ===== 0x1C0738 ScalePairs_1C0738 (was 001c0738_ScalePairs_1C0738.cpp) =====
// 0x1C0738 ScalePairs_1C0738(?, p, s f12): for 4 entries 16 bytes apart (q = p + 8, p + 0x18, ...): the 8 bytes at
// q - 8 (two floats a, b) are copied to q, then q[0] = (q[0] - a) * s + a * s and q[1] = (q[1] - b) * s + b * s
// (q[0] is the copied a, so this is a * s unless a is not finite; kept as the game does it). Returns -1; f0 is left as
// the last q[1].
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c0738 {
PS2X_DECOMP(0x1C0738, ScalePairs_1C0738, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t q = arg(ctx, 1) + 8u;
    const float s = ctx->f[12];
    float f0 = 0;
    for (int k = 0; k < 4; ++k, q += 0x10u)
    {
        const uint64_t v = g.ldu64(q - 8u);
        g.stu64(q, v);
        float a, b;
        const uint32_t lo = static_cast<uint32_t>(v), hi = static_cast<uint32_t>(v >> 32);
        std::memcpy(&a, &lo, 4);
        std::memcpy(&b, &hi, 4);
        const float x = FPU_MUL_S(FPU_SUB_S(g.ldf(q), a), s);
        const float y = FPU_MUL_S(FPU_SUB_S(g.ldf(q + 4u), b), s);
        const float as = FPU_MUL_S(a, s), bs = FPU_MUL_S(b, s);
        g.stf(q, FPU_ADD_S(x, as));
        f0 = FPU_ADD_S(y, bs);
        g.stf(q + 4u, f0);
    }
    ctx->f[0] = f0;
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001c0738

// ===== 0x1C07C0 DrawPanelPart_1C07C0 (was 001c07c0_DrawPanelPart_1C07C0.cpp) =====
// 0x1C07C0 DrawPanelPart_1C07C0(panel, unused, part, texture, f12 alpha): picks the part's image (panel +0x3BC
// [part +0x4C]) with 0x1B4010; with no image the texture becomes 0x69DD38. Builds a quad on the stack (0x100 bytes
// cleared, 0x3124F4 = memset): four corners at +0x100 = the panel's position (+0 / +4) plus the part's corner offsets
// (+8 / +0xC, 16 bytes apart), each cut to whole numbers, y divided by the aspect 0.857 (0.643 when *0x33830C
// +0x198 is set). Then 0x1B3B80(quad, corners..., texture, &corners[0].y + 0x24, -1, f12 = *0x730FE0, f13 = alpha,
// f14 = 1, f15 = 0, f16 = -1, f17 = 1), 0x1B3D68(quad, f12 = part +0x48, f13 = 1) and 0x1B3FE0(quad, 4), whose
// result it returns.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c07c0 {
PS2X_DECOMP(0x1C07C0, DrawPanelPart_1C07C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0), part = arg(ctx, 2);
    uint32_t texture = arg(ctx, 3);
    const float alpha = ctx->f[12];
    Frame f(ctx, 0x1A0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x180u, 0x170u, 0x160u, 0x150u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x140u), reg64(ctx, 31));
        g.stf(f.at(0x190u), ctx->f[20]);
        g.stf(f.at(0x198u), ctx->f[21]);
    }
    const uint32_t images = panel + 0x3BCu;
    call(rdram, ctx, runtime, 0x1B4010u, {g.ld32(images + g.ld32(part + 0x4Cu) * 4u)});
    if (g.ld32(images + g.ld32(part + 0x4Cu) * 4u) == 0)
        texture = 0x69DD38u;
    const uint32_t quad = f.at(0), corners = f.at(0x100u), pos = f.at(0x120u), posCopy = f.at(0x130u);
    call(rdram, ctx, runtime, 0x3124F4u, {quad, 0, 0x100u});
    call(rdram, ctx, runtime, 0x3124F4u, {posCopy, 0, 8u});
    g.st32(posCopy + 4u, g.ld32(panel + 4u));
    g.st32(posCopy, g.ld32(panel));
    const uint32_t screen = g.ld32(0x33830Cu);
    g.st64(pos, g.ld64(posCopy));
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t c = corners + k * 8u, off = part + 8u + k * 16u;
        g.stf(c, static_cast<float>(cvtWS(FPU_ADD_S(g.ldf(pos), g.ldf(off)))));
        g.stf(c + 4u, static_cast<float>(cvtWS(FPU_ADD_S(g.ldf(pos + 4u), g.ldf(off + 4u)))));
        const float aspect = g.ld32(screen + 0x198u) != 0 ? asFloat(0x3F24924Au) : asFloat(0x3F5B6DB7u);
        g.stf(c + 4u, FPU_MUL_S(g.ldf(c + 4u), FPU_DIV_S(1.0f, aspect)));
    }
    ctx->f[12] = g.ldf(0x730FE0u);
    ctx->f[13] = alpha;
    ctx->f[14] = 1.0f;
    ctx->f[15] = 0.0f;
    ctx->f[16] = -1.0f;
    ctx->f[17] = 1.0f;
    setReg(ctx, 10, corners + 0x24u); // left from the corner loop
    setReg(ctx, 11, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1B3B80u, {quad, corners, corners + 8u, corners + 0x10u, corners + 0x18u, texture});
    ctx->f[12] = g.ldf(part + 0x48u);
    ctx->f[13] = 1.0f;
    call(rdram, ctx, runtime, 0x1B3D68u, {quad});
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
    retVoid(ctx);
}
} // namespace fn_001c07c0

// ===== 0x1C09B8 RebuildSpriteList_1C09B8 (was 001c09b8_RebuildSpriteList_1C09B8.cpp) =====
// 0x1C09B8 RebuildSpriteList(obj): rebuilds the sprite quads of a menu object. The old quads in the list at +0x318
// (by +4) are freed (OperatorDelete 0x2022E0), then every node of the list +0x314 {count, head, tail; nodes {item,
// next, prev}} is unlinked and freed. The set named by the +0x260-th 0x1C-byte entry of 0x3394D8 is looked up
// (FindByName2CPlus24 0x18B850 in [0x338ACC]); for each item of its list (+4, by +4) a 0x50-byte quad is allocated
// (0x2023C0, 2): centre +0x40 / +0x44 from the item's unsigned +0x24 / +0x28, +0x48 / +0x4C copied from +0x2C / +0x30,
// and four corner pairs (x then y, each pair also copied to the next 8 bytes) half the size from the 8-byte entry
// +0x30 of 0x3396B8 around it. Unless +0x2C8 is set, ScalePairs_1C0738 scales it by 512 / the entry's +4. Each quad is
// added at the tail of +0x314 in a new 12-byte node (0x202160) and counted. Returns the new count (0 if the set is
// missing, 0x340000 if it has no items: what v0 holds then).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c09b8 {
PS2X_DECOMP(0x1C09B8, RebuildSpriteList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const int saves[10][2] = {{19, 0x60}, {17, 0x80}, {18, 0x70}, {20, 0x50}, {21, 0x40},
                              {22, 0x30}, {23, 0x20}, {30, 0x10}, {31, 0x0}, {16, 0x90}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xA0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xA0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto toFloat = [](uint32_t v) { // an unsigned int as the game converts it
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };
    constexpr uint32_t kDelete = 0x2022E0u, kNames = 0x3394D8u, kSizes = 0x3396B8u;
    const uint32_t list = obj + 0x314u; // {count, head, tail}

    for (uint32_t q = g.ld32(obj + 0x318u); q != 0; q = g.ld32(q + 4u))
    {
        args({g.ld32(q)});
        callAt(kDelete);
    }
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        setReg(ctx, 4, node);
        if (node == 0)
            break;
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u);
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        callAt(kDelete);
        g.st32(list, g.ld32(list) - 1u);
    }

    // the named set
    const uint32_t entry = mult(g.ld32(obj + 0x260u), 0x1Cu) + kNames;
    args({g.ld32(0x338ACCu), g.ld32(entry), entry});
    const uint32_t set = callAt(0x18B850u); // FindByName2CPlus24
    if (set == 0)
        return finish(0u);
    uint32_t it = g.ld32(set + 4u);
    if (it == 0)
        return finish(0x340000u);
    // PS2RECOMP-QUIRK: cvt.s.w / add.s / sub.s / mul.s / div.s with host float rules
    uint32_t count = 0;
    do
    {
        const uint32_t item = g.ld32(it);
        args({0x50u, 2u});
        const uint32_t quad = callAt(0x2023C0u);
        g.stf(quad + 0x40u, toFloat(g.ld32(item + 0x24u)));
        const float cy = toFloat(g.ld32(item + 0x28u));
        g.stf(quad + 0x44u, cy);
        const float cx = g.ldf(quad + 0x40u);
        g.st32(quad + 0x48u, g.ld32(item + 0x2Cu));
        const uint32_t size = g.ld32(item + 0x30u);
        g.st32(quad + 0x4Cu, size);
        const float hh = mul_s(g.ldf(kSizes + 4u + size * 8u), 0.5f);
        const float hw = mul_s(g.ldf(kSizes + size * 8u), 0.5f);
        const float top = sub_s(cy, hh), right = add_s(cx, hw), left = sub_s(cx, hw), bottom = add_s(cy, hh);
        const std::pair<uint32_t, float> corners[16] = {
            {0x24u, top}, {0x30u, right}, {0x10u, left}, {0x34u, bottom}, {0x8u, left}, {0x0u, left},
            {0xCu, bottom}, {0x4u, bottom}, {0x18u, left}, {0x1Cu, top}, {0x14u, top}, {0x28u, right},
            {0x20u, right}, {0x2Cu, top}, {0x38u, right}, {0x3Cu, bottom}};
        for (const auto &c : corners)
            g.stf(quad + c.first, c.second);
        for (uint32_t k = 0; k < 4u; ++k) // each pair again in the next 8 bytes
        {
            const uint32_t at = quad + 0x10u * k;
            const uint32_t x = g.ld32(at), y = g.ld32(at + 4u);
            g.st32(at + 8u, x);
            g.st32(at + 0xCu, y);
        }
        setReg(ctx, 5, quad + 0x40u);
        setReg(ctx, 6, ~0u);
        if (g.ld32(obj + 0x2C8u) == 0)
        {
            const uint32_t off = mult(g.ld32(obj + 0x260u), 0x1Cu);
            ctx->f[0] = 512.0f;
            // PS2RECOMP-QUIRK: div.s by a zero entry
            ctx->f[12] = div_s(512.0f, g.ldf(off + kNames + 4u));
            args({obj, quad});
            callAt(0x1C0738u); // ScalePairs_1C0738
        }
        args({0xCu});
        const uint32_t node = callAt(0x202160u);
        g.st32(node, quad);
        g.st32(node + 4u, 0u);
        g.st32(node + 8u, g.ld32(list + 8u));
        if (g.ld32(list + 8u) != 0)
            g.st32(g.ld32(list + 8u) + 4u, node);
        if (g.ld32(list + 4u) == 0)
            g.st32(list + 4u, node);
        g.st32(list + 8u, node);
        count = g.ld32(obj + 0x314u) + 1u;
        g.st32(obj + 0x314u, count);
        it = g.ld32(it + 4u);
    } while (it != 0);
    return finish(count);
}
} // namespace fn_001c09b8

// ===== 0x1C0CC8 FitScreenSprite_1C0CC8 (was 001c0cc8_FitScreenSprite_1C0CC8.cpp) =====
// 0x1C0CC8 FitScreenSprite_1C0CC8(view): resets the sprite *(view+0x454)'s shape +0x4C to 0, refreshes the screen
// *0x338ACC when it is dirty (+0x90, 0x18ADB0), takes its width / height (+0x94 / +0x98, unsigned) as the sprite's
// centre +0x40 / +0x44 (also +0x458 / +0x45C) and depth +0x9C as +0x48, and places the 8 corner points (16 floats
// from +0) around the centre with the half size of shape 0 in the table 0x3396B8. Unless +0x2C8 is set it then
// scales by 512 / the width of mode *(view+0x260) (table 0x3394D8, 0x1C bytes each, +4) through 0x1C0EB8.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// an unsigned word to float, as the game converts it (halved and doubled when the top bit is set)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c0cc8 {
PS2X_DECOMP(0x1C0CC8, FitScreenSprite_1C0CC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0);
    const uint32_t shapes = 0x3396B8u;
    g.st32(g.ld32(view + 0x454u) + 0x4Cu, 0);
    const uint32_t screen = g.ld32(0x338ACCu);
    if (g.ld32(screen + 0x90u) != 0)
        call(rdram, ctx, runtime, 0x18ADB0u, {screen});
    auto toFloat = [](uint32_t w)
    {
        if (static_cast<int32_t>(w) >= 0)
            return static_cast<float>(static_cast<int32_t>(w));
        const float half = static_cast<float>(static_cast<int32_t>((w >> 1) | (w & 1u)));
        return FPU_ADD_S(half, half);
    };
    const float depth = g.ldf(screen + 0x9Cu);
    const uint32_t height = g.ld32(screen + 0x98u);
    const float cx = toFloat(g.ld32(screen + 0x94u));
    g.stf(g.ld32(view + 0x454u) + 0x40u, cx);
    g.stf(view + 0x458u, cx);
    const float cy = toFloat(height);
    g.stf(g.ld32(view + 0x454u) + 0x44u, cy);
    g.stf(view + 0x45Cu, cy);
    g.stf(g.ld32(view + 0x454u) + 0x48u, depth);
    const uint32_t sprite = g.ld32(view + 0x454u);
    const uint32_t shape = g.ld32(sprite + 0x4Cu);
    const uint32_t sizeAt = shapes + shape * 8u;
    const float x = g.ldf(sprite + 0x40u), y = g.ldf(sprite + 0x44u);
    const float left = FPU_SUB_S(x, FPU_MUL_S(g.ldf(sizeAt), 0.5f));
    const float top = FPU_ADD_S(y, FPU_MUL_S(g.ldf(sizeAt + 4u), 0.5f));
    const float bottom = FPU_SUB_S(y, FPU_MUL_S(g.ldf(sizeAt + 4u), 0.5f));
    const float halfW = FPU_MUL_S(g.ldf(sizeAt), 0.5f);
    const float right = FPU_ADD_S(x, halfW);
    const float corners[16] = {left, top, left, top, left, bottom, left, bottom, right, bottom, right, bottom, right, top, right, top};
    for (uint32_t k = 0; k < 16; ++k)
        g.stf(sprite + k * 4u, corners[k]);
    for (uint32_t k = 0; k < 4; ++k) // copies each corner pair over the next, as the game does
    {
        g.st32(sprite + k * 16u + 8u, g.ld32(sprite + k * 16u));
        g.st32(sprite + k * 16u + 12u, g.ld32(sprite + k * 16u + 4u));
    }
    const uint32_t flag = g.ld32(view + 0x2C8u);
    if (flag != 0)
    {
        ctx->f[0] = halfW;
        ctx->f[1] = top;
        ctx->f[2] = bottom;
        ctx->f[3] = right;
        ctx->f[4] = 0.5f;
        setReg(ctx, 4, sizeAt);
        setReg(ctx, 5, shapes + 4u);
        setReg(ctx, 6, 0xFFFFFFFFu);
        ret(ctx, flag);
        return;
    }
    ctx->f[12] = FPU_DIV_S(512.0f, g.ldf(0x3394D8u + g.ld32(view + 0x260u) * 0x1Cu + 4u));
    setReg(ctx, 5, shapes + 4u);
    setReg(ctx, 6, 0xFFFFFFFFu);
    ctx->f[1] = top;
    ctx->f[2] = bottom;
    ctx->f[3] = right;
    ctx->f[4] = 0.5f;
    ctx->f[0] = 512.0f;
    call(rdram, ctx, runtime, 0x1C0EB8u, {view});
    retVoid(ctx);
}
} // namespace fn_001c0cc8

// ===== 0x1C0EB8 SpreadPanel_1C0EB8 (was 001c0eb8_SpreadPanel_1C0EB8.cpp) =====
// 0x1C0EB8 SpreadPanel_1C0EB8(panel, f12 = t): lays out the quad *(panel +0x454) with 0x1C0738(panel, quad). For t
// up to 0.5 it then spreads the corners by a tenth of the direction row +0x4C of the table at 0x3396B8 (x at +0, y
// at +4): x0 -= dx, y0 += dy, x1 = x0, y1 -= dy, x2 += dx, and the shared corners +0x2C = y1, +0x38 = x2, +0x3C =
// y0. Returns the quad then. The function list runs this entry on into the next functions; only this first
// function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c0eb8 {
PS2X_DECOMP(0x1C0EB8, SpreadPanel_1C0EB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const float t = ctx->f[12];
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const bool late = setCC(ctx, FPU_C_LT_S(0.5f, t));
    call(rdram, ctx, runtime, 0x1C0738u, {panel, g.ld32(panel + 0x454u)});
    if (late)
    {
        retVoid(ctx);
        return;
    }
    const float tenth = asFloat(0x3DCCCCCDu);
    const uint32_t table = 0x3396B8u;
    auto quad = [&]() { return g.ld32(panel + 0x454u); };
    auto dir = [&](uint32_t k) { return FPU_MUL_S(g.ldf(table + g.ld32(quad() + 0x4Cu) * 8u + k), tenth); };
    g.stf(quad() + 8u, FPU_SUB_S(g.ldf(quad() + 8u), dir(0)));
    g.stf(quad() + 0xCu, FPU_ADD_S(g.ldf(quad() + 0xCu), dir(4u)));
    g.st32(quad() + 0x18u, g.ld32(quad() + 8u));
    g.stf(quad() + 0x1Cu, FPU_SUB_S(g.ldf(quad() + 0x1Cu), dir(4u)));
    g.stf(quad() + 0x28u, FPU_ADD_S(g.ldf(quad() + 0x28u), dir(0)));
    g.st32(quad() + 0x2Cu, g.ld32(quad() + 0x1Cu));
    g.st32(quad() + 0x38u, g.ld32(quad() + 0x28u));
    g.st32(quad() + 0x3Cu, g.ld32(quad() + 0xCu));
    ctx->f[0] = g.ldf(quad() + 0xCu);
    ret(ctx, quad());
}
} // namespace fn_001c0eb8

// ===== 0x1C0FE8 Dtor_69DD20 (was 001c0fe8_Dtor_69DD20.cpp) =====
// 0x1C0FE8 Dtor_69DD20(list, flags): destructor of a linked list {count, tail, head} with its vtable word at +0xC
// (0x69DD20): unlinks and frees (0x2022E0) the tail node {?, prev, next} until the list is empty, then frees the
// list itself when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001c0fe8 {
PS2X_DECOMP(0x1C0FE8, Dtor_69DD20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    setReg(ctx, 2, 0x69DD20u);
    g.st32(list + 0xCu, 0x69DD20u);
    const uint32_t tail = g.ld32(list + 4u);
    if (tail == 0)
        setReg(ctx, 3, tail);
    else
    {
        do
        {
            const uint32_t node = g.ld32(list + 4u);
            const uint32_t next = g.ld32(node + 8u);
            const uint32_t prev = g.ld32(node + 4u);
            if (next != 0)
                g.st32(next + 4u, prev);
            else
                g.st32(list + 4u, prev);
            const uint32_t before = g.ld32(node + 4u);
            const uint32_t after = g.ld32(node + 8u);
            if (before != 0)
                g.st32(before + 8u, after);
            else
                g.st32(list + 8u, after);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1u);
        } while (g.ld32(list + 4u) != 0);
    }
    setReg64(ctx, 2, flags & 1u);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
} // namespace fn_001c0fe8

// ===== 0x1C1098 DestroyListMenu_1C1098 (was 001c1098_DestroyListMenu_1C1098.cpp) =====
// 0x1C1098 DestroyListMenu(menu, flags): destructor of a list menu. Sets the vtable +0x258 = 0x69DC10, deletes the
// buffer +0x454 (OperatorDelete 0x2022E0) and the items (FreeItems_1C1780). The node list +0x314 ({count, head +4,
// tail +8, vtable +0xC = 0x69DD20}) is emptied from the head: each node ({+4 next, +8 prev}) is unlinked and deleted
// and the count lowered. Ends with the base destructor (Destroy_1AEEA0 with menu, flags), whose answer it returns.
#include "ps2x_decomp.h"
namespace fn_001c1098 {
PS2X_DECOMP(0x1C1098, DestroyListMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const int saves[4][2] = {{17, 0x20}, {18, 0x10}, {16, 0x30}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kDelete = 0x2022E0u;

    g.st32(menu + 0x258u, 0x69DC10u);
    const uint32_t buffer = g.ld32(menu + 0x454u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        callAt(kDelete);
        g.st32(menu + 0x454u, 0u);
    }
    setReg(ctx, 4, menu);
    callAt(0x1C1780u); // FreeItems_1C1780
    const uint32_t list = menu + 0x314u;
    g.st32(list + 0xCu, 0x69DD20u);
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
    setReg(ctx, 5, flags);
    return finish(callAt(0x1AEEA0u)); // Destroy_1AEEA0
}
} // namespace fn_001c1098

// ===== 0x1C1178 Start_1C1178 (was 001c1178_Start_1C1178.cpp) =====
// 0x1C1178 Start_1C1178(obj): +0x20 = 0; 0x196838(obj); sets the flags of the state at +0x44 (+0x2C, +0x1E0..+0x1EC
// and +0x1D0 = 1); then 0x1C1780(obj).
#include "ps2x_decomp.h"
namespace fn_001c1178 {
PS2X_DECOMP(0x1C1178, Start_1C1178, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    call(rdram, ctx, runtime, 0x196838u, {});
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 1);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 1);
    const uint32_t state = g.ld32(obj + 0x44u);
    g.st32(state + 0x1D0u, 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, state);
    setReg(ctx, 5, 8);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1C1780u, {obj});
    retVoid(ctx);
}
} // namespace fn_001c1178

// ===== 0x1C11E8 Forward2C8_1C11E8 (was 001c11e8_Forward2C8_1C11E8.cpp) =====
// 0x1C11E8 Forward2C8_1C11E8(obj, a1): calls 0x1BF158(obj, a1, obj's word at +0x2C8).
#include "ps2x_decomp.h"
namespace fn_001c11e8 {
PS2X_DECOMP(0x1C11E8, Forward2C8_1C11E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 6, ld32(rdram, arg(ctx, 0) + 0x2C8u));
    call(rdram, ctx, runtime, 0x1BF158u, {});
    retVoid(ctx);
}
} // namespace fn_001c11e8

// ===== 0x1C1208 FindEntry_1C1208 (was 001c1208_FindEntry_1C1208.cpp) =====
// 0x1C1208 FindEntry_1C1208(obj, key): key defaults to 0x18B6C8(*0x338ACC); -1 without a key or when 0x1C12B8(obj,
// key) is 0; otherwise the index of the first of the 17 0x1C-byte entries at 0x3394D8 for which the callback at
// *0x7310B0 returns 0 (with the entry's first word and key), or -1.
#include "ps2x_decomp.h"
namespace fn_001c1208 {
PS2X_DECOMP(0x1C1208, FindEntry_1C1208, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t key = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        call(rdram, ctx, runtime, 0x18B6C8u, {g.ld32(0x338ACCu)});
        key = reg(ctx, 2);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x1C12B8u, {obj, key});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    for (uint32_t i = 0; i < 17u; ++i)
    {
        call(rdram, ctx, runtime, g.ld32(0x7310B0u), {g.ld32(0x3394D8u + i * 0x1Cu), key});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001c1208

// ===== 0x1C12B8 LookupValue_1C12B8 (was 001c12b8_LookupValue_1C12B8.cpp) =====
// 0x1C12B8 LookupValue_1C12B8(a0, key): formats key with 0x69DBE8 into a 128-byte buffer, finds it in
// 0x1F4F58(0x1F48D0(), *0x339428, 0) with 0x1F4D20(found, buffer, &value) and returns value (0 when missing).
// the prologue's saves (s0 / s1 as quadwords, ra), next to value
#include "ps2x_decomp.h"
namespace fn_001c12b8 {
PS2X_DECOMP(0x1C12B8, LookupValue_1C12B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    Frame f(ctx, 0xC0);
    const uint32_t buf = f.at(0), value = f.at(0x80u);
    auto saveQ = [&](uint32_t off, int r)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(f.at(off), q[0]);
        g.st64(f.at(off + 8u), q[1]);
    };
    saveQ(0xB0u, 16);
    saveQ(0xA0u, 17);
    g.st64(f.at(0x90u), reg64(ctx, 31));
    g.st32(value, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x69DBE8u, key});
    const uint32_t table = g.ld32(0x339428u);
    call(rdram, ctx, runtime, 0x1F48D0u, {});
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x1F4F58u, {reg(ctx, 2), table, 0});
        if (reg64(ctx, 2) != 0)
            call(rdram, ctx, runtime, 0x1F4D20u, {reg(ctx, 2), buf, value});
    }
    ret(ctx, g.ld32(value));
}
} // namespace fn_001c12b8

// ===== 0x1C1348 Call1B40B8_2DC (was 001c1348_Call1B40B8_2DC.cpp) =====
// 0x1C1348 Call1B40B8_2DC(obj, v f12): 1 when 0x1B40B8(obj+0x2DC, obj+0x2D0, v, 0.7, float obj+0x2D8, float
// obj+0x2D4) returns non-zero, else 0.
#include "ps2x_decomp.h"
namespace fn_001c1348 {
PS2X_DECOMP(0x1C1348, Call1B40B8_2DC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[13] = asFloat(0x3F333333u);
    ctx->f[14] = g.ldf(obj + 0x2D8u);
    ctx->f[15] = g.ldf(obj + 0x2D4u);
    call(rdram, ctx, runtime, 0x1B40B8u, {obj + 0x2DCu, obj + 0x2D0u});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_001c1348

// ===== 0x1C1380 Call1B4198At2A0 (was 001c1380_Call1B4198At2A0.cpp) =====
// 0x1C1380 Call1B4198At2A0(obj): returns 0x1B4198(obj + 0x2AC, word obj+0x2A8, word obj+0x2A4, obj + 0x2A0, t0 = the
// +0x2A4 word; f13 = 0.25, f14 = float obj+0x2B0) != 0. The two words go through the stack (0x30-byte frame, return
// address at +0x20) and come out zero-extended in a1 / a2, as the game does.
#include "ps2x_decomp.h"
namespace fn_001c1380 {
PS2X_DECOMP(0x1C1380, Call1B4198At2A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t w1 = g.ldu32(obj + 0x2A8u);
    g.st32(f.at(0), w1);
    const uint32_t w2 = g.ldu32(obj + 0x2A4u);
    g.st32(f.at(0x10), w2);
    setReg(ctx, 8, w2);
    setReg(ctx, 7, obj + 0x2A0u);
    ctx->f[13] = 0.25f;
    setReg(ctx, 4, obj + 0x2ACu);
    setReg(ctx, 3, 0xFFFFFFFFu);
    setReg64(ctx, 3, 0xFFFFFFFFull);
    setReg64(ctx, 5, g.ld32(f.at(0)));
    setReg64(ctx, 6, g.ld32(f.at(0x10)));
    ctx->f[14] = g.ldf(obj + 0x2B0u);
    call(rdram, ctx, runtime, 0x1B4198u);
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_001c1380

// ===== 0x1C13F0 Start_1C13F0 (was 001c13f0_Start_1C13F0.cpp) =====
// 0x1C13F0 Start_1C13F0(obj, on, x): 0x1EFC50(*0x6B4120, 0, 0, 1, 0) when on, else 0x1EFD78(*0x6B4120, 0, 0, 0); then
// obj+0x304 = x, obj+0x308 = 1 and 0x40 bytes at obj+0x44's +0xF8 are cleared.
#include "ps2x_decomp.h"
namespace fn_001c13f0 {
PS2X_DECOMP(0x1C13F0, Start_1C13F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 2);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 0, 1, 0});
    else
        call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0, 0, 0});
    const uint32_t p = g.ld32(obj + 0x44u);
    g.st32(obj + 0x304u, x);
    g.st32(obj + 0x308u, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x3124F4u, {p + 0xF8u, 0, 0x40u});
    retVoid(ctx);
}
} // namespace fn_001c13f0

// ===== 0x1C1480 Place_1C1480 (was 001c1480_Place_1C1480.cpp) =====
// 0x1C1480 Place_1C1480(obj): obj+0 = 256 - x and obj+4 = 224 - y, from (+0x2E4, +0x2E8) when both +0x2CC and
// +0x2C8 are set, otherwise from (+0x2EC, +0x2F0); then 0x1C0598(obj).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c1480 {
PS2X_DECOMP(0x1C1480, Place_1C1480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const bool open = g.ld32(obj + 0x2CCu) != 0 && g.ld32(obj + 0x2C8u) != 0;
    const float x = g.ldf(obj + (open ? 0x2E4u : 0x2ECu)), y = g.ldf(obj + (open ? 0x2E8u : 0x2F0u));
    g.stf(obj, FPU_SUB_S(256.0f, x));
    g.stf(obj + 4u, FPU_SUB_S(224.0f, y));
    setReg(ctx, 2, g.ld32(obj + (g.ld32(obj + 0x2CCu) != 0 ? 0x2C8u : 0x2CCu)));
    call(rdram, ctx, runtime, 0x1C0598u, {});
    retVoid(ctx);
}
} // namespace fn_001c1480

// ===== 0x1C14E8 SetScaled_1C14E8 (was 001c14e8_SetScaled_1C14E8.cpp) =====
// 0x1C14E8 SetScaled_1C14E8(obj, value f12): unless +0x308 or +0x310 is set, calls 0x1C15A8(obj, value * 300.0 * the
// float at +4 of what 0x1D8030() returns). f20 is saved and restored as the game does.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c14e8 {
PS2X_DECOMP(0x1C14E8, SetScaled_1C14E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t busy = g.ld32(obj + 0x308u);
    if (busy == 0)
        busy = g.ld32(obj + 0x310u);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    const float savedF20 = ctx->f[20];
    setReg(ctx, 1, 0x43960000u);
    ctx->f[20] = FPU_MUL_S(ctx->f[12], asFloat(0x43960000u)); // 300.0
    const uint32_t info = call(rdram, ctx, runtime, 0x1D8030u, {});
    ctx->f[12] = FPU_MUL_S(ctx->f[20], g.ldf(info + 4u));
    call(rdram, ctx, runtime, 0x1C15A8u, {obj});
    ctx->f[20] = savedF20;
    retVoid(ctx);
}
} // namespace fn_001c14e8

// ===== 0x1C1548 SetScaled_1C1548 (was 001c1548_SetScaled_1C1548.cpp) =====
// 0x1C1548 SetScaled_1C1548(obj, value f12): unless +0x308 or +0x310 is set, calls 0x1C1608(obj, value * 300.0 * the
// float at +4 of what 0x1D8030() returns). f20 is saved and restored as the game does.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c1548 {
PS2X_DECOMP(0x1C1548, SetScaled_1C1548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t busy = g.ld32(obj + 0x308u);
    if (busy == 0)
        busy = g.ld32(obj + 0x310u);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    const float savedF20 = ctx->f[20];
    setReg(ctx, 1, 0x43960000u);
    ctx->f[20] = FPU_MUL_S(ctx->f[12], asFloat(0x43960000u)); // 300.0
    const uint32_t info = call(rdram, ctx, runtime, 0x1D8030u, {});
    ctx->f[12] = FPU_MUL_S(ctx->f[20], g.ldf(info + 4u));
    call(rdram, ctx, runtime, 0x1C1608u, {obj});
    ctx->f[20] = savedF20;
    retVoid(ctx);
}
} // namespace fn_001c1548

// ===== 0x1C15A8 MoveX_1C15A8 (was 001c15a8_MoveX_1C15A8.cpp) =====
// 0x1C15A8 MoveX_1C15A8(obj, d f12): float obj+0 += d, 0x1C0598(obj); if obj+0x2C8 is set: +0x2E4 -= d,
// 0x1C1670(obj), then +0x2EC = +0x2E4.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c15a8 {
PS2X_DECOMP(0x1C15A8, MoveX_1C15A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0);
    const float d = ctx->f[12];
    const float x = FPU_ADD_S(g.ldf(obj), d);
    ctx->f[0] = x;
    g.stf(obj, x);
    call(rdram, ctx, runtime, 0x1C0598u);
    const uint32_t on = g.ld32(obj + 0x2C8u);
    setReg64(ctx, 4, obj64);
    if (on == 0)
        return ret(ctx, 0);
    const float y = FPU_SUB_S(g.ldf(obj + 0x2E4u), d);
    ctx->f[0] = y;
    g.stf(obj + 0x2E4u, y);
    call(rdram, ctx, runtime, 0x1C1670u);
    const float z = g.ldf(obj + 0x2E4u);
    ctx->f[0] = z;
    g.stf(obj + 0x2ECu, z);
    retVoid(ctx);
}
} // namespace fn_001c15a8

// ===== 0x1C1608 MoveY_1C1608 (was 001c1608_MoveY_1C1608.cpp) =====
// 0x1C1608 MoveY_1C1608(obj, d f12): float obj+4 += d, 0x1C0598(obj); if obj+0x2C8 is set: +0x2E8 -= d,
// 0x1C1670(obj), then +0x2F0 = +0x2E8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c1608 {
PS2X_DECOMP(0x1C1608, MoveY_1C1608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0);
    const float d = ctx->f[12];
    const float x = FPU_ADD_S(g.ldf(obj + 4u), d);
    ctx->f[0] = x;
    g.stf(obj + 4u, x);
    call(rdram, ctx, runtime, 0x1C0598u);
    const uint32_t on = g.ld32(obj + 0x2C8u);
    setReg64(ctx, 4, obj64);
    if (on == 0)
        return ret(ctx, 0);
    const float y = FPU_SUB_S(g.ldf(obj + 0x2E8u), d);
    ctx->f[0] = y;
    g.stf(obj + 0x2E8u, y);
    call(rdram, ctx, runtime, 0x1C1670u);
    const float z = g.ldf(obj + 0x2E8u);
    ctx->f[0] = z;
    g.stf(obj + 0x2F0u, z);
    retVoid(ctx);
}
} // namespace fn_001c1608

// ===== 0x1C1670 ClampView_1C1670 (was 001c1670_ClampView_1C1670.cpp) =====
// 0x1C1670 ClampView_1C1670(obj): the view {x +0x2E4, y +0x2E8} is held inside the screen: y at least 224 and at most
// (+0xC - 224) / k (k = 0.642857 when (*0x33830C)+0x198 is set, else 0.857143), x at most +8 - 256 and at least 256;
// both are then cut to whole numbers.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c1670 {
PS2X_DECOMP(0x1C1670, ClampView_1C1670, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 5, obj);
    if (FPU_C_OLT_S(g.ldf(obj + 0x2E8u), 224.0f))
        g.stf(obj + 0x2E8u, 224.0f);
    const uint32_t game = g.ld32(0x33830Cu);
    setReg(ctx, 3, game);
    setReg(ctx, 4, g.ld32(game + 0x198u));
    const float k = g.ld32(game + 0x198u) != 0 ? asFloat(0x3F24924Au) : asFloat(0x3F5B6DB7u);
    const float ymax = FPU_DIV_S(FPU_SUB_S(g.ldf(obj + 0xCu), 224.0f), k);
    if (FPU_C_OLT_S(ymax, g.ldf(obj + 0x2E8u)))
        g.stf(obj + 0x2E8u, ymax);
    const float xmax = FPU_SUB_S(g.ldf(obj + 8u), 256.0f);
    if (FPU_C_OLT_S(xmax, g.ldf(obj + 0x2E4u)))
        g.stf(obj + 0x2E4u, xmax);
    if (FPU_C_OLT_S(g.ldf(obj + 0x2E4u), 256.0f))
        g.stf(obj + 0x2E4u, 256.0f);
    const int32_t x = cvtWS(g.ldf(obj + 0x2E4u)), y = cvtWS(g.ldf(obj + 0x2E8u));
    setReg(ctx, 2, static_cast<uint32_t>(x));
    setReg(ctx, 3, static_cast<uint32_t>(y));
    ctx->f[0] = static_cast<float>(x);
    ctx->f[1] = static_cast<float>(y);
    g.stf(obj + 0x2E4u, ctx->f[0]);
    g.stf(obj + 0x2E8u, ctx->f[1]);
    retVoid(ctx);
}
} // namespace fn_001c1670

// ===== 0x1C1750 DuplicateHalves4 (was 001c1750_DuplicateHalves4.cpp) =====
// 0x1C1750 DuplicateHalves4(?, p): for 4 16-byte blocks from p (any alignment): bytes 8..15 = bytes 0..7. v0 is
// left as -1 (the loop counter), as in the game.
#include "ps2x_decomp.h"
namespace fn_001c1750 {
PS2X_DECOMP(0x1C1750, DuplicateHalves4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 1);
    for (int block = 0; block < 4; ++block, p += 16u)
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(p + 8u + i, g.ld8(p + i));
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001c1750

// ===== 0x1C1750 DuplicateRows_1C1750 (was 001c1750_DuplicateRows_1C1750.cpp) =====
// Placeholder with no code (fifth worker, batch 0872): 0x1C1750 was written a second time here by mistake; the real
// one is 001c1750_DuplicateHalves4.cpp. The file stays only because BATCHES.txt is append only and an 0872 line names
// it; without the file, run_kits.sh 0872 stops at a missing file.
namespace fn_001c1750 {
} // namespace fn_001c1750

// ===== 0x1C1780 FreeItems_1C1780 (was 001c1780_FreeItems_1C1780.cpp) =====
// 0x1C1780 FreeItems_1C1780(obj): frees (0x2022E0) each item of the list at obj+0x314 {count, head, tail; nodes {item,
// next, prev}}, then unlinks and frees each node.
#include "ps2x_decomp.h"
namespace fn_001c1780 {
PS2X_DECOMP(0x1C1780, FreeItems_1C1780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t node = g.ld32(obj + 0x318u); node != 0; node = g.ld32(node + 4u))
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node)});
    const uint32_t list = obj + 0x314u;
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
} // namespace fn_001c1780

// ===== 0x1C1838 DrawItems_1C1838 (was 001c1838_DrawItems_1C1838.cpp) =====
// 0x1C1838 DrawItems_1C1838(obj, x, t f12): color {0xFF, 0xFF, 0xFF, obj+0x253} on the stack, and 0x1C07C0(obj, x,
// item, &color, t) for each item of the list at obj+0x318 (+0 item, +4 next).
// the prologue's saves, which 0x1C07C0 sees next to the color
#include "ps2x_decomp.h"
namespace fn_001c1838 {
PS2X_DECOMP(0x1C1838, DrawItems_1C1838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const float t = ctx->f[12];
    Frame f(ctx, 0x70);
    auto saveQ = [&](uint32_t off, int r)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(f.at(off), q[0]);
        g.st64(f.at(off + 8u), q[1]);
    };
    saveQ(0x50u, 16);
    saveQ(0x40u, 17);
    saveQ(0x30u, 18);
    g.st64(f.at(0x20u), reg64(ctx, 31));
    g.stf(f.at(0x60u), ctx->f[20]);
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x10u), 0, 4});
    const uint32_t alpha = g.ld8(obj + 0x253u);
    g.st8(f.at(0x12u), 0xFF);
    g.st8(f.at(0x13u), static_cast<uint8_t>(alpha));
    g.st8(f.at(0x10u), 0xFF);
    g.st8(f.at(0x11u), 0xFF);
    const uint32_t color = g.ld32(f.at(0x10u));
    g.st32(f.at(0), color);
    setReg(ctx, 2, color);
    setReg(ctx, 3, alpha);
    for (uint32_t node = g.ld32(obj + 0x318u); node != 0; node = g.ld32(node + 4u))
    {
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x1C07C0u, {obj, x, g.ld32(node), f.at(0)});
    }
    retVoid(ctx);
}
} // namespace fn_001c1838

// ===== 0x1C18E8 ScalePairsList318 (was 001c18e8_ScalePairsList318.cpp) =====
// 0x1C18E8 ScalePairsList318(obj, s f12): for each node of the list at obj+0x318 ({item, next}):
// 0x1C0738(obj, item, s) (ScalePairs_1C0738).
#include "ps2x_decomp.h"
namespace fn_001c18e8 {
PS2X_DECOMP(0x1C18E8, ScalePairsList318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const float s = ctx->f[12];
    for (uint32_t n = g.ld32(static_cast<uint32_t>(obj) + 0x318u); n != 0; n = g.ld32(n + 4u))
    {
        setReg(ctx, 5, g.ld32(n));
        setReg64(ctx, 4, obj);
        ctx->f[12] = s;
        call(rdram, ctx, runtime, 0x1C0738u);
    }
    retVoid(ctx);
}
} // namespace fn_001c18e8

// ===== 0x1C1940 DuplicateHalvesList318 (was 001c1940_DuplicateHalvesList318.cpp) =====
// 0x1C1940 DuplicateHalvesList318(obj): for each node of the list at obj+0x318 (+0 block, +4 next): in the 4
// 16-byte blocks from block, bytes 8..15 = bytes 0..7 (as 0x1C1750). Returns the last block + 0x40 (v0 unchanged
// when the list is empty), as in the game.
#include "ps2x_decomp.h"
namespace fn_001c1940 {
PS2X_DECOMP(0x1C1940, DuplicateHalvesList318, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t node = g.ld32(arg(ctx, 0) + 0x318u);
    if (node == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t p = 0;
    for (; node != 0; node = g.ld32(node + 4u))
    {
        p = g.ld32(node);
        for (int block = 0; block < 4; ++block, p += 16u)
            for (uint32_t i = 0; i < 8; ++i)
                g.st8(p + 8u + i, g.ld8(p + i));
    }
    ret(ctx, p);
}
} // namespace fn_001c1940

// ===== 0x1C1988 Call1C07C0WithTag (was 001c1988_Call1C07C0WithTag.cpp) =====
// 0x1C1988 Call1C07C0WithTag(obj, b, alt): 0x1C07C0(obj, b, obj+0x454, &tag) with a 4-byte tag copied to the stack
// from 0x69DC00 (alt 0) or 0x69DC08 (0x20-byte frame: the tag at +0, the return address at +0x10).
#include "ps2x_decomp.h"
namespace fn_001c1988 {
PS2X_DECOMP(0x1C1988, Call1C07C0WithTag, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = reg64(ctx, 6) == 0 ? 0x69DC00u : 0x69DC08u;
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 8, src);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(f.at(i), g.ld8(src + i));
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 6, g.ld32(obj + 0x454u));
    call(rdram, ctx, runtime, 0x1C07C0u);
    retVoid(ctx);
}
} // namespace fn_001c1988

// ===== 0x1C19F0 InitLeverObject_1C19F0 (was 001c19f0_InitLeverObject_1C19F0.cpp) =====
// 0x1C19F0 InitLeverObject_1C19F0(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69DE18, clears
// +0x264 .. +0x278 (not +0x270) and +0x298 .. +0x2B8, clears 0x1C bytes at +0x27C and 8 at +0x2BC, +0x2C4, +0x2D0
// and +0x2D8, sets +0x2CC = 3.0303 (0x4041F07C), reads the values under keys 0x69DD98 / 0x69DDB0 into +0x274 /
// +0x278 (0x197BA0) and the ids of the texts under 0x69DDC0, 0x69DDD0, 0x69DDE0 and 0x69DDE8 (0x197100(text, -1))
// into +0x29C, +0x2A0, +0x2AC and +0x2B0. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c19f0 {
PS2X_DECOMP(0x1C19F0, InitLeverObject_1C19F0, ps2x_decomp::Calls)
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
    for (const uint32_t off : {0x264u, 0x268u, 0x26Cu, 0x274u, 0x278u})
        g.st32(obj + off, 0);
    for (uint32_t off = 0x298u; off <= 0x2B8u; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x2CCu, 0);
    g.st32(obj + 0x258u, 0x69DE18u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x27Cu, 0, 0x1Cu});
    for (const uint32_t off : {0x2BCu, 0x2C4u, 0x2D0u, 0x2D8u})
        call(rdram, ctx, runtime, 0x3124F4u, {obj + off, 0, 8});
    g.st32(obj + 0x2CCu, 0x4041F07Cu); // 3.0303f
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69DD98u, obj + 0x274u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69DDB0u, obj + 0x278u});
    const uint32_t text = f.at(0);
    const uint32_t keys[4] = {0x69DDC0u, 0x69DDD0u, 0x69DDE0u, 0x69DDE8u};
    const uint32_t fields[4] = {0x29Cu, 0x2A0u, 0x2ACu, 0x2B0u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], text, 0x80u});
        if (static_cast<int8_t>(g.ld8(text)) != 0)
            g.st32(obj + fields[k], call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    }
    ret(ctx, obj);
}
} // namespace fn_001c19f0

// ===== 0x1C1BF8 ResetIconList_1C1BF8 (was 001c1bf8_ResetIconList_1C1BF8.cpp) =====
// 0x1C1BF8 ResetIconList(menu): rebuilds an icon list menu from the item list whose head pointer is at 0x338B2C.
// After UpdateFlag14From17E428 it clears +0x2BC/+0x2C4 (8 bytes each) and +0x27C (0x1C bytes), points +0x260 at the
// head (+0x5C), +0x264 at the first node (head+0x60), takes the count (head+0x5C) into +0x270 and clears the scroll
// +0x26C. With items, it finds the remembered item +0x268 in the list (nodes: item, next); when it is not there the
// memory is cleared. The first (up to four) visible items are looked up into +0x288.. (Lookup_1C27C8), and then the
// list is scrolled forward one step at a time (ScrollIcons_1C2490, telling the scroll bar +0x2B8 through its
// method +0xF8) until the remembered item is the first one shown. Last it hashes the name at 0x3397E8
// (HashNameNoCase) into +0x298 and fetches four parts of the owner +0x44 (SendTo_1B25F0 with +0x29C, +0x2A0,
// +0x2AC, +0x2B0) into +0x2A4, +0x2A8, +0x2B4 and +0x2B8, copying the y (+4) of the last two into +0x2D8/+0x2DC.
// Like the game, the scrolling never ends when the remembered item lies past the count.
#include "ps2x_decomp.h"
namespace fn_001c1bf8 {
PS2X_DECOMP(0x1C1BF8, ResetIconList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x70}, {22, 0x10}, {17, 0x60}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {21, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto memset0 = [&](uint32_t at, uint32_t n) {
        setReg(ctx, 4, at);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, n);
        callAt(0x3124F4u); // memset(at, 0, n)
    };

    setReg(ctx, 22, 0x340000u);
    callAt(0x1AEF80u); // UpdateFlag14From17E428(menu)
    memset0(menu + 0x2BCu, 8u);
    memset0(menu + 0x2C4u, 8u);
    const uint32_t head = g.ld32(0x338B2Cu);
    setReg(ctx, 7, head);
    g.st32(menu + 0x260u, head + 0x5Cu);
    setReg(ctx, 2, g.ld32(head + 0x60u));
    g.st32(menu + 0x264u, g.ld32(head + 0x60u));
    setReg(ctx, 3, g.ld32(head + 0x5Cu));
    g.st32(menu + 0x26Cu, 0u);
    g.st32(menu + 0x270u, g.ld32(head + 0x5Cu));
    memset0(menu + 0x27Cu, 0x1Cu);

    const uint32_t count = g.ld32(menu + 0x270u);
    setReg(ctx, 3, count);
    uint32_t shown = 3; // s4: 3 + the remembered item's place in the list
    setReg(ctx, 20, shown);
    if (count != 0)
    {
        const uint32_t remembered = g.ld32(menu + 0x268u);
        setReg(ctx, 4, remembered);
        setReg(ctx, 5, 0u);
        bool found = false;
        if (remembered != 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x260u));
            uint32_t node = g.ld32(g.ld32(menu + 0x260u) + 4u);
            setReg(ctx, 3, node);
            if (node != 0)
            {
                uint32_t item = g.ld32(node);
                setReg(ctx, 2, item);
                for (;;)
                {
                    if (item == remembered)
                    {
                        found = true;
                        break;
                    }
                    const uint32_t next = g.ld32(node + 4u);
                    setReg(ctx, 2, next);
                    ++shown;
                    setReg(ctx, 3, next);
                    if (next == 0)
                        break;
                    node = next;
                    item = g.ld32(node);
                    setReg(ctx, 2, item);
                }
            }
        }
        if (found)
            setReg(ctx, 5, 1u);
        else
        {
            g.st32(menu + 0x268u, 0u);
            shown = 3;
        }
        setReg(ctx, 20, shown);

        // the first visible items, while they last and at most four
        uint32_t n = 1;
        setReg(ctx, 19, n);
        uint32_t node = g.ld32(menu + 0x264u);
        setReg(ctx, 18, node);
        const uint32_t steps = shown - 3u;
        setReg(ctx, 21, steps);
        uint32_t left = g.ld32(menu + 0x270u) - 1u;
        setReg(ctx, 2, left);
        if (static_cast<int32_t>(left) >= 0)
        {
            uint32_t slot = menu + 0x288u;
            setReg(ctx, 17, slot);
            for (;;)
            {
                const uint32_t item = g.ld32(node);
                setReg(ctx, 5, item);
                if (item != 0)
                {
                    setReg(ctx, 4, menu);
                    g.st32(slot, callAt(0x1C27C8u)); // Lookup_1C27C8(menu, item)
                }
                ++n;
                slot += 4u;
                setReg(ctx, 19, n);
                setReg(ctx, 17, slot);
                left = g.ld32(menu + 0x270u) - n;
                setReg(ctx, 2, left);
                node = g.ld32(node + 4u);
                setReg(ctx, 18, node);
                if (static_cast<int32_t>(left) < 0)
                    break;
                setReg(ctx, 2, n < 5 ? 1u : 0u);
                if (n >= 5)
                    break;
            }
        }

        // scroll forward until the remembered item is first
        if (static_cast<int32_t>(steps) > 0)
        {
            uint32_t total = g.ld32(menu + 0x270u);
            for (;;)
            {
                const uint32_t scroll = g.ld32(menu + 0x26Cu);
                setReg(ctx, 3, scroll);
                setReg(ctx, 2, static_cast<int32_t>(scroll) < static_cast<int32_t>(total - 1u) ? 1u : 0u);
                if (static_cast<int32_t>(scroll) < static_cast<int32_t>(total - 1u))
                {
                    setReg(ctx, 4, menu);
                    const uint32_t first = g.ld32(menu + 0x264u);
                    setReg(ctx, 3, first);
                    setReg(ctx, 5, 1u);
                    g.st32(menu + 0x26Cu, scroll + 1u);
                    --shown;
                    setReg(ctx, 20, shown);
                    setReg(ctx, 2, g.ld32(first + 4u));
                    g.st32(menu + 0x264u, g.ld32(first + 4u));
                    callAt(0x1C2490u); // ScrollIcons_1C2490(menu, 1)
                    const uint32_t bar = g.ld32(menu + 0x2B8u);
                    setReg(ctx, 6, bar);
                    setReg(ctx, 5, 1u);
                    const uint32_t vt = g.ld32(bar + 0x258u);
                    setReg(ctx, 2, vt);
                    setReg(ctx, 3, g.ld32(vt + 0xFCu));
                    setReg(ctx, 4, bar + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
                    callAt(g.ld32(vt + 0xFCu)); // scroll bar's method +0xF8
                }
                else
                    setReg(ctx, 2, scroll + 1u);
                setReg(ctx, 2, shown - 3u);
                if (static_cast<int32_t>(shown - 3u) <= 0)
                    break;
                total = g.ld32(menu + 0x270u);
                setReg(ctx, 2, total);
            }
        }
    }

    setReg(ctx, 4, g.ld32(0x3397E8u));
    setReg(ctx, 5, 0u);
    const uint32_t hash = callAt(0x1F3648u); // HashNameNoCase_1F36B8(name, 0)
    static const uint32_t parts[][2] = {{0x29Cu, 0x298u}, {0x2A0u, 0x2A4u}, {0x2ACu, 0x2A8u}, {0x2B0u, 0x2B4u}};
    uint32_t got = hash;
    for (const auto &p : parts)
    {
        setReg(ctx, 4, g.ld32(menu + 0x44u));
        setReg(ctx, 5, g.ld32(menu + p[0]));
        g.st32(menu + p[1], got);
        got = callAt(0x1B25F0u); // SendTo_1B25F0(owner, name)
    }
    g.st32(menu + 0x2B8u, got);
    const uint32_t third = g.ld32(menu + 0x2B4u);
    setReg(ctx, 3, third);
    ctx->f[0] = g.ldf(third + 4u);
    g.stf(menu + 0x2D8u, ctx->f[0]);
    ctx->f[1] = g.ldf(got + 4u);
    g.stf(menu + 0x2DCu, ctx->f[1]);

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_001c1bf8

// ===== 0x1C1E30 DrawIconList_1C1E30 (was 001c1e30_DrawIconList_1C1E30.cpp) =====
// 0x1C1E30 DrawIconList(menu): draws an icon list menu (see ResetIconList 0x1C1BF8). After ForEach_1AF040 the down
// arrow +0x2B8 is shown while the scroll +0x26C is before the last item (count +0x270 - 1) and the up arrow +0x2B4
// while it is past the first (their method +0xF8). With items, the two frame parts +0x2A4/+0x2A8 are shown and the
// up to seven visible items (+0x27C..) are drawn from the top (menu+4), one row (+0x278) apart, centred on x 256
// by their width (Call2175B8Then215DD8 with the item and the size +0x274): each with the colour at 0x69DF28 and an
// alpha that peaks at row 3 (0xAF, 0xC9, 0xE4, 0xFF, 0xE4, 0xC9, 0xAF), damped (DampFloats4) and applied
// (ApplyWithTag with a 512-wide box). Row 3 also moves the frame parts around it. With no items the frame parts are
// hidden and the empty text +0x298 is drawn at the place at 0x69DDF8, size 12.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c1e30 {
PS2X_DECOMP(0x1C1E30, DrawIconList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0xD0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x90}, {16, 0xA0}, {18, 0x80}, {19, 0x70}, {20, 0x60}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[31], 8);
    static const struct { int reg; uint32_t at; } fsaves[] = {{23, 0xC8}, {22, 0xC0}, {21, 0xB8}, {20, 0xB0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    setReg(ctx, 17, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t colour = 0x69DF28u;

    // a part's method +0xF8 with a1 = show; the part is left in a2 (objReg) as the game does
    const auto showPart = [&](uint32_t part, uint32_t show, int objReg) {
        setReg(ctx, objReg, part);
        const uint32_t vt = g.ld32(part + 0x258u);
        setReg(ctx, 2, vt);
        setReg(ctx, 5, show);
        setReg(ctx, 3, g.ld32(vt + 0xFCu));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
        callAt(g.ld32(vt + 0xFCu));
    };
    const auto current = [&]() {
        const uint32_t owner = g.ld32(menu + 0x44u);
        setReg(ctx, 2, owner);
        setReg(ctx, 4, g.ld32(owner + 0x144u));
        return callAt(0x216EA0u); // GetCurrent702D34
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu)
    {
        const uint32_t scroll = g.ld32(menu + 0x26Cu);
        setReg(ctx, 6, scroll);
        showPart(g.ld32(menu + 0x2B8u), static_cast<int32_t>(scroll) < static_cast<int32_t>(g.ld32(menu + 0x270u) - 1u) ? 1u : 0u, 7);
        showPart(g.ld32(menu + 0x2B4u), static_cast<int32_t>(g.ld32(menu + 0x26Cu)) > 0 ? 1u : 0u, 6);
    }
    setReg(ctx, 2, g.ld32(menu + 0x270u));
    setReg(ctx, 5, 1u);
    if (g.ld32(menu + 0x270u) != 0)
    {
        ctx->f[23] = 1.0f;
        setReg(ctx, 1, 0x3F800000u);
        setReg(ctx, 16, 0u);
        setReg(ctx, 20, 3u);
        setReg(ctx, 18, menu + 0x27Cu);
        showPart(g.ld32(menu + 0x2A4u), 1u, 6);
        showPart(g.ld32(menu + 0x2A8u), 1u, 6);
        const uint32_t entry = current();
        setReg(ctx, 19, entry);
        float y = g.ldf(menu + 4u);
        ctx->f[22] = y;
        for (uint32_t row = 0; row < 7; ++row)
        {
            setReg(ctx, 16, row);
            setReg(ctx, 18, menu + 0x27Cu + 4u * row);
            const uint32_t item = g.ld32(menu + 0x27Cu + 4u * row);
            setReg(ctx, 5, item);
            if (item != 0 && entry != 0)
            {
                ctx->f[12] = g.ldf(menu + 0x274u);
                ctx->f[13] = 0.0f;
                setReg(ctx, 4, entry);
                callAt(0x2174A8u); // Call2175B8Then215DD8(entry, item, size, 0): the width
                const float width = ctx->f[0];
                ctx->f[21] = width;
                setReg(ctx, 1, 0x3F000000u);
                ctx->f[1] = 256.0f;
                ctx->f[0] = mul_s(width, 0.5f);
                const float left = sub_s(256.0f, ctx->f[0]);
                ctx->f[20] = left;
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 8u);
                callAt(0x3124F4u); // memset(place, 0, 8)
                g.stf(sp + 4u, y);
                setReg(ctx, 2, 0x6A0000u);
                g.stf(sp, left);
                setReg(ctx, 6, colour);
                const uint32_t rgba = g.ld32(colour);
                setReg(ctx, 3, rgba);
                g.st32(sp + 0x10u, rgba);
                static const uint8_t kAlpha[7] = {0xAF, 0xC9, 0xE4, 0xFF, 0xE4, 0xC9, 0xAF};
                setReg(ctx, 2, kAlpha[row]);
                g.st8(sp + 0x13u, kAlpha[row]);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, sp + 4u);
                setReg(ctx, 6, sp + 0x40u);
                setReg(ctx, 7, sp + 0x44u);
                g.stf(sp + 0x40u, 1.0f);
                g.stf(sp + 0x44u, 1.0f);
                callAt(0x1B3680u); // DampFloats4(&x, &y, &sx, &sy)
                setReg(ctx, 4, sp + 0x30u);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 0x10u);
                callAt(0x3124F4u); // memset(box, 0, 16)
                ctx->f[1] = g.ldf(menu + 0x274u);
                setReg(ctx, 4, entry);
                ctx->f[2] = g.ldf(sp + 4u);
                setReg(ctx, 6, sp + 0x20u);
                setReg(ctx, 1, 0x44000000u);
                ctx->f[0] = 512.0f;
                setReg(ctx, 7, sp + 0x10u);
                g.stf(sp + 0x34u, ctx->f[2]);
                ctx->f[12] = ctx->f[1];
                g.stf(sp + 0x38u, 512.0f);
                g.stf(sp + 0x3Cu, ctx->f[1]);
                setReg(ctx, 5, g.ld32(menu + 0x27Cu + 4u * row));
                const uint64_t lo = g.ldu64(sp + 0x30u), hi = g.ldu64(sp + 0x38u);
                setReg64(ctx, 9, lo);
                setReg64(ctx, 10, hi);
                g.stu64(sp + 0x20u, lo);
                g.stu64(sp + 0x28u, hi);
                setReg(ctx, 8, 1u);
                callAt(0x2173B0u); // ApplyWithTag(entry, item, box, colour, 1, size)
                if (row == 3)
                {
                    const uint32_t a = g.ld32(menu + 0x2A4u);
                    setReg(ctx, 3, a);
                    ctx->f[1] = add_s(left, width);
                    g.stf(a + 4u, g.ldf(sp + 4u));
                    const uint32_t b = g.ld32(menu + 0x2A8u);
                    setReg(ctx, 2, b);
                    g.stf(b + 4u, g.ldf(sp + 4u));
                    const uint32_t a2 = g.ld32(menu + 0x2A4u);
                    setReg(ctx, 3, a2);
                    ctx->f[0] = sub_s(left, g.ldf(a2 + 8u));
                    g.stf(a2, ctx->f[0]);
                    const uint32_t b2 = g.ld32(menu + 0x2A8u);
                    setReg(ctx, 2, b2);
                    g.stf(b2, ctx->f[1]);
                }
            }
            ctx->f[0] = g.ldf(menu + 0x278u);
            setReg(ctx, 2, row + 1 < 7 ? 1u : 0u);
            y = add_s(y, ctx->f[0]);
            ctx->f[22] = y;
        }
    }
    else
    {
        showPart(g.ld32(menu + 0x2A4u), 0u, 6);
        showPart(g.ld32(menu + 0x2A8u), 0u, 6);
        const uint32_t place = 0x69DDF8u;
        setReg(ctx, 7, place);
        const uint64_t lo = g.ldu64(place), hi = g.ldu64(place + 8u);
        g.stu64(sp, lo);
        g.stu64(sp + 8u, hi);
        setReg(ctx, 3, g.ld32(menu + 0x44u));
        const uint32_t owner = g.ld32(menu + 0x44u);
        setReg64(ctx, 5, hi);
        setReg(ctx, 2, 0x6A0000u);
        setReg(ctx, 4, g.ld32(owner + 0x144u));
        const uint32_t entry = callAt(0x216EA0u); // GetCurrent702D34
        setReg(ctx, 16, entry);
        setReg(ctx, 7, sp + 0xCu);
        setReg(ctx, 4, sp);
        setReg(ctx, 5, sp + 4u);
        setReg(ctx, 6, sp + 8u);
        callAt(0x1B3680u); // DampFloats4
        setReg(ctx, 5, g.ld32(menu + 0x298u));
        setReg(ctx, 1, 0x41400000u);
        ctx->f[12] = 12.0f;
        setReg(ctx, 4, entry);
        setReg(ctx, 7, colour);
        setReg(ctx, 6, sp);
        setReg(ctx, 8, 1u);
        callAt(0x2173B0u); // ApplyWithTag(entry, empty text, place, colour, 1, 12)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x50u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001c1e30

// ===== 0x1C2180 HandleIconListInput_1C2180 (was 001c2180_HandleIconListInput_1C2180.cpp) =====
// 0x1C2180 HandleIconListInput(menu, step): input of an icon list menu (see ResetIconList 0x1C1BF8).
// - step 4 (up): when scrolled (+0x26C > 0) it scrolls back one (+0x264 = the node's previous, +0x8), redraws
//   (ScrollIcons_1C2490(menu, 0)), shows the up arrow +0x2B4 (method +0xF8 with 1), lets go of the holder at 0x6B4398
//   and sets +0x2BC = 1, +0x2C4 = 0, returning 1; at the top it lets go of 0x6B43B0, hides the up arrow, clears
//   +0x2BC/+0x2C4 and puts the arrow back at y +0x2D8.
// - step 5 (down): the same the other way (before the last item, count +0x270 - 1; next node +4; ScrollIcons(menu, 1);
//   down arrow +0x2B8; holder 0x6B4390; +0x2C0 / +0x2C8; y +0x2DC).
// - step 0 (pick): with items, tells the named part 0x69DE08 of the owner +0x44 (method +0xC8) the current item, sends
//   8 to +0x40 (method +0x50 with 1.0) and lets go of the holder at 0x6B43B8; with no items it lets go of 0x6B43C0.
// - step 8: nothing; any other step uses the menu's slot (UseSlot_1AE9B0(menu, step)).
// Letting go of a holder: unless it is the shared one at 0x701A70 or empty, NotifyAndRelease(&{holder, 0}).
#include "ps2x_decomp.h"
namespace fn_001c2180 {
PS2X_DECOMP(0x1C2180, HandleIconListInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const int64_t step = static_cast<int64_t>(reg64(ctx, 5)); // the switch tests the whole register
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u), sharedAt = 0x701A70u;

    // lets go of the holder at `at`; reg is the register the game loads it into (a0 or a1)
    const auto release = [&](uint32_t at, int reg) {
        const uint32_t holder = g.ld32(at);
        setReg(ctx, reg, holder);
        if (reg == 4)
            setReg(ctx, 2, g.ld32(sharedAt));
        else
            setReg(ctx, 3, g.ld32(sharedAt));
        if (holder == g.ld32(sharedAt))
            return false;
        setReg(ctx, 2, g.ld32(holder));
        if (g.ld32(holder) == 0)
            return false;
        g.st32(sp, holder);
        setReg(ctx, 4, sp);
        g.st32(sp + 4u, 0u);
        callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
        return true;
    };
    const auto showPart = [&](uint32_t partAt, uint32_t show) {
        const uint32_t part = g.ld32(partAt);
        setReg(ctx, 6, part);
        setReg(ctx, 5, show);
        const uint32_t vt = g.ld32(part + 0x258u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0xFCu));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
        callAt(g.ld32(vt + 0xFCu));
    };
    // one step up (dir 0) or down (dir 1)
    const auto scrollStep = [&](bool down) {
        const uint32_t scroll = g.ld32(menu + 0x26Cu);
        const bool can = down ? static_cast<int32_t>(scroll) < static_cast<int32_t>(g.ld32(menu + 0x270u) - 1u)
                              : static_cast<int32_t>(scroll) > 0;
        setReg(ctx, down ? 3 : 2, scroll);
        setReg(ctx, 2, down ? scroll + 1u : scroll - 1u);
        const uint32_t arrowAt = menu + (down ? 0x2B8u : 0x2B4u);
        const uint32_t onAt = menu + (down ? 0x2C0u : 0x2BCu), offAt = menu + (down ? 0x2C8u : 0x2C4u);
        if (can)
        {
            const uint32_t first = g.ld32(menu + 0x264u);
            setReg(ctx, 3, first);
            g.st32(menu + 0x26Cu, down ? scroll + 1u : scroll - 1u);
            setReg(ctx, 4, menu);
            setReg(ctx, 5, down ? 1u : 0u);
            const uint32_t next = g.ld32(first + (down ? 4u : 8u));
            setReg(ctx, 2, next);
            g.st32(menu + 0x264u, next);
            callAt(0x1C2490u); // ScrollIcons_1C2490(menu, down)
            showPart(arrowAt, 1u);
            setReg(ctx, 3, 0x700000u);
            release(down ? 0x6B4390u : 0x6B4398u, 4);
            setReg(ctx, 2, 1u);
            g.st32(offAt, 0u);
            g.st32(onAt, 1u);
            return;
        }
        setReg(ctx, 4, 0x700000u);
        release(0x6B43B0u, 5);
        showPart(arrowAt, 0u);
        ctx->f[0] = g.ldf(menu + (down ? 0x2DCu : 0x2D8u));
        const uint32_t arrow = g.ld32(arrowAt);
        setReg(ctx, 2, arrow);
        g.st32(onAt, 0u);
        g.st32(offAt, 0u);
        g.stf(arrow + 4u, ctx->f[0]);
    };

    if (step == 4)
        scrollStep(false);
    else if (step == 5)
        scrollStep(true);
    else if (step == 0)
    {
        setReg(ctx, 2, g.ld32(menu + 0x270u));
        setReg(ctx, 5, 0x6A0000u);
        if (g.ld32(menu + 0x270u) != 0)
        {
            setReg(ctx, 4, g.ld32(menu + 0x44u));
            setReg(ctx, 5, 0x69DE08u);
            const uint32_t part = callAt(0x1B2650u); // SendToNamed_1B2650(owner, 0x69DE08)
            const uint32_t vt = g.ld32(part + 0x258u);
            setReg(ctx, 6, vt);
            const uint32_t first = g.ld32(menu + 0x264u);
            setReg(ctx, 5, g.ld32(first));
            setReg(ctx, 3, g.ld32(vt + 0xCCu));
            setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xC8u))));
            callAt(g.ld32(vt + 0xCCu)); // the part's method +0xC8 (current item)
            const uint32_t target = g.ld32(menu + 0x40u);
            setReg(ctx, 6, target);
            setReg(ctx, 5, 8u);
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[12] = 1.0f;
            const uint32_t tvt = g.ld32(target + 0x258u);
            setReg(ctx, 2, tvt);
            setReg(ctx, 3, g.ld32(tvt + 0x54u));
            setReg(ctx, 4, target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(tvt + 0x50u))));
            callAt(g.ld32(tvt + 0x54u)); // +0x40's method +0x50 (8, 1.0)
            setReg(ctx, 3, 0x700000u);
            release(0x6B43B8u, 4);
        }
        else
        {
            setReg(ctx, 2, 0x6B0000u);
            setReg(ctx, 4, 0x700000u);
            release(0x6B43C0u, 5);
        }
    }
    else
    {
        setReg64(ctx, 2, static_cast<uint64_t>(step) ^ 8u);
        if (step != 8)
        {
            setReg(ctx, 4, menu);
            callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        }
    }

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001c2180

// ===== 0x1C2490 ScrollIcons_1C2490 (was 001c2490_ScrollIcons_1C2490.cpp) =====
// 0x1C2490 ScrollIcons_1C2490(obj, forward): scrolls the seven icons at +0x27C by one. Forward moves them down and
// fills the last one with the icon of list entry +0x26C + 3 (when below the count +0x270, else 0); backward moves
// them up and fills the first with entry +0x26C - 3 (when not negative, else 0). An entry's icon: walk the list
// at *(+0x260)+4 to that index, take its id (a missing entry reads word 0) and, when non-zero, look it up in the
// table at 0x338B2C (0x1902E0), read its icon 0x1F3648(+0x4C, 0) and release it (0x190318).
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c2490 {
PS2X_DECOMP(0x1C2490, ScrollIcons_1C2490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), forward = arg(ctx, 1);
    Frame f(ctx, 0x90);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(0x80u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0x88u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    const uint32_t icons = obj + 0x27Cu;
    auto iconOf = [&](int32_t index) -> uint32_t
    {
        uint32_t node = g.ld32(g.ld32(obj + 0x260u) + 4u);
        for (int32_t n = 0; node != 0 && n != index; ++n)
            node = g.ld32(node + 4u);
        const uint32_t id = g.ld32(node); // with no such entry this reads word 0, as the game does
        if (id == 0)
            return 0;
        const uint32_t entry = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu), id});
        const uint32_t icon = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(entry + 0x4Cu), 0});
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu), id});
        return icon;
    };
    if (forward != 0)
    {
        for (uint32_t i = 0; i < 6; ++i)
            g.st32(icons + i * 4u, g.ld32(icons + i * 4u + 4u));
        const int32_t index = static_cast<int32_t>(g.ld32(obj + 0x26Cu)) + 3;
        if (index < static_cast<int32_t>(g.ld32(obj + 0x270u)))
            g.st32(icons + 0x18u, iconOf(index));
        else
            g.st32(icons + 0x18u, 0);
        setReg(ctx, 2, 6); // v0 keeps the loop's last constant
    }
    else
    {
        for (uint32_t i = 6; i > 0; --i)
            g.st32(icons + i * 4u, g.ld32(icons + i * 4u - 4u));
        const uint32_t first = g.ld32(obj + 0x26Cu);
        const int32_t index = static_cast<int32_t>(first) - 3;
        if (index < 0)
        {
            g.st32(icons, 0);
            setReg(ctx, 2, first);
        }
        else
        {
            g.st32(icons, iconOf(index));
            setReg(ctx, 2, icons);
        }
    }
    retVoid(ctx);
}
} // namespace fn_001c2490

// ===== 0x1C2698 Dtor_69DE18 (was 001c2698_Dtor_69DE18.cpp) =====
// 0x1C2698 Dtor_69DE18(obj, flags): destructor of the class with vtable 0x69DE18 (at +0x258): puts it back, then the
// base destructor 0x1AEEA0(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001c2698 {
PS2X_DECOMP(0x1C2698, Dtor_69DE18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x69DE18u);
    setReg(ctx, 3, obj);
    st32(rdram, obj + 0x258u, 0x69DE18u);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
} // namespace fn_001c2698

// ===== 0x1C26C0 SyncParts_1C26C0 (was 001c26c0_SyncParts_1C26C0.cpp) =====
// 0x1C26C0 SyncParts_1C26C0(obj): +0x20 = 0; +0x268 = the first word of the part at +0x264 (0 without one); the
// floats at +0x2D8 / +0x2DC go to +4 of the objects at +0x2B4 / +0x2B8. v0 is left as the +0x2B8 object.
#include "ps2x_decomp.h"
namespace fn_001c26c0 {
PS2X_DECOMP(0x1C26C0, SyncParts_1C26C0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t part = g.ld32(obj + 0x264u);
    g.st32(obj + 0x20u, 0);
    if (part != 0)
        g.st32(obj + 0x268u, g.ld32(part));
    else
        g.st32(obj + 0x268u, 0);
    const uint32_t first = g.ld32(obj + 0x2B4u);
    ctx->f[0] = g.ldf(obj + 0x2D8u);
    g.stf(first + 4u, ctx->f[0]);
    ctx->f[1] = g.ldf(obj + 0x2DCu);
    const uint32_t second = g.ld32(obj + 0x2B8u);
    g.stf(second + 4u, ctx->f[1]);
    ret(ctx, second);
}
} // namespace fn_001c26c0

// ===== 0x1C26F8 StepSlidePair_1C26F8 (was 001c26f8_StepSlidePair_1C26F8.cpp) =====
// 0x1C26F8 StepSlidePair(menu, step): steps a menu's two sliding parts. After the children (ForEachChild24_1AEFE0
// with menu, step) each part that is still moving (+0x2BC / +0x2C0) is stepped toward its target (StepClampLerp
// 0x1B4078: values +0x2C4 / +0x2C8, positions +0x2D0 / +0x2D4; f12 the step's +4, f13 0.33, f14 +0x2CC, f15 the
// part's base +0x2D8 / +0x2DC minus / plus 10, f16 the base), keeps moving while it answers non-zero, and its
// position goes to its sprite (+0x2B4 / +0x2B8, +4). Returns the last part's moving flag (0 when it was still).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c26f8 {
PS2X_DECOMP(0x1C26F8, StepSlidePair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    callAt(0x1AEFE0u); // ForEachChild24_1AEFE0 (menu, step)
    uint32_t moving = 0;
    // part k: flag +0x2BC / +0x2C0, value +0x2C4 / +0x2C8, position +0x2D0 / +0x2D4, base +0x2D8 / +0x2DC, sprite +0x2B4 / +0x2B8
    for (uint32_t k = 0; k < 2u; ++k)
    {
        moving = g.ld32(menu + 0x2BCu + 4u * k);
        if (moving == 0)
            continue;
        const float base = g.ldf(menu + 0x2D8u + 4u * k);
        ctx->f[0] = 10.0f;
        ctx->f[16] = base;
        ctx->f[12] = g.ldf(step + 4u);
        // PS2RECOMP-QUIRK: sub.s / add.s with host float rules
        ctx->f[15] = k == 0 ? sub_s(base, 10.0f) : add_s(base, 10.0f);
        ctx->f[13] = std::bit_cast<float>(0x3EA8F5C3u);
        ctx->f[14] = g.ldf(menu + 0x2CCu);
        setReg(ctx, 4, menu + 0x2C4u + 4u * k);
        setReg(ctx, 5, menu + 0x2D0u + 4u * k);
        moving = callAt(0x1B4078u) != 0 ? 1u : 0u; // StepClampLerp
        ctx->f[0] = g.ldf(menu + 0x2D0u + 4u * k);
        g.st32(menu + 0x2BCu + 4u * k, moving);
        g.stf(g.ld32(menu + 0x2B4u + 4u * k) + 4u, ctx->f[0]);
    }
    return finish(moving);
}
} // namespace fn_001c26f8

// ===== 0x1C27C8 Lookup_1C27C8 (was 001c27c8_Lookup_1C27C8.cpp) =====
// 0x1C27C8 Lookup_1C27C8(a0, key): 0 for no key; otherwise r = 0x1F3648(0x1902E0(*0x338B2C)+0x4C, 0), then
// 0x190318(*0x338B2C, key), and returns r.
#include "ps2x_decomp.h"
namespace fn_001c27c8 {
PS2X_DECOMP(0x1C27C8, Lookup_1C27C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t owner = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu)});
    const uint32_t r = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(owner + 0x4Cu), 0});
    call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu), key});
    ret(ctx, r);
}
} // namespace fn_001c27c8

// ===== 0x1C2830 ConstructGaugeMenu_1C2830 (was 001c2830_ConstructGaugeMenu_1C2830.cpp) =====
// 0x1C2830 ConstructGaugeMenu(obj, reader): constructor of a menu object with three coloured entries. After the base
// constructor (0x1AE5A0) it sets the vtable +0x258 = 0x69E0F8, +0x824 = 3.0303030, clears its fields, the 0x28 bytes
// at +0x828 and the 8 at +0x80C (memset 0x3124F4). From the reader it copies the texts 0x69DFC0 / D0 into +0x260 /
// +0x264 (DuplicateString 0x206D58) and takes the ids of 0x69DFE0 / F0 / 0x69E000 into +0x80C..+0x814 (IdHash 0x197100
// with -1), each left as it is when empty and read into a cleared 0x80-byte buffer (ReadQuotedText 0x197CB0); eight
// floats 0x69E010.. go into +0x26C..+0x288 (ReadQuotedFloat_197BA0). The three 12-byte entries at +0x850 are cleared,
// their +8 words set to 1, then each gets a copy of the text keyed by [0x339808 + 4i] and a colour keyed by
// [0x339818 + 4i] (ReadQuotedNumber 0x197DC8, -1 when missing) as four bytes at +8, high byte first. Returns obj.
#include "ps2x_decomp.h"
namespace fn_001c2830 {
PS2X_DECOMP(0x1C2830, ConstructGaugeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{17, 0x110}, {18, 0x100}, {16, 0x120}, {19, 0xF0}, {20, 0xE0},
                              {21, 0xD0},  {22, 0xC0},  {23, 0xB0},  {30, 0xA0}, {31, 0x90}};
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
    // the text under key in the cleared buffer: true when it is not empty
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

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    for (uint32_t off = 0x260u; off <= 0x28Cu; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x814u, 0x818u, 0x81Cu, 0x820u, 0x874u, 0x878u})
        g.st32(obj + off, 0u);
    g.st32(obj + 0x258u, 0x69E0F8u);
    ctx->f[0] = std::bit_cast<float>(0x4041F07Cu);
    g.stf(obj + 0x824u, ctx->f[0]);
    args({obj + 0x828u, 0u, 0x28u});
    callAt(kMemset);
    args({obj + 0x80Cu, 0u, 8u});
    callAt(kMemset);
    copyText(0x69DFC0u, obj + 0x260u);
    copyText(0x69DFD0u, obj + 0x264u);
    readId(0x69DFE0u, obj + 0x80Cu);
    readId(0x69DFF0u, obj + 0x810u);
    readId(0x69E000u, obj + 0x814u);
    const uint32_t floats[8][2] = {{0x69E010u, 0x26Cu}, {0x69E020u, 0x284u}, {0x69E028u, 0x270u}, {0x69E038u, 0x274u},
                                   {0x69E048u, 0x278u}, {0x69E058u, 0x27Cu}, {0x69E068u, 0x280u}, {0x69E078u, 0x288u}};
    for (const auto &fl : floats)
    {
        args({reader, fl[0], obj + fl[1]});
        callAt(0x197BA0u); // ReadQuotedFloat_197BA0
    }
    args({obj + 0x850u, 0u, 0x24u});
    callAt(kMemset);
    g.st32(sp + 0x84u, sp + 0x80u);
    for (uint32_t off : {0x86Cu, 0x860u, 0x854u})
        g.st32(obj + off, 1u);
    for (uint32_t i = 0; i < 3u; ++i)
    {
        const uint32_t entry = obj + 0x850u + 0xCu * i;
        copyText(g.ld32(0x339808u + 4u * i), entry);
        g.st32(sp + 0x80u, ~0u);
        args({reader, g.ld32(0x339818u + 4u * i), sp + 0x80u});
        callAt(0x197DC8u); // ReadQuotedNumber
        const uint32_t colour = g.ld32(sp + 0x80u);
        g.st8(entry + 8u, static_cast<uint8_t>(colour >> 24));
        g.st8(entry + 9u, static_cast<uint8_t>(colour >> 16));
        g.st8(entry + 10u, static_cast<uint8_t>(colour >> 8));
        g.st8(entry + 11u, static_cast<uint8_t>(colour));
    }
    return finish(obj);
}
} // namespace fn_001c2830

// ===== 0x1C2C08 OpenStatMenu_1C2C08 (was 001c2c08_OpenStatMenu_1C2C08.cpp) =====
// 0x1C2C08 OpenStatMenu(menu): sets up a stats menu as it opens. Clears 0x28 bytes at +0x828 and +0x28C, finds the
// resource named +0x264 into +0x268 (FindResource_1B44D0) and sends the three texts +0x80C..+0x814 to the block +0x44
// (SendTo_1B25F0) into +0x818..+0x820, copying the first two answers' +4 floats to +0x834 / +0x848. Stat 9 goes up by
// 1.0 (GetFloat6BF9A0 0x17E428, SetFloat6BF9A0 0x17E440), the percentages are updated (0x180158), the options set up
// (InitOptions_1C3228) and value 1 set (SetValue_181060). Then the first of stats 10..12 above zero picks the colour
// i (Call1807D8On6BFA38 0x180DF8 with the pair at +0x850 + 12*i, SetColor_1C3798(menu, i)), or colour 0 when none is.
// Last +0x878 = 0 and +0x874 = 1; returns 1.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c2c08 {
PS2X_DECOMP(0x1C2C08, OpenStatMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto with = [&](uint32_t fn, uint32_t a0, uint32_t a1) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        return callAt(fn);
    };
    setReg(ctx, 16, menu);
    setReg(ctx, 18, 0u);
    setReg(ctx, 17, 0u);

    setReg(ctx, 6, 0x28u);
    with(0x3124F4u, menu + 0x828u, 0u); // memset(menu + 0x828, 0, 0x28)
    setReg(ctx, 4, menu);
    callAt(0x1AEF80u); // UpdateFlag14From17E428
    g.st32(menu + 0x28Cu, 0u);
    setReg(ctx, 4, g.ld32(menu + 0x264u));
    g.st32(menu + 0x268u, callAt(0x1B44D0u)); // FindResource_1B44D0
    g.st32(menu + 0x818u, with(0x1B25F0u, g.ld32(menu + 0x44u), g.ld32(menu + 0x80Cu))); // SendTo_1B25F0
    g.st32(menu + 0x81Cu, with(0x1B25F0u, g.ld32(menu + 0x44u), g.ld32(menu + 0x810u)));
    g.st32(menu + 0x820u, with(0x1B25F0u, g.ld32(menu + 0x44u), g.ld32(menu + 0x814u)));
    const uint32_t first = g.ld32(menu + 0x818u), second = g.ld32(menu + 0x81Cu);
    setReg(ctx, 2, first);
    setReg(ctx, 3, second);
    ctx->f[0] = g.ldf(first + 4u);
    g.stf(menu + 0x834u, ctx->f[0]);
    ctx->f[1] = g.ldf(second + 4u);
    g.stf(menu + 0x848u, ctx->f[1]);
    setReg(ctx, 4, 9u);
    callAt(0x17E428u); // GetFloat6BF9A0 (9)
    ctx->f[12] = add_s(ctx->f[0], 1.0f);
    setReg(ctx, 4, 9u);
    callAt(0x17E440u); // SetFloat6BF9A0 (9, stat + 1)
    callAt(0x180158u); // UpdateStatPercentages_180158
    setReg(ctx, 4, menu);
    callAt(0x1C3228u); // InitOptions_1C3228
    const uint32_t stats = frame.at(0u);
    setReg(ctx, 6, 0xCu);
    with(0x3124F4u, stats, 0u); // memset(stats, 0, 12)
    for (uint32_t i = 0; i < 3u; ++i)
    {
        setReg(ctx, 4, 0xAu + i);
        callAt(0x17E428u); // GetFloat6BF9A0 (10 + i)
        g.stf(stats + 4u * i, ctx->f[0]);
    }
    setReg(ctx, 4, 1u);
    callAt(0x181060u); // SetValue_181060

    ctx->f[1] = 0.0f;
    uint32_t colour = 0;
    bool found = false;
    for (; colour < 3u; ++colour)
    {
        setReg(ctx, 17, colour);
        ctx->f[0] = g.ldf(stats + 4u * colour);
        if (lt_s(0.0f, ctx->f[0]))
        {
            found = true;
            break;
        }
    }
    if (found)
    {
        setReg(ctx, 18, 1u);
        with(0x180DF8u, g.ld32(menu + 0x850u + 0xCu * colour), g.ld32(menu + 0x854u + 0xCu * colour)); // Call1807D8On6BFA38
        with(0x1C3798u, menu, colour); // SetColor_1C3798
    }
    else
    {
        setReg(ctx, 17, 3u);
        with(0x180DF8u, g.ld32(menu + 0x850u), g.ld32(menu + 0x854u));
        with(0x1C3798u, menu, 0u);
    }
    g.st32(menu + 0x878u, 0u);
    g.st32(menu + 0x874u, 1u);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, 1u);
}
} // namespace fn_001c2c08

// ===== 0x1C2D98 DrawStatList_1C2D98 (was 001c2d98_DrawStatList_1C2D98.cpp) =====
// 0x1C2D98 DrawStatList(menu, view): draws the rows of a stat list, from row +0x28C down from y = menu+4 while y is
// at most 250 and rows remain (27 at most). Each row is 0x34 bytes from +0x294 (its kind) with the text name at
// +0x29C and the second name at +0x2A0. A kind 0 row draws its text at x +0x270 (width +0x274, size +0x26C) and its
// second text at +0x278 (width +0x27C) with ApplyWithTag mode 2; a kind 1 row with an icon (+0x2C0) draws the icon
// quad (texture +0x268, at x +0x270, size +0x280, uv from the table at 0x69E1A0 + 8 * row, through the quad
// +0x150) and its text after the icon (x + size + 3, y + +0x288). Both kinds move y down by +0x284; other rows are
// skipped. Texts go through the current entry for owner+0x144 (GetCurrent702D34) and nothing is drawn without one.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c2d98 {
PS2X_DECOMP(0x1C2D98, DrawStatList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0xC0}, {17, 0xB0}, {21, 0x70}, {18, 0xA0}, {19, 0x90}, {20, 0x80}, {22, 0x60}, {23, 0x50}, {30, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    g.stf(frame.at(0xD8u), ctx->f[21]);
    g.stf(frame.at(0xD0u), ctx->f[20]);
    setReg(ctx, 16, view);
    setReg(ctx, 17, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t sp = frame.at(0u), place = sp + 0x10u, box = sp + 0x20u;
    const uint32_t font = menu + 0x250u, quad = menu + 0x150u;

    // the 16-byte box at sp+0x20 copied to sp+0x10 through two 64-bit registers (r1st, r2nd)
    const auto copyBox = [&](int r1st, int r2nd) {
        const uint64_t lo = g.ldu64(box), hi = g.ldu64(box + 8u);
        setReg64(ctx, r1st, lo);
        setReg64(ctx, r2nd, hi);
        g.stu64(place, lo);
        g.stu64(place + 8u, hi);
    };
    const auto clearBox = [&]() {
        setReg(ctx, 4, box);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x10u);
        callAt(0x3124F4u); // memset(box, 0, 16)
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    const uint32_t owner = g.ld32(menu + 0x44u);
    setReg(ctx, 2, owner);
    ctx->f[1] = g.ldf(view + 0x80u);
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[0] = 1.0f;
    setReg(ctx, 4, g.ld32(owner + 0x144u));
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[21] = scale;
    float y = g.ldf(menu + 4u);
    ctx->f[20] = y;
    const uint32_t entry = callAt(0x216EA0u); // GetCurrent702D34
    setReg(ctx, 21, entry);
    const auto body = [&]() {
        if (entry == 0)
            return;
        uint32_t row = g.ld32(menu + 0x28Cu);
        setReg(ctx, 18, row);
        setReg(ctx, 2, static_cast<int32_t>(row) < 27 ? 1u : 0u);
        if (static_cast<int32_t>(row) >= 27)
            return;
        setReg(ctx, 1, 0x437A0000u);
        ctx->f[0] = 250.0f;
        if (lt_s(250.0f, y))
            return;
        uint32_t uv = (row << 3) - 0x64u + 0x69E208u;
        setReg(ctx, 2, 0x69E208u);
        setReg(ctx, 3, (row << 3) - 0x64u);
        setReg(ctx, 20, uv);
        setReg(ctx, 30, place);
        setReg(ctx, 23, menu + 0x29Cu);
        setReg(ctx, 19, font);
        setReg(ctx, 22, quad);
        for (;;)
        {
            setReg(ctx, 2, 0x34u);
            const uint32_t off = mult(row, 0x34u);
            setReg(ctx, 16, off);
            const uint32_t kind = g.ld32(menu + off + 0x294u);
            setReg(ctx, 3, kind);
            setReg(ctx, 2, 1u);
            bool drawn = false;
            if (kind == 0)
            {
                clearBox();
                ctx->f[0] = g.ldf(menu + 0x270u);
                setReg(ctx, 2, menu + 0x29Cu + off);
                ctx->f[1] = g.ldf(menu + 0x274u);
                setReg(ctx, 4, entry);
                ctx->f[2] = g.ldf(menu + 0x26Cu);
                setReg(ctx, 6, place);
                g.stf(box, ctx->f[0]);
                setReg(ctx, 7, font);
                g.stf(box + 8u, ctx->f[1]);
                ctx->f[12] = ctx->f[2];
                setReg(ctx, 5, g.ld32(menu + 0x29Cu + off));
                g.stf(box + 4u, y);
                g.stf(box + 0xCu, ctx->f[2]);
                copyBox(2, 3);
                setReg(ctx, 8, 0u);
                callAt(0x2173B0u); // ApplyWithTag(entry, text, place, font, 0, size)
                ctx->f[0] = g.ldf(menu + 0x278u);
                setReg(ctx, 5, off + menu + 0x2A0u);
                ctx->f[1] = g.ldf(menu + 0x27Cu);
                ctx->f[12] = g.ldf(menu + 0x26Cu);
                setReg(ctx, 4, entry);
                g.stf(place, ctx->f[0]);
                setReg(ctx, 6, place);
                g.stf(place + 8u, ctx->f[1]);
                setReg(ctx, 7, font);
                setReg(ctx, 8, 2u);
                ++row;
                setReg(ctx, 18, row);
                callAt(0x2173B0u); // ApplyWithTag(entry, &second, place, font, 2, size)
                drawn = true;
            }
            else if (kind == 1 && g.ld32(menu + off + 0x2C0u) != 0)
            {
                setReg(ctx, 2, menu + off);
                setReg(ctx, 3, g.ld32(menu + off + 0x2C0u));
                setReg(ctx, 4, g.ld32(menu + 0x268u));
                callAt(0x1B4010u); // Submit_1B4010(icon texture)
                setReg(ctx, 2, 0x730FC8u);
                ctx->f[14] = g.ldf(menu + 0x280u);
                setReg(ctx, 1, 0x3F000000u);
                ctx->f[1] = 0.125f;
                ctx->f[0] = 0.5f;
                ctx->f[13] = y;
                ctx->f[16] = g.ldf(0x730FC8u + 0x18u);
                ctx->f[17] = scale;
                ctx->f[12] = g.ldf(menu + 0x270u);
                ctx->f[15] = ctx->f[14];
                ctx->f[18] = g.ldf(uv - 4u);
                setReg(ctx, 6, 0u);
                ctx->f[19] = g.ldf(uv);
                setReg(ctx, 4, quad);
                g.stf(sp, 0.125f);
                setReg(ctx, 5, font);
                g.stf(sp + 8u, 0.5f);
                callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, font, 0)
                setReg(ctx, 4, quad);
                setReg(ctx, 5, 4u);
                callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
                clearBox();
                ctx->f[2] = g.ldf(menu + 0x280u);
                setReg(ctx, 2, menu + 0x29Cu + off);
                ctx->f[1] = g.ldf(menu + 0x270u);
                setReg(ctx, 4, entry);
                ctx->f[0] = g.ldf(menu + 0x288u);
                setReg(ctx, 6, place);
                ctx->f[1] = add_s(ctx->f[1], ctx->f[2]);
                setReg(ctx, 1, 0x40400000u);
                ctx->f[3] = 3.0f;
                ctx->f[0] = add_s(y, ctx->f[0]);
                ctx->f[4] = g.ldf(menu + 0x26Cu);
                ctx->f[2] = g.ldf(menu + 0x274u);
                setReg(ctx, 7, font);
                ctx->f[1] = add_s(ctx->f[1], 3.0f);
                setReg(ctx, 5, g.ld32(menu + 0x29Cu + off));
                g.stf(box + 4u, ctx->f[0]);
                ctx->f[12] = ctx->f[4];
                g.stf(box + 8u, ctx->f[2]);
                setReg(ctx, 8, 0u);
                g.stf(box, ctx->f[1]);
                g.stf(box + 0xCu, ctx->f[4]);
                copyBox(3, 9);
                ++row;
                setReg(ctx, 18, row);
                callAt(0x2173B0u); // ApplyWithTag(entry, text, place, font, 0, size)
                drawn = true;
            }
            else
            {
                ++row;
                setReg(ctx, 18, row);
            }
            if (drawn)
            {
                ctx->f[0] = g.ldf(menu + 0x284u);
                y = add_s(y, ctx->f[0]);
                ctx->f[20] = y;
            }
            setReg(ctx, 2, static_cast<int32_t>(row) < 27 ? 1u : 0u);
            uv += 8u;
            setReg(ctx, 20, uv);
            if (static_cast<int32_t>(row) >= 27)
                return;
            setReg(ctx, 1, 0x437A0000u);
            ctx->f[0] = 250.0f;
            setReg(ctx, 2, 0x34u); // the branch's delay slot runs on the way out too
            if (lt_s(250.0f, y))
                return;
        }
    };
    body();

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[21] = g.ldf(frame.at(0xD8u));
    ctx->f[20] = g.ldf(frame.at(0xD0u));
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001c2d98

// ===== 0x1C3080 StepStatBars_1C3080 (was 001c3080_StepStatBars_1C3080.cpp) =====
// 0x1C3080 StepStatBars(menu, args): steps a stats menu's two bars. After ForEachChild24_1AEFE0 a running timer
// +0x874 adds args+4 to +0x878 and stops at 3.0. Each running bar (+0x828 / +0x83C) steps toward its target
// (StepClampLerp 0x1B4078 on +0x82C/+0x830 or +0x840/+0x844 with args+4, 0.33, +0x824 and its limits) and its text
// (+0x818 / +0x81C) gets the new value at +4. The first text is told (vtable +0x258 slot +0xF8) 1 when +0x28C is set,
// else 0 with its bar reset to +0x834; the second is told 1 when the sum reaches 250 (SumAtLeast250 0x1C38A8 with
// +0x28C + 1), else 0 with its bar reset to +0x848.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c3080 {
PS2X_DECOMP(0x1C3080, StepStatBars, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto tell = [&](uint32_t text, uint32_t value) {
        setReg(ctx, 6, text);
        setReg(ctx, 5, value);
        const uint32_t vt = g.ld32(text + 0x258u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0xFCu));
        setReg(ctx, 4, text + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
        callAt(g.ld32(vt + 0xFCu));
    };
    setReg(ctx, 16, menu);
    setReg(ctx, 17, args);

    callAt(0x1AEFE0u); // ForEachChild24_1AEFE0 (menu, args)
    if (g.ld32(menu + 0x874u) != 0)
    {
        ctx->f[2] = 3.0f;
        ctx->f[1] = g.ldf(args + 4u);
        ctx->f[0] = add_s(g.ldf(menu + 0x878u), ctx->f[1]);
        g.stf(menu + 0x878u, ctx->f[0]);
        if (le_s(3.0f, ctx->f[0]))
            g.st32(menu + 0x874u, 0u);
    }
    // bar: running flag, the lerp state, its limits, its text
    const auto bar = [&](uint32_t flag, uint32_t lo, uint32_t hi, uint32_t textField) {
        setReg(ctx, 4, menu + flag + 4u);
        setReg(ctx, 2, g.ld32(menu + flag));
        if (g.ld32(menu + flag) == 0)
            return;
        ctx->f[12] = g.ldf(args + 4u);
        ctx->f[13] = 0.33f;
        setReg(ctx, 5, menu + flag + 8u);
        ctx->f[14] = g.ldf(menu + 0x824u);
        ctx->f[15] = g.ldf(menu + hi);
        ctx->f[16] = g.ldf(menu + lo);
        const uint32_t running = callAt(0x1B4078u) != 0 ? 1u : 0u; // StepClampLerp
        setReg(ctx, 2, running);
        const uint32_t text = g.ld32(menu + textField);
        setReg(ctx, 3, text);
        ctx->f[0] = g.ldf(menu + flag + 8u);
        g.st32(menu + flag, running);
        g.stf(text + 4u, ctx->f[0]);
    };
    bar(0x828u, 0x834u, 0x838u, 0x818u);
    bar(0x83Cu, 0x848u, 0x84Cu, 0x81Cu);

    setReg(ctx, 2, g.ld32(menu + 0x28Cu));
    if (g.ld32(menu + 0x28Cu) != 0)
        tell(g.ld32(menu + 0x818u), 1u);
    else
    {
        tell(g.ld32(menu + 0x818u), 0u);
        const uint32_t text = g.ld32(menu + 0x818u);
        setReg(ctx, 2, text);
        ctx->f[0] = g.ldf(menu + 0x834u);
        g.st32(menu + 0x828u, 0u);
        g.st32(menu + 0x82Cu, 0u);
        g.stf(text + 4u, ctx->f[0]);
    }
    setReg(ctx, 4, menu);
    setReg(ctx, 5, g.ld32(menu + 0x28Cu) + 1u);
    const uint32_t full = callAt(0x1C38A8u); // SumAtLeast250
    if (full != 0)
        tell(g.ld32(menu + 0x81Cu), 1u);
    else
    {
        tell(g.ld32(menu + 0x81Cu), 0u);
        ctx->f[0] = g.ldf(menu + 0x848u);
        const uint32_t text = g.ld32(menu + 0x81Cu);
        setReg(ctx, 2, text);
        g.st32(menu + 0x83Cu, 0u);
        g.st32(menu + 0x840u, 0u);
        g.stf(text + 4u, ctx->f[0]);
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001c3080

// ===== 0x1C3228 InitOptions_1C3228 (was 001c3228_InitOptions_1C3228.cpp) =====
// 0x1C3228 InitOptions_1C3228(menu): sets up its 27 option rows (0x34 bytes from +0x290: +0 float, +4 hidden,
// +8 type, +0x30 shown). Rows 0-9 and 10-12 take the default value +0x26C, 0x1C3838(menu, i) and their values
// 0x1C33D0(menu, i, type) with f12 = 0x17E428(i) (i + 3 for rows 10-12); types 0 (2 for rows 7 and 8; row 6 sets
// 3) and 1. Rows 13-26 are hidden type 4 and only shown when 0x180720(i - 13) has them: 0x1C3838(menu, i) and
// value +0x280; else their value and shown word are cleared.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
namespace fn_001c3228 {
PS2X_DECOMP(0x1C3228, InitOptions_1C3228, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    for (int32_t i = 0; i < 27; ++i)
    {
        const uint32_t off = static_cast<uint32_t>(i) * 0x34u;
        const uint32_t row = menu + 0x298u + off; // the type word; value at -8, hidden at -4, shown at +0x28
        const uint32_t idx = static_cast<uint32_t>(i);
        if (i < 13)
        {
            if (i >= 10)
                g.st32(row, 1);
            g.st32(row - 4u, 0);
            const float def = g.ldf(menu + 0x26Cu);
            g.st32(row + 0x28u, 1);
            g.stf(row - 8u, def);
            ctx->f[0] = def;
            call(rdram, ctx, runtime, 0x1C3838u, {menu, idx});
            call(rdram, ctx, runtime, 0x17E428u, {i < 10 ? idx : idx + 3u});
            if (i < 10)
            {
                if (i == 7 || i == 8)
                    g.st32(row, 2);
                else if (i == 6)
                    g.st32(menu + 0x3D0u, 3);
                else
                    g.st32(row, 0);
                setReg(ctx, 3, menu + 0x298u);
            }
            ctx->f[12] = ctx->f[0];
            call(rdram, ctx, runtime, 0x1C33D0u, {menu, idx, g.ld32(row)});
            continue;
        }
        g.st32(row - 4u, 1);
        g.st32(row, 4);
        setReg(ctx, 5, idx);
        if (call(rdram, ctx, runtime, 0x180720u, {idx - 13u}) == 0)
        {
            g.st32(menu + 0x2C0u + off, 0);
            g.st32(menu + 0x290u + off, 0);
        }
        else
        {
            g.st32(row + 0x28u, 1);
            call(rdram, ctx, runtime, 0x1C3838u, {menu, idx});
            ctx->f[0] = g.ldf(menu + 0x280u);
            g.stf(row - 8u, ctx->f[0]);
        }
    }
    ret(ctx, 0);
}
} // namespace fn_001c3228

// ===== 0x1C33D0 FormatReading_1C33D0 (was 001c33d0_FormatReading_1C33D0.cpp) =====
// 0x1C33D0 FormatReading_1C33D0(obj, line, kind, value): writes line `line` (0x34-byte wide strings from +0x2A0)
// with 0x314E00(text, format, ...): kind 0 "%.0f" and kind 1 "%.0f%" of 0x1F8150(value), kind 2 a time
// "%d:%.2d:%.2d" (hours, minutes and seconds of value seconds, each 0x26C4A8 rounded and truncated), kind 3
// "%.2f Km" of 0x1F8150(value / 1000); kind 4 and up leave it. The formats are at 0x69E090 .. 0x69E0D0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The switch jumps through the table at 0x69E0E0; a0 still holds the case's address at the first call.
// Formats one converted value (0x1F8150's full 64-bit result goes on as the third argument).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c33d0 {
PS2X_DECOMP(0x1C33D0, FormatReading_1C33D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), line = arg(ctx, 1), kind = arg(ctx, 2);
    const float value = ctx->f[12];
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), q[6]);
        g.st64(f.at(0x18u), q[7]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
        g.stf(f.at(0x58u), ctx->f[21]);
        g.stf(f.at(0x50u), ctx->f[20]);
    }
    if (kind >= 5)
    {
        setReg(ctx, 2, 0); // v0 keeps the failed "kind < 5" test
        retVoid(ctx);
        return;
    }
    const uint32_t caseAddr = g.ld32(0x69E0E0u + kind * 4u);
    const uint32_t text = obj + line * 0x34u + 0x2A0u;
    auto formatValue = [&](uint32_t format, float v)
    {
        ctx->f[12] = v;
        call(rdram, ctx, runtime, 0x1F8150u, {caseAddr});
        setReg64(ctx, 6, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x314E00u, {text, format});
    };
    switch (kind)
    {
    case 0:
        formatValue(0x69E090u, value);
        break;
    case 1:
        formatValue(0x69E0A0u, value);
        break;
    case 2:
    {
        auto wholeOf = [&](float v, uint32_t a0)
        {
            ctx->f[12] = v;
            if (a0 != 0)
                call(rdram, ctx, runtime, 0x26C4A8u, {a0});
            else
                call(rdram, ctx, runtime, 0x26C4A8u, {});
            return static_cast<int32_t>(cvtWS(ctx->f[0]));
        };
        const int32_t hours = wholeOf(FPU_DIV_S(value, 3600.0f), caseAddr);
        const float rest = FPU_SUB_S(value, FPU_MUL_S(FPU_MUL_S(static_cast<float>(hours), 60.0f), 60.0f));
        const int32_t minutes = wholeOf(FPU_DIV_S(rest, 60.0f), 0);
        const int32_t seconds = wholeOf(FPU_SUB_S(rest, FPU_MUL_S(static_cast<float>(minutes), 60.0f)), 0);
        call(rdram, ctx, runtime, 0x314E00u, {text, 0x69E0B0u, static_cast<uint32_t>(hours), static_cast<uint32_t>(minutes),
                                              static_cast<uint32_t>(seconds)});
        break;
    }
    case 3:
        formatValue(0x69E0D0u, FPU_DIV_S(value, 1000.0f));
        break;
    default:
        setReg(ctx, 2, 0x69E0E0u); // v0 keeps the jump table address
        break;
    }
    retVoid(ctx);
}
} // namespace fn_001c33d0

// ===== 0x1C3578 HandleCountInput_1C3578 (was 001c3578_HandleCountInput_1C3578.cpp) =====
// 0x1C3578 HandleCountInput(menu, button): handles up / down on a counter menu. Button 5 raises the count +0x28C when
// the new total is allowed (SumAtLeast250 0x1C38A8 with count + 1), sets the limit (SetLimit_1C3930 with 1) and
// releases the handle [0x6B4398], or releases [0x6B43B0] when it isn't. Button 4 lowers the count: at 0 or above it
// sets the limit (with 0) and releases [0x6B4390], below 0 it clamps to 0 and releases [0x6B43B0]. A handle is
// released (NotifyAndRelease 0x1FF460 on {handle, 0}) unless it is [0x701A70] or empty. Other buttons are used as a
// slot (UseSlot_1AE9B0) unless +0x874 is set. Returns what the last call returned, +0x874, 0 for an empty handle,
// and [0x701A70] or 0x6B0000 (the handle address's upper half) for the kept one.
#include "ps2x_decomp.h"
namespace fn_001c3578 {
PS2X_DECOMP(0x1C3578, HandleCountInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), button = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // releases the handle at handleAt unless it is [0x701A70] (v0 stays) or empty (v0 = 0)
    const auto release = [&](uint32_t handleAt, uint32_t v0) {
        const uint32_t handle = g.ld32(handleAt);
        if (handle == g.ld32(0x701A70u))
            return finish(v0);
        if (g.ld32(handle) == 0)
            return finish(0u);
        g.st32(sp, handle);
        g.st32(sp + 4u, 0u);
        setReg(ctx, 4, sp);
        return finish(callAt(0x1FF460u)); // NotifyAndRelease
    };
    const auto setLimit = [&](uint32_t up) {
        setReg(ctx, 4, menu);
        setReg(ctx, 5, up);
        return callAt(0x1C3930u); // SetLimit_1C3930
    };

    if (button == 5u)
    {
        setReg(ctx, 5, g.ld32(menu + 0x28Cu) + 1u);
        if (callAt(0x1C38A8u) == 0) // SumAtLeast250 (menu, count + 1)
            return release(0x6B43B0u, 0x6B0000u); // v0 holds the handle's page (lui) when it stays
        g.st32(menu + 0x28Cu, g.ld32(menu + 0x28Cu) + 1u);
        setLimit(1u);
        return release(0x6B4398u, g.ld32(0x701A70u));
    }
    if (button != 4u)
    {
        const uint32_t busy = g.ld32(menu + 0x874u);
        if (busy != 0)
            return finish(busy);
        setReg(ctx, 4, menu);
        return finish(callAt(0x1AE9B0u)); // UseSlot_1AE9B0 (menu, button)
    }
    const uint32_t count = g.ld32(menu + 0x28Cu) - 1u;
    g.st32(menu + 0x28Cu, count);
    if (static_cast<int32_t>(count) < 0)
    {
        g.st32(menu + 0x28Cu, 0u);
        return release(0x6B43B0u, 0x6B0000u);
    }
    setLimit(0u);
    return release(0x6B4390u, 0x6B0000u);
}
} // namespace fn_001c3578

// ===== 0x1C3690 Dtor_69E0F8 (was 001c3690_Dtor_69E0F8.cpp) =====
// 0x1C3690 Dtor_69E0F8(obj, flags): destructor of the class with vtable 0x69E0F8 (at +0x258): frees (0x2022E0) and
// clears the buffers at +0x260, +0x264 and the first word of the three 12-byte entries at +0x850, then the base
// destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001c3690 {
PS2X_DECOMP(0x1C3690, Dtor_69E0F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    setReg(ctx, 2, 0x69E0F8u);
    g.st32(obj + 0x258u, 0x69E0F8u);
    for (uint32_t o : {0x260u, 0x264u})
    {
        const uint32_t buffer = g.ld32(obj + o);
        setReg(ctx, 4, buffer);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(obj + o, 0);
        }
    }
    for (uint32_t entry = obj + 0x850u; entry < obj + 0x874u; entry += 0xCu)
    {
        const uint32_t buffer = g.ld32(entry);
        setReg(ctx, 4, buffer);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(entry, 0);
        }
    }
    setReg(ctx, 2, 0);
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
} // namespace fn_001c3690

// ===== 0x1C3740 Start_1C3740 (was 001c3740_Start_1C3740.cpp) =====
// 0x1C3740 Start_1C3740(obj): +0x20 = 0; 0x10D908(the word at 0x3382F0, 0, 1, 1); the floats at +0x834 / +0x848
// go to +4 of the objects at +0x818 / +0x81C; then 0x1806F0 with the registers as 0x10D908 left them.
#include "ps2x_decomp.h"
namespace fn_001c3740 {
PS2X_DECOMP(0x1C3740, Start_1C3740, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    g.st32(obj + 0x20u, 0);
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0u, 1u, 1u});
    const uint32_t first = g.ld32(obj + 0x818u);
    setReg(ctx, 3, first);
    ctx->f[0] = g.ldf(obj + 0x834u);
    g.stf(first + 4u, ctx->f[0]);
    ctx->f[1] = g.ldf(obj + 0x848u);
    const uint32_t second = g.ld32(obj + 0x81Cu);
    setReg(ctx, 2, second);
    g.stf(second + 4u, ctx->f[1]);
    call(rdram, ctx, runtime, 0x1806F0u, {});
    retVoid(ctx);
}
} // namespace fn_001c3740

// ===== 0x1C3798 SetColor_1C3798 (was 001c3798_SetColor_1C3798.cpp) =====
// 0x1C3798 SetColor_1C3798(obj, i): obj+0x250 = the word at obj + 0x858 + i*12, and the three items at obj+0x818,
// +0x81C, +0x820 get method 0xD4 (vtable at +0x258) with that 12-byte entry.
#include "ps2x_decomp.h"
namespace fn_001c3798 {
PS2X_DECOMP(0x1C3798, SetColor_1C3798, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t entry = i * 12u + obj + 0x858u;
    g.st32(obj + 0x250u, g.ld32(entry));
    for (uint32_t off : {0x818u, 0x81Cu, 0x820u})
    {
        const uint32_t item = g.ld32(obj + off);
        const uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xD4u),
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xD0u)))), entry, item});
    }
    retVoid(ctx);
}
} // namespace fn_001c3798

// ===== 0x1C3838 LookupNamed_1C3838 (was 001c3838_LookupNamed_1C3838.cpp) =====
// 0x1C3838 LookupNamed_1C3838(obj, i): the name sprintf(fmt 0x69E088, obj+0x260, i + 1) in a 64-byte buffer, and
// obj + i*0x34 + 0x29C = 0x1F3648(name, 0).
#include "ps2x_decomp.h"
namespace fn_001c3838 {
PS2X_DECOMP(0x1C3838, LookupNamed_1C3838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    Frame f(ctx, 0x70);
    const uint32_t buf = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x40u});
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x69E088u, g.ld32(obj + 0x260u), i + 1u});
    const uint32_t r = call(rdram, ctx, runtime, 0x1F3648u, {buf, 0});
    g.st32(i * 0x34u + obj + 0x29Cu, r);
    setReg(ctx, 3, 0x34);
    setReg(ctx, 4, i * 0x34u);
    retVoid(ctx);
}
} // namespace fn_001c3838

// ===== 0x1C38A8 SumAtLeast250 (was 001c38a8_SumAtLeast250.cpp) =====
// 0x1C38A8 SumAtLeast250(obj, from): total = float obj+4, plus float obj+0x284 for each slot i = from..26 (slots
// 0x34 bytes apart: state word at obj + 0x294 + i * 0x34, flag word 0x2C after it) whose state is 0, or 1 with a
// non-zero flag. Returns 1 if total >= 250, else 0 (from compared as the whole register at first).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c38a8 {
PS2X_DECOMP(0x1C38A8, SumAtLeast250, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    float total = g.ldf(obj + 4u);
    int64_t i = static_cast<int64_t>(reg64(ctx, 5));
    if (i < 27)
    {
        uint32_t p = arg(ctx, 1) * 0x34u + 0x2C0u + obj;
        do
        {
            const uint32_t st = g.ld32(p - 0x2Cu);
            if (st == 0 || (st == 1 && g.ld32(p) != 0))
            {
                const float add = g.ldf(obj + 0x284u);
                ctx->f[0] = add;
                total = FPU_ADD_S(total, add);
            }
            i = static_cast<int64_t>(sext(static_cast<uint32_t>(i) + 1u));
            p += 0x34u;
        } while (i < 27);
    }
    ctx->f[1] = total;
    ctx->f[0] = 250.0f;
    ret(ctx, FPU_C_OLT_S(total, 250.0f) ? 0u : 1u);
}
} // namespace fn_001c38a8

// ===== 0x1C3930 SetLimit_1C3930 (was 001c3930_SetLimit_1C3930.cpp) =====
// 0x1C3930 SetLimit_1C3930(obj, i): row i (0x14 bytes from +0x828) gets +0x828 = 1 and +0x82C = 0; row 0's
// bounds +0x830/+0x838 become its +0x834 - 10, any other row's become its +0x834 + 10. Returns the row's address.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c3930 {
PS2X_DECOMP(0x1C3930, SetLimit_1C3930, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(arg(ctx, 1)) * 0x14);
    const uint32_t row = obj + off;
    g.st32(row + 0x828u, 1);
    g.st32(row + 0x82Cu, 0);
    const float edge = reg64(ctx, 5) == 0 ? FPU_SUB_S(g.ldf(obj + 0x834u), 10.0f) : FPU_ADD_S(g.ldf(row + 0x834u), 10.0f);
    if (reg64(ctx, 5) == 0)
    {
        g.stf(obj + 0x838u, edge);
        g.stf(obj + 0x830u, edge);
    }
    else
    {
        g.stf(row + 0x830u, edge);
        g.stf(row + 0x838u, edge);
    }
    ctx->f[0] = edge;
    ctx->f[1] = 10.0f;
    setReg(ctx, 3, row);
    setReg(ctx, 4, 1);
    setReg(ctx, 6, obj);
    setReg(ctx, 7, off);
    ret(ctx, row);
}
} // namespace fn_001c3930

// ===== 0x1C3998 Start_1C3998 (was 001c3998_Start_1C3998.cpp) =====
// 0x1C3998 Start_1C3998(obj): runs 0x1AEF80 with the same arguments; every item in the chain at +0x34 ({item, next}
// links) gets its virtual at slot +0x38/+0x3C (vtable at +0x258), and the item that is obj's +0x260 also slot
// +0xB0/+0xB4 with 1; then 0x1C3CD0(obj), 0x1AF310(obj) when +0x274 is set, the state (+0x44) gets +0x158 = obj
// and +0x154 = 0x1AF240(obj), which is also returned.
#include "ps2x_decomp.h"
namespace fn_001c3998 {
static void callSlot(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                     uint32_t object, uint32_t slot, std::initializer_list<uint32_t> more)
{
    using namespace ps2x_decomp;
    const uint32_t vtable = g.ld32(object + 0x258u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
    const uint32_t method = g.ld32(vtable + slot + 4u);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 4, object + static_cast<uint32_t>(adjust));
    int r = 5;
    for (uint32_t v : more)
        setReg(ctx, r++, v);
    call(rdram, ctx, runtime, method, {});
}

PS2X_DECOMP(0x1C3998, Start_1C3998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    for (uint32_t link = g.ld32(obj + 0x34u); link != 0; link = g.ld32(link + 4u))
    {
        const uint32_t item = g.ld32(link);
        if (item == 0)
            continue;
        callSlot(g, rdram, ctx, runtime, item, 0x38u, {});
        const uint32_t current = g.ld32(obj + 0x260u);
        setReg(ctx, 6, current);
        if (current == item)
            callSlot(g, rdram, ctx, runtime, current, 0xB0u, {1u});
    }
    call(rdram, ctx, runtime, 0x1C3CD0u, {obj});
    if (g.ld32(obj + 0x274u) != 0)
        call(rdram, ctx, runtime, 0x1AF310u, {obj});
    g.st32(g.ld32(obj + 0x44u) + 0x158u, obj);
    const uint32_t result = call(rdram, ctx, runtime, 0x1AF240u, {obj});
    const uint32_t state = g.ld32(obj + 0x44u);
    setReg(ctx, 3, state);
    g.st32(state + 0x154u, result);
    retVoid(ctx);
}
} // namespace fn_001c3998
