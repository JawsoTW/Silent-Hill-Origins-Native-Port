// Hand-written game functions 0x1CC4C0 to 0x1D0548 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1CC4C0 UpdateEffect2A4
//   0x1CC5A8 StepBlinkTimers
//   0x1CC640 StepFades2C4
//   0x1CC710 AddScoreOrVcall34Slot50
//   0x1CC770 AllFive100
//   0x1CC7A0 ResetScores274
//   0x1CC850 InitDialObject_1CC850
//   0x1CCA38 Reset44SlotsAndCounts2AC
//   0x1CCAF8 Vcall264AndSet44Slots_290
//   0x1CCBA8 HoldListResources_1CCBA8
//   0x1CCCD0 DrawDialPanel_1CCCD0
//   0x1CD090 ScrollDialSelector_1CD090
//   0x1CD350 Dtor69FF38
//   0x1CD408 SetField264_1CD408
//   0x1CD410 TimerAt29CFires1AFB78
//   0x1CD478 PushState9_2AC
//   0x1CD4F0 Same4Words6A0050
//   0x1CD530 DrawTenQuadMenu_1CD530
//   0x1CD678 ScrollPointMenu_1CD678
//   0x1CD870 Ctor6A00B0
//   0x1CD940 Dtor6A00B0
//   0x1CD9B0 Reset44SlotsThen1CDCC8
//   0x1CDA30 Vcall264AndSet44Slots
//   0x1CDAD0 Enable268RefCount
//   0x1CDB50 SetField264_1CDB50
//   0x1CDB58 TimerAt298Sets294
//   0x1CDBC0 ReplaceState11_1CDC18
//   0x1CDC18 CheckSlots278ThenVcall
//   0x1CDCC8 ResetSlots278To11
//   0x1CDD00 ConstructColourMenu_1CDD00
//   0x1CE010 DestroyIconMenu_1CE010
//   0x1CE120 HoldIconResources_1CE120
//   0x1CE2E0 DrawLockMenu_1CE2E0
//   0x1CE720 ScrollLockMenu_1CE720
//   0x1CEBC0 Reset44SlotsAndScores
//   0x1CEC70 Vcall264AndSet44Slots_268
//   0x1CED10 SetField264_1CED10
//   0x1CED18 TimerAt28CFires1AFB78
//   0x1CED80 SetSlotIfState5
//   0x1CEDB0 SetSlot26CAfterVcall264
//   0x1CEE28 CheckSlots26CThenVcall
//   0x1CEEC8 DrawMarkMenu_1CEEC8
//   0x1CF078 ScrollMarkMenu_1CF078
//   0x1CF220 InitValveObject_1CF220
//   0x1CF328 Dtor6A0610
//   0x1CF3B0 Reset44SlotsThen1CF710
//   0x1CF440 Vcall264AndSet44Slots_278
//   0x1CF4E0 Enable268And26CRefCounts
//   0x1CF598 SetField264_1CF598
//   0x1CF5A0 TimerAt288Sets278
//   0x1CF608 ReplaceState14_1CF660
//   0x1CF660 CheckSlots290ThenVcall
//   0x1CF710 ResetSlots290To14
//   0x1CF748 LinkNamedPairs
//   0x1CF808 SendPending6B43B8Then1D30F0
//   0x1CF858 Call180ED8UnlessKindD
//   0x1CF888 Call180E70ThenHook1CF858
//   0x1CF8E8 HookChildren6A0858
//   0x1CF978 Call179FF8_6A0888
//   0x1CF9C8 HookNamed6A08A8
//   0x1CFA38 SendPending6B43B8Then1AFB78_1CFA38
//   0x1CFA90 HookChild6A08B8
//   0x1CFB20 SendPending6B43B8Then1AFB78_1CFB20
//   0x1CFB78 SendPending6B43B8Then1AFB78_1CFB78
//   0x1CFBD0 BackToGame_1CFBD0
//   0x1CFCD8 ShowControls_1CFCD8
//   0x1CFED8 OnPauseEvent339A08
//   0x1CFF90 ReleaseSceneHolders_1CFF90
//   0x1D00D0 StepSceneExit_1D00D0
//   0x1D0380 Toggle6F86B8Pair
//   0x1D03E0 HookChild6A0908
//   0x1D0488 VcallNamed6A0918SlotF8
//   0x1D04D8 VcallNamed6A0928SlotF8
//   0x1D0528 Call1D0380On
//   0x1D0548 Call1D0380Off

// ===== 0x1CC4C0 UpdateEffect2A4 (was 001cc4c0_UpdateEffect2A4.cpp) =====
// 0x1CC4C0 UpdateEffect2A4(obj, info): while obj+0x2A4 is set, adds the frame time (info+4) to the timer at +0x2A8 and
// at 1.5 or more calls 0x1AFB78(+0x44, 1, 1) and clears +0x2A4; then 0x1CC640, 0x1CC5A8, 0x1CB670 (obj, time) and
// 0x1CB7C0(obj); +0x26C = 1 only when +0x2DC, +0x2F8, +0x314, +0x330, +0x34C and +0x270 are all 0 (else 0). 0x30-byte
// frame: return address at +0, s1 at +0x10, s0 at +0x20.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001cc4c0 {
PS2X_DECOMP(0x1CC4C0, UpdateEffect2A4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), info64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64), info = static_cast<uint32_t>(info64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, info64);
    const uint32_t on = g.ld32(obj + 0x2A4u);
    setReg(ctx, 2, on);
    if (on != 0)
    {
        const float dt = g.ldf(info + 4u);
        const float t = add_s(g.ldf(obj + 0x2A8u), dt);
        ctx->f[0] = t;
        ctx->f[1] = dt;
        ctx->f[2] = 1.5f;
        setReg(ctx, 1, 0x3FC00000u);
        g.stf(obj + 0x2A8u, t);
        if (le_s(1.5f, t))
        {
            call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
            g.st32(obj + 0x2A4u, 0);
        }
    }
    for (const uint32_t fn : {0x1CC640u, 0x1CC5A8u, 0x1CB670u})
    {
        ctx->f[12] = g.ldf(info + 4u);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, fn);
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x1CB7C0u);
    uint32_t idle = 1;
    for (const uint32_t off : {0x2DCu, 0x2F8u, 0x314u, 0x330u, 0x34Cu, 0x270u})
    {
        const uint32_t v = g.ld32(obj + off);
        setReg(ctx, 2, v);
        if (v != 0)
        {
            idle = 0;
            break;
        }
    }
    if (idle)
        setReg(ctx, 2, 1);
    g.st32(obj + 0x26Cu, idle);
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
} // namespace fn_001cc4c0

// ===== 0x1CC5A8 StepBlinkTimers (was 001cc5a8_StepBlinkTimers.cpp) =====
// 0x1CC5A8 StepBlinkTimers(obj, dt in f12): only while the count at obj+0x2A0 is below 4. In the "on" phase (flag
// obj+0x294 set) the time at +0x298 grows by dt; at 0.2 the count goes up by 1 and both times and the flag are
// cleared. In the "off" phase the time at +0x29C grows by dt; at 0.16 the flag is set and both times cleared.
// Returns the new count / 1 when a phase ends, else the flag; f0 = the time (0 after a reset).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001cc5a8 {
PS2X_DECOMP(0x1CC5A8, StepBlinkTimers, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const uint32_t count = g.ld32(obj + 0x2A0u);
    if (static_cast<int32_t>(count) >= 4)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t on = g.ld32(obj + 0x294u);
    if (on != 0)
    {
        const float t = add_s(g.ldf(obj + 0x298u), dt);
        g.stf(obj + 0x298u, t);
        ctx->f[0] = t;
        if (!le_s(fbits(0x3E4CCCCDu), t))
        {
            ret(ctx, on);
            return;
        }
        g.st32(obj + 0x2A0u, count + 1u);
        g.st32(obj + 0x298u, 0);
        g.st32(obj + 0x29Cu, 0);
        g.st32(obj + 0x294u, 0);
        ctx->f[0] = 0.0f;
        ret(ctx, count + 1u);
        return;
    }
    const float t = add_s(g.ldf(obj + 0x29Cu), dt);
    g.stf(obj + 0x29Cu, t);
    ctx->f[0] = t;
    if (!le_s(fbits(0x3E23D70Au), t))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0x294u, 1);
    g.st32(obj + 0x298u, 0);
    g.st32(obj + 0x29Cu, 0);
    ctx->f[0] = 0.0f;
    ret(ctx, 1);
}
} // namespace fn_001cc5a8

// ===== 0x1CC640 StepFades2C4 (was 001cc640_StepFades2C4.cpp) =====
// 0x1CC640 StepFades2C4(obj, time): steps obj's 5 fade entries (0x1C bytes each from +0x2C4; their outputs 0x1C
// bytes each from +0x2D8). For an entry whose +0x18 is set: +0x18 = (0x1B4078(entry, out, time, +8, +4, +0xC, +0x10)
// != 0) (float arguments f12..f16). When one finishes (result 0) while obj+0x270 is set, it clears +0x270, calls
// 0x1CC7A0(obj) and the method at +0x54 of the table at +0x34 of obj+0x264 (this adjusted by the halfword at +0x50)
// with 3. 0x60-byte frame: return address at +0, s3..s0 at +0x10..+0x40, f20 at +0x50.
#include "ps2x_decomp.h"
namespace fn_001cc640 {
PS2X_DECOMP(0x1CC640, StepFades2C4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const float time = ctx->f[12];
    Frame f(ctx, 0x60);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), s[6]);
    g.st64(f.at(0x18), s[7]);
    const float f20 = ctx->f[20];
    g.stf(f.at(0x50), f20);
    g.st64(f.at(0), reg64(ctx, 31));
    ctx->f[20] = time;
    setReg64(ctx, 17, obj64);
    uint32_t entry = obj + 0x2C4u, out = obj + 0x2D8u;
    for (int32_t left = 4; left >= 0; --left)
    {
        setReg(ctx, 16, entry);
        setReg(ctx, 18, out);
        setReg(ctx, 19, static_cast<uint32_t>(left));
        ctx->f[12] = time;
        const uint32_t active = g.ld32(entry + 0x18u);
        setReg(ctx, 2, active);
        if (active != 0)
        {
            ctx->f[13] = g.ldf(entry + 8u);
            ctx->f[14] = g.ldf(entry + 4u);
            ctx->f[15] = g.ldf(entry + 0xCu);
            ctx->f[16] = g.ldf(entry + 0x10u);
            setReg(ctx, 4, entry);
            setReg(ctx, 5, out);
            call(rdram, ctx, runtime, 0x1B4078u);
            const uint32_t running = reg64(ctx, 2) != 0 ? 1u : 0u;
            g.st32(entry + 0x18u, running);
            setReg(ctx, 3, running);
            const uint32_t pending = g.ld32(obj + 0x270u);
            setReg(ctx, 2, pending);
            if (pending != 0 && running == 0)
            {
                g.st32(obj + 0x270u, 0);
                setReg64(ctx, 4, obj64);
                call(rdram, ctx, runtime, 0x1CC7A0u);
                const uint32_t owner = g.ld32(obj + 0x264u);
                const uint32_t table = g.ld32(owner + 0x34u);
                const int32_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
                const uint32_t method = g.ld32(table + 0x54u);
                setReg(ctx, 2, table);
                setReg(ctx, 3, method);
                setReg(ctx, 6, owner);
                call(rdram, ctx, runtime, method, {owner + static_cast<uint32_t>(adjust), 3u, owner});
            }
        }
        out += 0x1Cu;
        entry += 0x1Cu;
    }
    std::memcpy(&ctx->r[16], s, 64);
    ctx->f[20] = f20;
    retVoid(ctx);
}
} // namespace fn_001cc640

// ===== 0x1CC710 AddScoreOrVcall34Slot50 (was 001cc710_AddScoreOrVcall34Slot50.cpp) =====
// 0x1CC710 AddScoreOrVcall34Slot50(obj, i, add): if the word at obj+0x274 + i*4, plus add, is <= 100, returns 1.
// Else calls the virtual function in the slot at +0x50 of the table (word at h+0x34) of h = word at obj+0x264:
// {s16 this-adjust, function at +0x54}, as fn(h + adjust, 4, h), and returns 0.
#include "ps2x_decomp.h"
namespace fn_001cc710 {
PS2X_DECOMP(0x1CC710, AddScoreOrVcall34Slot50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slot = obj + (arg(ctx, 1) << 2);
    setReg(ctx, 5, slot);
    const int32_t v = static_cast<int32_t>(g.ld32(slot + 0x274u) + arg(ctx, 2));
    if (v < 0x65)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 6, h);
    setReg(ctx, 5, 4);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    ret(ctx, 0);
}
} // namespace fn_001cc710

// ===== 0x1CC770 AllFive100 (was 001cc770_AllFive100.cpp) =====
// 0x1CC770 AllFive100(obj): 1 when the five words at obj+0x274 are all 100, else 0.
#include "ps2x_decomp.h"
namespace fn_001cc770 {
PS2X_DECOMP(0x1CC770, AllFive100, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t all = 1;
    for (uint32_t i = 0; i < 5; ++i)
        if (g.ld32(obj + 0x274 + i * 4) != 100)
            all = 0;
    ret(ctx, all);
}
} // namespace fn_001cc770

// ===== 0x1CC7A0 ResetScores274 (was 001cc7a0_ResetScores274.cpp) =====
// 0x1CC7A0 ResetScores274(obj): for each of the five scores at obj+0x274: if it is above 0, 0x1CC198(obj, i, 0, 1);
// it is cleared. Each time round also obj+0x294 = 1, obj+0x2A0 = 0, the floats at +0x29C and +0x298 = 0, and if
// obj+0x290 is set, 0x174FF0(obj+0x264 word) and obj+0x290 = 0.
#include "ps2x_decomp.h"
namespace fn_001cc7a0 {
PS2X_DECOMP(0x1CC7A0, ResetScores274, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t score = obj + 0x274u + i * 4u;
        setReg(ctx, 5, i);
        setReg64(ctx, 4, obj64);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, 1);
        if (static_cast<int32_t>(g.ld32(score)) > 0)
            call(rdram, ctx, runtime, 0x1CC198u);
        g.st32(score, 0);
        g.st32(obj + 0x294u, 1);
        const uint32_t shown = g.ld32(obj + 0x290u);
        g.st32(obj + 0x2A0u, 0);
        g.st32(obj + 0x29Cu, 0);
        g.st32(obj + 0x298u, 0);
        if (shown != 0)
        {
            call(rdram, ctx, runtime, 0x174FF0u, {g.ld32(obj + 0x264u)});
            g.st32(obj + 0x290u, 0);
        }
    }
    ret(ctx, 0);
}
} // namespace fn_001cc7a0

// ===== 0x1CC850 InitDialObject_1CC850 (was 001cc850_InitDialObject_1CC850.cpp) =====
// 0x1CC850 InitDialObject_1CC850(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69FF38, clears
// +0x260 .. +0x29C, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260, fills 0x10 bytes at +0x2AC with 9,
// reads the values under keys 0x69FEC0, 0x69FED0 and 0x69FEE0 into +0x298, +0x2A0 and +0x2A4 (0x197BA0) and looks
// up the names under keys 0x69FEF0, 0x69FF00, 0x69FF10 and 0x69FF28 (0x206D58(name, 0)) into +0x268 .. +0x274.
// Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001cc850 {
PS2X_DECOMP(0x1CC850, InitDialObject_1CC850, ps2x_decomp::Calls)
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
    for (uint32_t off = 0x260u; off <= 0x29Cu; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69FF38u);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2ACu, 9, 0x10u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69FEC0u, obj + 0x298u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69FED0u, obj + 0x2A0u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69FEE0u, obj + 0x2A4u});
    const uint32_t name = f.at(0);
    const uint32_t keys[4] = {0x69FEF0u, 0x69FF00u, 0x69FF10u, 0x69FF28u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], name, 0x80u});
        if (static_cast<int8_t>(g.ld8(name)) != 0)
            g.st32(obj + 0x268u + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    }
    ret(ctx, obj);
}
} // namespace fn_001cc850

// ===== 0x1CCA38 Reset44SlotsAndCounts2AC (was 001cca38_Reset44SlotsAndCounts2AC.cpp) =====
// 0x1CCA38 Reset44SlotsAndCounts2AC(obj, ...): 0x1AEF80(obj, ...) (the base class); if obj+0x260 is set,
// 0x1B6DF0(it, 4); in the object at obj+0x44 (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C,
// +0x1D0, +0x1EC and +0x1E8 = 0; the four words at obj+0x2B8 down to obj+0x2AC = 9; obj+0x288 = 0, obj+0x2A8 = 2,
// obj+0x294 = obj+0x290 = obj+0x28C = 0. Returns 2.
#include "ps2x_decomp.h"
namespace fn_001cca38 {
PS2X_DECOMP(0x1CCA38, Reset44SlotsAndCounts2AC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    setReg(ctx, 5, 4);
    if (part != 0)
        call(rdram, ctx, runtime, 0x1B6DF0u);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 0);
    for (const uint32_t off : {0xF4u, 0x2Cu, 0x1D0u, 0x1ECu, 0x1E8u})
        g.st32(g.ld32(obj + 0x44u) + off, 0);
    for (uint32_t k = 0; k < 4; ++k)
        g.st32(obj + 0x2B8u - k * 4u, 9);
    g.st32(obj + 0x288u, 0);
    g.st32(obj + 0x2A8u, 2);
    g.st32(obj + 0x294u, 0);
    g.st32(obj + 0x290u, 0);
    g.st32(obj + 0x28Cu, 0);
    ret(ctx, 2);
}
} // namespace fn_001cca38

// ===== 0x1CCAF8 Vcall264AndSet44Slots_290 (was 001ccaf8_Vcall264AndSet44Slots_290.cpp) =====
// 0x1CCAF8 Vcall264AndSet44Slots_290(obj): obj+0x20 = 0. With h = the word at obj+0x264: calls the virtual function
// in the slot at +0x40 (if obj+0x290 is set) or +0x48 (if not) of h's table (word at h+0x34): {s16 this-adjust,
// function}, as fn(h + adjust, h). Then in the object at obj+0x44 (read again for each store) the words at
// +0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0, +0x1EC and +0x1E8 = 1. Returns that object (from the store before the last).
#include "ps2x_decomp.h"
namespace fn_001ccaf8 {
PS2X_DECOMP(0x1CCAF8, Vcall264AndSet44Slots_290, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 5, h);
    const uint32_t slot = g.ld32(obj + 0x290u) != 0 ? 0x40u : 0x48u;
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + slot));
    const uint32_t fn = g.ld32(table + slot + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    const uint32_t part = g.ld32(obj + 0x44u);
    g.st32(part + 0x1ECu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1E8u, 1);
    ret(ctx, part);
}
} // namespace fn_001ccaf8

// ===== 0x1CCBA8 HoldListResources_1CCBA8 (was 001ccba8_HoldListResources_1CCBA8.cpp) =====
// 0x1CCBA8 HoldListResources(menu, hold): takes (hold set) or drops a hold on a menu's four resources. After the
// children (ForEachChild6C_1AF2B8 with menu, hold) the names +0x268..+0x274 that are set are looked up
// (FindResource_1B44D0) into +0x278..+0x284 and a found resource's count +0x54 raised or lowered. The part +0x260,
// when set, is held too (Hold_1B6D90 with hold). Returns what the last call or count change left in v0.
#include "ps2x_decomp.h"
namespace fn_001ccba8 {
PS2X_DECOMP(0x1CCBA8, HoldListResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), hold = arg(ctx, 1);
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

    uint32_t v0 = callAt(0x1AF2B8u); // ForEachChild6C_1AF2B8 (menu, hold)
    for (uint32_t k = 0; k < 4u; ++k)
    {
        const uint32_t name = g.ld32(menu + 0x268u + 4u * k);
        if (name == 0)
            continue;
        setReg(ctx, 4, name);
        const uint32_t res = callAt(0x1B44D0u); // FindResource_1B44D0
        v0 = res;
        g.st32(menu + 0x278u + 4u * k, res);
        if (res == 0)
            continue;
        v0 = g.ld32(res + 0x54u) + (hold != 0 ? 1u : ~0u);
        g.st32(res + 0x54u, v0);
    }
    const uint32_t part = g.ld32(menu + 0x260u);
    if (part == 0)
        return finish(v0);
    setReg(ctx, 4, part);
    setReg(ctx, 5, hold);
    return finish(callAt(0x1B6D90u)); // Hold_1B6D90
}
} // namespace fn_001ccba8

// ===== 0x1CCCD0 DrawDialPanel_1CCCD0 (was 001cccd0_DrawDialPanel_1CCCD0.cpp) =====
// 0x1CCCD0 DrawDialPanel(menu, view): draws a panel with a turning needle. After ForEach_1AF040 the panel's quad
// (menu+0..+0xC) is moved 76 to the right unless Global33830CHas198 is set (and moved back at the end, as the game
// does, through float adds). While zoomed (+0x288) it draws the backdrop (texture +0x280, quad at 0x339974..) and
// the dial (texture +0x278) grown by +0x298 on every side; otherwise the dial at its own size and the cap (texture
// +0x27C, quad at 0x339964..). The dial is turned by the angle of setting +0x2A8 (degrees, a table of 8-byte entries
// at 0x6A0060, times pi/180) unless the setting is 9. When +0x28C is set the glow (texture +0x284, quad at
// 0x339954..) is drawn too. Every quad uses sprite 0x6A0048 scaled by 1 / view+0x80 and goes out with
// CallHook730FF8_4. When not zoomed, a present marker +0x260 is drawn (DrawMarker_1B6E38(marker, view)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001cccd0 {
PS2X_DECOMP(0x1CCCD0, DrawDialPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x1C0);
    static const struct { int reg; uint32_t at; } saves[] = {{20, 0x150}, {22, 0x130}, {21, 0x140}, {16, 0x190}, {17, 0x180}, {18, 0x170}, {19, 0x160}, {23, 0x120}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x110u)), &ctx->r[31], 8);
    static const struct { int reg; uint32_t at; } fsaves[] = {{22, 0x1B0}, {21, 0x1A8}, {20, 0x1A0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    setReg(ctx, 20, menu);
    setReg(ctx, 22, view);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u;
    const uint32_t sprite = 0x6A0048u, layer = 0x730FC8u;

    const auto submit = [&](uint32_t texAt) {
        setReg(ctx, 4, g.ld32(texAt));
        callAt(0x1B4010u); // Submit_1B4010(texture)
    };
    const auto send = [&]() {
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    };
    // SetSpriteQuad with the corners already in f12..f15
    const auto setQuad = [&](uint32_t mode) {
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[17] = ctx->f[22];
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp, 1.0f);
        g.stf(sp + 8u, 1.0f);
        setReg(ctx, 4, quad);
        setReg(ctx, 5, sprite);
        setReg(ctx, 6, mode);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, mode)
    };
    const auto cornersAt = [&](uint32_t at) {
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, 0x340000u);
        ctx->f[12] = g.ldf(at);
        ctx->f[13] = g.ldf(at + 4u);
        ctx->f[14] = g.ldf(at + 8u);
        ctx->f[15] = g.ldf(at + 0xCu);
    };
    // turns the dial by its setting's angle (none for setting 9), then sends it
    const auto turnAndSend = [&]() {
        const uint32_t setting = g.ld32(menu + 0x2A8u);
        setReg(ctx, 3, setting);
        setReg(ctx, 2, 9u);
        if (setting != 9u)
        {
            const uint32_t at = (setting << 3) + 0x6A0060u;
            setReg(ctx, 2, 0x6A0060u);
            setReg(ctx, 1, 0x3C8EFA35u);
            ctx->f[0] = fbits(0x3C8EFA35u); // pi / 180
            setReg(ctx, 3, at);
            ctx->f[13] = 0.0f;
            ctx->f[14] = 0.0f;
            setReg(ctx, 4, quad);
            setReg(ctx, 5, 1u);
            ctx->f[12] = mul_s(g.ldf(at), ctx->f[0]);
            callAt(0x1B3490u); // RotateQuad_1B3490(quad, 1)
        }
        else
            setReg(ctx, 2, 0x6A0000u);
        send();
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[21] = 1.0f;
    ctx->f[0] = g.ldf(view + 0x80u);
    setReg(ctx, 21, quad);
    setReg(ctx, 4, quad);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x100u);
    ctx->f[22] = div_s(1.0f, ctx->f[0]);
    callAt(0x3124F4u); // memset(quad, 0, 0x100)
    if (callAt(0x1B22E8u) == 0) // Global33830CHas198
    {
        setReg(ctx, 1, 0x42980000u);
        ctx->f[1] = 76.0f;
        ctx->f[0] = add_s(g.ldf(menu), 76.0f);
        g.stf(menu, ctx->f[0]);
    }
    setReg(ctx, 2, g.ld32(menu + 0x288u));
    setReg(ctx, 17, 0x730000u);
    if (g.ld32(menu + 0x288u) != 0)
    {
        ctx->f[20] = 0.0f;
        setReg(ctx, 19, layer);
        submit(menu + 0x280u);
        setReg(ctx, 18, 0x6A0000u);
        setReg(ctx, 16, sprite);
        cornersAt(0x339974u);
        setQuad(1u);
        setReg(ctx, 23, 0x730000u);
        send();
        setReg(ctx, 17, 0x6A0000u);
        submit(menu + 0x278u);
        const float grow = g.ldf(menu + 0x298u);
        ctx->f[0] = grow;
        ctx->f[1] = add_s(grow, grow);
        ctx->f[12] = sub_s(g.ldf(menu), grow);
        ctx->f[13] = sub_s(g.ldf(menu + 4u), grow);
        ctx->f[14] = add_s(g.ldf(menu + 8u), ctx->f[1]);
        ctx->f[15] = add_s(g.ldf(menu + 0xCu), ctx->f[1]);
        setQuad(0u);
        turnAndSend();
    }
    else
    {
        setReg(ctx, 16, 0x730000u);
        ctx->f[20] = 0.0f;
        setReg(ctx, 18, layer);
        submit(menu + 0x278u);
        setReg(ctx, 17, 0x6A0000u);
        setReg(ctx, 19, sprite);
        ctx->f[12] = g.ldf(menu);
        ctx->f[13] = g.ldf(menu + 4u);
        ctx->f[14] = g.ldf(menu + 8u);
        ctx->f[15] = g.ldf(menu + 0xCu);
        setQuad(0u);
        setReg(ctx, 23, 0x730000u);
        turnAndSend();
        submit(menu + 0x27Cu);
        cornersAt(0x339964u);
        setQuad(1u);
        send();
    }
    setReg(ctx, 2, g.ld32(menu + 0x28Cu));
    if (g.ld32(menu + 0x28Cu) != 0)
    {
        submit(menu + 0x284u);
        ctx->f[0] = 1.0f;
        setReg(ctx, 1, 0x3F800000u);
        setReg(ctx, 7, layer);
        cornersAt(0x339954u);
        setQuad(1u);
        send();
    }
    if (callAt(0x1B22E8u) == 0) // Global33830CHas198
    {
        setReg(ctx, 1, 0x42980000u);
        ctx->f[1] = 76.0f;
        ctx->f[0] = sub_s(g.ldf(menu), 76.0f);
        g.stf(menu, ctx->f[0]);
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 2, g.ld32(menu + 0x288u));
        if (g.ld32(menu + 0x288u) == 0)
        {
            setReg(ctx, 5, view);
            callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x110u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001cccd0

// ===== 0x1CD090 ScrollDialSelector_1CD090 (was 001cd090_ScrollDialSelector_1CD090.cpp) =====
// 0x1CD090 ScrollDialSelector_1CD090(menu, step, amount f12): input step of a dial selector with eight positions
// (+0x2A8, values in the table at 0x6A0060, 8 bytes each). Nothing happens once it is done (+0x290). After
// UseSlot_1AE9B0:
// - step 0 while not grabbed (+0x288 == 0): the dial's point +0x2A0 is damped (DampPair_1B22E8) and, when the range
//   +0x260 is within half the menu's size (+8) of it (V2dLength24EAD0), the dial is grabbed: +0x288 = 1, the part
//   +0x264 is told 0 (its method +0x50) and the owner +0x44 gets +0xF4 = +0x2C = 1.
// - step 0 while grabbed: it is let go (+0x288 = 0), the part is told 1 and then the position's value, the owner's
//   +0xF4/+0x2C are cleared and the state pushed (PushState9_2AC). When the positions match (Same4Words6A0050) the
//   part's method +0x58 runs, it is told 3, and the dial is done (+0x29C = 0, +0x290 = +0x294 = +0x28C = 1).
// - steps 7 and 5 while grabbed turn it one position on (8 wraps to 0), steps 6 and 4 one back (-1 wraps to 7);
//   either way the part is told 2.
// Then, while not grabbed, a present range is scrolled (Scroll_1B6F20(range, step, amount)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001cd090 {
PS2X_DECOMP(0x1CD090, ScrollDialSelector_1CD090, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const uint64_t stepReg = reg64(ctx, 5);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0x80);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[18], 16);
    g.stf(frame.at(0x70u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x60u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg64(ctx, 17, reg64(ctx, 4));
    setReg64(ctx, 18, stepReg);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);

    // tells the part +0x264 (its method +0x50) with a1 = what
    const auto tellPart = [&](uint32_t what) {
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        setReg(ctx, 5, what);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u));
    };

    // the step itself; true when it ends at the range test with a0 already loaded
    const auto body = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x290u));
        if (g.ld32(menu + 0x290u) != 0)
            return false;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        setReg(ctx, 2, 7u);
        if (step == 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x288u));
            if (g.ld32(menu + 0x288u) == 0)
            {
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 8u);
                callAt(0x3124F4u); // memset(delta, 0, 8)
                g.stu64(sp + 0x20u, g.ldu64(menu + 0x2A0u));
                const uint64_t lo = g.ld32(sp + 0x20u), hi = g.ld32(sp + 0x24u);
                setReg64(ctx, 2, lo);
                setReg64(ctx, 4, hi << 32 | lo);
                callAt(0x1B37C0u); // DampPair_1B22E8(x, y as one 64-bit value)
                const uint64_t pair = reg64(ctx, 2);
                setReg64(ctx, 3, pair & 0xFFFFFFFFu);
                setReg64(ctx, 2, pair >> 32);
                g.st32(sp + 0x10u, static_cast<uint32_t>(pair));
                g.st32(sp + 0x14u, static_cast<uint32_t>(pair >> 32));
                const uint32_t range = g.ld32(menu + 0x260u);
                setReg(ctx, 2, range);
                ctx->f[2] = g.ldf(sp + 0x14u);
                ctx->f[1] = sub_s(g.ldf(range), g.ldf(sp + 0x10u));
                g.stf(sp, ctx->f[1]);
                ctx->f[0] = sub_s(g.ldf(range + 4u), ctx->f[2]);
                g.stf(sp + 4u, ctx->f[0]);
                setReg(ctx, 4, sp);
                callAt(0x24EAD0u); // V2dLength24EAD0
                setReg(ctx, 1, 0x3F000000u);
                ctx->f[2] = 0.5f;
                ctx->f[1] = mul_s(g.ldf(menu + 8u), 0.5f);
                setReg(ctx, 16, 1u);
                if (!lt_s(ctx->f[0], ctx->f[1]))
                    return false;
                g.st32(menu + 0x288u, 1u);
                tellPart(0u);
                const uint32_t owner = g.ld32(menu + 0x44u);
                setReg(ctx, 2, owner);
                g.st32(owner + 0xF4u, 1u);
                setReg(ctx, 3, g.ld32(menu + 0x44u));
                g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 1u);
                return false;
            }
            g.st32(menu + 0x288u, 0u);
            tellPart(1u);
            {
                const uint32_t part = g.ld32(menu + 0x264u);
                setReg(ctx, 7, part);
                const uint32_t pos = g.ld32(menu + 0x2A8u);
                const uint32_t vt = g.ld32(part + 0x34u);
                setReg(ctx, 6, vt);
                const uint32_t entry = 0x6A0060u + (pos << 3);
                setReg(ctx, 3, entry);
                setReg(ctx, 5, g.ld32(entry + 4u));
                setReg(ctx, 2, g.ld32(vt + 0x54u));
                setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
                callAt(g.ld32(vt + 0x54u)); // part->set(value of the position)
            }
            const uint32_t owner = g.ld32(menu + 0x44u);
            setReg(ctx, 3, owner);
            setReg(ctx, 4, menu);
            g.st32(owner + 0xF4u, 0u);
            setReg(ctx, 2, g.ld32(menu + 0x44u));
            g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 0u);
            callAt(0x1CD478u); // PushState9_2AC(menu)
            setReg(ctx, 4, menu);
            if (callAt(0x1CD4F0u) == 0) // Same4Words6A0050(menu)
            {
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
            {
                const uint32_t part = g.ld32(menu + 0x264u);
                setReg(ctx, 5, part);
                const uint32_t vt = g.ld32(part + 0x34u);
                setReg(ctx, 2, vt);
                setReg(ctx, 3, g.ld32(vt + 0x5Cu));
                setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x58u))));
                callAt(g.ld32(vt + 0x5Cu)); // part's method +0x58
            }
            tellPart(3u);
            setReg(ctx, 2, 1u);
            g.st32(menu + 0x29Cu, 0u);
            g.st32(menu + 0x290u, 1u);
            g.st32(menu + 0x294u, 1u);
            g.st32(menu + 0x28Cu, 1u);
            return false;
        }
        setReg(ctx, 2, 5u);
        if (step == 7u || step == 5u)
        {
            setReg(ctx, 2, g.ld32(menu + 0x288u));
            if (g.ld32(menu + 0x288u) != 0)
            {
                const uint32_t pos = g.ld32(menu + 0x2A8u) + 1u;
                setReg(ctx, 2, pos);
                setReg(ctx, 3, static_cast<int32_t>(pos) < 8 ? 1u : 0u);
                g.st32(menu + 0x2A8u, pos);
                if (static_cast<int32_t>(pos) >= 8)
                    g.st32(menu + 0x2A8u, 0u);
                tellPart(2u);
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
        }
        setReg(ctx, 2, 6u);
        if (step != 6u)
        {
            setReg(ctx, 2, 4u);
            if (step != 4u)
            {
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
        }
        else
            setReg(ctx, 2, 4u);
        setReg(ctx, 2, g.ld32(menu + 0x288u));
        if (g.ld32(menu + 0x288u) == 0)
        {
            setReg(ctx, 4, g.ld32(menu + 0x260u));
            return true;
        }
        const uint32_t pos = g.ld32(menu + 0x2A8u) - 1u;
        setReg(ctx, 2, pos);
        g.st32(menu + 0x2A8u, pos);
        if (static_cast<int32_t>(pos) < 0)
        {
            setReg(ctx, 2, 7u);
            g.st32(menu + 0x2A8u, 7u);
        }
        tellPart(2u);
        return false;
    };
    if (!body())
        setReg(ctx, 4, g.ld32(menu + 0x260u));
    const uint32_t range = static_cast<uint32_t>(reg64(ctx, 4));
    // (the game restores s0 and s1 in the delay slots before the tests)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x60u)), 16);
    if (range != 0)
    {
        setReg(ctx, 2, g.ld32(menu + 0x288u));
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x50u)), 16);
        if (g.ld32(menu + 0x288u) == 0)
        {
            setReg64(ctx, 5, stepReg);
            ctx->f[12] = amount;
            callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
        }
    }
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x50u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0x70u));
    retVoid(ctx);
}
} // namespace fn_001cd090

// ===== 0x1CD350 Dtor69FF38 (was 001cd350_Dtor69FF38.cpp) =====
// 0x1CD350 Dtor69FF38(obj, flags): destructor: obj+0x258 = 0x69FF38 (its table); if obj+0x260 is set, 0x1B6D68(it, 3)
// and it is cleared; the buffers at obj+0x268, +0x26C, +0x270 and +0x274 are each freed with 0x2022E0 and cleared when
// set; then 0x1AEEA0(obj, flags) (the base class).
#include "ps2x_decomp.h"
namespace fn_001cd350 {
PS2X_DECOMP(0x1CD350, Dtor69FF38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x69FF38u);
    g.st32(obj + 0x258u, 0x69FF38u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    if (part != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {part, 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t off : {0x268u, 0x26Cu, 0x270u, 0x274u})
    {
        const uint32_t buf = g.ld32(obj + off);
        setReg(ctx, 4, buf);
        if (buf != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u);
            g.st32(obj + off, 0);
        }
    }
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
} // namespace fn_001cd350

// ===== 0x1CD408 SetField264_1CD408 (was 001cd408_SetField264_1CD408.cpp) =====
// 0x1CD408 SetField264_1CD408(obj, value): obj->+0x264 = value (a menu vtable setter).
#include "ps2x_decomp.h"
namespace fn_001cd408 {
PS2X_DECOMP(0x1CD408, SetField264_1CD408, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001cd408

// ===== 0x1CD410 TimerAt29CFires1AFB78 (was 001cd410_TimerAt29CFires1AFB78.cpp) =====
// 0x1CD410 TimerAt29CFires1AFB78(obj, step): while the flag at obj+0x294 is set, the float timer at obj+0x29C += step+4
// (float); once it reaches 1.5 (0x3FC00000), 0x1AFB78(word at obj+0x44, 1, 1) and the flag is cleared. Returns the flag
// (0 when clear) or, when it fired, what 0x1AFB78 returned (f0 = step+4).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001cd410 {
PS2X_DECOMP(0x1CD410, TimerAt29CFires1AFB78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld32(obj + 0x294u);
    setReg(ctx, 2, flag);
    if (flag == 0)
    {
        retVoid(ctx);
        return;
    }
    const float step = g.ldf(arg(ctx, 1) + 4u);
    const float limit = asFloat(0x3FC00000u);
    const float t = FPU_ADD_S(g.ldf(obj + 0x29Cu), step);
    ctx->f[0] = step;
    ctx->f[1] = t;
    ctx->f[2] = limit;
    const bool fire = setCC(ctx, FPU_C_LE_S(limit, t));
    g.stf(obj + 0x29Cu, t);
    if (fire)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
        g.st32(obj + 0x294u, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001cd410

// ===== 0x1CD478 PushState9_2AC (was 001cd478_PushState9_2AC.cpp) =====
// 0x1CD478 PushState9_2AC(obj): the 4 states at obj+0x2AC: the first 9 becomes the word at obj+0x2A8 (returns it);
// with no 9, the states move down one place and the last becomes that word (returns 0).
#include "ps2x_decomp.h"
namespace fn_001cd478 {
PS2X_DECOMP(0x1CD478, PushState9_2AC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t states = obj + 0x2ACu;
    for (uint32_t k = 0; k < 4; ++k)
        if (g.ld32(states + k * 4u) == 9)
        {
            const uint32_t v = g.ld32(obj + 0x2A8u);
            g.st32(states + k * 4u, v);
            ret(ctx, v);
            return;
        }
    for (uint32_t k = 0; k < 4; ++k)
    {
        if (k > 0)
            g.st32(states + (k - 1u) * 4u, g.ld32(states + k * 4u));
        if (k == 3)
            g.st32(obj + 0x2B8u, g.ld32(obj + 0x2A8u));
    }
    ret(ctx, 0);
}
} // namespace fn_001cd478

// ===== 0x1CD4F0 Same4Words6A0050 (was 001cd4f0_Same4Words6A0050.cpp) =====
// 0x1CD4F0 Same4Words6A0050(obj): 1 if the 4 words at obj+0x2AC equal the 4 at 0x6A0050, else 0 (all 4 compared).
#include "ps2x_decomp.h"
namespace fn_001cd4f0 {
PS2X_DECOMP(0x1CD4F0, Same4Words6A0050, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t same = 1;
    for (uint32_t i = 0; i < 4; ++i)
        if (g.ld32(obj + 0x2ACu + i * 4u) != g.ld32(0x6A0050u + i * 4u))
            same = 0;
    ret(ctx, same);
}
} // namespace fn_001cd4f0

// ===== 0x1CD530 DrawTenQuadMenu_1CD530 (was 001cd530_DrawTenQuadMenu_1CD530.cpp) =====
// 0x1CD530 DrawTenQuadMenu(menu, args): like DrawQuadMenu_1CB028 with ten quads. After ForEach_1AF040 the part
// +0x26C is submitted (Submit_1B4010); of the ten quads in the 16-byte table at 0x6A01C8 the one numbered +0x274
// (never number 6) is set up in a cleared 0x100-byte local sprite (SetSpriteQuad_1B38A8 with 0x6A01C0, 1, its four
// floats, [0x730FE0], scale 1 / args+0x80) and drawn (CallHook730FF8_4). Last the range +0x260, when set, draws its
// marker (DrawMarker_1B6E38(range, args)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001cd530 {
PS2X_DECOMP(0x1CD530, DrawTenQuadMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x1C0);
    const int saves[9][2] = {{19, 0x160}, {20, 0x150}, {16, 0x190}, {17, 0x180}, {18, 0x170}, {21, 0x140}, {22, 0x130}, {23, 0x120}, {31, 0x110}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x1B0u), ctx->f[22]);
    g.stf(frame.at(0x1A8u), ctx->f[21]);
    g.stf(frame.at(0x1A0u), ctx->f[20]);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 19, menu);
    setReg(ctx, 20, args);
    setReg(ctx, 18, 0u);
    setReg(ctx, 21, 0x6A0000u);
    setReg(ctx, 23, 6u);

    callAt(0x1AF040u); // ForEach_1AF040 (menu, args)
    ctx->f[20] = 0.0f;
    ctx->f[0] = 1.0f;
    ctx->f[1] = g.ldf(args + 0x80u);
    ctx->f[22] = div_s(1.0f, ctx->f[1]);
    ctx->f[21] = 1.0f;
    setReg(ctx, 4, g.ld32(menu + 0x26Cu));
    callAt(0x1B4010u); // Submit_1B4010
    const uint32_t sprite = frame.at(0x10u);
    setReg(ctx, 17, sprite);
    setReg(ctx, 22, 0x730FC8u);
    for (uint32_t i = 0; i < 10u; ++i)
    {
        const uint32_t quad = 0x6A01C8u + 0x10u * i;
        setReg(ctx, 16, quad);
        setReg(ctx, 2, g.ld32(menu + 0x274u));
        setReg(ctx, 4, sprite);
        if (g.ld32(menu + 0x274u) == i && i != 6u)
        {
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0x100u);
            callAt(0x3124F4u); // memset(sprite, 0, 0x100)
            ctx->f[16] = g.ldf(0x730FE0u);
            ctx->f[12] = g.ldf(quad);
            ctx->f[13] = g.ldf(quad + 4u);
            ctx->f[14] = g.ldf(quad + 8u);
            ctx->f[15] = g.ldf(quad + 0xCu);
            ctx->f[17] = ctx->f[22];
            ctx->f[18] = ctx->f[20];
            ctx->f[19] = ctx->f[20];
            g.stf(frame.at(0u), ctx->f[21]);
            g.stf(frame.at(8u), ctx->f[21]);
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 0x6A01C0u);
            setReg(ctx, 6, 1u);
            callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 4u);
            callAt(0x1B3FE0u); // CallHook730FF8_4
        }
        setReg(ctx, 18, i + 1u);
        setReg(ctx, 2, i + 1u < 10u ? 1u : 0u);
    }
    setReg(ctx, 16, 0x6A01C8u + 0x10u * 10u);
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    if (range != 0)
    {
        setReg(ctx, 5, args);
        callAt(0x1B6E38u); // DrawMarker_1B6E38
    }
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ctx->f[22] = g.ldf(frame.at(0x1B0u));
    ctx->f[21] = g.ldf(frame.at(0x1A8u));
    ctx->f[20] = g.ldf(frame.at(0x1A0u));
    retVoid(ctx);
}
} // namespace fn_001cd530

// ===== 0x1CD678 ScrollPointMenu_1CD678 (was 001cd678_ScrollPointMenu_1CD678.cpp) =====
// 0x1CD678 ScrollPointMenu(menu, step, amount f12): input step of a menu with ten fixed points (the table of four
// floats each at 0x6A01C8). It does nothing while +0x290 is set. Otherwise it uses its slot (UseSlot_1AE9B0); on step
// 0x15 it checks every point against the range +0x260 (DampFloats4, then Call1B70F0IfSet): the first point hit while
// no point is picked (+0x270 == 0) is picked (+0x274 = its index, +0x270 = 1) and the part +0x264 is told (method
// +0x50 with 4 for point 6, else 0). On step 0x1F a picked point is dropped (+0x270 = 0); unless it was point 6 the
// part is told (1) and ReplaceState11 runs; either way +0x274 becomes 11. Last, with a range and no point picked, the
// range is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"
namespace fn_001cd678 {
PS2X_DECOMP(0x1CD678, ScrollPointMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xC0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0xA0}, {20, 0x60}, {17, 0x90}, {18, 0x80}, {19, 0x70}, {21, 0x50}, {22, 0x40}, {23, 0x30}, {30, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xB0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 20, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t points = 0x6A01C8u;

    // tells the part +0x264 (its method +0x50) with a1 = what
    const auto tellPart = [&](uint32_t what) {
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        setReg(ctx, 5, what);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u));
    };

    const auto body = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x290u));
        if (g.ld32(menu + 0x290u) != 0)
            return;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        if (step == 0x15u)
        {
            setReg(ctx, 23, sp + 4u);
            setReg(ctx, 30, points);
            setReg(ctx, 22, sp + 8u);
            setReg(ctx, 21, sp + 0xCu);
            for (uint32_t i = 0; i < 10; ++i)
            {
                const uint32_t pt = points + 16u * i;
                setReg(ctx, 17, i);
                setReg(ctx, 18, pt);
                setReg(ctx, 19, pt + 4u);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 0x10u);
                callAt(0x3124F4u); // memset(local, 0, 16)
                setReg(ctx, 2, pt);
                ctx->f[2] = g.ldf(pt);
                ctx->f[0] = g.ldf(pt + 4u);
                ctx->f[3] = g.ldf(pt + 8u);
                ctx->f[1] = g.ldf(pt + 0xCu);
                g.stf(sp, ctx->f[2]);
                g.stf(sp + 4u, ctx->f[0]);
                g.stf(sp + 8u, ctx->f[3]);
                g.stf(sp + 0xCu, ctx->f[1]);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, sp + 4u);
                setReg(ctx, 7, sp + 0xCu);
                setReg(ctx, 6, sp + 8u);
                callAt(0x1B3680u); // DampFloats4(&p0, &p1, &p2, &p3)
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                setReg(ctx, 5, sp);
                const uint32_t hit = callAt(0x1B70C8u); // Call1B70F0IfSet(range, point)
                if (hit != 0)
                {
                    setReg(ctx, 2, g.ld32(menu + 0x270u));
                    if (g.ld32(menu + 0x270u) == 0)
                    {
                        setReg(ctx, 3, 1u);
                        g.st32(menu + 0x274u, i);
                        setReg(ctx, 2, 6u);
                        g.st32(menu + 0x270u, 1u);
                        tellPart(i == 6 ? 4u : 0u);
                    }
                }
                setReg(ctx, 2, i + 1 < 10 ? 1u : 0u);
            }
            setReg(ctx, 17, 10u);
            setReg(ctx, 18, points + 0xA0u);
            setReg(ctx, 19, points + 0xA4u);
        }
        else
        {
            setReg(ctx, 2, 0x1Fu);
            if (step == 0x1Fu)
            {
                setReg(ctx, 2, g.ld32(menu + 0x270u));
                if (g.ld32(menu + 0x270u) == 0)
                    setReg(ctx, 2, 6u);
                else
                {
                    setReg(ctx, 2, 6u);
                    const uint32_t picked = g.ld32(menu + 0x274u);
                    setReg(ctx, 3, picked);
                    g.st32(menu + 0x270u, 0u);
                    if (picked != 6u)
                    {
                        tellPart(1u);
                        setReg(ctx, 4, menu);
                        callAt(0x1CDBC0u); // ReplaceState11_1CDC18(menu)
                    }
                    setReg(ctx, 2, 0xBu);
                    g.st32(menu + 0x274u, 0xBu);
                }
            }
        }
        const uint32_t range = g.ld32(menu + 0x260u);
        setReg(ctx, 4, range);
        if (range == 0)
            return;
        setReg(ctx, 2, g.ld32(menu + 0x270u));
        if (g.ld32(menu + 0x270u) != 0)
            return;
        setReg(ctx, 5, step);
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
    };
    body();

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xB0u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_001cd678

// ===== 0x1CD870 Ctor6A00B0 (was 001cd870_Ctor6A00B0.cpp) =====
// 0x1CD870 Ctor6A00B0(obj, data): constructor: 0x1AE5A0(obj, data) (the base class); obj+0x260..+0x270 and
// +0x290..+0x298 = 0, +0x258 = 0x6A00B0 (its table), +0x274 = 11; obj+0x260 = 0x1B6D10(0x2023C0(0x1C, 2)) (a new
// part); fills the 0x18 bytes at +0x278 with 11; reads the string parameter 0x6A00A0 of data into a cleared 0x80-byte
// buffer on the stack (0x197CB0(data, name, buf, 0x80); 0xB0-byte frame, return address at +0x80, s1 at +0x90, s0 at
// +0xA0) and, when it is not empty, obj+0x268 = 0x206D58(buf, 0). Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001cd870 {
PS2X_DECOMP(0x1CD870, Ctor6A00B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0xB0);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0xA0), s[0]);
    g.st64(f.at(0xA8), s[1]);
    g.st64(f.at(0x90), s[2]);
    g.st64(f.at(0x98), s[3]);
    g.st64(f.at(0x80), reg64(ctx, 31));
    setReg64(ctx, 16, data);
    setReg64(ctx, 17, obj64);
    call(rdram, ctx, runtime, 0x1AE5A0u);
    for (const uint32_t off : {0x260u, 0x264u, 0x268u, 0x26Cu, 0x270u, 0x290u, 0x294u, 0x298u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x6A00B0u);
    g.st32(obj + 0x274u, 0xBu);
    setReg(ctx, 2, 0xBu);
    setReg(ctx, 3, 0x6A00B0u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2u});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1B6D10u);
    g.st32(obj + 0x260u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x278u, 0xBu, 0x18u});
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0), 0u, 0x80u});
    setReg64(ctx, 4, data);
    setReg(ctx, 5, 0x6A00A0u);
    setReg(ctx, 6, f.at(0));
    setReg(ctx, 7, 0x80u);
    call(rdram, ctx, runtime, 0x197CB0u);
    const uint32_t first = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(f.at(0)))));
    setReg(ctx, 3, first);
    setReg(ctx, 4, f.at(0));
    if (first != 0)
    {
        call(rdram, ctx, runtime, 0x206D58u, {f.at(0), 0u});
        g.st32(obj + 0x268u, reg(ctx, 2));
    }
    std::memcpy(&ctx->r[16], s, 32);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001cd870

// ===== 0x1CD940 Dtor6A00B0 (was 001cd940_Dtor6A00B0.cpp) =====
// 0x1CD940 Dtor6A00B0(obj, flags): destructor: obj+0x258 = 0x6A00B0 (its table); if obj+0x260 is set, 0x1B6D68(it, 3)
// and it is cleared; if obj+0x268 is set, 0x2022E0(it) (frees it) and it is cleared; then 0x1AEEA0(obj, flags) (the
// base class).
#include "ps2x_decomp.h"
namespace fn_001cd940 {
PS2X_DECOMP(0x1CD940, Dtor6A00B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A00B0u);
    g.st32(obj + 0x258u, 0x6A00B0u);
    const uint32_t a = g.ld32(obj + 0x260u);
    setReg(ctx, 4, a);
    if (a != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {a, 3u});
        g.st32(obj + 0x260u, 0);
    }
    const uint32_t b = g.ld32(obj + 0x268u);
    setReg(ctx, 4, b);
    if (b != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u);
        g.st32(obj + 0x268u, 0);
    }
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
} // namespace fn_001cd940

// ===== 0x1CD9B0 Reset44SlotsThen1CDCC8 (was 001cd9b0_Reset44SlotsThen1CDCC8.cpp) =====
// 0x1CD9B0 Reset44SlotsThen1CDCC8(obj, ...): 0x1AEF80(obj, ...) (the base class); if obj+0x260 is set, 0x1B6DF0(it,
// 4); then in the object h at obj+0x44 (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C and
// +0x1D0 = 0; then 0x1CDCC8(obj).
#include "ps2x_decomp.h"
namespace fn_001cd9b0 {
PS2X_DECOMP(0x1CD9B0, Reset44SlotsThen1CDCC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x1AEF80u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    setReg(ctx, 5, 4);
    if (part != 0)
        call(rdram, ctx, runtime, 0x1B6DF0u);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 0);
    const uint32_t h = g.ld32(obj + 0x44u);
    g.st32(h + 0x1D0u, 0);
    setReg(ctx, 2, h);
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, 8); // the loop count left in a1
    call(rdram, ctx, runtime, 0x1CDCC8u);
    retVoid(ctx);
}
} // namespace fn_001cd9b0

// ===== 0x1CDA30 Vcall264AndSet44Slots (was 001cda30_Vcall264AndSet44Slots.cpp) =====
// 0x1CDA30 Vcall264AndSet44Slots(obj): obj+0x20 = 0. With h = the word at obj+0x264: calls the virtual function in
// the slot at +0x40 (if obj+0x294 is set) or +0x48 (if not) of h's table (word at h+0x34): {s16 this-adjust,
// function}, as fn(h + adjust, h). Then in the object at obj+0x44 (read again for each store) the words at
// +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 = 1. Returns that object (from the store before the last).
#include "ps2x_decomp.h"
namespace fn_001cda30 {
PS2X_DECOMP(0x1CDA30, Vcall264AndSet44Slots, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 5, h);
    const uint32_t slot = g.ld32(obj + 0x294u) != 0 ? 0x40u : 0x48u;
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + slot));
    const uint32_t fn = g.ld32(table + slot + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    const uint32_t part = g.ld32(obj + 0x44u);
    g.st32(part + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    ret(ctx, part);
}
} // namespace fn_001cda30

// ===== 0x1CDAD0 Enable268RefCount (was 001cdad0_Enable268RefCount.cpp) =====
// 0x1CDAD0 Enable268RefCount(obj, on): 0x1AF2B8(obj, on) (the base class); if obj+0x268 is set, obj+0x26C =
// 0x1B44D0(it) and, when that is not 0, its count at +0x54 goes up by 1 (on) or down by 1 (off); then if obj+0x260
// is set, 0x1B6D90(it, on).
#include "ps2x_decomp.h"
namespace fn_001cdad0 {
PS2X_DECOMP(0x1CDAD0, Enable268RefCount, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AF2B8u);
    const uint32_t key = g.ld32(obj + 0x268u);
    setReg(ctx, 4, key);
    if (key != 0)
    {
        call(rdram, ctx, runtime, 0x1B44D0u);
        const uint32_t ref = reg(ctx, 2);
        setReg64(ctx, 3, reg64(ctx, 2));
        g.st32(obj + 0x26Cu, ref);
        if (ref != 0)
        {
            const uint32_t count = g.ld32(ref + 0x54u) + (on != 0 ? 1u : 0xFFFFFFFFu);
            setReg(ctx, 2, count);
            g.st32(ref + 0x54u, count);
        }
    }
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    if (part != 0)
    {
        setReg64(ctx, 5, on);
        call(rdram, ctx, runtime, 0x1B6D90u);
    }
    retVoid(ctx);
}
} // namespace fn_001cdad0

// ===== 0x1CDB50 SetField264_1CDB50 (was 001cdb50_SetField264_1CDB50.cpp) =====
// 0x1CDB50 SetField264_1CDB50(obj, value): obj->+0x264 = value (a menu vtable setter).
#include "ps2x_decomp.h"
namespace fn_001cdb50 {
PS2X_DECOMP(0x1CDB50, SetField264_1CDB50, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001cdb50

// ===== 0x1CDB58 TimerAt298Sets294 (was 001cdb58_TimerAt298Sets294.cpp) =====
// 0x1CDB58 TimerAt298Sets294(obj, step): while the flag at obj+0x290 is set, the float timer at obj+0x298 += step+4
// (float); once it reaches 1.0, obj+0x294 = 1, the flag is cleared and 0x1AFB78(word at obj+0x44, 1, 1). Returns the
// flag (0 when clear) or, when it fired, what 0x1AFB78 returned (f0 = step+4).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001cdb58 {
PS2X_DECOMP(0x1CDB58, TimerAt298Sets294, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, obj);
    const uint32_t flag = g.ld32(obj + 0x290u);
    setReg(ctx, 2, flag);
    if (flag == 0)
    {
        retVoid(ctx);
        return;
    }
    const float step = g.ldf(arg(ctx, 1) + 4u);
    const float t = FPU_ADD_S(g.ldf(obj + 0x298u), step);
    ctx->f[0] = step;
    ctx->f[1] = t;
    ctx->f[2] = 1.0f;
    const bool fire = setCC(ctx, FPU_C_LE_S(1.0f, t));
    g.stf(obj + 0x298u, t);
    if (fire)
    {
        const uint32_t target = g.ld32(obj + 0x44u);
        g.st32(obj + 0x294u, 1);
        g.st32(obj + 0x290u, 0);
        call(rdram, ctx, runtime, 0x1AFB78u, {target, 1u, 1u});
    }
    retVoid(ctx);
}
} // namespace fn_001cdb58

// ===== 0x1CDBC0 ReplaceState11_1CDC18 (was 001cdbc0_ReplaceState11_1CDC18.cpp) =====
// 0x1CDBC0 ReplaceState11_1CDC18(obj): looks through the 6 states at obj+0x278 for the first 11: it becomes the
// word at obj+0x274 and, unless it was the last state, that is all (returns it). Otherwise (no 11, or only the last)
// 0x1CDC18(obj) runs.
#include "ps2x_decomp.h"
namespace fn_001cdbc0 {
PS2X_DECOMP(0x1CDBC0, ReplaceState11_1CDC18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kStates = 0x278u, kNew = 0x274u, kCount = 6, kWanted = 11;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 6, kCount - 1);
    setReg(ctx, 7, kWanted);
    for (uint32_t k = 0; k < kCount; ++k)
    {
        const uint32_t state = obj + kStates + k * 4u;
        if (g.ld32(state) != kWanted)
            continue;
        const uint32_t v = g.ld32(obj + kNew);
        g.st32(state, v);
        if (k != kCount - 1)
        {
            setReg(ctx, 5, k);
            ret(ctx, v);
            return;
        }
        break;
    }
    setReg(ctx, 5, kCount);
    call(rdram, ctx, runtime, 0x1CDC18u);
    retVoid(ctx);
}
} // namespace fn_001cdbc0

// ===== 0x1CDC18 CheckSlots278ThenVcall (was 001cdc18_CheckSlots278ThenVcall.cpp) =====
// 0x1CDC18 CheckSlots278ThenVcall(obj): the six words at obj+0x278..+0x28C are compared with the six at 0x6A0268. If
// all match: obj+0x290 = 1 and the virtual function in the slot at +0x50 of the table (word at h+0x34) of h = word at
// obj+0x264: {s16 this-adjust, function at +0x54} is called as fn(h + adjust, 2, h). If not: fn(h + adjust, 3, h),
// then 0x1CDCC8(obj).
#include "ps2x_decomp.h"
namespace fn_001cdc18 {
PS2X_DECOMP(0x1CDC18, CheckSlots278ThenVcall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    bool same = true;
    for (uint32_t i = 0; i < 6; ++i)
        if (g.ld32(obj + 0x278u + i * 4u) != g.ld32(0x6A0268u + i * 4u))
            same = false;
    if (same)
        g.st32(obj + 0x290u, 1);
    setReg(ctx, 7, same ? 1u : 0u); // the loop's match flag, left in a3
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 6, h);
    setReg(ctx, 5, same ? 2u : 3u);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    if (!same)
    {
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x1CDCC8u);
    }
    retVoid(ctx);
}
} // namespace fn_001cdc18

// ===== 0x1CDCC8 ResetSlots278To11 (was 001cdcc8_ResetSlots278To11.cpp) =====
// 0x1CDCC8 ResetSlots278To11(obj): the six words obj+0x278..+0x28C = 11 (last first), +0x290..+0x298 = 0. v0 =
// obj+0x274, as the loop leaves it.
#include "ps2x_decomp.h"
namespace fn_001cdcc8 {
PS2X_DECOMP(0x1CDCC8, ResetSlots278To11, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < 6; ++i)
        g.st32(obj + 0x28C - i * 4, 11);
    g.st32(obj + 0x298, 0);
    g.st32(obj + 0x294, 0);
    g.st32(obj + 0x290, 0);
    ret(ctx, obj + 0x274);
}
} // namespace fn_001cdcc8

// ===== 0x1CDD00 ConstructColourMenu_1CDD00 (was 001cdd00_ConstructColourMenu_1CDD00.cpp) =====
// 0x1CDD00 ConstructColourMenu(obj, reader): constructor of a menu object with colour texts. After the base
// constructor (0x1AE5A0) it sets the vtable +0x258 = 0x6A0380, clears its fields, and makes the range +0x260 (a
// 0x1C-byte block from 0x2023C0, InitRange2_446 0x1B6D10). The 16 bytes at +0x2E8, the 20 at +0x2A0 and the 16 at
// +0x2C8 are cleared (memset 0x3124F4). From the reader it copies the texts 0x6A0350 / 60 / 70 into +0x290 / +0x298 /
// +0x2F8, the five keyed by 0x339988.. into +0x2A0.. and the four keyed by 0x3399B0.. into +0x2C8.. (DuplicateString
// 0x206D58, left as they are when empty), each read into a cleared 0x80-byte buffer (ReadQuotedText 0x197CB0). Then
// four colours keyed by 0x3399A0.. (ReadQuotedNumber 0x197DC8, -1 when missing) go into +0x2E8.. as bytes, high byte
// first. Returns obj.
#include "ps2x_decomp.h"
namespace fn_001cdd00 {
PS2X_DECOMP(0x1CDD00, ConstructColourMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{17, 0x110}, {16, 0x120}, {18, 0x100}, {19, 0xF0}, {20, 0xE0},
                              {21, 0xD0},  {22, 0xC0},  {23, 0xB0},  {30, 0xA0}, {31, 0x90}};
    g.st32(sp + 0x84u, reader);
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
    // a copy of the text under key into to, unless it is empty
    const auto copyText = [&](uint32_t key, uint32_t to) {
        args({sp, 0u, 0x80u});
        callAt(kMemset);
        args({reader, key, sp, 0x80u});
        callAt(0x197CB0u); // ReadQuotedText
        setReg(ctx, 4, sp);
        if (static_cast<int8_t>(g.ld8(sp)) != 0)
        {
            args({sp, 0u});
            g.st32(to, callAt(0x206D58u)); // DuplicateString
        }
    };

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    for (uint32_t off : {0x260u, 0x264u, 0x268u, 0x280u, 0x288u, 0x290u, 0x294u, 0x29Cu, 0x2F8u, 0x2FCu})
        g.st32(obj + off, 0u);
    g.st32(obj + 0x258u, 0x6A0380u);
    args({0x1Cu, 2u});
    const uint32_t block = callAt(0x2023C0u);
    args({block});
    g.st32(obj + 0x260u, callAt(0x1B6D10u)); // InitRange2_446
    args({obj + 0x2E8u, 0u, 0x10u});
    callAt(kMemset);
    args({obj + 0x2A0u, 0u, 0x14u});
    callAt(kMemset);
    args({obj + 0x2C8u, 0u, 0x10u});
    callAt(kMemset);
    copyText(0x6A0350u, obj + 0x290u);
    copyText(0x6A0360u, obj + 0x298u);
    copyText(0x6A0370u, obj + 0x2F8u);
    g.st32(sp + 0x8Cu, obj + 0x2E8u);
    g.st32(sp + 0x88u, sp + 0x80u);
    for (uint32_t i = 0; i < 5u; ++i)
        copyText(g.ld32(0x339988u + 4u * i), obj + 0x2A0u + 4u * i);
    for (uint32_t i = 0; i < 4u; ++i)
        copyText(g.ld32(0x3399B0u + 4u * i), obj + 0x2C8u + 4u * i);
    for (uint32_t i = 0; i < 4u; ++i)
    {
        g.st32(sp + 0x80u, ~0u);
        args({reader, g.ld32(0x3399A0u + 4u * i), sp + 0x80u});
        callAt(0x197DC8u); // ReadQuotedNumber
        const uint32_t colour = g.ld32(sp + 0x80u);
        g.st8(obj + 0x2E8u + 4u * i, static_cast<uint8_t>(colour >> 24));
        g.st8(obj + 0x2E9u + 4u * i, static_cast<uint8_t>(colour >> 16));
        g.st8(obj + 0x2EAu + 4u * i, static_cast<uint8_t>(colour >> 8));
        g.st8(obj + 0x2EBu + 4u * i, static_cast<uint8_t>(colour));
    }
    return finish(obj);
}
} // namespace fn_001cdd00

// ===== 0x1CE010 DestroyIconMenu_1CE010 (was 001ce010_DestroyIconMenu_1CE010.cpp) =====
// 0x1CE010 DestroyIconMenu(menu, flags): destructor of an icon menu. Sets the vtable +0x258 = 0x6A0380, destroys the
// range +0x260 (DeletingDtor_1B6D68 with 3) and deletes (OperatorDelete 0x2022E0) the buffers +0x290, +0x298,
// +0x2F8, the five at +0x2A0..+0x2B0 and the four at +0x2C8..+0x2D4, clearing each. Ends with the base destructor
// (Destroy_1AEEA0 with menu, flags), whose answer it returns.
#include "ps2x_decomp.h"
namespace fn_001ce010 {
PS2X_DECOMP(0x1CE010, DestroyIconMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const int saves[6][2] = {{17, 0x40}, {20, 0x10}, {16, 0x50}, {18, 0x30}, {19, 0x20}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto drop = [&](uint32_t field) {
        const uint32_t p = g.ld32(field);
        setReg(ctx, 4, p);
        if (p == 0)
            return;
        callAt(0x2022E0u); // OperatorDelete
        g.st32(field, 0u);
    };
    setReg(ctx, 17, menu);
    setReg64(ctx, 20, flags);

    g.st32(menu + 0x258u, 0x6A0380u);
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    if (range != 0)
    {
        setReg(ctx, 5, 3u);
        callAt(0x1B6D68u); // DeletingDtor_1B6D68
        g.st32(menu + 0x260u, 0u);
    }
    drop(menu + 0x290u);
    drop(menu + 0x298u);
    setReg(ctx, 19, menu + 0x2C8u);
    drop(menu + 0x2F8u);
    for (uint32_t i = 0; i < 5u; ++i)
    {
        setReg(ctx, 16, menu + 0x2A0u + 4u * i);
        setReg(ctx, 18, 3u - i);
        drop(menu + 0x2A0u + 4u * i);
    }
    for (uint32_t i = 0; i < 4u; ++i)
    {
        setReg(ctx, 16, menu + 0x2C8u + 4u * i);
        setReg(ctx, 18, 2u - i);
        drop(menu + 0x2C8u + 4u * i);
    }
    setReg(ctx, 4, menu);
    setReg64(ctx, 5, flags);
    const uint32_t v0 = callAt(0x1AEEA0u); // Destroy_1AEEA0
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, v0);
}
} // namespace fn_001ce010

// ===== 0x1CE120 HoldIconResources_1CE120 (was 001ce120_HoldIconResources_1CE120.cpp) =====
// 0x1CE120 HoldIconResources(menu, hold): holds (hold != 0) or releases (hold == 0) everything an icon menu uses.
// It runs ForEachChild6C_1AF2B8(menu, hold), holds the range +0x260 (Hold_1B6D90), and then looks up each named
// resource (FindResource_1B44D0): +0x290 into +0x294, +0x298 into +0x29C, +0x2F8 into +0x2FC, the five names
// +0x2A0..+0x2B0 into +0x2B4..+0x2C4 and the four names +0x2C8..+0x2D4 into +0x2D8..+0x2E4. Each found resource's
// use count +0x54 goes up by one when holding and down by one when releasing.
#include "ps2x_decomp.h"
namespace fn_001ce120 {
PS2X_DECOMP(0x1CE120, HoldIconResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), hold = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x40}, {20, 0x20}, {16, 0x60}, {17, 0x50}, {19, 0x30}, {21, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 18, menu);
    setReg(ctx, 20, hold);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    // looks up the name in a0 and stores the resource at slot, counting its use up or down
    const auto take = [&](uint32_t slot) {
        const uint32_t res = callAt(0x1B44D0u); // FindResource_1B44D0
        setReg(ctx, 3, res);
        g.st32(slot, res);
        if (res == 0)
            return;
        uint32_t uses = g.ld32(res + 0x54u);
        uses = hold != 0 ? uses + 1u : uses - 1u;
        setReg(ctx, 2, uses);
        g.st32(res + 0x54u, uses);
    };

    callAt(0x1AF2B8u); // ForEachChild6C_1AF2B8(menu, hold)
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    if (range != 0)
    {
        setReg(ctx, 5, hold);
        callAt(0x1B6D90u); // Hold_1B6D90(range, hold)
    }
    static const uint32_t named[][2] = {{0x290u, 0x294u}, {0x298u, 0x29Cu}, {0x2F8u, 0x2FCu}};
    for (const auto &n : named)
    {
        const uint32_t name = g.ld32(menu + n[0]);
        setReg(ctx, 4, name);
        if (name != 0)
            take(menu + n[1]);
    }
    setReg(ctx, 21, menu + 0x2C8u);
    setReg(ctx, 19, 0xFFFFFFFFu); // five names, counted 4 down to -1
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t name = g.ld32(menu + 0x2A0u + 4u * i);
        setReg(ctx, 2, name);
        setReg(ctx, 4, name);
        if (name != 0)
            take(menu + 0x2B4u + 4u * i);
    }
    setReg(ctx, 16, menu + 0x2C8u + 16u);
    setReg(ctx, 17, menu + 0x2D8u + 16u);
    setReg(ctx, 18, 0xFFFFFFFFu);
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t name = g.ld32(menu + 0x2C8u + 4u * i);
        setReg(ctx, 2, name);
        setReg(ctx, 4, name);
        if (name != 0)
            take(menu + 0x2D8u + 4u * i);
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_001ce120

// ===== 0x1CE2E0 DrawLockMenu_1CE2E0 (was 001ce2e0_DrawLockMenu_1CE2E0.cpp) =====
// 0x1CE2E0 DrawLockMenu_1CE2E0(menu, view): draws a lock of five dials and four buttons (sprite 0x6A0490, scale
// 1 / view+0x80). Each dial i not in state 5 (+0x26C[i]) draws its frame (texture +0x2B4[i], quad 0x6A04E8 + 0x30 *
// i) and its face (texture +0x29C, quad at +0x20 of the same entry with height +0x2C, sprite +0x2E8 + 4 * state).
// Each button (0x14-byte entries at 0x6A0498) under the marker +0x260 (its damped rectangle, Call1B70F0IfSet) is
// lit (texture +0x2D8[i]) at its own place. With +0x268 the menu's own quad is drawn with texture +0x2FC; with
// +0x280 the picked face (sprite +0x2E8 + 4 * +0x284, texture +0x294) is drawn 25 x 25 on the marker. Last the
// marker is drawn (DrawMarker_1B6E38).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001ce2e0 {
PS2X_DECOMP(0x1CE2E0, DrawLockMenu_1CE2E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x300);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x2A0}, {18, 0x290}, {20, 0x270}, {21, 0x260}, {22, 0x250}, {23, 0x240}, {30, 0x230}, {16, 0x2B0}, {19, 0x280}};
    static const struct { int reg; uint32_t at; } fsaves[] = {{24, 0x2E0}, {21, 0x2C8}, {20, 0x2C0}, {26, 0x2F0}, {25, 0x2E8}, {23, 0x2D8}, {22, 0x2D0}};
    const uint64_t menuReg = reg64(ctx, 4);
    const uint32_t menu = arg(ctx, 0);
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    std::memcpy(mem(rdram, frame.at(0x220u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t sprite = 0x6A0490u, dials = 0x6A04E8u, buttons = 0x6A0498u;
    const uint32_t quad = sp + 0x10u;
    setReg64(ctx, 17, menuReg);
    setReg(ctx, 20, 0u);
    setReg(ctx, 30, 0x6A0000u);
    g.st32(sp + 0x210u, arg(ctx, 1));
    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    ctx->f[21] = 0.0f;
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[0] = 1.0f;
    g.st32(sp + 0x214u, sp + 0x14u);
    setReg(ctx, 22, quad);
    setReg(ctx, 21, quad);
    g.st32(sp + 0x218u, sp + 0x18u);
    ctx->f[20] = 1.0f;
    g.st32(sp + 0x21Cu, sp + 0x1Cu);
    const uint32_t view = g.ld32(sp + 0x210u);
    ctx->f[1] = g.ldf(view + 0x80u);
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[24] = scale;
    setReg(ctx, 18, dials);
    setReg(ctx, 23, 0x730FC8u);

    // SetSpriteQuad_1B38A8(at, sprite, mode) for the rectangle (x, y, w, h) with the usual scale, then the hook
    const auto drawQuad = [&](uint32_t at, uint32_t spriteAt, uint32_t mode, float x, float y, float w, float h) {
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = scale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp, 1.0f);
        g.stf(sp + 8u, 1.0f);
        ctx->f[12] = x, ctx->f[13] = y, ctx->f[14] = w, ctx->f[15] = h;
        setReg(ctx, 4, at);
        setReg(ctx, 5, spriteAt);
        setReg(ctx, 6, mode);
        callAt(0x1B38A8u);
        setReg(ctx, 4, at);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(at, 4)
    };
    const auto clear = [&](uint32_t at, uint32_t size) {
        setReg(ctx, 4, at);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, size);
        callAt(0x3124F4u); // memset(at, 0, size)
    };

    for (uint32_t i = 0; i < 5; ++i)
    {
        setReg(ctx, 20, i);
        setReg(ctx, 2, menu + 0x26Cu);
        const uint32_t stateAt = menu + 0x26Cu + 4u * i;
        setReg(ctx, 4, 4u * i);
        setReg(ctx, 19, stateAt);
        setReg(ctx, 3, 5u);
        setReg(ctx, 2, g.ld32(stateAt));
        if (g.ld32(stateAt) == 5u)
        {
            setReg(ctx, 2, menu + 4u * i);
            continue;
        }
        setReg(ctx, 4, g.ld32(menu + 4u * i + 0x2B4u));
        callAt(0x1B4010u); // Submit_1B4010(frame texture)
        clear(quad, 0x100u);
        const uint32_t off = mult(i, 0x30u);
        setReg(ctx, 16, off);
        const uint32_t entry = dials + off;
        setReg(ctx, 2, entry);
        setReg(ctx, 3, entry);
        setReg(ctx, 7, entry);
        setReg(ctx, 8, entry);
        drawQuad(quad, sprite, 1u, g.ldf(entry), g.ldf(entry + 4u), g.ldf(entry + 8u), g.ldf(entry + 0xCu));
        setReg(ctx, 4, g.ld32(menu + 0x29Cu));
        callAt(0x1B4010u); // Submit_1B4010(face texture)
        const uint32_t faceSprite = menu + (g.ld32(stateAt) << 2) + 0x2E8u;
        setReg(ctx, 2, entry);
        setReg(ctx, 3, entry);
        setReg(ctx, 16, entry);
        drawQuad(quad, faceSprite, 1u, g.ldf(entry + 0x20u), g.ldf(entry + 0x24u), g.ldf(entry + 0x28u), g.ldf(entry + 0x2Cu));
    }
    setReg(ctx, 20, 5u);
    setReg(ctx, 2, menu + 0x26Cu);

    setReg(ctx, 2, 0x6A0000u);
    ctx->f[26] = 0.0f;
    setReg(ctx, 30, buttons);
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[25] = 1.0f;
    setReg(ctx, 19, quad);
    const uint32_t lit = sp + 0x110u;
    setReg(ctx, 18, lit);
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t entry = buttons + 0x14u * i;
        setReg(ctx, 20, i);
        setReg(ctx, 23, entry + 0xCu);
        setReg(ctx, 16, entry);
        setReg(ctx, 21, 0x14u * i);
        clear(quad, 0x10u);
        setReg(ctx, 2, entry);
        const float x = g.ldf(entry), y = g.ldf(entry + 4u), h = g.ldf(entry + 0xCu), w = g.ldf(entry + 8u);
        ctx->f[23] = x, ctx->f[21] = y, ctx->f[22] = h, ctx->f[20] = w;
        setReg(ctx, 4, quad);
        setReg(ctx, 5, g.ld32(sp + 0x214u));
        setReg(ctx, 7, g.ld32(sp + 0x21Cu));
        setReg(ctx, 6, g.ld32(sp + 0x218u));
        g.stf(sp + 0x10u, x);
        g.stf(sp + 0x14u, y);
        g.stf(sp + 0x18u, w);
        g.stf(sp + 0x1Cu, h);
        callAt(0x1B3680u); // DampFloats4_1B22E8(&x, &y, &w, &h)
        setReg(ctx, 4, g.ld32(menu + 0x260u));
        setReg(ctx, 5, quad);
        const uint64_t under = callAt(0x1B70C8u); // Call1B70F0IfSet(marker, rect)
        setReg(ctx, 2, i << 2);
        if (under != 0)
        {
            setReg(ctx, 2, menu + (i << 2));
            setReg(ctx, 4, g.ld32(menu + (i << 2) + 0x2D8u));
            callAt(0x1B4010u); // Submit_1B4010(lit texture)
            clear(lit, 0x100u);
            setReg(ctx, 2, 0x6A0000u);
            drawQuad(lit, sprite, 1u, ctx->f[23], ctx->f[21], ctx->f[20], ctx->f[22]);
        }
    }
    setReg(ctx, 20, 4u);
    setReg(ctx, 23, buttons + 0x50u + 0xCu);
    setReg(ctx, 16, buttons + 0x50u);
    setReg(ctx, 21, 0x50u);

    setReg(ctx, 2, g.ld32(menu + 0x268u));
    if (g.ld32(menu + 0x268u) != 0)
    {
        setReg(ctx, 4, g.ld32(menu + 0x2FCu));
        callAt(0x1B4010u); // Submit_1B4010(menu texture)
        clear(quad, 0x100u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 1.0f;
        setReg(ctx, 2, 0x730000u);
        drawQuad(quad, sprite, 1u, g.ldf(menu), g.ldf(menu + 4u), g.ldf(menu + 8u), g.ldf(menu + 0xCu));
    }
    setReg(ctx, 2, g.ld32(menu + 0x280u));
    if (g.ld32(menu + 0x280u) != 0)
    {
        setReg(ctx, 4, g.ld32(menu + 0x294u));
        callAt(0x1B4010u); // Submit_1B4010(picked texture)
        const uint32_t marker = g.ld32(menu + 0x260u);
        setReg(ctx, 16, marker);
        clear(quad, 0x100u);
        setReg(ctx, 2, 0x730000u);
        setReg(ctx, 1, 0x41C80000u);
        ctx->f[1] = 12.5f;
        ctx->f[0] = 1.0f;
        const float y = sub_s(g.ldf(marker + 4u), 12.5f);
        const float x = sub_s(g.ldf(marker), 12.5f);
        drawQuad(quad, menu + (g.ld32(menu + 0x284u) << 2) + 0x2E8u, 0u, x, y, 25.0f, 25.0f);
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, g.ld32(sp + 0x210u));
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x220u)), 8);
    retVoid(ctx);
}
} // namespace fn_001ce2e0

// ===== 0x1CE720 ScrollLockMenu_1CE720 (was 001ce720_ScrollLockMenu_1CE720.cpp) =====
// 0x1CE720 ScrollLockMenu_1CE720(menu, step, amount f12): input of the lock drawn by DrawLockMenu_1CE2E0 (four
// buttons of 0x14 bytes at 0x6A0498 with their face +0x10; five dials of 0x30 bytes at 0x6A04E8 with their place at
// +0x10 and reach at +0x18; dial states +0x26C; a face held +0x280 with the face +0x284, 5 for none; part +0x264 told
// through its method +0x50). Nothing happens once the lock is open (+0x268).
// - Step 3 with a face held drops it (+0x280 = 0, +0x284 = 5, part told 0) and ends there; otherwise the step goes
//   to the slot first (UseSlot_1AE9B0(menu, step, amount)).
// - Step 1 with a face held drops it the same way and ends.
// - Step 0 with nothing held: the first button under the marker (+0x260, its damped rectangle, Call1B70F0IfSet)
//   gives its face (+0x280 = 1, +0x284 = face, part told 0) and ends; otherwise the first dial within reach of the
//   marker (DampPair_1B22E8, V2dLength24EAD0) that is not in state 5 is picked up: its face is held, the dial goes
//   to state 5 and the part is told 1, and it ends.
// - Step 0 with a face held: a button under the marker showing the same face takes it back (part told 0, nothing
//   held) and ends. Otherwise each dial within reach gets the face: SetSlotIfState5_1CED80(menu, face, dial) and,
//   when that took it, the part is told 1 and nothing is held; else SetSlot26CAfterVcall264_1CEDB0(menu, face,
//   dial); CheckSlots26CThenVcall_1CEE28(menu) runs after either.
// Steps that do not end on the way scroll the marker (Scroll_1B6F20(marker, step, amount)) when there is one.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001ce720 {
PS2X_DECOMP(0x1CE720, ScrollLockMenu_1CE720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t menuReg = reg64(ctx, 4), stepReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0xC0}, {30, 0x50}, {16, 0xD0}, {18, 0xB0}, {19, 0xA0}, {20, 0x90}, {21, 0x80}, {22, 0x70}, {23, 0x60}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xE0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[31], 8);
    setReg64(ctx, 17, menuReg);
    setReg64(ctx, 30, stepReg);
    ctx->f[20] = amount;
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const uint32_t buttons = 0x6A0498u, buttonsEnd = 0x6A04E8u, places = 0x6A04F8u;

    // tells the part +0x264 (its method +0x50) with a1 = what
    const auto tellPart = [&](uint32_t what) {
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        setReg(ctx, 5, what);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u));
    };
    // drops the held face: nothing held, part told 0
    const auto drop = [&]() {
        g.st32(menu + 0x280u, 0u);
        g.st32(menu + 0x284u, 5u);
        tellPart(0u);
    };
    // whether the button rectangle at entry (damped, DampFloats4_1B22E8) holds the marker
    const auto buttonUnderMarker = [&](uint32_t entry) {
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x10u);
        callAt(0x3124F4u); // memset(rect, 0, 16)
        const float x = g.ldf(entry), y = g.ldf(entry + 4u), w = g.ldf(entry + 8u), h = g.ldf(entry + 0xCu);
        ctx->f[3] = x, ctx->f[2] = y, ctx->f[1] = w, ctx->f[0] = h;
        setReg(ctx, 4, sp);
        setReg(ctx, 5, sp + 4u);
        setReg(ctx, 6, sp + 8u);
        setReg(ctx, 7, sp + 0xCu);
        g.stf(sp, x);
        g.stf(sp + 4u, y);
        g.stf(sp + 8u, w);
        g.stf(sp + 0xCu, h);
        callAt(0x1B3680u); // DampFloats4_1B22E8(&x, &y, &w, &h)
        setReg(ctx, 4, g.ld32(menu + 0x260u));
        setReg(ctx, 5, sp);
        return callAt(0x1B70C8u) != 0; // Call1B70F0IfSet(marker, rect)
    };
    // whether the marker is within reach of the dial place at place (x, y as one 64-bit value; reach at +8)
    const auto dialInReach = [&](uint32_t place, uint32_t copyAt) {
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 8u);
        callAt(0x3124F4u); // memset(delta, 0, 8)
        g.stu64(copyAt, g.ldu64(place));
        const uint64_t lo = g.ld32(copyAt), hi = g.ld32(copyAt + 4u);
        setReg64(ctx, 2, lo);
        setReg64(ctx, 4, hi << 32 | lo);
        callAt(0x1B37C0u); // DampPair_1B22E8(x, y as one 64-bit value)
        const uint64_t pair = reg64(ctx, 2);
        setReg64(ctx, 3, pair & 0xFFFFFFFFu);
        setReg64(ctx, 2, pair >> 32);
        g.st32(sp + 0x10u, static_cast<uint32_t>(pair));
        g.st32(sp + 0x14u, static_cast<uint32_t>(pair >> 32));
        const uint32_t marker = g.ld32(menu + 0x260u);
        setReg(ctx, 2, marker);
        ctx->f[2] = g.ldf(sp + 0x14u);
        ctx->f[1] = sub_s(g.ldf(marker), g.ldf(sp + 0x10u));
        g.stf(sp, ctx->f[1]);
        ctx->f[0] = sub_s(g.ldf(marker + 4u), ctx->f[2]);
        g.stf(sp + 4u, ctx->f[0]);
        setReg(ctx, 4, sp);
        callAt(0x24EAD0u); // V2dLength24EAD0
        ctx->f[1] = g.ldf(place + 8u);
        return lt_s(ctx->f[0], ctx->f[1]);
    };

    // false: the step ends here; true: the marker is scrolled
    const auto body = [&]() -> bool {
        setReg(ctx, 2, g.ld32(menu + 0x268u));
        if (g.ld32(menu + 0x268u) != 0)
            return false;
        setReg(ctx, 2, 3u);
        if (step == 3u)
        {
            setReg(ctx, 2, g.ld32(menu + 0x280u));
            if (g.ld32(menu + 0x280u) != 0)
            {
                setReg(ctx, 2, 5u);
                drop();
                return false;
            }
            setReg(ctx, 2, 5u);
        }
        setReg64(ctx, 4, menuReg);
        setReg64(ctx, 5, stepReg);
        ctx->f[12] = amount;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step, amount)
        setReg(ctx, 2, 1u);
        if (step != 0)
        {
            if (step != 1u)
            {
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
            setReg(ctx, 2, g.ld32(menu + 0x280u));
            if (g.ld32(menu + 0x280u) == 0)
            {
                setReg(ctx, 2, 5u);
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
            setReg(ctx, 2, 5u);
            drop();
            return false;
        }
        setReg(ctx, 2, g.ld32(menu + 0x280u));
        if (g.ld32(menu + 0x280u) == 0)
        {
            // nothing held: a button gives its face, or a dial gives up its face
            setReg(ctx, 2, 0x6A0000u);
            setReg(ctx, 21, sp + 4u);
            setReg(ctx, 23, buttons);
            setReg(ctx, 20, sp + 8u);
            setReg(ctx, 19, sp + 0xCu);
            for (uint32_t off = 0; buttons + off < buttonsEnd; off += 0x14u)
            {
                setReg(ctx, 16, buttons + off);
                setReg(ctx, 22, off);
                setReg(ctx, 18, off);
                const bool under = buttonUnderMarker(buttons + off);
                setReg(ctx, 3, 0x6A0000u);
                if (under)
                {
                    tellPart(0u);
                    setReg(ctx, 2, buttons + off);
                    setReg(ctx, 3, 1u);
                    const uint32_t face = g.ld32(buttons + off + 0x10u);
                    setReg(ctx, 4, face);
                    g.st32(menu + 0x280u, 1u);
                    g.st32(menu + 0x284u, face);
                    return false;
                }
                setReg(ctx, 16, buttons + off + 0x14u);
                setReg(ctx, 3, buttonsEnd);
                setReg(ctx, 2, buttons + off + 0x14u < buttonsEnd ? 1u : 0u);
                setReg(ctx, 22, off + 0x14u);
            }
            setReg(ctx, 2, places);
            setReg(ctx, 16, menu + 0x26Cu);
            setReg(ctx, 22, 0u);
            for (uint32_t i = 0; i < 5; ++i)
            {
                const uint32_t place = places + 0x30u * i, stateAt = menu + 0x26Cu + 4u * i;
                setReg(ctx, 21, place);
                setReg(ctx, 19, place + 8u);
                setReg(ctx, 16, stateAt);
                setReg(ctx, 20, stateAt);
                const bool near = dialInReach(place, sp + 0x20u);
                setReg(ctx, 22, i + 1u);
                if (near)
                {
                    const uint32_t state = g.ld32(stateAt);
                    setReg(ctx, 2, state);
                    setReg(ctx, 18, 5u);
                    if (state != 5u)
                    {
                        g.st32(menu + 0x284u, state);
                        tellPart(1u);
                        g.st32(stateAt, 5u);
                        setReg(ctx, 2, 1u);
                        g.st32(menu + 0x280u, 1u);
                        return false;
                    }
                }
                setReg(ctx, 2, i + 1u < 5u ? 1u : 0u);
            }
            setReg(ctx, 21, places + 0xF0u);
            setReg(ctx, 19, places + 0xF8u);
            setReg(ctx, 16, menu + 0x280u);
            setReg(ctx, 20, menu + 0x280u);
            setReg(ctx, 4, g.ld32(menu + 0x260u));
            return true;
        }

        // a face held: give it back to its button, or to the dials in reach
        setReg(ctx, 21, sp + 4u);
        setReg(ctx, 20, sp + 8u);
        setReg(ctx, 18, buttonsEnd);
        setReg(ctx, 19, sp + 0xCu);
        for (uint32_t at = buttons; at < buttonsEnd; at += 0x14u)
        {
            setReg(ctx, 16, at);
            const bool under = buttonUnderMarker(at);
            setReg(ctx, 16, at + 0x14u);
            if (under)
            {
                const uint32_t held = g.ld32(menu + 0x284u);
                setReg(ctx, 3, held);
                setReg(ctx, 2, g.ld32(at + 0x10u));
                if (held == g.ld32(at + 0x10u))
                {
                    tellPart(0u);
                    setReg(ctx, 2, 5u);
                    g.st32(menu + 0x280u, 0u);
                    g.st32(menu + 0x284u, 5u);
                    return false;
                }
            }
            setReg(ctx, 2, at + 0x14u < buttonsEnd ? 1u : 0u);
            if (at + 0x14u < buttonsEnd)
                setReg(ctx, 4, sp);
        }
        setReg(ctx, 2, places);
        setReg(ctx, 16, 0u);
        for (uint32_t i = 0; i < 5; ++i)
        {
            const uint32_t place = places + 0x30u * i;
            setReg(ctx, 19, place);
            setReg(ctx, 18, place + 8u);
            const bool near = dialInReach(place, sp + 0x30u);
            if (near)
            {
                setReg(ctx, 5, g.ld32(menu + 0x284u));
                setReg64(ctx, 4, menuReg);
                setReg(ctx, 6, i);
                const uint64_t took = callAt(0x1CED80u); // SetSlotIfState5_1CED80(menu, face, dial)
                setReg(ctx, 5, 1u);
                if (took != 0)
                {
                    tellPart(1u);
                    setReg(ctx, 2, 5u);
                    g.st32(menu + 0x280u, 0u);
                    g.st32(menu + 0x284u, 5u);
                }
                else
                {
                    setReg(ctx, 5, g.ld32(menu + 0x284u));
                    setReg64(ctx, 4, menuReg);
                    setReg(ctx, 6, i);
                    callAt(0x1CEDB0u); // SetSlot26CAfterVcall264_1CEDB0(menu, face, dial)
                }
                setReg64(ctx, 4, menuReg);
                callAt(0x1CEE28u); // CheckSlots26CThenVcall_1CEE28(menu)
            }
            setReg(ctx, 16, i + 1u);
            setReg(ctx, 18, place + 0x38u);
            setReg(ctx, 2, i + 1u < 5u ? 1u : 0u);
        }
        setReg(ctx, 19, places + 0xF0u);
        setReg(ctx, 4, g.ld32(menu + 0x260u));
        return true;
    };
    if (body())
    {
        const uint32_t marker = static_cast<uint32_t>(reg64(ctx, 4));
        setReg64(ctx, 5, stepReg);
        if (marker != 0)
        {
            ctx->f[12] = amount;
            callAt(0x1B6F20u); // Scroll_1B6F20(marker, step, amount)
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x40u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xE0u));
    retVoid(ctx);
}
} // namespace fn_001ce720

// ===== 0x1CEBC0 Reset44SlotsAndScores (was 001cebc0_Reset44SlotsAndScores.cpp) =====
// 0x1CEBC0 Reset44SlotsAndScores(obj, ...): 0x1AEF80(obj, ...) (the base class); if obj+0x260 is set, 0x1B6DF0(it,
// 4); in the object h at obj+0x44 (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 =
// 0; obj+0x284 = 5, obj+0x288 = obj+0x268 = obj+0x280 = 0, and the five words at obj+0x27C down to obj+0x26C = 5.
// Returns h (from the store before the last).
#include "ps2x_decomp.h"
namespace fn_001cebc0 {
PS2X_DECOMP(0x1CEBC0, Reset44SlotsAndScores, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    setReg(ctx, 5, 4);
    if (part != 0)
        call(rdram, ctx, runtime, 0x1B6DF0u);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    const uint32_t h = g.ld32(obj + 0x44u);
    g.st32(h + 0x2Cu, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 0);
    g.st32(obj + 0x284u, 5);
    g.st32(obj + 0x288u, 0);
    g.st32(obj + 0x268u, 0);
    g.st32(obj + 0x280u, 0);
    for (uint32_t k = 0; k < 5; ++k)
        g.st32(obj + 0x27Cu - k * 4u, 5);
    ret(ctx, h);
}
} // namespace fn_001cebc0

// ===== 0x1CEC70 Vcall264AndSet44Slots_268 (was 001cec70_Vcall264AndSet44Slots_268.cpp) =====
// 0x1CEC70 Vcall264AndSet44Slots_268(obj): obj+0x20 = 0. With h = the word at obj+0x264: calls the virtual function in
// the slot at +0x40 (if obj+0x268 is set) or +0x48 (if not) of h's table (word at h+0x34): {s16 this-adjust,
// function}, as fn(h + adjust, h). Then in the object at obj+0x44 (read again for each store) the words at
// +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 = 1. Returns that object (from the store before the last).
#include "ps2x_decomp.h"
namespace fn_001cec70 {
PS2X_DECOMP(0x1CEC70, Vcall264AndSet44Slots_268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 5, h);
    const uint32_t slot = g.ld32(obj + 0x268u) != 0 ? 0x40u : 0x48u;
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + slot));
    const uint32_t fn = g.ld32(table + slot + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    const uint32_t part = g.ld32(obj + 0x44u);
    g.st32(part + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    ret(ctx, part);
}
} // namespace fn_001cec70

// ===== 0x1CED10 SetField264_1CED10 (was 001ced10_SetField264_1CED10.cpp) =====
// 0x1CED10 SetField264_1CED10(obj, value): obj->+0x264 = value (a menu vtable setter).
#include "ps2x_decomp.h"
namespace fn_001ced10 {
PS2X_DECOMP(0x1CED10, SetField264_1CED10, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001ced10

// ===== 0x1CED18 TimerAt28CFires1AFB78 (was 001ced18_TimerAt28CFires1AFB78.cpp) =====
// 0x1CED18 TimerAt28CFires1AFB78(obj, step): while the flag at obj+0x288 is set, the float timer at obj+0x28C += step+4
// (float); once it reaches 1.3 (0x3FA66666), 0x1AFB78(word at obj+0x44, 1, 1) and the flag is cleared. Returns the flag
// (0 when clear) or, when it fired, what 0x1AFB78 returned (f0 = step+4).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ced18 {
PS2X_DECOMP(0x1CED18, TimerAt28CFires1AFB78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld32(obj + 0x288u);
    setReg(ctx, 2, flag);
    if (flag == 0)
    {
        retVoid(ctx);
        return;
    }
    const float step = g.ldf(arg(ctx, 1) + 4u);
    const float limit = asFloat(0x3FA66666u);
    const float t = FPU_ADD_S(g.ldf(obj + 0x28Cu), step);
    ctx->f[0] = step;
    ctx->f[1] = t;
    ctx->f[2] = limit;
    const bool fire = setCC(ctx, FPU_C_LE_S(limit, t));
    g.stf(obj + 0x28Cu, t);
    if (fire)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
        g.st32(obj + 0x288u, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001ced18

// ===== 0x1CED80 SetSlotIfState5 (was 001ced80_SetSlotIfState5.cpp) =====
// 0x1CED80 SetSlotIfState5(obj, value, i): when word i at obj+0x26C is 5 it becomes value and returns 1; else returns
// 0.
#include "ps2x_decomp.h"
namespace fn_001ced80 {
PS2X_DECOMP(0x1CED80, SetSlotIfState5, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t at = arg(ctx, 0) + 0x26C + (arg(ctx, 2) << 2);
    if (g.ld32(at) != 5)
        return ret(ctx, 0);
    g.st32(at, arg(ctx, 1));
    ret(ctx, 1);
}
} // namespace fn_001ced80

// ===== 0x1CEDB0 SetSlot26CAfterVcall264 (was 001cedb0_SetSlot26CAfterVcall264.cpp) =====
// 0x1CEDB0 SetSlot26CAfterVcall264(obj, value, i): calls the virtual function in the slot at +0x50 of the table (word
// at h+0x34) of h = word at obj+0x264: {s16 this-adjust, function at +0x54}, as fn(h + adjust, 1, i, h). Then p =
// obj+0x26C + i*4: the old word at p goes to obj+0x284, p = value, obj+0x280 = 1. Returns p.
#include "ps2x_decomp.h"
namespace fn_001cedb0 {
PS2X_DECOMP(0x1CEDB0, SetSlot26CAfterVcall264, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), i = arg(ctx, 2);
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 7, h);
    setReg(ctx, 5, 1);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    const uint32_t p = obj + 0x26Cu + (i << 2);
    g.st32(obj + 0x284u, g.ld32(p));
    g.st32(p, value);
    g.st32(obj + 0x280u, 1);
    ret(ctx, p);
}
} // namespace fn_001cedb0

// ===== 0x1CEE28 CheckSlots26CThenVcall (was 001cee28_CheckSlots26CThenVcall.cpp) =====
// 0x1CEE28 CheckSlots26CThenVcall(obj): the five words at obj+0x26C..+0x27C are compared with the words at +0x1C of
// the five 0x30-byte records at 0x6A04E8. If all match: obj+0x268 = 1; the virtual function in the slot at +0x50 of
// the table (word at h+0x34) of h = word at obj+0x264: {s16 this-adjust, function at +0x54}, as fn(h + adjust, 3, h);
// obj+0x288 = 1, obj+0x28C = 0. Returns 1 if they matched, else 0.
#include "ps2x_decomp.h"
namespace fn_001cee28 {
PS2X_DECOMP(0x1CEE28, CheckSlots26CThenVcall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t same = 1;
    for (uint32_t i = 0; i < 5; ++i)
        if (g.ld32(obj + 0x26Cu + i * 4u) != g.ld32(0x6A0504u + i * 0x30u))
            same = 0;
    if (same == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t h = g.ld32(obj + 0x264u);
    g.st32(obj + 0x268u, 1);
    setReg(ctx, 6, h);
    setReg(ctx, 5, 3);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    g.st32(obj + 0x288u, 1);
    g.st32(obj + 0x28Cu, 0);
    ret(ctx, 1);
}
} // namespace fn_001cee28

// ===== 0x1CEEC8 DrawMarkMenu_1CEEC8 (was 001ceec8_DrawMarkMenu_1CEEC8.cpp) =====
// 0x1CEEC8 DrawMarkMenu(menu, view): draws a mark menu (see ScrollMarkMenu 0x1CF078). After ForEach_1AF040 it draws
// the picked mark (index +0x28C) of the thirteen at 0x6A0728 with texture +0x270, then, when +0x284 is set, the
// menu's own quad (+0x0..+0xC) with texture +0x274, both with sprite 0x6A0720 scaled by 1 / view+0x80 and sent with
// CallHook730FF8_4; last a present marker +0x260 is drawn (DrawMarker_1B6E38(marker, view)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001ceec8 {
PS2X_DECOMP(0x1CEEC8, DrawMarkMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x1B0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x170}, {20, 0x140}, {16, 0x180}, {18, 0x160}, {19, 0x150}, {21, 0x130}, {22, 0x120}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0x1A0u), ctx->f[22]);
    g.stf(frame.at(0x198u), ctx->f[21]);
    g.stf(frame.at(0x190u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x110u)), &ctx->r[31], 8);
    setReg(ctx, 17, menu);
    setReg(ctx, 20, view);
    setReg(ctx, 18, 0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u;
    const uint32_t marks = 0x6A0728u, sprite = 0x6A0720u, layer = 0x730FC8u;

    // one quad at the four floats at q, with texture tex
    const auto drawQuad = [&](uint32_t tex, uint32_t q) {
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x100u);
        setReg(ctx, 4, quad);
        callAt(0x3124F4u); // memset(quad, 0, 0x100)
        setReg(ctx, 4, tex);
        callAt(0x1B4010u); // Submit_1B4010(tex)
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[12] = g.ldf(q);
        ctx->f[13] = g.ldf(q + 4u);
        ctx->f[14] = g.ldf(q + 8u);
        ctx->f[15] = g.ldf(q + 0xCu);
        ctx->f[17] = ctx->f[20];
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp, 1.0f);
        g.stf(sp + 8u, 1.0f);
        setReg(ctx, 4, quad);
        setReg(ctx, 5, sprite);
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    };

    setReg(ctx, 21, 0x6A0000u);
    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    ctx->f[22] = 0.0f;
    ctx->f[0] = 1.0f;
    setReg(ctx, 1, 0x3F800000u);
    setReg(ctx, 3, 0x6A0000u);
    ctx->f[1] = g.ldf(view + 0x80u);
    setReg(ctx, 2, 0x730000u);
    setReg(ctx, 19, quad);
    ctx->f[21] = 1.0f;
    ctx->f[20] = div_s(1.0f, ctx->f[1]);
    setReg(ctx, 22, layer);
    for (uint32_t i = 0; i < 13; ++i)
    {
        setReg(ctx, 18, i);
        setReg(ctx, 16, marks + 16u * i);
        setReg(ctx, 2, g.ld32(menu + 0x28Cu));
        if (i == g.ld32(menu + 0x28Cu))
            drawQuad(g.ld32(menu + 0x270u), marks + 16u * i);
        setReg(ctx, 2, i + 1 < 13 ? 1u : 0u);
    }
    setReg(ctx, 18, 13u);
    setReg(ctx, 2, g.ld32(menu + 0x284u));
    setReg(ctx, 16, quad);
    if (g.ld32(menu + 0x284u) != 0)
    {
        setReg(ctx, 2, 0x730000u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 1.0f;
        drawQuad(g.ld32(menu + 0x274u), menu);
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, view);
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x110u)), 8);
    ctx->f[22] = g.ldf(frame.at(0x1A0u));
    ctx->f[21] = g.ldf(frame.at(0x198u));
    ctx->f[20] = g.ldf(frame.at(0x190u));
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001ceec8

// ===== 0x1CF078 ScrollMarkMenu_1CF078 (was 001cf078_ScrollMarkMenu_1CF078.cpp) =====
// 0x1CF078 ScrollMarkMenu(menu, step, amount f12): input step of a menu with thirteen fixed marks (four floats each
// at 0x6A0728). It does nothing while +0x27C is set. Otherwise it uses its slot (UseSlot_1AE9B0); on step 0x15 it
// checks every mark against the range +0x260 (DampFloats4, then Call1B70F0IfSet): a mark hit while none is picked
// (+0x280 == 0) tells the part +0x264 (method +0x50 with 0) and is picked (+0x280 = 1, +0x28C = its index). On step
// 0x1F a picked mark tells the part (1), is dropped (+0x280 = 0), ReplaceState14 runs and +0x28C becomes 14. Last,
// with a range and nothing picked, the range is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"
namespace fn_001cf078 {
PS2X_DECOMP(0x1CF078, ScrollMarkMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xB0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x90}, {19, 0x60}, {17, 0x80}, {18, 0x70}, {20, 0x50}, {21, 0x40}, {22, 0x30}, {23, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xA0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 19, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t marks = 0x6A0728u;

    // tells the part +0x264 (its method +0x50) with a1 = what
    const auto tellPart = [&](uint32_t what) {
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        setReg(ctx, 5, what);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u));
    };

    const auto body = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x27Cu));
        if (g.ld32(menu + 0x27Cu) != 0)
            return;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        if (step == 0x15u)
        {
            setReg(ctx, 22, sp + 4u);
            setReg(ctx, 21, sp + 8u);
            setReg(ctx, 20, sp + 0xCu);
            setReg(ctx, 23, 1u);
            for (uint32_t i = 0; i < 13; ++i)
            {
                const uint32_t mark = marks + 16u * i;
                setReg(ctx, 18, i);
                setReg(ctx, 17, mark);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 0x10u);
                callAt(0x3124F4u); // memset(local, 0, 16)
                ctx->f[2] = g.ldf(mark);
                ctx->f[3] = g.ldf(mark + 4u);
                ctx->f[1] = g.ldf(mark + 8u);
                ctx->f[0] = g.ldf(mark + 0xCu);
                g.stf(sp, ctx->f[2]);
                g.stf(sp + 4u, ctx->f[3]);
                g.stf(sp + 8u, ctx->f[1]);
                g.stf(sp + 0xCu, ctx->f[0]);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, sp + 4u);
                setReg(ctx, 7, sp + 0xCu);
                setReg(ctx, 6, sp + 8u);
                callAt(0x1B3680u); // DampFloats4(&m0, &m1, &m2, &m3)
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                setReg(ctx, 5, sp);
                if (callAt(0x1B70C8u) != 0) // Call1B70F0IfSet(range, mark)
                {
                    setReg(ctx, 2, g.ld32(menu + 0x280u));
                    if (g.ld32(menu + 0x280u) == 0)
                    {
                        tellPart(0u);
                        g.st32(menu + 0x280u, 1u);
                        g.st32(menu + 0x28Cu, i);
                    }
                }
                setReg(ctx, 2, i + 1 < 13 ? 1u : 0u);
            }
            setReg(ctx, 18, 13u);
            setReg(ctx, 17, marks + 0xD0u);
        }
        else
        {
            setReg(ctx, 2, 0x1Fu);
            if (step == 0x1Fu)
            {
                setReg(ctx, 2, g.ld32(menu + 0x280u));
                setReg(ctx, 5, 1u);
                if (g.ld32(menu + 0x280u) != 0)
                {
                    tellPart(1u);
                    g.st32(menu + 0x280u, 0u);
                    setReg(ctx, 4, menu);
                    callAt(0x1CF608u); // ReplaceState14_1CF660(menu)
                    setReg(ctx, 2, 0xEu);
                    g.st32(menu + 0x28Cu, 0xEu);
                }
            }
        }
        const uint32_t range = g.ld32(menu + 0x260u);
        setReg(ctx, 4, range);
        if (range == 0)
            return;
        setReg(ctx, 2, g.ld32(menu + 0x280u));
        if (g.ld32(menu + 0x280u) != 0)
            return;
        setReg(ctx, 5, step);
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
    };
    body();

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xA0u));
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001cf078

// ===== 0x1CF220 InitValveObject_1CF220 (was 001cf220_InitValveObject_1CF220.cpp) =====
// 0x1CF220 InitValveObject_1CF220(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x6A0610, clears
// +0x260 .. +0x274, +0x27C, +0x280, +0x288, sets +0x28C = 0xE, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into
// +0x260 and looks up the names under keys 0x6A05F0 and 0x6A0600 (0x206D58(name, 0)) into +0x268 and +0x26C.
// Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001cf220 {
PS2X_DECOMP(0x1CF220, InitValveObject_1CF220, ps2x_decomp::Calls)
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
    const uint32_t cleared[9] = {0x260u, 0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u, 0x27Cu, 0x280u, 0x288u};
    for (const uint32_t off : cleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x6A0610u);
    g.st32(obj + 0x28Cu, 0xEu);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x6A05F0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x6A0600u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x26Cu, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    ret(ctx, obj);
}
} // namespace fn_001cf220

// ===== 0x1CF328 Dtor6A0610 (was 001cf328_Dtor6A0610.cpp) =====
// 0x1CF328 Dtor6A0610(obj, flags): destructor: obj+0x258 = 0x6A0610 (its table); if obj+0x260 is set, 0x1B6D68(it, 3)
// and it is cleared; the buffers at obj+0x268 and obj+0x26C are each freed with 0x2022E0 and cleared when set; then
// 0x1AEEA0(obj, flags) (the base class).
#include "ps2x_decomp.h"
namespace fn_001cf328 {
PS2X_DECOMP(0x1CF328, Dtor6A0610, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A0610u);
    g.st32(obj + 0x258u, 0x6A0610u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    if (part != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {part, 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t off : {0x268u, 0x26Cu})
    {
        const uint32_t buf = g.ld32(obj + off);
        setReg(ctx, 4, buf);
        if (buf != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u);
            g.st32(obj + off, 0);
        }
    }
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
} // namespace fn_001cf328

// ===== 0x1CF3B0 Reset44SlotsThen1CF710 (was 001cf3b0_Reset44SlotsThen1CF710.cpp) =====
// 0x1CF3B0 Reset44SlotsThen1CF710(obj, ...): 0x1AEF80(obj, ...) (the base class); if obj+0x260 is set, 0x1B6DF0(it,
// 4); then in the object h at obj+0x44 (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C and
// +0x1D0 = 0; obj+0x284 = obj+0x280 = 0, obj+0x28C = 0xE; then 0x1CF710(obj, 0xE).
#include "ps2x_decomp.h"
namespace fn_001cf3b0 {
PS2X_DECOMP(0x1CF3B0, Reset44SlotsThen1CF710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x1AEF80u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    setReg(ctx, 5, 4);
    if (part != 0)
        call(rdram, ctx, runtime, 0x1B6DF0u);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 0);
    const uint32_t h = g.ld32(obj + 0x44u);
    g.st32(h + 0x1D0u, 0);
    g.st32(obj + 0x284u, 0);
    g.st32(obj + 0x280u, 0);
    g.st32(obj + 0x28Cu, 0xEu);
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, 0xEu);
    call(rdram, ctx, runtime, 0x1CF710u);
    retVoid(ctx);
}
} // namespace fn_001cf3b0

// ===== 0x1CF440 Vcall264AndSet44Slots_278 (was 001cf440_Vcall264AndSet44Slots_278.cpp) =====
// 0x1CF440 Vcall264AndSet44Slots_278(obj): obj+0x20 = 0. With h = the word at obj+0x264: calls the virtual function in
// the slot at +0x40 (if obj+0x278 is set) or +0x48 (if not) of h's table (word at h+0x34): {s16 this-adjust,
// function}, as fn(h + adjust, h). Then in the object at obj+0x44 (read again for each store) the words at
// +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 = 1. Returns that object (from the store before the last).
#include "ps2x_decomp.h"
namespace fn_001cf440 {
PS2X_DECOMP(0x1CF440, Vcall264AndSet44Slots_278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 5, h);
    const uint32_t slot = g.ld32(obj + 0x278u) != 0 ? 0x40u : 0x48u;
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + slot));
    const uint32_t fn = g.ld32(table + slot + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    const uint32_t part = g.ld32(obj + 0x44u);
    g.st32(part + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    ret(ctx, part);
}
} // namespace fn_001cf440

// ===== 0x1CF4E0 Enable268And26CRefCounts (was 001cf4e0_Enable268And26CRefCounts.cpp) =====
// 0x1CF4E0 Enable268And26CRefCounts(obj, on): 0x1AF2B8(obj, on) (the base class); for the keys at obj+0x268 and
// obj+0x26C (when set): obj+0x270 / obj+0x274 = 0x1B44D0(key) and, when that is not 0, its count at +0x54 goes up by 1
// (on) or down by 1 (off); then if obj+0x260 is set, 0x1B6D90(it, on).
#include "ps2x_decomp.h"
namespace fn_001cf4e0 {
PS2X_DECOMP(0x1CF4E0, Enable268And26CRefCounts, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AF2B8u);
    for (const uint32_t off : {0x268u, 0x26Cu})
    {
        const uint32_t key = g.ld32(obj + off);
        setReg(ctx, 4, key);
        if (key == 0)
            continue;
        call(rdram, ctx, runtime, 0x1B44D0u);
        const uint32_t ref = reg(ctx, 2);
        setReg64(ctx, 3, reg64(ctx, 2));
        g.st32(obj + off + 8u, ref);
        if (ref != 0)
        {
            const uint32_t count = g.ld32(ref + 0x54u) + (on != 0 ? 1u : 0xFFFFFFFFu);
            setReg(ctx, 2, count);
            g.st32(ref + 0x54u, count);
        }
    }
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    if (part != 0)
    {
        setReg64(ctx, 5, on);
        call(rdram, ctx, runtime, 0x1B6D90u);
    }
    retVoid(ctx);
}
} // namespace fn_001cf4e0

// ===== 0x1CF598 SetField264_1CF598 (was 001cf598_SetField264_1CF598.cpp) =====
// 0x1CF598 SetField264_1CF598(obj, value): obj->+0x264 = value (a menu vtable setter).
#include "ps2x_decomp.h"
namespace fn_001cf598 {
PS2X_DECOMP(0x1CF598, SetField264_1CF598, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001cf598

// ===== 0x1CF5A0 TimerAt288Sets278 (was 001cf5a0_TimerAt288Sets278.cpp) =====
// 0x1CF5A0 TimerAt288Sets278(obj, step): while the flag at obj+0x27C is set, the float timer at obj+0x288 += step+4
// (float); once it reaches 1.0, obj+0x278 = 1, the flag is cleared and 0x1AFB78(word at obj+0x44, 1, 1). Returns the
// flag (0 when clear) or, when it fired, what 0x1AFB78 returned (f0 = step+4).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001cf5a0 {
PS2X_DECOMP(0x1CF5A0, TimerAt288Sets278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, obj);
    const uint32_t flag = g.ld32(obj + 0x27Cu);
    setReg(ctx, 2, flag);
    if (flag == 0)
    {
        retVoid(ctx);
        return;
    }
    const float step = g.ldf(arg(ctx, 1) + 4u);
    const float t = FPU_ADD_S(g.ldf(obj + 0x288u), step);
    ctx->f[0] = step;
    ctx->f[1] = t;
    ctx->f[2] = 1.0f;
    const bool fire = setCC(ctx, FPU_C_LE_S(1.0f, t));
    g.stf(obj + 0x288u, t);
    if (fire)
    {
        const uint32_t target = g.ld32(obj + 0x44u);
        g.st32(obj + 0x278u, 1);
        g.st32(obj + 0x27Cu, 0);
        call(rdram, ctx, runtime, 0x1AFB78u, {target, 1u, 1u});
    }
    retVoid(ctx);
}
} // namespace fn_001cf5a0

// ===== 0x1CF608 ReplaceState14_1CF660 (was 001cf608_ReplaceState14_1CF660.cpp) =====
// 0x1CF608 ReplaceState14_1CF660(obj): as 0x1CDBC0 with the 3 states at obj+0x290, the value 14 and the new word at
// obj+0x28C; the call is 0x1CF660(obj).
#include "ps2x_decomp.h"
namespace fn_001cf608 {
PS2X_DECOMP(0x1CF608, ReplaceState14_1CF660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kStates = 0x290u, kNew = 0x28Cu, kCount = 3, kWanted = 14;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 6, kCount - 1);
    setReg(ctx, 7, kWanted);
    for (uint32_t k = 0; k < kCount; ++k)
    {
        const uint32_t state = obj + kStates + k * 4u;
        if (g.ld32(state) != kWanted)
            continue;
        const uint32_t v = g.ld32(obj + kNew);
        g.st32(state, v);
        if (k != kCount - 1)
        {
            setReg(ctx, 5, k);
            ret(ctx, v);
            return;
        }
        break;
    }
    setReg(ctx, 5, kCount);
    call(rdram, ctx, runtime, 0x1CF660u);
    retVoid(ctx);
}
} // namespace fn_001cf608

// ===== 0x1CF660 CheckSlots290ThenVcall (was 001cf660_CheckSlots290ThenVcall.cpp) =====
// 0x1CF660 CheckSlots290ThenVcall(obj): the three words at obj+0x290..+0x298 are compared with the three at 0x6A07F8.
// If all match: obj+0x284 = obj+0x27C = 1 and the virtual function in the slot at +0x50 of the table (word at h+0x34)
// of h = word at obj+0x264: {s16 this-adjust, function at +0x54} is called as fn(h + adjust, 2, h). If not:
// 0x1CF710(obj), then fn(h + adjust, 3, h).
#include "ps2x_decomp.h"
namespace fn_001cf660 {
PS2X_DECOMP(0x1CF660, CheckSlots290ThenVcall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    bool same = true;
    uint32_t last = 0;
    for (uint32_t i = 0; i < 3; ++i)
    {
        last = g.ld32(0x6A07F8u + i * 4u);
        if (g.ld32(obj + 0x290u + i * 4u) != last)
            same = false;
    }
    if (same)
    {
        g.st32(obj + 0x284u, 1);
        g.st32(obj + 0x27Cu, 1);
        setReg(ctx, 7, 1);
    }
    else
    {
        setReg(ctx, 3, last);
        setReg(ctx, 5, 0xFFFFFFFFu); // the loop's counter, left at -1
        setReg(ctx, 6, 0x6A0804u);   // and its table pointer
        setReg(ctx, 7, 0);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x1CF710u);
    }
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 6, h);
    setReg(ctx, 5, same ? 2u : 3u);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001cf660

// ===== 0x1CF710 ResetSlots290To14 (was 001cf710_ResetSlots290To14.cpp) =====
// 0x1CF710 ResetSlots290To14(obj): the three words obj+0x290..+0x298 = 14 (last first), +0x288, +0x278, +0x27C = 0.
// v0 = obj+0x28C, as the loop leaves it.
#include "ps2x_decomp.h"
namespace fn_001cf710 {
PS2X_DECOMP(0x1CF710, ResetSlots290To14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < 3; ++i)
        g.st32(obj + 0x298 - i * 4, 14);
    g.st32(obj + 0x288, 0);
    g.st32(obj + 0x278, 0);
    g.st32(obj + 0x27C, 0);
    ret(ctx, obj + 0x28C);
}
} // namespace fn_001cf710

// ===== 0x1CF748 LinkNamedPairs (was 001cf748_LinkNamedPairs.cpp) =====
// 0x1CF748 LinkNamedPairs(): for each of the 22 slots i that 0x17E820(i) says are in use and that have an entry p =
// 0x180740(i) whose two names (strings at the words p+0x44 and p+0x48) are both set and not empty:
// 0x18DBA8(word 0x338B2C, name1, name2, 1, 0). Then 0x179FF8(word 0x33870C, 0x6A0888, 0, 0, 0x3399D8, 0x3399F0, 0).
#include "ps2x_decomp.h"
namespace fn_001cf748 {
PS2X_DECOMP(0x1CF748, LinkNamedPairs, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 22; ++i)
    {
        call(rdram, ctx, runtime, 0x17E820u, {i});
        if (reg64(ctx, 2) == 0)
            continue;
        call(rdram, ctx, runtime, 0x180740u, {i});
        if (reg64(ctx, 2) == 0)
            continue;
        const uint32_t p = reg(ctx, 2);
        const uint32_t a = g.ld32(p + 0x44u), b = g.ld32(p + 0x48u);
        setReg(ctx, 5, a);
        setReg(ctx, 6, b);
        if (a == 0)
            continue;
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(a)))));
        if (g.ld8(a) == 0 || b == 0)
            continue;
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(b)))));
        setReg(ctx, 4, g.ld32(0x338B2Cu));
        if (g.ld8(b) == 0)
            continue;
        setReg(ctx, 7, 1);
        setReg(ctx, 8, 0);
        call(rdram, ctx, runtime, 0x18DBA8u);
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x179FF8u, {g.ld32(0x33870Cu), 0x6A0888u, 0u, 0u, 0x3399D8u, 0x3399F0u, 0u});
    retVoid(ctx);
}
} // namespace fn_001cf748

// ===== 0x1CF808 SendPending6B43B8Then1D30F0 (was 001cf808_SendPending6B43B8Then1D30F0.cpp) =====
// 0x1CF808 SendPending6B43B8Then1D30F0(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70 and
// its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1D30F0(0). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001cf808 {
PS2X_DECOMP(0x1CF808, SendPending6B43B8Then1D30F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            setReg(ctx, 4, f.at(0));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1D30F0u, {0u});
    ret(ctx, 0);
}
} // namespace fn_001cf808

// ===== 0x1CF858 Call180ED8UnlessKindD (was 001cf858_Call180ED8UnlessKindD.cpp) =====
// 0x1CF858 Call180ED8UnlessKindD(a, msg, ...): unless the word at msg is 0xD, 0x180ED8(a, msg, ...). Returns 1.
#include "ps2x_decomp.h"
namespace fn_001cf858 {
PS2X_DECOMP(0x1CF858, Call180ED8UnlessKindD, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kind = g.ld32(arg(ctx, 1));
    setReg(ctx, 2, kind ^ 0xDu);
    if ((kind ^ 0xDu) != 0)
        call(rdram, ctx, runtime, 0x180ED8u);
    ret(ctx, 1);
}
} // namespace fn_001cf858

// ===== 0x1CF888 Call180E70ThenHook1CF858 (was 001cf888_Call180E70ThenHook1CF858.cpp) =====
// 0x1CF888 Call180E70ThenHook1CF858(...): 0x180E70(...); then if the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack (0x20-byte frame, return address at
// +0x10); then 0x1D31B0(0x1CF858 (a handler)). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001cf888 {
PS2X_DECOMP(0x1CF888, Call180E70ThenHook1CF858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x180E70u);
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 2, 0x6B0000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            setReg(ctx, 4, f.at(0));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1D31B0u, {0x1CF858u});
    ret(ctx, 0);
}
} // namespace fn_001cf888

// ===== 0x1CF8E8 HookChildren6A0858 (was 001cf8e8_HookChildren6A0858.cpp) =====
// 0x1CF8E8 HookChildren6A0858(obj): returns 0 for no obj. Else the child named by 0x6A0858 (0x1B2650(obj, name)) gets
// the handler 0x1CF888 and the child named by 0x6A0870 gets 0x1CF808, each with 0x1AF228(child, 0, handler) when it
// is found. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001cf8e8 {
PS2X_DECOMP(0x1CF8E8, HookChildren6A0858, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    static const uint32_t hooks[2][2] = {{0x6A0858u, 0x1CF888u}, {0x6A0870u, 0x1CF808u}};
    for (const auto &h : hooks)
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, h[0]);
        call(rdram, ctx, runtime, 0x1B2650u);
        setReg(ctx, 6, 0x1D0000u);
        const uint64_t child = reg64(ctx, 2);
        if (child != 0)
        {
            setReg64(ctx, 4, child);
            setReg(ctx, 5, 0);
            setReg(ctx, 6, h[1]);
            call(rdram, ctx, runtime, 0x1AF228u);
        }
    }
    ret(ctx, 1);
}
} // namespace fn_001cf8e8

// ===== 0x1CF978 Call179FF8_6A0888 (was 001cf978_Call179FF8_6A0888.cpp) =====
// 0x1CF978 Call179FF8_6A0888(obj, b): 0x179FF8(word at 0x33870C, obj (0x6A0888 when 0), b, 0, 0x3399D8, 0x3399F0, 0).
#include "ps2x_decomp.h"
namespace fn_001cf978 {
PS2X_DECOMP(0x1CF978, Call179FF8_6A0888, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4) != 0 ? reg64(ctx, 4) : 0x6A0888u;
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg64(ctx, 5, obj);
    setReg(ctx, 4, g.ld32(0x33870Cu));
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x3399D8u);
    setReg(ctx, 9, 0x3399F0u);
    setReg(ctx, 10, 0);
    call(rdram, ctx, runtime, 0x179FF8u);
    retVoid(ctx);
}
} // namespace fn_001cf978

// ===== 0x1CF9C8 HookNamed6A08A8 (was 001cf9c8_HookNamed6A08A8.cpp) =====
// 0x1CF9C8 HookNamed6A08A8(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A08A8 (a name));
// if found, 0x1AF228(obj, 0x1B3898(...), 0x1CFA38 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"
namespace fn_001cf9c8 {
PS2X_DECOMP(0x1CF9C8, HookNamed6A08A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A08A8u});
    const uint64_t obj = reg64(ctx, 2);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x1B3898u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1CFA38u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
} // namespace fn_001cf9c8

// ===== 0x1CFA38 SendPending6B43B8Then1AFB78_1CFA38 (was 001cfa38_SendPending6B43B8Then1AFB78_1CFA38.cpp) =====
// 0x1CFA38 SendPending6B43B8Then1AFB78_1CFA38(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 0, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001cfa38 {
PS2X_DECOMP(0x1CFA38, SendPending6B43B8Then1AFB78_1CFA38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 0u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001cfa38

// ===== 0x1CFA90 HookChild6A08B8 (was 001cfa90_HookChild6A08B8.cpp) =====
// 0x1CFA90 HookChild6A08B8(obj): returns 0 for no obj. Else if the child named by 0x6A08B8 (0x1B2650(obj, name)) is
// found, it gets two handlers: 0x1AF228(child, 0x1B3888(), 0x1CFB20) and 0x1AF228(child, 0x1B3898(), 0x1CFB78) (event
// ids from those calls). Returns 1.
#include "ps2x_decomp.h"
namespace fn_001cfa90 {
PS2X_DECOMP(0x1CFA90, HookChild6A08B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 5, 0x6A08B8u);
    call(rdram, ctx, runtime, 0x1B2650u);
    const uint64_t child = reg64(ctx, 2);
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x1B3888u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, child);
        setReg(ctx, 6, 0x1CFB20u);
        call(rdram, ctx, runtime, 0x1AF228u);
        call(rdram, ctx, runtime, 0x1B3898u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, child);
        setReg(ctx, 6, 0x1CFB78u);
        call(rdram, ctx, runtime, 0x1AF228u);
    }
    ret(ctx, 1);
}
} // namespace fn_001cfa90

// ===== 0x1CFB20 SendPending6B43B8Then1AFB78_1CFB20 (was 001cfb20_SendPending6B43B8Then1AFB78_1CFB20.cpp) =====
// 0x1CFB20 SendPending6B43B8Then1AFB78_1CFB20(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001cfb20 {
PS2X_DECOMP(0x1CFB20, SendPending6B43B8Then1AFB78_1CFB20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001cfb20

// ===== 0x1CFB78 SendPending6B43B8Then1AFB78_1CFB78 (was 001cfb78_SendPending6B43B8Then1AFB78_1CFB78.cpp) =====
// 0x1CFB78 SendPending6B43B8Then1AFB78_1CFB78(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001cfb78 {
PS2X_DECOMP(0x1CFB78, SendPending6B43B8Then1AFB78_1CFB78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
} // namespace fn_001cfb78

// ===== 0x1CFBD0 BackToGame_1CFBD0 (was 001cfbd0_BackToGame_1CFBD0.cpp) =====
// 0x1CFBD0 BackToGame_1CFBD0(): *0x339A08 = 0; sounds *0x6B4358 and *0x6B4330 play (0x1FF460 on {sound, 0}, unless
// it is the current one (*0x701A70) or its first word is 0) around 0x17B250(*0x33870C, 1) and
// 0x10D908(*0x3382F0, 0, 1, 1); 0x180F38() when 0x180F90(); with a player *0x339168: 0x1AFB78(p, 0, 0), +0x244 =
// +0x240 = 0, 0x1B0930(p, 0, 0, 1, 1); then 0x1D81A0(1, 0).
#include "ps2x_decomp.h"
namespace fn_001cfbd0 {
PS2X_DECOMP(0x1CFBD0, BackToGame_1CFBD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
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
    const uint32_t first = g.ld32(0x6B4358u);
    setReg(ctx, 5, first);
    setReg(ctx, 3, g.ld32(0x701A70u));
    setReg(ctx, 2, 0x340000u);
    g.st32(0x339A08u, 0);
    play(first);
    call(rdram, ctx, runtime, 0x17B250u, {g.ld32(0x33870Cu), 1});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
    const uint32_t second = g.ld32(0x6B4330u);
    setReg(ctx, 2, g.ld32(0x701A70u));
    setReg(ctx, 3, second);
    play(second);
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
        call(rdram, ctx, runtime, 0x180F38u, {});
    const uint32_t player = g.ld32(0x339168u);
    setReg(ctx, 4, player);
    if (player != 0)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {player, 0, 0});
        g.st32(player + 0x244u, 0);
        g.st32(player + 0x240u, 0);
        call(rdram, ctx, runtime, 0x1B0930u, {player, 0, 0, 1, 1});
    }
    call(rdram, ctx, runtime, 0x1D81A0u, {1, 0});
    retVoid(ctx);
}
} // namespace fn_001cfbd0

// ===== 0x1CFCD8 ShowControls_1CFCD8 (was 001cfcd8_ShowControls_1CFCD8.cpp) =====
// 0x1CFCD8 ShowControls_1CFCD8(): with the screen list at 0x339168, shows or hides its controls through each item's
// method +0xF8 (self, shown), the items found by 0x1B2650(list, name): when the flag at 0x339A08 is clear,
// 0x6A0938, 0x6A0948 and 0x6A0958 are shown, 0x6A0918 and 0x6A0928 only when +0x240 / +0x244 are set, and
// 0x6A0970, 0x6A0980 and 0x6A0990 hidden; when it is set, all the other way round (and the two optional ones hidden).
// The function list runs this entry on into the next functions; only this first function is written here.
// The item's method +0xF8 gets (self, flag); a2 still holds the method's address.
#include "ps2x_decomp.h"
namespace fn_001cfcd8 {
PS2X_DECOMP(0x1CFCD8, ShowControls_1CFCD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
        g.st64(f.at(0x10u), q[4]);
        g.st64(f.at(0x18u), q[5]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    const uint32_t list = g.ld32(0x339168u);
    if (list == 0)
    {
        setReg(ctx, 2, 0x340000u); // v0 keeps the address's upper half
        retVoid(ctx);
        return;
    }
    const uint32_t shown = g.ld32(0x339A08u) == 0 ? 1u : 0u;
    const uint32_t hidden = shown ^ 1u;
    auto show = [&](uint32_t name, uint32_t flag)
    {
        const uint32_t item = call(rdram, ctx, runtime, 0x1B2650u, {list, name});
        const uint32_t table = g.ld32(item + 0x258u);
        const uint32_t fn = g.ld32(table + 0xFCu);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0xF8u))));
        call(rdram, ctx, runtime, fn, {self, flag, fn});
    };
    show(0x6A0938u, shown);
    show(0x6A0918u, shown != 0 && g.ld32(list + 0x240u) != 0 ? shown : 0u);
    show(0x6A0928u, shown != 0 && g.ld32(list + 0x244u) != 0 ? shown : 0u);
    show(0x6A0948u, shown);
    show(0x6A0958u, shown);
    show(0x6A0970u, hidden);
    show(0x6A0980u, hidden);
    show(0x6A0990u, hidden);
    retVoid(ctx);
}
} // namespace fn_001cfcd8

// ===== 0x1CFED8 OnPauseEvent339A08 (was 001cfed8_OnPauseEvent339A08.cpp) =====
// 0x1CFED8 OnPauseEvent339A08(event): an event handler; returns 0. When the flag at 0x339A08 is clear and event is 2:
// the flag is set, the pending send of the object at 0x6B43B8 is made, then 0x1CFCD8(). When the flag is set and
// event is 0: the same with the object at 0x6F86C0, then 0x1CFBD0(). (The send: if the object is not the one at
// 0x701A70 and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack.)
#include "ps2x_decomp.h"
namespace fn_001cfed8 {
PS2X_DECOMP(0x1CFED8, OnPauseEvent339A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint64_t event = reg64(ctx, 4);
    setReg(ctx, 6, 0x340000u);
    const bool paused = g.ld32(0x339A08u) != 0;
    if (paused ? event != 0 : event != 2)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t objAddr = paused ? 0x6F86C0u : 0x6B43B8u;
    const uint32_t obj = g.ld32(objAddr);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 4, 0x700000u);
    if (paused)
    {
        setReg(ctx, 3, none);
        setReg(ctx, 2, 0x700000u);
    }
    else
    {
        setReg(ctx, 2, none);
        setReg(ctx, 3, 1);
        g.st32(0x339A08u, 1);
    }
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, paused ? 0x1CFBD0u : 0x1CFCD8u);
    ret(ctx, 0);
}
} // namespace fn_001cfed8

// ===== 0x1CFF90 ReleaseSceneHolders_1CFF90 (was 001cff90_ReleaseSceneHolders_1CFF90.cpp) =====
// 0x1CFF90 ReleaseSceneHolders(): unless the flag at 0x339A08 is set, ends the action of the object at 0x339168
// (when its +0x244 is set it is first cleared with Clear_180ED8, the action ends with EndAction_1AFB78(obj, 0, 0)
// and +0x244 becomes 0; otherwise EndAction_1AFB78(obj, 0, 1)), sets the flag SetFlag339D90(1, 0) and lets go of
// the four holders at 0x6B4330, 0x6B4340, 0x6F86C0 and 0x6B43B8: each one that is not the shared one at 0x701A70
// and is not empty is passed to NotifyAndRelease(&{holder, 0}). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001cff90 {
PS2X_DECOMP(0x1CFF90, ReleaseSceneHolders, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);

    setReg(ctx, 2, 0x340000u);
    const uint32_t busy = g.ld32(0x339A08u);
    setReg(ctx, 3, busy);
    if (busy == 0)
    {
        const uint32_t obj = g.ld32(0x339168u);
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 16, obj);
        setReg(ctx, 3, g.ld32(obj + 0x244u));
        setReg(ctx, 4, obj);
        if (g.ld32(obj + 0x244u) != 0)
        {
            callAt(0x180ED8u); // Clear_180ED8(obj)
            setReg(ctx, 4, obj);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0u);
            callAt(0x1AFB78u); // EndAction_1AFB78(obj, 0, 0)
            g.st32(obj + 0x244u, 0u);
        }
        else
        {
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 1u);
            callAt(0x1AFB78u); // EndAction_1AFB78(obj, 0, 1)
        }
        setReg(ctx, 4, 1u);
        setReg(ctx, 5, 0u);
        callAt(0x1D81A0u); // SetFlag339D90(1, 0)

        setReg(ctx, 16, 0x700000u);
        static const uint32_t holders[] = {0x6B4330u, 0x6B4340u, 0x6F86C0u, 0x6B43B8u};
        for (const uint32_t at : holders)
        {
            const uint32_t holder = g.ld32(at);
            const uint32_t shared = g.ld32(0x701A70u);
            setReg(ctx, 4, holder);
            setReg(ctx, 3, shared);
            if (holder == shared)
                continue;
            setReg(ctx, 2, g.ld32(holder));
            if (g.ld32(holder) == 0)
                continue;
            g.st32(sp, holder);
            setReg(ctx, 4, sp);
            g.st32(sp + 4u, 0u);
            callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
        }
    }

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ret(ctx, 0u);
}
} // namespace fn_001cff90

// ===== 0x1D00D0 StepSceneExit_1D00D0 (was 001d00d0_StepSceneExit_1D00D0.cpp) =====
// 0x1D00D0 StepSceneExit(): one step of leaving the scene of the object at 0x339168. Returns 1 while it still has
// to wait, 0 once it is done.
// - With the flag at 0x339A08 set: lets go of the holder at 0x6B43B8, shows the controls (ShowControls_1CFCD8) with
//   the flag cleared, and returns 0.
// - With no object: returns 1.
// - Otherwise it fetches the object's two parts named at 0x6A0918 and 0x6A0928 (SendToNamed_1B2650). When the first
//   is there and active (+0x20) it lets go of the holder at 0x6CBD08, ends the object's action (EndAction_1AFB78(obj,
//   0, 1)), sets SetFlag339D90(1, 0), lets go of the holders at 0x6B4330, 0x6B4340, 0x6F86C0 and 0x6B43B8 and
//   returns 0. Else, when the second is there and active, it clears obj+0x244, ends the action the same way, sets
//   the flag, lets go of 0x6B4330 and 0x6B4340, calls Get_180F38, lets go of 0x6F86C0 and returns 0. Else 1.
// Letting go of a holder: unless it is the shared one at 0x701A70 or empty, NotifyAndRelease(&{holder, 0}).
#include "ps2x_decomp.h"
namespace fn_001d00d0 {
PS2X_DECOMP(0x1D00D0, StepSceneExit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t objAt = 0x339168u, sharedAt = 0x701A70u;

    const auto release = [&](uint32_t at) {
        const uint32_t holder = g.ld32(at);
        setReg(ctx, 3, g.ld32(sharedAt));
        setReg(ctx, 4, holder);
        if (holder == g.ld32(sharedAt))
            return;
        setReg(ctx, 2, g.ld32(holder));
        if (g.ld32(holder) == 0)
            return;
        g.st32(sp, holder);
        setReg(ctx, 4, sp);
        g.st32(sp + 4u, 0u);
        callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
    };
    const auto endAction = [&]() {
        setReg(ctx, 4, g.ld32(objAt));
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 1u);
        callAt(0x1AFB78u); // EndAction_1AFB78(obj, 0, 1)
        setReg(ctx, 4, 1u);
        setReg(ctx, 5, 0u);
        callAt(0x1D81A0u); // SetFlag339D90(1, 0)
        setReg(ctx, 16, 0x700000u);
    };

    const auto body = [&]() -> uint32_t {
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 16, 0x340000u);
        if (g.ld32(0x339A08u) != 0)
        {
            const uint32_t holder = g.ld32(0x6B43B8u);
            setReg(ctx, 4, 0x700000u);
            setReg(ctx, 5, holder);
            setReg(ctx, 3, g.ld32(sharedAt));
            if (holder != g.ld32(sharedAt))
            {
                setReg(ctx, 2, g.ld32(holder));
                setReg(ctx, 4, sp);
                if (g.ld32(holder) != 0)
                {
                    g.st32(sp, holder);
                    g.st32(sp + 4u, 0u);
                    callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
                }
            }
            g.st32(0x339A08u, 0u);
            callAt(0x1CFCD8u); // ShowControls_1CFCD8
            return 0u;
        }
        const uint32_t obj = g.ld32(objAt);
        setReg(ctx, 16, obj);
        setReg(ctx, 18, 0x340000u);
        if (obj == 0)
            return 1u;
        setReg(ctx, 4, obj);
        setReg(ctx, 5, 0x6A0918u);
        const uint32_t first = callAt(0x1B2650u); // SendToNamed_1B2650(obj, 0x6A0918)
        setReg(ctx, 17, first);
        setReg(ctx, 5, 0x6A0928u);
        setReg(ctx, 4, obj);
        const uint32_t second = callAt(0x1B2650u); // SendToNamed_1B2650(obj, 0x6A0928)
        setReg(ctx, 3, second);
        if (first != 0 && g.ld32(first + 0x20u) != 0)
        {
            setReg(ctx, 2, 0x700000u);
            setReg(ctx, 16, 0x700000u);
            release(0x6CBD08u);
            endAction();
            for (const uint32_t at : {0x6B4330u, 0x6B4340u, 0x6F86C0u, 0x6B43B8u})
                release(at);
            return 0u;
        }
        if (first != 0)
            setReg(ctx, 2, 0x700000u);
        if (second == 0 || g.ld32(second + 0x20u) == 0)
            return 1u;
        g.st32(obj + 0x244u, 0u);
        endAction();
        release(0x6B4330u);
        release(0x6B4340u);
        callAt(0x180F38u); // Get_180F38
        release(0x6F86C0u);
        return 0u;
    };
    const uint32_t result = body();

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ret(ctx, result);
}
} // namespace fn_001d00d0

// ===== 0x1D0380 Toggle6F86B8Pair (was 001d0380_Toggle6F86B8Pair.cpp) =====
// 0x1D0380 Toggle6F86B8Pair(on, id): only for id 0xFFFF (v0 is left as 0xFFFF otherwise): on not 0:
// 0x1FEF98(0x6F86B8) and 0x1FEF98(0x6F86C0); on 0: 0x1FEFB0(0x6F86C0, 2) and 0x1FEFB0(0x6F86B8, 2).
#include "ps2x_decomp.h"
namespace fn_001d0380 {
PS2X_DECOMP(0x1D0380, Toggle6F86B8Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F86B8u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F86C0u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F86C0u, 2u});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F86B8u, 2u});
    }
    retVoid(ctx);
}
} // namespace fn_001d0380

// ===== 0x1D03E0 HookChild6A0908 (was 001d03e0_HookChild6A0908.cpp) =====
// 0x1D03E0 HookChild6A0908(obj): returns 0 for no obj. Else if the child named by 0x6A0908 (0x1B2650(obj, name)) is
// found it gets handlers with 0x1AF228(child, event, handler): event 8 -> 0x1CFF90, 3 -> 0x1D00D0, 0 and 2 ->
// 0x1CFED8. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001d03e0 {
PS2X_DECOMP(0x1D03E0, HookChild6A0908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 5, 0x6A0908u);
    call(rdram, ctx, runtime, 0x1B2650u);
    const uint64_t child = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (child != 0)
    {
        static const uint32_t hooks[4][2] = {{8u, 0x1CFF90u}, {3u, 0x1D00D0u}, {0u, 0x1CFED8u}, {2u, 0x1CFED8u}};
        for (const auto &h : hooks)
        {
            setReg64(ctx, 4, child);
            setReg(ctx, 5, h[0]);
            setReg(ctx, 6, h[1]);
            call(rdram, ctx, runtime, 0x1AF228u);
        }
    }
    ret(ctx, 1);
}
} // namespace fn_001d03e0

// ===== 0x1D0488 VcallNamed6A0918SlotF8 (was 001d0488_VcallNamed6A0918SlotF8.cpp) =====
// 0x1D0488 VcallNamed6A0918SlotF8(owner, x): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0918 (a
// name)); if found, calls obj's virtual function in the slot at +0xF8 of its table (word at obj+0x258): {s16
// this-adjust, function at +0xFC}, as fn(obj + adjust, x, obj).
#include "ps2x_decomp.h"
namespace fn_001d0488 {
PS2X_DECOMP(0x1D0488, VcallNamed6A0918SlotF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 5);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0918u});
    const uint64_t obj = reg64(ctx, 2);
    setReg64(ctx, 6, obj);
    setReg64(ctx, 5, x);
    if (obj == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t table = g.ld32(o + 0x258u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0xF8u));
    const uint32_t fn = g.ld32(table + 0xFCu);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d0488

// ===== 0x1D04D8 VcallNamed6A0928SlotF8 (was 001d04d8_VcallNamed6A0928SlotF8.cpp) =====
// 0x1D04D8 VcallNamed6A0928SlotF8(owner, x): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0928 (a
// name)); if found, calls obj's virtual function in the slot at +0xF8 of its table (word at obj+0x258): {s16
// this-adjust, function at +0xFC}, as fn(obj + adjust, x, obj).
#include "ps2x_decomp.h"
namespace fn_001d04d8 {
PS2X_DECOMP(0x1D04D8, VcallNamed6A0928SlotF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 5);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0928u});
    const uint64_t obj = reg64(ctx, 2);
    setReg64(ctx, 6, obj);
    setReg64(ctx, 5, x);
    if (obj == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t table = g.ld32(o + 0x258u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0xF8u));
    const uint32_t fn = g.ld32(table + 0xFCu);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001d04d8

// ===== 0x1D0528 Call1D0380On (was 001d0528_Call1D0380On.cpp) =====
// 0x1D0528 Call1D0380On(): 0x1D0380(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d0528 {
PS2X_DECOMP(0x1D0528, Call1D0380On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D0380u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d0528

// ===== 0x1D0548 Call1D0380Off (was 001d0548_Call1D0380Off.cpp) =====
// 0x1D0548 Call1D0380Off(): 0x1D0380(0, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001d0548 {
PS2X_DECOMP(0x1D0548, Call1D0380Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D0380u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001d0548
