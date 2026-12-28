// Hand-written game functions 0x154DF8 to 0x15C818 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x154DF8 UpdateFadingPanel_154DF8
//   0x154FD0 HandleMessage_154FD0
//   0x155240 FindCurrentInList48
//   0x155300 LinkNeighbors_155300
//   0x155420 ShiftStatusSlots_155420
//   0x1555B8 RefillStatusSlot_1555B8
//   0x155830 ReadRecords_155830
//   0x155960 DrawStatusIconRow_155960
//   0x155ED8 DrawStatusIcon_155ED8
//   0x1561F8 StaticInit_1561F8
//   0x156388 New154530_156388
//   0x1563D0 Reset_1563D0
//   0x1564A8 StartFadeF0
//   0x156510 StopAndSet_156510
//   0x156578 Toggle_156578
//   0x1565D8 ResetList48_1565D8
//   0x156658 AddIcon_156658
//   0x156790 SetVtable6929E0
//   0x1567A8 Destroy_1567A8
//   0x1567D8 StaticConstructors_1567D8
//   0x1567F8 StaticDestructors_1567F8
//   0x156818 ReadRecords_156818
//   0x156A08 FileStatics_156A08
//   0x156A80 New156AC8_156A80
//   0x156AC8 Construct_156AC8
//   0x156C40 Destruct_156C40
//   0x156D10 Call156D78IfA8B0
//   0x156D78 SetState338608
//   0x156DE0 DestroyStatics_156DE0
//   0x156E00 StaticDestructors_156E00
//   0x156E20 Construct_156E20
//   0x156FB0 HandleMessage_156FB0
//   0x157160 UpdateDrops_157160
//   0x157550 AddBasisSlot_157550
//   0x157820 SpawnConeParticles_157820
//   0x157FD8 NearAnyMarker
//   0x158100 AddQuad_158100
//   0x158620 FileStatics_158620
//   0x158698 CreateSingleton_158698
//   0x1586D8 Global33861C_1586D8
//   0x1586E8 Destruct_1586E8
//   0x1587D0 Call158100WithPoint735048
//   0x158808 SetGlobalFloat338618
//   0x158818 SetGlobal338614_158818
//   0x158828 InitArray_158828
//   0x1588C8 Destroy_1588C8
//   0x158930 FadeLights158930
//   0x158A70 IsNearAny_158A70
//   0x158B70 StaticConstructors_158B70
//   0x158B90 StaticDestructors_158B90
//   0x158BB0 DrawQuadBatch_158BB0
//   0x158D90 DrawQuadBatches_158D90
//   0x158F98 UnlinkAndDelete_158F98
//   0x159020 NewPool_159020
//   0x1590C0 GetField8_1590C0
//   0x1590C8 GetField4_1590C8
//   0x1590D0 Construct_1590D0
//   0x159238 BuildPoints_159238
//   0x1595D8 HandleMessage_1595D8
//   0x159858 ReadRecords_159858
//   0x159B60 UpdateClothParticles_159B60
//   0x15A3A0 FileStatics_15A3A0
//   0x15A420 New1590D0_15A420
//   0x15A468 TakeLink_15A468
//   0x15A488 Destruct_15A488
//   0x15A578 AddPair_15A578
//   0x15A6A0 SortPairsByDepth
//   0x15A778 ResetPose_15A778
//   0x15A878 LiftPointsOntoDome
//   0x15A9A8 StaticConstructors_15A9A8
//   0x15A9C8 StaticDestructors_15A9C8
//   0x15A9E8 Construct_15A9E8
//   0x15AE10 UpdateTrail_15AE10
//   0x15C300 DrawRibbonTrail_15C300
//   0x15C818 FitBoundsToTrail

// ===== 0x154DF8 UpdateFadingPanel_154DF8 (was 00154df8_UpdateFadingPanel_154DF8.cpp) =====
// 0x154DF8 UpdateFadingPanel(panel, dt f12): advances the panel's timer (+0xAC); once it reaches +0xB0 the fade
// out starts (+0xDC = 1, alpha byte +0xE7 = 0xFF, +0xE0 / +0xF0 = 0, target alpha +0xEB = 0). The three moving
// parts (+0xB4 / +0xB8 / +0xBC) step toward their goals (StepClampLerp 0x1B4078: value +0xC0.., speed +0xD0..,
// 0.75, +0xCC, the limit [0x6BF048] - 5, [0x6BF03C] - 5 and [0x6BF040] + 5) and stay active while it says so. A
// fading panel fades its colour (FadeColor_1B4198 (+0xF0, colour +0xE4, target +0xE8, +0xEC; 0.2, +0xF4)); when the
// fade is over and nothing holds it (+0xE0), +0xA8 is cleared and its two references (0x6F8880, 0x6F8918) released.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00154df8 {
PS2X_DECOMP(0x154DF8, UpdateFadingPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    g.stf(frame.at(0x50), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[31], 8);
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x40)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x30)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x20)), 8);
        ctx->f[20] = g.ldf(frame.at(0x50));
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };

    // PS2RECOMP-QUIRK: add.s / sub.s / c.le.s with host float rules
    const float timer = add_s(g.ldf(panel + 0xACu), dt);
    ctx->f[0] = timer;
    g.stf(panel + 0xACu, timer);
    if (le_s(g.ldf(panel + 0xB0u), timer) && g.ld32(panel + 0xDCu) == 0) // time's up: start fading out
    {
        g.st32(panel + 0xDCu, 1u);
        g.st8(panel + 0xE7u, 0xFFu);
        g.st32(panel + 0xE0u, 0u);
        g.st32(panel + 0xF0u, 0u);
        g.st8(panel + 0xEBu, 0u);
    }
    const struct { uint32_t active, limit; bool above; } parts[3] = {
        {0xB4u, 0x6BF048u, false}, {0xB8u, 0x6BF03Cu, false}, {0xBCu, 0x6BF040u, true}};
    for (uint32_t k = 0; k < 3; ++k)
    {
        if (g.ld32(panel + parts[k].active) == 0)
            continue;
        ctx->f[16] = g.ldf(parts[k].limit);
        ctx->f[12] = dt;
        ctx->f[13] = 0.75f;
        setReg(ctx, 4, panel + 0xC0u + k * 4u);
        ctx->f[15] = parts[k].above ? add_s(ctx->f[16], 5.0f) : sub_s(ctx->f[16], 5.0f);
        ctx->f[14] = g.ldf(panel + 0xCCu);
        setReg(ctx, 5, panel + 0xD0u + k * 4u);
        call(rdram, ctx, runtime, 0x1B4078u, {}); // StepClampLerp
        g.st32(panel + parts[k].active, reg64(ctx, 2) != 0 ? 1u : 0u);
    }
    ctx->f[12] = dt;
    if (g.ld32(panel + 0xDCu) == 0)
        return finish(0u);
    for (uint32_t k = 0; k < 4; ++k)
    {
        g.st8(sp + k, g.ld8(panel + 0xE4u + k));
        g.st8(sp + 0x10u + k, g.ld8(panel + 0xE8u + k));
    }
    ctx->f[13] = fbits(0x3E4CCCCDu); // 0.2
    setReg(ctx, 4, panel + 0xF0u);
    setReg64(ctx, 5, g.ld32(sp));
    setReg(ctx, 7, panel + 0xECu);
    setReg64(ctx, 6, g.ld32(sp + 0x10u));
    ctx->f[14] = g.ldf(panel + 0xF4u);
    call(rdram, ctx, runtime, 0x1B4198u, {}); // FadeColor_1B4198
    const uint32_t fading = reg64(ctx, 2) != 0 ? 1u : 0u;
    g.st32(panel + 0xDCu, fading);
    if (fading != 0)
        return finish(1u);
    if (const uint32_t held = g.ld32(panel + 0xE0u); held != 0)
        return finish(sext(held));
    g.st32(panel + 0xA8u, 0u);
    setReg(ctx, 4, panel + 0x38u);
    setReg(ctx, 5, 0x6F8880u);
    call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef
    setReg(ctx, 4, panel + 0x38u);
    setReg(ctx, 5, 0x6F8918u);
    call(rdram, ctx, runtime, 0x1FEC30u, {});
    finish(reg64(ctx, 2));
}
} // namespace fn_00154df8

// ===== 0x154FD0 HandleMessage_154FD0 (was 00154fd0_HandleMessage_154FD0.cpp) =====
// 0x154FD0 HandleMessage_154FD0(menu, msg): the button ids in 0x6B46D0 / 0x6B46D8 / 0x6B46E0 clear menu+0xAC and,
// while menu+0xA8 is 0, pick the menu mode from the settings object 0x338B2C (its +0x6C, or GetPartE0UnlessKind11
// (0x191330) when its +0xE4 is set, which also reads the ref 0x6B43E8): kind 2 / none clears menu+0x44, kind 3 sets it,
// then Reset_1563D0 (0x1563D0). Once +0xA8 is set they start the fade (StartFadeF0 (0x1564A8)) and, with the button
// down (*(msg+4)), step the selection: 0x6B46D0 down (StopAndSet_156510 (0x156510)(menu, 0), +0xC4 = 0, +0xB8 = 1),
// 0x6B46D8 up (StopAndSet(menu, 1), +0xC8 = 0, +0xBC = 1), the third toggles (Toggle_156578 (0x156578), +0xC0 = 0,
// +0xB4 = 1); with the button up they read the ref 0x6B43F0. The id in 0x6BF050 clears +0xDC / +0xE0 / +0xA8 and
// drops the refs 0x6F8880 / 0x6F8918; those two ids with data run func_154DF8 (0x154DF8)(menu, data) (f12 = data+4)
// or SetupDraw_1548E0 (0x1548E0)(menu, data+0xC). Returns the last callee's answer or the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00154fd0 {
PS2X_DECOMP(0x154FD0, HandleMessage_154FD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id); // a2 = the id, as the callees below see it
    const uint32_t down = 0x6B46D0u, up = 0x6B46D8u, third = 0x6B46E0u;
    const uint32_t empty = 0x701A70u;
    // reads a live ref into a {ref, answer} pair on the stack (NotifyAndRelease)
    const auto readRef = [&](uint32_t ref) {
        const uint32_t pair = frame.at(0);
        g.st32(pair, ref);
        g.st32(pair + 4, 0);
        return call(rdram, ctx, runtime, 0x1FF460u, {pair});
    };

    if (id == g.ld32(down) || id == g.ld32(up) || id == g.ld32(third))
    {
        const uint32_t pressed = g.ld32(g.ld32(msg + 4));
        const uint32_t active = g.ld32(menu + 0xA8);
        g.st32(menu + 0xAC, 0);
        if (active == 0)
        {
            const uint32_t settings = g.ld32(0x338B2Cu);
            uint32_t part;
            if (g.ld32(settings + 0xE4) == 0)
                part = g.ld32(settings + 0x6C);
            else
            {
                part = call(rdram, ctx, runtime, 0x191330u, {settings});
                const uint32_t ref = g.ld32(0x6B43E8u);
                if (ref != g.ld32(empty) && g.ld32(ref) != 0)
                    readRef(ref);
            }
            if (part == 0)
                g.st32(menu + 0x44, 0);
            else
            {
                const uint32_t kind = g.ld32(part + 0x50);
                if (kind == 2)
                    g.st32(menu + 0x44, 0);
                else if (kind == 3)
                    g.st32(menu + 0x44, 1);
            }
            return (static_cast<void>(call(rdram, ctx, runtime, 0x1563D0u, {menu})), retVoid(ctx));
        }
        call(rdram, ctx, runtime, 0x1564A8u, {menu});
        if (pressed != 0)
        {
            const uint32_t button = g.ld32(msg);
            if (button == g.ld32(down))
            {
                g.st32(menu + 0xA0, g.ld32(menu + 0xA0) - 1);
                call(rdram, ctx, runtime, 0x156510u, {menu, 0});
                g.st32(menu + 0xC4, 0);
                g.st32(menu + 0xB8, 1);
            }
            else if (button == g.ld32(up))
            {
                g.st32(menu + 0xA0, g.ld32(menu + 0xA0) + 1);
                call(rdram, ctx, runtime, 0x156510u, {menu, 1});
                g.st32(menu + 0xC8, 0);
                g.st32(menu + 0xBC, 1);
            }
            else
            {
                call(rdram, ctx, runtime, 0x156578u, {menu});
                g.st32(menu + 0xC0, 0);
                g.st32(menu + 0xB4, 1);
            }
            return ret(ctx, 1);
        }
        if (g.ld32(msg) != g.ld32(down))
            g.ld32(up); // the game reads it and drops it
        const uint32_t ref = g.ld32(0x6B43F0u);
        if (ref == g.ld32(empty))
            return ret(ctx, 0x6B0000u); // the lui left in v0
        if (g.ld32(ref) == 0)
            return ret(ctx, 0);
        return ret(ctx, readRef(ref));
    }

    if (id == g.ld32(0x6BF050u))
    {
        g.st32(menu + 0xDC, 0);
        g.st32(menu + 0xE0, 0);
        g.st32(menu + 0xA8, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {menu + 0x38, 0x6F8880u});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {menu + 0x38, 0x6F8918u})), retVoid(ctx));
    }
    const uint32_t first = g.ld32(0x6F8880u);
    if (id != first && id != g.ld32(0x6F8918u))
        return ret(ctx, 0x700000u); // the lui left in v0
    const uint32_t data = g.ld32(msg + 4);
    if (data == 0)
        return ret(ctx, 0x700000u);
    if (id != first)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1548E0u, {menu, g.ld32(data + 0xC)})), retVoid(ctx));
    ctx->f[12] = g.ldf(data + 4);
    (static_cast<void>(call(rdram, ctx, runtime, 0x154DF8u, {menu, data})), retVoid(ctx));
}
} // namespace fn_00154fd0

// ===== 0x155240 FindCurrentInList48 (was 00155240_FindCurrentInList48.cpp) =====
// 0x155240 FindCurrentInList48(obj): cur = (*0x338B2C)->+0x6C, or GetPartE0UnlessKind11 (0x191330)(*0x338B2C)
// when (*0x338B2C)->+0xE4 is set; obj->+0xA0 = 0; obj->+0x108 = 1 if cur->+0x50 == 2 and cur->+0x54 == 10, else 0;
// then walks the list (obj->+0x48)->+4 (entries {item +0, next +4}, items compared as whole 64-bit registers) for
// cur,
// counting the entries before it in obj->+0xA0; returns its entry, else the list's first entry (0 for no cur)
#include "ps2x_decomp.h"
namespace fn_00155240 {
PS2X_DECOMP(0x155240, FindCurrentInList48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t w = g.ld32(0x338B2Cu);
    uint64_t cur;
    if (g.ld32(w + 0xE4) == 0)
        cur = sext(g.ld32(w + 0x6C));
    else
    {
        call(rdram, ctx, runtime, 0x191330u, {w});
        cur = reg64(ctx, 2);
    }
    g.st32(obj + 0xA0, 0);
    if (cur == 0)
    {
        g.st32(obj + 0x108, 0);
        ret(ctx, g.ld32(g.ld32(obj + 0x48) + 4));
        return;
    }
    const uint32_t c = static_cast<uint32_t>(cur);
    g.st32(obj + 0x108, g.ld32(c + 0x50) == 2 && g.ld32(c + 0x54) == 10 ? 1u : 0u);
    for (uint32_t e = g.ld32(g.ld32(obj + 0x48) + 4); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == cur)
        {
            ret(ctx, e);
            return;
        }
        g.st32(obj + 0xA0, g.ld32(obj + 0xA0) + 1);
    }
    ret(ctx, g.ld32(g.ld32(obj + 0x48) + 4));
}
} // namespace fn_00155240

// ===== 0x155300 LinkNeighbors_155300 (was 00155300_LinkNeighbors_155300.cpp) =====
// 0x155300 LinkNeighbors_155300(obj, src): clears the five slot words +0x74..+0x84 (memset 0x3124F4) and the five
// words +0x50, +0x58, +0x60, +0x68, +0x70; when obj->+0x9C is set, fills the slots with MakeSlot_156658
// (0x156658)(obj, node, index): +0x7C from src itself (index 2), +0x78 / +0x74 from the chain through node->+8
// (indexes 1, 0) and +0x80 / +0x84 from the chain through node->+4 (indexes 3, 4). Returns the last result (0 when
// the second chain ran to its end, as the game's register is left).
#include "ps2x_decomp.h"
namespace fn_00155300 {
PS2X_DECOMP(0x155300, LinkNeighbors_155300, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x74, 0, 0x14});
    for (uint32_t k = 0; k < 5; ++k)
        g.st32(obj + 0x70 - k * 8, 0);
    setReg(ctx, 3, 0xFFFFFFFFu);
    setReg(ctx, 4, obj);
    if (g.ld32(obj + 0x9C) == 0)
        return ret(ctx, 0u);
    uint32_t last = call(rdram, ctx, runtime, 0x156658u, {obj, src, 2});
    g.st32(obj + 0x7C, last);
    // the "below" chain: node->+8, slots +0x78 then +0x74
    int32_t index = 1;
    uint32_t slot = obj + 0x78;
    for (uint32_t node = g.ld32(src + 8); node != 0 && index >= 0; node = g.ld32(node + 8), slot -= 4)
    {
        last = call(rdram, ctx, runtime, 0x156658u, {obj, node, static_cast<uint32_t>(index)});
        --index;
        g.st32(slot, last);
    }
    // the "above" chain: node->+4, slots +0x80 then +0x84
    index = 3;
    slot = obj + 0x80;
    for (uint32_t node = g.ld32(src + 4); node != 0; slot += 4)
    {
        last = call(rdram, ctx, runtime, 0x156658u, {obj, node, static_cast<uint32_t>(index)});
        ++index;
        g.st32(slot, last);
        node = g.ld32(node + 4);
        if (node != 0 && index >= 5)
        {
            last = 0; // the slti result
            break;
        }
    }
    ret(ctx, last);
}
} // namespace fn_00155300

// ===== 0x155420 ShiftStatusSlots_155420 (was 00155420_ShiftStatusSlots_155420.cpp) =====
// 0x155420 ShiftStatusSlots(row, left): moves the five slots of a status row (words at +0x74, floats at +0x88)
// one place. First the slot that falls off is cleared in the table at +0x50 (8 bytes an entry): going left (left
// != 0) the one of slot 0 when +0xA0 >= 3; going right the one of slot 4 when +0x9C - +0xA0 >= 4. Going right slot 0
// is filled by 0x1555B8 (row, 0, 1, the slots, the old words - 4, the old floats - 4) and the others take the old
// ones before them; going left the others take the old ones after them and slot 4 is filled by 0x1555B8 (row,
// left, 5, ...). Leaves v0 = 0 and f0 as the game does.
#include "ps2x_decomp.h"
namespace fn_00155420 {
PS2X_DECOMP(0x155420, ShiftStatusSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t row = arg(ctx, 0);
    const uint64_t left = reg64(ctx, 5);
    const Frame frame(ctx, 0xC0);
    const uint32_t sp = frame.at(0);
    const int saves[8][2] = {{17, 0xA0}, {21, 0x60}, {16, 0xB0}, {18, 0x90}, {19, 0x80}, {20, 0x70}, {22, 0x50}, {31, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const uint32_t words = row + 0x74u, floats = row + 0x88u, oldWords = sp, oldFloats = sp + 0x20u;
    for (uint32_t k = 0; k < 20; k += 4)
        g.st32(oldWords + k, g.ld32(words + k));
    for (uint32_t k = 0; k < 20; k += 4)
        g.st32(oldFloats + k, g.ld32(floats + k));

    if (left != 0)
    {
        if (!(static_cast<int32_t>(g.ld32(row + 0xA0u)) < 3))
            g.st32(row + (g.ld32(row + 0x74u) << 3) + 0x50u, 0u);
    }
    else if (!(static_cast<int32_t>(g.ld32(row + 0x9Cu) - g.ld32(row + 0xA0u)) < 4))
        g.st32(row + (g.ld32(row + 0x84u) << 3) + 0x50u, 0u);

    for (uint32_t i = 0; i < 5; ++i)
    {
        const bool fill = left != 0 ? i == 4 : i == 0;
        const uint32_t from = left != 0 ? i + 1u : i - 1u; // the old slot this one takes
        if (fill)
        {
            setReg64(ctx, 4, sext(row));
            setReg64(ctx, 5, left);
            setReg(ctx, 6, left != 0 ? 5u : 1u);
            setReg(ctx, 7, words + i * 4u);
            setReg(ctx, 8, oldWords + from * 4u);
            setReg(ctx, 9, oldFloats + from * 4u);
            call(rdram, ctx, runtime, 0x1555B8u, {});
            g.st32(words + i * 4u, static_cast<uint32_t>(reg64(ctx, 2)));
            continue;
        }
        const uint32_t w = g.ld32(oldWords + from * 4u);
        ctx->f[0] = g.ldf(oldFloats + from * 4u);
        g.st32(words + i * 4u, w);
        g.stf(floats + i * 4u, ctx->f[0]);
    }

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, 0u);
}
} // namespace fn_00155420

// ===== 0x1555B8 RefillStatusSlot_1555B8 (was 001555b8_RefillStatusSlot_1555B8.cpp) =====
// 0x1555B8 RefillStatusSlot(row, forward): after ShiftStatusSlots (0x155420) moves the status row along, fills the
// slot that came free at the end: forward, the item two after the current one (FindCurrentInList48 0x155240; nodes
// {item, next +4, prev +8}) goes to slot 4, else the one two before it to slot 0. Its icon is looked up by name
// ("%s" 0x692938 into a 0x80-byte buffer, FindResource 0x1B44D0) and kept in the first free entry of the five
// {icon +0x4C, used +0x50} pairs (entry -1, the words at +0x44 / +0x48, when none is free, as the game does). Unless
// +0x44 is set, the slot's gauge (+0x88 + 4 slot) becomes 100 for kind (+0x54) 10, else +0x58 / +0x60 * 100.
// Returns the entry used, or 0 when there is no such item.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001555b8 {
PS2X_DECOMP(0x1555B8, RefillStatusSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t row = arg(ctx, 0);
    const bool forward = reg64(ctx, 5) != 0;
    const Frame frame(ctx, 0x110);
    const uint32_t name = frame.at(0);
    const int saves[8][2] = {{17, 0xE0}, {18, 0xD0}, {16, 0xF0}, {19, 0xC0}, {20, 0xB0}, {21, 0xA0}, {22, 0x90}, {31, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x100), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0x100));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };

    // the item of a node into a slot; returns the entry used
    const auto fill = [&](uint32_t node, uint32_t slot) {
        const uint32_t item = g.ld32(node);
        int32_t entry = -1;
        if (g.ld32(row + 0x50u) == 0)
            entry = 0;
        else
            for (int32_t k = 1; k < 5; ++k)
                if (g.ld32(row + 0x50u + static_cast<uint32_t>(k) * 8u) == 0)
                {
                    entry = k;
                    break;
                }
        setReg(ctx, 4, name);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x80u);
        callAt(0x3124F4u); // memset
        setReg(ctx, 5, 0x692938u);
        setReg(ctx, 4, name);
        setReg(ctx, 6, item);
        callAt(0x313F10u); // sprintf
        setReg(ctx, 4, name);
        const uint32_t icon = callAt(0x1B44D0u); // FindResource_1B44D0
        const uint32_t at = static_cast<uint32_t>(entry) * 8u;
        g.st32(row + 0x4Cu + at, icon);
        g.st32(row + 0x50u + at, 1u);
        if (g.ld32(row + 0x44u) != 0)
            return static_cast<uint32_t>(entry);
        const uint32_t gauge = row + 0x88u + slot * 4u;
        if (g.ld32(item + 0x54u) == 10u)
            g.stf(gauge, 100.0f);
        else
        {
            // PS2RECOMP-QUIRK: cvt.s.w / div.s / mul.s with host float rules
            ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(item + 0x60u)));
            ctx->f[0] = mul_s(div_s(cvtsw(static_cast<int32_t>(g.ld32(item + 0x58u))), ctx->f[1]), 100.0f);
            g.stf(gauge, ctx->f[0]);
        }
        return static_cast<uint32_t>(entry);
    };

    if (forward) // the item two after the current one, into slot 4
    {
        const uint32_t current = callAt(0x155240u); // FindCurrentInList48
        uint32_t node = g.ld32(current + 4u);
        if (node == 0)
            return finish(0u);
        ctx->f[20] = 100.0f;
        node = g.ld32(node + 4u);
        if (node == 0)
            return finish(0u);
        return finish(fill(node, 4u));
    }
    setReg(ctx, 4, row);
    const uint32_t current = callAt(0x155240u);
    if (current == 0)
        return finish(0u);
    ctx->f[20] = 100.0f;
    uint32_t node = g.ld32(current + 8u);
    if (node == 0)
        return finish(0u);
    node = g.ld32(node + 8u);
    if (node == 0)
        return finish(0u);
    finish(fill(node, 0u));
}
} // namespace fn_001555b8

// ===== 0x155830 ReadRecords_155830 (was 00155830_ReadRecords_155830.cpp) =====
// 0x155830 ReadRecords_155830(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF058)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x692940): types 0 / 1 / 3 / 4 look the data name up (func_1B44D0 0x1B44D0) into obj+0xF8 /
// +0xFC / +0x100 / +0x104 and count a use (+0x54) on what was found; type 2 copies the float to obj+0xB0. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
namespace fn_00155830 {
PS2X_DECOMP(0x155830, ReadRecords_155830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF058u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        constexpr uint32_t kField[5] = {0xF8u, 0xFCu, 0, 0x100u, 0x104u};
        if (type == 2)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0xB0, ctx->f[0]);
        }
        else if (type < 5)
        {
            const uint32_t found = call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(reader) + 8});
            g.st32(obj + kField[type], found);
            if (found != 0)
                g.st32(found + 0x54, g.ld32(found + 0x54) + 1);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00155830

// ===== 0x155960 DrawStatusIconRow_155960 (was 00155960_DrawStatusIconRow_155960.cpp) =====
// 0x155960 DrawStatusIconRow(ui, slots, icons, sizes, visible, node, count*, withText, alpha (stack), 3 more stack
// words, f12): draws the row of up to five item icons around the current one with DrawStatusIcon (0x155ED8).
// slots[i] picks the icon (icons is 8 bytes an entry, the first word pointing at the icon), sizes[i] the size (f13).
// visible == 0 draws nothing. With *count == 1 only the middle icon (slot 2) is drawn, else up to two items before
// it (node->prev chain at +8, slots 1, 0) and two after it (node->next at +4, slots 3, 4), then the middle one,
// twice, as the game does. With withText == 1 each drawn slot also gets its item's count (item+0x64, "%d" from
// 0x692958) or, for 999999, the string of hash 0x692968 ("%s" 0x692960), in the current font
// ([[0x339168]+0x144], GetCurrent702D34) at the slot's spot from the table at 0x692A08 plus (3, -5) + its +0xC,
// size 7 (8 for the middle one), colour white at alpha.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00155960 {
PS2X_DECOMP(0x155960, DrawStatusIconRow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t ui = reg64(ctx, 4), withText = reg64(ctx, 11);
    const uint32_t slots = arg(ctx, 1), icons = arg(ctx, 2), sizes = arg(ctx, 3), node = arg(ctx, 5);
    const uint32_t countAt = arg(ctx, 6);
    const uint32_t entrySp = static_cast<uint32_t>(reg64(ctx, 29));
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x170);
    const auto F = [&](uint32_t off) { return frame.at(off); };
    const int saves[11][2] = {{22, 0xF0}, {23, 0xE0}, {30, 0xD0}, {16, 0x150}, {17, 0x140}, {18, 0x130},
                              {19, 0x120}, {20, 0x110}, {21, 0x100}, {31, 0xC0}, {0, 0}};
    for (int k = 0; k < 10; ++k)
        std::memcpy(mem(rdram, F(static_cast<uint32_t>(saves[k][1]))), &ctx->r[saves[k][0]],
                    saves[k][0] == 31 ? 8 : 16);
    g.stf(F(0x160), ctx->f[20]);
    const auto finish = [&]() {
        for (int k = 0; k < 10; ++k)
            std::memcpy(&ctx->r[saves[k][0]], mem(rdram, F(static_cast<uint32_t>(saves[k][1]))),
                        saves[k][0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(F(0x160));
        retVoid(ctx);
    };
    const uint32_t alpha = g.ld8(entrySp);
    g.st32(F(0xB0), slots);
    g.st32(F(0xB4), sizes);
    g.st32(F(0xBC), node);
    g.st32(F(0xB8), alpha);
    setReg(ctx, 2, alpha);
    if (reg64(ctx, 8) == 0) // not visible
        return finish();

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
    };
    reload();
    constexpr uint32_t kDrawIcon = 0x155ED8u, kMemset = 0x3124F4u, kSprintf = 0x314E00u, kHashName = 0x1F3648u;
    constexpr uint32_t kDrawText = 0x2172B0u, kSpots = 0x692A08u, kNone = 999999u;
    const auto memset0 = [&](uint32_t at, uint32_t n) {
        a0 = sext(at);
        a1 = 0;
        a2 = n;
        callAt(kMemset);
    };
    // one icon: slot picks the icon and size; the stack words go in t1-t3 for the middle icon, else 0
    const auto drawIcon = [&](uint32_t slot, uint32_t at, uint32_t flag, bool middle) {
        g.st32(F(0), flag); // the ninth argument
        a0 = ui;
        a2 = slot;
        a3 = alpha;
        t0 = withText;
        ctx->f[12] = scale;
        ctx->f[13] = g.ldf(sizes + at * 4u);
        t1 = middle ? sext(g.ld32(entrySp + 8u)) : 0;
        t2 = middle ? sext(g.ld32(entrySp + 0x10u)) : 0;
        t3 = middle ? sext(g.ld32(entrySp + 0x18u)) : 0;
        a1 = sext(g.ld32(g.ld32(icons + g.ld32(slots + at * 4u) * 8u)));
        callAt(kDrawIcon);
    };
    const auto currentFont = [&]() {
        a1 = sext(g.ld32(0x339168u));
        a0 = sext(g.ld32(static_cast<uint32_t>(a1) + 0x144u));
        callAt(0x216EA0u); // GetCurrent702D34
        return reg64(ctx, 2);
    };
    // the count text of one item into text: "%d", or the string of a hash for 999999
    const auto formatCount = [&](uint32_t text, uint32_t value, bool none) {
        if (!none)
        {
            a2 = sext(value);
            a1 = 0x692958u;
            a0 = sext(text);
            callAt(kSprintf);
        }
        else
        {
            a0 = 0x692968u;
            a1 = 0;
            callAt(kHashName);
            a1 = 0x692960u;
            a2 = reg64(ctx, 2);
            a0 = sext(text);
            callAt(kSprintf);
        }
    };
    // the text at a slot's spot {x, y, -, h}: (x + 3, y + h - 5)
    const auto drawText = [&](uint64_t font, uint32_t text, uint32_t pos, uint32_t colour, uint32_t spot,
                              float size) {
        memset0(pos, 8u);
        // PS2RECOMP-QUIRK: add.s / sub.s with host float rules
        const float y = sub_s(add_s(g.ldf(spot + 4u), g.ldf(spot + 0xCu)), 5.0f);
        g.stf(pos, add_s(g.ldf(spot), 3.0f));
        g.stf(pos + 4u, y);
        ctx->f[0] = y;
        ctx->f[12] = size;
        a0 = font;
        a1 = sext(text);
        a2 = sext(pos);
        a3 = sext(colour);
        callAt(kDrawText);
    };

    if (g.ld32(countAt) == 1) // only the middle icon
    {
        drawIcon(2u, 2u, 1u, true);
        if (withText != 1)
            return finish();
        const uint32_t value = g.ld32(g.ld32(node) + 0x64u);
        const uint64_t font = currentFont();
        const uint32_t colour = F(0x10), text = F(0x20), pos = F(0x40);
        memset0(colour, 4u);
        g.st8(colour + 2u, 0xFFu);
        g.st8(colour, 0xFFu);
        g.st8(colour + 1u, 0xFFu);
        g.st8(colour + 3u, static_cast<uint8_t>(alpha));
        memset0(text, 0x14u);
        formatCount(text, value, g.ld32(g.ld32(node) + 0x60u) == kNone);
        drawText(font, text, pos, colour, kSpots + 0x20u, 8.0f);
        return finish();
    }

    const uint32_t shown = F(0x10), values = F(0x50); // per slot: drawn, and the item's count
    memset0(shown, 0x14u);
    memset0(values, 0x14u);
    int32_t slot = 1;
    for (uint32_t n = g.ld32(node + 8u); n != 0 && slot >= 0; n = g.ld32(n + 8u), --slot) // items before
    {
        g.st32(shown + static_cast<uint32_t>(slot) * 4u, 1u);
        g.st32(values + static_cast<uint32_t>(slot) * 4u, g.ld32(g.ld32(n) + 0x64u));
        drawIcon(static_cast<uint32_t>(slot), static_cast<uint32_t>(slot), 0u, false);
    }
    slot = 3;
    for (uint32_t n = g.ld32(node + 4u); n != 0 && slot < 5; n = g.ld32(n + 4u), ++slot) // items after
    {
        g.st32(shown + static_cast<uint32_t>(slot) * 4u, 1u);
        g.st32(values + static_cast<uint32_t>(slot) * 4u, g.ld32(g.ld32(n) + 0x64u));
        drawIcon(static_cast<uint32_t>(slot), static_cast<uint32_t>(slot), 0u, false);
    }
    drawIcon(2u, 2u, 1u, true);
    g.st32(shown + 8u, 1u);
    g.st32(values + 8u, g.ld32(g.ld32(node) + 0x64u));
    drawIcon(2u, 2u, 1u, true); // the middle one again
    if (withText != 1)
        return finish();

    const uint32_t colour = F(0x70), text = F(0x80), pos = F(0xA0);
    memset0(colour, 4u);
    g.st8(colour + 2u, 0xFFu);
    g.st8(colour + 3u, static_cast<uint8_t>(alpha));
    g.st8(colour, 0xFFu);
    g.st8(colour + 1u, 0xFFu);
    const uint64_t font = currentFont();
    for (uint32_t i = 0; i < 5; ++i)
    {
        if (g.ld32(shown + i * 4u) == 0)
            continue;
        memset0(text, 0x14u);
        formatCount(text, g.ld32(values + i * 4u), g.ld32(values + i * 4u) == kNone);
        drawText(font, text, pos, colour, kSpots + i * 16u, i == 2 ? 8.0f : 7.0f);
    }
    setReg(ctx, 2, 0u); // the loop's last slti
    finish();
}
} // namespace fn_00155960

// ===== 0x155ED8 DrawStatusIcon_155ED8 (was 00155ed8_DrawStatusIcon_155ED8.cpp) =====
// 0x155ED8 DrawStatusIcon_155ED8(unused, texture, icon, alpha, fill, full, hurt, poisoned, show; f12 = tex scale,
// f13 = health): draws icon `icon` of the rect table 0x692A08 (x, y, w, h; 16 bytes each) twice with func_1B38A8
// (0x1B38A8) and CallHook730FF8_4 (0x1B3FE0): untextured (render state 1 = 0, hook 0x730FE8) in a dark colour (alpha
// 0x8B over the stack's leftover bytes), then with the texture in white at `alpha`. When the ninth (stack) argument
// is set and `fill` is 0, it adds the health overlay: colour by state (poisoned: 0xEC / 0xD1 / 0x1B; health >= 80:
// 0x1D / 0xCC / 0; >= 30: 0xB7 / 0x75 / 0x28; else 0xA6 / 0x35 / 0x35), Submit_1B4010 (0x1B4010)(poisoned ? hurt :
// full, full), and the rect at 0x6BF028. Returns the last hook's answer.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00155ed8 {
PS2X_DECOMP(0x155ED8, DrawStatusIcon_155ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t texture = arg(ctx, 1);
    const uint32_t icon = arg(ctx, 2);
    const uint32_t alpha = arg(ctx, 3) & 0xFF;
    const uint32_t fill = arg(ctx, 4), full = arg(ctx, 5), hurt = arg(ctx, 6), poisoned = arg(ctx, 7);
    const uint32_t show = g.ld32(reg(ctx, 29)); // the ninth argument, on the caller's stack
    const float texScale = ctx->f[12], health = ctx->f[13];
    const Frame frame(ctx, 0x210);
    const uint32_t setState = 0x730FE8u;
    const uint32_t quad = frame.at(0x10), dark = frame.at(0x110), light = frame.at(0x120), tint = frame.at(0x130);
    const float one = fbits(0x3F800000u);

    // draws a rect (x, y, w, h at rect) from the quad block in a colour
    const auto draw = [&](float x, float y, float w, float h, uint32_t colour) {
        g.stf(frame.at(0), one);
        g.stf(frame.at(8), one);
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = w;
        ctx->f[15] = h;
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = texScale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0});
        return call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
    };
    const uint32_t rect = 0x692A08u + (icon << 4);
    const auto drawIcon = [&](uint32_t colour) {
        return draw(g.ldf(rect), g.ldf(rect + 4), g.ldf(rect + 8), g.ldf(rect + 0xC), colour);
    };

    call(rdram, ctx, runtime, 0x3124F4u, {quad, 0, 0x100}); // memset
    call(rdram, ctx, runtime, g.ld32(setState), {1, 0});
    call(rdram, ctx, runtime, 0x3124F4u, {dark, 0, 4});
    g.st8(dark + 3, 0x8B);
    drawIcon(dark);
    call(rdram, ctx, runtime, 0x3124F4u, {light, 0, 4});
    g.st8(light + 2, 0xFF);
    g.st8(light, 0xFF);
    g.st8(light + 1, 0xFF);
    g.st8(light + 3, uint8_t(alpha));
    call(rdram, ctx, runtime, g.ld32(setState), {1, texture});
    const uint32_t answer = drawIcon(light);
    if (show == 0 || fill != 0)
        return ret(ctx, answer);

    // the health overlay
    g.st32(tint, g.ld32(light));
    uint8_t r, gr, b;
    // PS2RECOMP-QUIRK: c.le.s / c.lt.s go through the recompiler's FPU compares.
    if (poisoned != 0)
        r = 0xEC, gr = 0xD1, b = 0x1B;
    else if (le_s(fbits(0x42A00000u), health)) // 80 <= health
        r = 0x1D, gr = 0xCC, b = 0;
    else if (lt_s(health, fbits(0x42A00000u)) && le_s(fbits(0x41F00000u), health)) // 30 <= health < 80
        r = 0xB7, gr = 0x75, b = 0x28;
    else
        r = 0xA6, gr = 0x35, b = 0x35;
    g.st8(tint, r);
    g.st8(tint + 1, gr);
    g.st8(tint + 2, b);
    call(rdram, ctx, runtime, 0x1B4010u, {poisoned == 0 ? full : hurt, full});
    const uint32_t bar = 0x6BF028u;
    ret(ctx, draw(g.ldf(bar), g.ldf(bar + 4), g.ldf(bar + 8), g.ldf(bar + 0xC), tint));
}
} // namespace fn_00155ed8

// ===== 0x1561F8 StaticInit_1561F8 (was 001561f8_StaticInit_1561F8.cpp) =====
// 0x1561F8 StaticInit_1561F8(init, key): the static-object helper for key 0xFFFF (any other key: v0 = 0xFFFF).
// With init set it clears the 0x10-byte block 0x6BF028, fills the layout box 0x6BF028..0x6BF048 from the template
// 0x692A08 (halves, offsets of 4.5 / 6.5 / 9 / 13 / 5 / 33 / 43, the size 12), clears the ref 0x6BF050 (ClearRef
// (0x1FEF98)), keeps InternString (0x1FC9A8)(0x6929F8) in 0x6BF058 and builds the table 0x6BF060
// (NewNodeAndInsert (0x1FE1A8)(table, 0x6929F8, 0x156388, 0x10C)); with init 0 it tears the table down
// (func_1FD730 (0x1FD730)(table, 2)) and destroys the ref (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001561f8 {
PS2X_DECOMP(0x1561F8, StaticInit_1561F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    constexpr uint32_t kBox = 0x6BF028u, kRef = 0x6BF050u, kTable = 0x6BF060u, kName = 0x6929F8u;
    if (reg64(ctx, 4) == 0)
    {
        call(rdram, ctx, runtime, 0x1FD730u, {kTable, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {kRef, 2});
        return retVoid(ctx);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {kBox, 0, 0x10});
    constexpr uint32_t t = 0x692A08u; // the layout template
    const float halfW = sub_s(mul_s(g.ldf(t + 0x28), 0.5f), 4.5f);
    const float halfH = sub_s(mul_s(g.ldf(t + 0xC), 0.5f), 6.5f);
    const float right = add_s(add_s(g.ldf(t + 0x40), g.ldf(t + 0x48)), 9.0f);
    const float left = sub_s(sub_s(g.ldf(t), 9.0f), 5.0f);
    const float top = sub_s(sub_s(g.ldf(t + 0x24), 13.0f), 5.0f);
    const float y = add_s(g.ldf(t + 4), halfH);
    const float x = add_s(g.ldf(t + 0x20), halfW);
    const float x2 = add_s(g.ldf(t + 0x20), 43.0f);
    const float y2 = add_s(g.ldf(t + 0x24), 33.0f);
    g.stf(kBox + 0xC, 12.0f);
    g.stf(0x6BF038u, y);
    g.stf(0x6BF040u, right);
    g.stf(0x6BF03Cu, left);
    g.stf(0x6BF044u, x);
    g.stf(kBox, x2);
    g.stf(0x6BF048u, top);
    g.stf(kBox + 4, y2);
    g.stf(kBox + 8, 12.0f);
    call(rdram, ctx, runtime, 0x1FEF98u, {kRef});
    g.st32(0x6BF058u, call(rdram, ctx, runtime, 0x1FC9A8u, {kName}));
    call(rdram, ctx, runtime, 0x1FE1A8u, {kTable, kName, 0x156388u, 0x10C});
    retVoid(ctx);
}
} // namespace fn_001561f8

// ===== 0x156388 New154530_156388 (was 00156388_New154530_156388.cpp) =====
// 0x156388 New154530_156388(owner): allocates 0x10C bytes (func_2023C0 (0x2023C0)(0x10C, 2)),
// constructs it with func_154530 (0x154530)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00156388 {
PS2X_DECOMP(0x156388, New154530_156388, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x10C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x154530u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00156388

// ===== 0x1563D0 Reset_1563D0 (was 001563d0_Reset_1563D0.cpp) =====
// 0x1563D0 Reset_1563D0(obj): +0xA8 = 1; obj's list +0x38 joins 0x6F8880 (priority 0x8000) and 0x6F8918 (0) through
// Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, list, 0, priority); ResetList48_1565D8 (0x1565D8)(obj); the three
// default floats at 0x6BF03C, 0x6BF040 and 0x6BF048 go to +0xD4, +0xD8 and +0xD0; the 12 bytes at +0xB4 and at +0xC0
// are zeroed (memset (0x3124F4)); +0xDC = +0xE0 = 1, byte +0xEB = 0xFF, +0xF0 = +0x108 = 0, bytes +0xE7 = +0xEF = 0.
#include "ps2x_decomp.h"
namespace fn_001563d0 {
PS2X_DECOMP(0x1563D0, Reset_1563D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    g.st32(obj + 0xA8, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8918u, 0, 0});
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x1565D8u);
    g.st32(obj + 0xD4, g.ld32(0x6BF03Cu));
    g.st32(obj + 0xD0, g.ld32(0x6BF048u));
    g.st32(obj + 0xD8, g.ld32(0x6BF040u));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xB4, 0, 0xC});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xC0, 0, 0xC});
    g.st32(obj + 0xE0, 1);
    g.st32(obj + 0xDC, 1);
    g.st8(obj + 0xEB, 0xFF);
    g.st32(obj + 0x108, 0);
    g.st32(obj + 0xF0, 0);
    g.st8(obj + 0xEF, 0);
    g.st8(obj + 0xE7, 0);
    retVoid(ctx);
}
} // namespace fn_001563d0

// ===== 0x1564A8 StartFadeF0 (was 001564a8_StartFadeF0.cpp) =====
// 0x1564A8 StartFadeF0(obj): when obj+0xDC is set and +0xE0 is not: byte +0xEB = 0xFF, +0xE0 = +0xDC = 1, byte +0xE7
// = 0, and the float +0xF0 = (1 - +0xF0 / 0.2) * 0.2 (f0). Returns 0xFF, else +0xDC / +0xE0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001564a8 {
PS2X_DECOMP(0x1564A8, StartFadeF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = g.ld32(obj + 0xDC);
    if (on == 0)
        return ret(ctx, 0);
    const uint32_t started = g.ld32(obj + 0xE0);
    if (started != 0)
        return ret(ctx, started);
    ctx->f[1] = g.ldf(obj + 0xF0);
    ctx->f[2] = asFloat(0x3E4CCCCDu); // 0.2
    ctx->f[0] = 1.0f;
    ctx->f[1] = FPU_DIV_S(ctx->f[1], ctx->f[2]);
    g.st8(obj + 0xEB, 0xFF);
    g.st32(obj + 0xE0, 1);
    g.st32(obj + 0xDC, 1);
    g.st8(obj + 0xE7, 0);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[2]);
    g.stf(obj + 0xF0, ctx->f[0]);
    ret(ctx, 0xFF);
}
} // namespace fn_001564a8

// ===== 0x156510 StopAndSet_156510 (was 00156510_StopAndSet_156510.cpp) =====
// 0x156510 StopAndSet_156510(obj, x): stops the sound handle at 0x6B43E8, then returns func_155420
// (0x155420)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00156510 {
PS2X_DECOMP(0x156510, StopAndSet_156510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t handle = g.ld32(0x6B43E8u);
    setReg(ctx, 2, g.ld32(0x701A70u));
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
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x155420u);
    retVoid(ctx);
}
} // namespace fn_00156510

// ===== 0x156578 Toggle_156578 (was 00156578_Toggle_156578.cpp) =====
// 0x156578 Toggle_156578(obj): stops the sound handle at 0x6B43E8, flips obj->+0x44 (0 <-> 1), then
// func_1565D8 (0x1565D8)(obj)
#include "ps2x_decomp.h"
namespace fn_00156578 {
PS2X_DECOMP(0x156578, Toggle_156578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t handle = g.ld32(0x6B43E8u);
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
    g.st32(obj + 0x44, g.ld32(obj + 0x44) == 0 ? 1u : 0u);
    call(rdram, ctx, runtime, 0x1565D8u, {obj});
    retVoid(ctx);
}
} // namespace fn_00156578

// ===== 0x1565D8 ResetList48_1565D8 (was 001565d8_ResetList48_1565D8.cpp) =====
// 0x1565D8 ResetList48_1565D8(obj): clears 0x14 bytes at +0x88 (memset (0x3124F4)); picks the list obj->+0x48 by
// obj->+0x44 (0: the word 0x338B2C + 0x3C, 1: + 0x4C, else it stays); +0x9C = the list's first word; then
// func_155300 (0x155300)(obj, FindCurrentInList48 (0x155240)(obj))
#include "ps2x_decomp.h"
namespace fn_001565d8 {
PS2X_DECOMP(0x1565D8, ResetList48_1565D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x88, 0, 0x14});
    const uint32_t kind = g.ld32(obj + 0x44);
    const uint32_t base = g.ld32(0x338B2Cu);
    if (kind == 0)
        g.st32(obj + 0x48, base + 0x3C);
    else if (kind == 1)
        g.st32(obj + 0x48, base + 0x4C);
    const uint32_t list = g.ld32(obj + 0x48);
    g.st32(obj + 0x9C, g.ld32(list));
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x155240u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x155300u);
    retVoid(ctx);
}
} // namespace fn_001565d8

// ===== 0x156658 AddIcon_156658 (was 00156658_AddIcon_156658.cpp) =====
// 0x156658 AddIcon_156658(obj, src, index): takes the first free icon slot (8 bytes at +0x4C: {icon, used +4}; slot 0
// when +0x50 is clear, else the first free of 1-4, else -1, which writes over +0x44 / +0x48 as the game does), looks up
// the icon "icon_%s" with src->+0's name (memset 0x3124F4, sprintf 0x313F10, func_1B44D0 0x1B44D0) into it and marks it
// used. With obj->+0x44 clear also sets the percentage +0x88 + 4 * index: 100 for a src of kind 10 (+0x54), else
// src->+0x58 / src->+0x60 * 100. Returns the slot.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00156658 {
PS2X_DECOMP(0x156658, AddIcon_156658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), index = arg(ctx, 2);
    const uint32_t src = g.ld32(arg(ctx, 1));
    const Frame frame(ctx, 0xF0);
    const uint32_t used = obj + 0x50;
    int32_t slot = -1;
    if (g.ld32(used) == 0)
        slot = 0;
    else
    {
        for (int32_t i = 1; i < 5; ++i)
        {
            if (g.ld32(used + i * 8) == 0)
            {
                slot = i;
                break;
            }
        }
    }
    const uint32_t name = frame.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80});
    call(rdram, ctx, runtime, 0x313F10u, {name, 0x692938u, src}); // "icon_%s"
    const uint32_t icon = call(rdram, ctx, runtime, 0x1B44D0u, {name});
    const uint32_t at = static_cast<uint32_t>(slot) * 8;
    g.st32(obj + at + 0x4C, icon);
    g.st32(used + at, 1);
    setReg(ctx, 4, obj + at);
    setReg(ctx, 5, 1);
    setReg(ctx, 3, used + at);
    if (g.ld32(obj + 0x44) != 0)
        return ret(ctx, static_cast<uint32_t>(slot));
    const uint32_t field = obj + index * 4 + 0x88;
    float percent;
    if (static_cast<int32_t>(g.ld32(src + 0x54)) == 10)
        percent = 100.0f;
    else
    {
        ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(src + 0x60)));
        ctx->f[2] = 100.0f;
        percent = mul_s(div_s(cvtsw(static_cast<int32_t>(g.ld32(src + 0x58))), ctx->f[1]), 100.0f);
    }
    ctx->f[0] = percent;
    g.stf(field, percent);
    ret(ctx, static_cast<uint32_t>(slot));
}
} // namespace fn_00156658

// ===== 0x156790 SetVtable6929E0 (was 00156790_SetVtable6929E0.cpp) =====
// 0x156790 SetVtable6929E0(obj): obj+0 = 0x6929E0 (its vtable); returns obj.
#include "ps2x_decomp.h"
namespace fn_00156790 {
PS2X_DECOMP(0x156790, SetVtable6929E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0x6929E0u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00156790

// ===== 0x1567A8 Destroy_1567A8 (was 001567a8_Destroy_1567A8.cpp) =====
// 0x1567A8 Destroy_1567A8(obj, flags): a deleting destructor: obj->+0x0 (its vtable) = 0x6929E0, then
// func_2022E0 (0x2022E0)(obj, 1) (frees it) when bit 0 of flags is set; returns 0x6929E0 when not
#include "ps2x_decomp.h"
namespace fn_001567a8 {
PS2X_DECOMP(0x1567A8, Destroy_1567A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0x6929E0u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1);
    g.st32(arg(ctx, 0) + 0x0, 0x6929E0u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001567a8

// ===== 0x1567D8 StaticConstructors_1567D8 (was 001567d8_StaticConstructors_1567D8.cpp) =====
// 0x1567D8 StaticConstructors_1567D8(): runs the static constructors of one source file: func_1561F8 (0x1561F8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001567d8 {
PS2X_DECOMP(0x1567D8, StaticConstructors_1567D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1561F8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001567d8

// ===== 0x1567F8 StaticDestructors_1567F8 (was 001567f8_StaticDestructors_1567F8.cpp) =====
// 0x1567F8 StaticDestructors_1567F8(): runs the static destructors of one source file: func_1561F8 (0x1561F8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001567f8 {
PS2X_DECOMP(0x1567F8, StaticDestructors_1567F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1561F8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001567f8

// ===== 0x156818 ReadRecords_156818 (was 00156818_ReadRecords_156818.cpp) =====
// 0x156818 ReadRecords_156818(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF068)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x692A60): types 0-12 and 16 / 17 copy the data float to obj+0x54 / +0x58 / +0x5C / +0x60
// / +0x64 / +0x88 / +0x8C / +0x90 / +0x94 / +0x78 / +0x7C / +0x80 / +0x84 and +0x98 / +0x9C, type 13 calls
// SetState338608 (0x156D78)("data word set"), types 14 / 15 assign the refs obj+0xA8 / +0xB0 (AssignRef1FECD8
// (0x1FF3D0)(obj+0x38, ref, data, 0)). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00156818 {
PS2X_DECOMP(0x156818, ReadRecords_156818, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    // the float field per type (0 = not a float record)
    static const uint32_t kFloat[18] = {0x54, 0x58, 0x5C, 0x60, 0x64, 0x88, 0x8C, 0x90, 0x94,
                                        0x78, 0x7C, 0x80, 0x84, 0,    0,    0,    0x98, 0x9C};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF068u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 13)
            call(rdram, ctx, runtime, 0x156D78u, {g.ld32(record + 8) != 0 ? 1u : 0u});
        else if (type == 14 || type == 15)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (type == 14 ? 0xA8u : 0xB0u), record + 8, 0});
        else if (type < 18)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloat[type], ctx->f[0]);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00156818

// ===== 0x156A08 FileStatics_156A08 (was 00156a08_FileStatics_156A08.cpp) =====
// 0x156A08 FileStatics_156A08(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF068 = func_1FC9A8 (0x1FC9A8)(0x692B10) and the
// pool
// at 0x6BF070 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x692B10, New156AC8_156A80 (0x156A80), 0xB8));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00156a08 {
PS2X_DECOMP(0x156A08, FileStatics_156A08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF068u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x692B10u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF070u, 0x692B10u, 0x156A80u, 0xB8});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF070u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00156a08

// ===== 0x156A80 New156AC8_156A80 (was 00156a80_New156AC8_156A80.cpp) =====
// 0x156A80 New156AC8_156A80(owner): allocates 0xB8 bytes (func_2023C0 (0x2023C0)(0xB8, 2)),
// constructs it with func_156AC8 (0x156AC8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00156a80 {
PS2X_DECOMP(0x156A80, New156AC8_156A80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xB8, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x156AC8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00156a80

// ===== 0x156AC8 Construct_156AC8 (was 00156ac8_Construct_156AC8.cpp) =====
// 0x156AC8 Construct_156AC8(obj): Construct_13C168 (0x13C168)(obj), ReturnArg0_1E4928 (0x1E4928)(obj+0x44), the
// vtables +0x3C / +0x34 = 0x692AA8 / 0x692AC8, ClearRef (0x1FEF98) on the refs obj+0xA8 / +0xB0, the tuning floats
// +0x54..+0x9C, clears the state words, makes obj the current one (0x338608) and SetWord (0x1FEFE0)(ref, 0) on both
// refs. v0 = obj.
#include "ps2x_decomp.h"
namespace fn_00156ac8 {
PS2X_DECOMP(0x156AC8, Construct_156AC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t refA = obj + 0xA8, refB = obj + 0xB0;
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 0x44});
    g.st32(obj + 0x3C, 0x692AA8u);
    g.st32(obj + 0x34, 0x692AC8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {refA});
    call(rdram, ctx, runtime, 0x1FEF98u, {refB});
    // the float registers the game loads the constants into (they are still there at the next call)
    struct Tuning { uint32_t off; int reg; uint32_t bits; };
    constexpr Tuning kTuning[] = {
        {0x54, 13, 0x3F79999Au}, {0x5C, 12, 0x3E99999Au}, {0x60, 11, 0x3DCCCCCDu}, {0x64, 0, 0xBDCCCCCDu},
        {0x78, 1, 0x3FC00000u},  {0x7C, 2, 0x40000000u},  {0x80, 3, 0x40200000u},  {0x84, 4, 0x40400000u},
        {0x88, 5, 0xBCF5C28Fu},  {0x8C, 6, 0x3CA3D70Au},  {0x90, 7, 0xBC23D70Au},  {0x94, 8, 0x3CF5C28Fu},
        {0x98, 9, 0x3F800000u},  {0x9C, 10, 0x3F000000u},
    };
    for (const Tuning &t : kTuning)
    {
        g.st32(obj + t.off, t.bits);
        std::memcpy(&ctx->f[t.reg], &t.bits, 4);
    }
    for (uint32_t off : {0x4Cu, 0x50u, 0x58u, 0x68u, 0x6Cu, 0x70u, 0x74u})
        g.st32(obj + off, 0);
    g.st32(0x338608u, obj);
    call(rdram, ctx, runtime, 0x1FEFE0u, {refA, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {refB, 0});
    ret(ctx, obj);
}
} // namespace fn_00156ac8

// ===== 0x156C40 Destruct_156C40 (was 00156c40_Destruct_156C40.cpp) =====
// 0x156C40 Destruct_156C40(obj, flags): puts back the vtables 0x692AC8 (+0x34) and 0x692AA8 (+0x3C), clears the
// global 0x338608 if it points at obj, releases the links +0xA8 and +0xB0 from the list +0x38 (ReleaseRef (0x1FEC30),
// func_1FEB08 (0x1FEB08)), destroys them (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2), +0xB0 first) and the member +0x44
// (DeletingDtor_1E4930 (0x1E4930)(member, 0)), and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00156c40 {
PS2X_DECOMP(0x156C40, Destruct_156C40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    g.st32(obj + 0x34, 0x692AC8u);
    g.st32(obj + 0x3C, 0x692AA8u);
    if (sext(g.ld32(0x338608u)) == objWhole)
        g.st32(0x338608u, 0);
    const uint32_t links = obj + 0x38, first = obj + 0xA8, second = obj + 0xB0;
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    call(rdram, ctx, runtime, 0x1E4930u, {obj + 0x44, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00156c40

// ===== 0x156D10 Call156D78IfA8B0 (was 00156d10_Call156D78IfA8B0.cpp) =====
// 0x156D10 Call156D78IfA8B0(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; then
// 0x156D78(1) when *p == obj->+0xA8; then when *p == obj->+0xB0 returns 0x156D78(0), else returns *p
// (a1 for both calls: as the call before left it)
#include "ps2x_decomp.h"
namespace fn_00156d10 {
PS2X_DECOMP(0x156D10, Call156D78IfA8B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    uint32_t cur = g.ld32(p);
    if (cur == g.ld32(obj + 0xA8))
    {
        call(rdram, ctx, runtime, 0x156D78u, {1});
        cur = g.ld32(p);
    }
    if (cur != g.ld32(obj + 0xB0))
    {
        ret(ctx, cur);
        return;
    }
    call(rdram, ctx, runtime, 0x156D78u, {0});
    retVoid(ctx);
}
} // namespace fn_00156d10

// ===== 0x156D78 SetState338608 (was 00156d78_SetState338608.cpp) =====
// 0x156D78 SetState338608(on): for the object at 0x338608 (returns 0x340000 if none): on (whole register) and +0x4C
// clear: +0x4C = 1, +0xA0 = +0xA4 = +0x50 = 0; on = 0 and +0x4C set: +0x50 = 1. Returns 1, or 0 when on = 0 and +0x4C
// is clear.
#include "ps2x_decomp.h"
namespace fn_00156d78 {
PS2X_DECOMP(0x156D78, SetState338608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = g.ld32(0x338608u);
    if (o == 0)
        return ret(ctx, 0x340000u);
    const uint32_t active = g.ld32(o + 0x4C);
    if (reg64(ctx, 4) != 0)
    {
        if (active == 0)
        {
            g.st32(o + 0xA4, 0);
            g.st32(o + 0x4C, 1);
            g.st32(o + 0x50, 0);
            g.st32(o + 0xA0, 0);
        }
        return ret(ctx, 1);
    }
    if (active == 0)
        return ret(ctx, 0);
    if (g.ld32(o + 0x50) == 0)
        g.st32(o + 0x50, 1);
    ret(ctx, 1);
}
} // namespace fn_00156d78

// ===== 0x156DE0 DestroyStatics_156DE0 (was 00156de0_DestroyStatics_156DE0.cpp) =====
// 0x156DE0 DestroyStatics_156DE0(): the file's static destructor (called from the .dtors list): FileStatics_156A08(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_00156de0 {
PS2X_DECOMP(0x156DE0, DestroyStatics_156DE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x156A08u, {}); // FileStatics_156A08(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_00156de0

// ===== 0x156E00 StaticDestructors_156E00 (was 00156e00_StaticDestructors_156E00.cpp) =====
// 0x156E00 StaticDestructors_156E00(): runs the static destructors of one source file: func_156A08 (0x156A08)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00156e00 {
PS2X_DECOMP(0x156E00, StaticDestructors_156E00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x156A08u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00156e00

// ===== 0x156E20 Construct_156E20 (was 00156e20_Construct_156E20.cpp) =====
// 0x156E20 Construct_156E20(obj): sets the vtable obj+4 = 0x692C30 and obj+0 = 1, resets the sixteen 0x70-byte
// entries at obj+0x30 and the four 0x50-byte entries at obj+0x710 (two cleared words, then an identity matrix with the
// 0x20003 flags), clears +8 / +0xC / +0x850, sets up the static refs 0x6B46A0 / 0x6B46A8 (func_1FE690 (0x1FE690)
// (ref, 0x692C08 / 0x692C18, 0)) and registers them with obj (Call1FECD8IfNot701A70 (0x1FF260)(obj, ref, 0,
// 0x8000)). v0 = obj.
#include "ps2x_decomp.h"
namespace fn_00156e20 {
PS2X_DECOMP(0x156E20, Construct_156E20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    g.st32(obj + 4, 0x692C30u);
    g.st32(obj, 1);
    auto resetEntry = [&](uint32_t m) { // m = the entry's matrix; the two words before it are cleared too
        g.st32(m - 0x10, 0);
        g.st32(m - 0xC, 0);
        g.stf(m + 0x28, 1.0f);
        const uint32_t flags = g.ld32(m + 0xC);
        g.stf(m + 0x14, 1.0f);
        g.stf(m, 1.0f);
        g.st32(m + 0xC, flags | 0x20003u);
        for (uint32_t off : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.st32(m + off, 0);
    };
    for (uint32_t i = 0; i < 16; ++i)
        resetEntry(obj + 0x40 + i * 0x70);
    for (uint32_t i = 0; i < 4; ++i)
        resetEntry(obj + 0x720 + i * 0x50);
    ctx->f[0] = 1.0f;
    g.st32(obj + 0xC, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0x850, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46A0u, 0x692C08u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46A8u, 0x692C18u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6B46A0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6B46A8u, 0, 0x8000});
    ret(ctx, obj);
}
} // namespace fn_00156e20

// ===== 0x156FB0 HandleMessage_156FB0 (was 00156fb0_HandleMessage_156FB0.cpp) =====
// 0x156FB0 HandleMessage_156FB0(obj, msg): by the message id:
// - 0x6F8880's with data: fades both light sets obj+8 / +0xC that exist (FadeLights158930 (0x158930)(set) with the
//   data's time +8 in f12), then func_157160 (0x157160)(obj) with it.
// - 0x6B46A0's: builds the light sets from the resources 0x33860C / 0x338610 (FindResource_1B44D0 (0x1B44D0)):
//   InitArray_158828 (0x158828)(func_202160 (0x202160)(12), resource count +0, 0x20) or 0 into obj+8 / +0xC, then
//   takes the ref 0x6F8880 into obj (Call1FECD8IfNot701A70 (0x1FF260)(obj, 0x6F8880, 0, 0x8000)).
// - 0x6B46A8's: releases obj's 0x6F8880 ref (ReleaseRef (0x1FEC30)), destroys the light sets (Destroy_1588C8
//   (0x1588C8)(set, 3), then 0), calls ReleaseField4_15D170 (0x15D170) on each of the four slots obj+0x710 (0x50
//   bytes) with +4 set and clears +0x850.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00156fb0 {
PS2X_DECOMP(0x156FB0, HandleMessage_156FB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t tick = g.ld32(0x6F8880u);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    setReg(ctx, 7, 0x6F8880u);
    if (id == tick)
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, tick);
        for (const uint32_t off : {8u, 0xCu})
        {
            const uint32_t set = g.ld32(obj + off);
            if (set != 0)
            {
                ctx->f[12] = g.ldf(data + 8);
                call(rdram, ctx, runtime, 0x158930u, {set});
            }
        }
        ctx->f[12] = g.ldf(data + 8);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x157160u, {obj})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B46A0u))
    {
        const uint32_t first = call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x33860Cu)});
        const uint32_t second = call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x338610u)});
        uint32_t lights = 0;
        if (first != 0)
        {
            const uint32_t block = call(rdram, ctx, runtime, 0x202160u, {12});
            lights = call(rdram, ctx, runtime, 0x158828u, {block, g.ld32(first), 0x20});
        }
        g.st32(obj + 8, lights);
        lights = 0;
        if (second != 0)
        {
            const uint32_t block = call(rdram, ctx, runtime, 0x202160u, {12});
            lights = call(rdram, ctx, runtime, 0x158828u, {block, g.ld32(second), 0x20});
        }
        g.st32(obj + 0xC, lights);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8880u, 0, 0x8000})), retVoid(ctx));
    }
    if (id != g.ld32(0x6B46A8u))
        return ret(ctx, 0x6B0000u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8880u});
    for (const uint32_t off : {8u, 0xCu})
    {
        const uint32_t set = g.ld32(obj + off);
        if (set != 0)
        {
            call(rdram, ctx, runtime, 0x1588C8u, {set, 3});
            g.st32(obj + off, 0);
        }
    }
    uint32_t result = 0;
    for (uint32_t slot = obj + 0x710, k = 0; k < 4; ++k, slot += 0x50)
    {
        result = g.ld32(slot + 4);
        if (result != 0)
            result = call(rdram, ctx, runtime, 0x15D170u, {slot});
    }
    g.st32(obj + 0x850, 0);
    ret(ctx, result);
}
} // namespace fn_00156fb0

// ===== 0x157160 UpdateDrops_157160 (was 00157160_UpdateDrops_157160.cpp) =====
// 0x157160 UpdateDrops_157160(drops; f12 = time): moves each of the 16 drops (0x70 bytes from +0x10, live when
// +0x24 is set): gravity 9.81 on the velocity (+0x10), the position (+0) moved by velocity * time and kept at +0x60,
// its matrix (+0x30) marked changed (ClearFlags20003 0x24B650), then a ray from the old to the new position against
// the field (Call218558OnItem 0x17BB18 on 0x33870C->+0xC). A hit on ground facing up (normal . (0, 1, 0) above
// 0.7) leaves a splash: a matrix at the hit point with the flat velocity direction as its forward axis (Dot3 0x1190B0,
// sqrt), the side and up axes from cross products with the normal, given to func_158100 (0x158100)(drops->+8, matrix;
// f12 = f13 = a random size between 0x735050 and 0x735054, f14 = 1) when drops->+8 is set. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00157160 {
PS2X_DECOMP(0x157160, UpdateDrops_157160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t drops = arg(ctx, 0);
    const float time = ctx->f[12];
    const Frame frame(ctx, 0x130);
    const uint32_t old = frame.at(0), a = frame.at(0x10), b = frame.at(0x20), hit = frame.at(0x30), normal = frame.at(0x40);
    const uint32_t forward = frame.at(0x60), side = frame.at(0x70), matrix = frame.at(0x80);
    const float smallest = g.ldf(0x735050u), largest = g.ldf(0x735054u);
    const float one = fbits(0x3F800000u);
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    const auto mult = [ctx](uint32_t x, uint32_t y) {
        const int64_t product = int64_t(int32_t(x)) * int32_t(y);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };

    for (uint32_t k = 0; k < 16; ++k)
    {
        const uint32_t drop = drops + mult(k, 0x70) + 0x10;
        if (g.ld32(drop + 0x24) == 0)
            continue;
        const uint32_t velocity = drop + 0x10;
        // PS2RECOMP-QUIRK: mul.s / sub.s / add.s / div.s / sqrt.s / cvt.s.w / c.lt.s go through the recompiler's
        // FPU helpers.
        const float fall = mul_s(time, fbits(0x411CF5C3u)); // 9.81
        copy3(old, drop);
        g.stf(drop + 0x14, sub_s(g.ldf(drop + 0x14), fall));
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(b + 4 * c, mul_s(g.ldf(velocity + 4 * c), time));
        copy3(a, b);
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(drop + 4 * c, add_s(g.ldf(drop + 4 * c), g.ldf(a + 4 * c)));
        copy3(drop + 0x60, drop);
        call(rdram, ctx, runtime, 0x24B650u, {drop + 0x30}); // ClearFlags20003

        // the ray from the old position to the new one
        const uint32_t field = g.ld32(g.ld32(0x33870Cu) + 0xC);
        copy3(a, old);
        copy3(b, drop);
        if (call(rdram, ctx, runtime, 0x17BB18u, {field, a, b, hit}) == 0)
            continue;
        g.st32(a, 0);
        g.stf(a + 4, one);
        g.st32(a + 8, 0);
        copy3(b, normal);
        const float facing = add_s(add_s(mul_s(g.ldf(a), g.ldf(b)), mul_s(g.ldf(a + 4), g.ldf(b + 4))),
                                   mul_s(g.ldf(a + 8), g.ldf(b + 8)));
        ctx->f[0] = g.ldf(b + 8);
        if (!lt_s(fbits(0x3F333333u), facing)) // 0.7
            continue;

        // the splash's matrix
        copy3(a, hit);
        copy3(b, normal);
        copy3(forward, velocity);
        g.st32(forward + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {forward, forward}); // Dot3
        const float length = sqrt_s(ctx->f[0]);
        const float scale = lt_s(0.0f, length) ? div_s(one, length) : length;
        const float vx = mul_s(g.ldf(forward), scale), vy = mul_s(g.ldf(forward + 4), scale),
                    vz = mul_s(g.ldf(forward + 8), scale);
        g.stf(forward, vx);
        g.stf(forward + 4, vy);
        g.stf(forward + 8, vz);
        const float nx = g.ldf(b), ny = g.ldf(b + 4), nz = g.ldf(b + 8);
        const float cx = sub_s(mul_s(vy, nz), mul_s(vz, ny)), cy = sub_s(mul_s(vz, nx), mul_s(vx, nz)),
                    cz = sub_s(mul_s(vx, ny), mul_s(vy, nx));
        g.stf(side + 8, cz);
        g.stf(side, cx);
        g.stf(side + 4, cy);
        const float uz = sub_s(mul_s(cx, vy), mul_s(cy, vx)), uy = sub_s(mul_s(cz, vx), mul_s(cx, vz)),
                    ux = sub_s(mul_s(cy, vz), mul_s(cz, vy));
        g.stf(b + 8, uz);
        g.stf(b + 4, uy);
        g.stf(b, ux);
        copy3(matrix + 0x30, a);
        copy3(matrix + 0x10, b);
        copy3(matrix + 0x20, forward);
        copy3(matrix, side);
        const uint32_t random = call(rdram, ctx, runtime, 0x316030u, {}); // rand
        ctx->f[0] = mul_s(mul_s(cvtsw(int32_t(random)), fbits(0x30000000u)), sub_s(largest, smallest));
        const float size = add_s(smallest, ctx->f[0]);
        ctx->f[12] = size;
        if (const uint32_t splashes = g.ld32(drops + 8); splashes != 0)
        {
            ctx->f[14] = one;
            ctx->f[13] = size;
            call(rdram, ctx, runtime, 0x158100u, {splashes, matrix});
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00157160

// ===== 0x157550 AddBasisSlot_157550 (was 00157550_AddBasisSlot_157550.cpp) =====
// 0x157550 AddBasisSlot_157550(owner, pos, dir): fills the next of the owner's four 0x50-byte slots (index
// owner+0x850, slots from owner+0x710): releases what it held (ReleaseField4_15D170), sets its object to entry 7 of
// the table 0x338658 (GetTable338658Entry44 0x1620A8, SetWordNonZero 0x15D078), starts its list with the name at
// *(*0x33870C + 0xC) (StartList_15D088 (slot, name, 0, 1)), stores pos at slot+0x40, then builds an orthonormal
// basis from dir: forward = dir normalised (Dot3 0x1190B0, sqrt), side = up (0, 1, 0) x forward normalised, up' =
// forward x side; side / up' / forward go to slot+0x10 / +0x20 / +0x30, each matrix flagged with ClearFlags20003
// (0x24B650). Advances the index (back to 0 after 3) and returns whether it was below 4.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00157550 {
PS2X_DECOMP(0x157550, AddBasisSlot_157550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t pos = arg(ctx, 1);
    const uint32_t dir = arg(ctx, 2);
    const Frame frame(ctx, 0xA0);
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const float one = fbits(0x3F800000u);

    const uint32_t slot = owner + mult(g.ld32(owner + 0x850), 0x50) + 0x710;
    if (g.ld32(slot + 4) != 0)
        call(rdram, ctx, runtime, 0x15D170u, {slot});
    const uint32_t object = call(rdram, ctx, runtime, 0x1620A8u, {7});
    call(rdram, ctx, runtime, 0x15D078u, {slot, object});
    call(rdram, ctx, runtime, 0x15D088u, {slot, g.ld32(g.ld32(0x33870Cu) + 0xC), 0, 1});
    g.st64(slot + 0x40, g.ldu64(pos)); // 12 bytes, ldl / ldr then sdl / sdr
    g.st32(slot + 0x48, g.ld32(pos + 8));
    call(rdram, ctx, runtime, 0x24B650u, {slot + 0x10});

    const uint32_t side = frame.at(0), up = frame.at(0x10), forward = frame.at(0x20);
    g.stf(side, one);
    g.st32(side + 4, 0);
    g.st32(side + 8, 0);
    g.st32(up, 0);
    g.stf(up + 4, one);
    g.st32(up + 8, 0);
    const uint64_t dirLow = g.ldu64(dir);
    const uint32_t dirZ = g.ld32(dir + 8);
    g.st64(forward, dirLow);
    g.st32(forward + 8, dirZ);
    setReg64(ctx, 6, dirLow); // the copy's registers, which Dot3 still sees
    setReg(ctx, 7, dirZ);

    // scales a vector on the stack to unit length (left as it is when its length is not above 0)
    // PS2RECOMP-QUIRK: sqrt.s / div.s / mul.s / sub.s go through the recompiler's FPU helpers.
    const auto normalise = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = sqrt_s(ctx->f[0]);
        const float scale = lt_s(0.0f, length) ? div_s(one, length) : length;
        g.stf(v, mul_s(g.ldf(v), scale));
        g.stf(v + 4, mul_s(g.ldf(v + 4), scale));
        g.stf(v + 8, mul_s(g.ldf(v + 8), scale));
    };
    normalise(forward);
    {
        const float fx = g.ldf(forward), fy = g.ldf(forward + 4), fz = g.ldf(forward + 8);
        const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        g.stf(side + 8, sub_s(mul_s(ux, fy), mul_s(uy, fx)));
        g.stf(side + 4, sub_s(mul_s(uz, fx), mul_s(ux, fz)));
        g.stf(side, sub_s(mul_s(uy, fz), mul_s(uz, fy)));
    }
    normalise(side);
    {
        const float fx = g.ldf(forward), fy = g.ldf(forward + 4), fz = g.ldf(forward + 8);
        const float sx = g.ldf(side), sy = g.ldf(side + 4), sz = g.ldf(side + 8);
        g.stf(up, sub_s(mul_s(fy, sz), mul_s(fz, sy)));
        g.stf(up + 8, sub_s(mul_s(fx, sy), mul_s(fy, sx)));
        g.stf(up + 4, sub_s(mul_s(fz, sx), mul_s(fx, sz)));
    }
    g.st64(slot + 0x20, g.ldu64(up));
    g.st32(slot + 0x28, g.ld32(up + 8));
    g.st64(slot + 0x30, g.ldu64(forward));
    g.st32(slot + 0x38, g.ld32(forward + 8));
    const uint64_t sideLow = g.ldu64(side);
    const uint32_t sideZ = g.ld32(side + 8);
    g.st64(slot + 0x10, sideLow);
    g.st32(slot + 0x18, sideZ);
    setReg(ctx, 5, g.ld32(up + 8)); // the copies' registers, which ClearFlags20003 still sees
    setReg64(ctx, 6, sideLow);
    setReg(ctx, 7, sideZ);
    call(rdram, ctx, runtime, 0x24B650u, {slot + 0x10});

    const uint32_t next = g.ld32(owner + 0x850) + 1;
    g.st32(owner + 0x850, next);
    const bool inRange = int32_t(next) < 4;
    if (!inRange)
        g.st32(owner + 0x850, 0);
    ret(ctx, inRange ? 1 : 0);
}
} // namespace fn_00157550

// ===== 0x157820 SpawnConeParticles_157820 (was 00157820_SpawnConeParticles_157820.cpp) =====
// 0x157820 SpawnConeParticles(system, level, pos, dir): starts particles in up to 16 free slots of the system (0x70
// bytes from +0x10, busy when +0x24 is set). How many comes from level on a line through the four tuned points at
// 0x734FC8 (each value times its own int of value * [0x338618]): (level - A) / (B - A) * (D - C) + C, at least one.
// Each one gets a direction spread from dir by two random amounts in [-s, s] (s = [0x6BF078]) along two axes square to
// it, a speed between [0x735048] and [0x73504C] (also times [0x338618]) and the position; then its model (entry 6 of
// GetTable338658Entry44 into +0x20, StartList_15D088 with [[0x33870C]+0xC]) and, when that starts, a frame
// {side, up, direction} at +0x30..+0x58 built from the direction, with +0x60 the start position. rand() / 2^31 for
// the random amounts. A zero-length vector keeps its length as the scale, as the game does. Leaves the registers
// the callees see, lo / hi and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include "decomp_d.h"
namespace fn_00157820 {
PS2X_DECOMP(0x157820, SpawnConeParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t system = arg(ctx, 0), level = arg(ctx, 1), pos = arg(ctx, 2), dir = arg(ctx, 3);
    const Frame frame(ctx, 0x160);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{19, 0xE0}, {20, 0xD0}, {21, 0xC0}, {22, 0xB0}, {23, 0xA0},
                              {30, 0x90}, {16, 0x110}, {17, 0x100}, {18, 0xF0}, {31, 0x80}};
    const int fsaves[8][2] = {{27, 0x158}, {25, 0x148}, {24, 0x140}, {23, 0x138}, {22, 0x130}, {26, 0x150}, {21, 0x128}, {20, 0x120}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    for (const auto &fv : fsaves)
        g.stf(frame.at(static_cast<uint32_t>(fv[1])), ctx->f[fv[0]]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        for (const auto &fv : fsaves)
            ctx->f[fv[0]] = g.ldf(frame.at(static_cast<uint32_t>(fv[1])));
        ret(ctx, v0);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto ld64 = [&](uint32_t at) { return static_cast<uint64_t>(g.ld32(at)) | static_cast<uint64_t>(g.ld32(at + 4u)) << 32; };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t lo8 = ld64(from);
        const uint32_t w = g.ld32(from + 8u);
        g.st32(to, static_cast<uint32_t>(lo8));
        g.st32(to + 4u, static_cast<uint32_t>(lo8 >> 32));
        g.st32(to + 8u, w);
        return lo8;
    };
    const auto vec = [&](uint32_t at, float x, float y, float z) {
        g.stf(at, x);
        g.stf(at + 4u, y);
        g.stf(at + 8u, z);
    };
    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s / div.s / sqrt.s / neg.s / cvt.s.w / cvt.w.s / c.lt.s with host float rules
    // the length of a vector (Dot3 0x1190B0, then sqrt.s), and the scale it is normalised by
    const auto length = [&](uint32_t v) {
        a0 = sext(v);
        a1 = a0;
        callAt(0x1190B0u); // Dot3
        return sqrt_s(ctx->f[0]);
    };
    const auto normalise = [&](uint32_t v) {
        const float len = length(v);
        const float k = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
        vec(v, mul_s(g.ldf(v), k), mul_s(g.ldf(v + 4u), k), mul_s(g.ldf(v + 8u), k));
        return len;
    };
    // a x b into at, with the game's products
    const auto cross = [&](uint32_t at, uint32_t a, uint32_t b) {
        const float ax = g.ldf(a), ay = g.ldf(a + 4u), az = g.ldf(a + 8u);
        const float bx = g.ldf(b), by = g.ldf(b + 4u), bz = g.ldf(b + 8u);
        vec(at, sub_s(mul_s(ay, bz), mul_s(az, by)), sub_s(mul_s(az, bx), mul_s(ax, bz)), sub_s(mul_s(ax, by), mul_s(ay, bx)));
    };
    reload();

    // how many: on the line through the tuned points
    constexpr uint32_t kTuned = 0x734FC8u, kScale = 0x338618u;
    const float scale = g.ldf(kScale);
    const uint32_t pa = g.ld32(kTuned), pb = g.ld32(kTuned + 4u), pc = g.ld32(kTuned + 8u), pd = g.ld32(kTuned + 0xCu);
    float speedHigh = g.ldf(0x73504Cu), speedLow = g.ldf(0x735048u);
    const int32_t ia = cvtws(mul_s(cvtsw(static_cast<int32_t>(pa)), scale));
    const int32_t ib = cvtws(mul_s(cvtsw(static_cast<int32_t>(pb)), scale));
    const uint32_t A = mult(pa, static_cast<uint32_t>(ia)), B = mult(pb, static_cast<uint32_t>(ib));
    speedHigh = mul_s(speedHigh, scale);
    ctx->f[0] = mul_s(cvtsw(static_cast<int32_t>(pd)), scale);
    const int32_t ic = cvtws(mul_s(cvtsw(static_cast<int32_t>(pc)), scale));
    speedLow = mul_s(speedLow, scale);
    const int32_t id = cvtws(ctx->f[0]);
    t0 = sext(B - A);
    divLo(ctx, level - A, B - A);
    if (B - A == 0)
        divZeroBreak(rdram, ctx, runtime);
    const float spread = g.ldf(0x6BF078u);
    a1 = sext(static_cast<uint32_t>(ctx->lo));
    const uint32_t C = mult(pc, static_cast<uint32_t>(ic));
    const uint32_t D = mult(pd, static_cast<uint32_t>(id));
    t1 = sext(D - C);
    t2 = sext(A);
    t3 = 0x6C0000u;
    int32_t left = static_cast<int32_t>(mult(D - C, static_cast<uint32_t>(a1)) + C); // s3

    uint32_t slot = 0, v0 = 0; // s5
    for (;;)
    {
        const uint32_t p = system + mult(slot, 0x70u) + 0x10u; // s1
        if (g.ld32(p + 0x24u) != 0) // busy
        {
            ++slot;
            v0 = 0x70u; // the loop branch's delay slot
            if (!(slot < 16u))
                break;
            continue;
        }
        // two axes square to the direction
        vec(sp, 1.0f, 0.0f, 0.0f);
        vec(sp + 0x10u, 0.0f, 1.0f, 0.0f);
        copy12(sp + 0x20u, dir);
        a0 = sext(g.ld32(dir + 8u));
        cross(sp, sp + 0x20u, sp + 0x10u);
        normalise(sp);
        cross(sp + 0x10u, sp + 0x20u, sp);
        normalise(sp + 0x10u);
        // the spread along both
        float amount = neg_s(spread);
        const float range = sub_s(spread, amount);
        const auto randomIn = [&](float from, float width) {
            const float rnd = cvtsw(static_cast<int32_t>(callAt(0x316030u))); // rand
            return add_s(from, mul_s(mul_s(rnd, fbits(0x30000000u)), width));
        };
        const float first = randomIn(amount, range);
        vec(sp + 0x40u, mul_s(g.ldf(sp + 0x10u), first), mul_s(g.ldf(sp + 0x14u), first), mul_s(g.ldf(sp + 0x18u), first));
        a3 = copy12(sp + 0x30u, sp + 0x40u);
        vec(sp + 0x20u, add_s(g.ldf(sp + 0x20u), g.ldf(sp + 0x30u)), add_s(g.ldf(sp + 0x24u), g.ldf(sp + 0x34u)),
            add_s(g.ldf(sp + 0x28u), g.ldf(sp + 0x38u)));
        amount = randomIn(amount, range);
        vec(sp + 0x40u, mul_s(g.ldf(sp), amount), mul_s(g.ldf(sp + 4u), amount), mul_s(g.ldf(sp + 8u), amount));
        a0 = copy12(sp + 0x30u, sp + 0x40u);
        a1 = sext(g.ld32(sp + 0x38u));
        vec(sp + 0x20u, add_s(g.ldf(sp + 0x20u), g.ldf(sp + 0x30u)), add_s(g.ldf(sp + 0x24u), g.ldf(sp + 0x34u)),
            add_s(g.ldf(sp + 0x28u), g.ldf(sp + 0x38u)));
        normalise(sp + 0x20u);
        // the speed, the position and the velocity
        const float speed = randomIn(speedLow, sub_s(speedHigh, speedLow));
        copy12(p, pos);
        vec(sp + 0x40u, mul_s(g.ldf(sp + 0x20u), speed), mul_s(g.ldf(sp + 0x24u), speed), mul_s(g.ldf(sp + 0x28u), speed));
        a1 = copy12(sp + 0x30u, sp + 0x40u);
        a2 = sext(g.ld32(sp + 0x38u));
        a0 = 6;
        copy12(p + 0x10u, sp + 0x30u);
        const uint32_t model = callAt(0x1620A8u); // GetTable338658Entry44
        a0 = sext(p + 0x20u);
        a1 = sext(model);
        callAt(0x15D078u); // SetWordNonZero
        a0 = sext(p + 0x20u);
        a2 = 0;
        a3 = 0;
        a1 = sext(g.ld32(g.ld32(0x33870Cu) + 0xCu));
        v0 = callAt(0x15D088u); // StartList_15D088
        if (v0 != 0)
        {
            a3 = copy12(p + 0x60u, p);
            a0 = sext(p + 0x30u);
            v0 = callAt(0x24B650u); // ClearFlags20003
            // the frame: side, up, direction
            vec(sp + 0x50u, 1.0f, 0.0f, 0.0f);
            vec(sp + 0x60u, 0.0f, 1.0f, 0.0f);
            a2 = copy12(sp + 0x70u, sp + 0x20u);
            a3 = sext(g.ld32(sp + 0x28u));
            const float len = length(sp + 0x70u);
            ctx->f[0] = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
            vec(sp + 0x70u, mul_s(g.ldf(sp + 0x70u), ctx->f[0]), mul_s(g.ldf(sp + 0x74u), ctx->f[0]),
                mul_s(g.ldf(sp + 0x78u), ctx->f[0]));
            cross(sp + 0x50u, sp + 0x60u, sp + 0x70u);
            normalise(sp + 0x50u);
            cross(sp + 0x60u, sp + 0x70u, sp + 0x50u);
            a0 = sext(g.ld32(sp + 0x68u));
            copy12(p + 0x40u, sp + 0x60u);
            a3 = copy12(p + 0x50u, sp + 0x70u);
            a1 = copy12(p + 0x30u, sp + 0x50u);
            a2 = sext(g.ld32(sp + 0x58u));
            a0 = sext(p + 0x30u);
            v0 = callAt(0x24B650u);
        }
        --left;
        ++slot;
        if (left <= 0)
            break;
        v0 = 0x70u;
        if (!(slot < 16u))
            break;
    }
    finish(v0);
}
} // namespace fn_00157820

// ===== 0x157FD8 NearAnyMarker (was 00157fd8_NearAnyMarker.cpp) =====
// 0x157FD8 NearAnyMarker(obj, p): 1 while the word at 0x338614 is set; else 1 when obj->+8 is set and
// 0x158A70(obj->+8, p) returns non-zero (all 64 bits); else 1 if p is within 0.6 (squared distance below 0.36) of
// the point +0x40 of any of the 4 markers at obj + 0x710 (0x50 bytes each) that are on (+4), else 0 (f0 = the last
// squared distance)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00157fd8 {
PS2X_DECOMP(0x157FD8, NearAnyMarker, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t pWhole = reg64(ctx, 5);
    if (g.ld32(0x338614u) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t other = g.ld32(obj + 8);
    if (other != 0)
    {
        setReg(ctx, 4, other);
        setReg64(ctx, 5, pWhole);
        call(rdram, ctx, runtime, 0x158A70u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 1);
            return;
        }
    }
    const float limit = asFloat(0x3EB851ECu);
    uint32_t m = obj + 0x710;
    for (int i = 0; i < 4; ++i, m += 0x50)
    {
        if (g.ld32(m + 4) == 0)
            continue;
        const float dx = FPU_SUB_S(g.ldf(p + 0), g.ldf(m + 0x40));
        const float dy = FPU_SUB_S(g.ldf(p + 4), g.ldf(m + 0x44));
        const float dz = FPU_SUB_S(g.ldf(p + 8), g.ldf(m + 0x48));
        const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
        ctx->f[0] = d2;
        if (setCC(ctx, FPU_C_LT_S(d2, limit)))
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00157fd8

// ===== 0x158100 AddQuad_158100 (was 00158100_AddQuad_158100.cpp) =====
// 0x158100 AddQuad_158100(ring, basis, width, height, alpha): adds a camera-facing quad to a ring of quads. The basis
// holds right (+0), up (+0x10), forward (+0x20) and position (+0x30). The centre is the position pushed 0.01 along up.
// The quad (0x50 bytes, slot ring+0 of the buffer from GetField8_1590C0(ring+4)) gets its four corners centre+F-R,
// centre+F+R, centre-F+R, centre-F-R (R = right * width, F = forward * height), uv words 0, 0, 1.0, 1.0, a grey
// colour of alpha * 255 with full alpha (+0x40..+0x43) and the up vector as its normal (+0x44). The ring's 32-byte
// entry (+8) keeps ((width + height) / 2) squared, the alpha and the centre. The slot then advances and wraps to 0 at
// GetField4_1590C8(ring+4). Returns that count.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00158100 {
PS2X_DECOMP(0x158100, AddQuad_158100, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = arg(ctx, 0), basis = arg(ctx, 1);
    const float width = farg(ctx, 0), height = farg(ctx, 1), alpha = farg(ctx, 2);
    const Frame frame(ctx, 0xB0);
    struct Vec { float x, y, z; };
    const auto load = [&](uint32_t at) { return Vec{g.ldf(at), g.ldf(at + 4), g.ldf(at + 8)}; };
    const auto store = [&](uint32_t at, const Vec &v) { g.stf(at, v.x); g.stf(at + 4, v.y); g.stf(at + 8, v.z); };
    const auto scale = [](const Vec &v, float s) { return Vec{mul_s(v.x, s), mul_s(v.y, s), mul_s(v.z, s)}; };
    const auto plus = [](const Vec &a, const Vec &b) { return Vec{add_s(a.x, b.x), add_s(a.y, b.y), add_s(a.z, b.z)}; };
    const auto minus = [](const Vec &a, const Vec &b) { return Vec{sub_s(a.x, b.x), sub_s(a.y, b.y), sub_s(a.z, b.z)}; };

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / cvt.w.s go through the recompiler's FPU helpers.
    const Vec centre = plus(load(basis + 0x30), scale(load(basis + 0x10), fbits(0x3C23D70Au)));
    const uint32_t buffer = call(rdram, ctx, runtime, 0x1590C0u, {g.ld32(ring + 4)}); // GetField8_1590C0
    const int64_t offset = int64_t(int32_t(g.ld32(ring))) * 0x50;
    ctx->lo = sext(uint32_t(offset));
    ctx->hi = sext(uint32_t(uint64_t(offset) >> 32));
    const uint32_t quad = buffer + uint32_t(offset);

    const Vec right = scale(load(basis), width);
    const Vec forward = scale(load(basis + 0x20), height);
    store(quad + 0x00, minus(plus(centre, forward), right));
    store(quad + 0x0C, plus(plus(centre, forward), right));
    store(quad + 0x18, plus(minus(centre, forward), right));
    store(quad + 0x24, minus(minus(centre, forward), right));
    g.st32(quad + 0x3C, 0x3F800000u);
    g.st32(quad + 0x30, 0);
    const uint32_t grey = uint32_t(cvtws(mul_s(alpha, fbits(0x437F0000u)))) & 0xFF;
    g.st32(quad + 0x34, 0);
    g.st32(quad + 0x38, 0x3F800000u);
    g.stu64(quad + 0x44, g.ldu64(basis + 0x10));
    g.st32(quad + 0x4C, g.ld32(basis + 0x18));
    g.st8(quad + 0x43, 0xFF);
    g.st8(quad + 0x42, uint8_t(grey));
    g.st8(quad + 0x40, uint8_t(grey));
    g.st8(quad + 0x41, uint8_t(grey));

    const float half = mul_s(add_s(width, height), fbits(0x3F000000u));
    const uint32_t entry = g.ld32(ring + 8) + (g.ld32(ring) << 5);
    g.stf(entry + 4, alpha);
    g.stf(entry + 0, mul_s(half, half));
    store(entry + 0x10, centre);

    g.st32(ring, g.ld32(ring) + 1);
    const uint32_t count = call(rdram, ctx, runtime, 0x1590C8u, {g.ld32(ring + 4)}); // GetField4_1590C8
    if (!(int32_t(g.ld32(ring)) < int32_t(count)))
        g.st32(ring, 0);
    ret(ctx, count);
}
} // namespace fn_00158100

// ===== 0x158620 FileStatics_158620 (was 00158620_FileStatics_158620.cpp) =====
// 0x158620 FileStatics_158620(initialize, priority): the file's static setup and teardown, only for priority
// 0xFFFF. Setup: the float 0x6BF078 = func_26C680 (0x26C680)(0.7853982f, pi / 4), the word 0x6BF07C =
// func_1FC9A8 (0x1FC9A8)(0x692C50), ClearRef (0x1FEF98)(0x6BF080). Teardown: DeletingDtor_1FEFB0 (0x1FEFB0)(0x6BF080, 2).
#include "ps2x_decomp.h"
namespace fn_00158620 {
PS2X_DECOMP(0x158620, FileStatics_158620, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (initialize == 0)
    {
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF080u, 2});
        retVoid(ctx);
        return;
    }
    ctx->f[12] = asFloat(0x3F490FDBu);
    call(rdram, ctx, runtime, 0x26C680u);
    g.stf(0x6BF078u, ctx->f[0]);
    const uint32_t value = call(rdram, ctx, runtime, 0x1FC9A8u, {0x692C50u});
    g.st32(0x6BF07Cu, value);
    call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF080u});
    retVoid(ctx);
}
} // namespace fn_00158620

// ===== 0x158698 CreateSingleton_158698 (was 00158698_CreateSingleton_158698.cpp) =====
// 0x158698 CreateSingleton_158698(): allocates 0x860 bytes (func_202160 (0x202160)(0x860)),
// constructs it (func_156E20 (0x156E20)) and keeps it in the word at 0x33861C; returns it
#include "ps2x_decomp.h"
namespace fn_00158698 {
PS2X_DECOMP(0x158698, CreateSingleton_158698, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x202160u, {0x860});
    const uint32_t made = call(rdram, ctx, runtime, 0x156E20u, {memory});
    g.st32(0x33861Cu, made);
    retVoid(ctx);
}
} // namespace fn_00158698

// ===== 0x1586D8 Global33861C_1586D8 (was 001586d8_Global33861C_1586D8.cpp) =====
// 0x1586D8 Global33861C_1586D8(): the word at 0x33861C.
#include "ps2x_decomp.h"
namespace fn_001586d8 {
PS2X_DECOMP(0x1586D8, Global33861C_1586D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33861Cu));
}
} // namespace fn_001586d8

// ===== 0x1586E8 Destruct_1586E8 (was 001586e8_Destruct_1586E8.cpp) =====
// 0x1586E8 Destruct_1586E8(obj, flags): puts back the vtable 0x692C30 (+4), leaves the lists 0x6B46A0 and 0x6B46A8
// (ReleaseRef (0x1FEC30)(obj, list)) and unlinks them (func_1FEB08 (0x1FEB08)); the game then walks its member arrays
// (+0x710..+0x850 by 0x50 and +0x10..+0x710 by 0x70) backwards without doing anything, and ends in func_1FF188
// (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001586e8 {
PS2X_DECOMP(0x1586E8, Destruct_1586E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 4, 0x692C30u);
    for (const uint32_t list : {0x6B46A0u, 0x6B46A8u})
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46A0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46A8u});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_001586e8

// ===== 0x1587D0 Call158100WithPoint735048 (was 001587d0_Call158100WithPoint735048.cpp) =====
// 0x1587D0 Call158100WithPoint735048(obj, f12): p = obj->+0xC; none: returns 0x730000 (the upper half of
// 0x735048, as the code leaves it); else 0x158100(p, f12 = the float at 0x735058, f13 = the float at 0x73505C,
// f14 = f12 as it came); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001587d0 {
PS2X_DECOMP(0x1587D0, Call158100WithPoint735048, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj + 0xC);
    if (p == 0)
    {
        ret(ctx, 0x730000u);
        return;
    }
    ctx->f[14] = farg(ctx, 0);
    ctx->f[13] = g.ldf(0x73505Cu);
    ctx->f[12] = g.ldf(0x735058u);
    call(rdram, ctx, runtime, 0x158100u, {p});
    retVoid(ctx);
}
} // namespace fn_001587d0

// ===== 0x158808 SetGlobalFloat338618 (was 00158808_SetGlobalFloat338618.cpp) =====
// 0x158808 SetGlobalFloat338618(f12): the float at 0x338618 = the float argument (v0 keeps the upper half of that
// address).
#include "ps2x_decomp.h"
namespace fn_00158808 {
PS2X_DECOMP(0x158808, SetGlobalFloat338618, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x338618u, farg(ctx, 0));
    ret(ctx, 0x340000u);
}
} // namespace fn_00158808

// ===== 0x158818 SetGlobal338614_158818 (was 00158818_SetGlobal338614_158818.cpp) =====
// 0x158818 SetGlobal338614_158818(value): the word at 0x338614 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_00158818 {
PS2X_DECOMP(0x158818, SetGlobal338614_158818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1);
    g.st32(0x338614u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_00158818

// ===== 0x158828 InitArray_158828 (was 00158828_InitArray_158828.cpp) =====
// 0x158828 InitArray_158828(obj, x, n): obj->+8 = a zeroed array of n 32-byte entries (func_202490 (0x202490)(n <<
// 5, 2), memset (0x3124F4)), obj->+4 = func_159020 (0x159020)(x, n), obj->+0 = 0; returns obj. (The game first
// counts n down in an empty loop; it changes nothing that stays.)
#include "ps2x_decomp.h"
namespace fn_00158828 {
PS2X_DECOMP(0x158828, InitArray_158828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5), n = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) << 5, 2});
    const uint64_t array = reg64(ctx, 2);
    g.st32(obj + 8, static_cast<uint32_t>(array));
    setReg64(ctx, 4, array);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, static_cast<uint32_t>(n) << 5);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg64(ctx, 4, x);
    setReg64(ctx, 5, n);
    call(rdram, ctx, runtime, 0x159020u);
    g.st32(obj + 4, reg(ctx, 2));
    g.st32(obj, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00158828

// ===== 0x1588C8 Destroy_1588C8 (was 001588c8_Destroy_1588C8.cpp) =====
// 0x1588C8 Destroy_1588C8(obj, flags): a destructor: releases obj->+8 (func_202350 (0x202350)) when set, then
// func_158F98 (0x158F98)(obj->+4, 3) when set; when flags bit 0 is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_001588c8 {
PS2X_DECOMP(0x1588C8, Destroy_1588C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    if (g.ld32(obj + 8) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 8)});
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (g.ld32(obj + 4) != 0)
    {
        call(rdram, ctx, runtime, 0x158F98u, {g.ld32(obj + 4), 3});
        setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    }
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001588c8

// ===== 0x158930 FadeLights158930 (was 00158930_FadeLights158930.cpp) =====
// 0x158930 FadeLights158930(obj, dt f12): for 8 slots from the index obj->+0 (wrapping at GetField4_1590C8
// (0x1590C8)(obj->+4)): a light level (the float +4 of the slot's 0x20-byte entry at obj->+8) above 0 drops by dt *
// 0.75, not below 0, and the slot's colour in GetField8_1590C0 (0x1590C0)(obj->+4) (0x50 bytes each, RGBA at +0x40)
// becomes level * 255 in R, G and B with alpha 0xFF; returns what the last step left in v0 (f0 too)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00158930 {
PS2X_DECOMP(0x158930, FadeLights158930, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = farg(ctx, 0);
    uint32_t v0 = 0;
    for (int32_t i = 0; i < 8;)
    {
        int32_t slot = static_cast<int32_t>(g.ld32(obj)) + i;
        if (!(slot < static_cast<int32_t>(call(rdram, ctx, runtime, 0x1590C8u, {g.ld32(obj + 4)}))))
            slot -= static_cast<int32_t>(call(rdram, ctx, runtime, 0x1590C8u, {g.ld32(obj + 4)}));
        ++i;
        const uint32_t colours = call(rdram, ctx, runtime, 0x1590C0u, {g.ld32(obj + 4)});
        v0 = colours;
        const uint32_t e = g.ld32(obj + 8) + (static_cast<uint32_t>(slot) << 5);
        const uint32_t c = colours + static_cast<uint32_t>(slot) * 0x50u;
        const float level = g.ldf(e + 4);
        if (!setCC(ctx, FPU_C_LT_S(0.0f, level)))
            continue;
        g.stf(e + 4, FPU_SUB_S(level, FPU_MUL_S(dt, 0.75f)));
        const float now = g.ldf(e + 4);
        const float f0 = setCC(ctx, FPU_C_LT_S(0.0f, now)) ? g.ldf(e + 4) : asFloat(0);
        const float scaled = FPU_MUL_S(f0, 255.0f);
        g.stf(e + 4, f0);
        g.st8(c + 0x43, 0xFF);
        v0 = static_cast<uint32_t>(cvtWS(scaled)) & 0xFFu;
        g.st8(c + 0x42, static_cast<uint8_t>(v0));
        g.st8(c + 0x40, static_cast<uint8_t>(v0));
        g.st8(c + 0x41, static_cast<uint8_t>(v0));
        ctx->f[0] = f0;
    }
    ret(ctx, v0);
}
} // namespace fn_00158930

// ===== 0x158A70 IsNearAny_158A70 (was 00158a70_IsNearAny_158A70.cpp) =====
// 0x158A70 IsNearAny_158A70(obj, pos): returns 1 when pos is inside one of the spheres of obj (count from
// GetField4_1590C8 (0x1590C8)(obj->+4), 0x20-byte entries at obj->+8: radius² +0, weight +4, centre +0x10) that has a
// weight above 0; else 0.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compares follow IEEE rules (NaN, Inf, denormals)
// where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00158a70 {
PS2X_DECOMP(0x158A70, IsNearAny_158A70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    for (int32_t i = 0; i < static_cast<int32_t>(call(rdram, ctx, runtime, 0x1590C8u, {g.ld32(obj + 4)})); ++i)
    {
        const uint32_t sphere = g.ld32(obj + 8) + i * 0x20;
        ctx->f[0] = g.ldf(sphere + 4);
        if (!lt_s(0.0f, ctx->f[0]))
            continue;
        // the offset goes through the stack (+0x10, then copied to +0) as the game does
        const float dx = sub_s(g.ldf(sphere + 0x10), g.ldf(pos)), dy = sub_s(g.ldf(sphere + 0x14), g.ldf(pos + 4)),
                    dz = sub_s(g.ldf(sphere + 0x18), g.ldf(pos + 8));
        g.stf(frame.at(0x10), dx);
        g.stf(frame.at(0x14), dy);
        g.stf(frame.at(0x18), dz);
        g.st64(frame.at(0), g.ld64(frame.at(0x10)));
        g.st32(frame.at(8), g.ld32(frame.at(0x18)));
        ctx->f[2] = mul_s(dy, dy);
        ctx->f[1] = mul_s(dz, dz);
        ctx->f[3] = g.ldf(sphere);
        ctx->f[0] = add_s(add_s(mul_s(dx, dx), ctx->f[2]), ctx->f[1]);
        if (lt_s(ctx->f[0], ctx->f[3]))
            return ret(ctx, 1u);
    }
    ret(ctx, 0u);
}
} // namespace fn_00158a70

// ===== 0x158B70 StaticConstructors_158B70 (was 00158b70_StaticConstructors_158B70.cpp) =====
// 0x158B70 StaticConstructors_158B70(): runs the static constructors of one source file: func_158620 (0x158620)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00158b70 {
PS2X_DECOMP(0x158B70, StaticConstructors_158B70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x158620u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00158b70

// ===== 0x158B90 StaticDestructors_158B90 (was 00158b90_StaticDestructors_158B90.cpp) =====
// 0x158B90 StaticDestructors_158B90(): runs the static destructors of one source file: func_158620 (0x158620)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00158b90 {
PS2X_DECOMP(0x158B90, StaticDestructors_158B90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x158620u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00158b90

// ===== 0x158BB0 DrawQuadBatch_158BB0 (was 00158bb0_DrawQuadBatch_158BB0.cpp) =====
// 0x158BB0 DrawQuadBatch(batch): sets the batch's texture (+0xC) through the state hook at [0x730FE8] (state 1),
// then turns its quads (count +4, 0x50 bytes each from +8: four positions of 12 bytes, RGBA at +0x40, the UV
// rectangle u0 v0 u1 v1 at +0x30) into a stack vertex buffer of 0x24-byte vertices {x y z, RGBA, -, u v} and an index
// list of two triangles per quad, skipping quads with alpha 0. If any were made, they go to the GS
// (SendPacketToGs (vertices, 4n, 0, 0x19)) and, when that worked, are drawn (Im2DRenderPrimitive2480A8 (3,
// indices, 6n), ClearCurrentRecord48).
#include "ps2x_decomp.h"
namespace fn_00158bb0 {
PS2X_DECOMP(0x158BB0, DrawQuadBatch, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t batch = arg(ctx, 0);
    const Frame frame(ctx, 0x1410);
    const uint32_t sp = frame.at(0), indices = frame.at(0x1200), temp = frame.at(0x1380);
    const int saves[8][2] = {{16, 0x1400}, {17, 0x13F0}, {20, 0x13C0}, {18, 0x13E0}, {19, 0x13D0}, {21, 0x13B0},
                             {22, 0x13A0}, {31, 0x1390}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        retVoid(ctx);
    };

    setReg64(ctx, 5, sext(g.ld32(batch + 0xCu)));
    setReg(ctx, 4, 1u);
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {}); // the texture
    int32_t left = static_cast<int32_t>(g.ld32(batch + 4u));
    uint32_t quad = g.ld32(batch + 8u);
    uint32_t vertex = sp, index = indices, first = 0, made = 0, lastPos = 0;
    for (; left > 0; --left, quad += 0x50u)
    {
        setReg(ctx, 2, g.ld8(quad + 0x43u));
        if (g.ld8(quad + 0x43u) == 0) // invisible
            continue;
        ++made;
        for (uint32_t k = 0; k < 4; ++k)
        {
            const uint32_t v = vertex + k * 0x24u;
            for (uint32_t c = 0; c < 3; ++c)
                g.st32(temp + c * 4u, g.ld32(quad + k * 12u + c * 4u));
            g.stu64(v, g.ldu64(temp));
            g.st32(v + 8u, g.ld32(temp + 8u));
            for (uint32_t c = 0; c < 4; ++c)
                g.st8(v + 0xCu + c, g.ld8(quad + 0x40u + c));
        }
        lastPos = quad + 0x38u;
        const uint32_t u0 = g.ld32(quad + 0x30u), v0 = g.ld32(quad + 0x34u), u1 = g.ld32(quad + 0x38u),
                       v1 = g.ld32(quad + 0x3Cu);
        g.st32(vertex + 0x1Cu, u0);
        g.st32(vertex + 0x20u, v0);
        g.st32(vertex + 0x40u, u1);
        g.st32(vertex + 0x44u, g.ld32(quad + 0x34u));
        g.st32(vertex + 0x64u, g.ld32(quad + 0x38u));
        g.st32(vertex + 0x68u, v1);
        g.st32(vertex + 0x88u, g.ld32(quad + 0x30u));
        g.st32(vertex + 0x8Cu, g.ld32(quad + 0x3Cu));
        const uint16_t tri[6] = {static_cast<uint16_t>(first), static_cast<uint16_t>(first + 1),
                                 static_cast<uint16_t>(first + 2), static_cast<uint16_t>(first + 2),
                                 static_cast<uint16_t>(first + 3), static_cast<uint16_t>(first)};
        for (uint32_t c : {5u, 0u, 1u, 3u, 4u, 2u})
            g.st16(index + c * 2u, tri[c]);
        vertex += 0x90u;
        first += 4u;
        index += 0xCu;
    }
    if (made == 0)
        return finish();

    if (lastPos != 0)
        setReg64(ctx, 8, sext(lastPos));
    setReg64(ctx, 9, sext(vertex));
    setReg64(ctx, 10, sext(index));
    setReg64(ctx, 11, sext(first));
    setReg(ctx, 4, sp);
    setReg(ctx, 5, made * 4u);
    setReg(ctx, 6, 0u);
    setReg(ctx, 7, 0x19u);
    call(rdram, ctx, runtime, 0x247FA8u, {}); // SendPacketToGs
    if (static_cast<uint32_t>(reg64(ctx, 2)) == 0)
        return finish();
    ctx->lo = made * 6u;
    ctx->hi = 0;
    setReg(ctx, 4, 3u);
    setReg(ctx, 5, indices);
    setReg(ctx, 6, made * 6u);
    call(rdram, ctx, runtime, 0x2480A8u, {}); // Im2DRenderPrimitive2480A8
    call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    finish();
}
} // namespace fn_00158bb0

// ===== 0x158D90 DrawQuadBatches_158D90 (was 00158d90_DrawQuadBatches_158D90.cpp) =====
// 0x158D90 DrawQuadBatches(a, b): draws every quad batch in the list at [0x338620] (next at +0, DrawQuadBatch
// 0x158BB0 (batch, a, b)) with alpha blending set up: the render states 8 / 12 / 15 are read first (the getter at
// [0x730FEC]) and put back after, 8 = 0, 12 = 1, 20 = 1, 9 = 2, 10 = 5, 11 = 2, 15 = 0 and SetRenderState2312A8
// (2, 0x800000A1) before; 11 = 6, 20 = 2, 8 = 1, 30 = 0 and SetRenderState2312A8 (2, 0x44) after. Nothing happens
// with an empty list.
#include "ps2x_decomp.h"
namespace fn_00158d90 {
PS2X_DECOMP(0x158D90, DrawQuadBatches, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    const uint32_t sp = frame.at(0);
    const int saves[6][2] = {{20, 0x20}, {18, 0x40}, {19, 0x30}, {16, 0x60}, {17, 0x50}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        retVoid(ctx);
    };
    constexpr uint32_t kList = 0x338620u, kHooks = 0x730FD8u;
    const auto call2 = [&](uint32_t fn, uint64_t a0, uint64_t a1) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
    };
    const auto set = [&](uint32_t which, uint64_t value) { call2(g.ld32(kHooks + 0x10u), which, value); };
    const auto get = [&](uint32_t which, uint32_t into) { call2(g.ld32(kHooks + 0x14u), which, into); };

    if (g.ld32(kList) == 0)
    {
        setReg(ctx, 2, 0u);
        return finish();
    }
    get(8u, sp);
    get(12u, sp + 4u);
    get(15u, sp + 8u);
    set(8u, 0u);
    set(12u, 1u);
    set(20u, 1u);
    set(9u, 2u);
    set(10u, 5u);
    set(11u, 2u);
    call2(0x2312A8u, 2u, sext(0x800000A1u)); // SetRenderState2312A8
    set(15u, 0u);
    for (uint32_t batch = g.ld32(kList); batch != 0; batch = g.ld32(batch))
    {
        setReg64(ctx, 6, b);
        call2(0x158BB0u, sext(batch), a); // DrawQuadBatch
    }
    set(11u, 6u);
    set(20u, 2u);
    set(8u, 1u);
    set(8u, g.ld32(sp) != 0 ? 1u : 0u);
    set(12u, g.ld32(sp + 4u) != 0 ? 1u : 0u);
    set(30u, 0u);
    set(15u, sext(g.ld32(sp + 8u)));
    call2(0x2312A8u, 2u, 0x44u);
    finish();
}
} // namespace fn_00158d90

// ===== 0x158F98 UnlinkAndDelete_158F98 (was 00158f98_UnlinkAndDelete_158F98.cpp) =====
// 0x158F98 UnlinkAndDelete_158F98(obj, flags): takes obj out of the list at the word 0x338620 (node +0 = next; the
// list is rebuilt in reverse order without it), frees obj->+8 (func_202350 (0x202350)) when set, and obj itself
// (func_2022E0 (0x2022E0)) when flags bit 0 is set
#include "ps2x_decomp.h"
namespace fn_00158f98 {
PS2X_DECOMP(0x158F98, UnlinkAndDelete_158F98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t flags = arg(ctx, 1);
    const uint32_t list = 0x338620u;
    uint32_t node = g.ld32(list);
    g.st32(list, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node);
        if (sext(node) != objWhole)
        {
            g.st32(node, g.ld32(list));
            g.st32(list, node);
        }
        node = next;
    }
    const uint32_t buffer = g.ld32(obj + 8);
    if (buffer != 0)
        call(rdram, ctx, runtime, 0x202350u, {buffer});
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
} // namespace fn_00158f98

// ===== 0x159020 NewPool_159020 (was 00159020_NewPool_159020.cpp) =====
// 0x159020 NewPool_159020(owner, n): for 2 <= n <= 256: a zeroed block of n 0x50-byte entries (func_202220
// (0x202220)(n * 0x50), memset (0x3124F4)) and a 16-byte record {next, n, block, owner} (func_202160 (0x202160)(16))
// pushed in front of the list at the word 0x338620; returns the record (0 when n is out of range or the block
// could not be had)
#include "ps2x_decomp.h"
namespace fn_00159020 {
PS2X_DECOMP(0x159020, NewPool_159020, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), n = reg64(ctx, 5);
    if (!(sext(static_cast<uint32_t>(n) - 2) < 0xFFu))
        return ret(ctx, 0);
    const uint32_t bytes = static_cast<uint32_t>(n) * 0x50u;
    call(rdram, ctx, runtime, 0x202220u, {bytes});
    const uint64_t block = reg64(ctx, 2);
    setReg(ctx, 5, 0);
    if (block == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, block);
    setReg(ctx, 6, bytes);
    call(rdram, ctx, runtime, 0x3124F4u);
    call(rdram, ctx, runtime, 0x202160u, {0x10});
    const uint32_t record = reg(ctx, 2);
    g.st32(record + 0xC, static_cast<uint32_t>(owner));
    g.st32(record + 8, static_cast<uint32_t>(block));
    g.st32(record + 4, static_cast<uint32_t>(n));
    g.st32(record, g.ld32(0x338620u));
    g.st32(0x338620u, record);
    retVoid(ctx);
}
} // namespace fn_00159020

// ===== 0x1590C0 GetField8_1590C0 (was 001590c0_GetField8_1590C0.cpp) =====
// 0x1590C0 GetField8_1590C0(obj): the word at +8 of the object.
#include "ps2x_decomp.h"
namespace fn_001590c0 {
PS2X_DECOMP(0x1590C0, GetField8_1590C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 8));
}
} // namespace fn_001590c0

// ===== 0x1590C8 GetField4_1590C8 (was 001590c8_GetField4_1590C8.cpp) =====
// 0x1590C8 GetField4_1590C8(obj): the word at +4 of the object.
#include "ps2x_decomp.h"
namespace fn_001590c8 {
PS2X_DECOMP(0x1590C8, GetField4_1590C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 4));
}
} // namespace fn_001590c8

// ===== 0x1590D0 Construct_1590D0 (was 001590d0_Construct_1590D0.cpp) =====
// 0x1590D0 Construct_1590D0(obj, src): Construct_13B6A8 (0x13B6A8)(obj, src), the vtables +0x3C / +0x84 / +0x34 /
// +0x48 = 0x692E40 / 0x692CE0 / 0x692E60 / 0x692D20, ClearRef (0x1FEF98)(obj+0xD8), Call1FECD8IfNot701A70 (0x1FF260)
// (obj+0x38, 0x6F8880, 0, 0x8000), finds the clump named 0x692C60 in src (FindInChunks (0x1FE338)), resets the
// state fields, the matrix obj+0x220 to identity-like values (sets the 0x20003 flags in +0x22C) and +0x2D0..+0x2D8,
// visits the clump's atomics with 0x15A468 (RpClumpForAllAtomics (0x255168)(clump, 0x15A468, obj)), calls
// func_159238 (0x159238)(obj) when +0x274 got set and keeps Attach24A160With1DE650 (0x1DE368)(clump) in +0x27C.
// v0 = obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001590d0 {
PS2X_DECOMP(0x1590D0, Construct_1590D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13B6A8u);
    g.st32(obj + 0x3C, 0x692E40u);
    g.st32(obj + 0x84, 0x692CE0u);
    g.st32(obj + 0x34, 0x692E60u);
    g.st32(obj + 0x48, 0x692D20u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 4, src);
    setReg(ctx, 5, 0x692C60u);
    const uint32_t clump = call(rdram, ctx, runtime, 0x1FE338u);
    g.st32(obj + 0x364, 0);
    g.stf(obj + 0x368, ps2x_decomp_fpu::fbits(0x3E4CCCCDu));
    g.st32(obj + 0x26C, 1);
    for (uint32_t off : {0x35Cu, 0x394u, 0x398u, 0x39Cu, 0x274u, 0x2A0u, 0x2A4u})
        g.st32(obj + off, 0);
    const uint32_t m = obj + 0x220;
    for (uint32_t off : {0x28u, 0x14u, 0x0u})
        g.stf(m + off, 1.0f);
    for (uint32_t off : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
        g.stf(m + off, 0.0f);
    g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
    for (uint32_t off : {0x2D0u, 0x2D8u, 0x2D4u})
        g.stf(obj + off, 0.0f);
    call(rdram, ctx, runtime, 0x255168u, {clump, 0x15A468u, obj});
    if (g.ld32(obj + 0x274) != 0)
        call(rdram, ctx, runtime, 0x159238u, {obj});
    g.st32(obj + 0x27C, call(rdram, ctx, runtime, 0x1DE368u, {clump}));
    ret(ctx, obj);
}
} // namespace fn_001590d0

// ===== 0x159238 BuildPoints_159238 (was 00159238_BuildPoints_159238.cpp) =====
// 0x159238 BuildPoints_159238(shape): builds the shape's point list from its geometry (+0x274). It copies the
// vertex and triangle counts (+0x280 / +0x284), empties the eight height bands (+0x2DC, 16 bytes each, count at +0xC),
// locks the geometry and allocates a 0x38-byte point per vertex (+0x35C; +0x360 ends on the highest one). Each point
// keeps its vertex at +0 and +0x18. Points below a quarter of the way up are "base" points (+0x30 = 1, counted at
// +0x28C, widest x/z reach kept); the rest (+0x288) go into one of the eight bands by height (+0x34 = band). Each
// triangle adds its three edges as pairs (AddPair_15A578), the geometry is unlocked, the average pair length and its
// square go to +0x2A8 / +0x2AC, and the pairs are sorted (SortPairsByDepth). Returns what the sort leaves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00159238 {
PS2X_DECOMP(0x159238, BuildPoints_159238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shape = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t shorts = frame.at(0), edge = frame.at(0x10);
    const uint32_t bands = shape + 0x2DC;
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };

    uint32_t geometry = g.ld32(shape + 0x274);
    g.st32(shape + 0x280, g.ld32(geometry + 0x14));
    g.st32(shape + 0x284, g.ld32(geometry + 0x10));
    const uint32_t triangles = g.ld32(geometry + 0x2C);
    g.st32(shape + 0x278, g.ld32(g.ld32(geometry + 0x5C) + 0x14));
    for (uint32_t k = 0; k < 8 * 4; ++k)
        g.st32(bands + 4 * k, 0);
    setReg64(ctx, 6, ~0ull); // a2 = -1 after the clearing loop, seen by the lock
    call(rdram, ctx, runtime, 0x256620u, {g.ld32(shape + 0x274), 6}); // RpGeometryLock
    {
        const int64_t product = int64_t(int32_t(g.ld32(shape + 0x280))) * 0x38;
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        const uint32_t points = call(rdram, ctx, runtime, 0x202490u, {uint32_t(product), 2});
        g.st32(shape + 0x35C, points);
        g.st32(shape + 0x360, points);
    }

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / sqrt.s / cvt.w.s / cvt.s.w / c.lt.s go through the
    // recompiler's FPU helpers.
    uint32_t vertex = g.ld32(shape + 0x278);
    float lowest = g.ldf(vertex + 4), highest = lowest;
    uint32_t point = g.ld32(shape + 0x360);
    for (int32_t k = 0; k < int32_t(g.ld32(shape + 0x280)); ++k, vertex += 0xC, point += 0x38)
    {
        copy3(point + 0x18, vertex);
        copy3(point, vertex);
        g.st32(point + 0x24, 0);
        g.st32(point + 0x28, 0);
        g.st32(point + 0x2C, 0);
        const float y = g.ldf(point + 0x1C);
        if (lt_s(y, lowest))
            lowest = y;
        if (lt_s(highest, y))
        {
            g.st32(shape + 0x360, point);
            highest = y;
        }
    }

    const float base = add_s(mul_s(sub_s(highest, lowest), fbits(0x3E800000u)), lowest); // a quarter of the way up
    g.st32(shape + 0x288, 0);
    g.st32(shape + 0x28C, 0);
    float reach = 0.0f;
    int32_t k = 0;
    point = g.ld32(shape + 0x35C);
    for (; k < int32_t(g.ld32(shape + 0x280)); ++k, point += 0x38)
    {
        const float y = g.ldf(point + 0x1C);
        if (lt_s(y, base))
        {
            g.st32(shape + 0x28C, g.ld32(shape + 0x28C) + 1);
            g.st32(point + 0x30, 1);
            const float x = g.ldf(point + 0x18), z = g.ldf(point + 0x20);
            const float spread = add_s(mul_s(x, x), mul_s(z, z));
            if (lt_s(reach, spread))
                reach = spread;
            continue;
        }
        const float span = sub_s(highest, base);
        g.st32(shape + 0x288, g.ld32(shape + 0x288) + 1);
        g.st32(point + 0x30, 0);
        int32_t band = cvtws(mul_s(div_s(sub_s(g.ldf(point + 0x1C), base), span), fbits(0x41000000u)));
        if (!(band < 8))
            band = 7;
        if (!(-1 < band))
            band = 0;
        const uint32_t at = bands + 0x10 * uint32_t(band);
        g.st32(at + 0xC, g.ld32(at + 0xC) + 1);
        g.st32(point + 0x34, at);
    }
    setReg(ctx, 6, uint32_t(k)); // registers the loop leaves, seen by the unlock when there are no triangles
    if (int32_t(g.ld32(shape + 0x280)) > 0)
    {
        setReg(ctx, 7, shape + 0x2E8);
        setReg(ctx, 8, 0xFFFFFFFFu);
        setReg(ctx, 9, 7);
        setReg(ctx, 10, 1);
    }
    ctx->f[12] = reach;
    float width = sqrt_s(reach);
    if (!eq_s(width, width))
    {
        call(rdram, ctx, runtime, 0x26D4B8u, {}); // sqrtf for the NaN case
        width = ctx->f[0];
    }
    g.stf(shape + 0x290, width);

    uint32_t triangle = triangles;
    for (int32_t t = 0; t < int32_t(g.ld32(shape + 0x284)); ++t, triangle += 8)
    {
        call(rdram, ctx, runtime, 0x256560u, {g.ld32(shape + 0x274), triangle, shorts, shorts + 2, shorts + 4}); // GetShorts3
        const uint32_t a = g.ld16(shorts), b = g.ld16(shorts + 2);
        call(rdram, ctx, runtime, 0x15A578u, {shape, a, b}); // AddPair_15A578
        call(rdram, ctx, runtime, 0x15A578u, {shape, g.ld16(shorts + 2), g.ld16(shorts + 4)});
        call(rdram, ctx, runtime, 0x15A578u, {shape, g.ld16(shorts + 4), g.ld16(shorts)});
    }
    call(rdram, ctx, runtime, 0x256670u, {g.ld32(shape + 0x274)}); // RpGeometryUnlock

    float total = 0.0f;
    for (int32_t p = 0; p < int32_t(g.ld32(shape + 0x298)); ++p)
    {
        const uint32_t pair = g.ld32(shape + 0x364) + 8 * uint32_t(p);
        const uint32_t from = g.ld32(pair), to = g.ld32(pair + 4);
        g.stf(edge, sub_s(g.ldf(from + 0x18), g.ldf(to + 0x18)));
        g.stf(edge + 4, sub_s(g.ldf(from + 0x1C), g.ldf(to + 0x1C)));
        g.stf(edge + 8, sub_s(g.ldf(from + 0x20), g.ldf(to + 0x20)));
        call(rdram, ctx, runtime, 0x24EAA0u, {edge}); // Vec3Length
        total = add_s(total, ctx->f[0]);
    }
    const float average = div_s(total, cvtsw(int32_t(g.ld32(shape + 0x298))));
    g.stf(shape + 0x2A8, average);
    g.stf(shape + 0x2AC, mul_s(average, average));
    (static_cast<void>(call(rdram, ctx, runtime, 0x15A6A0u, {shape})), retVoid(ctx)); // SortPairsByDepth
}
} // namespace fn_00159238

// ===== 0x1595D8 HandleMessage_1595D8 (was 001595d8_HandleMessage_1595D8.cpp) =====
// 0x1595D8 HandleMessage_1595D8(obj, msg): the id in 0x6F8880 goes to func_159B60 (0x159B60)(obj, id, msg) with f12 =
// the float at *(msg+4)+8. The id obj+0xD8 places the object's frame obj+0x40: func_24B670 (0x24B670)(frame+0x10,
// obj+0xE0, *(msg+4)), keeps the frame's position (+0x30) in obj+0x260, resets the frame's rotation to identity, moves
// the matrix obj+0x1A0 to obj+0x160 and the frame's matrix into obj+0x1A0 (CopyMatrixFast (0x24B9F0) to obj+0x1E0);
// when obj+0x26C is set it is cleared, the new matrix copied to obj+0x160 too and ResetPose_15A778 (0x15A778) run.
// Then the frame is marked (ClearFlags20003 (0x24B650)(frame+0x10)) and linked (LinkIntoList731084 (0x2264B8)).
// Returns the last callee's answer, or obj+0xD8 for other ids.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001595d8 {
PS2X_DECOMP(0x1595D8, HandleMessage_1595D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x159B60u, {obj, id, msg})), retVoid(ctx));
    }
    const uint32_t mine = g.ld32(obj + 0xD8);
    if (id != mine)
        return ret(ctx, mine);

    // a 0x40-byte matrix copy, as the game does it: two halves of four doublewords, each loaded before it is stored;
    // the last half stays in the registers given (a1-t0 or a2-t0 + v1)
    uint64_t half[4];
    const auto copyMatrix = [&](uint32_t dst, uint32_t src) {
        for (uint32_t h = 0; h < 0x40; h += 0x20)
        {
            for (uint32_t k = 0; k < 4; ++k)
                half[k] = g.ldu64(src + h + 8 * k);
            for (uint32_t k = 0; k < 4; ++k)
                g.stu64(dst + h + 8 * k, half[k]);
        }
    };
    const uint32_t body = g.ld32(obj + 0x40);
    const uint32_t matrix = body + 0x10;
    call(rdram, ctx, runtime, 0x24B670u, {matrix, obj + 0xE0, g.ld32(msg + 4)});
    ctx->f[0] = 1.0f;
    g.stu64(obj + 0x260, g.ldu64(body + 0x30));
    g.st32(obj + 0x268, g.ld32(body + 0x38));
    // identity rotation
    g.stf(body + 0x10, 1.0f);
    g.stf(matrix + 0x28, 1.0f);
    g.st32(matrix + 0x04, 0);
    g.st32(matrix + 0x08, 0);
    g.st32(matrix + 0x10, 0);
    g.stf(matrix + 0x14, 1.0f);
    g.st32(matrix + 0x18, 0);
    g.st32(matrix + 0x20, 0);
    g.st32(matrix + 0x24, 0);
    copyMatrix(obj + 0x160, obj + 0x1A0);
    copyMatrix(obj + 0x1A0, g.ld32(obj + 0x40) + 0x10);
    setReg64(ctx, 6, half[0]);
    setReg64(ctx, 7, half[1]);
    setReg64(ctx, 8, half[2]);
    call(rdram, ctx, runtime, 0x24B9F0u, {obj + 0x1E0, obj + 0x1A0});
    if (g.ld32(obj + 0x26C) != 0)
    {
        g.st32(obj + 0x26C, 0);
        copyMatrix(obj + 0x160, obj + 0x1A0);
        setReg64(ctx, 5, half[0]);
        setReg64(ctx, 6, half[1]);
        setReg64(ctx, 7, half[2]);
        setReg64(ctx, 8, half[3]);
        call(rdram, ctx, runtime, 0x15A778u, {obj});
    }
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)})), retVoid(ctx));
}
} // namespace fn_001595d8

// ===== 0x159858 ReadRecords_159858 (was 00159858_ReadRecords_159858.cpp) =====
// 0x159858 ReadRecords_159858(obj, src): ReadRecords_13B438 (0x13B438)(obj, src), then reads src's records
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF088); jump table 0x692C80, 24 types): type 0 names the
// matrix ref obj+0xD8 (Call1FEB08Then1FE690 (0x1FF380)(ref, data, "RwMatrix*")) and subscribes obj+0x38 to it
// (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, ref, 0, 0x8000)); type 1 copies a 0x40-byte matrix to obj+0xE0;
// types 2-19 copy their float to the settings at obj+0x29C ... +0x390; type 20 stores its float at +0x368 and lifts
// the points onto the dome (LiftPointsOntoDome 0x15A878); types 21-23 store "data word set" at +0x394 / +0x398 /
// +0x39C. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last
// cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00159858 {
PS2X_DECOMP(0x159858, ReadRecords_159858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13B438u); // a0 / a1 still hold obj / src
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF088u)});
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);

    // types 2-19: the float fields
    static const uint32_t kFloat[20] = {0,     0,     0x29C, 0x2C0, 0x2B8, 0x2B0, 0x2B4, 0x2C8, 0x2CC, 0x2BC,
                                        0x36C, 0x370, 0x374, 0x378, 0x37C, 0x380, 0x384, 0x388, 0x38C, 0x390};
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        if (type == 0)
        {
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xD8, data, 0x692C70u}); // "RwMatrix*"
            call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, obj + 0xD8, 0, 0x8000});
        }
        else if (type == 1)
        {
            // copied as the game does: two halves of four doublewords, each loaded before it is stored
            uint64_t half[4];
            for (uint32_t h = 0; h < 0x40; h += 0x20)
            {
                for (uint32_t k = 0; k < 4; ++k)
                    half[k] = g.ldu64(data + h + 8 * k);
                for (uint32_t k = 0; k < 4; ++k)
                    g.stu64(obj + 0xE0 + h + 8 * k, half[k]);
            }
            setReg64(ctx, 6, half[3]); // a2 still holds the last copied doubleword
        }
        else if (type < 20)
            g.st32(obj + kFloat[type], g.ld32(data)); // lwc1 / swc1: the bits as they are
        else if (type == 20)
        {
            g.st32(obj + 0x368, g.ld32(data));
            call(rdram, ctx, runtime, 0x15A878u, {obj});
        }
        else if (type < 24)
            g.st32(obj + 0x394 + (type - 21) * 4, g.ld32(data) != 0 ? 1 : 0);
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00159858

// ===== 0x159B60 UpdateClothParticles_159B60 (was 00159b60_UpdateClothParticles_159B60.cpp) =====
// 0x159B60 UpdateClothParticles(obj, dt f12): steps a hanging cloth / rope of particles. Nothing happens while
// obj+0x26C is set. Otherwise the wave phases at +0x2D0..+0x2D8 and the timer +0x2A4 move on by dt; with +0x39C set
// the frame at +0x220 is reset to identity at the anchor (+0x1D0) and the particles (+0x280 of them, 0x38 bytes
// each from +0x35C) re-placed (ModuleHook8 0x24EBA8: pinned ones from their rest spot +0xC through the frame, the
// others from themselves through +0x1A0, with their velocity cleared). Then the frame is aimed from the anchor at the
// target (+0x360, its +0x18), and eight wind vectors (+0x2DC, 16 bytes apart) are put through it (ModuleHook10
// 0x24EC28) from sines and cosines of the phases, stepping by an eighth of the +0x370..+0x37C deltas. The anchor's
// movement since +0x190, damped by +0x2C8 / clamped at +0x2CC, becomes the drift; moving more than 2 resets the frame
// and particles as above and stops there. Else the animation (+0x27C) is advanced, the springs (+0x298 pairs of
// particle pointers from +0x364) pull each pair back to rest length +0x2A8 * +0x2C0 (+0x2B4 on the position, +0x2B0
// on the velocities), and with the geometry +0x274 locked every particle is either placed by its pin or integrated
// (position += velocity + drift + its force (+0x34), velocity *= 1 - +0x2BC, then += gravity +0x2B8 on y), its world
// spot (plus +0x210) written to the vertex array +0x278, and the mesh rebuilt (0x256670).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00159b60 {
PS2X_DECOMP(0x159B60, UpdateClothParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = frame.at(0);
    const int saves[7][2] = {{16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50}, {21, 0x40}, {31, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    for (int k = 20; k <= 28; ++k)
        g.stf(frame.at(0xA0u + static_cast<uint32_t>(k - 20) * 8u), ctx->f[k]);
    const auto finish = [&](uint64_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        for (int k = 20; k <= 28; ++k)
            ctx->f[k] = g.ldf(frame.at(0xA0u + static_cast<uint32_t>(k - 20) * 8u));
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    if (g.ld32(obj + 0x26Cu) != 0)
        return finish(sext(g.ld32(obj + 0x26Cu)));

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
    };
    reload();
    constexpr uint32_t kHook8 = 0x24EBA8u, kHook10 = 0x24EC28u, kNormalize = 0x24EA20u, kLength = 0x24EAA0u;
    const uint32_t mat = obj + 0x220u; // the frame: right +0x220, forward +0x230, up +0x240, position +0x250
    const auto ldf = [&](uint32_t off) { return g.ldf(obj + off); };
    const auto stf = [&](uint32_t off, float v) { g.stf(obj + off, v); };
    const auto count = [&]() { return static_cast<int32_t>(g.ld32(obj + 0x280u)); };
    const auto copyAnchor = [&]() {
        const uint64_t xy = g.ldu64(obj + 0x1D0u);
        const uint32_t z = g.ld32(obj + 0x1D8u);
        g.stu64(obj + 0x250u, xy);
        g.st32(obj + 0x258u, z);
    };
    // the frame back to identity at the anchor, and every particle re-placed; leaves v0 as the game does
    const auto resetParticles = [&]() {
        ctx->f[0] = 1.0f;
        stf(0x248u, 1.0f);
        stf(0x234u, 1.0f);
        stf(0x220u, 1.0f);
        for (uint32_t off : {0x230u, 0x228u, 0x224u, 0x244u, 0x240u, 0x238u, 0x258u, 0x254u, 0x250u})
            g.st32(obj + off, 0u);
        g.st32(obj + 0x22Cu, g.ld32(obj + 0x22Cu) | 0x20003u);
        copyAnchor();
        uint32_t p = g.ld32(obj + 0x35Cu);
        int32_t n = count();
        if (n <= 0)
            return sext(static_cast<uint32_t>(n));
        for (int32_t i = 0;; p += 0x38u)
        {
            a0 = sext(p + 0x18u);
            if (g.ld32(p + 0x30u) != 0) // pinned: from its rest spot through the frame
            {
                a1 = sext(p + 0xCu);
                a2 = sext(mat);
            }
            else
            {
                g.st32(p + 0x24u, 0u);
                g.st32(p + 0x28u, 0u);
                g.st32(p + 0x2Cu, 0u);
                a1 = sext(p);
                a2 = sext(obj + 0x1A0u);
            }
            callAt(kHook8);
            ++i;
            if (!(i < count()))
                return uint64_t{0};
        }
    };

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / neg.s / c.lt.s with host float rules
    const float stepX = mul_s(dt, ldf(0x380u)), stepY = mul_s(dt, ldf(0x384u)), stepZ = mul_s(dt, ldf(0x388u));
    const float timer = add_s(ldf(0x2A4u), dt);
    const float phaseX = add_s(ldf(0x2D0u), stepX), phaseY = add_s(ldf(0x2D4u), stepY);
    const float phaseZ = add_s(ldf(0x2D8u), stepZ);
    float animTime = mul_s(dt, ldf(0x38Cu));
    const bool reset = g.ld32(obj + 0x39Cu) != 0;
    stf(0x2A4u, timer);
    stf(0x2D0u, phaseX);
    stf(0x2D4u, phaseY);
    stf(0x2D8u, phaseZ);
    if (reset)
        resetParticles();

    // aim the frame from the anchor at the target
    const float restLength = mul_s(ldf(0x2A8u), ldf(0x2C0u));
    copyAnchor();
    const uint32_t target = g.ld32(obj + 0x360u);
    {
        const float px = ldf(0x250u), py = ldf(0x254u), pz = ldf(0x258u);
        stf(0x230u, sub_s(g.ldf(target + 0x18u), px));
        stf(0x234u, sub_s(g.ldf(target + 0x1Cu), py));
        stf(0x238u, sub_s(g.ldf(target + 0x20u), pz));
    }
    a0 = sext(obj + 0x230u);
    a1 = a0;
    callAt(kNormalize);
    {
        const float fy = ldf(0x234u), uz = ldf(0x248u), fz = ldf(0x238u), uy = ldf(0x244u), ux = ldf(0x240u);
        const float fx = ldf(0x230u);
        const float rx = sub_s(mul_s(fy, uz), mul_s(fz, uy));
        const float rz = sub_s(mul_s(fx, uy), mul_s(fy, ux));
        const float ry = sub_s(mul_s(fz, ux), mul_s(fx, uz));
        stf(0x220u, rx);
        stf(0x228u, rz);
        stf(0x224u, ry);
        stf(0x248u, sub_s(mul_s(rx, fy), mul_s(ry, fx)));
        stf(0x244u, sub_s(mul_s(rz, fx), mul_s(rx, fz)));
        stf(0x240u, sub_s(mul_s(ry, fz), mul_s(rz, fy)));
    }
    a0 = sext(mat);
    a1 = a0;
    callAt(kNormalize);
    a0 = sext(obj + 0x240u);
    a1 = a0;
    callAt(kNormalize);

    // eight wind vectors from the phases, through the frame
    float wx = ldf(0x2D0u), wy = ldf(0x2D4u), wz = ldf(0x2D8u), strength = ldf(0x36Cu);
    uint32_t wind = obj + 0x2DCu;
    for (int k = 7; k >= 0; --k)
    {
        const auto trig = [&](uint32_t fn, float x) {
            ctx->f[12] = x;
            callAt(fn);
            return ctx->f[0];
        };
        float s = trig(0x26C590u, wx);
        s = mul_s(add_s(s, trig(0x26C590u, wy)), strength);
        g.stf(sp, s);
        g.stf(sp + 4u, mul_s(trig(0x26C590u, wz), strength));
        float c = trig(0x26C3A0u, wx);
        c = mul_s(add_s(c, trig(0x26C3A0u, wy)), strength);
        g.stf(sp + 8u, c);
        a0 = sext(wind);
        a1 = sext(sp);
        a2 = sext(mat);
        wind += 0x10u;
        callAt(kHook10);
        const float dStrength = sub_s(ldf(0x370u), ldf(0x36Cu));
        wx = add_s(wx, mul_s(ldf(0x374u), 0.125f));
        wy = add_s(wy, mul_s(ldf(0x378u), 0.125f));
        wz = add_s(wz, mul_s(ldf(0x37Cu), 0.125f));
        strength = add_s(strength, mul_s(dStrength, 0.125f));
    }

    // the anchor's movement since last time becomes the drift at sp
    g.stf(sp, sub_s(ldf(0x1D0u), ldf(0x190u)));
    g.stf(sp + 4u, sub_s(ldf(0x1D4u), ldf(0x194u)));
    g.stf(sp + 8u, sub_s(ldf(0x1D8u), ldf(0x198u)));
    a0 = sext(sp);
    callAt(kLength);
    const float moved = ctx->f[0];
    ctx->f[0] = 0.0f;
    if (lt_s(0.0f, moved))
    {
        float keep = mul_s(moved, ldf(0x2C8u));
        if (lt_s(ldf(0x2CCu), keep))
            keep = ldf(0x2CCu);
        keep = div_s(keep, moved);
        const float factor = sub_s(1.0f, keep);
        const float dx = g.ldf(sp), dy = g.ldf(sp + 4u), dz = g.ldf(sp + 8u);
        g.stf(sp + 8u, mul_s(dz, factor));
        g.stf(sp, mul_s(dx, factor));
        g.stf(sp + 4u, mul_s(dy, factor));
        ctx->f[0] = factor;
    }
    ctx->f[0] = 2.0f;
    if (lt_s(2.0f, moved)) // jumped: start over
        return finish(resetParticles());

    animTime = add_s(animTime, mul_s(mul_s(dt, moved), ldf(0x390u)));
    if (g.ld32(obj + 0x27Cu) != 0)
    {
        a0 = sext(g.ld32(obj + 0x27Cu));
        ctx->f[12] = animTime;
        callAt(0x1DE3E0u); // ForEachSetTime_1DE3E0
        a0 = sext(g.ld32(obj + 0x27Cu));
        callAt(0x1DE450u); // ForEach_1DE450
    }

    // springs: pull each pair back to the rest length
    const uint32_t diff = sp + 0x10u;
    uint32_t pair = g.ld32(obj + 0x364u);
    for (int32_t n = static_cast<int32_t>(g.ld32(obj + 0x298u)); n > 0; --n, pair += 8u)
    {
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(diff + c * 4u, sub_s(g.ldf(g.ld32(pair) + 0x18u + c * 4u), g.ldf(g.ld32(pair + 4u) + 0x18u + c * 4u)));
        a0 = sext(diff);
        callAt(kLength);
        const float stretch = sub_s(ctx->f[0], restLength);
        const float velPull = mul_s(stretch, ldf(0x2B0u));
        const float posPull = mul_s(stretch, ldf(0x2B4u));
        ctx->f[0] = posPull;
        for (uint32_t c = 0; c < 3; ++c) // the second one's position
        {
            const uint32_t b = g.ld32(pair + 4u);
            const float d = mul_s(g.ldf(diff + c * 4u), posPull);
            g.stf(b + 0x18u + c * 4u, add_s(g.ldf(b + 0x18u + c * 4u), d));
        }
        const float back = neg_s(velPull);
        for (uint32_t c = 0; c < 3; ++c) // the first one's velocity
        {
            const uint32_t a = g.ld32(pair);
            const float d = mul_s(g.ldf(diff + c * 4u), back);
            g.stf(a + 0x24u + c * 4u, add_s(g.ldf(a + 0x24u + c * 4u), d));
        }
        for (uint32_t c = 0; c < 3; ++c) // the second one's velocity
        {
            const uint32_t b = g.ld32(pair + 4u);
            const float d = mul_s(g.ldf(diff + c * 4u), velPull);
            g.stf(b + 0x24u + c * 4u, add_s(g.ldf(b + 0x24u + c * 4u), d));
        }
    }

    a0 = sext(g.ld32(obj + 0x274u));
    a1 = 2;
    callAt(0x256620u); // RpGeometryLock
    const float damping = sub_s(1.0f, ldf(0x2BCu));
    uint32_t vertex = g.ld32(obj + 0x278u);
    uint32_t p = g.ld32(obj + 0x35Cu);
    if (count() > 0)
    {
        const uint32_t next = sp + 0x10u, old = sp + 0x20u;
        for (int32_t i = 0;;)
        {
            a0 = sext(p + 0x18u);
            float z;
            if (g.ld32(p + 0x30u) != 0) // pinned
            {
                a1 = sext(p + 0xCu);
                a2 = sext(mat);
                callAt(kHook8);
                g.stf(vertex, add_s(g.ldf(p + 0x18u), ldf(0x210u)));
                g.stf(vertex + 4u, add_s(g.ldf(p + 0x1Cu), ldf(0x214u)));
                z = g.ldf(p + 0x20u);
            }
            else
            {
                g.stu64(old, g.ldu64(p + 0x18u));
                g.st32(old + 8u, g.ld32(p + 0x20u));
                float x = add_s(g.ldf(p + 0x18u), g.ldf(p + 0x24u));
                g.stf(next, x);
                float y = add_s(g.ldf(p + 0x1Cu), g.ldf(p + 0x28u));
                g.stf(next + 4u, y);
                z = add_s(g.ldf(p + 0x20u), g.ldf(p + 0x2Cu));
                x = add_s(x, g.ldf(sp));
                y = add_s(y, g.ldf(sp + 4u));
                z = add_s(z, g.ldf(sp + 8u));
                g.stf(next, x);
                g.stf(next + 4u, y);
                g.stf(next + 8u, z);
                x = add_s(x, g.ldf(g.ld32(p + 0x34u)));
                g.stf(next, x);
                y = add_s(y, g.ldf(g.ld32(p + 0x34u) + 4u));
                g.stf(next + 4u, y);
                z = add_s(z, g.ldf(g.ld32(p + 0x34u) + 8u));
                g.stf(next + 8u, z);
                const float vx = mul_s(g.ldf(p + 0x24u), damping), vy = mul_s(g.ldf(p + 0x28u), damping);
                const float vz = mul_s(g.ldf(p + 0x2Cu), damping);
                g.stf(p + 0x24u, vx);
                g.stf(p + 0x28u, vy);
                g.stf(p + 0x2Cu, vz);
                g.stf(p + 0x28u, add_s(vy, ldf(0x2B8u))); // gravity
                g.stu64(p + 0x18u, g.ldu64(next));
                g.st32(p + 0x20u, g.ld32(next + 8u));
                g.stf(vertex, add_s(g.ldf(next), ldf(0x210u)));
                g.stf(vertex + 4u, add_s(g.ldf(next + 4u), ldf(0x214u)));
                z = g.ldf(next + 8u);
            }
            g.stf(vertex + 8u, add_s(z, ldf(0x218u)));
            ++i;
            vertex += 0xCu;
            p += 0x38u;
            if (!(i < count()))
                break;
        }
    }
    a0 = sext(g.ld32(obj + 0x274u));
    callAt(0x256670u); // BuildGeometryMesh
    finish(reg64(ctx, 2));
}
} // namespace fn_00159b60

// ===== 0x15A3A0 FileStatics_15A3A0 (was 0015a3a0_FileStatics_15A3A0.cpp) =====
// 0x15A3A0 FileStatics_15A3A0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF088 = func_1FC9A8 (0x1FC9A8)(0x692EE8) and the
// pool
// at 0x6BF090 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x692EE8, New1590D0_15A420 (0x15A420), 0x3A0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0015a3a0 {
PS2X_DECOMP(0x15A3A0, FileStatics_15A3A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF088u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x692EE8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF090u, 0x692EE8u, 0x15A420u, 0x3A0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF090u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0015a3a0

// ===== 0x15A420 New1590D0_15A420 (was 0015a420_New1590D0_15A420.cpp) =====
// 0x15A420 New1590D0_15A420(owner): allocates 0x3A0 bytes (func_2023C0 (0x2023C0)(0x3A0, 2)),
// constructs it with func_1590D0 (0x1590D0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0015a420 {
PS2X_DECOMP(0x15A420, New1590D0_15A420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x3A0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1590D0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0015a420

// ===== 0x15A468 TakeLink_15A468 (was 0015a468_TakeLink_15A468.cpp) =====
// 0x15A468 TakeLink_15A468(item, owner): when item->+0x18 is set, owner->+0x274 = it and owner->+0x270 = item,
// returning 0; otherwise returns item
#include "ps2x_decomp.h"
namespace fn_0015a468 {
PS2X_DECOMP(0x15A468, TakeLink_15A468, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), owner = arg(ctx, 1);
    const uint32_t link = g.ld32(item + 0x18);
    if (link != 0)
    {
        g.st32(owner + 0x274, link);
        g.st32(owner + 0x270, item);
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_0015a468

// ===== 0x15A488 Destruct_15A488 (was 0015a488_Destruct_15A488.cpp) =====
// 0x15A488 Destruct_15A488(obj, flags): puts back the vtables 0x692CE0 (+0x84), 0x692E40 (+0x3C), 0x692D20 (+0x48) and
// 0x692E60 (+0x34); the list +0x38 leaves 0x6F8880 and lets go of the link +0xD8 (ReleaseRef (0x1FEC30), func_1FEB08
// (0x1FEB08)); frees the block +0x27C (FreeBlockAndData (0x24A4C8)) and the arrays +0x35C and +0x364
// (OperatorDeleteArray (0x202350)) where set, destroys the link (DeletingDtor_1FEFB0 (0x1FEFB0)(link, 2)) and ends in
// Destroy_13B858 (0x13B858)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0015a488 {
PS2X_DECOMP(0x15A488, Destruct_15A488, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), links = obj + 0x38, link = obj + 0xD8;
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x84, 0x692CE0u);
    g.st32(obj + 0x3C, 0x692E40u);
    g.st32(obj + 0x48, 0x692D20u);
    g.st32(obj + 0x34, 0x692E60u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, link});
    call(rdram, ctx, runtime, 0x1FEB08u, {link});
    if (const uint32_t block = g.ld32(obj + 0x27C); block != 0)
        call(rdram, ctx, runtime, 0x24A4C8u, {block});
    for (const uint32_t off : {0x35Cu, 0x364u})
        if (const uint32_t array = g.ld32(obj + off); array != 0)
            call(rdram, ctx, runtime, 0x202350u, {array});
    call(rdram, ctx, runtime, 0x1FEFB0u, {link, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13B858u);
    retVoid(ctx);
}
} // namespace fn_0015a488

// ===== 0x15A578 AddPair_15A578 (was 0015a578_AddPair_15A578.cpp) =====
// 0x15A578 AddPair_15A578(obj, a, b): records the pair of 0x38-byte entries a and b (obj->+0x35C, lower index first)
// in the pair list obj->+0x364 (8 bytes each: entry pointers; count +0x298). The list is made on first use (Alloc
// 0x202490 with (obj->+0x284 * 16, 2); +0x294 = +0x284 * 2, count 0). Pairs where both entries have +0x30 set are
// skipped (returns that +0x30). The new pair is written at the end, then the list is searched for its first copy; only
// a pair not yet listed raises the count. Returns the count (a == b: returns at once, v0 left as it was).
#include "ps2x_decomp.h"
namespace fn_0015a578 {
PS2X_DECOMP(0x15A578, AddPair_15A578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    int64_t first = static_cast<int64_t>(reg64(ctx, 5)), second = static_cast<int64_t>(reg64(ctx, 6));
    const Frame frame(ctx, 0x40);
    if (first == second)
        return retVoid(ctx);
    if (g.ld32(obj + 0x364) == 0)
    {
        const uint32_t n = g.ld32(obj + 0x284);
        g.st32(obj + 0x298, 0);
        g.st32(obj + 0x294, n * 2);
        g.st32(obj + 0x364, call(rdram, ctx, runtime, 0x202490u, {n << 4, 2}));
    }
    if (second < first)
        std::swap(first, second);
    const uint32_t entries = g.ld32(obj + 0x35C);
    const uint32_t low = static_cast<uint32_t>(first) * 0x38u + entries;
    const uint32_t high = static_cast<uint32_t>(second) * 0x38u + entries;
    setReg(ctx, 2, 0x38);
    setReg(ctx, 3, entries);
    setReg(ctx, 4, static_cast<uint32_t>(first) * 0x38u);
    setReg(ctx, 5, low);
    setReg(ctx, 6, high);
    if (g.ld32(low + 0x30) != 0)
    {
        if (const uint32_t other = g.ld32(high + 0x30); other != 0)
            return ret(ctx, other);
    }
    // append the pair at index count (the game reads count and list again for each store)
    {
        const uint32_t count = g.ld32(obj + 0x298);
        g.st32(count * 8 + g.ld32(obj + 0x364), low);
    }
    {
        const uint32_t count = g.ld32(obj + 0x298);
        g.st32(count * 8 + g.ld32(obj + 0x364) + 4, high);
    }
    // index of its first copy
    uint32_t index = 0;
    for (;;)
    {
        const uint32_t pair = index * 8 + g.ld32(obj + 0x364);
        if (g.ld32(pair) == low && g.ld32(pair + 4) == high)
            break;
        ++index;
    }
    setReg(ctx, 7, index);
    const uint32_t count = g.ld32(obj + 0x298);
    if (index != count)
        return ret(ctx, count);
    g.st32(obj + 0x298, index + 1);
    ret(ctx, index + 1);
}
} // namespace fn_0015a578

// ===== 0x15A6A0 SortPairsByDepth (was 0015a6a0_SortPairsByDepth.cpp) =====
// 0x15A6A0 SortPairsByDepth(obj): the array obj->+0x364 of obj->+0x298 pairs {a +0, b +4} (pointers to
// things with a float at +0x1C): first each pair is put in order (swapped when b's float < a's); then for each
// position it looks for the smallest float among the first pointers after it, but (as the game does) does not keep
// where it was and swaps the pair with the one just past the end of the array instead; v0 = the last pair it
// moved, f0 = the last float it read

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0015a6a0 {
PS2X_DECOMP(0x15A6A0, SortPairsByDepth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    int32_t n = static_cast<int32_t>(g.ld32(obj + 0x298));
    const uint32_t arr = g.ld32(obj + 0x364);
    float f0 = ctx->f[0];
    if (n > 0)
    {
        for (uint32_t e = arr; n > 0; e += 8)
        {
            const uint32_t a = g.ld32(e), b = g.ld32(e + 4);
            const float fa = g.ldf(a + 0x1C);
            f0 = g.ldf(b + 0x1C);
            --n;
            if (setCC(ctx, FPU_C_LT_S(f0, fa)))
            {
                g.st32(e, b);
                g.st32(e + 4, a);
            }
        }
        n = static_cast<int32_t>(g.ld32(obj + 0x298));
    }
    uint32_t p = g.ld32(obj + 0x364);
    if (n <= 0)
    {
        ctx->f[0] = f0;
        retVoid(ctx);
        return;
    }
    uint64_t moved = 0;
    for (int32_t left = n; left > 0;)
    {
        float best = g.ldf(g.ld32(p) + 0x1C);
        const int32_t rest = left - 1;
        uint32_t q = p + 8;
        const uint32_t next = q;
        for (int32_t k = rest; k > 0; --k, q += 8)
        {
            f0 = g.ldf(g.ld32(q) + 0x1C);
            if (setCC(ctx, FPU_C_LT_S(f0, best)))
                best = f0;
        }
        moved = g.ldu64(p);
        g.stu64(p, g.ldu64(q));
        g.stu64(q, moved);
        left = rest;
        p = next;
    }
    ctx->f[0] = f0;
    setReg64(ctx, 2, moved);
    retVoid(ctx);
}
} // namespace fn_0015a6a0

// ===== 0x15A778 ResetPose_15A778 (was 0015a778_ResetPose_15A778.cpp) =====
// 0x15A778 ResetPose_15A778(obj): resets the transform block at obj+0x220 (rows 1,0,0 / 0,1,0 / 0,0,1, the rest 0),
// sets flags 0x20003 in +0x22C, copies the 12 bytes at +0x1D0 to +0x250, then for each of the +0x280 entries at +0x35C
// (0x38 bytes each): with +0x30 set, ModuleHook8 (0x24EBA8)(entry + 0x18, entry + 0xC, obj + 0x220); otherwise it
// clears +0x24..+0x2C and calls ModuleHook8(entry + 0x18, entry, obj + 0x1A0).
#include "ps2x_decomp.h"
namespace fn_0015a778 {
PS2X_DECOMP(0x15A778, ResetPose_15A778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t m = obj + 0x220;
    g.stf(m + 0x28, 1.0f);
    g.stf(m + 0x14, 1.0f);
    g.stf(m + 0x00, 1.0f);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
        g.stf(m + off, 0.0f);
    g.st32(obj + 0x22C, g.ld32(obj + 0x22C) | 0x20003u);
    g.stu64(obj + 0x250, g.ldu64(obj + 0x1D0));
    const uint32_t lastWord = g.ld32(obj + 0x1D8);
    g.st32(obj + 0x258, lastWord);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    setReg(ctx, 3, lastWord);
    const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x280));
    if (count <= 0)
        return ret(ctx, static_cast<uint32_t>(count));
    uint32_t entry = g.ld32(obj + 0x35C);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x280)); ++i, entry += 0x38)
    {
        if (g.ld32(entry + 0x30) != 0)
            call(rdram, ctx, runtime, 0x24EBA8u, {entry + 0x18, entry + 0xC, m});
        else
        {
            g.st32(entry + 0x24, 0);
            g.st32(entry + 0x28, 0);
            g.st32(entry + 0x2C, 0);
            call(rdram, ctx, runtime, 0x24EBA8u, {entry + 0x18, entry, obj + 0x1A0});
        }
    }
    ret(ctx, 0u);
}
} // namespace fn_0015a778

// ===== 0x15A878 LiftPointsOntoDome (was 0015a878_LiftPointsOntoDome.cpp) =====
// 0x15A878 LiftPointsOntoDome(obj): for each of the obj->+0x280 points at obj->+0x35C (0x38 bytes each):
// x and z = the point's x and z / obj->+0x290, s = x*x + z*z held at 1, y = -sqrt(1 - s) (through 0x26D4B8 when the
// quick square root is not a number); then (x, y, z) * obj->+0x368 goes to the point's +0xC; returns the count when
// there are none, else 0 (f0 = the last scaled z)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0015a878 {
PS2X_DECOMP(0x15A878, LiftPointsOntoDome, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(g.ld32(obj + 0x280));
    uint32_t e = g.ld32(obj + 0x35C);
    if (n <= 0)
    {
        ret(ctx, static_cast<uint32_t>(n));
        return;
    }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x280)); e += 0x38)
    {
        const float scale = g.ldf(obj + 0x290);
        float x = FPU_DIV_S(g.ldf(e + 0), scale);
        float z = FPU_DIV_S(g.ldf(e + 8), scale);
        float s = FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(z, z));
        if (!setCC(ctx, FPU_C_LT_S(1.0f, s)))
        {
        }
        else
            s = 1.0f;
        ctx->f[12] = FPU_SUB_S(1.0f, s);
        ctx->f[0] = FPU_SQRT_S(ctx->f[12]);
        if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[0])))
            call(rdram, ctx, runtime, 0x26D4B8u);
        float y = FPU_NEG_S(ctx->f[0]);
        ++i;
        const float k = g.ldf(obj + 0x368);
        x = FPU_MUL_S(x, k);
        z = FPU_MUL_S(z, k);
        y = FPU_MUL_S(y, k);
        g.stf(e + 0xC, x);
        g.stf(e + 0x10, y);
        g.stf(e + 0x14, z);
        ctx->f[0] = z;
    }
    ret(ctx, 0);
}
} // namespace fn_0015a878

// ===== 0x15A9A8 StaticConstructors_15A9A8 (was 0015a9a8_StaticConstructors_15A9A8.cpp) =====
// 0x15A9A8 StaticConstructors_15A9A8(): runs the static constructors of one source file: func_15A3A0 (0x15A3A0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015a9a8 {
PS2X_DECOMP(0x15A9A8, StaticConstructors_15A9A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x15A3A0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0015a9a8

// ===== 0x15A9C8 StaticDestructors_15A9C8 (was 0015a9c8_StaticDestructors_15A9C8.cpp) =====
// 0x15A9C8 StaticDestructors_15A9C8(): runs the static destructors of one source file: func_15A3A0 (0x15A3A0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015a9c8 {
PS2X_DECOMP(0x15A9C8, StaticDestructors_15A9C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x15A3A0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0015a9c8

// ===== 0x15A9E8 Construct_15A9E8 (was 0015a9e8_Construct_15A9E8.cpp) =====
// 0x15A9E8 Construct_15A9E8(trail, desc, owner, word): sets up a ribbon trail from its description: +0xB4 = word,
// the point count (byte desc+0) and its halfword ids (desc+2...) copied, the material words +0x14 / +0x18, the step
// 1 / (count - 1) at +0x2C, widths (+0x48 = 1, +0x4C = 1/8), and two vertex pools (func_2023C0(0x1C, 2) headers
// {lists, count, 0, 0, buffer, 1, lists}: 4 lists over count * 0x90 bytes, then 0x80 lists over count * 0x180 * 12
// bytes; each list of 0x14 bytes points at three 12-byte vertex runs of `count` each in the buffer). Builds its
// clump (func_15CEB8(trail, count, +0x18, 0x80)) at +0x24, adds it to the owner's list (CallOnOwnerList_17BA40 on
// 0x33870C), and for the first part of +0x14 with id 0xA0B (FindNthMatch_196D70) makes a 0x14-byte target {part,
// 0, element array (FindSlotById275F30, CreateElementArray(1, ...), func_275570)} hooked by CallTargetHook_15CAE0
// at +0x28. Then its atomics' callback 0x15CB08 fills +0x3C, +0x94 = 1, StartSlotMode3 (+0x3C, trail). Returns
// trail.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015a9e8 {
PS2X_DECOMP(0x15A9E8, Construct_15A9E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t trail = arg(ctx, 0), desc = arg(ctx, 1), owner = arg(ctx, 2), word = arg(ctx, 3);
    const Frame frame(ctx, 0x70);
    const uint32_t newBlock = 0x2023C0u, newArray = 0x202490u;
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };

    g.st32(trail + 0xB4, word);
    g.stf(trail + 0x48, fbits(0x3F800000u));
    g.st32(trail + 0x28, 0);
    g.st32(trail + 0x34, 0);
    g.st32(trail + 0x38, 0);
    g.st8(trail, g.ld8(desc));
    for (uint32_t i = 0; i < g.ld8(trail); ++i)
        g.st16(trail + 2 + 2 * i, g.ld16(desc + 2 + 2 * i));
    g.st32(trail + 0x14, g.ld32(desc + 0x14));
    g.st32(trail + 0xA8, 0);
    g.st32(trail + 0xB0, 0);
    g.st32(trail + 0xAC, 0);
    g.st32(trail + 0x18, g.ld32(desc + 0x18));
    const uint32_t points = g.ld8(desc);
    g.st32(trail + 0x40, 0);
    g.st8(trail + 0x30, uint8_t(points));
    g.stf(trail + 0x4C, fbits(0x3E000000u)); // 1/8
    // PS2RECOMP-QUIRK: cvt.s.w / div.s go through the recompiler's FPU helpers.
    g.stf(trail + 0x2C, div_s(fbits(0x3F800000u), cvtsw(int32_t((points & 0xFF) - 1))));

    // a vertex pool: `lists` lists of three runs of `count` 12-byte vertices
    const auto makePool = [&](uint32_t lists, uint32_t bytes) {
        const uint32_t pool = call(rdram, ctx, runtime, newBlock, {0x1C, 2});
        const uint32_t count = g.ld8(trail + 0x30);
        const uint32_t size = bytes == 0x90 ? mult(count, 0x90) : mult(mult(count, 0x180), 0xC);
        g.st32(pool + 0x14, 1);
        g.st32(pool + 0x18, lists);
        g.st32(pool, 0);
        g.st32(pool + 4, count);
        g.st32(pool + 8, 0);
        g.st32(pool + 0xC, 0);
        g.st32(pool + 0x10, 0);
        g.st32(pool + 0x10, call(rdram, ctx, runtime, newArray, {size, 2}));
        const uint32_t listBytes = mult(g.ld32(pool + 0x18), 0x14);
        g.st32(pool, call(rdram, ctx, runtime, newArray, {listBytes, 2}));
        // each list's first run, then its second and third
        uint32_t run = 0;
        if (int32_t(g.ld32(pool + 0x18)) > 0)
        {
            for (int32_t i = 0; i < int32_t(g.ld32(pool + 0x18)); ++i)
            {
                const uint32_t offset = mult(run, 0xC);
                run += count;
                g.st32(g.ld32(pool) + 0x14 * uint32_t(i), g.ld32(pool + 0x10) + offset);
            }
            setReg(ctx, 8, 0xC);
        }
        if (int32_t(g.ld32(pool + 0x18)) > 0)
        {
            int32_t i = 0;
            for (; i < int32_t(g.ld32(pool + 0x18)); ++i)
            {
                const uint32_t second = mult(run, 0xC);
                run += count;
                const uint32_t third = mult(run, 0xC);
                run += count;
                g.st32(g.ld32(pool) + 0x14 * uint32_t(i) + 0xC, g.ld32(pool + 0x10) + second);
                g.st32(g.ld32(pool) + 0x14 * uint32_t(i) + 0x10, g.ld32(pool + 0x10) + third);
            }
            setReg(ctx, 8, 0x14 * uint32_t(i));
            setReg(ctx, 9, 0xC);
        }
        return pool;
    };
    g.st32(trail + 0x1C, makePool(4, 0x90));
    g.st32(trail + 0x20, makePool(0x80, 0x180));

    // the clump, the owner's list and the target part
    const uint32_t clump = call(rdram, ctx, runtime, 0x15CEB8u, {trail, g.ld8(trail + 0x30), g.ld32(trail + 0x18), 0x80});
    g.st32(trail + 0x24, clump);
    call(rdram, ctx, runtime, 0x17BA40u, {g.ld32(0x33870Cu), clump, owner}); // CallOnOwnerList_17BA40
    for (uint32_t n = 0;; ++n)
    {
        const uint32_t part = call(rdram, ctx, runtime, 0x196D70u, {g.ld32(trail + 0x14), n}); // FindNthMatch_196D70
        if (part == 0)
            break;
        if (g.ld32(g.ld32(part)) != 0xA0B)
            continue;
        const uint32_t target = call(rdram, ctx, runtime, newBlock, {0x14, 2});
        g.st32(target, part);
        const uint32_t slot = call(rdram, ctx, runtime, 0x275F30u, {g.ld32(g.ld32(part))}); // FindSlotById275F30
        const uint32_t elements = call(rdram, ctx, runtime, 0x276380u, {1, g.ld32(slot + 4)}); // CreateElementArray
        g.st32(target + 8, elements);
        call(rdram, ctx, runtime, 0x275570u, {elements, g.ld32(target)});
        g.st32(target + 4, 0);
        call(rdram, ctx, runtime, 0x15CAE0u, {target}); // CallTargetHook_15CAE0
        g.st32(trail + 0x28, target);
        break;
    }
    g.st32(trail + 0x3C, 0);
    g.st32(trail + 0x94, 1);
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(trail + 0x24), 0x15CB08u, trail + 0x3C}); // RpClumpForAllAtomics
    g.st32(trail + 0x90, 0);
    call(rdram, ctx, runtime, 0x1DCEC0u, {g.ld32(trail + 0x3C), trail}); // StartSlotMode3
    g.st32(trail + 0xA4, 0);
    ret(ctx, trail);
}
} // namespace fn_0015a9e8

// ===== 0x15AE10 UpdateTrail_15AE10 (was 0015ae10_UpdateTrail_15AE10.cpp) =====
// 0x15AE10 UpdateTrail(trail, points, from, dt f12): adds the newest sample of a ribbon trail. The trail keeps a ring
// (+0x1C: records 0x14 bytes {points, alpha, time, tangents in, tangents out}, points +4, count +8, write +0xC,
// capacity +0x18) of +0x30 (a byte) points each, relative to the origin +0x98. A reset (+0x94) takes the origin from
// from+0x30 or the first point (Destroy24BCD0And2264B8 0x226760 on +0x24's +4); with from, the origin moves to
// from+0x30 and the move is kept (+0xA8) to be applied once more when +0xA4 is set (LinkIntoList731084 0x2264B8
// after each). A frozen trail (+0x34) only ticks its times (TickRingTimes 0x15CC18, rate dt * 10) and refits its
// bounds (FitBoundsToTrail 0x15C818). Otherwise the points (made relative) go in at the write slot with alpha from the
// animation (+0x28's +0xC, clamped to 0..1) and time newest + dt; +0x48 / +0x4C follow the animation's speed. The
// samples since the last update (+0x90 of them, parameters at +0x54 + 8 k, records at +0x50 + 8 k) are redone along
// the Hermite curve through the three newest records (tangents from the neighbours, lengths as Vec3Length 0x24EAA0
// gives them for the first difference twice, as the game does). When the newest moved more than +0x4C, up to 8 new
// samples (SoftFloatToUInt 0x1F8088 of distance / +0x4C + 1) go in along the curve (PushRingSample 0x15CCE8) with
// tangents square to the newest step; else the newest goes in as it is. Then the bounds are refitted and the
// animation (+0x28: {anim, time, interpolator}) moves on by dt, at most to its end (AnimInterpolatorAddTime 0x275930,
// CallTargetHook_15CAE0). Leaves the registers the callees see, f12 and lo / hi as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015ae10 {
PS2X_DECOMP(0x15AE10, UpdateTrail, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t trail = arg(ctx, 0), points = arg(ctx, 1), from = arg(ctx, 2);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x200);
    const uint32_t sp = frame.at(0);
    const int saves[9][2] = {{16, 0x1D0}, {17, 0x1C0}, {20, 0x190}, {18, 0x1B0}, {19, 0x1A0},
                             {21, 0x180}, {22, 0x170}, {23, 0x160}, {31, 0x150}};
    const int fsaves[3][2] = {{22, 0x1F0}, {21, 0x1E8}, {20, 0x1E0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    for (const auto &fv : fsaves)
        g.stf(frame.at(static_cast<uint32_t>(fv[1])), ctx->f[fv[0]]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        for (const auto &fv : fsaves)
            ctx->f[fv[0]] = g.ldf(frame.at(static_cast<uint32_t>(fv[1])));
        ret(ctx, v0);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto S = [](uint32_t v) { return sext(v); };
    const auto lt = [](uint32_t x, uint32_t y) { return static_cast<int32_t>(x) < static_cast<int32_t>(y); };
    const auto ld64 = [&](uint32_t at) { return static_cast<uint64_t>(g.ld32(at)) | static_cast<uint64_t>(g.ld32(at + 4u)) << 32; };
    const auto copy12 = [&](uint32_t to, uint32_t fromAt) {
        const uint64_t lo8 = ld64(fromAt);
        const uint32_t w = g.ld32(fromAt + 8u);
        g.st32(to, static_cast<uint32_t>(lo8));
        g.st32(to + 4u, static_cast<uint32_t>(lo8 >> 32));
        g.st32(to + 8u, w);
        return std::pair<uint64_t, uint32_t>{lo8, w};
    };
    constexpr uint32_t kDestroy = 0x226760u, kLink = 0x2264B8u, kFit = 0x15C818u, kPush = 0x15CCE8u;
    constexpr uint32_t kNormalize = 0x24EA20u, kLength = 0x24EAA0u;
    const uint32_t origin = trail + 0x98u, ring = g.ld32(trail + 0x1Cu);
    (void)ring;
    reload();

    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s / div.s / sqrt.s / cvt.s.w / c.lt.s / c.eq.s with host float rules
    // the origin
    if (g.ld32(trail + 0x94u) != 0) // a reset
    {
        if (points == 0)
        {
            g.st32(trail + 0x38u, 1u);
            return finish(1u);
        }
        a1 = S(origin);
        g.st32(trail + 0x94u, 0u);
        if (from != 0)
            copy12(origin, from + 0x30u);
        else
        {
            const auto [lo8, w] = copy12(origin, points);
            t0 = lo8;
            t1 = S(w);
        }
        a2 = 0;
        a0 = S(g.ld32(g.ld32(trail + 0x24u) + 4u));
        callAt(kDestroy);
    }
    a2 = 0;
    const auto moveOrigin = [&]() {
        const uint32_t node = g.ld32(g.ld32(trail + 0x24u) + 4u);
        a1 = S(origin);
        a0 = S(node);
        callAt(kDestroy);
        a0 = S(node);
        callAt(kLink);
    };
    if (from != 0) // follow from+0x30, keeping the move
    {
        const float ox = g.ldf(origin), oy = g.ldf(origin + 4u), oz = g.ldf(origin + 8u);
        const float dx = sub_s(g.ldf(from + 0x30u), ox);
        g.stf(trail + 0xA8u, dx);
        const float dy = sub_s(g.ldf(from + 0x34u), oy);
        g.stf(trail + 0xACu, dy);
        const float dz = sub_s(g.ldf(from + 0x38u), oz);
        g.stf(trail + 0xB0u, dz);
        g.stf(origin, add_s(ox, dx));
        g.stf(origin + 4u, add_s(oy, dy));
        g.stf(origin + 8u, add_s(oz, dz));
        moveOrigin();
    }
    a2 = 0;
    if (g.ld32(trail + 0xA4u) != 0) // the kept move once more
    {
        g.st32(trail + 0xA4u, 0u);
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(origin + k, add_s(g.ldf(origin + k), g.ldf(trail + 0xA8u + k)));
        moveOrigin();
    }
    a0 = S(trail);
    if (g.ld32(trail + 0x34u) != 0) // frozen: only the times
    {
        g.stf(trail + 0x44u, mul_s(dt, 10.0f));
        callAt(0x15CC18u); // TickRingTimes
        a0 = S(trail);
        return finish(callAt(kFit));
    }

    // the points, relative to the origin
    a0 = 0;
    if (g.ld8(trail + 0x30u) != 0)
        for (uint32_t i = 0, p = points; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld8(trail + 0x30u)); p += 0xCu)
        {
            const float px = g.ldf(p), py = g.ldf(p + 4u), pz = g.ldf(p + 8u);
            g.stf(p, sub_s(px, g.ldf(origin)));
            g.stf(p + 4u, sub_s(py, g.ldf(origin + 4u)));
            g.stf(p + 8u, sub_s(pz, g.ldf(origin + 8u)));
            a0 = ++i;
        }
    // alpha and the step length from the animation
    float alpha = 1.0f, newestTime = 0.0f;
    const uint32_t anim = g.ld32(trail + 0x28u);
    if (anim != 0)
    {
        const float speed = g.ldf(anim + 0x10u);
        if (lt_s(2.0f, speed))
        {
            g.stf(trail + 0x48u, speed);
            g.stf(trail + 0x4Cu, mul_s(add_s(mul_s(sub_s(speed, 2.0f), 19.0f), 16.0f), fbits(0x3C000000u)));
        }
        else
        {
            const float half = mul_s(speed, 0.5f);
            g.stf(trail + 0x48u, half);
            if (lt_s(half, fbits(0x3D4CCCCDu)))
                g.stf(trail + 0x48u, fbits(0x3D4CCCCDu));
            else if (lt_s(1.0f, half))
                g.stf(trail + 0x48u, 1.0f);
        }
        alpha = g.ldf(g.ld32(trail + 0x28u) + 0xCu);
    }
    uint32_t rg = g.ld32(trail + 0x1Cu);
    a0 = S(rg);
    // the n-th newest record of the ring (raw index, before the count check)
    const auto rawIndex = [&](uint32_t n, uint32_t count, uint32_t write, uint32_t cap) {
        const uint32_t i = lt(n, count) ? n : count - 1u;
        return lt(write, i + 1u) ? (write - 1u) - (i - cap) : (write - 1u) - i;
    };
    if (static_cast<int32_t>(g.ld32(rg + 8u)) > 0) // the newest record's time
    {
        uint32_t at = rawIndex(0u, g.ld32(rg + 8u), g.ld32(rg + 0xCu), g.ld32(rg + 0x18u));
        if (!lt(at, g.ld32(rg + 8u)))
            at = 0;
        a1 = S(at);
        const uint32_t rec = g.ld32(rg) + mult(at, 0x14u);
        a0 = S(rec);
        for (uint32_t k = 0; k < 0x14u; k += 4u)
            g.st32(sp + k, g.ld32(rec + k));
        newestTime = add_s(g.ldf(sp + 8u), dt);
    }
    // the points go in at the write slot
    rg = g.ld32(trail + 0x1Cu);
    a2 = S(rg);
    a1 = 0x14u;
    a3 = 0;
    const uint32_t slot = g.ld32(rg) + mult(g.ld32(rg + 0xCu), 0x14u);
    a0 = S(slot);
    if (static_cast<int32_t>(g.ld32(rg + 4u)) > 0)
    {
        uint32_t src = points;
        for (uint32_t off = 0; static_cast<int32_t>(static_cast<uint32_t>(a3)) < static_cast<int32_t>(g.ld32(rg + 4u)); off += 0xCu, src += 0xCu)
        {
            const uint32_t to = g.ld32(slot) + off;
            a3 = a3 + 1u;
            const auto [lo8, w] = copy12(to, src);
            t0 = lo8;
            t1 = S(w);
            a1 = S(src + 0xCu);
        }
    }
    float clamped = alpha;
    if (lt_s(alpha, 0.0f))
        clamped = 0.0f;
    else if (lt_s(1.0f, alpha))
        clamped = 1.0f;
    g.stf(slot + 8u, newestTime);
    g.stf(slot + 4u, clamped);
    {
        const uint32_t count = g.ld32(rg + 8u);
        a0 = S(count);
        g.st32(rg + 0xCu, g.ld32(rg + 0xCu) + 1u);
        if (lt(count, g.ld32(rg + 0x18u)))
            g.st32(rg + 8u, count + 1u);
        if (g.ld32(rg + 0xCu) == g.ld32(rg + 0x18u))
            g.st32(rg + 0xCu, 0u);
    }

    // the four newest records
    rg = g.ld32(trail + 0x1Cu);
    a2 = S(rg);
    t0 = S(rg);
    uint32_t recs[4];
    {
        const uint32_t base = g.ld32(rg);
        uint32_t raw = rawIndex(0u, g.ld32(rg + 8u), g.ld32(rg + 0xCu), g.ld32(rg + 0x18u));
        for (uint32_t n = 0; n < 4u; ++n)
        {
            const uint32_t count = g.ld32(rg + 8u);
            if (!lt(raw, count))
                raw = 0;
            recs[n] = g.ld32(rg) + mult(raw, 0x14u);
            if (n < 3u)
            {
                a3 = S(raw);
                a1 = S(n == 0 ? raw * 0x14u : count - 1u);
                a0 = S(n == 0 ? count - 1u : raw * 0x14u);
                t1 = S(lt(n + 1u, count) ? n + 1u : count - 1u);
                raw = rawIndex(n + 1u, count, g.ld32(rg + 0xCu), g.ld32(rg + 0x18u));
            }
            else
            {
                a1 = S(raw);
                a3 = 0;
                a0 = S(base);
            }
            a2 = S(base);
        }
    }
    const uint32_t r0 = recs[0], r1 = recs[1], r2 = recs[2], r3 = recs[3]; // s3 s1 s2 s5
    const auto pt = [&](uint32_t rec, uint32_t off) { return g.ld32(rec) + off; };
    const uint32_t n = g.ld8(trail + 0x30u);
    t0 = n;
    // how far the newest moved
    ctx->f[12] = -1.0f;
    if (n != 0)
    {
        a2 = n;
        a1 = 0xCu;
        a0 = mult(0u, 0xCu);
        for (uint32_t i = 0; i < n;)
        {
            const uint32_t off = static_cast<uint32_t>(a0);
            const float dx = sub_s(g.ldf(pt(r0, off)), g.ldf(pt(r1, off)));
            g.stf(sp, dx);
            const float dy = sub_s(g.ldf(pt(r0, off) + 4u), g.ldf(pt(r1, off) + 4u));
            g.stf(sp + 4u, dy);
            const float dz = sub_s(g.ldf(pt(r0, off) + 8u), g.ldf(pt(r1, off) + 8u));
            g.stf(sp + 8u, dz);
            const float d = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
            if (lt_s(ctx->f[12], d))
                ctx->f[12] = d;
            i = (i + 1u) & 0xFFu;
            a3 = i;
            a0 = mult(i, 0xCu);
        }
    }
    float moved = sqrt_s(ctx->f[12]); // f21
    if (!eq_s(moved, moved))
    {
        callAt(0x26D4B8u); // Sqrtf26D4B8
        moved = ctx->f[0];
    }

    const auto vsub = [&](uint32_t to, uint32_t ra, uint32_t rb, uint32_t off) { // to = point a - point b
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(to + k, sub_s(g.ldf(pt(ra, off) + k), g.ldf(pt(rb, off) + k)));
    };
    const auto normalize = [&](uint32_t v) { a0 = S(v); a1 = a0; callAt(kNormalize); };
    const auto length = [&](uint32_t v) { a0 = S(v); callAt(kLength); return ctx->f[0]; };
    // tangents of record at: direction norm(a - b), times the length of (c - d) as the game takes it twice
    // (the vector at sp+0xD0 / sp+0x100 is worked out but not used)
    const auto tangents = [&](uint32_t at, uint32_t ra, uint32_t rb, uint32_t rc, uint32_t rd, uint32_t rf,
                              uint32_t dirAt, uint32_t lenAt, uint32_t countAt) {
        if (!(static_cast<int32_t>(g.ld32(countAt)) > 0))
            return;
        for (uint32_t i = 0, off = 0; i == 0 || lt(i, g.ld32(countAt)); ++i, off += 0xCu)
        {
            vsub(dirAt, ra, rb, off);
            normalize(dirAt);
            vsub(lenAt, ra, rc, off);
            vsub(lenAt + 0x10u, rd, rf, off);
            const float l0 = length(lenAt);
            const float l1 = length(lenAt);
            for (uint32_t k = 0; k < 12u; k += 4u)
                g.stf(g.ld32(at + 0xCu) + off + k, mul_s(g.ldf(dirAt + k), l0));
            for (uint32_t k = 0; k < 12u; k += 4u)
                g.stf(g.ld32(at + 0x10u) + off + k, mul_s(g.ldf(dirAt + k), l1));
        }
    };
    // Hermite weights h00 h01 h10 h11 for t, in the game's order
    struct Weights { float h00, h01, h10, h11; };
    const auto weights = [](float t) {
        const float t2 = mul_s(t, t), t3 = mul_s(t2, t), t2x3 = mul_s(t2, 3.0f);
        Weights w;
        w.h10 = add_s(sub_s(t3, add_s(t2, t2)), t);
        w.h00 = add_s(sub_s(add_s(t3, t3), t2x3), 1.0f);
        w.h01 = add_s(mul_s(t3, -2.0f), t2x3);
        w.h11 = sub_s(t3, t2);
        return w;
    };
    // out[i] = pa * h00 + pb * h01 + tc * h10 + td * h11 for the points of the records at the stack words
    // aAt / bAt and the tangents +0xC of the one at cAt and +0x10 of the one at dAt; out from the word at outAt,
    // the weights from wAt
    const auto curve = [&](uint32_t outAt, uint32_t aAt, uint32_t bAt, uint32_t cAt, uint32_t dAt, uint32_t wAt,
                           uint32_t countAt) {
        a2 = 0;
        if (!(static_cast<int32_t>(g.ld32(countAt)) > 0))
            return;
        a1 = 0;
        do
        {
            const uint32_t off = static_cast<uint32_t>(a1);
            const uint32_t out = g.ld32(outAt) + off;
            a0 = S(out);
            float acc[3];
            for (uint32_t k = 0; k < 3u; ++k)
            {
                acc[k] = mul_s(g.ldf(g.ld32(g.ld32(aAt)) + off + 4u * k), g.ldf(wAt));
                g.stf(out + 4u * k, acc[k]);
            }
            const uint32_t terms[3][3] = {{bAt, 0x0u, 4u}, {cAt, 0xCu, 8u}, {dAt, 0x10u, 0xCu}};
            for (const auto &tm : terms)
                for (uint32_t k = 0; k < 3u; ++k)
                {
                    acc[k] = add_s(acc[k], mul_s(g.ldf(g.ld32(g.ld32(tm[0]) + tm[1]) + off + 4u * k), g.ldf(wAt + tm[2])));
                    g.stf(out + 4u * k, acc[k]);
                }
            a2 = a2 + 1u;
            a1 = off + 0xCu;
        } while (lt(static_cast<uint32_t>(a2), g.ld32(countAt)));
    };
    const auto lerp = [](float a, float b, float t) { return add_s(mul_s(sub_s(a, b), t), b); }; // b + (a - b) t

    if (g.ld32(trail + 0x90u) != 0) // redo the samples since the last update along the new curve
    {
        g.st32(sp + 0x94u, sp + 0x34u);
        g.st32(sp + 0x30u, g.ld8(trail + 0x30u));
        g.st32(sp + 0x20u, r0);
        g.st32(sp + 0x24u, r1);
        g.st32(sp + 0x28u, r2);
        g.st32(sp + 0x2Cu, r3);
        tangents(r2, r1, r3, r2, r3, r2, sp + 0xB0u, sp + 0xC0u, sp + 0x30u);
        tangents(r1, r0, r2, r1, r2, r1, sp + 0xB0u, sp + 0xC0u, sp + 0x30u);
        if (g.ld32(trail + 0x90u) != 0)
        {
            t1 = S(sp + 0x94u);
            for (uint32_t k = 0;;)
            {
                a3 = k * 8u;
                const float t = g.ldf(trail + 0x54u + k * 8u);
                t0 = k + 1u;
                a2 = 0;
                const Weights w = weights(t);
                g.stf(sp + 4u, w.h01);
                g.stf(sp + 0xCu, w.h11);
                g.stf(sp, w.h00);
                g.stf(sp + 8u, w.h10);
                curve(sp + 0x94u, sp + 0x28u, sp + 0x24u, sp + 0x28u, sp + 0x24u, sp, sp + 0x30u);
                const uint32_t ra = g.ld32(sp + 0x24u), rb = g.ld32(sp + 0x28u);
                a2 = 0;
                a0 = g.ld8(trail + 0x30u);
                g.stf(sp + 0x98u, lerp(g.ldf(ra + 4u), g.ldf(rb + 4u), t));
                g.stf(sp + 0x9Cu, lerp(g.ldf(ra + 8u), g.ldf(rb + 8u), t));
                if (a0 != 0)
                {
                    a3 = S(trail + 0x50u + k * 8u);
                    a1 = 0;
                    do
                    {
                        const uint32_t off = static_cast<uint32_t>(a1);
                        const uint32_t rec = g.ld32(static_cast<uint32_t>(a3));
                        a2 = a2 + 1u;
                        const uint32_t src = g.ld32(sp + 0x94u) + off;
                        const auto [lo8, wd] = copy12(g.ld32(rec) + off, src);
                        (void)lo8;
                        a0 = S(wd);
                        a1 = off + 0xCu;
                    } while (static_cast<uint32_t>(a2) < g.ld8(trail + 0x30u));
                }
                k = static_cast<uint32_t>(t0);
                if (!(k < g.ld32(trail + 0x90u)))
                    break;
            }
        }
    }

    a1 = S(r0);
    // PS2RECOMP-QUIRK: div.s by zero when the step +0x4C or the sample count is 0
    if (lt_s(moved, g.ldf(trail + 0x4Cu)) || lt(g.ld32(g.ld32(trail + 0x1Cu) + 8u), 2u))
    {
        a0 = S(trail);
        callAt(kPush);
        g.st32(trail + 0x90u, 0u);
    }
    else
    {
        ctx->f[12] = add_s(div_s(moved, g.ldf(trail + 0x4Cu)), 1.0f);
        callAt(0x1F8088u); // SoftFloatToUInt
        uint64_t steps = reg64(ctx, 2); // s7
        a1 = g.ld8(trail + 0x30u);
        a0 = steps < 9u ? 1u : 0u;
        if (a0 == 0)
            steps = 8u;
        const uint32_t s7 = static_cast<uint32_t>(steps);
        // the stack record: {s3, s1, s2, s2, n}, points at sp+0x14, alpha +0x78, time +0x7C (head at sp+0x74)
        g.st32(sp + 0x74u, sp + 0x14u);
        g.st32(sp, r0);
        g.st32(sp + 4u, r1);
        g.st32(sp + 8u, r2);
        g.st32(sp + 0xCu, r2);
        g.st32(sp + 0x10u, static_cast<uint32_t>(a1));
        if (a1 != 0)
            tangents(r1, r0, r2, r1, r2, r1, sp + 0xE0u, sp + 0xF0u, sp + 0x10u);
        // the newest record's own line: its first point minus its last
        a0 = 0xCu;
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            const uint32_t last = mult(g.ld32(sp + 0x10u), 0xCu) + g.ld32(r0);
            g.stf(sp + 0x110u + k, sub_s(g.ldf(g.ld32(r0) + k), g.ldf(last - 0xCu + k)));
        }
        normalize(sp + 0x110u);
        // the newest tangents: square to that line in the plane of the last step, as long as the step
        for (uint32_t i = 0, off = 0; lt(i, g.ld32(sp + 0x10u)); ++i, off += 0xCu)
        {
            vsub(sp + 0x120u, r0, r1, off);
            const float len = length(sp + 0x120u);
            const float cx = g.ldf(sp + 0x120u), cy = g.ldf(sp + 0x124u), cz = g.ldf(sp + 0x128u);
            const float dx = g.ldf(sp + 0x110u), dy = g.ldf(sp + 0x114u), dz = g.ldf(sp + 0x118u);
            const float ex = sub_s(mul_s(cy, dz), mul_s(cz, dy));
            const float ez = sub_s(mul_s(cx, dy), mul_s(cy, dx));
            const float ey = sub_s(mul_s(cz, dx), mul_s(cx, dz));
            g.stf(sp + 0x130u, ex);
            g.stf(sp + 0x138u, ez);
            g.stf(sp + 0x134u, ey);
            g.stf(sp + 0x148u, sub_s(mul_s(dx, ey), mul_s(dy, ex)));
            g.stf(sp + 0x144u, sub_s(mul_s(dz, ex), mul_s(dx, ez)));
            g.stf(sp + 0x140u, sub_s(mul_s(dy, ez), mul_s(dz, ey)));
            normalize(sp + 0x140u);
            copy12(g.ld32(r0 + 0x10u) + off, sp + 0x140u);
            for (uint32_t k = 0; k < 12u; k += 4u)
                g.stf(g.ld32(r0 + 0xCu) + off + k, mul_s(g.ldf(sp + 0x140u + k), len));
        }
        // PS2RECOMP-QUIRK: div.s 1 / 0 when SoftFloatToUInt answers 0
        const float step = div_s(1.0f, cvtsw(static_cast<int32_t>(s7)));
        a0 = 0;
        float t = step;
        for (uint32_t j = 0; s7 != 0;)
        {
            g.stf(trail + 0x54u + j * 8u, t);
            const Weights w = weights(t);
            a2 = 0;
            g.stf(sp + 0x94u, w.h01);
            g.stf(sp + 0x9Cu, w.h11);
            const float next = add_s(t, step);
            g.stf(sp + 0x90u, w.h00);
            g.stf(sp + 0x98u, w.h10);
            curve(sp + 0x74u, sp + 4u, sp, sp, sp + 4u, sp + 0x90u, sp + 0x10u);
            const uint32_t ra = g.ld32(sp), rb = g.ld32(sp + 4u);
            a0 = S(trail);
            a1 = S(sp + 0x74u);
            g.stf(sp + 0x78u, lerp(g.ldf(ra + 4u), g.ldf(rb + 4u), t));
            g.stf(sp + 0x7Cu, lerp(g.ldf(ra + 8u), g.ldf(rb + 8u), t));
            const uint32_t rec = callAt(kPush);
            a0 = ++j;
            g.st32(trail + 0x50u + (j - 1u) * 8u, rec);
            t = next;
            if (!(j < s7))
                break;
        }
        g.st32(trail + 0x90u, s7);
    }
    a0 = S(trail);
    uint32_t v0 = callAt(kFit);

    // the animation moves on by dt, at most to its end
    const uint32_t an = g.ld32(trail + 0x28u);
    if (an != 0)
    {
        float by = dt;
        const float now = g.ldf(an + 4u), end = g.ldf(g.ld32(an) + 0xCu);
        if (lt_s(end, add_s(by, now)))
            by = sub_s(end, now);
        a0 = S(g.ld32(an + 8u));
        ctx->f[12] = by;
        callAt(0x275930u); // AnimInterpolatorAddTime
        g.stf(an + 4u, add_s(g.ldf(an + 4u), by));
        a0 = S(an);
        v0 = callAt(0x15CAE0u); // CallTargetHook_15CAE0
    }
    return finish(v0);
}
} // namespace fn_0015ae10

// ===== 0x15C300 DrawRibbonTrail_15C300 (was 0015c300_DrawRibbonTrail_15C300.cpp) =====
// 0x15C300 DrawRibbonTrail(trail): draws a ribbon from the newest records of a ring (+0x20: records 0x14 bytes
// {points, alpha, along}, count +8, capacity +0xC, head +0x18; read newest first). Each record gives one column of
// +0x30 (a byte) points (12 bytes each, from its first word). Along the trail u runs from (along - the first's) * k
// (k = 15 for a long trail, +0x48 over 2, else 3 / +0x48) and alpha falls by a step (1/128, or +0x4C / 15 / +0x48)
// from 1, times the record's alpha * 255 (0 for the first, clamped to 255). Columns whose neighbours are both clear
// are left out. v runs down a column by +0x2C. Each column after the first is joined to the one before by two
// triangles per point. The vertices (0x24 bytes: position, colour = alpha in all four bytes, u, v) are built on the
// stack from sp, the indices (16-bit) from sp+0x4800, a 12-byte record table at sp+0x59E0. With any triangles, the
// state hooks at [0x730FD8] (+0x14 get, +0x10 set) set texture +0x40 and blending, the packet goes to the GS
// (SendPacketToGs 0x247FA8 with +0x24's +4 + 0x10, 0x19) and is drawn (Im2DRenderPrimitive 3), and the two saved
// states are put back. Leaves lo / hi, f0 and the registers the hooks see as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015c300 {
PS2X_DECOMP(0x15C300, DrawRibbonTrail, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t trail = arg(ctx, 0);
    const Frame frame(ctx, 0x60B0);
    const uint32_t sp = frame.at(0);
    const int saves[9][2] = {{17, 0x6090}, {18, 0x6080}, {21, 0x6050}, {23, 0x6030}, {16, 0x60A0},
                             {19, 0x6070}, {20, 0x6060}, {22, 0x6040}, {31, 0x6020}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 12; ++k)
            g.st8(to + k, g.ld8(from + k));
    };
    const uint32_t vertices = sp, indexStart = sp + 0x4800u, table = sp + 0x59E0u;
    // a0-t3 as the game leaves them for the first hook call
    uint32_t a0, a1, a2, a3, t0, t1 = static_cast<uint32_t>(reg64(ctx, 9)), t2 = indexStart, t3 = 0;

    // which record is the n-th newest
    const auto recordOf = [&](uint32_t ring, uint32_t n) {
        const uint32_t count = g.ld32(ring + 8u), cap = g.ld32(ring + 0xCu);
        const uint32_t i = lt(n, count) ? n : count - 1u;
        uint32_t at = lt(cap, i + 1u) ? (cap - 1u) - (i - g.ld32(ring + 0x18u)) : (cap - 1u) - i;
        if (!lt(at, g.ld32(ring + 8u)))
            at = 0;
        return g.ld32(ring) + mult(at, 0x14u);
    };

    // PS2RECOMP-QUIRK: mul.s / div.s / sub.s / add.s / cvt.w.s / c.lt.s with host float rules
    uint32_t ring = g.ld32(trail + 0x20u);
    const uint32_t count = g.ld32(ring + 8u); // t7
    const float fadeFrom = mul_s(g.ldf(trail + 0x4Cu), fbits(0x3D888889u));
    float scale = div_s(3.0f, g.ldf(trail + 0x48u));
    float fade = div_s(fadeFrom, g.ldf(trail + 0x48u));
    const uint32_t points = g.ld8(trail + 0x30u); // t4
    a2 = g.ld32(ring + 0xCu);
    a1 = lt(0u, count) ? 0u : count - 1u;
    a3 = recordOf(ring, 0u);
    a1 = 0; // (recomputed below for the residue)
    {
        const uint32_t i = lt(0u, count) ? 0u : count - 1u;
        const uint32_t cap = g.ld32(ring + 0xCu);
        a1 = lt(cap, i + 1u) ? (cap - 1u) - (i - g.ld32(ring + 0x18u)) : (cap - 1u) - i;
        if (!lt(a1, g.ld32(ring + 8u)))
            a1 = 0;
    }
    a0 = g.ld32(g.ld32(a3) + 8u);
    copy12(sp + 0x5FE0u, g.ld32(a3));
    copy12(sp + 0x5FF0u, sp + 0x5FE0u);
    ctx->f[0] = 2.0f;
    float start = 0.0f;
    if (lt_s(2.0f, g.ldf(trail + 0x48u))) // a long trail
    {
        a1 = ring;
        const uint32_t n = g.ld32(ring + 8u);
        a2 = n - 1u;
        const uint32_t last = (lt(0x80u, n) ? 0x80u : n - 1u) + 1u;
        a0 = lt(g.ld32(ring + 0xCu), last) ? 1u : 0u;
        ctx->f[0] = g.ldf(a3 + 8u);
        scale = 15.0f;
        fade = fbits(0x3C000000u);
        start = mul_s(ctx->f[0], 15.0f);
    }

    // the record table: {record, alpha, u}
    uint32_t columns = 0; // t5
    t0 = 0;
    a3 = table + 4u;
    if (lt(0u, count))
    {
        ring = g.ld32(trail + 0x20u);
        a2 = ring;
        t1 = table;
        float alphaScale = 1.0f; // f3
        for (t0 = 0;;)
        {
            const uint32_t record = recordOf(ring, t3);
            a1 = g.ld32(ring + 0xCu);
            g.st32(t1, record);
            g.stf(a3 + 4u, sub_s(mul_s(g.ldf(record + 8u), scale), start));
            const float level = mul_s(mul_s(alphaScale, g.ldf(record + 4u)), 255.0f);
            const int32_t alpha = cvtws(level);
            ctx->f[0] = std::bit_cast<float>(alpha);
            ctx->f[1] = level;
            if (alpha < 0 || t0 == 0)
                a0 = 0;
            else
                a0 = alpha < 0x100 ? static_cast<uint32_t>(alpha) : 0xFFu;
            alphaScale = sub_s(alphaScale, fade);
            g.st32(a3, a0);
            ++t3;
            a3 += 0xCu;
            t1 += 0xCu;
            if (lt_s(alphaScale, 0.0f))
                alphaScale = 0.0f;
            ++columns;
            ++t0;
            if (!lt(t0, count))
                break;
        }
    }

    // the columns and their triangles
    uint32_t vertexCount = 0, indexCount = 0, column = vertices; // s5, s2, t8
    a3 = table;
    if (lt(0u, columns))
    {
        const uint32_t lastColumn = columns - 1u, stride = mult(points, 0x24u);
        uint32_t joinFrom = 0xFFFFFFFFu; // t6
        for (uint32_t i = 0; lt(i, columns); a3 += 0xCu)
        {
            t0 = g.ld32(a3 + 4u);
            ctx->f[1] = 0.0f;
            t3 = 1;
            if (t0 == 0 && lt(0u, i) && g.ld32(a3 - 8u) == 0)
            {
                joinFrom = 0xFFFFFFFFu;
                if (lt(i, lastColumn) && g.ld32(a3 + 0x10u) == 0)
                    t3 = 0;
            }
            const uint32_t next = i + 1u;
            if (joinFrom != 0xFFFFFFFFu)
            {
                t1 = points - 1u;
                a1 = 0;
                if (lt(0u, t1))
                {
                    a2 = joinFrom + points + 1u;
                    a0 = joinFrom + points;
                    uint32_t v1 = joinFrom + 1u;
                    do
                    {
                        g.st16(t2 + 2u, static_cast<uint16_t>(v1));
                        g.st16(t2, static_cast<uint16_t>(joinFrom + a1));
                        ++a1;
                        g.st16(t2 + 4u, static_cast<uint16_t>(a0));
                        indexCount += 6u;
                        g.st16(t2 + 6u, static_cast<uint16_t>(v1));
                        g.st16(t2 + 8u, static_cast<uint16_t>(a2));
                        ++v1;
                        g.st16(t2 + 0xAu, static_cast<uint16_t>(a0));
                        ++a2;
                        t2 += 0xCu;
                        ++a0;
                    } while (lt(a1, t1));
                }
            }
            joinFrom = vertexCount;
            if (t3 == 0)
                joinFrom = 0xFFFFFFFFu;
            else
            {
                a1 = joinFrom + points;
                if (points != 0)
                {
                    a0 = column;
                    a2 = 0;
                    for (t1 = points; t1 != 0; --t1)
                    {
                        const uint32_t from = a2 + g.ld32(g.ld32(a3));
                        for (uint32_t k = 0; k < 12u; k += 4u)
                            g.st32(sp + 0x6000u + k, g.ld32(from + k));
                        copy12(a0, sp + 0x6000u);
                        g.stf(a0 + 0x1Cu, g.ldf(a3 + 8u));
                        g.stf(a0 + 0x20u, ctx->f[1]);
                        for (uint32_t k = 0xC; k < 0x10u; ++k)
                            g.st8(a0 + k, static_cast<uint8_t>(t0));
                        a0 += 0x24u;
                        ctx->f[0] = g.ldf(trail + 0x2Cu);
                        a2 += 0xCu;
                        ctx->f[1] = add_s(ctx->f[1], ctx->f[0]);
                    }
                }
                vertexCount = a1;
                column += stride;
            }
            i = next;
        }
        a3 += 0; // the loop's delay slot left a3 at the entry after the last
    }

    if (!lt(0u, indexCount))
        return finish(0x730000u);
    constexpr uint32_t kStates = 0x730FD8u;
    const auto state = [&](uint32_t hook, uint32_t which, uint32_t value) {
        setReg(ctx, 4, which);
        setReg(ctx, 5, value);
        call(rdram, ctx, runtime, g.ld32(kStates + hook), {});
    };
    setReg(ctx, 6, a2);
    setReg(ctx, 7, a3);
    setReg(ctx, 8, t0);
    setReg(ctx, 9, t1);
    setReg(ctx, 10, t2);
    setReg(ctx, 11, t3);
    state(0x14u, 8u, sp + 0x6010u);
    state(0x14u, 0x14u, sp + 0x6014u);
    state(0x10u, 0xCu, 1u);
    state(0x10u, 1u, g.ld32(trail + 0x40u));
    state(0x10u, 0x14u, 1u);
    state(0x10u, 9u, 2u);
    state(0x10u, 0xAu, 5u);
    state(0x10u, 0xBu, 2u);
    state(0x10u, 8u, 0u);
    setReg(ctx, 4, vertices);
    setReg(ctx, 5, vertexCount);
    setReg(ctx, 6, g.ld32(g.ld32(trail + 0x24u) + 4u) + 0x10u);
    setReg(ctx, 7, 0x19u);
    const uint32_t sent = call(rdram, ctx, runtime, 0x247FA8u, {}); // SendPacketToGs
    setReg(ctx, 6, indexCount);
    if (sent != 0)
    {
        setReg(ctx, 4, 3u);
        setReg(ctx, 5, indexStart);
        call(rdram, ctx, runtime, 0x2480A8u, {}); // Im2DRenderPrimitive2480A8
        call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    }
    state(0x10u, 8u, g.ld32(sp + 0x6010u) != 0 ? 1u : 0u);
    state(0x10u, 0x14u, g.ld32(sp + 0x6014u));
    finish(static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_0015c300

// ===== 0x15C818 FitBoundsToTrail (was 0015c818_FitBoundsToTrail.cpp) =====
// 0x15C818 FitBoundsToTrail(obj): the bounding box of the obj->+0x30 points (0xC bytes) of every frame in
// the trail ring obj->+0x20 (frames of 0x14 bytes at +0, count +8, size +0xC, start +0x18; read newest first);
// when bit 2 of (obj->+0x3C)->+0x4C is set 0x254B80 is called first; the box centre goes to model +0x1C and the
// length of its half size (0x24EAA0) to +0x28, and bit 1 of the model's byte +3 is set; returns that byte

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0015c818 {
PS2X_DECOMP(0x15C818, FitBoundsToTrail, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10), pt = frame.at(0x20);
    // the frame for step i: the ring is read from its newest entry back, clamped to the frames there are
    auto frameAt = [&](uint32_t ring, int32_t i) {
        const int32_t count = static_cast<int32_t>(g.ld32(ring + 8)), size = static_cast<int32_t>(g.ld32(ring + 0xC));
        const int32_t idx = i < count ? i : count - 1;
        int32_t pos = size < idx + 1 ? (size - 1) - (idx - static_cast<int32_t>(g.ld32(ring + 0x18))) : (size - 1) - idx;
        if (!(pos < static_cast<int32_t>(g.ld32(ring + 8))))
            pos = 0;
        return g.ld32(ring) + static_cast<uint32_t>(pos) * 0x14;
    };
    const uint32_t ring = g.ld32(obj + 0x20);
    const int32_t frames = static_cast<int32_t>(g.ld32(ring + 8));
    const uint32_t points = g.ld8(obj + 0x30);
    {
        const uint32_t first = g.ld32(frameAt(ring, 0));
        g.stu64(lo, g.ldu64(first));
        g.st32(lo + 8, g.ld32(first + 8));
        g.stu64(hi, g.ldu64(lo));
        g.st32(hi + 8, g.ld32(lo + 8));
    }
    for (int32_t i = 0; i < frames; ++i)
    {
        const uint32_t entry = frameAt(g.ld32(obj + 0x20), i);
        for (uint32_t k = 0; k < points; ++k)
        {
            const uint32_t p = g.ld32(entry) + k * 0xC;
            g.stu64(pt, g.ldu64(p));
            g.st32(pt + 8, g.ld32(p + 8));
            for (uint32_t c = 0; c < 12; c += 4)
                if (setCC(ctx, FPU_C_LT_S(g.ldf(pt + c), g.ldf(lo + c))))
                    g.stf(lo + c, g.ldf(pt + c));
            for (uint32_t c = 0; c < 12; c += 4)
                if (setCC(ctx, FPU_C_LT_S(g.ldf(hi + c), g.ldf(pt + c))))
                    g.stf(hi + c, g.ldf(pt + c));
        }
    }
    const uint32_t model0 = g.ld32(obj + 0x3C);
    if ((g.ld32(model0 + 0x4C) & 2) != 0)
        call(rdram, ctx, runtime, 0x254B80u, {model0});
    const float half = 0.5f;
    const uint32_t model = g.ld32(obj + 0x3C);
    const uint32_t centre = model + 0x1C;
    g.stf(centre + 0, FPU_MUL_S(FPU_ADD_S(g.ldf(lo + 0), g.ldf(hi + 0)), half));
    g.stf(centre + 4, FPU_MUL_S(FPU_ADD_S(g.ldf(lo + 4), g.ldf(hi + 4)), half));
    g.stf(centre + 8, FPU_MUL_S(FPU_ADD_S(g.ldf(lo + 8), g.ldf(hi + 8)), half));
    for (uint32_t c = 0; c < 12; c += 4)
        g.stf(lo + c, FPU_SUB_S(g.ldf(hi + c), g.ldf(centre + c)));
    call(rdram, ctx, runtime, 0x24EAA0u, {lo});
    g.stf(centre + 0xC, ctx->f[0]);
    const uint32_t m = g.ld32(obj + 0x3C);
    const uint8_t flags = static_cast<uint8_t>(g.ld8(m + 3) | 1);
    g.st8(m + 3, flags);
    ret(ctx, flags);
}
} // namespace fn_0015c818
