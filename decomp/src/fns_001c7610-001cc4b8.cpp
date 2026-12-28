// Hand-written game functions 0x1C7610 to 0x1CC4B8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1C7610 ScrollPickMenu_1C7610
//   0x1C77C0 StepCounter278_1C7C30
//   0x1C78D0 InitPumpObject_1C78D0
//   0x1C7A30 Dtor_69F2D8
//   0x1C7AB8 Update_1C7AB8
//   0x1C7B70 Set264_1C7B70
//   0x1C7B78 Update_1C7B78
//   0x1C7BF0 Same8Words69F3F0
//   0x1C7C30 StartTimer2A4
//   0x1C7C50 StepFade_1C7C50
//   0x1C7CA8 DrawDialMenu_1C7CA8
//   0x1C7EE8 Start_1C7EE8
//   0x1C8000 StaticInit_1C8000
//   0x1C8058 InitGateObject_1C8058
//   0x1C8168 Dtor_69F5C0
//   0x1C81F0 Stop_1C81F0
//   0x1C8288 Reset_1C8288
//   0x1C8328 Update_1C8328
//   0x1C83E0 Set264_1C83E0
//   0x1C83E8 Update_1C83E8
//   0x1C8460 ScrollRangeMenu_1C8460
//   0x1C85A0 StartFade270
//   0x1C85C0 UpdateByState274
//   0x1C8638 AddTime_1C8638
//   0x1C8698 CheckRange_1B4078
//   0x1C8700 Call1C8000_1_FFFF
//   0x1C8720 ConstructRangeMenu_1C8720
//   0x1C8AF8 ResetRangeMenu_1C8AF8
//   0x1C8C20 Reset_1C8C20
//   0x1C8D38 SetupView_1C8D38
//   0x1C8F48 Reset_1C8F48
//   0x1C9010 ReleaseModel_1C9010
//   0x1C9160 Update_1C9160
//   0x1C9310 UpdateSelector_1C9310
//   0x1C9508 PoseDial_1C9508
//   0x1C9750 PoseArms_1C9750
//   0x1C9A28 SetPartsState_1C9A28
//   0x1C9B78 ScrollGaugeMenu_1C9B78
//   0x1CA0A0 Show_1CA0A0
//   0x1CA198 MatchesSlotPattern
//   0x1CA2D8 Attach_1CA2D8
//   0x1CA3C8 SwingDoor_1CA3C8
//   0x1CA548 Dtor_69F838
//   0x1CA5E0 Update_1CA5E0
//   0x1CA628 InitSlots_1CA628
//   0x1CA6D0 StepRings_1CA6D0
//   0x1CA778 Update_1CA778
//   0x1CA7C8 Shutdown_1CA7C8
//   0x1CA838 StartSlot_1CA838
//   0x1CA8D0 StepSelector_1CA8D0
//   0x1CA9D8 CopyMatrix2C8
//   0x1CAA60 InitTransform_1CAA60
//   0x1CAAB8 ClearOther260
//   0x1CAAC0 SetPending_1CAAC0
//   0x1CAAE8 ScrollDialMenu_1CAAE8
//   0x1CACE8 Ctor69FB08
//   0x1CADB0 Dtor69FB08
//   0x1CAE20 Reset44Slots_270
//   0x1CAE98 Show264AndSet44Slots
//   0x1CAF38 Enable274RefCount
//   0x1CAFB8 AttachTarget264
//   0x1CB028 DrawQuadMenu_1CB028
//   0x1CB168 InitLampObject_1CB168
//   0x1CB308 ResetWaveMenu_1CB308
//   0x1CB580 HoldMenuResources_1CB580
//   0x1CB670 UpdateWaves5_26C590
//   0x1CB7C0 SetCrowdVolume_1CB7C0
//   0x1CB918 DrawPourMenu_1CB918
//   0x1CBCA0 ScrollPourMenu_1CBCA0
//   0x1CBED8 PourWater_1CBED8
//   0x1CC080 Bump_1CC080
//   0x1CC198 SetLampLevel_1CC198
//   0x1CC360 Dtor69FCD8
//   0x1CC400 Vcall264AndSet44SlotsHide290
//   0x1CC4B8 SetField264_1CC4B8

// ===== 0x1C7610 ScrollPickMenu_1C7610 (was 001c7610_ScrollPickMenu_1C7610.cpp) =====
// 0x1C7610 ScrollPickMenu(menu, step, amount f12): scrolls a pick menu. Nothing happens once it is done (+0x298).
// The slot is used (UseSlot_1AE9B0); with step 0 and +0x2A4 clear, each of the eight 0x14-byte boxes at 0x69F430 is
// copied to a local {x, y, w, h}, damped (DampFloats4_1B22E8 0x1B3680) and tested on the range (Call1B70F0IfSet
// 0x1B70C8). The first hit steps that counter (StepCounter278_1C7C30 0x1C77C0(menu, i, 1)) and tells the part +0x264
// (vtable +0x34 slot +0x50, 0); when then all eight words match (Same8Words69F3F0 0x1C7BF0) the part is told 1 and
// +0x29C = +0x298 = 1, +0x2A0 = 0. With no hit (or a step) the range +0x260, when set, is scrolled (Scroll_1B6F20).
#include "ps2x_decomp.h"
namespace fn_001c7610 {
PS2X_DECOMP(0x1C7610, ScrollPickMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t step = reg64(ctx, 5);
    const Frame frame(ctx, 0xC0);
    const int saves[11][2] = {{16, 0xA0}, {19, 0x70}, {17, 0x90}, {18, 0x80}, {20, 0x60}, {21, 0x50},
                              {22, 0x40}, {23, 0x30}, {30, 0x20}, {31, 0x10}, {-1, 0}};
    for (const auto &sv : saves)
        if (sv[0] >= 0)
            std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xB0u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            if (sv[0] >= 0)
                std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xB0u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto tellPart = [&](uint32_t value) {
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        setReg(ctx, 5, value);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        return callAt(g.ld32(vt + 0x54u));
    };
    // EE mult: the low 32 bits of the product (sign-extended) in lo, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    setReg(ctx, 16, menu);
    setReg64(ctx, 19, step);
    ctx->f[20] = ctx->f[12];

    setReg(ctx, 2, g.ld32(menu + 0x298u));
    if (g.ld32(menu + 0x298u) != 0)
        return finish();
    callAt(0x1AE9B0u); // UseSlot_1AE9B0 (menu, step)
    if (step == 0 && (setReg(ctx, 2, g.ld32(menu + 0x2A4u)), g.ld32(menu + 0x2A4u) == 0))
    {
        const uint32_t box = frame.at(0u), boxes = 0x69F430u;
        setReg(ctx, 18, boxes);
        setReg(ctx, 23, box + 4u);
        setReg(ctx, 30, boxes + 0xCu);
        setReg(ctx, 22, box + 8u);
        setReg(ctx, 20, box + 0xCu);
        setReg(ctx, 21, 1u);
        for (uint32_t i = 0; i < 8u; ++i)
        {
            setReg(ctx, 17, i);
            setReg(ctx, 4, box);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0x10u);
            callAt(0x3124F4u); // memset(box, 0, 16)
            const uint32_t entry = boxes + mult(i, 0x14u);
            setReg(ctx, 4, box);
            setReg(ctx, 5, box + 4u);
            setReg(ctx, 7, box + 0xCu);
            setReg(ctx, 6, box + 8u);
            setReg(ctx, 9, entry + 0xCu);
            setReg(ctx, 3, entry);
            setReg(ctx, 8, entry);
            setReg(ctx, 2, entry);
            for (uint32_t k = 0; k < 4u; ++k)
            {
                ctx->f[k] = g.ldf(entry + 4u * k);
                g.stf(box + 4u * k, ctx->f[k]);
            }
            callAt(0x1B3680u); // DampFloats4_1B22E8
            setReg(ctx, 4, g.ld32(menu + 0x260u));
            setReg(ctx, 5, box);
            const uint32_t hit = callAt(0x1B70C8u); // Call1B70F0IfSet
            setReg(ctx, 4, menu);
            if (hit != 0)
            {
                setReg(ctx, 6, 1u);
                setReg(ctx, 5, i);
                callAt(0x1C77C0u); // StepCounter278_1C7C30
                tellPart(0u);
                setReg(ctx, 4, menu);
                const uint32_t same = callAt(0x1C7BF0u); // Same8Words69F3F0
                setReg(ctx, 5, 1u);
                if (same != 0)
                {
                    tellPart(1u);
                    g.st32(menu + 0x29Cu, 1u);
                    g.st32(menu + 0x2A0u, 0u);
                    g.st32(menu + 0x298u, 1u);
                }
                return finish();
            }
            setReg(ctx, 17, i + 1u);
            setReg(ctx, 2, i + 1u < 8u ? 1u : 0u);
            setReg(ctx, 4, box);
        }
    }
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg64(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20
    }
    finish();
}
} // namespace fn_001c7610

// ===== 0x1C77C0 StepCounter278_1C7C30 (was 001c77c0_StepCounter278_1C7C30.cpp) =====
// 0x1C77C0 StepCounter278_1C7C30(obj, i, up): counter = obj+0x278 + i*4, kind = the word at +0x10 of record i (0x14
// bytes) at 0x69F430. Up: counter += 1, wrapping to 0 at 2 for kind 0, at 4 for kind 2, at 10 otherwise. Down:
// counter -= 1, and below 0 it becomes 1 (kind 0), 3 (kind 2) or 9. Then 0x1C7C30(obj, i, old counter).
// (The game keeps i / old / obj in t0 / t1 / t2, and a3 changes on the way up; mirrored for the callee.)
#include "ps2x_decomp.h"
namespace fn_001c77c0 {
PS2X_DECOMP(0x1C77C0, StepCounter278_1C7C30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCounters = 0x278, kKinds = 0x69F430u, kKindSize = 0x14, kKind = 0x10;
    const uint64_t obj64 = reg64(ctx, 4), i64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64), i = static_cast<uint32_t>(i64);
    const uint32_t slot = obj + kCounters + (i << 2);
    const uint32_t old = g.ld32(slot);
    auto kind = [&]() { return g.ld32(kKinds + i * kKindSize + kKind); };
    if (reg64(ctx, 6) != 0)
    {
        setReg(ctx, 7, 0x6A0000u);
        const uint32_t n = old + 1u;
        g.st32(slot, n);
        bool more = true;
        if (kind() == 0 && !(static_cast<int32_t>(n) < 2))
        {
            g.st32(slot, 0);
            more = false;
        }
        if (more)
        {
            setReg(ctx, 7, i << 2);
            if (kind() == 2 && !(static_cast<int32_t>(g.ld32(slot)) < 4))
                g.st32(slot, 0);
            else if (!(static_cast<int32_t>(g.ld32(slot)) < 10))
                g.st32(slot, 0);
        }
    }
    else
    {
        const uint32_t n = old - 1u;
        g.st32(slot, n);
        if (static_cast<int32_t>(n) < 0)
        {
            const uint32_t k = kind();
            g.st32(slot, k == 0 ? 1u : k == 2 ? 3u : 9u);
        }
    }
    setReg64(ctx, 8, i64);
    setReg(ctx, 9, old);
    setReg64(ctx, 10, obj64);
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, i64);
    setReg(ctx, 6, old);
    call(rdram, ctx, runtime, 0x1C7C30u);
    retVoid(ctx);
}
} // namespace fn_001c77c0

// ===== 0x1C78D0 InitPumpObject_1C78D0 (was 001c78d0_InitPumpObject_1C78D0.cpp) =====
// 0x1C78D0 InitPumpObject_1C78D0(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69F2D8, clears
// +0x260 .. +0x274 and +0x298 .. +0x2B8, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260, copies the 32
// default bytes at 0x69F410 into +0x278, and looks up the names under keys 0x69F2A0 and 0x69F2B0 (0x206D58(name,
// 0)) into +0x268 and +0x26C. Returns obj. The function list runs this entry on into the next functions; only this
// first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c78d0 {
PS2X_DECOMP(0x1C78D0, InitPumpObject_1C78D0, ps2x_decomp::Calls)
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
    for (uint32_t off = 0x260u; off <= 0x274u; off += 4u)
        g.st32(obj + off, 0);
    for (uint32_t off = 0x298u; off <= 0x2B8u; off += 4u)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69F2D8u);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    const uint32_t defaults = 0x69F410u;
    uint64_t chunk[4];
    for (uint32_t k = 0; k < 4; ++k)
    {
        chunk[k] = g.ld64(defaults + k * 8u);
        g.st64(obj + 0x278u + k * 8u, chunk[k]);
    }
    const uint32_t name = f.at(0);
    setReg64(ctx, 7, chunk[1]); // left in a3, t0 and t1 by the copy
    setReg64(ctx, 8, chunk[2]);
    setReg(ctx, 9, defaults);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69F2A0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69F2B0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x26Cu, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    ret(ctx, obj);
}
} // namespace fn_001c78d0

// ===== 0x1C7A30 Dtor_69F2D8 (was 001c7a30_Dtor_69F2D8.cpp) =====
// 0x1C7A30 Dtor_69F2D8(obj, flags): destructor of the class with vtable 0x69F2D8 (+0x258): its sound at +0x260 is
// deleted (0x1B6D68(sound, 3)), the names at +0x268 and +0x26C freed (0x2022E0), each then cleared, and the base
// destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001c7a30 {
PS2X_DECOMP(0x1C7A30, Dtor_69F2D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69F2D8u);
    if (g.ld32(obj + 0x260u) != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {g.ld32(obj + 0x260u), 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t at : {0x268u, 0x26Cu})
    {
        if (g.ld32(obj + at) == 0)
            continue;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + at)});
        g.st32(obj + at, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
} // namespace fn_001c7a30

// ===== 0x1C7AB8 Update_1C7AB8 (was 001c7ab8_Update_1C7AB8.cpp) =====
// 0x1C7AB8 Update_1C7AB8(obj, on): runs 0x1AF2B8(obj, on); the parts named at +0x268 and +0x26C are looked up with
// 0x1B44D0 into +0x270 / +0x274 and a found one's count (+0x54) goes up with on set (all 64 bits), else down; then
// the sound at +0x260, if any, gets 0x1B6D90(sound, on). v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_001c7ab8 {
PS2X_DECOMP(0x1C7AB8, Update_1C7AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AF2B8u, {});
    for (const uint32_t at : {0x268u, 0x26Cu})
    {
        const uint32_t name = g.ld32(obj + at);
        if (name == 0)
            continue;
        const uint32_t part = call(rdram, ctx, runtime, 0x1B44D0u, {name});
        g.st32(obj + at + 8u, part);
        if (part != 0)
        {
            const uint32_t count = g.ld32(part + 0x54u) + (on != 0 ? 1u : 0xFFFFFFFFu);
            g.st32(part + 0x54u, count);
            setReg(ctx, 2, count);
        }
    }
    const uint32_t sound = g.ld32(obj + 0x260u);
    if (sound != 0)
    {
        setReg(ctx, 4, sound);
        setReg64(ctx, 5, on);
        call(rdram, ctx, runtime, 0x1B6D90u, {});
    }
    retVoid(ctx);
}
} // namespace fn_001c7ab8

// ===== 0x1C7B70 Set264_1C7B70 (was 001c7b70_Set264_1C7B70.cpp) =====
// 0x1C7B70 Set264_1C7B70(obj, value): the word at obj+0x264 = value.
#include "ps2x_decomp.h"
namespace fn_001c7b70 {
PS2X_DECOMP(0x1C7B70, Set264_1C7B70, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001c7b70

// ===== 0x1C7B78 Update_1C7B78 (was 001c7b78_Update_1C7B78.cpp) =====
// 0x1C7B78 Update_1C7B78(obj, tick): runs 0x1C7C50(obj, tick; f12 = dt at tick+4); while the timer (+0x29C) runs,
// the time (+0x2A0) grows by dt and from 2.0 on 0x1AFB78(+0x44's, 1, 1) runs and the timer stops. v0 is what the
// game leaves (the timer word, or that call's result).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.le.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c7b78 {
PS2X_DECOMP(0x1C7B78, Update_1C7B78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tick = arg(ctx, 1);
    ctx->f[12] = g.ldf(tick + 0x4u);
    call(rdram, ctx, runtime, 0x1C7C50u, {});
    const uint32_t timer = g.ld32(obj + 0x29Cu);
    if (timer == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(tick + 0x4u);
    ctx->f[2] = 2.0f;
    ctx->f[1] = FPU_ADD_S(g.ldf(obj + 0x2A0u), ctx->f[0]);
    g.stf(obj + 0x2A0u, ctx->f[1]);
    if (!FPU_C_LE_S(ctx->f[2], ctx->f[1]))
    {
        ret(ctx, timer);
        return;
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
    g.st32(obj + 0x29Cu, 0);
    retVoid(ctx);
}
} // namespace fn_001c7b78

// ===== 0x1C7BF0 Same8Words69F3F0 (was 001c7bf0_Same8Words69F3F0.cpp) =====
// 0x1C7BF0 Same8Words69F3F0(obj): 1 if the 8 words at obj+0x278 equal the 8 at 0x69F3F0, else 0 (all 8 compared).
#include "ps2x_decomp.h"
namespace fn_001c7bf0 {
PS2X_DECOMP(0x1C7BF0, Same8Words69F3F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0) + 0x278u, b = 0x69F3F0u;
    uint32_t same = 1;
    for (int k = 0; k < 8; ++k, a += 4, b += 4)
        if (g.ld32(a) != g.ld32(b))
            same = 0;
    ret(ctx, same);
}
} // namespace fn_001c7bf0

// ===== 0x1C7C30 StartTimer2A4 (was 001c7c30_StartTimer2A4.cpp) =====
// 0x1C7C30 StartTimer2A4(obj, value, value2): obj+0x2AC = c, +0x2A4 = 1, +0x2A8 = b, +0x2B0 = 0, +0x2B8 = 0; returns
// 1.
#include "ps2x_decomp.h"
namespace fn_001c7c30 {
PS2X_DECOMP(0x1C7C30, StartTimer2A4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2);
    g.st32(obj + 0x2AC, value2);
    g.st32(obj + 0x2A4, 1);
    g.st32(obj + 0x2A8, value);
    g.st32(obj + 0x2B0, 0);
    g.st32(obj + 0x2B8, 0);
    ret(ctx, 1);
}
} // namespace fn_001c7c30

// ===== 0x1C7C50 StepFade_1C7C50 (was 001c7c50_StepFade_1C7C50.cpp) =====
// 0x1C7C50 StepFade_1C7C50(obj): while +0x2A4 is set, moves the value +0x2B0 toward +0x2B8 with 0x1B4078(obj +0x2B0,
// obj +0x2B8, f13 = 0.2, f14 = +0x2B4, f15 = 0, f16 = 1) and keeps +0x2A4 = whether it is still moving. Returns that
// (0 when it was not set). The function list runs this entry on into the next functions; only this first function
// is written here.
#include "ps2x_decomp.h"
namespace fn_001c7c50 {
PS2X_DECOMP(0x1C7C50, StepFade_1C7C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    if (g.ld32(obj + 0x2A4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[13] = asFloat(0x3E4CCCCDu);
    ctx->f[14] = g.ldf(obj + 0x2B4u);
    ctx->f[15] = 0.0f;
    ctx->f[16] = 1.0f;
    const uint32_t moving = call(rdram, ctx, runtime, 0x1B4078u, {obj + 0x2B0u, obj + 0x2B8u}) != 0 ? 1u : 0u;
    g.st32(obj + 0x2A4u, moving);
    ret(ctx, moving);
}
} // namespace fn_001c7c50

// ===== 0x1C7CA8 DrawDialMenu_1C7CA8 (was 001c7ca8_DrawDialMenu_1C7CA8.cpp) =====
// 0x1C7CA8 DrawDialMenu(menu, view): draws a dial menu. After ForEach_1AF040 it draws the dial face (texture +0x290,
// sprite 0x69F6D0) at the position from 0x3398F4.., moved 131 to the right unless Global33830CHas198 is set, turned
// by the angle +0x288 (degrees, negated, times pi/180 as 0x3C8EFA35) with RotateQuad_1B3490; then, with texture
// +0x298, the two hands: the first unless +0x27C is set and the second unless +0x280 is set (they differ only in
// their y, 0x339928 and 0x33992C). Every quad is scaled by 1 / view+0x80 and sent with CallHook730FF8_4. Last, a
// present marker +0x260 is drawn (DrawMarker_1B6E38(marker, view)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c7ca8 {
PS2X_DECOMP(0x1C7CA8, DrawDialMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x290);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x250}, {18, 0x240}, {16, 0x260}, {19, 0x230}, {20, 0x220}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x210u)), &ctx->r[31], 8);
    g.stf(frame.at(0x280u), ctx->f[22]);
    g.stf(frame.at(0x278u), ctx->f[21]);
    g.stf(frame.at(0x270u), ctx->f[20]);
    setReg(ctx, 17, menu);
    setReg(ctx, 18, view);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t face = sp + 0x10u, hand = sp + 0x110u;
    const uint32_t sprite = 0x69F6D0u, layer = 0x730FC8u;

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    ctx->f[1] = g.ldf(view + 0x80u);
    ctx->f[0] = 1.0f;
    setReg(ctx, 1, 0x3F800000u);
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[22] = scale;
    setReg(ctx, 4, g.ld32(menu + 0x290u));
    callAt(0x1B4010u); // Submit_1B4010(face texture)
    setReg(ctx, 4, face);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x100u);
    callAt(0x3124F4u); // memset(face, 0, 0x100)
    const uint32_t has198 = callAt(0x1B22E8u); // Global33830CHas198
    setReg(ctx, 2, 0x340000u);
    if (has198 != 0)
        ctx->f[1] = 0.0f;
    else
    {
        setReg(ctx, 1, 0x43030000u);
        ctx->f[1] = 131.0f;
    }
    ctx->f[0] = g.ldf(0x3398F8u);
    ctx->f[12] = add_s(ctx->f[0], ctx->f[1]);
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 2, 0x730000u);
    ctx->f[14] = g.ldf(0x3398F4u);
    setReg(ctx, 20, layer);
    ctx->f[20] = 0.0f;
    setReg(ctx, 2, 0x6A0000u);
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[21] = 1.0f;
    ctx->f[13] = g.ldf(0x3398FCu);
    setReg(ctx, 19, sprite);
    ctx->f[16] = g.ldf(layer + 0x18u);
    setReg(ctx, 4, face);
    ctx->f[15] = ctx->f[14];
    g.stf(sp, 1.0f);
    ctx->f[17] = scale;
    g.stf(sp + 8u, 1.0f);
    ctx->f[18] = 0.0f;
    ctx->f[19] = 0.0f;
    setReg(ctx, 6, 0u);
    setReg(ctx, 5, sprite);
    callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(face, sprite, 0)
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 1, 0x3C8EFA35u);
    ctx->f[0] = 0.0174532924f; // 0x3C8EFA35
    setReg(ctx, 4, face);
    ctx->f[14] = g.ldf(0x339900u);
    ctx->f[13] = 0.0f;
    setReg(ctx, 5, 1u);
    ctx->f[12] = mul_s(-g.ldf(menu + 0x288u), ctx->f[0]);
    callAt(0x1B3490u); // RotateQuad_1B3490(face, 1)
    setReg(ctx, 4, face);
    setReg(ctx, 5, 4u);
    callAt(0x1B3FE0u); // CallHook730FF8_4(face, 4)
    setReg(ctx, 4, g.ld32(menu + 0x298u));
    callAt(0x1B4010u); // Submit_1B4010(hand texture)
    setReg(ctx, 16, hand);
    setReg(ctx, 5, 0u);
    setReg(ctx, 4, hand);
    setReg(ctx, 6, 0x100u);
    callAt(0x3124F4u); // memset(hand, 0, 0x100)

    // one hand at height y (both the same apart from that)
    const auto drawHand = [&](uint32_t yAt, bool first) {
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, 0x340000u);
        if (first)
            setReg(ctx, 7, 0x340000u); // only the first hand leaves the page base in a3
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[14] = g.ldf(0x33991Cu);
        ctx->f[15] = g.ldf(0x339920u);
        ctx->f[12] = g.ldf(0x339924u);
        ctx->f[13] = g.ldf(yAt);
        ctx->f[17] = scale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp, 1.0f);
        g.stf(sp + 8u, 1.0f);
        setReg(ctx, 4, hand);
        setReg(ctx, 5, sprite);
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(hand, sprite, 1)
        setReg(ctx, 4, hand);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(hand, 4)
    };
    const uint32_t first = g.ld32(menu + 0x27Cu);
    setReg(ctx, 3, first);
    if (first == 0)
        drawHand(0x339928u, true);
    setReg(ctx, 2, g.ld32(menu + 0x280u));
    if (g.ld32(menu + 0x280u) == 0)
        drawHand(0x33992Cu, false);

    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, view);
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x210u)), 8);
    ctx->f[22] = g.ldf(frame.at(0x280u));
    ctx->f[21] = g.ldf(frame.at(0x278u));
    ctx->f[20] = g.ldf(frame.at(0x270u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_001c7ca8

// ===== 0x1C7EE8 Start_1C7EE8 (was 001c7ee8_Start_1C7EE8.cpp) =====
// 0x1C7EE8 Start_1C7EE8(obj): 0x1B40B8(obj+0x284, obj+0x288) with f13/f14/f15 from 0x339908/0x339914/0x339918; when
// that returns 0 it reads a flag (0 unless set) through 0x1F48D0, 0x1F4F58(h, *0x3398F0, 0) and 0x1F4D20(h,
// 0x69F5A8, &flag). With the flag set: +0x268/+0x26C/+0x27C = 1, +0x270/+0x274/+0x278 = 0 and method 0x54 (vtable at
// +0x34) of *(+0x264) with 2. Without it: the same method with 1, then +0x280 = 1, +0x274 = 2, +0x284 and +0x268 = 0.
#include "ps2x_decomp.h"
namespace fn_001c7ee8 {
PS2X_DECOMP(0x1C7EE8, Start_1C7EE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x1F4D20 sees next to the flag
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    ctx->f[15] = g.ldf(0x339918u);
    ctx->f[13] = g.ldf(0x339908u);
    ctx->f[14] = g.ldf(0x339914u);
    if (call(rdram, ctx, runtime, 0x1B40B8u, {obj + 0x284u, obj + 0x288u}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t flag = f.at(0);
    const uint32_t name = g.ld32(0x3398F0u);
    g.st32(flag, 0);
    uint32_t h = call(rdram, ctx, runtime, 0x1F48D0u, {});
    if (h != 0)
    {
        h = call(rdram, ctx, runtime, 0x1F4F58u, {h, name, 0});
        if (h != 0)
            call(rdram, ctx, runtime, 0x1F4D20u, {h, 0x69F5A8u, flag});
    }
    const bool set = g.ld32(flag) != 0;
    if (set)
    {
        g.st32(obj + 0x274u, 0);
        g.st32(obj + 0x27Cu, 1);
        g.st32(obj + 0x26Cu, 1);
        g.st32(obj + 0x278u, 0);
        g.st32(obj + 0x270u, 0);
        g.st32(obj + 0x268u, 1);
    }
    const uint32_t self = g.ld32(obj + 0x264u);
    const uint32_t vt = g.ld32(self + 0x34u);
    const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
    const uint32_t fn = g.ld32(vt + 0x54u);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {self + off, set ? 2u : 1u, self});
    if (!set)
    {
        g.st32(obj + 0x280u, 1);
        g.st32(obj + 0x274u, 2);
        g.st32(obj + 0x284u, 0);
        g.st32(obj + 0x268u, 0);
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 2);
    }
    retVoid(ctx);
}
} // namespace fn_001c7ee8

// ===== 0x1C8000 StaticInit_1C8000 (was 001c8000_StaticInit_1C8000.cpp) =====
// 0x1C8000 StaticInit_1C8000(init, priority): for (1, 0xFFFF): *0x6F86B0 = *0x3398F4 * 0.5 and *0x6F86B4 =
// 1 / *0x339910.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c8000 {
PS2X_DECOMP(0x1C8000, StaticInit_1C8000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, 0x340000u);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float inv = FPU_DIV_S(1.0f, g.ldf(0x339910u));
    const float half = FPU_MUL_S(g.ldf(0x3398F4u), 0.5f);
    g.stf(0x6F86B0u, half);
    g.stf(0x6F86B4u, inv);
    ctx->f[0] = half;
    ctx->f[1] = 0.5f;
    ctx->f[2] = inv;
    ctx->f[3] = g.ldf(0x339910u);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, 0x700000u);
    retVoid(ctx);
}
} // namespace fn_001c8000

// ===== 0x1C8058 InitGateObject_1C8058 (was 001c8058_InitGateObject_1C8058.cpp) =====
// 0x1C8058 InitGateObject_1C8058(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69F5C0, clears
// +0x260 .. +0x28C and +0x294, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260 and looks up the names
// under keys 0x69F588 and 0x69F598 (0x206D58(name, 0)) into +0x28C and +0x294. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c8058 {
PS2X_DECOMP(0x1C8058, InitGateObject_1C8058, ps2x_decomp::Calls)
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
    const uint32_t cleared[13] = {0x260u, 0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u, 0x278u, 0x27Cu, 0x280u, 0x284u, 0x288u, 0x28Cu, 0x294u};
    for (const uint32_t off : cleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69F5C0u);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69F588u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x28Cu, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69F598u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x294u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    ret(ctx, obj);
}
} // namespace fn_001c8058

// ===== 0x1C8168 Dtor_69F5C0 (was 001c8168_Dtor_69F5C0.cpp) =====
// 0x1C8168 Dtor_69F5C0(obj, flags): destructor of the class with vtable 0x69F5C0 (+0x258): its sound at +0x260 is
// deleted (0x1B6D68(sound, 3)), the names at +0x28C and +0x294 freed (0x2022E0), each then cleared, and the base
// destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001c8168 {
PS2X_DECOMP(0x1C8168, Dtor_69F5C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69F5C0u);
    if (g.ld32(obj + 0x260u) != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {g.ld32(obj + 0x260u), 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t at : {0x28Cu, 0x294u})
    {
        if (g.ld32(obj + at) == 0)
            continue;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + at)});
        g.st32(obj + at, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
} // namespace fn_001c8168

// ===== 0x1C81F0 Stop_1C81F0 (was 001c81f0_Stop_1C81F0.cpp) =====
// 0x1C81F0 Stop_1C81F0(obj): runs 0x1AEF80(obj), stops the sound at +0x260 (if any, 0x1B6DF0(sound, 4)), clears the
// flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0) and resets obj's timers (+0x274, +0x280,
// +0x27C, +0x268, +0x270 = 0; +0x288 = the float at 0x339914). v0 is the state pointer, f0 that float.
#include "ps2x_decomp.h"
namespace fn_001c81f0 {
PS2X_DECOMP(0x1C81F0, Stop_1C81F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    if (g.ld32(obj + 0x260u) != 0)
        call(rdram, ctx, runtime, 0x1B6DF0u, {g.ld32(obj + 0x260u), 4u});
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 0);
    const uint32_t state = g.ld32(obj + 0x44u);
    g.st32(state + 0x1D0u, 0);
    ctx->f[0] = g.ldf(0x339914u);
    g.st32(obj + 0x274u, 0);
    g.stf(obj + 0x288u, ctx->f[0]);
    for (uint32_t o : {0x280u, 0x27Cu, 0x268u, 0x270u})
        g.st32(obj + o, 0);
    setReg(ctx, 3, 0x340000u); // the game's registers (lui base, loop counter and test)
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 8);
    ret(ctx, state);
}
} // namespace fn_001c81f0

// ===== 0x1C8288 Reset_1C8288 (was 001c8288_Reset_1C8288.cpp) =====
// 0x1C8288 Reset_1C8288(obj): clears +0x20, tells the object at +0x264 to start or stop (virtual method at vtable
// (+0x34) +0x44, this adjusted by the short at +0x40, when +0x268 is set; else +0x4C, adjust +0x48) and sets the
// flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0) to 1. v0 is the state pointer.
#include "ps2x_decomp.h"
namespace fn_001c8288 {
PS2X_DECOMP(0x1C8288, Reset_1C8288, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const bool started = g.ld32(obj + 0x268u) != 0;
    const uint32_t target = g.ld32(obj + 0x264u);
    const uint32_t vtable = g.ld32(target + 0x34u);
    const uint32_t fnAt = started ? 0x44u : 0x4Cu, adjustAt = started ? 0x40u : 0x48u;
    setReg(ctx, 5, target);
    call(rdram, ctx, runtime, g.ld32(vtable + fnAt),
         {target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + adjustAt)))});
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    const uint32_t state = g.ld32(obj + 0x44u);
    g.st32(state + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    setReg(ctx, 4, 1); // the game's loop registers
    setReg(ctx, 5, 8);
    setReg(ctx, 6, 1);
    ret(ctx, state);
}
} // namespace fn_001c8288

// ===== 0x1C8328 Update_1C8328 (was 001c8328_Update_1C8328.cpp) =====
// 0x1C8328 Update_1C8328(obj, on): runs 0x1AF2B8(obj, on); the parts named at +0x28C and +0x294 are looked up with
// 0x1B44D0 into +0x290 / +0x298 and a found one's count (+0x54) goes up with on set (all 64 bits), else down; then
// the sound at +0x260, if any, gets 0x1B6D90(sound, on). v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_001c8328 {
PS2X_DECOMP(0x1C8328, Update_1C8328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AF2B8u, {});
    for (const uint32_t at : {0x28Cu, 0x294u})
    {
        const uint32_t name = g.ld32(obj + at);
        if (name == 0)
            continue;
        const uint32_t part = call(rdram, ctx, runtime, 0x1B44D0u, {name});
        g.st32(obj + at + 4u, part);
        if (part != 0)
        {
            const uint32_t count = g.ld32(part + 0x54u) + (on != 0 ? 1u : 0xFFFFFFFFu);
            g.st32(part + 0x54u, count);
            setReg(ctx, 2, count);
        }
    }
    const uint32_t sound = g.ld32(obj + 0x260u);
    if (sound != 0)
    {
        setReg(ctx, 4, sound);
        setReg64(ctx, 5, on);
        call(rdram, ctx, runtime, 0x1B6D90u, {});
    }
    retVoid(ctx);
}
} // namespace fn_001c8328

// ===== 0x1C83E0 Set264_1C83E0 (was 001c83e0_Set264_1C83E0.cpp) =====
// 0x1C83E0 Set264_1C83E0(obj, value): the word at obj+0x264 = value.
#include "ps2x_decomp.h"
namespace fn_001c83e0 {
PS2X_DECOMP(0x1C83E0, Set264_1C83E0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001c83e0

// ===== 0x1C83E8 Update_1C83E8 (was 001c83e8_Update_1C83E8.cpp) =====
// 0x1C83E8 Update_1C83E8(obj, tick): runs 0x1C85C0(obj, tick; f12 = dt at tick+4); while the timer (+0x26C) runs,
// the time (+0x278) grows by dt and once the limit (float at 0x339904) is reached, 0x1AFB78(+0x44's, 1, 1) runs and
// the timer stops.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.le.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c83e8 {
PS2X_DECOMP(0x1C83E8, Update_1C83E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tick = arg(ctx, 1);
    ctx->f[12] = g.ldf(tick + 0x4u);
    call(rdram, ctx, runtime, 0x1C85C0u, {});
    if (g.ld32(obj + 0x26Cu) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    ctx->f[1] = g.ldf(tick + 0x4u);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x278u), ctx->f[1]);
    g.stf(obj + 0x278u, ctx->f[0]);
    ctx->f[1] = g.ldf(0x339904u);
    setReg(ctx, 5, 1);
    if (!FPU_C_LE_S(ctx->f[1], ctx->f[0]))
    {
        ret(ctx, 0x340000u);
        return;
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
    g.st32(obj + 0x26Cu, 0);
    retVoid(ctx);
}
} // namespace fn_001c83e8

// ===== 0x1C8460 ScrollRangeMenu_1C8460 (was 001c8460_ScrollRangeMenu_1C8460.cpp) =====
// 0x1C8460 ScrollRangeMenu(menu, step, amount f12): scrolls a range menu. When the menu is not fading (+0x270) and
// has no lock (+0x26C) it uses its slot (UseSlot_1AE9B0); with step 0 it measures how far the range +0x260 is from
// its home point (431,96), or (386,96) when Global33830CHas198 (0x1B22E8) is set, and when that distance
// (V2dLength24EAD0) is below the limit at 0x6F86B0 it tells the part +0x264 (method +0x50) and starts the fade
// (StartFade270 0x1C85A0). Then the range, when present, is scrolled (Scroll_1B6F20(range, step, amount)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c8460 {
PS2X_DECOMP(0x1C8460, ScrollRangeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[17], 16);
    g.stf(frame.at(0x60u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 17, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    const auto measure = [&]() {
        const uint32_t sp = frame.at(0u);
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 8u);
        callAt(0x3124F4u); // memset(local, 0, 8)
        setReg(ctx, 4, sp + 0x20u);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 8u);
        callAt(0x3124F4u); // memset(home, 0, 8)
        const uint32_t has198 = callAt(0x1B22E8u); // Global33830CHas198
        const float homeX = has198 != 0 ? 386.0f : 431.0f;
        g.stf(sp + 0x20u, homeX);
        g.stf(sp + 0x24u, 96.0f);
        const uint64_t home = g.ldu64(sp + 0x20u);
        g.stu64(sp + 0x10u, home);
        const uint32_t range = g.ld32(menu + 0x260u);
        setReg(ctx, 2, range);
        g.stf(sp, sub_s(g.ldf(range), g.ldf(sp + 0x10u)));
        ctx->f[2] = g.ldf(sp + 0x14u);
        ctx->f[0] = sub_s(g.ldf(range + 4u), ctx->f[2]);
        ctx->f[1] = g.ldf(sp);
        g.stf(sp + 4u, ctx->f[0]);
        setReg(ctx, 4, sp);
        callAt(0x24EAD0u); // V2dLength24EAD0
        setReg(ctx, 2, 0x700000u);
        ctx->f[1] = g.ldf(0x6F86B0u);
        setReg(ctx, 5, 0u);
        if (!lt_s(ctx->f[0], ctx->f[1]))
            return;
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u)); // part's method +0x50
        setReg(ctx, 4, menu);
        callAt(0x1C85A0u); // StartFade270
    };

    if (g.ld32(menu + 0x270u) == 0)
    {
        setReg(ctx, 2, g.ld32(menu + 0x270u));
        const uint32_t lock = g.ld32(menu + 0x26Cu);
        setReg(ctx, 2, lock);
        if (lock == 0)
        {
            callAt(0x1AE9B0u); // UseSlot_1AE9B0 (menu, step)
            if (step == 0)
                measure();
        }
    }
    else
        setReg(ctx, 2, g.ld32(menu + 0x270u));

    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0x60u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_001c8460

// ===== 0x1C85A0 StartFade270 (was 001c85a0_StartFade270.cpp) =====
// 0x1C85A0 StartFade270(obj): obj+0x284 = 0, +0x274 = 1, the float +0x288 = the one at 0x339914, +0x270 = 1; returns
// 1.
#include "ps2x_decomp.h"
namespace fn_001c85a0 {
PS2X_DECOMP(0x1C85A0, StartFade270, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x284, 0);
    const float t1 = g.ldf(0x339914u);
    g.st32(obj + 0x274, 1);
    g.stf(obj + 0x288, t1);
    g.st32(obj + 0x270, 1);
    ctx->f[0] = t1;
    ret(ctx, 1);
}
} // namespace fn_001c85a0

// ===== 0x1C85C0 UpdateByState274 (was 001c85c0_UpdateByState274.cpp) =====
// 0x1C85C0 UpdateByState274(obj): when obj+0x270 is set, runs the handler for the state at obj+0x274: 1 ->
// 0x1C7EE8(obj), 2 -> 0x1C8638(obj), 3 -> 0x1C8698(obj). Otherwise returns 1 (3 for states above 3), as in the game.
#include "ps2x_decomp.h"
namespace fn_001c85c0 {
PS2X_DECOMP(0x1C85C0, UpdateByState274, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x270u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x274u));
    uint32_t handler = 0;
    if (state == 1)
        handler = 0x1C7EE8u;
    else if (state == 2)
        handler = 0x1C8638u;
    else if (state == 3)
        handler = 0x1C8698u;
    if (handler == 0)
    {
        ret(ctx, state < 2 ? 1u : 3u);
        return;
    }
    call(rdram, ctx, runtime, handler);
    retVoid(ctx);
}
} // namespace fn_001c85c0

// ===== 0x1C8638 AddTime_1C8638 (was 001c8638_AddTime_1C8638.cpp) =====
// 0x1C8638 AddTime_1C8638(obj, dt f12): obj+0x284 += dt; once it reaches *0x33990C, obj+0x274 = 3, it restarts from 0
// and obj+0x264's method 0x54 (vtable at +0x34) runs with 3.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c8638 {
PS2X_DECOMP(0x1C8638, AddTime_1C8638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = FPU_ADD_S(g.ldf(obj + 0x284u), ctx->f[12]);
    g.stf(obj + 0x284u, t);
    const float limit = g.ldf(0x33990Cu);
    ctx->f[0] = t;
    ctx->f[1] = limit;
    setReg(ctx, 2, 3);
    if (FPU_C_OLE_S(limit, t))
    {
        const uint32_t target = g.ld32(obj + 0x264u);
        g.st32(obj + 0x274u, 3);
        g.st32(obj + 0x284u, 0);
        const uint32_t vt = g.ld32(target + 0x34u);
        const uint32_t self = target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x54u), {self, 3, target});
    }
    retVoid(ctx);
}
} // namespace fn_001c8638

// ===== 0x1C8698 CheckRange_1B4078 (was 001c8698_CheckRange_1B4078.cpp) =====
// 0x1C8698 CheckRange_1B4078(obj): obj+0x270 = (0x1B4078(obj+0x284, obj+0x288, f13..f16 = floats at 0x339910,
// 0x6F86B4, 0x339918, 0x339914) != 0); when 0: obj+0x280 = 0, obj+0x26C = 1, obj+0x278 = 0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001c8698 {
PS2X_DECOMP(0x1C8698, CheckRange_1B4078, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    ctx->f[15] = g.ldf(0x339918u);
    ctx->f[13] = g.ldf(0x339910u);
    ctx->f[14] = g.ldf(0x6F86B4u);
    ctx->f[16] = g.ldf(0x339914u);
    setReg(ctx, 4, o + 0x284u);
    setReg(ctx, 5, o + 0x288u);
    setReg(ctx, 6, 0x340000u);
    call(rdram, ctx, runtime, 0x1B4078u);
    const uint32_t r = reg64(ctx, 2) != 0 ? 1u : 0u;
    g.st32(o + 0x270u, r);
    if (r == 0)
    {
        g.st32(o + 0x280u, 0);
        g.st32(o + 0x26Cu, 1);
        g.st32(o + 0x278u, 0);
    }
    ret(ctx, 1);
}
} // namespace fn_001c8698

// ===== 0x1C8700 Call1C8000_1_FFFF (was 001c8700_Call1C8000_1_FFFF.cpp) =====
// 0x1C8700 Call1C8000_1_FFFF(): calls 0x1C8000(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_001c8700 {
PS2X_DECOMP(0x1C8700, Call1C8000_1_FFFF, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1C8000u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001c8700

// ===== 0x1C8720 ConstructRangeMenu_1C8720 (was 001c8720_ConstructRangeMenu_1C8720.cpp) =====
// 0x1C8720 ConstructRangeMenu(obj, reader): constructor of a menu object with a value range. After the base
// constructor (0x1AE5A0) it sets the vtable +0x258 = 0x69F838, +0x278 = +0x418 = 1, +0x38C = 35, +0x3C8 = 6,
// +0x424 = 1.1111112, clears its fields and the 0xC8 bytes at +0x2C4 (memset 0x3124F4), and makes the range +0x264
// (a 0x1C-byte block from 0x2023C0, InitRange2_446 0x1B6D10). From the reader it takes the ids of the texts
// 0x69F7A0 / B0 / C0 / D0 into +0x280..+0x28C and 0x69F7E0 / E8 / F8 / 0x69F808 into +0x3E0..+0x3EC (IdHash 0x197100
// with -1, left as they are when empty) and copies of the six texts keyed by 0x339938.. into +0x400.. (DuplicateString
// 0x206D58), each read into a cleared 0x80-byte buffer (ReadQuotedText 0x197CB0). The range gets f13 = [0x69FA04] and
// f12 = that + [0x69FA0C] (SetFloatsC10 0x1B6E28); the four bytes +0x3DC.. are cleared. Returns obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c8720 {
PS2X_DECOMP(0x1C8720, ConstructRangeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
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
    // the text under key into the cleared buffer; true when it is not empty
    const auto read = [&](uint32_t key) {
        args({sp, 0u, 0x80u});
        callAt(kMemset);
        args({reader, key, sp, 0x80u});
        callAt(0x197CB0u); // ReadQuotedText
        setReg(ctx, 4, sp);
        return static_cast<int8_t>(g.ld8(sp)) != 0;
    };

    callAt(0x1AE5A0u); // the base constructor (obj, reader)
    g.st32(obj + 0x258u, 0x69F838u);
    g.st32(obj + 0x278u, 1u);
    g.stf(obj + 0x38Cu, 35.0f);
    g.st32(obj + 0x3C8u, 6u);
    for (uint32_t off : {0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u})
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x27Cu; off <= 0x2A0u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off : {0x2B0u, 0x2B4u, 0x390u, 0x394u, 0x398u})
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x3A8u; off <= 0x3C4u; off += 4u)
        g.st32(obj + off, 0u);
    for (uint32_t off = 0x3E0u; off <= 0x3FCu; off += 4u)
        g.st32(obj + off, 0u);
    g.st32(obj + 0x41Cu, 0u);
    g.st32(obj + 0x420u, 0u);
    g.st32(obj + 0x418u, 1u);
    g.stf(obj + 0x424u, std::bit_cast<float>(0x3F8E38E4u));
    ctx->f[0] = std::bit_cast<float>(0x3F8E38E4u);
    args({obj + 0x2C4u, 0u, 0xC8u, 1u});
    callAt(kMemset);
    args({0x1Cu, 2u});
    const uint32_t block = callAt(0x2023C0u);
    args({block});
    const uint32_t range = callAt(0x1B6D10u); // InitRange2_446
    g.st32(obj + 0x264u, range);
    const uint32_t ids[8][2] = {{0x69F7A0u, 0x280u}, {0x69F7B0u, 0x284u}, {0x69F7C0u, 0x288u}, {0x69F7D0u, 0x28Cu},
                                {0x69F7E0u, 0x3E0u}, {0x69F7E8u, 0x3E4u}, {0x69F7F8u, 0x3E8u}, {0x69F808u, 0x3ECu}};
    for (const auto &id : ids)
        if (read(id[0]))
        {
            args({sp, ~0u});
            g.st32(obj + id[1], callAt(0x197100u)); // IdHash
        }
    for (uint32_t i = 0; i < 6u; ++i)
        if (read(g.ld32(0x339938u + 4u * i)))
        {
            args({sp, 0u});
            g.st32(obj + 0x400u + 4u * i, callAt(0x206D58u)); // DuplicateString
        }
    args({g.ld32(obj + 0x264u)});
    // PS2RECOMP-QUIRK: add.s with host float rules
    ctx->f[13] = g.ldf(0x69FA04u);
    ctx->f[12] = add_s(ctx->f[13], g.ldf(0x69FA0Cu));
    callAt(0x1B6E28u); // SetFloatsC10
    for (uint32_t k = 0; k < 4u; ++k)
        g.st8(obj + 0x3DCu + k, 0u);
    return finish(obj);
}
} // namespace fn_001c8720

// ===== 0x1C8AF8 ResetRangeMenu_1C8AF8 (was 001c8af8_ResetRangeMenu_1C8AF8.cpp) =====
// 0x1C8AF8 ResetRangeMenu(menu): resets a range menu. After UpdateFlag14From17E428 (0x1AEF80) its range +0x264, when
// set, goes to the middle (SetRange256Mid 0x1B6DF0). The block +0x44 has +0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0,
// +0x1F8, +0x1FC, +0x1D8 and +0x1DC cleared, and the eight texts +0x280..+0x28C / +0x3E0..+0x3EC are sent to it
// (SendTo_1B25F0) with the answers kept in +0x290..+0x29C / +0x3F0, +0x3F8, +0x3FC, +0x3F4. Then Reset_1C8C20 and
// SetPartsState_1C9A28 (with +0x274), whose answer it returns.
#include "ps2x_decomp.h"
namespace fn_001c8af8 {
PS2X_DECOMP(0x1C8AF8, ResetRangeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    callAt(0x1AEF80u); // UpdateFlag14From17E428 (menu)
    const uint32_t range = g.ld32(menu + 0x264u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, 4u);
    if (range != 0)
        callAt(0x1B6DF0u); // SetRange256Mid
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(menu + 0x44u) + 4u * i + 0x1D0u, 0u);
    for (uint32_t off : {0xF4u, 0x2Cu, 0x1D0u, 0x1F8u, 0x1FCu, 0x1D8u, 0x1DCu})
        g.st32(g.ld32(menu + 0x44u) + off, 0u);
    const uint32_t texts[8][2] = {{0x280u, 0x290u}, {0x284u, 0x294u}, {0x288u, 0x298u}, {0x28Cu, 0x29Cu},
                                  {0x3E0u, 0x3F0u}, {0x3E4u, 0x3F8u}, {0x3E8u, 0x3FCu}, {0x3ECu, 0x3F4u}};
    for (const auto &t : texts)
    {
        setReg(ctx, 4, g.ld32(menu + 0x44u));
        setReg(ctx, 5, g.ld32(menu + t[0]));
        g.st32(menu + t[1], callAt(0x1B25F0u)); // SendTo_1B25F0
    }
    setReg(ctx, 4, menu);
    callAt(0x1C8C20u); // Reset_1C8C20
    setReg(ctx, 4, menu);
    setReg(ctx, 5, g.ld32(menu + 0x274u));
    return finish(callAt(0x1C9A28u)); // SetPartsState_1C9A28
}
} // namespace fn_001c8af8

// ===== 0x1C8C20 Reset_1C8C20 (was 001c8c20_Reset_1C8C20.cpp) =====
// 0x1C8C20 Reset_1C8C20(obj): clears +0x26C/+0x270/+0x274/+0x27C with +0x278 = 1 and calls 0x1C8D38(obj) with
// f12 = 45.0; clears +0x398/+0x3A8/+0x3AC/+0x3B0, copies the 12 bytes at 0x69F9A0 to +0x39C and calls
// 0x1CA0A0(obj, 0). Then +0x3C8 = 6, +0x3B4 = 0, +0x3B8/+0x3BC/+0x3C0 = 0.0, the four words +0x3CC..+0x3D8 = 6 and
// the six floats +0x2D4..+0x2E8 of each of the five 0x28-byte rows from +0x2D4 = 0.0.
#include "ps2x_decomp.h"
namespace fn_001c8c20 {
PS2X_DECOMP(0x1C8C20, Reset_1C8C20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x274u, 0);
    g.st32(obj + 0x26Cu, 0);
    g.st32(obj + 0x270u, 0);
    g.st32(obj + 0x27Cu, 0);
    g.st32(obj + 0x278u, 1);
    setReg(ctx, 2, 1);
    ctx->f[12] = 45.0f;
    call(rdram, ctx, runtime, 0x1C8D38u, {});
    g.st32(obj + 0x398u, 0);
    g.st32(obj + 0x3ACu, 0);
    g.st32(obj + 0x3A8u, 0);
    g.st32(obj + 0x3B0u, 0);
    const uint32_t kDefault = 0x69F9A0u;
    const uint32_t w0 = g.ld32(kDefault), w1 = g.ld32(kDefault + 4u), w2 = g.ld32(kDefault + 8u);
    g.st32(obj + 0x39Cu, w0);
    g.st32(obj + 0x3A0u, w1);
    g.st32(obj + 0x3A4u, w2);
    setReg(ctx, 2, 0x6A0000u);
    setReg(ctx, 6, w2);
    setReg(ctx, 8, kDefault);
    call(rdram, ctx, runtime, 0x1CA0A0u, {obj, 0});
    g.st32(obj + 0x3C8u, 6);
    g.st32(obj + 0x3B4u, 0);
    g.stf(obj + 0x3B8u, 0.0f);
    g.stf(obj + 0x3C0u, 0.0f);
    g.stf(obj + 0x3BCu, 0.0f);
    for (uint32_t off = 0x3D8u; off >= 0x3CCu; off -= 4u)
        g.st32(obj + off, 6);
    for (uint32_t row = obj + 0x2D4u; row < obj + 0x39Cu; row += 0x28u)
        for (uint32_t k = 6; k-- > 0;)
            g.stf(row + k * 4u, 0.0f);
    ctx->f[0] = 0.0f;
    setReg(ctx, 3, obj + 0x39Cu);
    ret(ctx, 0);
}
} // namespace fn_001c8c20

// ===== 0x1C8D38 SetupView_1C8D38 (was 001c8d38_SetupView_1C8D38.cpp) =====
// 0x1C8D38 SetupView_1C8D38(obj, fov): builds the object's 3D view: a world 0x25C808(box -100 .. 100) into +0x2A0,
// three lights 0x257830(0x80) into +0x2A4 .. +0x2AC with frames 0x226248() into +0x2B8 .. +0x2C0, a camera
// 0x225270() into +0x2B0 with frame 0x226248() into +0x2B4 (taking +0x60/+0x64 from the current scene's 0x1D8030()
// +0xC), attaches each frame (0x226810, 0x22B5A8), places the lights from the 12-byte entries at 0x69FA70
// (0x226760) with range 50 (0x2570E8), sets the camera's near 0.1 / far 50 planes (0x224EF0, 0x224F30), keeps fov
// at +0x38C, sets the view window from tan(fov in radians) (0x26C680; half of it wide and that / 1.142857 high,
// 0x225158), and adds the lights and the camera to the world (0x25E7F8, 0x25E440).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c8d38 {
PS2X_DECOMP(0x1C8D38, SetupView_1C8D38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float fov = ctx->f[12];
    Frame f(ctx, 0xC0);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t slots[7] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x30u), reg64(ctx, 31));
        g.stf(f.at(0xB0u), ctx->f[20]);
    }
    const uint32_t box = f.at(0);
    for (uint32_t k = 0; k < 3; ++k)
    {
        g.stf(box + k * 4u, 100.0f);
        g.stf(box + 0xCu + k * 4u, -100.0f);
    }
    g.st32(obj + 0x2A0u, call(rdram, ctx, runtime, 0x25C808u, {box}));
    for (uint32_t k = 0; k < 3; ++k)
    {
        g.st32(obj + 0x2A4u + k * 4u, call(rdram, ctx, runtime, 0x257830u, {0x80u}));
        g.st32(obj + 0x2B8u + k * 4u, call(rdram, ctx, runtime, 0x226248u, {}));
    }
    g.st32(obj + 0x2B0u, call(rdram, ctx, runtime, 0x225270u, {}));
    g.st32(obj + 0x2B4u, call(rdram, ctx, runtime, 0x226248u, {}));
    const uint32_t scene = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0xCu);
    g.st32(g.ld32(obj + 0x2B0u) + 0x60u, g.ld32(scene + 0x60u));
    g.st32(g.ld32(obj + 0x2B0u) + 0x64u, g.ld32(scene + 0x64u));
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(obj + 0x2B4u), scene});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x2B0u), g.ld32(obj + 0x2B4u)});
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t light = obj + 0x2A4u + k * 4u, frame = obj + 0x2B8u + k * 4u;
        call(rdram, ctx, runtime, 0x226810u, {g.ld32(frame)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(light), g.ld32(frame)});
        call(rdram, ctx, runtime, 0x226760u, {g.ld32(frame), 0x69FA70u + k * 0xCu, 0});
        ctx->f[12] = 50.0f;
        call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(light)});
    }
    ctx->f[12] = asFloat(0x3DCCCCCDu); // 0.1
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(obj + 0x2B0u)});
    ctx->f[12] = 50.0f;
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(obj + 0x2B0u)});
    g.stf(obj + 0x38Cu, fov);
    ctx->f[12] = FPU_MUL_S(fov, asFloat(0x3C8EFA35u)); // degrees to radians
    call(rdram, ctx, runtime, 0x26C680u, {});
    const uint32_t window = f.at(0x20u);
    const float width = FPU_MUL_S(ctx->f[0], 0.5f);
    g.stf(window, width);
    g.stf(window + 4u, FPU_DIV_S(width, asFloat(0x3F924925u)));
    call(rdram, ctx, runtime, 0x225158u, {g.ld32(obj + 0x2B0u), window});
    for (uint32_t k = 0; k < 3; ++k)
        call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(obj + 0x2A0u), g.ld32(obj + 0x2A4u + k * 4u)});
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(obj + 0x2A0u), g.ld32(obj + 0x2B0u)});
    retVoid(ctx);
}
} // namespace fn_001c8d38

// ===== 0x1C8F48 Reset_1C8F48 (was 001c8f48_Reset_1C8F48.cpp) =====
// 0x1C8F48 Reset_1C8F48(obj): clears +0x20, tells the object at +0x268 to start or stop (virtual method at vtable
// (+0x34) +0x44, this adjusted by the short at +0x40, when +0x26C is set; else +0x4C, adjust +0x48), sets the flags
// of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0, +0x1F8, +0x1FC, +0x1D8, +0x1DC) to 1 and runs
// 0x1C9010(obj).
#include "ps2x_decomp.h"
namespace fn_001c8f48 {
PS2X_DECOMP(0x1C8F48, Reset_1C8F48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const bool started = g.ld32(obj + 0x26Cu) != 0;
    const uint32_t target = g.ld32(obj + 0x268u);
    const uint32_t vtable = g.ld32(target + 0x34u);
    const uint32_t fnAt = started ? 0x44u : 0x4Cu, adjustAt = started ? 0x40u : 0x48u;
    setReg(ctx, 5, target);
    call(rdram, ctx, runtime, g.ld32(vtable + fnAt),
         {target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + adjustAt)))});
    uint32_t last = 0;
    for (uint32_t i = 4; i < 8; ++i)
    {
        last = g.ld32(obj + 0x44u) + 4u * i;
        g.st32(last + 0x1D0u, 1);
    }
    for (uint32_t o : {0xF4u, 0x2Cu, 0x1D0u, 0x1F8u, 0x1FCu, 0x1D8u, 0x1DCu})
        g.st32(g.ld32(obj + 0x44u) + o, 1);
    setReg(ctx, 2, last); // the registers the game leaves for the callee (it logs a1 = a2 = 1)
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1C9010u, {obj});
    retVoid(ctx);
}
} // namespace fn_001c8f48

// ===== 0x1C9010 ReleaseModel_1C9010 (was 001c9010_ReleaseModel_1C9010.cpp) =====
// 0x1C9010 ReleaseModel_1C9010(obj): when a model +0x2A0 is bound, detaches its three motions +0x2A4 .. +0x2AC
// (0x25E898(model, motion), 0x22B5A8(motion, 0)), its effect +0x2B0 (0x25E488, 0x22B5A8) and its five parts
// (0x28 bytes from +0x2C4, 0x25E668(model, part)), then ends it (0x25C730). Then frees the sound +0x2B4 (0x226348),
// the effect (0x225210), the motions (0x2577D0) and the parts (0x2557E0), clearing each, and clears +0x2B4, +0x2A0
// and +0x2B0. Returns 0. The function list runs this entry on into the next functions; only this first function is
// written here.
#include "ps2x_decomp.h"
namespace fn_001c9010 {
PS2X_DECOMP(0x1C9010, ReleaseModel_1C9010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const uint32_t motions = obj + 0x2A4u, parts = obj + 0x2C4u;
    if (g.ld32(obj + 0x2A0u) != 0)
    {
        for (uint32_t k = 0; k < 3; ++k)
        {
            call(rdram, ctx, runtime, 0x25E898u, {g.ld32(obj + 0x2A0u), g.ld32(motions + k * 4u)});
            call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(motions + k * 4u), 0});
        }
        call(rdram, ctx, runtime, 0x25E488u, {g.ld32(obj + 0x2A0u), g.ld32(obj + 0x2B0u)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x2B0u), 0});
        for (uint32_t k = 0; k < 5; ++k)
            call(rdram, ctx, runtime, 0x25E668u, {g.ld32(obj + 0x2A0u), g.ld32(parts + k * 0x28u)});
        call(rdram, ctx, runtime, 0x25C730u, {g.ld32(obj + 0x2A0u)});
    }
    if (g.ld32(obj + 0x2B4u) != 0)
        call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x2B4u)});
    if (g.ld32(obj + 0x2B0u) != 0)
        call(rdram, ctx, runtime, 0x225210u, {g.ld32(obj + 0x2B0u)});
    for (uint32_t k = 0; k < 3; ++k)
    {
        if (g.ld32(motions + k * 4u) != 0)
        {
            call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(motions + k * 4u)});
            g.st32(motions + k * 4u, 0);
        }
    }
    for (uint32_t k = 0; k < 5; ++k)
    {
        if (g.ld32(parts + k * 0x28u) != 0)
        {
            call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(parts + k * 0x28u)});
            g.st32(parts + k * 0x28u, 0);
        }
    }
    g.st32(obj + 0x2B4u, 0);
    g.st32(obj + 0x2A0u, 0);
    g.st32(obj + 0x2B0u, 0);
    ret(ctx, 0);
}
} // namespace fn_001c9010

// ===== 0x1C9160 Update_1C9160 (was 001c9160_Update_1C9160.cpp) =====
// 0x1C9160 Update_1C9160(obj, tick): per-frame update (dt = tick+4, passed on in f12). While no override is set
// (+0x274) and a timer runs (+0x270), the time (+0x27C) grows by dt, the sound at +0x260 (if any) is updated with
// 0x165C70(word 0x338668, sound, +0x2B0's, dt) and from 1.9 on the timer stops and 0x1AFB78(+0x44's, 1, 1) runs; then
// 0x1C9310, 0x1CA6D0 and 0x1CA3C8 (obj, dt). Unless the mode (+0x3C4) is 1, the two parts at +0x298 / +0x29C are
// switched (virtual method at vtable (+0x258) +0xFC, this adjusted by the short at +0xF8) on, or off when the
// current state (+0x3CC + 4 * index at +0x3A8) is 6, with 0x1CAAC0(obj, on); when on they are also handed +0x42C /
// +0x428 (vtable +0xD4, adjust +0xD0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.le.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c9160 {
PS2X_DECOMP(0x1C9160, Update_1C9160, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tick = arg(ctx, 1);
    const auto virtualCall = [&](uint32_t part, uint32_t fnAt, uint32_t adjustAt, uint32_t value)
    {
        const uint32_t vtable = g.ld32(part + 0x258u);
        setReg(ctx, 6, part);
        call(rdram, ctx, runtime, g.ld32(vtable + fnAt),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + adjustAt))), value});
    };
    if (g.ld32(obj + 0x274u) == 0)
    {
        if (g.ld32(obj + 0x270u) != 0)
        {
            ctx->f[1] = g.ldf(tick + 0x4u);
            ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x27Cu), ctx->f[1]);
            const uint32_t sound = g.ld32(obj + 0x260u);
            g.stf(obj + 0x27Cu, ctx->f[0]);
            if (sound != 0)
            {
                ctx->f[12] = g.ldf(tick + 0x4u);
                call(rdram, ctx, runtime, 0x165C70u, {g.ld32(0x338668u), sound, g.ld32(obj + 0x2B0u)});
            }
            ctx->f[1] = g.ldf(obj + 0x27Cu);
            ctx->f[0] = 1.9f; // 0x3FF33333
            setReg(ctx, 5, 1);
            if (FPU_C_LE_S(ctx->f[0], ctx->f[1]))
            {
                g.st32(obj + 0x270u, 0);
                call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
            }
        }
        ctx->f[12] = g.ldf(tick + 0x4u);
        call(rdram, ctx, runtime, 0x1C9310u, {obj});
        ctx->f[12] = g.ldf(tick + 0x4u);
        call(rdram, ctx, runtime, 0x1CA6D0u, {obj});
        ctx->f[12] = g.ldf(tick + 0x4u);
        call(rdram, ctx, runtime, 0x1CA3C8u, {obj});
    }
    if (g.ld32(obj + 0x3C4u) == 1)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t state = g.ld32(obj + 0x3CCu + 4u * g.ld32(obj + 0x3A8u));
    const uint32_t on = state == 6 ? 0u : 1u;
    virtualCall(g.ld32(obj + 0x298u), 0xFCu, 0xF8u, on);
    virtualCall(g.ld32(obj + 0x29Cu), 0xFCu, 0xF8u, on);
    call(rdram, ctx, runtime, 0x1CAAC0u, {obj, on});
    if (on)
    {
        virtualCall(g.ld32(obj + 0x298u), 0xD4u, 0xD0u, obj + 0x42Cu);
        virtualCall(g.ld32(obj + 0x29Cu), 0xD4u, 0xD0u, obj + 0x428u);
    }
    retVoid(ctx);
}
} // namespace fn_001c9160

// ===== 0x1C9310 UpdateSelector_1C9310 (was 001c9310_UpdateSelector_1C9310.cpp) =====
// 0x1C9310 UpdateSelector_1C9310(sel, f12 dt): while +0x398 (moving) is set, eases the three values +0x39C/3A0/3A4
// from choice +0x3A8's row of the table at 0x69F9A0 (12 bytes each) to choice +0x3AC's with 0x1B40B8 (progress,
// value, dt, rate 0.7, from, to; the progress of the first two goes in stack copies of +0x3B0, the third is +0x3B0
// itself). Once it is done: +0x398 = 0, +0x3A8 = +0x3AC, +0x3C8 = +0x3CC[that]. While +0x3B4 (sliding) is set, eases
// the current entry's angle (+0x2E8 + 0x28 * +0x3C8) from +0x3B8 to +0x3BC at rate 0.4 (progress +0x3C0); once done
// +0x3B4 = 0, the angle is wrapped (360 -> 0, below 0 -> +360) and if 0x1CA198(sel) agrees, 0x1CA2D8(sel) and
// +0x26C = +0x270 = 1. Returns 1 then, else the last flag (0 or the 0x1CA198 result).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c9310 {
PS2X_DECOMP(0x1C9310, UpdateSelector_1C9310, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sel = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x60);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x40u, 0x30u, 0x20u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x50u), ctx->f[20]);
        g.stf(f.at(0x58u), ctx->f[21]);
    }
    const float rate = asFloat(0x3F333333u);
    auto ease = [&](uint32_t progress, uint32_t value, float rateF, float from, float to)
    {
        ctx->f[12] = dt;
        ctx->f[13] = rateF;
        ctx->f[14] = from;
        ctx->f[15] = to;
        return call(rdram, ctx, runtime, 0x1B40B8u, {progress, value});
    };
    if (g.ld32(sel + 0x398u) != 0)
    {
        const uint32_t table = 0x69F9A0u;
        const float p = g.ldf(sel + 0x3B0u);
        g.stf(f.at(4u), p);
        g.stf(f.at(0), p);
        uint32_t done = 0;
        for (uint32_t k = 0; k < 3; ++k)
        {
            const uint32_t fromAt = g.ld32(sel + 0x3A8u) * 12u + table + k * 4u;
            const uint32_t toAt = g.ld32(sel + 0x3ACu) * 12u + table + k * 4u;
            if (k == 1)
                setReg(ctx, 6, table + 4u); // the game's row base, left in a2
            done = ease(k == 2 ? sel + 0x3B0u : f.at(k * 4u), sel + 0x39Cu + k * 4u, rate, g.ldf(fromAt), g.ldf(toAt));
        }
        const uint32_t moving = done != 0 ? 1u : 0u;
        g.st32(sel + 0x398u, moving);
        if (moving == 0)
        {
            const uint32_t next = g.ld32(sel + 0x3ACu);
            g.st32(sel + 0x3A8u, next);
            setReg(ctx, 3, sel + (next << 2));
            g.st32(sel + 0x3C8u, g.ld32(sel + (next << 2) + 0x3CCu));
        }
    }
    const uint32_t sliding = g.ld32(sel + 0x3B4u);
    if (sliding == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = sel + 0x2E8u + g.ld32(sel + 0x3C8u) * 0x28u;
    const uint32_t done = ease(sel + 0x3C0u, entry, asFloat(0x3ECCCCCDu), g.ldf(sel + 0x3B8u), g.ldf(sel + 0x3BCu));
    const uint32_t still = done != 0 ? 1u : 0u;
    g.st32(sel + 0x3B4u, still);
    if (still != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t angleAt = sel + 0x2E8u + g.ld32(sel + 0x3C8u) * 0x28u;
    setReg(ctx, 3, angleAt);
    const float angle = g.ldf(angleAt);
    if (setCC(ctx, FPU_C_EQ_S(angle, 360.0f)))
        g.st32(angleAt, 0);
    else if (setCC(ctx, FPU_C_LT_S(angle, 0.0f)))
        g.stf(angleAt, FPU_ADD_S(angle, 360.0f));
    const uint32_t agreed = call(rdram, ctx, runtime, 0x1CA198u, {sel});
    if (agreed == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1CA2D8u, {sel});
    g.st32(sel + 0x270u, 1);
    g.st32(sel + 0x26Cu, 1);
    ret(ctx, 1);
}
} // namespace fn_001c9310

// ===== 0x1C9508 PoseDial_1C9508 (was 001c9508_PoseDial_1C9508.cpp) =====
// 0x1C9508 PoseDial_1C9508(dial): resets the frame matrices of the node *(+0x2B4) and of the part *(*(+0x2C4) +4)
// to identity (rotation rows +0x10 / +0x20 / +0x30... with flags +0x1C |= 0x20003), updating the node with
// 0x2264B8; turns the part by -(+0x390) * 45 and +0x394 * 45 degrees, then by +0x39C, +0x3A0 and +0x3A4 about the
// axes 0x69F960 / 0x69F950 / 0x69F950 / 0x69F960 / 0x69F970 (0x24B8C8(m, axis, 1, f12 = angle)), moves it by the
// vector at 0x69F818 (0x24BCD0(m, &v, 2)), updates it, copies its 0x40-byte matrix to *(+0x2C8) and clears +0x390 /
// +0x394. Returns the matrix's last 8 bytes, as the copy leaves v0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c9508 {
PS2X_DECOMP(0x1C9508, PoseDial_1C9508, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dial = arg(ctx, 0);
    Frame f(ctx, 0x80);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x70u), ctx->f[20]);
        g.stf(f.at(0x78u), ctx->f[21]);
    }
    auto reset = [&](uint32_t node)
    {
        const uint32_t m = node + 0x10u;
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        g.stf(m, 1.0f);
        g.stf(m + 0x10u, 0.0f);
        g.stf(m + 8u, 0.0f);
        g.stf(m + 4u, 0.0f);
        g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
        for (uint32_t at : {0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.stf(m + at, 0.0f);
    };
    reset(g.ld32(dial + 0x2B4u));
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(dial + 0x2B4u)});
    const uint32_t part = g.ld32(g.ld32(dial + 0x2C4u) + 4u), m = part + 0x10u;
    reset(part);
    const float k45 = 45.0f;
    auto turn = [&](float angle, uint32_t axis)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x24B8C8u, {m, axis, 1});
    };
    turn(FPU_MUL_S(FPU_NEG_S(g.ldf(dial + 0x390u)), k45), 0x69F960u);
    turn(FPU_MUL_S(g.ldf(dial + 0x394u), k45), 0x69F950u);
    turn(g.ldf(dial + 0x39Cu), 0x69F950u);
    turn(g.ldf(dial + 0x3A0u), 0x69F960u);
    turn(g.ldf(dial + 0x3A4u), 0x69F970u);
    {
        const uint32_t move = 0x69F818u, v = f.at(0);
        const uint32_t z = g.ld32(move + 8u);
        g.st64(v, g.ld64(move));
        g.st32(v + 8u, z);
        setReg(ctx, 7, z);
        setReg(ctx, 9, move);
        call(rdram, ctx, runtime, 0x24BCD0u, {m, v, 2});
    }
    call(rdram, ctx, runtime, 0x2264B8u, {part});
    const uint32_t to = g.ld32(dial + 0x2C8u);
    uint64_t last = 0;
    for (uint32_t half = 0; half < 2; ++half)
    {
        uint64_t r[4];
        for (uint32_t k = 0; k < 4; ++k)
            r[k] = g.ld64(m + half * 0x20u + k * 8u);
        for (uint32_t k = 0; k < 4; ++k)
            g.st64(to + half * 0x20u + k * 8u, r[k]);
        last = r[0];
    }
    g.stf(dial + 0x390u, 0.0f);
    g.stf(dial + 0x394u, 0.0f);
    setReg64(ctx, 2, last);
    retVoid(ctx);
}
} // namespace fn_001c9508

// ===== 0x1C9750 PoseArms_1C9750 (was 001c9750_PoseArms_1C9750.cpp) =====
// 0x1C9750 PoseArms_1C9750(obj): for each of the four arm parts k = 1..4 it first resets the body frame (+0x2B4's
// matrix at +0x10) to identity and updates it (0x2264B8), then poses the part (frames at +0x2C4 + k*0x28, each frame's matrix at
// *(frame+4) + 0x10): identity, and when the part is attached (+0x2D0) it copies the joint 0x174398(+0x268, +0x2CC)
// times the base frame (0x24B670) and turns it by the angles +0x2E0 / +0x2E4 / +0x310 + (k-1)*0x28 about the axes
// at 0x69F950 / 0x69F960 / 0x69F970 (0x24B8C8); otherwise it turns by -90 and the third angle, offsets by the
// k-th 12-byte entry at 0x69F9C4 (0x24BCD0) and translates by the vector at 0x69F828 (0x24BA90). Each part's frame
// is then updated (0x2264B8).
// The function list runs this entry on into the next functions; only this first function is written here.
// Identity rotation with zero translation; the flags word +0xC gets 0x20003, +0x1C / +0x2C / +0x3C are left alone.
#include "ps2x_decomp.h"
namespace fn_001c9750 {
PS2X_DECOMP(0x1C9750, PoseArms_1C9750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x100);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x60u), q[16]);
        g.st64(f.at(0x68u), q[17]);
        g.st64(f.at(0x50u), reg64(ctx, 31));
        g.stf(f.at(0xF8u), ctx->f[21]);
        g.stf(f.at(0xF0u), ctx->f[20]);
    }
    auto setIdentity = [&](uint32_t m)
    {
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        g.stf(m + 0x00u, 1.0f);
        g.stf(m + 0x10u, 0.0f);
        const uint32_t flags = g.ld32(m + 0xCu);
        g.stf(m + 0x8u, 0.0f);
        g.st32(m + 0xCu, flags | 0x20003u);
        for (const uint32_t off : {0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.stf(m + off, 0.0f);
    };
    const uint32_t baseSlot = f.at(0x40u);
    g.st32(baseSlot, g.ld32(g.ld32(obj + 0x2C4u) + 4u) + 0x10u);
    const uint32_t product = f.at(0);
    for (uint32_t k = 1; k < 5; ++k)
    {
        setIdentity(g.ld32(obj + 0x2B4u) + 0x10u); // the body frame is reset and updated every round
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x2B4u)});
        const uint32_t part = obj + k * 0x28u;
        const uint32_t frame = g.ld32(g.ld32(part + 0x2C4u) + 4u);
        const uint32_t matrix = frame + 0x10u;
        const uint32_t thirdAngle = obj + 0x310u + (k - 1) * 0x28u;
        setIdentity(matrix);
        if (g.ld32(part + 0x2D0u) != 0)
        {
            const uint32_t joint = call(rdram, ctx, runtime, 0x174398u, {g.ld32(obj + 0x268u), g.ld32(part + 0x2CCu)});
            call(rdram, ctx, runtime, 0x24B670u, {product, joint + 0x10u, g.ld32(baseSlot)});
            for (uint32_t w = 0; w < 0x40u; w += 4)
                g.st32(frame + 0x10u + w, g.ld32(product + w));
            ctx->f[12] = g.ldf(part + 0x2E0u);
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F950u, 1});
            ctx->f[12] = g.ldf(part + 0x2E4u);
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F960u, 1, 0x6A0000u}); // a3 keeps the address's upper half
            ctx->f[12] = g.ldf(thirdAngle);
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F970u, 1});
        }
        else
        {
            ctx->f[12] = -90.0f;
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F950u, 1});
            ctx->f[12] = g.ldf(thirdAngle);
            call(rdram, ctx, runtime, 0x24B8C8u, {matrix, 0x69F970u, 1});
            call(rdram, ctx, runtime, 0x24BCD0u, {matrix, 0x69F9C4u + k * 0xCu, 2});
            const uint32_t offset = f.at(0);
            const uint64_t xy = g.ld64(0x69F828u);
            const uint32_t z = g.ld32(0x69F830u);
            g.st64(offset, xy);
            g.st32(offset + 8u, z);
            setReg64(ctx, 7, xy); // a3 / t0 keep the copied words
            setReg(ctx, 8, z);
            call(rdram, ctx, runtime, 0x24BA90u, {matrix, offset, 1});
        }
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    }
    setReg(ctx, 2, 0); // v0 keeps the loop's last "k < 5" test
    retVoid(ctx);
}
} // namespace fn_001c9750

// ===== 0x1C9A28 SetPartsState_1C9A28 (was 001c9a28_SetPartsState_1C9A28.cpp) =====
// 0x1C9A28 SetPartsState_1C9A28(obj, state): passes state to the four parts +0x3F0 .. +0x3FC through their virtual
// +0xF8 (table part +0x258, this offset +0xF8, function +0xFC; args (state, part)), then gives parts 2-4 their
// values through virtual +0xB8: +0x400 .. +0x408 when +0x278 is set, else +0x40C .. +0x414. The function list runs
// this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c9a28 {
PS2X_DECOMP(0x1C9A28, SetPartsState_1C9A28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), state = arg(ctx, 1);
    Frame f(ctx, 0x30);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    auto virt = [&](uint32_t part, uint32_t slot, uint32_t value)
    {
        const uint32_t table = g.ld32(part + 0x258u);
        const uint32_t self = part + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + slot))));
        call(rdram, ctx, runtime, g.ld32(table + slot + 4u), {self, value, part});
    };
    for (uint32_t k = 0; k < 4; ++k)
        virt(g.ld32(obj + 0x3F0u + k * 4u), 0xF8u, state);
    const uint32_t values = g.ld32(obj + 0x278u) != 0 ? obj + 0x400u : obj + 0x40Cu;
    for (uint32_t k = 0; k < 3; ++k)
        virt(g.ld32(obj + 0x3F4u + k * 4u), 0xB8u, g.ld32(values + k * 4u));
    retVoid(ctx);
}
} // namespace fn_001c9a28

// ===== 0x1C9B78 ScrollGaugeMenu_1C9B78 (was 001c9b78_ScrollGaugeMenu_1C9B78.cpp) =====
// 0x1C9B78 ScrollGaugeMenu_1C9B78(menu, step, amount f12): input of a menu with a parts panel (+0x274 open, +0x278
// shown; SetPartsState_1C9A28), four gauge slots (0x28 bytes from +0x2B8: +0x2CC kind, +0x2D0 in use, +0x2E0..
// +0x2E8 values; current one +0x3C8), a selector (+0x3A8 into the slot table +0x3CC, 6 for empty) and a mode +0x3C4.
// Nothing happens while +0x26C is set; with +0x398 or +0x3B4 set it only does the last part. Holders let go of are
// 0x6B43B8, 0x6B43C0 and 0x6B4358 (NotifyAndRelease unless shared (0x701A70) or empty).
// - Panel open and shown: step 8 closes it (state 0), step 2 hides it (state [0x274]), and both let go of 0x6B43B8;
//   steps 1 and 3 let go of 0x6B43C0.
// - Panel open, not shown: step 3 shows it (state [0x274]) and lets go of 0x6B43B8; steps 1 and 2 let go of 0x6B43C0;
//   step 0 lets go of 0x6B4358, sets up the sound (SetupChannels_17B250([0x33870C], 1), StartStream_10D908([0x3382F0],
//   0, 1, 1), Get_180F38 when IsSet_180F90) and returns the object at 0x339168 to its page (EndAction_1AFB78(obj, 0,
//   0), +0x244 = +0x240 = 0, SetPage_1B0930(obj, 0, 0, 1, 1)).
// - Panel closed: step 8 opens and shows it (state 1) and lets go of 0x6B43B8, and that is all. Other steps go to the
//   slot (UseSlot_1AE9B0) and then, in mode 0: steps 10/11 move the selector (StepSelector_1CA8D0(menu, 1/0, 1));
//   step 0 shows the panel (Show_1CA0A0(menu, 1)) when the selector's entry is empty, else lets go of 0x6B43C0;
//   step 2 moves the selector back (StepSelector(menu, 1, 0)) unless its entry is empty; step 3 empties a full entry
//   (the part +0x268 told 3 through its method +0x50, the entry 6, the current slot cleared: in use 0, kind 5, values
//   0, current 6), or lets go of 0x6B43C0 when it is empty. In mode 1: step 0 starts the first free slot (+0x2D0 of
//   slots 1..4) whose rectangle (0x69FA00 + 16 * i) holds the marker +0x264 (StartSlot_1CA838, +0x3C8 = slot,
//   Show(menu, 0)); step 3 shows (Show(menu, 0)). In mode 1 the marker is then scrolled (Scroll_1B6F20).
// - Last, when +0x26C and +0x274 are clear and the mode is not 1, steps 13 and 12 store the amount at +0x390 and
//   +0x394.
#include "ps2x_decomp.h"
namespace fn_001c9b78 {
PS2X_DECOMP(0x1C9B78, ScrollGaugeMenu_1C9B78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t menuReg = reg64(ctx, 4), stepReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xA0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x70}, {19, 0x50}, {16, 0x80}, {18, 0x60}, {20, 0x40}, {21, 0x30}, {22, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0x90u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg64(ctx, 17, menuReg);
    setReg64(ctx, 19, stepReg);
    ctx->f[20] = amount;
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    enum Next { Return, Tail, ScrollCheck };

    // lets go of the holder whose word is at `at` (v0 = 0x6B0000 and a0 = 0x700000 as the game leaves them); false
    // when it was shared or empty
    const auto release = [&](uint32_t at, int holderReg) {
        setReg(ctx, 2, 0x6B0000u);
        setReg(ctx, 4, 0x700000u);
        const uint32_t holder = g.ld32(at);
        setReg(ctx, holderReg, holder);
        const uint32_t shared = g.ld32(0x701A70u);
        setReg(ctx, holderReg == 5 ? 3 : 2, shared);
        if (holder == shared)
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
    const auto setParts = [&](uint32_t state) {
        setReg64(ctx, 4, menuReg);
        setReg(ctx, 5, state);
        callAt(0x1C9A28u); // SetPartsState_1C9A28(menu, state)
    };
    const auto entryIsEmpty = [&](int reg) {
        const uint32_t at = (g.ld32(menu + 0x3A8u) << 2) + menu;
        setReg(ctx, reg == 2 ? 2 : 3, at);
        const uint32_t x = g.ld32(at + 0x3CCu) ^ 6u;
        setReg(ctx, reg, x);
        return x == 0;
    };
    // lets go of 0x6B43C0 on the way to the scroll check (1C9F44)
    const auto release43C0ThenScroll = [&]() {
        if (!release(0x6B43C0u, 5))
            setReg(ctx, 4, sp);
        return ScrollCheck;
    };

    const auto body = [&]() -> Next {
        setReg(ctx, 2, g.ld32(menu + 0x26Cu));
        if (g.ld32(menu + 0x26Cu) != 0)
            return Return;
        setReg(ctx, 2, g.ld32(menu + 0x398u));
        if (g.ld32(menu + 0x398u) != 0)
            return Tail;
        setReg(ctx, 2, g.ld32(menu + 0x3B4u));
        if (g.ld32(menu + 0x3B4u) != 0)
            return Tail;
        const uint32_t open = g.ld32(menu + 0x274u);
        setReg(ctx, 5, open);
        setReg(ctx, 2, 8u);
        if (open != 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x278u));
            const bool shown = g.ld32(menu + 0x278u) != 0;
            setReg(ctx, 2, 8u);
            if (shown)
            {
                setReg(ctx, 2, 2u);
                if (step == 8u)
                {
                    g.st32(menu + 0x274u, 0u);
                    setParts(0u);
                    release(0x6B43B8u, 5);
                    return Tail;
                }
                setReg(ctx, 2, 3u);
                if (step == 2u)
                {
                    g.st32(menu + 0x278u, 0u);
                    setParts(open);
                    release(0x6B43B8u, 5);
                    return Tail;
                }
                setReg(ctx, 2, 1u);
                if (step == 3u)
                {
                    release(0x6B43C0u, 5);
                    return Tail;
                }
                if (step != 1u)
                    return Tail;
                release(0x6B43C0u, 5);
                return Tail;
            }
            setReg(ctx, 2, 3u);
            if (step == 3u)
            {
                setReg(ctx, 2, 1u);
                g.st32(menu + 0x278u, 1u);
                setParts(open);
                setReg(ctx, 3, 0x6B0000u);
                setReg(ctx, 4, 0x700000u);
                const uint32_t holder = g.ld32(0x6B43B8u);
                setReg(ctx, 3, holder);
                const uint32_t shared = g.ld32(0x701A70u);
                setReg(ctx, 2, shared);
                if (holder == shared)
                    return Tail;
                setReg(ctx, 2, g.ld32(holder));
                if (g.ld32(holder) == 0)
                    return Tail;
                g.st32(sp, holder);
                setReg(ctx, 4, sp);
                g.st32(sp + 4u, 0u);
                callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
                return Tail;
            }
            setReg(ctx, 2, 1u);
            if (step != 0)
            {
                setReg(ctx, 2, step - 1u < 2u ? 1u : 0u);
                if (step - 1u >= 2u)
                    return Tail;
                release(0x6B43C0u, 5);
                return Tail;
            }
            if (release(0x6B4358u, 5) || true)
                setReg(ctx, 2, 0x340000u);
            setReg(ctx, 5, 1u);
            setReg(ctx, 4, g.ld32(0x33870Cu));
            callAt(0x17B250u); // SetupChannels_17B250([0x33870C], 1)
            setReg(ctx, 2, 0x340000u);
            setReg(ctx, 5, 0u);
            setReg(ctx, 4, g.ld32(0x3382F0u));
            setReg(ctx, 6, 1u);
            setReg(ctx, 7, 1u);
            callAt(0x10D908u); // StartStream_10D908([0x3382F0], 0, 1, 1)
            if (callAt(0x180F90u) != 0) // IsSet_180F90()
                callAt(0x180F38u);      // Get_180F38()
            setReg(ctx, 2, 0x340000u);
            const uint32_t obj = g.ld32(0x339168u);
            setReg(ctx, 16, obj);
            setReg(ctx, 4, obj);
            if (obj == 0)
                return Tail;
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0u);
            callAt(0x1AFB78u); // EndAction_1AFB78(obj, 0, 0)
            g.st32(obj + 0x244u, 0u);
            setReg(ctx, 4, obj);
            g.st32(obj + 0x240u, 0u);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, 1u);
            setReg(ctx, 8, 1u);
            callAt(0x1B0930u); // SetPage_1B0930(obj, 0, 0, 1, 1)
            return Tail;
        }

        setReg64(ctx, 4, menuReg);
        if (step == 8u)
        {
            setReg(ctx, 2, 1u);
            g.st32(menu + 0x278u, 1u);
            g.st32(menu + 0x274u, 1u);
            setParts(1u);
            setReg(ctx, 3, 0x6B0000u);
            setReg(ctx, 4, 0x700000u);
            const uint32_t holder = g.ld32(0x6B43B8u);
            setReg(ctx, 3, holder);
            const uint32_t shared = g.ld32(0x701A70u);
            setReg(ctx, 2, shared);
            if (holder == shared)
                return Return;
            setReg(ctx, 2, g.ld32(holder));
            setReg(ctx, 4, sp);
            if (g.ld32(holder) == 0)
                return Return;
            g.st32(sp, holder);
            g.st32(sp + 4u, 0u);
            callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
            return Return;
        }
        setReg64(ctx, 5, stepReg);
        ctx->f[12] = amount;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step, amount)
        const uint32_t mode = g.ld32(menu + 0x3C4u);
        setReg(ctx, 3, mode);
        setReg(ctx, 2, 1u);
        if (mode == 0)
        {
            setReg(ctx, 2, 0xBu);
            if (step == 10u || step == 11u)
            {
                setReg64(ctx, 4, menuReg);
                setReg(ctx, 5, step == 10u ? 1u : 0u);
                setReg(ctx, 6, 1u);
                callAt(0x1CA8D0u); // StepSelector_1CA8D0(menu, 1 or 0, 1)
                return ScrollCheck;
            }
            setReg64(ctx, 4, menuReg);
            setReg(ctx, 2, 2u);
            if (step == 0)
            {
                const bool empty = entryIsEmpty(3);
                setReg(ctx, 2, 0x6B0000u);
                if (!empty)
                    return release43C0ThenScroll();
                setReg64(ctx, 4, menuReg);
                setReg(ctx, 5, 1u);
                callAt(0x1CA0A0u); // Show_1CA0A0(menu, 1)
                return ScrollCheck;
            }
            setReg(ctx, 2, 3u);
            if (step == 2u)
            {
                const bool empty = entryIsEmpty(3);
                setReg64(ctx, 4, menuReg);
                if (empty)
                    return ScrollCheck;
                setReg(ctx, 5, 1u);
                setReg(ctx, 6, 0u);
                callAt(0x1CA8D0u); // StepSelector_1CA8D0(menu, 1, 0)
                return ScrollCheck;
            }
            if (step != 3u)
                return ScrollCheck;
            const bool empty = entryIsEmpty(2);
            setReg(ctx, 16, 6u);
            if (empty)
                return release43C0ThenScroll();
            const uint32_t part = g.ld32(menu + 0x268u);
            setReg(ctx, 3, part);
            setReg(ctx, 5, 3u);
            const uint32_t vt = g.ld32(part + 0x34u);
            setReg(ctx, 2, vt);
            setReg(ctx, 6, g.ld32(vt + 0x54u));
            setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
            callAt(g.ld32(vt + 0x54u)); // part->tell(3)
            setReg(ctx, 4, 0x28u);
            setReg(ctx, 5, 5u);
            ctx->f[0] = 0.0f;
            const uint32_t entry = menu + (g.ld32(menu + 0x3A8u) << 2);
            g.st32(entry + 0x3CCu, 6u);
            const uint32_t a = mult(g.ld32(menu + 0x3C8u), 0x28u) + menu;
            g.st32(a + 0x2D0u, 0u);
            const uint32_t b = mult(g.ld32(menu + 0x3C8u), 0x28u) + menu;
            g.st32(b + 0x2CCu, 5u);
            const uint32_t off = mult(g.ld32(menu + 0x3C8u), 0x28u);
            setReg(ctx, 2, off);
            const uint32_t c = menu + off;
            setReg(ctx, 3, c);
            g.stf(c + 0x2E8u, 0.0f);
            setReg(ctx, 4, c);
            g.stf(c + 0x2E4u, 0.0f);
            setReg(ctx, 2, c);
            g.stf(c + 0x2E0u, 0.0f);
            g.st32(menu + 0x3C8u, 6u);
            return ScrollCheck;
        }
        if (mode != 1u)
            return ScrollCheck;
        setReg(ctx, 2, 3u);
        if (step != 0)
        {
            if (step != 3u)
                return ScrollCheck;
            setReg64(ctx, 4, menuReg);
            setReg(ctx, 5, 0u);
            callAt(0x1CA0A0u); // Show_1CA0A0(menu, 0)
            return ScrollCheck;
        }
        // mode 1, step 0: start the first free slot under the marker
        setReg(ctx, 2, 0x6A0000u);
        setReg(ctx, 22, 0x69FA00u);
        setReg(ctx, 21, 0x28u);
        setReg(ctx, 20, menu + 0x2D0u);
        for (uint32_t i = 0;; ++i)
        {
            setReg(ctx, 5, i);
            setReg(ctx, 2, static_cast<int32_t>(i) < 4 ? 1u : 0u);
            setReg(ctx, 16, i + 1u);
            if (static_cast<int32_t>(i) >= 4)
                return ScrollCheck;
            const uint32_t off = mult(i + 1u, 0x28u);
            setReg(ctx, 3, off);
            setReg(ctx, 2, off + menu + 0x2D0u);
            setReg(ctx, 18, i + 1u);
            setReg(ctx, 3, g.ld32(off + menu + 0x2D0u));
            if (g.ld32(off + menu + 0x2D0u) != 0)
                continue;
            setReg(ctx, 4, g.ld32(menu + 0x264u));
            setReg(ctx, 5, (i << 4) + 0x69FA00u);
            const uint64_t under = callAt(0x1B70C8u); // Call1B70F0IfSet(marker, rect)
            setReg64(ctx, 4, menuReg);
            if (under == 0)
                continue;
            setReg(ctx, 5, i + 1u);
            callAt(0x1CA838u); // StartSlot_1CA838(menu, slot)
            g.st32(menu + 0x3C8u, i + 1u);
            setReg64(ctx, 4, menuReg);
            setReg(ctx, 5, 0u);
            callAt(0x1CA0A0u); // Show_1CA0A0(menu, 0)
            return ScrollCheck;
        }
    };

    Next next = body();
    if (next == ScrollCheck)
    {
        const uint32_t marker = g.ld32(menu + 0x264u);
        setReg(ctx, 4, marker);
        setReg(ctx, 2, 1u);
        if (marker != 0)
        {
            const uint32_t mode = g.ld32(menu + 0x3C4u);
            setReg(ctx, 3, mode);
            if (mode == 1u)
            {
                setReg64(ctx, 5, stepReg);
                ctx->f[12] = amount;
                callAt(0x1B6F20u); // Scroll_1B6F20(marker, step, amount)
            }
        }
        next = Tail;
    }
    if (next == Tail)
    {
        setReg(ctx, 2, g.ld32(menu + 0x26Cu));
        if (g.ld32(menu + 0x26Cu) == 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x274u));
            if (g.ld32(menu + 0x274u) == 0)
            {
                const uint32_t notOne = g.ld32(menu + 0x3C4u) ^ 1u;
                setReg(ctx, 2, notOne);
                if (notOne != 0)
                {
                    setReg(ctx, 2, 0xCu); // the delay slot of the step-13 test
                    if (step == 0xDu)
                        g.stf(menu + 0x390u, amount);
                    else if (step == 0xCu)
                        g.stf(menu + 0x394u, amount);
                }
                else
                    setReg(ctx, 2, 0xDu);
            }
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ctx->f[20] = g.ldf(frame.at(0x90u));
    retVoid(ctx);
}
} // namespace fn_001c9b78

// ===== 0x1CA0A0 Show_1CA0A0 (was 001ca0a0_Show_1CA0A0.cpp) =====
// 0x1CA0A0 Show_1CA0A0(obj, mode): +0x3C4 = mode; mode 0 shows the items at +0x290 and +0x294 (method 0xFC with 1,
// vtable at +0x258); mode 1 hides those and the ones at +0x298 and +0x29C (with 0) and runs 0x1CAAC0(obj, 0).
#include "ps2x_decomp.h"
namespace fn_001ca0a0 {
PS2X_DECOMP(0x1CA0A0, Show_1CA0A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 5);
    g.st32(obj + 0x3C4u, arg(ctx, 1));
    auto show = [&](uint32_t off, uint32_t on)
    {
        const uint32_t item = g.ld32(obj + off);
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t fn = g.ld32(vt + 0xFCu);
        setReg(ctx, 6, item);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn,
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u)))), on});
    };
    if (mode == 0)
    {
        show(0x290u, 1);
        show(0x294u, 1);
    }
    else
    {
        setReg(ctx, 2, 1);
        if (mode == 1)
        {
            for (uint32_t off : {0x290u, 0x294u, 0x298u, 0x29Cu})
                show(off, 0);
            call(rdram, ctx, runtime, 0x1CAAC0u, {obj, 0});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001ca0a0

// ===== 0x1CA198 MatchesSlotPattern (was 001ca198_MatchesSlotPattern.cpp) =====
// 0x1CA198 MatchesSlotPattern(obj): when obj's slots are in use (+0x2F8), checks slots 1-4 (0x28 bytes from +0x2C4)
// against the table at 0x69FA48 ({id, float} pairs): each slot's id (+8) must equal the table's, and its float
// (+0x24) must be within 0.0001 of the previous pair's float (difference to double with 0x1F8150, made positive
// with 0x1F7660 when 0x1F7BF0 says it is below 0, then compared with 0x1F7BF0); a slot after the first needs its
// +0xC set to be looked at. When all four match, obj+0x268's object is told 4 (virtual method at vtable (+0x34)
// +0x54, this adjusted by the short at +0x50). Returns 1 for a match, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ca198 {
PS2X_DECOMP(0x1CA198, MatchesSlotPattern, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kTable = 0x69FA48u;
    constexpr uint64_t kTolerance = 0x3F1A36E2E0000000ull; // 0.0001 as a double
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1)
    {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    bool match = g.ld32(obj + 0x2F8u) != 0;
    for (uint32_t i = 1; match; )
    {
        const uint32_t slot = obj + 0x28u * i;
        const uint32_t id = g.ld32(kTable + 8u * i);
        if (g.ld32(slot + 0x2CCu) != id)
        {
            match = false;
            break;
        }
        ctx->f[0] = g.ldf(kTable + 8u * (i - 1u) + 0xCu);
        ctx->f[12] = FPU_SUB_S(g.ldf(slot + 0x2E8u), ctx->f[0]);
        setReg(ctx, 4, id); // what the game leaves in a0-a2 for the conversion
        setReg(ctx, 5, slot);
        setReg(ctx, 6, kTable);
        call(rdram, ctx, runtime, 0x1F8150u, {});
        uint64_t difference = reg64(ctx, 2);
        if (static_cast<int32_t>(callWith(0x1F7BF0u, difference, 0)) < 0)
            difference = callWith(0x1F7660u, 0, difference);
        else
            setReg64(ctx, 5, difference); // (a delay slot)
        if (static_cast<int32_t>(callWith(0x1F7BF0u, difference, kTolerance)) > 0)
        {
            match = false;
            break;
        }
        if (++i >= 5)
            break;
        if (g.ld32(obj + 0x28u * i + 0x2D0u) == 0)
            match = false;
    }
    if (match)
    {
        const uint32_t target = g.ld32(obj + 0x268u);
        const uint32_t vtable = g.ld32(target + 0x34u);
        setReg(ctx, 6, target);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x54u),
             {target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x50u))), 4u});
    }
    ret(ctx, match ? 1u : 0u);
}
} // namespace fn_001ca198

// ===== 0x1CA2D8 Attach_1CA2D8 (was 001ca2d8_Attach_1CA2D8.cpp) =====
// 0x1CA2D8 Attach_1CA2D8(obj): with a model id at (+0x268)+0xE8: e = 0x165AB8(*0x338668, id, (*0x33870C)+0xC,
// callbacks, 0, 0) where callbacks = {0x1CAA60, 0x1CA9D8, 0, 0x1CAAB8, ... obj at +0x1C} (32 bytes, cleared first);
// 0x165718(*0x338668, e[0], 0) when e+0x20 is set; +0x260 = e[0]; 0x17BA68(*0x33870C, e[0]+4) and
// 0x25E578(+0x2A0, e[0]+4). Without an id +0x260 = 0.
#include "ps2x_decomp.h"
namespace fn_001ca2d8 {
PS2X_DECOMP(0x1CA2D8, Attach_1CA2D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x70);
    uint64_t q[8];
    std::memcpy(q, &ctx->r[16], 64);
    g.st64(f.at(0x60u), q[0]); // the prologue's saves, which the callees see next to the callbacks
    g.st64(f.at(0x68u), q[1]);
    g.st64(f.at(0x50u), q[2]);
    g.st64(f.at(0x58u), q[3]);
    g.st64(f.at(0x40u), q[4]);
    g.st64(f.at(0x48u), q[5]);
    g.st64(f.at(0x30u), q[6]);
    g.st64(f.at(0x38u), q[7]);
    g.st64(f.at(0x20u), reg64(ctx, 31));
    const uint32_t cb = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {cb, 0, 0x20u});
    g.st32(cb + 4u, 0x1CA9D8u);
    g.st32(cb + 0xCu, 0x1CAAB8u);
    g.st32(cb + 0x1Cu, obj);
    g.st32(cb, 0x1CAA60u);
    setReg(ctx, 3, 0x1CA9D8u);
    setReg(ctx, 4, 0x1CAAB8u);
    const uint32_t scene = g.ld32(0x338668u);
    const uint32_t id = g.ld32(g.ld32(obj + 0x268u) + 0xE8u);
    const uint32_t view = g.ld32(0x33870Cu);
    setReg(ctx, 5, id);
    setReg(ctx, 2, view);
    if (id == 0)
    {
        g.st32(obj + 0x260u, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t e = call(rdram, ctx, runtime, 0x165AB8u, {scene, id, g.ld32(view + 0xCu), cb, 0, 0});
    setReg(ctx, 2, g.ld32(e + 0x20u));
    setReg(ctx, 4, scene);
    if (g.ld32(e + 0x20u) != 0)
        call(rdram, ctx, runtime, 0x165718u, {scene, g.ld32(e), 0});
    const uint32_t model = g.ld32(e);
    g.st32(obj + 0x260u, model);
    call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(model + 4u)});
    setReg(ctx, 3, g.ld32(obj + 0x260u));
    call(rdram, ctx, runtime, 0x25E578u, {g.ld32(obj + 0x2A0u), g.ld32(g.ld32(obj + 0x260u) + 4u)});
    retVoid(ctx);
}
} // namespace fn_001ca2d8

// ===== 0x1CA3C8 SwingDoor_1CA3C8 (was 001ca3c8_SwingDoor_1CA3C8.cpp) =====
// 0x1CA3C8 SwingDoor_1CA3C8(door, f12 = dt): while +0x41C is set, moves the swing +0x420 and a stack copy of it
// toward the two end words (0x69F980 / 0x69F988 and 0x69F990 / 0x69F998, swapped by the direction +0x418) with
// 0x1B4198(value, from, to, state +0x428 / +0x42C, f12 = dt, f13 = 0.9, f14 = +0x424). When the first reports
// done (0), clears +0x420 and flips the direction (returns the new one). Returns 0 when +0x41C is not set. The
// function list runs this entry on into the next functions; only this first function is written here.
// one step: from / to are words picked by the direction, passed zero-extended
#include "ps2x_decomp.h"
namespace fn_001ca3c8 {
PS2X_DECOMP(0x1CA3C8, SwingDoor_1CA3C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t door = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x80);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x60u), q[0]);
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), reg64(ctx, 31));
        g.stf(f.at(0x70u), ctx->f[20]);
    }
    if (g.ld32(door + 0x41Cu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0x30u), g.ld32(door + 0x420u));
    auto step = [&](uint32_t value, uint32_t wordA, uint32_t wordB, uint32_t toOff, uint32_t state, bool setT0)
    {
        const bool forward = g.ld32(door + 0x418u) != 0;
        const uint32_t from = g.ld32(forward ? wordA : wordB);
        g.st32(f.at(0), from);
        const uint32_t to = g.ld32(g.ld32(door + 0x418u) != 0 ? wordB : wordA);
        g.st32(f.at(toOff), to);
        ctx->f[12] = dt;
        ctx->f[13] = asFloat(0x3F666666u);
        ctx->f[14] = g.ldf(door + 0x424u);
        setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(f.at(0))));
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(f.at(toOff))));
        setReg(ctx, 7, state);
        if (setT0)
            setReg(ctx, 8, to); // the second word is left in t0
        return call(rdram, ctx, runtime, 0x1B4198u, {value});
    };
    const bool moving = step(door + 0x420u, 0x69F980u, 0x69F988u, 0x10u, door + 0x428u, false) != 0;
    step(f.at(0x30u), 0x69F990u, 0x69F998u, 0x20u, door + 0x42Cu, true);
    if (moving)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t direction = g.ld32(door + 0x418u) ^ 1u;
    g.st32(door + 0x420u, 0);
    g.st32(door + 0x418u, direction);
    ret(ctx, direction);
}
} // namespace fn_001ca3c8

// ===== 0x1CA548 Dtor_69F838 (was 001ca548_Dtor_69F838.cpp) =====
// 0x1CA548 Dtor_69F838(obj, flags): destructor of the class with vtable 0x69F838 (+0x258): its part at +0x264 is
// deleted (0x1B6D68(part, 3)) and cleared, the six buffers at +0x400 freed (0x2022E0) and cleared, then the base
// destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001ca548 {
PS2X_DECOMP(0x1CA548, Dtor_69F838, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69F838u);
    if (g.ld32(obj + 0x264u) != 0)
        call(rdram, ctx, runtime, 0x1B6D68u, {g.ld32(obj + 0x264u), 3u});
    g.st32(obj + 0x264u, 0);
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t slot = obj + 0x400u + 4u * i;
        if (g.ld32(slot) != 0)
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
        g.st32(slot, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
} // namespace fn_001ca548

// ===== 0x1CA5E0 Update_1CA5E0 (was 001ca5e0_Update_1CA5E0.cpp) =====
// 0x1CA5E0 Update_1CA5E0(obj, arg): runs 0x1AF2B8(obj, arg) and, when obj has a part at +0x264, 0x1B6D90(part, arg).
// (Its funcs2 start 0x1CA5D8 is the previous function's last two words.)
#include "ps2x_decomp.h"
namespace fn_001ca5e0 {
PS2X_DECOMP(0x1CA5E0, Update_1CA5E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5); // passed on as the whole register
    call(rdram, ctx, runtime, 0x1AF2B8u, {});
    const uint32_t part = g.ld32(obj + 0x264u);
    if (part != 0)
    {
        setReg(ctx, 4, part);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1B6D90u, {});
    }
    retVoid(ctx);
}
} // namespace fn_001ca5e0

// ===== 0x1CA628 InitSlots_1CA628 (was 001ca628_InitSlots_1CA628.cpp) =====
// 0x1CA628 InitSlots_1CA628(obj, source): stores source at +0x268 and fills obj's five 0x28-byte slots at +0x2C4:
// +0 = 0x174348(source, i), +4 = 0x174380(source, i), registered with 0x25E578(obj+0x2A0's, slot +0), the other
// words (+0xC to +0x24) cleared. v0 is what the game leaves (0, its loop test).
#include "ps2x_decomp.h"
namespace fn_001ca628 {
PS2X_DECOMP(0x1CA628, InitSlots_1CA628, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x268u, arg(ctx, 1));
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t slot = obj + 0x2C4u + 0x28u * i;
        g.st32(slot + 0x0u, call(rdram, ctx, runtime, 0x174348u, {g.ld32(obj + 0x268u), i}));
        g.st32(slot + 0x4u, call(rdram, ctx, runtime, 0x174380u, {g.ld32(obj + 0x268u), i}));
        call(rdram, ctx, runtime, 0x25E578u, {g.ld32(obj + 0x2A0u), g.ld32(slot + 0x0u)});
        for (uint32_t o : {0xCu, 0x18u, 0x14u, 0x10u, 0x24u, 0x20u, 0x1Cu})
            g.st32(slot + o, 0);
    }
    ret(ctx, 0);
}
} // namespace fn_001ca628

// ===== 0x1CA6D0 StepRings_1CA6D0 (was 001ca6d0_StepRings_1CA6D0.cpp) =====
// 0x1CA6D0 StepRings_1CA6D0(obj, time in f12): for each of the four rings (0x28 bytes from +0x2EC) that is not
// done (+0xC is 0), 0x1B4078(ring+0x18, ring+0x24) with f12 = time, f13 = 5.0, f14 = 0.2, f15 = 0 and f16 = 360.0;
// when that returns 0 the ring's +0x18 is cleared.
#include "ps2x_decomp.h"
namespace fn_001ca6d0 {
PS2X_DECOMP(0x1CA6D0, StepRings_1CA6D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float time = ctx->f[12];
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t ring = obj + 0x2ECu + i * 0x28u;
        const uint32_t done = g.ld32(ring + 0xCu);
        if (done != 0)
        {
            setReg(ctx, 2, done);
            continue;
        }
        ctx->f[13] = 5.0f;
        ctx->f[12] = time;
        ctx->f[14] = 0.2f;
        ctx->f[15] = 0.0f;
        ctx->f[16] = 360.0f;
        if (call(rdram, ctx, runtime, 0x1B4078u, {ring + 0x18u, ring + 0x24u}) == 0)
            g.st32(ring + 0x18u, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001ca6d0

// ===== 0x1CA778 Update_1CA778 (was 001ca778_Update_1CA778.cpp) =====
// 0x1CA778 Update_1CA778(obj, arg): runs 0x1AF040(obj, arg) and, when obj has a part at +0x264 and its mode (+0x3C4)
// is 1, 0x1B6E38(part, arg). v0 is that call's result, else 1.
#include "ps2x_decomp.h"
namespace fn_001ca778 {
PS2X_DECOMP(0x1CA778, Update_1CA778, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5); // passed on as the whole register
    call(rdram, ctx, runtime, 0x1AF040u, {});
    const uint32_t part = g.ld32(obj + 0x264u);
    if (part == 0 || g.ld32(obj + 0x3C4u) != 1)
    {
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 4, part);
    setReg64(ctx, 5, value);
    call(rdram, ctx, runtime, 0x1B6E38u, {});
    retVoid(ctx);
}
} // namespace fn_001ca778

// ===== 0x1CA7C8 Shutdown_1CA7C8 (was 001ca7c8_Shutdown_1CA7C8.cpp) =====
// 0x1CA7C8 Shutdown_1CA7C8(obj): tears down obj's parts in order: 0x225070(obj+0x2B0's, 0x69F948, 7), 0x224E88(that),
// 0x1C9508(obj), 0x1C9750(obj), 0x1DCFD0(), 0x25C6F0(obj+0x2A0's), 0x1DC6E8(1), 0x224E68(obj+0x2B0's).
#include "ps2x_decomp.h"
namespace fn_001ca7c8 {
PS2X_DECOMP(0x1CA7C8, Shutdown_1CA7C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x225070u, {g.ld32(obj + 0x2B0u), 0x69F948u, 7u});
    call(rdram, ctx, runtime, 0x224E88u, {g.ld32(obj + 0x2B0u)});
    call(rdram, ctx, runtime, 0x1C9508u, {obj});
    call(rdram, ctx, runtime, 0x1C9750u, {obj});
    call(rdram, ctx, runtime, 0x1DCFD0u, {});
    call(rdram, ctx, runtime, 0x25C6F0u, {g.ld32(obj + 0x2A0u)});
    call(rdram, ctx, runtime, 0x1DC6E8u, {1u});
    call(rdram, ctx, runtime, 0x224E68u, {g.ld32(obj + 0x2B0u)});
    retVoid(ctx);
}
} // namespace fn_001ca7c8

// ===== 0x1CA838 StartSlot_1CA838 (was 001ca838_StartSlot_1CA838.cpp) =====
// 0x1CA838 StartSlot_1CA838(obj, i): slot e = obj + i*0x28: +0x2D0 = 1, +0x2CC = obj+0x3A8 (k), +0x2E0 = +0x2E4 = 0,
// +0x2E8 = the float at 0x69FA40 + k*4; obj+0x3CC + k*4 = i; then obj+0x268's method 0x54 (vtable at +0x34) with 0.
#include "ps2x_decomp.h"
namespace fn_001ca838 {
PS2X_DECOMP(0x1CA838, StartSlot_1CA838, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t e = obj + i * 0x28u;
    g.st32(e + 0x2D0u, 1);
    g.st32(e + 0x2CCu, g.ld32(obj + 0x3A8u));
    g.stf(e + 0x2E4u, 0.0f);
    g.stf(e + 0x2E0u, 0.0f);
    ctx->f[0] = g.ldf((g.ld32(obj + 0x3A8u) << 2) + 0x69FA40u);
    g.stf(e + 0x2E8u, ctx->f[0]);
    g.st32(obj + (g.ld32(obj + 0x3A8u) << 2) + 0x3CCu, i);
    setReg(ctx, 7, e);
    setReg(ctx, 8, e);
    setReg(ctx, 9, e);
    setReg(ctx, 10, i);
    const uint32_t t = g.ld32(obj + 0x268u);
    const uint32_t vt = g.ld32(t + 0x34u);
    call(rdram, ctx, runtime, g.ld32(vt + 0x54u),
         {t + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u)))), 0, t});
    retVoid(ctx);
}
} // namespace fn_001ca838

// ===== 0x1CA8D0 StepSelector_1CA8D0 (was 001ca8d0_StepSelector_1CA8D0.cpp) =====
// 0x1CA8D0 StepSelector_1CA8D0(sel, back, step): with step set, starts the turn sound (method 0x50 of *(+0x268),
// vtable +0x34, with 2), +0x3B0 = 0, +0x398 = 1 and moves the next choice +0x3AC one from the current +0x3A8 (back:
// down, wrapping 0 to 3; else up, wrapping 4 to 0). Else plays it with 1, +0x3C0 = 0, +0x3B4 = 1, and starts the
// slide: +0x3B8 = the current choice's position (+0x2E8, 0x28 bytes each), +0x3BC = that minus 120 (back: plus).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ca8d0 {
PS2X_DECOMP(0x1CA8D0, StepSelector_1CA8D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sel = arg(ctx, 0), back = arg(ctx, 1), step = arg(ctx, 2);
    auto sound = [&](uint32_t value, int fnReg, int objReg)
    {
        const uint32_t m = g.ld32(sel + 0x268u);
        const uint32_t vtable = g.ld32(m + 0x34u);
        const uint32_t fn = g.ld32(vtable + 0x54u);
        setReg(ctx, fnReg, fn);
        setReg(ctx, objReg, m);
        call(rdram, ctx, runtime, fn, {m + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x50u)))), value});
    };
    if (step != 0)
    {
        sound(2, 3, 6);
        g.st32(sel + 0x3B0u, 0);
        g.st32(sel + 0x398u, 1);
        if (back != 0)
        {
            int32_t next = static_cast<int32_t>(g.ld32(sel + 0x3A8u)) - 1;
            g.st32(sel + 0x3ACu, static_cast<uint32_t>(next));
            if (next < 0)
            {
                next = 3;
                g.st32(sel + 0x3ACu, 3);
            }
            ret(ctx, static_cast<uint32_t>(next));
            return;
        }
        const int32_t next = static_cast<int32_t>(g.ld32(sel + 0x3A8u)) + 1;
        g.st32(sel + 0x3ACu, static_cast<uint32_t>(next));
        setReg(ctx, 3, next < 4 ? 1u : 0u);
        if (next >= 4)
            g.st32(sel + 0x3ACu, 0);
        ret(ctx, static_cast<uint32_t>(next));
        return;
    }
    sound(1, 6, 3);
    const uint32_t row = g.ld32(sel + 0x3C8u) * 0x28u;
    g.st32(sel + 0x3C0u, 0);
    g.st32(sel + 0x3B4u, 1);
    const uint32_t at = sel + 0x2E8u + row;
    g.st32(sel + 0x3B8u, g.ld32(at));
    ctx->f[1] = 120.0f;
    ctx->f[0] = back != 0 ? FPU_ADD_S(g.ldf(at), 120.0f) : FPU_SUB_S(g.ldf(at), 120.0f);
    g.stf(sel + 0x3BCu, ctx->f[0]);
    setReg(ctx, 3, row);
    setReg(ctx, 4, 1);
    ret(ctx, at);
}
} // namespace fn_001ca8d0

// ===== 0x1CA9D8 CopyMatrix2C8 (was 001ca9d8_CopyMatrix2C8.cpp) =====
// 0x1CA9D8 CopyMatrix2C8(-, out, obj): copies the 64 bytes at obj+0x2C8's pointer to out, both possibly unaligned
// (ldl/ldr, sdl/sdr), 32 bytes read and then written at a time. v0 is the source pointer.
#include "ps2x_decomp.h"
namespace fn_001ca9d8 {
PS2X_DECOMP(0x1CA9D8, CopyMatrix2C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1);
    const uint32_t from = g.ld32(arg(ctx, 2) + 0x2C8u);
    uint64_t part[4] = {};
    for (uint32_t half = 0; half < 0x40u; half += 0x20u)
    {
        for (uint32_t i = 0; i < 4; ++i)
            part[i] = g.ldu64(from + half + 8u * i);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(out + half + 8u * i, part[i]);
    }
    // the registers the copy went through (v1, a0, a2, a3), as the game leaves them
    setReg64(ctx, 3, part[0]);
    setReg64(ctx, 4, part[1]);
    setReg64(ctx, 6, part[2]);
    setReg64(ctx, 7, part[3]);
    ret(ctx, from);
}
} // namespace fn_001ca9d8

// ===== 0x1CAA60 InitTransform_1CAA60 (was 001caa60_InitTransform_1CAA60.cpp) =====
// 0x1CAA60 InitTransform_1CAA60(m): sets the 4x4 float matrix at m to the identity (1.0 on the diagonal at +0, +0x14,
// +0x28; +0x3C is not touched) with the other words of the first 15 cleared except the flags word +0xC, which gets
// bits 0x20003 set. f0 = 0.0, f1 = 1.0 and v0 = 0x20003 are left as the game leaves them.
#include "ps2x_decomp.h"
namespace fn_001caa60 {
PS2X_DECOMP(0x1CAA60, InitTransform_1CAA60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    constexpr uint32_t kOne = 0x3F800000u; // 1.0f
    g.st32(m + 0x0u, kOne);
    g.st32(m + 0x30u, 0);
    g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
    g.st32(m + 0x28u, kOne);
    g.st32(m + 0x14u, kOne);
    for (uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.st32(m + o, 0);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    setReg(ctx, 3, g.ld32(m + 0xCu));
    ret(ctx, 0x20003u);
}
} // namespace fn_001caa60

// ===== 0x1CAAB8 ClearOther260 (was 001caab8_ClearOther260.cpp) =====
// 0x1CAAB8 ClearOther260(self, other): the word at other+0x260 = 0 (self is not used).
#include "ps2x_decomp.h"
namespace fn_001caab8 {
PS2X_DECOMP(0x1CAAB8, ClearOther260, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 1) + 0x260u, 0);
    retVoid(ctx);
}
} // namespace fn_001caab8

// ===== 0x1CAAC0 SetPending_1CAAC0 (was 001caac0_SetPending_1CAAC0.cpp) =====
// 0x1CAAC0 SetPending_1CAAC0(obj, value): +0x41C = value; a non-zero value given while +0x41C was 0 also sets +0x418
// = 1 and +0x420 = 0. Returns 1 for a non-zero value (else v0 is left as it was).
#include "ps2x_decomp.h"
namespace fn_001caac0 {
PS2X_DECOMP(0x1CAAC0, SetPending_1CAAC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    if (value != 0)
    {
        if (g.ld32(obj + 0x41Cu) == 0)
        {
            g.st32(obj + 0x420u, 0);
            g.st32(obj + 0x418u, 1);
        }
        g.st32(obj + 0x41Cu, value);
        ret(ctx, 1);
        return;
    }
    g.st32(obj + 0x41Cu, value);
    retVoid(ctx);
}
} // namespace fn_001caac0

// ===== 0x1CAAE8 ScrollDialMenu_1CAAE8 (was 001caae8_ScrollDialMenu_1CAAE8.cpp) =====
// 0x1CAAE8 ScrollDialMenu(menu, step, amount f12): input step of a menu with four dial points (a table of 0x1C-byte
// entries at 0x69FC34: x, y, and the reach just before them). After UseSlot_1AE9B0:
// - step 0x15: the first point within reach of the range +0x260 (V2dLength24EAD0) while nothing is grabbed (+0x27C)
//   is grabbed: a sound plays (PlayHandleSound_174958 on +0x264), +0x27C = 1 and +0x280 = its index;
// - step 0x1F with something grabbed: a sound plays (PlayHandleSound_1749E0) and it is let go (+0x27C = 0). For
//   points 1 and 2 it notifies the holder at 0x6B46C8 (NotifyAndRelease) unless that is the one at 0x701A70 or is
//   empty, sets +0x270 when point 1 was let go with +0x268 set or point 2 with +0x268 clear, clears +0x26C and ends
//   the action of +0x44 (EndAction_1AFB78(owner, 1, 1)); other points play PlayHandleSound_174A68. Either way
//   +0x280 becomes 5;
// - step 3 sets +0x26C.
// Then a present range is scrolled (Scroll_1B6F20(range, step, amount)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001caae8 {
PS2X_DECOMP(0x1CAAE8, ScrollDialMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xB0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x90}, {20, 0x50}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {21, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xA0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 20, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t points = 0x69FC34u;

    callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
    if (step == 0x15u)
    {
        setReg(ctx, 21, 1u);
        for (uint32_t i = 0; i < 4; ++i)
        {
            const uint32_t pt = points + 0x1Cu * i;
            setReg(ctx, 19, i);
            setReg(ctx, 17, pt);
            setReg(ctx, 18, pt - 4u);
            setReg(ctx, 4, sp);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 8u);
            callAt(0x3124F4u); // memset(delta, 0, 8)
            const uint32_t range = g.ld32(menu + 0x260u);
            setReg(ctx, 3, range);
            ctx->f[2] = g.ldf(pt + 4u);
            ctx->f[1] = sub_s(g.ldf(range), g.ldf(pt));
            g.stf(sp, ctx->f[1]);
            ctx->f[0] = sub_s(g.ldf(range + 4u), ctx->f[2]);
            g.stf(sp + 4u, ctx->f[0]);
            setReg(ctx, 4, sp);
            callAt(0x24EAD0u); // V2dLength24EAD0
            ctx->f[1] = g.ldf(pt - 4u);
            if (lt_s(ctx->f[0], ctx->f[1]))
            {
                setReg(ctx, 2, g.ld32(menu + 0x27Cu));
                if (g.ld32(menu + 0x27Cu) == 0)
                {
                    setReg(ctx, 4, g.ld32(menu + 0x264u));
                    callAt(0x174958u); // PlayHandleSound_174958
                    g.st32(menu + 0x27Cu, 1u);
                    g.st32(menu + 0x280u, i);
                }
            }
            setReg(ctx, 2, i + 1 < 4 ? 1u : 0u);
        }
        setReg(ctx, 19, 4u);
        setReg(ctx, 17, points + 0x70u);
        setReg(ctx, 18, points + 0x6Cu);
    }
    else if (step == 0x1Fu)
    {
        setReg(ctx, 2, g.ld32(menu + 0x27Cu));
        if (g.ld32(menu + 0x27Cu) != 0)
        {
            setReg(ctx, 4, g.ld32(menu + 0x264u));
            callAt(0x1749E0u); // PlayHandleSound_1749E0
            const uint32_t which = g.ld32(menu + 0x280u);
            g.st32(menu + 0x27Cu, 0u);
            if (which - 1u < 2u)
            {
                setReg(ctx, 3, 0x700000u);
                const uint32_t holder = g.ld32(0x6B46C8u);
                setReg(ctx, 4, holder);
                setReg(ctx, 5, sp + 0x20u);
                setReg(ctx, 2, g.ld32(0x701A70u));
                g.st32(sp + 0x20u, 0u);
                if (holder != g.ld32(0x701A70u))
                {
                    setReg(ctx, 2, g.ld32(holder));
                    if (g.ld32(holder) != 0)
                    {
                        g.st32(sp + 0x10u, holder);
                        setReg(ctx, 4, sp + 0x10u);
                        g.st32(sp + 0x14u, sp + 0x20u);
                        callAt(0x1FF460u); // NotifyAndRelease(&{holder, &zero})
                    }
                }
                const uint32_t flag268 = g.ld32(menu + 0x268u);
                const uint32_t now = g.ld32(menu + 0x280u);
                setReg(ctx, 3, now);
                if (flag268 != 0 ? now == 1u : now == 2u)
                    g.st32(menu + 0x270u, 1u);
                g.st32(menu + 0x26Cu, 0u);
                setReg(ctx, 5, 1u);
                setReg(ctx, 4, g.ld32(menu + 0x44u));
                setReg(ctx, 6, 1u);
                callAt(0x1AFB78u); // EndAction_1AFB78(owner, 1, 1)
            }
            else
            {
                setReg(ctx, 4, g.ld32(menu + 0x264u));
                callAt(0x174A68u); // PlayHandleSound_174A68
            }
            setReg(ctx, 2, 5u);
            g.st32(menu + 0x280u, 5u);
        }
    }
    else if (step == 3u)
    {
        setReg(ctx, 2, 1u);
        g.st32(menu + 0x26Cu, 1u);
    }
    else
        setReg(ctx, 2, 3u);

    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xA0u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_001caae8

// ===== 0x1CACE8 Ctor69FB08 (was 001cace8_Ctor69FB08.cpp) =====
// 0x1CACE8 Ctor69FB08(obj, data): constructor: 0x1AE5A0(obj, data) (the base class); obj+0x260, +0x264, +0x270..
// +0x27C = 0, +0x258 = 0x69FB08 (its table), +0x26C = +0x268 = 1, +0x280 = 5; obj+0x260 = 0x1B6D10(0x2023C0(0x1C, 2))
// (a new part); reads the string parameter 0x69FAF8 of data into a cleared 0x80-byte buffer on the stack
// (0x197CB0(data, name, buf, 0x80); 0xB0-byte frame, return address at +0x80, s1 at +0x90, s0 at +0xA0) and, when it is
// not empty, obj+0x274 = 0x206D58(buf, 0). Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001cace8 {
PS2X_DECOMP(0x1CACE8, Ctor69FB08, ps2x_decomp::Calls)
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
    call(rdram, ctx, runtime, 0x1AE5A0u);
    for (const uint32_t off : {0x260u, 0x264u, 0x270u, 0x274u, 0x278u, 0x27Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69FB08u);
    g.st32(obj + 0x26Cu, 1);
    g.st32(obj + 0x268u, 1);
    g.st32(obj + 0x280u, 5);
    setReg(ctx, 2, 5);
    setReg(ctx, 3, 0x69FB08u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2u, 1u});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1B6D10u);
    g.st32(obj + 0x260u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0), 0u, 0x80u});
    setReg64(ctx, 4, data);
    setReg(ctx, 5, 0x69FAF8u);
    setReg(ctx, 6, f.at(0));
    setReg(ctx, 7, 0x80u);
    call(rdram, ctx, runtime, 0x197CB0u);
    if (g.ld8(f.at(0)) != 0)
    {
        call(rdram, ctx, runtime, 0x206D58u, {f.at(0), 0u});
        g.st32(obj + 0x274u, reg(ctx, 2));
    }
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001cace8

// ===== 0x1CADB0 Dtor69FB08 (was 001cadb0_Dtor69FB08.cpp) =====
// 0x1CADB0 Dtor69FB08(obj, flags): destructor: obj+0x258 = 0x69FB08 (its table); if obj+0x260 is set, 0x1B6D68(it, 3)
// and it is cleared; if obj+0x274 is set, 0x2022E0(it) (frees it) and it is cleared; then 0x1AEEA0(obj, flags) (the
// base class).
#include "ps2x_decomp.h"
namespace fn_001cadb0 {
PS2X_DECOMP(0x1CADB0, Dtor69FB08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x69FB08u);
    g.st32(obj + 0x258u, 0x69FB08u);
    const uint32_t a = g.ld32(obj + 0x260u);
    setReg(ctx, 4, a);
    if (a != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {a, 3u});
        g.st32(obj + 0x260u, 0);
    }
    const uint32_t b = g.ld32(obj + 0x274u);
    setReg(ctx, 4, b);
    if (b != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u);
        g.st32(obj + 0x274u, 0);
    }
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
} // namespace fn_001cadb0

// ===== 0x1CAE20 Reset44Slots_270 (was 001cae20_Reset44Slots_270.cpp) =====
// 0x1CAE20 Reset44Slots_270(obj, ...): 0x1AEF80(obj, ...) (the base class); obj+0x270 = 0; if obj+0x260 is set,
// 0x1B6DF0(it); then in the object h at obj+0x44 (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C
// and +0x1D0 = 0. Returns h.
#include "ps2x_decomp.h"
namespace fn_001cae20 {
PS2X_DECOMP(0x1CAE20, Reset44Slots_270, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x1AEF80u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    g.st32(obj + 0x270u, 0);
    if (part != 0)
        call(rdram, ctx, runtime, 0x1B6DF0u);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 0);
    const uint32_t h = g.ld32(obj + 0x44u);
    g.st32(h + 0x1D0u, 0);
    ret(ctx, h);
}
} // namespace fn_001cae20

// ===== 0x1CAE98 Show264AndSet44Slots (was 001cae98_Show264AndSet44Slots.cpp) =====
// 0x1CAE98 Show264AndSet44Slots(obj): obj+0x20 = 0. If obj+0x26C is 0: 0x1748D8(obj+0x264 word, flag) with flag =
// obj+0x268, flipped (^1) when obj+0x270 is set; else 0x174888(obj+0x264 word). Then in the object h at obj+0x44
// (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 = 1. Returns h (from the store
// before the last).
#include "ps2x_decomp.h"
namespace fn_001cae98 {
PS2X_DECOMP(0x1CAE98, Show264AndSet44Slots, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const uint32_t hidden = g.ld32(obj + 0x26Cu);
    setReg(ctx, 2, hidden);
    if (hidden == 0)
    {
        const uint32_t flip = g.ld32(obj + 0x270u);
        setReg(ctx, 2, flip);
        uint32_t flag = g.ld32(obj + 0x268u);
        if (flip != 0)
        {
            setReg(ctx, 2, flag);
            flag ^= 1u;
        }
        setReg(ctx, 5, flag);
        call(rdram, ctx, runtime, 0x1748D8u, {g.ld32(obj + 0x264u), flag});
    }
    else
    {
        setReg(ctx, 4, g.ld32(obj + 0x264u));
        call(rdram, ctx, runtime, 0x174888u);
    }
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    const uint32_t h = g.ld32(obj + 0x44u);
    g.st32(h + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    ret(ctx, h);
}
} // namespace fn_001cae98

// ===== 0x1CAF38 Enable274RefCount (was 001caf38_Enable274RefCount.cpp) =====
// 0x1CAF38 Enable274RefCount(obj, on): 0x1AF2B8(obj, on) (the base class); if obj+0x274 is set, obj+0x278 =
// 0x1B44D0(it) and, when that is not 0, its count at +0x54 goes up by 1 (on) or down by 1 (off); then if obj+0x260
// is set, 0x1B6D90(it, on).
#include "ps2x_decomp.h"
namespace fn_001caf38 {
PS2X_DECOMP(0x1CAF38, Enable274RefCount, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AF2B8u);
    const uint32_t key = g.ld32(obj + 0x274u);
    setReg(ctx, 4, key);
    if (key != 0)
    {
        call(rdram, ctx, runtime, 0x1B44D0u);
        const uint32_t ref = reg(ctx, 2);
        setReg64(ctx, 3, reg64(ctx, 2));
        g.st32(obj + 0x278u, ref);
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
} // namespace fn_001caf38

// ===== 0x1CAFB8 AttachTarget264 (was 001cafb8_AttachTarget264.cpp) =====
// 0x1CAFB8 AttachTarget264(obj, target): obj+0x264 = target; h = 0x1F48D0(obj, target); if set, h = 0x1F4F58(h,
// word at 0x339950, 0); if set, 0x1F4D20(h, word at target+0x64, obj + 0x268).
#include "ps2x_decomp.h"
namespace fn_001cafb8 {
PS2X_DECOMP(0x1CAFB8, AttachTarget264, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), target = arg(ctx, 1);
    g.st32(obj + 0x264u, target);
    const uint32_t kind = g.ld32(target + 0x64u);
    const uint32_t world = g.ld32(0x339950u);
    call(rdram, ctx, runtime, 0x1F48D0u);
    uint64_t h = reg64(ctx, 2);
    setReg64(ctx, 4, h);
    if (h == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, world);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F4F58u);
    h = reg64(ctx, 2);
    setReg64(ctx, 4, h);
    if (h == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, kind);
    setReg(ctx, 6, obj + 0x268u);
    call(rdram, ctx, runtime, 0x1F4D20u);
    retVoid(ctx);
}
} // namespace fn_001cafb8

// ===== 0x1CB028 DrawQuadMenu_1CB028 (was 001cb028_DrawQuadMenu_1CB028.cpp) =====
// 0x1CB028 DrawQuadMenu(menu, args): draws a menu's highlighted quad. After ForEach_1AF040 the part +0x278 is
// submitted (Submit_1B4010); of the four quads in the 0x1C-byte table at 0x69FC20 the one numbered +0x280 is set up in
// a cleared 0x100-byte local sprite (SetSpriteQuad_1B38A8 with 0x69FC18, 1, its four floats, [0x730FE0], scale
// 1 / args+0x80) and drawn (CallHook730FF8_4). Last the range +0x260, when set, draws its marker
// (DrawMarker_1B6E38(range, args)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001cb028 {
PS2X_DECOMP(0x1CB028, DrawQuadMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x1B0);
    const int saves[8][2] = {{19, 0x150}, {20, 0x140}, {16, 0x180}, {17, 0x170}, {18, 0x160}, {21, 0x130}, {22, 0x120}, {31, 0x110}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x1A0u), ctx->f[22]);
    g.stf(frame.at(0x198u), ctx->f[21]);
    g.stf(frame.at(0x190u), ctx->f[20]);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 19, menu);
    setReg(ctx, 20, args);
    setReg(ctx, 18, 0u);
    setReg(ctx, 22, 0x6A0000u);

    callAt(0x1AF040u); // ForEach_1AF040 (menu, args)
    ctx->f[20] = 0.0f;
    ctx->f[0] = 1.0f;
    ctx->f[1] = g.ldf(args + 0x80u);
    ctx->f[22] = div_s(1.0f, ctx->f[1]);
    ctx->f[21] = 1.0f;
    setReg(ctx, 4, g.ld32(menu + 0x278u));
    callAt(0x1B4010u); // Submit_1B4010
    const uint32_t sprite = frame.at(0x10u);
    setReg(ctx, 17, sprite);
    setReg(ctx, 21, 0x730FC8u);
    for (uint32_t i = 0; i < 4u; ++i)
    {
        const uint32_t quad = 0x69FC20u + 0x1Cu * i;
        setReg(ctx, 16, quad);
        setReg(ctx, 2, g.ld32(menu + 0x280u));
        if (g.ld32(menu + 0x280u) == i)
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
            setReg(ctx, 5, 0x69FC18u);
            setReg(ctx, 6, 1u);
            callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 4u);
            callAt(0x1B3FE0u); // CallHook730FF8_4
        }
        setReg(ctx, 18, i + 1u);
        setReg(ctx, 2, i + 1u < 4u ? 1u : 0u);
    }
    setReg(ctx, 16, 0x69FC20u + 0x1Cu * 4u);
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    if (range != 0)
    {
        setReg(ctx, 5, args);
        callAt(0x1B6E38u); // DrawMarker_1B6E38
    }
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ctx->f[22] = g.ldf(frame.at(0x1A0u));
    ctx->f[21] = g.ldf(frame.at(0x198u));
    ctx->f[20] = g.ldf(frame.at(0x190u));
    retVoid(ctx);
}
} // namespace fn_001cb028

// ===== 0x1CB168 InitLampObject_1CB168 (was 001cb168_InitLampObject_1CB168.cpp) =====
// 0x1CB168 InitLampObject_1CB168(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69FCD8, clears
// +0x260 .. +0x270 (+0x26C = 1) and +0x288 .. +0x2C0, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260,
// clears 0x14 bytes at +0x274 and 0x8C at +0x2C4 and +0x350, and looks up the names under keys 0x69FC90,
// 0x69FCA8 and 0x69FCC0 (0x206D58(name, 0)) into +0x2AC, +0x2B0 and +0x2B4. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001cb168 {
PS2X_DECOMP(0x1CB168, InitLampObject_1CB168, ps2x_decomp::Calls)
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
    for (const uint32_t off : {0x260u, 0x264u, 0x268u, 0x270u})
        g.st32(obj + off, 0);
    for (uint32_t off = 0x288u; off <= 0x2C0u; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69FCD8u);
    g.st32(obj + 0x26Cu, 1);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x274u, 0, 0x14u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2C4u, 0, 0x8Cu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x350u, 0, 0x8Cu});
    const uint32_t name = f.at(0);
    const uint32_t keys[3] = {0x69FC90u, 0x69FCA8u, 0x69FCC0u};
    for (uint32_t k = 0; k < 3; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], name, 0x80u});
        if (static_cast<int8_t>(g.ld8(name)) != 0)
            g.st32(obj + 0x2ACu + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    }
    ret(ctx, obj);
}
} // namespace fn_001cb168

// ===== 0x1CB308 ResetWaveMenu_1CB308 (was 001cb308_ResetWaveMenu_1CB308.cpp) =====
// 0x1CB308 ResetWaveMenu(menu): resets a menu of five waves. After UpdateFlag14From17E428 it centres the range +0x260
// when present (SetRange256Mid), clears the owner's (+0x44) words +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0, and
// clears 0x8C bytes at +0x2C4 and at +0x350. Each wave (0x1C bytes from +0x350) gets phase 0 (+0x350, +0x354), two
// random speeds 0.6 + (rand() % 100) / 1000 (+0x360) and 0.2 + (rand() % 100) / 1000 (+0x364), and their
// inverses (+0x358, +0x35C). Then +0x268 = 0, +0x26C = 1, +0x290 = 0, +0x270 = 0, the five words +0x274.. = 0, each
// wave's +0x2D8 = -136 and +0x2A0 = 4.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001cb308 {
PS2X_DECOMP(0x1CB308, ResetWaveMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0xA0}, {17, 0x90}, {18, 0x80}, {19, 0x70}, {20, 0x60}, {21, 0x50}, {22, 0x40}, {23, 0x30}, {30, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    static const struct { int reg; uint32_t at; } fsaves[] = {{24, 0xD0}, {23, 0xC8}, {22, 0xC0}, {21, 0xB8}, {20, 0xB0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    setReg(ctx, 16, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    // EE div: quotient in lo, remainder in hi (sign-extended)
    const auto divide = [ctx](uint32_t a, uint32_t b) {
        const int32_t x = static_cast<int32_t>(a), y = static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(x / y));
        ctx->hi = sext(static_cast<uint32_t>(x % y));
        return static_cast<uint32_t>(x % y);
    };

    callAt(0x1AEF80u); // UpdateFlag14From17E428(menu)
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 2, menu + 0x354u);
    if (range != 0)
        callAt(0x1B6DF0u); // SetRange256Mid(range)
    g.st32(sp + 8u, menu + 0x354u);
    g.st32(sp + 4u, menu + 0x274u);
    g.st32(sp, menu + 0x2D8u);
    setReg(ctx, 30, menu + 0x350u);
    for (uint32_t i = 4; i < 8; ++i)
    {
        const uint32_t owner = g.ld32(menu + 0x44u);
        setReg(ctx, 3, i * 4u);
        setReg(ctx, 2, owner + i * 4u);
        g.st32(owner + i * 4u + 0x1D0u, 0u);
    }
    setReg(ctx, 5, 8u);
    g.st32(g.ld32(menu + 0x44u) + 0xF4u, 0u);
    const uint32_t end = menu + 0x35Cu + 0x8Cu;
    setReg(ctx, 3, end);
    g.st32(sp + 0xCu, end);
    ctx->f[22] = 0.0f;
    g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 0u);
    setReg(ctx, 20, 100u);
    ctx->f[21] = 1000.0f;
    g.st32(g.ld32(menu + 0x44u) + 0x1D0u, 0u);
    setReg(ctx, 2, g.ld32(menu + 0x44u));
    setReg(ctx, 4, menu + 0x2C4u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x8Cu);
    callAt(0x3124F4u); // memset(+0x2C4, 0, 0x8C)
    const float fast = fbits(0x3F19999Au), slow = fbits(0x3E4CCCCDu); // 0.6, 0.2
    ctx->f[24] = fast;
    ctx->f[20] = 1.0f;
    ctx->f[23] = slow;
    setReg(ctx, 1, 0x3E4CCCCDu);
    setReg(ctx, 4, menu + 0x350u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x8Cu);
    callAt(0x3124F4u); // memset(+0x350, 0, 0x8C)

    for (uint32_t w = menu + 0x350u; w + 0xCu < end; w += 0x1Cu)
    {
        g.stf(w + 4u, 0.0f);
        g.stf(w, 0.0f);
        setReg(ctx, 21, w + 0x1Cu + 4u);
        setReg(ctx, 22, w + 0x1Cu);
        setReg(ctx, 17, w + 0x10u);
        setReg(ctx, 18, w + 0x14u);
        setReg(ctx, 23, w + 8u);
        setReg(ctx, 19, w + 0xCu);
        const uint32_t r1 = divide(callAt(0x316030u), 100u); // rand() % 100
        setReg(ctx, 3, r1);
        ctx->f[0] = add_s(div_s(cvtsw(static_cast<int32_t>(r1)), ctx->f[21]), fast);
        g.stf(w + 0x10u, ctx->f[0]);
        const uint32_t r2 = divide(callAt(0x316030u), 100u);
        setReg(ctx, 3, r2);
        ctx->f[0] = add_s(div_s(cvtsw(static_cast<int32_t>(r2)), ctx->f[21]), slow);
        g.stf(w + 0x14u, ctx->f[0]);
        ctx->f[1] = div_s(1.0f, g.ldf(w + 0x10u));
        g.stf(w + 8u, ctx->f[1]);
        ctx->f[0] = div_s(1.0f, g.ldf(w + 0x14u));
        g.stf(w + 0xCu, ctx->f[0]);
        setReg(ctx, 3, end);
        setReg(ctx, 2, w + 0x1Cu + 0xCu < end ? 1u : 0u);
    }
    setReg(ctx, 17, menu + 0x3F4u);
    setReg(ctx, 18, menu + 0x3F8u);
    setReg(ctx, 19, end);
    setReg(ctx, 23, menu + 0x3ECu);

    g.st32(menu + 0x268u, 0u);
    g.st32(menu + 0x26Cu, 1u);
    setReg(ctx, 1, 0xC3080000u);
    ctx->f[0] = -136.0f;
    g.st32(menu + 0x290u, 0u);
    g.st32(menu + 0x270u, 0u);
    for (uint32_t i = 0; i < 5; ++i)
    {
        g.st32(menu + 0x274u + 4u * i, 0u);
        g.stf(menu + 0x2D8u + 0x1Cu * i, ctx->f[0]);
    }
    setReg(ctx, 4, 0xFFFFFFFFu);
    setReg(ctx, 3, menu + 0x2D8u + 0x1Cu * 5u);
    setReg(ctx, 2, 4u);
    g.st32(menu + 0x2A0u, 4u);

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    ret(ctx, 4u);
}
} // namespace fn_001cb308

// ===== 0x1CB580 HoldMenuResources_1CB580 (was 001cb580_HoldMenuResources_1CB580.cpp) =====
// 0x1CB580 HoldMenuResources(menu, hold): takes (hold set) or drops a hold on a menu's three resources. After the
// children (ForEachChild6C_1AF2B8 with menu, hold) the names +0x2AC / +0x2B0 / +0x2B4 that are set are looked up
// (FindResource_1B44D0) into +0x2B8 / +0x2BC / +0x2C0 and a found resource's count +0x54 raised or lowered. The
// part +0x260, when set, is held too (Hold_1B6D90 with hold). Returns what the last call or count change left in v0.
#include "ps2x_decomp.h"
namespace fn_001cb580 {
PS2X_DECOMP(0x1CB580, HoldMenuResources, ps2x_decomp::Calls)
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
    for (uint32_t k = 0; k < 3u; ++k)
    {
        const uint32_t name = g.ld32(menu + 0x2ACu + 4u * k);
        if (name == 0)
            continue;
        setReg(ctx, 4, name);
        const uint32_t res = callAt(0x1B44D0u); // FindResource_1B44D0
        v0 = res;
        g.st32(menu + 0x2B8u + 4u * k, res);
        // the third one tests its name again instead of the answer, so a missing resource changes the word at 0x54
        if ((k < 2u ? res : g.ld32(menu + 0x2B4u)) == 0)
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
} // namespace fn_001cb580

// ===== 0x1CB670 UpdateWaves5_26C590 (was 001cb670_UpdateWaves5_26C590.cpp) =====
// 0x1CB670 UpdateWaves5_26C590(obj, dt f12): for the 5 waves (0x1C bytes each from obj+0x350) whose amplitude
// (int, obj+0x274 + 4k) is above 0: both phases (+0, +4) advance by dt and go back to 0 past their period (+0x10,
// +0x14); value (+0x18) = (w(phase1 * freq1 (+8)) + w(phase2 * freq2 (+0xC))) * amplitude / 100 * 3, with
// w(t) = 0x26C590(2 * t * 3.14200) (0x40491687).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001cb670 {
PS2X_DECOMP(0x1CB670, UpdateWaves5_26C590, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kAmps = 0x274, kWaves = 0x350, kWaveSize = 0x1C;
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const float k = asFloat(0x40491687u);
    auto advance = [&](uint32_t phase, uint32_t period) {
        const float p = FPU_ADD_S(g.ldf(phase), dt);
        g.stf(phase, p);
        const float per = g.ldf(period);
        ctx->f[1] = p;
        ctx->f[0] = per;
        if (FPU_C_OLT_S(per, p))
            g.st32(phase, 0);
    };
    for (uint32_t w = 0; w < 5; ++w)
    {
        const uint32_t amp = obj + kAmps + w * 4u, wave = obj + kWaves + w * kWaveSize;
        setReg(ctx, 2, obj + kWaves);
        if (static_cast<int32_t>(g.ld32(amp)) <= 0)
            continue;
        advance(wave, wave + 0x10u);
        const float t1 = FPU_MUL_S(FPU_ADD_S(FPU_MUL_S(g.ldf(wave), g.ldf(wave + 8u)), FPU_MUL_S(g.ldf(wave), g.ldf(wave + 8u))), k);
        ctx->f[0] = g.ldf(wave + 8u);
        ctx->f[12] = t1;
        setReg(ctx, 4, wave);
        setReg(ctx, 2, obj + w * kWaveSize);
        call(rdram, ctx, runtime, 0x26C590u);
        const float s1 = ctx->f[0];
        advance(wave + 4u, wave + 0x14u);
        const float t2 = FPU_MUL_S(FPU_ADD_S(FPU_MUL_S(g.ldf(wave + 4u), g.ldf(wave + 0xCu)), FPU_MUL_S(g.ldf(wave + 4u), g.ldf(wave + 0xCu))), k);
        ctx->f[0] = g.ldf(wave + 0xCu);
        ctx->f[12] = t2;
        setReg(ctx, 4, wave + 4u);
        setReg(ctx, 3, obj + w * kWaveSize);
        setReg(ctx, 2, obj + w * kWaveSize);
        call(rdram, ctx, runtime, 0x26C590u);
        const float a = FPU_MUL_S(FPU_DIV_S(static_cast<float>(static_cast<int32_t>(g.ld32(amp))), 100.0f), 3.0f);
        const float v = FPU_MUL_S(FPU_ADD_S(s1, ctx->f[0]), a);
        ctx->f[0] = v;
        ctx->f[1] = a;
        ctx->f[2] = 100.0f;
        ctx->f[3] = 3.0f;
        setReg(ctx, 2, obj + w * kWaveSize);
        g.stf(wave + 0x18u, v);
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_001cb670

// ===== 0x1CB7C0 SetCrowdVolume_1CB7C0 (was 001cb7c0_SetCrowdVolume_1CB7C0.cpp) =====
// 0x1CB7C0 SetCrowdVolume_1CB7C0(obj): n = the sum of the five counts +0x274 .. +0x284. With n above 0 it starts
// the sound *(obj +0x264) once (0x174FA0, +0x290 = 1) and sets its volume 0x175018(sound, f12 = clamp(n / 500 *
// 0.5 + 0.5, 0.5, 1)) and pitch 0x175040(sound, f12 = clamp(n / 500 * 0.75 + 0.25, 0.25, 1)). Returns +0x284 when n
// is 0 or less. The function list runs this entry on into the next functions; only this first function is
// written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001cb7c0 {
PS2X_DECOMP(0x1CB7C0, SetCrowdVolume_1CB7C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x40);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0u), reg64(ctx, 31));
        g.stf(f.at(0x30u), ctx->f[20]);
    }
    int32_t n = 0;
    for (uint32_t k = 0; k < 5; ++k)
        n += static_cast<int32_t>(g.ld32(obj + 0x274u + k * 4u));
    if (n <= 0)
    {
        ret(ctx, g.ld32(obj + 0x284u));
        return;
    }
    if (g.ld32(obj + 0x290u) == 0)
    {
        g.st32(obj + 0x290u, 1);
        call(rdram, ctx, runtime, 0x174FA0u, {g.ld32(obj + 0x264u)});
    }
    const float count = static_cast<float>(n);
    auto clamp = [&](float v, float lo)
    {
        if (setCC(ctx, FPU_C_LE_S(v, lo)))
            return lo;
        if (!setCC(ctx, FPU_C_LE_S(1.0f, v)))
            return v;
        return 1.0f;
    };
    const float volume = clamp(FPU_ADD_S(FPU_MUL_S(FPU_DIV_S(FPU_SUB_S(count, 0.0f), 500.0f), 0.5f), 0.5f), 0.5f);
    const float pitch = clamp(FPU_ADD_S(FPU_MUL_S(FPU_DIV_S(FPU_SUB_S(count, 0.0f), 500.0f), 0.75f), 0.25f), 0.25f);
    ctx->f[12] = volume;
    call(rdram, ctx, runtime, 0x175018u, {g.ld32(obj + 0x264u)});
    ctx->f[12] = pitch;
    call(rdram, ctx, runtime, 0x175040u, {g.ld32(obj + 0x264u)});
    retVoid(ctx);
}
} // namespace fn_001cb7c0

// ===== 0x1CB918 DrawPourMenu_1CB918 (was 001cb918_DrawPourMenu_1CB918.cpp) =====
// 0x1CB918 DrawPourMenu(menu, view): draws the pouring puzzle (see ScrollPourMenu 0x1CBCA0). After ForEach_1AF040,
// while a spot is held (+0x28C) the held spot (+0x288) of the five at 0x69FDF0 (0x24 bytes each) is highlighted
// with texture +0x2B8. Then each of the five jugs is drawn with texture +0x2BC: its quad (48 x 6) is placed at the
// spot's x (+0x1C) - 3, moved 114 to the right unless Global33830CHas198 is set, and the y from 0x69FE10, damped
// (DampPair_1B22E8), then turned by its two angles (+0x2D8 and +0x368, 0x1C bytes apart per jug; degrees, times
// pi/180) around 46 below its top (RotateQuad_1B3490). Unless the puzzle is solved (+0x294) the pour mark is drawn
// with texture +0x2C0 at (587, 46). Every quad uses sprite 0x69FDE8, is scaled by 1 / view+0x80 and is sent with
// CallHook730FF8_4; last a present marker +0x260 is drawn (DrawMarker_1B6E38(marker, view)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001cb918 {
PS2X_DECOMP(0x1CB918, DrawPourMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x200);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x1B0}, {22, 0x170}, {20, 0x190}, {21, 0x180}, {23, 0x160}, {16, 0x1D0}, {17, 0x1C0}, {19, 0x1A0}, {30, 0x150}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x140u)), &ctx->r[31], 8);
    static const struct { int reg; uint32_t at; } fsaves[] = {{22, 0x1F0}, {23, 0x1F8}, {21, 0x1E8}, {20, 0x1E0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    setReg(ctx, 18, menu);
    setReg(ctx, 22, view);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u, place = sp + 0x110u;
    const uint32_t sprite = 0x69FDE8u, spots = 0x69FDF0u, layer = 0x730FC8u;
    const auto memset0 = [&](uint32_t at, uint32_t n) {
        setReg(ctx, 4, at);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, n);
        callAt(0x3124F4u); // memset(at, 0, n)
    };
    const auto submit = [&](uint32_t texAt) {
        setReg(ctx, 4, g.ld32(texAt));
        callAt(0x1B4010u); // Submit_1B4010(texture)
    };
    const auto send = [&]() {
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    };

    setReg(ctx, 23, 0x6A0000u);
    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[1] = 1.0f;
    setReg(ctx, 20, quad);
    ctx->f[0] = g.ldf(view + 0x80u);
    const float scale = div_s(1.0f, ctx->f[0]);
    ctx->f[22] = scale;
    setReg(ctx, 21, place);
    setReg(ctx, 2, g.ld32(menu + 0x28Cu));
    if (g.ld32(menu + 0x28Cu) != 0)
    {
        ctx->f[21] = 0.0f;
        setReg(ctx, 19, quad);
        setReg(ctx, 30, layer);
        ctx->f[20] = 1.0f;
        for (uint32_t i = 0; i < 5; ++i)
        {
            const uint32_t spot = spots + 0x24u * i;
            setReg(ctx, 17, i);
            setReg(ctx, 16, spot);
            setReg(ctx, 2, g.ld32(menu + 0x288u));
            if (i == g.ld32(menu + 0x288u))
            {
                submit(menu + 0x2B8u);
                memset0(quad, 0x100u);
                ctx->f[16] = g.ldf(layer + 0x18u);
                ctx->f[12] = g.ldf(spot);
                ctx->f[13] = g.ldf(spot + 4u);
                ctx->f[14] = g.ldf(spot + 8u);
                ctx->f[15] = g.ldf(spot + 0xCu);
                ctx->f[17] = scale;
                ctx->f[18] = 0.0f;
                ctx->f[19] = 0.0f;
                g.stf(sp, 1.0f);
                g.stf(sp + 8u, 1.0f);
                setReg(ctx, 4, quad);
                setReg(ctx, 5, sprite);
                setReg(ctx, 6, 1u);
                callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
                send();
            }
            setReg(ctx, 2, i + 1 < 5 ? 1u : 0u);
        }
    }

    setReg(ctx, 2, 0x6A0000u);
    ctx->f[21] = 0.0f;
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[23] = 1.0f;
    setReg(ctx, 17, spots);
    setReg(ctx, 30, menu + 0x2D8u);
    setReg(ctx, 19, menu + 0x368u);
    for (uint32_t j = 0; j < 5; ++j)
    {
        setReg(ctx, 16, j);
        submit(menu + 0x2BCu);
        memset0(quad, 0x100u);
        memset0(place, 8u);
        const uint32_t off = mult(j, 0x24u);
        setReg(ctx, 1, 0x40400000u);
        ctx->f[2] = 3.0f;
        setReg(ctx, 4, 0x69FE10u);
        setReg(ctx, 2, spots + off);
        setReg(ctx, 3, off + 0x69FE10u);
        ctx->f[0] = g.ldf(spots + off + 0x1Cu);
        ctx->f[1] = g.ldf(off + 0x69FE10u);
        float x = sub_s(ctx->f[0], 3.0f);
        ctx->f[20] = x;
        g.stf(place + 4u, ctx->f[1]);
        g.stf(place, x);
        const uint32_t has198 = callAt(0x1B22E8u); // Global33830CHas198
        if (has198 != 0)
            ctx->f[0] = add_s(ctx->f[20], ctx->f[21]);
        else
        {
            setReg(ctx, 1, 0x42E40000u);
            ctx->f[0] = add_s(ctx->f[20], 114.0f);
        }
        g.stf(place, ctx->f[0]);
        const uint64_t xy = g.ldu64(place);
        setReg64(ctx, 5, xy);
        g.stu64(sp + 0x130u, xy);
        setReg(ctx, 1, 0x42380000u);
        ctx->f[20] = 46.0f;
        const uint64_t lo = g.ld32(sp + 0x130u), hi = g.ld32(sp + 0x134u);
        setReg64(ctx, 2, lo);
        setReg64(ctx, 4, hi << 32 | lo);
        callAt(0x1B37C0u); // DampPair_1B22E8(x, y)
        const uint64_t pair = reg64(ctx, 2);
        setReg(ctx, 1, 0x42400000u);
        ctx->f[15] = 48.0f;
        setReg64(ctx, 3, pair & 0xFFFFFFFFu);
        setReg64(ctx, 2, pair >> 32);
        g.st32(sp + 0x120u, static_cast<uint32_t>(pair));
        setReg(ctx, 4, quad);
        g.st32(sp + 0x124u, static_cast<uint32_t>(pair >> 32));
        ctx->f[17] = scale;
        g.stu64(place, g.ldu64(sp + 0x120u));
        ctx->f[18] = 0.0f;
        setReg(ctx, 1, 0x40C00000u);
        ctx->f[14] = 6.0f;
        ctx->f[12] = g.ldf(place);
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[19] = 0.0f;
        ctx->f[13] = g.ldf(place + 4u);
        setReg(ctx, 6, 0u);
        g.stf(sp, 1.0f);
        setReg(ctx, 5, sprite);
        g.stf(sp + 8u, 1.0f);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 0)
        const uint32_t row = mult(j, 0x1Cu);
        setReg(ctx, 1, 0x3C8EFA35u);
        ctx->f[1] = fbits(0x3C8EFA35u); // pi / 180
        ctx->f[14] = add_s(g.ldf(quad + 4u), 46.0f);
        setReg(ctx, 4, quad);
        ctx->f[13] = 0.0f;
        setReg(ctx, 5, 1u);
        setReg(ctx, 16, j + 1);
        setReg(ctx, 3, menu + 0x368u + row);
        setReg(ctx, 2, menu + 0x2D8u + row);
        ctx->f[0] = g.ldf(menu + 0x368u + row);
        ctx->f[12] = mul_s(add_s(g.ldf(menu + 0x2D8u + row), ctx->f[0]), ctx->f[1]);
        callAt(0x1B3490u); // RotateQuad_1B3490(quad, 1)
        send();
        setReg(ctx, 2, j + 1 < 5 ? 1u : 0u);
    }

    setReg(ctx, 2, g.ld32(menu + 0x294u));
    if (g.ld32(menu + 0x294u) == 0)
    {
        submit(menu + 0x2C0u);
        setReg(ctx, 6, 0x100u);
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 0u);
        callAt(0x3124F4u); // memset(quad, 0, 0x100)
        setReg(ctx, 6, 0x730000u);
        ctx->f[0] = 1.0f;
        setReg(ctx, 2, layer);
        ctx->f[14] = 141.0f;
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[18] = 0.0f;
        setReg(ctx, 1, 0x4412C000u);
        ctx->f[12] = 587.0f;
        setReg(ctx, 5, sprite);
        setReg(ctx, 4, quad);
        g.stf(sp + 8u, 1.0f);
        ctx->f[13] = ctx->f[20];
        ctx->f[17] = scale;
        g.stf(sp, 1.0f);
        ctx->f[15] = 141.0f;
        ctx->f[19] = 0.0f;
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
        send();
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
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x140u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001cb918

// ===== 0x1CBCA0 ScrollPourMenu_1CBCA0 (was 001cbca0_ScrollPourMenu_1CBCA0.cpp) =====
// 0x1CBCA0 ScrollPourMenu(menu, step, amount f12): input step of the pouring puzzle menu. It only reacts while the
// puzzle is open (+0x26C) and not solved (+0x268). After UseSlot_1AE9B0:
// - step 0x15 with nothing held (+0x28C == 0): each of the five spots (0x24-byte entries at 0x69FE00: x, y, reach)
//   is damped (DampPair_1B22E8) and, when the range +0x260 is within its reach (V2dLength24EAD0), it becomes the held
//   spot (+0x28C = 1, +0x288 = index) and the part +0x264 is told (method +0x50 with 0). Later spots win.
// - step 0x1F with a spot held: it is let go (+0x28C = 0, part told 1) and poured (PourWater_1CBED8). When nothing
//   pours it bumps the spot (Bump_1CC080) and sets +0x270. When all five are full (AllFive100) the part is told 5 and
//   the puzzle is solved (+0x2A8 = 0, +0x2A4 = 1, +0x268 = 1), otherwise the part is told 2.
// Then a present range is scrolled (Scroll_1B6F20(range, step, amount)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001cbca0 {
PS2X_DECOMP(0x1CBCA0, ScrollPourMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xB0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x90}, {20, 0x50}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {21, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xA0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 20, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t spots = 0x69FE00u;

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
        setReg(ctx, 2, g.ld32(menu + 0x268u));
        if (g.ld32(menu + 0x268u) != 0)
            return;
        setReg(ctx, 2, g.ld32(menu + 0x26Cu));
        if (g.ld32(menu + 0x26Cu) == 0)
            return;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        setReg(ctx, 2, 0x1Fu);
        if (step == 0x15u)
        {
            setReg(ctx, 2, g.ld32(menu + 0x28Cu));
            if (g.ld32(menu + 0x28Cu) != 0)
            {
                setReg(ctx, 2, 0x1Fu);
                return;
            }
            setReg(ctx, 21, 1u);
            for (uint32_t i = 0; i < 5; ++i)
            {
                const uint32_t spot = spots + 0x24u * i;
                setReg(ctx, 18, i);
                setReg(ctx, 19, spot);
                setReg(ctx, 17, spot + 8u);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 8u);
                callAt(0x3124F4u); // memset(delta, 0, 8)
                g.stu64(sp + 0x20u, g.ldu64(spot));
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
                ctx->f[1] = g.ldf(spot + 8u);
                setReg(ctx, 5, 0u);
                if (lt_s(ctx->f[0], ctx->f[1]))
                {
                    g.st32(menu + 0x28Cu, 1u);
                    g.st32(menu + 0x288u, i);
                    tellPart(0u);
                }
                setReg(ctx, 2, i + 1 < 5 ? 1u : 0u);
            }
            setReg(ctx, 18, 5u);
            setReg(ctx, 19, spots + 0xB4u);
            setReg(ctx, 17, spots + 0xBCu);
            return;
        }
        if (step != 0x1Fu)
            return;
        setReg(ctx, 2, g.ld32(menu + 0x28Cu));
        setReg(ctx, 5, 1u);
        if (g.ld32(menu + 0x28Cu) == 0)
            return;
        g.st32(menu + 0x28Cu, 0u);
        tellPart(1u);
        setReg(ctx, 5, g.ld32(menu + 0x288u));
        setReg(ctx, 4, menu);
        if (callAt(0x1CBED8u) == 0) // PourWater_1CBED8(menu, spot)
        {
            setReg(ctx, 5, g.ld32(menu + 0x288u));
            setReg(ctx, 4, menu);
            callAt(0x1CC080u); // Bump_1CC080(menu, spot)
            setReg(ctx, 2, 1u);
            g.st32(menu + 0x270u, 1u);
            return;
        }
        setReg(ctx, 4, menu);
        const uint32_t full = callAt(0x1CC770u); // AllFive100(menu)
        setReg(ctx, 5, 5u);
        if (full == 0)
        {
            tellPart(2u);
            return;
        }
        tellPart(5u);
        setReg(ctx, 2, 1u);
        g.st32(menu + 0x2A8u, 0u);
        g.st32(menu + 0x2A4u, 1u);
        g.st32(menu + 0x268u, 1u);
    };
    body();

    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xA0u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_001cbca0

// ===== 0x1CBED8 PourWater_1CBED8 (was 001cbed8_PourWater_1CBED8.cpp) =====
// 0x1CBED8 PourWater_1CBED8(puzzle, i): when 0x1CC710(puzzle, i, 50) allows it, glass i (+0x274 words) gets 50
// (0x1CC198(puzzle, i, 50, 0)). Glasses 1-3 then need both neighbours to take 25 (0x1CC710(.., 25)) and give
// each 25; glass 0 needs glass 1, glass 4 glass 3. Returns 0 when a check fails, else 1.
#include "ps2x_decomp.h"
namespace fn_001cbed8 {
PS2X_DECOMP(0x1CBED8, PourWater_1CBED8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t puzzle = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t glasses = puzzle + 0x274u;
    if (call(rdram, ctx, runtime, 0x1CC710u, {puzzle, i, 0x32u}) == 0)
    {
        setReg(ctx, 3, i << 2);
        ret(ctx, 0);
        return;
    }
    auto add = [&](uint32_t k, uint32_t amount)
    {
        g.st32(glasses + k * 4u, g.ld32(glasses + k * 4u) + amount);
    };
    add(i, 0x32u);
    call(rdram, ctx, runtime, 0x1CC198u, {puzzle, i, 0x32u, 0});
    if (i - 1u < 3u)
    {
        if (call(rdram, ctx, runtime, 0x1CC710u, {puzzle, i - 1u, 0x19u}) == 0 ||
            call(rdram, ctx, runtime, 0x1CC710u, {puzzle, i + 1u, 0x19u}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        add(i - 1u, 0x19u);
        add(i + 1u, 0x19u);
        setReg(ctx, 8, glasses + (i - 1u) * 4u);
        setReg(ctx, 9, glasses + (i + 1u) * 4u);
        call(rdram, ctx, runtime, 0x1CC198u, {puzzle, i - 1u, 0x19u, 0});
        call(rdram, ctx, runtime, 0x1CC198u, {puzzle, i + 1u, 0x19u, 0});
        ret(ctx, 1);
        return;
    }
    if (i != 0 && i != 4u)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t next = i == 0 ? 1u : 3u;
    if (call(rdram, ctx, runtime, 0x1CC710u, {puzzle, next, 0x19u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    add(next, 0x19u);
    call(rdram, ctx, runtime, 0x1CC198u, {puzzle, next, 0x19u, 0});
    ret(ctx, 1);
}
} // namespace fn_001cbed8

// ===== 0x1CC080 Bump_1CC080 (was 001cc080_Bump_1CC080.cpp) =====
// 0x1CC080 Bump_1CC080(obj, i): counter i of the five at obj+0x274 gains 20 (0x1CC198(obj, i, 20, 0)); its neighbours
// gain 10 each (0x1CC198(obj, j, 10, 0)): both for i = 1-3, only counter 1 for i = 0 and only counter 3 for i = 4.
#include "ps2x_decomp.h"
namespace fn_001cc080 {
PS2X_DECOMP(0x1CC080, Bump_1CC080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint64_t i64 = reg64(ctx, 5);
    const uint32_t counters = obj + 0x274u;
    auto bump = [&](uint32_t k, uint32_t by)
    {
        g.st32(counters + (k << 2), g.ld32(counters + (k << 2)) + by);
    };
    bump(i, 20u);
    setReg64(ctx, 5, i64); // passed on whole
    setReg(ctx, 6, 20u);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x1CC198u, {obj});
    if (i - 1u < 3u)
    {
        bump(i - 1u, 10u);
        bump(i + 1u, 10u);
        setReg(ctx, 8, counters + ((i + 1u) << 2));
        call(rdram, ctx, runtime, 0x1CC198u, {obj, i - 1u, 10u, 0});
        call(rdram, ctx, runtime, 0x1CC198u, {obj, i + 1u, 10u, 0});
    }
    else if (i64 == 0)
    {
        bump(1u, 10u);
        call(rdram, ctx, runtime, 0x1CC198u, {obj, 1, 10u, 0});
    }
    else
    {
        setReg(ctx, 2, 4);
        if (i64 == 4)
        {
            bump(3u, 10u);
            call(rdram, ctx, runtime, 0x1CC198u, {obj, 3, 10u, 0});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001cc080

// ===== 0x1CC198 SetLampLevel_1CC198 (was 001cc198_SetLampLevel_1CC198.cpp) =====
// 0x1CC198 SetLampLevel_1CC198(obj, i, level, useStored): sets lamp i (0x1C-byte entries at +0x2C4): +0x2C4 = 0,
// +0x2DC = 1, scale +0x2CC = level% * 1.2 (the stored level at +0x274 + i*4 when useStored), +0x2C8 = 1 / scale,
// and the angles: with useStored, +0x2D0 = +0x2D8 = stored% * 272 - 136 and +0x2D4 = -136; otherwise +0x2D0 =
// +0x2D8 = (stored - level)% * 272 - 136 and +0x2D4 = stored% * 272 - 136. Returns the entry address.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001cc198 {
PS2X_DECOMP(0x1CC198, SetLampLevel_1CC198, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1), level = arg(ctx, 2), useStored = arg(ctx, 3);
    const uint32_t lamp = obj + i * 0x1Cu;
    const int32_t stored = static_cast<int32_t>(g.ld32(obj + 0x274u + i * 4u));
    auto percentOf = [](int32_t v) { return FPU_DIV_S(static_cast<float>(v), 100.0f); };
    g.st32(lamp + 0x2C4u, 0);
    g.st32(lamp + 0x2DCu, 1);
    const float scale = FPU_MUL_S(percentOf(useStored ? stored : static_cast<int32_t>(level)), 1.2f);
    g.stf(lamp + 0x2CCu, scale);
    g.stf(lamp + 0x2C8u, FPU_DIV_S(1.0f, g.ldf(lamp + 0x2CCu)));
    float angle;
    if (useStored)
    {
        angle = FPU_SUB_S(FPU_MUL_S(percentOf(stored), 272.0f), 136.0f);
        g.stf(lamp + 0x2D0u, angle);
        g.stf(lamp + 0x2D8u, angle);
        angle = -136.0f;
    }
    else
    {
        angle = FPU_SUB_S(FPU_MUL_S(percentOf(stored - static_cast<int32_t>(level)), 272.0f), 136.0f);
        g.stf(lamp + 0x2D0u, angle);
        g.stf(lamp + 0x2D8u, angle);
        angle = FPU_SUB_S(FPU_MUL_S(percentOf(static_cast<int32_t>(g.ld32(obj + 0x274u + i * 4u))), 272.0f), 136.0f);
    }
    g.stf(lamp + 0x2D4u, angle);
    ctx->f[0] = angle;
    ret(ctx, lamp);
}
} // namespace fn_001cc198

// ===== 0x1CC360 Dtor69FCD8 (was 001cc360_Dtor69FCD8.cpp) =====
// 0x1CC360 Dtor69FCD8(obj, flags): destructor: obj+0x258 = 0x69FCD8 (its table); if obj+0x260 is set, 0x1B6D68(it, 3)
// and it is cleared; the buffers at obj+0x2AC, +0x2B0 and +0x2B4 are each freed with 0x2022E0 and cleared when set;
// then 0x1AEEA0(obj, flags) (the base class).
#include "ps2x_decomp.h"
namespace fn_001cc360 {
PS2X_DECOMP(0x1CC360, Dtor69FCD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x69FCD8u);
    g.st32(obj + 0x258u, 0x69FCD8u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    if (part != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {part, 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t off : {0x2ACu, 0x2B0u, 0x2B4u})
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
} // namespace fn_001cc360

// ===== 0x1CC400 Vcall264AndSet44SlotsHide290 (was 001cc400_Vcall264AndSet44SlotsHide290.cpp) =====
// 0x1CC400 Vcall264AndSet44SlotsHide290(obj): obj+0x20 = 0. With h = the word at obj+0x264: calls the virtual function
// in the slot at +0x40 (if obj+0x268 is set) or +0x48 (if not) of h's table (word at h+0x34): {s16 this-adjust,
// function}, as fn(h + adjust, h). Then in the object at obj+0x44 (read again for each store) the words at
// +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 = 1. If obj+0x290 is set it is cleared and 0x174FF0(h word at obj+0x264).
#include "ps2x_decomp.h"
namespace fn_001cc400 {
PS2X_DECOMP(0x1CC400, Vcall264AndSet44SlotsHide290, ps2x_decomp::Calls)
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
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    const uint32_t shown = g.ld32(obj + 0x290u);
    if (shown == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, g.ld32(obj + 0x264u));
    setReg(ctx, 5, 8); // the loop's counter and stored 1 are still in a1 / a2
    setReg(ctx, 6, 1);
    g.st32(obj + 0x290u, 0);
    call(rdram, ctx, runtime, 0x174FF0u);
    retVoid(ctx);
}
} // namespace fn_001cc400

// ===== 0x1CC4B8 SetField264_1CC4B8 (was 001cc4b8_SetField264_1CC4B8.cpp) =====
// 0x1CC4B8 SetField264_1CC4B8(obj, value): obj->+0x264 = value (a menu vtable setter).
#include "ps2x_decomp.h"
namespace fn_001cc4b8 {
PS2X_DECOMP(0x1CC4B8, SetField264_1CC4B8, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001cc4b8
