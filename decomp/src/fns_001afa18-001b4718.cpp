// Hand-written game functions 0x1AFA18 to 0x1B4718 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1AFA18 Close_1AFA18
//   0x1AFB78 EndAction_1AFB78
//   0x1AFD58 InitMenu_1AFD58
//   0x1AFEC0 LoadScript_1AFEC0
//   0x1AFFE0 CreateScreenElements_1AFFE0
//   0x1B0540 HandleMenuInput_1B0540
//   0x1B07B8 LeaveMenu_1B07B8
//   0x1B0930 SetPage_1B0930
//   0x1B0AB0 DrainQueue_1B0AB0
//   0x1B0B70 HandleMessage_1B0B70
//   0x1B1058 DrawWithState_1B1058
//   0x1B1270 QueueEvent_1B1270
//   0x1B13B0 QueueEvent_1B13B0
//   0x1B14E8 OnMenuButton_1B14E8
//   0x1B1AF8 DrawLoadingIcon_1B1AF8
//   0x1B1E60 DrawCursorIcon_1B1E60
//   0x1B22E8 Global33830CHas198
//   0x1B2300 GetEntry_1B2300
//   0x1B2350 CreateGlobal_1B2350
//   0x1B23A0 SetPair_1B23A0
//   0x1B23F0 ApplyPair_1B23F0
//   0x1B2430 ForEachSlot_1B2430
//   0x1B24A0 PickTrack_1B24A0
//   0x1B2548 AddUnique_1B2548
//   0x1B25F0 SendTo_1B25F0
//   0x1B2650 SendToNamed_1B2650
//   0x1B26D0 Push_1B26D0
//   0x1B2798 Forward_1B2798
//   0x1B2808 Start_1B2808
//   0x1B28A0 SetChildOn_15C
//   0x1B28E0 SetChildOff_15C
//   0x1B2920 Start_1B2920
//   0x1B2980 Call1EFD78With5
//   0x1B29C8 Enable_1B29C8
//   0x1B2A78 SetField234
//   0x1B2A98 ResetScale230
//   0x1B2AB8 SetField23C
//   0x1B2AC8 Countdown_1B2AC8
//   0x1B2B98 GetField210_1B2B98
//   0x1B2BA0 CreateBuffer_1B2BA0
//   0x1B2BD8 RestartSound_1B2BD8
//   0x1B2C20 ReadRecords_1B2C20
//   0x1B2DF0 HandleMessage_1B2DF0
//   0x1B30C8 StaticInit_1B30C8
//   0x1B3140 Create_1B3140
//   0x1B3188 InitSprite_1B3188
//   0x1B3228 Destroy_1B3228
//   0x1B3358 StaticInitCall_1B3358
//   0x1B3378 StaticDestroyCall_1B3378
//   0x1B3398 LoadAll_1B3398
//   0x1B33F8 GetByKind_1B33F8
//   0x1B3490 RotateQuad_1B3490
//   0x1B3680 DampFloats4_1B22E8
//   0x1B3748 DampFloats_1B22E8
//   0x1B37C0 DampPair_1B22E8
//   0x1B3868 SetGlobal339230_1B3868
//   0x1B3878 SetGlobal339234_1B3878
//   0x1B3888 Global339230
//   0x1B3898 Global339234
//   0x1B38A8 SetSpriteQuad_1B38A8
//   0x1B3B80 PutQuad_1B3B80
//   0x1B3D68 RotatePoints4_26C3A0
//   0x1B3EE0 ScaleScreenPoints4
//   0x1B3FE0 CallHook730FF8_4
//   0x1B4010 Submit_1B4010
//   0x1B4078 StepClampLerp
//   0x1B40B8 Ease_1B40B8
//   0x1B4198 FadeColor_1B4198
//   0x1B42C0 Load_1B42C0
//   0x1B4390 LoadModel_1B4390
//   0x1B4438 MatchTextureName_1B4438
//   0x1B4480 FindTexture_1B4480
//   0x1B44D0 FindResource_1B44D0
//   0x1B4548 CreateCameraView_1B4548
//   0x1B4718 DrawModelView_1B4718

// ===== 0x1AFA18 Close_1AFA18 (was 001afa18_Close_1AFA18.cpp) =====
// 0x1AFA18 Close_1AFA18(menu, keep, release): 0x1D7588(menu, keep, release) with f12 = 1.0 and f13 = 0.01. With
// release: 0x1D75F8() and the two handles *0x6CBCC8 and *0x6B4338 go through 0x1FF460 unless they are the global
// *0x701A70 or empty. With an owner item +0x158: its method +0x38/+0x3C, then +0x154 = 0x1AF240(owner) and, when
// set, its method +0x28/+0x2C(0). Without keep 0x1B23A0(menu). When +0x150 is 1 it plays the sounds 0x6B4710 and
// 0x6B4718 (0x1FF260(menu, name, 0, 0x8000)).
#include "ps2x_decomp.h"
namespace fn_001afa18 {
PS2X_DECOMP(0x1AFA18, Close_1AFA18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t keep = reg64(ctx, 5), release = reg64(ctx, 6);
    Frame f(ctx, 0x50);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
    }
    ctx->f[12] = 1.0f;
    ctx->f[13] = 0.01f;
    call(rdram, ctx, runtime, 0x1D7588u, {});
    if (release != 0)
    {
        call(rdram, ctx, runtime, 0x1D75F8u, {});
        const uint32_t handles[2] = {0x6CBCC8u, 0x6B4338u};
        for (uint32_t h : handles)
        {
            const uint32_t obj = g.ld32(h);
            setReg(ctx, 3, g.ld32(0x701A70u));
            if (obj != g.ld32(0x701A70u) && g.ld32(obj) != 0)
            {
                g.st32(f.at(0), obj);
                g.st32(f.at(4u), 0);
                call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
            }
        }
    }
    const uint32_t owner = g.ld32(menu + 0x158u);
    setReg(ctx, 5, owner);
    if (owner != 0)
    {
        const uint32_t vt = g.ld32(owner + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0x3Cu), {owner + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x38u))), owner});
        const uint32_t item = call(rdram, ctx, runtime, 0x1AF240u, {g.ld32(menu + 0x158u)});
        g.st32(menu + 0x154u, item);
        setReg(ctx, 6, item);
        if (item != 0)
        {
            const uint32_t ivt = g.ld32(item + 0x258u);
            call(rdram, ctx, runtime, g.ld32(ivt + 0x2Cu), {item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(ivt + 0x28u))), 0, item});
        }
    }
    if (keep == 0)
        call(rdram, ctx, runtime, 0x1B23A0u, {menu});
    if (g.ld32(menu + 0x150u) != 1u)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x1FF260u, {menu, 0x6B4710u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {menu, 0x6B4718u, 0, 0x8000u});
    retVoid(ctx);
}
} // namespace fn_001afa18

// ===== 0x1AFB78 EndAction_1AFB78 (was 001afb78_EndAction_1AFB78.cpp) =====
// 0x1AFB78 EndAction_1AFB78(actor, quick, readPad2): 0x1D7588() with f12 = 1, f13 = 0.01. Quick: 0x1B2808(actor, 1)
// and +0x24 = 1. Else 0x1B23F0(actor), method 0x40 of the held object +0x158 when its +0x20 is set, raises the
// state +0x150 to 27 (dropping the effect +0x210 / +0x214 then, 0x247148(effect, 0)), reads the pads *0x6BF020,
// (with readPad2: 0x1D75D8() and) *0x6CBCD0 and *0x6B4340 (0x1FF460; handles equal to *0x701A70 or holding 0 are
// skipped) and, unless +0x244 is set, 0x17BB88(*0x33870C, 1) and 0x1D81A0(3, 0). Always ends with 0x1B0AB0(actor)
// and, for each of the lists 0x6B4710 / 0x6B4718 that hold the actor (0x1FF338), 0x1FEC30(actor, list).
#include "ps2x_decomp.h"
namespace fn_001afb78 {
PS2X_DECOMP(0x1AFB78, EndAction_1AFB78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t actor = arg(ctx, 0), quick = arg(ctx, 1), readPad2 = arg(ctx, 2);
    const uint32_t none = 0x701A70u;
    Frame f(ctx, 0x50);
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
    }
    auto readPad = [&](uint32_t handle)
    {
        setReg(ctx, 4, handle);
        if (handle == g.ld32(none) || g.ld32(handle) == 0)
            return;
        g.st32(f.at(0), handle);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    ctx->f[12] = 1.0f;
    ctx->f[13] = asFloat(0x3C23D70Au);
    call(rdram, ctx, runtime, 0x1D7588u, {});
    if (quick != 0)
    {
        call(rdram, ctx, runtime, 0x1B2808u, {actor, 1});
        g.st32(actor + 0x24u, 1);
    }
    else
    {
        call(rdram, ctx, runtime, 0x1B23F0u, {actor});
        const uint32_t held = g.ld32(actor + 0x158u);
        setReg(ctx, 5, held);
        if (g.ld32(held + 0x20u) != 0)
        {
            const uint32_t vtable = g.ld32(held + 0x258u);
            call(rdram, ctx, runtime, g.ld32(vtable + 0x44u), {held + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x40u))))});
        }
        if (static_cast<int32_t>(g.ld32(actor + 0x150u)) < 27)
        {
            const uint32_t playing = g.ld32(actor + 0x214u);
            g.st32(actor + 0x150u, 27);
            if (playing != 0)
            {
                call(rdram, ctx, runtime, 0x247148u, {g.ld32(actor + 0x210u), 0});
                g.st32(actor + 0x214u, 0);
            }
        }
        readPad(g.ld32(0x6BF020u));
        if (readPad2 != 0)
        {
            call(rdram, ctx, runtime, 0x1D75D8u, {});
            readPad(g.ld32(0x6CBCD0u));
        }
        readPad(g.ld32(0x6B4340u));
        if (g.ld32(actor + 0x244u) == 0)
        {
            call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 1});
            call(rdram, ctx, runtime, 0x1D81A0u, {3, 0});
        }
    }
    call(rdram, ctx, runtime, 0x1B0AB0u, {actor});
    const uint32_t lists[2] = {0x6B4710u, 0x6B4718u};
    for (uint32_t list : lists)
    {
        const bool member = call(rdram, ctx, runtime, 0x1FF338u, {actor, list}) != 0;
        setReg(ctx, 4, actor);
        setReg(ctx, 5, list);
        if (member)
            call(rdram, ctx, runtime, 0x1FEC30u, {actor, list});
    }
    retVoid(ctx);
}
} // namespace fn_001afb78

// ===== 0x1AFD58 InitMenu_1AFD58 (was 001afd58_InitMenu_1AFD58.cpp) =====
// 0x1AFD58 InitMenu_1AFD58(menu): plays the sounds 0x6F8880 and 0x6F8898 (0x1FF260(menu, name, 0, 0x8000)),
// loads its 29 pages (names from 0x339170) into +0x15C.. with 0x1AFEC0(menu, name) and three more pages
// 0x69BF18 / 0x69BF20 / 0x69BF30, makes the first page current (+0x158), then runs its 19 setup steps.
// Returns 1.
#include "ps2x_decomp.h"
namespace fn_001afd58 {
PS2X_DECOMP(0x1AFD58, InitMenu_1AFD58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {menu, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {menu, 0x6F8898u, 0, 0x8000u});
    for (uint32_t i = 0; i < 29; ++i)
        g.st32(menu + 0x15Cu + i * 4u, call(rdram, ctx, runtime, 0x1AFEC0u, {menu, g.ld32(0x339170u + i * 4u)}));
    call(rdram, ctx, runtime, 0x1AFEC0u, {menu, 0x69BF18u});
    call(rdram, ctx, runtime, 0x1AFEC0u, {menu, 0x69BF20u});
    call(rdram, ctx, runtime, 0x1AFEC0u, {menu, 0x69BF30u});
    g.st32(menu + 0x158u, g.ld32(menu + 0x15Cu));
    static const uint32_t kSteps[] = {0x1CF8E8u, 0x1D0EE0u, 0x1D1050u, 0x1CF9C8u, 0x1D03E0u, 0x1CFA90u, 0x1D0C58u,
                                      0x1D0C48u, 0x1D0C50u, 0x1D0568u, 0x1D0618u, 0x1D06C8u, 0x1D0778u, 0x1D0828u,
                                      0x1D08D8u, 0x1D0988u, 0x1D0A38u, 0x1D0AE8u, 0x1D0B98u};
    for (uint32_t fn : kSteps)
        call(rdram, ctx, runtime, fn, {menu});
    ret(ctx, 1);
}
} // namespace fn_001afd58

// ===== 0x1AFEC0 LoadScript_1AFEC0 (was 001afec0_LoadScript_1AFEC0.cpp) =====
// 0x1AFEC0 LoadScript_1AFEC0(owner, name): opens name with 0x1F3040(name, key, 0x69BF60, 0) (key = 0x80 cleared
// bytes) and reads it whole (0x2053E8(file, &size, 1)), ending the text with a 0 byte; a parser at 0x1977A8(p, text,
// 0, 1) then gives, until 0x1972E8(p) says it is done, one entry per 0x1979A8(p, 0x69BF68) match: a 0x280-byte object
// (0x2023C0) set up by 0x1C3A80(obj, p, owner, 0) and passed to 0x1AFFE0(owner, p, it). A failed match stops with
// 0. The parser is closed with 0x1977E0(p, 2). Returns the last entry (0 when nothing was read).
#include "ps2x_decomp.h"
namespace fn_001afec0 {
PS2X_DECOMP(0x1AFEC0, LoadScript_1AFEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1);
    Frame f(ctx, 0xED0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0xEC0u), q[0]); // the prologue's saves, which the callees see next to the size
        g.st64(f.at(0xEC8u), q[1]);
        g.st64(f.at(0xEB0u), q[2]);
        g.st64(f.at(0xEB8u), q[3]);
        g.st64(f.at(0xEA0u), q[4]);
        g.st64(f.at(0xEA8u), q[5]);
        std::memcpy(q, &ctx->r[19], 16);
        g.st64(f.at(0xE90u), q[0]);
        g.st64(f.at(0xE98u), q[1]);
        g.st64(f.at(0xE80u), reg64(ctx, 31));
    }
    const uint32_t key = f.at(0), size = f.at(0xE70u), parser = f.at(0x80u);
    call(rdram, ctx, runtime, 0x3124F4u, {key, 0, 0x80u});
    const uint32_t file = call(rdram, ctx, runtime, 0x1F3040u, {name, key, 0x69BF60u, 0});
    if (file == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(size, 0);
    const uint32_t text = call(rdram, ctx, runtime, 0x2053E8u, {file, size, 1});
    setReg(ctx, 3, text);
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st8(text + g.ld32(size), 0);
    call(rdram, ctx, runtime, 0x1977A8u, {parser, text, 0, 1});
    uint32_t entry = 0;
    while (call(rdram, ctx, runtime, 0x1972E8u, {parser}) == 0)
    {
        if (call(rdram, ctx, runtime, 0x1979A8u, {parser, 0x69BF68u}) == 0)
        {
            entry = 0;
            break;
        }
        const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x280u, 2});
        entry = call(rdram, ctx, runtime, 0x1C3A80u, {obj, parser, owner, 0});
        call(rdram, ctx, runtime, 0x1AFFE0u, {owner, parser, entry});
    }
    call(rdram, ctx, runtime, 0x1977E0u, {parser, 2});
    ret(ctx, entry);
}
} // namespace fn_001afec0

// ===== 0x1AFFE0 CreateScreenElements_1AFFE0 (was 001affe0_CreateScreenElements_1AFFE0.cpp) =====
// 0x1AFFE0 CreateScreenElements_1AFFE0(owner, tag, extra): reads the tags after tag (ParseTagStep_1972E8, until it
// says the end) and makes one element for each that names a kind in the table of names at 0x69C068: "button",
// "textbox", "image", ... "flauros" (Alloc_2023C0(size, 2), then the kind's constructor(element, tag, owner, extra)).
// Returns 0 when one of the tags is another "screen" (the table's first name), else 1; tag 0 returns 1.
#include "ps2x_decomp.h"
namespace fn_001affe0 {
PS2X_DECOMP(0x1AFFE0, CreateScreenElements_1AFFE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), tag = arg(ctx, 1), extra = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    struct Kind { uint32_t size, construct; };
    static const Kind kKinds[26] = { // in the order of names 1..26
        {0x2D0u, 0x1B5448u}, {0x270u, 0x1C44C8u}, {0x290u, 0x1B93D0u}, {0x460u, 0x1BECE8u}, {0x3A0u, 0x1BA040u},
        {0x300u, 0x1B7160u}, {0x290u, 0x1B9B78u}, {0x2E0u, 0x1C19F0u}, {0x410u, 0x1C48B0u}, {0x2E0u, 0x1C5008u},
        {0x300u, 0x1C3EA8u}, {0x340u, 0x1B8330u}, {0x380u, 0x1B5080u}, {0x880u, 0x1C2830u}, {0x2B0u, 0x1B6068u},
        {0x3F0u, 0x1C5250u}, {0x290u, 0x1CACE8u}, {0x2A0u, 0x1CD870u}, {0x300u, 0x1CDD00u}, {0x3E0u, 0x1CB168u},
        {0x2A0u, 0x1C8058u}, {0x300u, 0x1C6CB0u}, {0x2C0u, 0x1CC850u}, {0x2A0u, 0x1CF220u}, {0x2C0u, 0x1C78D0u},
        {0x430u, 0x1C8720u}};
    const uint32_t names = 0x69C068u;
    auto isNamed = [&](uint32_t i) { return call(rdram, ctx, runtime, 0x1979A8u, {tag, g.ld32(names + 4 * i)}) != 0; };
    uint32_t ok = 1;
    if (tag != 0)
    {
        while (call(rdram, ctx, runtime, 0x1972E8u, {tag}) == 0)
        {
            if (isNamed(0))
                ok = 0;
            for (uint32_t i = 1; i <= 26; ++i)
            {
                if (!isNamed(i))
                    continue;
                const Kind &kind = kKinds[i - 1];
                const uint32_t element = call(rdram, ctx, runtime, 0x2023C0u, {kind.size, 2});
                call(rdram, ctx, runtime, kind.construct, {element, tag, owner, extra});
            }
        }
    }
    ret(ctx, ok);
}
} // namespace fn_001affe0

// ===== 0x1B0540 HandleMenuInput_1B0540 (was 001b0540_HandleMenuInput_1B0540.cpp) =====
// 0x1B0540 HandleMenuInput_1B0540(menu, input, allowed): does nothing while +0x248 is set (returns it). While
// 0x180F90() reports the menu screen up: state +0x150 0x1B with input 8 closes it (0x1B07B8(menu)), state 3 with
// +0x244 set passes the input on, and states other than 0, 9 and 0xA return at once (v0 = state ^ 0xA). Then any
// state but 0x1B passes the input to 0x1B2798(menu, input). In state 0x1B: with +0x240 set only
// input 8 closes; otherwise, when allowed and 0x17B158(*0x33870C) is 0, input 8 closes unless the player's
// (0x1D8030() +0x14) 0x137BD0 check passes, input 9 uses the player's item (0x137B30 / 0x137CC8, then 0x1B0930(menu,
// 1, 0, 1, 1)) and plays sound *0x6B43B8 (else *0x6B43C0) through 0x1FF460 unless it is the current one *0x701A70
// or empty, and input 1 (when the check fails) plays *0x6BF050 the same way, sets +0x158 = +0x164, calls
// 0x1AFA18(menu, 0, 1) and enters state 2.
// plays sound if it is set and not the current one; returns v0 as the original leaves it
// the player's check: 0 when the player has no +0x14 item
#include "ps2x_decomp.h"
namespace fn_001b0540 {
PS2X_DECOMP(0x1B0540, HandleMenuInput_1B0540, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), input = arg(ctx, 1), allowed = arg(ctx, 2);
    Frame f(ctx, 0x50);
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
    }
    if (g.ld32(menu + 0x248u) != 0)
    {
        ret(ctx, g.ld32(menu + 0x248u));
        return;
    }
    auto closeMenu = [&]()
    {
        call(rdram, ctx, runtime, 0x1B07B8u, {menu});
        retVoid(ctx);
    };
    auto passOn = [&]()
    {
        call(rdram, ctx, runtime, 0x1B2798u, {menu, input});
        retVoid(ctx);
    };
    auto playSound = [&](uint32_t sound) -> bool
    {
        if (sound == g.ld32(0x701A70u))
            return false;
        if (g.ld32(sound) == 0)
            return false;
        g.st32(f.at(0), sound);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
        return true;
    };
    auto playerCheck = [&]() -> uint32_t
    {
        const uint32_t item = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14u);
        return item != 0 ? call(rdram, ctx, runtime, 0x137BD0u, {item}) : 0u;
    };
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        const uint32_t state = g.ld32(menu + 0x150u);
        if (state == 0x1Bu && g.ld32(input) == 8u)
        {
            closeMenu();
            return;
        }
        if (state == 3u && g.ld32(menu + 0x244u) != 0)
        {
            passOn();
            return;
        }
        if (state != 0 && state != 9u && state != 0xAu)
        {
            ret(ctx, state ^ 0xAu);
            return;
        }
    }
    if (g.ld32(menu + 0x150u) != 0x1Bu)
    {
        passOn();
        return;
    }
    if (g.ld32(menu + 0x240u) != 0)
    {
        if (g.ld32(input) != 8u)
        {
            ret(ctx, 8);
            return;
        }
        closeMenu();
        return;
    }
    if (allowed == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const uint32_t busy = call(rdram, ctx, runtime, 0x17B158u, {g.ld32(0x33870Cu)});
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    call(rdram, ctx, runtime, 0x1D8030u, {});
    const int32_t key = static_cast<int32_t>(g.ld32(input));
    if (key == 8)
    {
        const uint32_t ok = playerCheck();
        if (ok != 0)
        {
            ret(ctx, ok);
            return;
        }
        closeMenu();
        return;
    }
    if (key >= 9)
    {
        if (key != 9)
        {
            ret(ctx, 9);
            return;
        }
        const uint32_t item = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14u);
        uint32_t sound = g.ld32(0x6B43C0u);
        if (item != 0 && call(rdram, ctx, runtime, 0x137B30u, {item}) != 0)
        {
            call(rdram, ctx, runtime, 0x137CC8u, {item});
            call(rdram, ctx, runtime, 0x1B0930u, {menu, 1, 0, 1, 1});
            sound = g.ld32(0x6B43B8u);
        }
        if (sound == g.ld32(0x701A70u))
        {
            ret(ctx, 0x6B0000u);
            return;
        }
        if (!playSound(sound))
            ret(ctx, 0);
        else
            retVoid(ctx);
        return;
    }
    if (key != 1)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t ok = playerCheck();
    if (ok != 0)
    {
        ret(ctx, ok);
        return;
    }
    playSound(g.ld32(0x6BF050u));
    g.st32(menu + 0x158u, g.ld32(menu + 0x164u));
    call(rdram, ctx, runtime, 0x1AFA18u, {menu, 0, 1});
    g.st32(menu + 0x150u, 2);
    ret(ctx, 2);
}
} // namespace fn_001b0540

// ===== 0x1B07B8 LeaveMenu_1B07B8 (was 001b07b8_LeaveMenu_1B07B8.cpp) =====
// 0x1B07B8 LeaveMenu_1B07B8(menu): only on page 0x1B (+0x150). When 0x180F90() is set, 0x180E70() and +0x244 = 1;
// 0x1B0930(menu, 3, 0, 0, 1), 0x1CFCD8(), and unless 0x1EF8E0() is set 0x1D0488(menu, +0x240) and
// 0x1D04D8(menu, +0x244). The handles *0x6B4328, *0x6B4338, *0x6F86B8 and *0x6B43B8 go through 0x1FF460 unless
// they are the global *0x701A70 or empty; then 0x1D81A0(1, 1) and +0x2C = 0.
#include "ps2x_decomp.h"
namespace fn_001b07b8 {
PS2X_DECOMP(0x1B07B8, LeaveMenu_1B07B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t page = g.ld32(menu + 0x150u) ^ 0x1Bu;
    if (page != 0)
    {
        ret(ctx, page);
        return;
    }
    Frame f(ctx, 0x40);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
    }
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        call(rdram, ctx, runtime, 0x180E70u, {menu});
        g.st32(menu + 0x244u, 1);
    }
    call(rdram, ctx, runtime, 0x1B0930u, {menu, 3, 0, 0, 1});
    call(rdram, ctx, runtime, 0x1CFCD8u, {});
    if (call(rdram, ctx, runtime, 0x1EF8E0u, {}) == 0)
    {
        call(rdram, ctx, runtime, 0x1D0488u, {menu, g.ld32(menu + 0x240u)});
        call(rdram, ctx, runtime, 0x1D04D8u, {menu, g.ld32(menu + 0x244u)});
    }
    static const uint32_t kHandles[] = {0x6B4328u, 0x6B4338u, 0x6F86B8u, 0x6B43B8u};
    for (uint32_t h : kHandles)
    {
        const uint32_t obj = g.ld32(h);
        if (obj != g.ld32(0x701A70u) && g.ld32(obj) != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    call(rdram, ctx, runtime, 0x1D81A0u, {1, 1});
    g.st32(menu + 0x2Cu, 0);
    retVoid(ctx);
}
} // namespace fn_001b07b8

// ===== 0x1B0930 SetPage_1B0930 (was 001b0930_SetPage_1B0930.cpp) =====
// 0x1B0930 SetPage_1B0930(menu, page, item, keep, release): unless page is set and the menu is not on page 0x1C,
// runs 0x18B320(*0x338ACC), 0x190260(*0x338B2C) and 0x17EA18(), then each of the 29 pages (+0x15C..) that exists
// gets its method +0x80/+0x84. Only on page 0x1B or 0x1C it goes on: the handle *0x6BF050 goes through 0x1FF460
// unless it is the global *0x701A70 or empty, +0x150 = page and +0x158 = that page; with keep 0x1B2808(menu, 1)
// and on page 1 0x1B2BD8(menu); 0x1AFA18(menu, keep, release); and with item the current item +0x154 gets its
// method +0xC8/+0xCC(item).
#include "ps2x_decomp.h"
namespace fn_001b0930 {
PS2X_DECOMP(0x1B0930, SetPage_1B0930, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), page = arg(ctx, 1);
    const uint64_t pageSet = reg64(ctx, 5), keep = reg64(ctx, 7), release = reg64(ctx, 8);
    const uint64_t itemSet = reg64(ctx, 6);
    Frame f(ctx, 0x90);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t at[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    if (pageSet == 0 || g.ld32(menu + 0x150u) == 0x1Cu)
    {
        call(rdram, ctx, runtime, 0x18B320u, {g.ld32(0x338ACCu)});
        call(rdram, ctx, runtime, 0x190260u, {g.ld32(0x338B2Cu)});
        call(rdram, ctx, runtime, 0x17EA18u, {});
        for (uint32_t k = 0; k < 29; ++k)
        {
            const uint32_t p = g.ld32(menu + 0x15Cu + k * 4u);
            setReg(ctx, 5, p);
            if (p == 0)
                continue;
            const uint32_t vt = g.ld32(p + 0x258u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x84u), {p + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x80u))), p});
        }
    }
    if (g.ld32(menu + 0x150u) - 0x1Bu >= 2u)
    {
        ret(ctx, 0x6C0000u);
        return;
    }
    const uint32_t handle = g.ld32(0x6BF050u);
    setReg(ctx, 5, handle);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(f.at(0), handle);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    }
    const uint32_t shown = g.ld32(menu + (page << 2) + 0x15Cu);
    g.st32(menu + 0x150u, page);
    g.st32(menu + 0x158u, shown);
    if (keep != 0)
    {
        call(rdram, ctx, runtime, 0x1B2808u, {menu, 1});
        if (pageSet == 1)
        {
            setReg64(ctx, 5, keep);
            call(rdram, ctx, runtime, 0x1B2BD8u, {menu});
        }
    }
    setReg64(ctx, 5, keep);
    setReg64(ctx, 6, release);
    call(rdram, ctx, runtime, 0x1AFA18u, {menu});
    const uint32_t current = itemSet != 0 ? g.ld32(menu + 0x154u) : 0u;
    if (current != 0)
    {
        const uint32_t vt = g.ld32(current + 0x258u);
        setReg64(ctx, 5, itemSet);
        setReg(ctx, 6, current);
        call(rdram, ctx, runtime, g.ld32(vt + 0xCCu), {current + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xC8u)))});
    }
    retVoid(ctx);
}
} // namespace fn_001b0930

// ===== 0x1B0AB0 DrainQueue_1B0AB0 (was 001b0ab0_DrainQueue_1B0AB0.cpp) =====
// 0x1B0AB0 DrainQueue_1B0AB0(owner): empties the ring queue *(owner +0x18) (items +0, capacity +4, count +8, head
// +0xC): pops each head item (the last one resets head and count to 0) and frees it with 0x2022E0 when it is set.
// Then clears count and head and returns the queue. The function list runs this entry on into the next functions;
// only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001b0ab0 {
PS2X_DECOMP(0x1B0AB0, DrainQueue_1B0AB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    while (static_cast<int32_t>(g.ld32(g.ld32(owner + 0x18u) + 8u)) > 0)
    {
        const uint32_t queue = g.ld32(owner + 0x18u);
        int32_t count = static_cast<int32_t>(g.ld32(queue + 8u));
        uint32_t item = 0;
        if (count != 0)
            item = g.ld32(g.ld32(queue) + g.ld32(queue + 0xCu) * 4u);
        if (count != 0)
        {
            if (1 < count)
            {
                const uint32_t head = g.ld32(queue + 0xCu) + 1u;
                count = static_cast<int32_t>(g.ld32(queue + 4u)); // a2 = capacity
                g.st32(queue + 0xCu, head);
                if (!(static_cast<int32_t>(head) < count))
                    g.st32(queue + 0xCu, head - static_cast<uint32_t>(count));
                g.st32(queue + 8u, g.ld32(queue + 8u) - 1u);
            }
            else
            {
                g.st32(queue + 8u, 0);
                g.st32(queue + 0xCu, 0);
            }
        }
        if (item != 0)
            call(rdram, ctx, runtime, 0x2022E0u, {item, queue, static_cast<uint32_t>(count), queue});
    }
    const uint32_t queue = g.ld32(owner + 0x18u);
    g.st32(queue + 8u, 0);
    g.st32(queue + 0xCu, 0);
    ret(ctx, queue);
}
} // namespace fn_001b0ab0

// ===== 0x1B0B70 HandleMessage_1B0B70 (was 001b0b70_HandleMessage_1B0B70.cpp) =====
// 0x1B0B70 HandleMessage_1B0B70(obj, msg): a screen's message handler, by the message id msg+0 (data = msg+4):
//  - the ticks *0x6F8880 / *0x6F8898: the frame value data+4 goes to +0x138 (with data). On the late tick, with a
//    part +0x158 and the pause bit 1 clear (0x1D8188(1)), 0x136EB0(f12 = data+4) runs. Then unless closing (+0x218):
//    a2 = 0x137A60(data+0x14) when that is set (else 1); one queued command is taken from the ring +0x18 {buf, size,
//    count, first}, run (0x1B0540) and freed; the part +0x158 gets the tick (method +0x24) when +0x154 is set and the
//    mode +0x150 is not 0x1B. When a refresh is due (+0x1C) and the game is not busy (0x1EF8E0), the 64 flags +0xF8
//    are set to 1 and the screen opens or closes by +0x20 / +0x24: closing (+0x20 and +0x24) runs 0x1AFB78(obj, 0,
//    1); opening (+0x20 only) subscribes to the draw *0x6F8918 (0x1FF260 order 10) and *0x6F8910 (order 0x7D00) and,
//    unless the mode is 3, calls 0x17BB88(*0x33870C, 0) and 0x1D81A0(3, 1). Both fade (0x1EFD78(*0x6B4120, 0, 0, 0,
//    f12 = 2.5)), clear +0x20 and the flags, and set +0x1C again. With +0x24 alone it is just cleared.
//    While closing and not busy: a pending part call (+0x21C) runs method +0x2C of +0x224 with +0x220 and then
//    0x1B2980(obj); else +0x218 is cleared and the flags set to 1.
//  - the draw *0x6F8918 (with data): 0x1B1058(obj, data+0xC, f12 = data+4).
//  - *0x6F8910 (with data): method +0x1C of the part +0x158 with data+0xC.
//  - *0x6CBCF0 / *0x6CBCF8: +0x240 = 1 / 0.
//  - *0x6B4710 / *0x6B4718: the command 0x30 / 0x31 (a new 12-byte {kind, 0, 0}, 0x2023C0(0xC, 2)) is queued on the
//    ring +0x18, freed again when the ring is full (and kept when there is no ring).
#include "ps2x_decomp.h"
namespace fn_001b0b70 {
PS2X_DECOMP(0x1B0B70, HandleMessage_1B0B70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    constexpr uint32_t kTick = 0x6F8880u, kLateTick = 0x6F8898u, kDraw = 0x6F8918u, kDraw2 = 0x6F8910u;
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id); // a2 (the game keeps the id there)

    // a part's virtual method (this adjusted by the short before it), with a1 and a2 = the part
    auto partCall = [&](uint32_t part, uint32_t slot, uint32_t a1) {
        const uint32_t vt = g.ld32(part + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + slot + 4u),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + slot))), a1, part});
    };
    auto setFlags = [&](uint32_t to) { call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xF8u, to, 0x40u}); }; // memset
    auto fade = [&] {
        ctx->f[12] = 2.5f;
        call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0u, 0u, 0u});
    };
    // the ring {buf +0, size +4, count +8, first +0xC} of command pointers
    auto queue = [&](uint32_t kind) {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
        const uint32_t ring = g.ld32(obj + 0x18u);
        g.st32(node, kind);
        g.st32(node + 4u, 0);
        g.st32(node + 8u, 0);
        setReg(ctx, 2, node);
        if (ring == 0)
            return retVoid(ctx); // (the command is kept)
        const uint32_t count = g.ld32(ring + 8u), size = g.ld32(ring + 4u);
        if (count == size)
        {
            // registers the game has here (the free sees them)
            setReg(ctx, 6, ring);
            setReg(ctx, 7, node);
            setReg(ctx, 8, 0);
            setReg(ctx, 9, node);
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // operator delete
            return retVoid(ctx);
        }
        int32_t at = static_cast<int32_t>(g.ld32(ring + 0xCu) + count);
        if (!(at < static_cast<int32_t>(size)))
            at -= static_cast<int32_t>(size);
        const uint32_t slot = g.ld32(ring) + static_cast<uint32_t>(at) * 4u;
        g.st32(slot, node);
        g.st32(ring + 8u, g.ld32(ring + 8u) + 1);
        ret(ctx, slot);
    };

    if (id == g.ld32(kTick) || id == g.ld32(kLateTick))
    {
        const uint32_t data = g.ld32(msg + 4u);
        if (data != 0)
        {
            ctx->f[0] = g.ldf(data + 4u);
            g.stf(obj + 0x138u, ctx->f[0]);
        }
        if (g.ld32(msg) == g.ld32(kLateTick) && g.ld32(obj + 0x158u) != 0 &&
            call(rdram, ctx, runtime, 0x1D8188u, {1u}) == 0)
        {
            ctx->f[12] = g.ldf(data + 4u);
            call(rdram, ctx, runtime, 0x136EB0u);
        }
        if (g.ld32(obj + 0x218u) != 0)
        {
            // closing
            if (const uint32_t busy = call(rdram, ctx, runtime, 0x1EF8E0u))
                return ret(ctx, busy);
            if (g.ld32(obj + 0x21Cu) != 0)
            {
                partCall(g.ld32(obj + 0x224u), 0x28u, g.ld32(obj + 0x220u));
                g.st32(obj + 0x21Cu, 0);
                call(rdram, ctx, runtime, 0x1B2980u, {obj});
                return retVoid(ctx);
            }
            g.st32(obj + 0x218u, 0);
            setFlags(1);
            return retVoid(ctx);
        }

        const uint32_t source = g.ld32(data + 0x14u);
        setReg(ctx, 6, 1);
        if (source != 0)
            setReg(ctx, 6, call(rdram, ctx, runtime, 0x137A60u, {source}));
        // take one queued command and run it
        const uint32_t ring = g.ld32(obj + 0x18u);
        const int32_t count = static_cast<int32_t>(g.ld32(ring + 8u));
        setReg(ctx, 4, static_cast<uint32_t>(count)); // a0 / a1 / a3 as the game has them
        setReg(ctx, 5, ring);
        setReg(ctx, 7, ring);
        if (count > 0)
        {
            const uint32_t command = g.ld32(g.ld32(ring) + g.ld32(ring + 0xCu) * 4u);
            if (1 < count)
            {
                const int32_t size = static_cast<int32_t>(g.ld32(ring + 4u));
                const int32_t next = static_cast<int32_t>(g.ld32(ring + 0xCu)) + 1;
                setReg(ctx, 4, static_cast<uint32_t>(size));
                g.st32(ring + 0xCu, static_cast<uint32_t>(next));
                if (!(next < size))
                    g.st32(ring + 0xCu, static_cast<uint32_t>(next - size));
                g.st32(ring + 8u, g.ld32(ring + 8u) - 1);
            }
            else
            {
                g.st32(ring + 8u, 0);
                g.st32(ring + 0xCu, 0);
            }
            if (command != 0)
            {
                call(rdram, ctx, runtime, 0x1B0540u, {obj, command});
                call(rdram, ctx, runtime, 0x2022E0u, {command}); // operator delete
            }
        }
        if (data != 0 && g.ld32(obj + 0x154u) != 0)
        {
            setReg(ctx, 5, data);
            if (g.ld32(obj + 0x150u) != 0x1Bu)
                partCall(g.ld32(obj + 0x158u), 0x20u, data);
        }
        if (g.ld32(obj + 0x1Cu) == 0)
            return ret(ctx, 0);
        if (const uint32_t busy = call(rdram, ctx, runtime, 0x1EF8E0u))
            return ret(ctx, busy);
        g.st32(obj + 0x1Cu, 0);
        setFlags(1);
        const uint32_t opening = g.ld32(obj + 0x20u), closing = g.ld32(obj + 0x24u);
        if (opening == 0)
        {
            if (closing != 0)
                g.st32(obj + 0x24u, 0);
            return ret(ctx, closing);
        }
        if (closing != 0)
        {
            call(rdram, ctx, runtime, 0x1AFB78u, {obj, 0u, 1u});
            fade();
            g.st32(obj + 0x20u, 0);
            setFlags(0);
            g.st32(obj + 0x24u, 0);
            g.st32(obj + 0x1Cu, 1);
            return retVoid(ctx);
        }
        call(rdram, ctx, runtime, 0x1FF260u, {obj, kDraw, 0u, 0xAu});
        call(rdram, ctx, runtime, 0x1FF260u, {obj, kDraw2, 0u, 0x7D00u});
        fade();
        g.st32(obj + 0x20u, 0);
        setFlags(0);
        g.st32(obj + 0x1Cu, 1);
        if (g.ld32(obj + 0x150u) == 3)
            return ret(ctx, 1);
        call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 0u});
        call(rdram, ctx, runtime, 0x1D81A0u, {3u, 1u});
        return retVoid(ctx);
    }
    if (id == g.ld32(kDraw))
    {
        const uint32_t data = g.ld32(msg + 4u);
        if (data == 0)
            return ret(ctx, 0);
        ctx->f[12] = g.ldf(data + 4u);
        call(rdram, ctx, runtime, 0x1B1058u, {obj, g.ld32(data + 0xCu)});
        return retVoid(ctx);
    }
    if (id == g.ld32(kDraw2))
    {
        const uint32_t data = g.ld32(msg + 4u);
        if (data == 0)
            return ret(ctx, 0);
        partCall(g.ld32(obj + 0x158u), 0x18u, g.ld32(data + 0xCu));
        return retVoid(ctx);
    }
    if (id == g.ld32(0x6CBCF0u))
    {
        g.st32(obj + 0x240u, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(0x6CBCF8u))
    {
        g.st32(obj + 0x240u, 0);
        return ret(ctx, 0x6B0000u); // v0: the address half the game loads for the next compare (delay slot)
    }
    if (id == g.ld32(0x6B4710u))
        return queue(0x30u);
    if (id == g.ld32(0x6B4718u))
        return queue(0x31u);
    ret(ctx, 0x6B0000u); // v0: the address half the game loaded for the compare
}
} // namespace fn_001b0b70

// ===== 0x1B1058 DrawWithState_1B1058 (was 001b1058_DrawWithState_1B1058.cpp) =====
// 0x1B1058 DrawWithState_1B1058(obj, arg, f12 t): saves seven render states through the renderer table at 0x730FD8
// (+0x14 = get(state, &out), +0x10 = set(state, value)): 9, 2, 0xE, 6, 8, 0xC, 7; sets 9 = 2, 2 = 3, 0xE = 0, 6 = 0,
// 8 = 0, 0xC = 1, 7 = 2, 0xA = 5, 0xB = 6; then draws: the attached object *(+0x158), unless its kind +0x150 is
// 0x1B, by its method at vtable *(+0x258) +0x10 (this adjusted, arg); otherwise, when +0x228 is set,
// 0x1B2AC8(obj, f12 = t). Puts the seven saved states back.
#include "ps2x_decomp.h"
namespace fn_001b1058 {
PS2X_DECOMP(0x1B1058, DrawWithState_1B1058, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), argument = arg(ctx, 1);
    const float t = ctx->f[12];
    Frame f(ctx, 0x80);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x60u, 0x50u, 0x40u, 0x30u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x20u), reg64(ctx, 31));
        g.stf(f.at(0x70u), ctx->f[20]);
    }
    const uint32_t table = 0x730FD8u;
    auto set = [&](uint32_t state, uint32_t value) { call(rdram, ctx, runtime, g.ld32(table + 0x10u), {state, value}); };
    const uint32_t saved[7] = {9u, 2u, 0xEu, 6u, 8u, 0xCu, 7u};
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(table + 0x14u), {saved[k], f.at(k * 4u)});
    const uint32_t values[9][2] = {{9u, 2u}, {2u, 3u}, {0xEu, 0}, {6u, 0}, {8u, 0}, {0xCu, 1u}, {7u, 2u}, {0xAu, 5u}, {0xBu, 6u}};
    for (const auto &v : values)
        set(v[0], v[1]);
    const uint32_t child = g.ld32(obj + 0x158u);
    setReg(ctx, 6, child);
    bool drawn = false;
    if (child != 0)
    {
        setReg(ctx, 5, argument);
        if (g.ld32(obj + 0x150u) != 0x1Bu)
        {
            const uint32_t vtable = g.ld32(child + 0x258u);
            const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x10u));
            call(rdram, ctx, runtime, g.ld32(vtable + 0x14u), {child + static_cast<uint32_t>(adjust), argument, child});
            drawn = true;
        }
    }
    if (!drawn && g.ld32(obj + 0x228u) != 0)
    {
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x1B2AC8u, {obj});
    }
    for (uint32_t k = 0; k < 7; ++k)
        set(saved[k], g.ld32(f.at(k * 4u)));
    retVoid(ctx);
}
} // namespace fn_001b1058

// ===== 0x1B1270 QueueEvent_1B1270 (was 001b1270_QueueEvent_1B1270.cpp) =====
// 0x1B1270 QueueEvent_1B1270(obj, key): the twin of 0x1B13B0 for presses: keys 0-7 map to events 0x15-0x1C, 10 and
// 11 to 0x1D and 0x1E (others do nothing). It sets the key's word +0xB0 and queues a 12-byte event {id, 1.0, 0} (0x2023C0) on obj's ring buffer
// *(+0x18) {buffer, capacity, count, head}; a full ring frees the event again (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001b1270 {
PS2X_DECOMP(0x1B1270, QueueEvent_1B1270, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    static const uint32_t kEvents[12] = {0x15u, 0x16u, 0x17u, 0x18u, 0x19u, 0x1Au, 0x1Bu, 0x1Cu, 0x32u, 0x32u, 0x1Du, 0x1Eu};
    const uint32_t id = key < 12u ? kEvents[key] : 0x32u;
    if (id == 0x32u)
    {
        ret(ctx, key << 2);
        return;
    }
    setReg(ctx, 3, 1);
    g.st32(obj + (key << 2) + 0xB0u, 1);
    const uint32_t e = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2});
    const uint32_t ring = g.ld32(obj + 0x18u);
    g.st32(e, id);
    g.stf(e + 4u, 1.0f);
    g.st32(e + 8u, 0);
    ctx->f[0] = 1.0f;
    if (ring == 0)
    {
        ret(ctx, e);
        return;
    }
    const uint32_t count = g.ld32(ring + 8u), cap = g.ld32(ring + 4u);
    setReg(ctx, 3, cap);
    if (count == cap)
    {
        setReg(ctx, 6, ring);
        setReg(ctx, 7, e);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, e);
        call(rdram, ctx, runtime, 0x2022E0u, {e});
        retVoid(ctx);
        return;
    }
    uint32_t at = g.ld32(ring + 0xCu) + count;
    if (static_cast<int32_t>(at) >= static_cast<int32_t>(cap))
        at -= cap;
    const uint32_t slot = (at << 2) + g.ld32(ring);
    g.st32(slot, e);
    setReg(ctx, 3, g.ld32(ring + 8u) + 1u);
    g.st32(ring + 8u, g.ld32(ring + 8u) + 1u);
    ret(ctx, slot);
}
} // namespace fn_001b1270

// ===== 0x1B13B0 QueueEvent_1B13B0 (was 001b13b0_QueueEvent_1B13B0.cpp) =====
// 0x1B13B0 QueueEvent_1B13B0(obj, key): keys 0-7 map to events 0x1F-0x26, 10 and 11 to 0x27 and 0x28 (others do
// nothing). It clears the key's word +0xB0 and queues a 12-byte event {id, 1.0, 0} (0x2023C0) on obj's ring buffer
// *(+0x18) {buffer, capacity, count, head}; a full ring frees the event again (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001b13b0 {
PS2X_DECOMP(0x1B13B0, QueueEvent_1B13B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    static const uint32_t kEvents[12] = {0x1Fu, 0x20u, 0x21u, 0x22u, 0x23u, 0x24u, 0x25u, 0x26u, 0x32u, 0x32u, 0x27u, 0x28u};
    const uint32_t id = key < 12u ? kEvents[key] : 0x32u;
    if (id == 0x32u)
    {
        ret(ctx, key << 2);
        return;
    }
    g.st32(obj + (key << 2) + 0xB0u, 0);
    const uint32_t e = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2});
    const uint32_t ring = g.ld32(obj + 0x18u);
    g.st32(e, id);
    g.stf(e + 4u, 1.0f);
    g.st32(e + 8u, 0);
    ctx->f[0] = 1.0f;
    if (ring == 0)
    {
        ret(ctx, e);
        return;
    }
    const uint32_t count = g.ld32(ring + 8u), cap = g.ld32(ring + 4u);
    setReg(ctx, 3, cap);
    if (count == cap)
    {
        setReg(ctx, 6, ring);
        setReg(ctx, 7, e);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, e);
        call(rdram, ctx, runtime, 0x2022E0u, {e});
        retVoid(ctx);
        return;
    }
    uint32_t at = g.ld32(ring + 0xCu) + count;
    if (static_cast<int32_t>(at) >= static_cast<int32_t>(cap))
        at -= cap;
    const uint32_t slot = (at << 2) + g.ld32(ring);
    g.st32(slot, e);
    setReg(ctx, 3, g.ld32(ring + 8u) + 1u);
    g.st32(ring + 8u, g.ld32(ring + 8u) + 1u);
    ret(ctx, slot);
}
} // namespace fn_001b13b0

// ===== 0x1B14E8 OnMenuButton_1B14E8 (was 001b14e8_OnMenuButton_1B14E8.cpp) =====
// 0x1B14E8 OnMenuButton_1B14E8(menu, button, f12 value): a button's (or stick's) input for a menu that takes it
// (+0xF8 + 4 x button set). Buttons 0..11: with +0xF4 clear, the d-pad (4..7) pushed past 0.1 goes straight to
// HandleMenuInput_1B0540 ({button, value}, 1). Otherwise held bits at +0x28: a release clears the bit (and with
// +0xB0 + 4 x button set queues QueueEvent_1B13B0 while the menu is showing: +0x150 one of 1, 0x10, 0x11, 0x13,
// 0x16); a press that was up posts an event {button, value, 0} to the queue at +0x18; one held queues
// QueueEvent_1B1270. With a stick (+0x2C), buttons 12 / 13 are its x / y: past +0.5 or -0.5 they press bits 17 /
// 18 / 19 / 20, posting {4, 1.0}, {5}, {6}, {7} or queueing 0x11..0x14 the same way, and in the middle release
// both. Without one, other buttons past 0.1 either way go to HandleMenuInput_1B0540 (when +0xF0) or post {button,
// value}. An event the full queue (+4 its size, +8 the count, +0xC the head, +0 the slots) cannot take is deleted
// (OperatorDelete_2022E0); with no queue it is left. v0 and f0 are left as the game leaves them.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b14e8 {
PS2X_DECOMP(0x1B14E8, OnMenuButton_1B14E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), button = arg(ctx, 1);
    const float value = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t input = frame.at(0);
    if (g.ld32(menu + 4 * button + 0xF8) == 0)
    {
        setReg(ctx, 2, menu + 4 * button);
        retVoid(ctx);
        return;
    }
    auto handle = [&]() { // straight to the menu
        g.st32(input, button);
        g.stf(input + 4, value);
        call(rdram, ctx, runtime, 0x1B0540u, {menu, input, 1});
        retVoid(ctx);
    };
    auto queueIfShowing = [&](uint32_t queue, uint32_t code) {
        const uint32_t state = g.ld32(menu + 0x150);
        if (state == 1 || state == 0x10 || state == 0x11 || state == 0x13 || state == 0x16)
            call(rdram, ctx, runtime, queue, {menu, code});
        else
            setReg(ctx, 2, 0x16); // (left by the tests)
    };
    // a new event {code, amount, 0} into the ring queue at +0x18, deleted when the queue is full
    auto post = [&](uint32_t code, float amount, bool amountIsOne) {
        const uint32_t event = call(rdram, ctx, runtime, 0x2023C0u, {0xC, 2});
        if (amountIsOne) // (a stick's: f0 and v0 left at the amount and the code)
        {
            ctx->f[0] = 1.0f;
            setReg(ctx, 2, code);
        }
        const uint32_t queue = g.ld32(menu + 0x18);
        g.st32(event, code);
        g.stf(event + 4, amount);
        g.st32(event + 8, 0);
        if (queue == 0)
        {
            retVoid(ctx);
            return;
        }
        const uint32_t count = g.ld32(queue + 8), size = g.ld32(queue + 4);
        if (count != size)
        {
            uint32_t index = g.ld32(queue + 0xC) + count;
            if (static_cast<int32_t>(index) >= static_cast<int32_t>(size))
                index -= size;
            const uint32_t slotAt = g.ld32(queue) + 4 * index;
            g.st32(slotAt, event);
            g.st32(queue + 8, g.ld32(queue + 8) + 1);
            setReg(ctx, 2, slotAt);
        }
        else
            call(rdram, ctx, runtime, 0x2022E0u, {event});
        retVoid(ctx);
    };
    // a stick direction held as a bit: a new push posts code, a held one queues its event
    auto stick = [&](uint32_t bit, uint32_t queued, uint32_t code) {
        const uint32_t bits = g.ld32(menu + 0x28), wasUp = ((bits >> bit) ^ 1) & 1;
        g.st32(menu + 0x28, bits | 1u << bit);
        setReg(ctx, 2, bits | 1u << bit);
        if (wasUp)
        {
            post(code, 1.0f, true);
            return;
        }
        queueIfShowing(0x1B1270u, queued);
        retVoid(ctx);
    };

    if (static_cast<int32_t>(button) >= 0 && static_cast<int32_t>(button) < 12)
    {
        const bool dpad = button >= 4 && button < 8;
        if (g.ld32(menu + 0xF4) == 0 && dpad && setCC(ctx, FPU_C_LT_S(asFloat(0x3DCCCCCDu), value))) // past 0.1
        {
            ctx->f[0] = asFloat(0x3DCCCCCDu);
            handle();
            return;
        }
        const uint32_t bits = g.ld32(menu + 0x28);
        const bool wasUp = ((static_cast<int32_t>(bits) >> button ^ 1) & 1) != 0;
        ctx->f[0] = 0.0f;
        if (setCC(ctx, FPU_C_EQ_S(value, 0.0f))) // released
        {
            g.st32(menu + 0x28, bits & ~(1u << button));
            setReg(ctx, 2, menu + 4 * button);
            if (g.ld32(menu + 4 * button + 0xB0) != 0)
                queueIfShowing(0x1B13B0u, button);
            retVoid(ctx);
            return;
        }
        g.st32(menu + 0x28, bits | 1u << button);
        if (wasUp)
        {
            post(button, value, false);
            return;
        }
        setReg(ctx, 2, bits | 1u << button);
        queueIfShowing(0x1B1270u, button);
        retVoid(ctx);
        return;
    }
    if (g.ld32(menu + 0x2C) != 0) // a stick: 12 its x, 13 its y
    {
        setReg(ctx, 2, 0xD);
        if (button != 12 && button != 13)
        {
            retVoid(ctx);
            return;
        }
        const uint32_t first = button == 12 ? 17u : 19u;
        ctx->f[0] = 0.5f;
        if (setCC(ctx, FPU_C_LT_S(0.5f, value)))
        {
            stick(first, first, first == 17 ? 4u : 6u); // (queued as 0x11 / 0x13)
            return;
        }
        ctx->f[0] = -0.5f;
        if (setCC(ctx, FPU_C_LT_S(value, -0.5f)))
        {
            stick(first + 1, first + 1, first == 17 ? 5u : 7u);
            return;
        }
        const uint32_t bits = g.ld32(menu + 0x28) & ~(1u << first) & ~(1u << (first + 1));
        g.st32(menu + 0x28, bits);
        setReg(ctx, 2, bits);
        retVoid(ctx);
        return;
    }
    ctx->f[0] = asFloat(0x3DCCCCCDu); // 0.1
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], value)))
    {
        ctx->f[0] = asFloat(0xBDCCCCCDu);
        if (!setCC(ctx, FPU_C_LT_S(value, ctx->f[0])))
        {
            setReg(ctx, 2, 0xC); // (left by the button tests)
            retVoid(ctx);
            return;
        }
    }
    if (g.ld32(menu + 0xF0) != 0)
    {
        handle();
        return;
    }
    post(button, value, false);
}
} // namespace fn_001b14e8

// ===== 0x1B1AF8 DrawLoadingIcon_1B1AF8 (was 001b1af8_DrawLoadingIcon_1B1AF8.cpp) =====
// 0x1B1AF8 DrawLoadingIcon_1B1AF8(obj, f12 = speed): draws three 2D sprites through the draw table at 0x730FD8
// (+0x10 sets a draw state, +0x14 reads one). Each sprite takes a primitive from 0x1B33F8 (layer 1 when +0x22C or
// +0x234 is set, else 0; then 8; then 9), sets its blend bits (+0x50 = (+0x50 & 0xFFFF00FF) | 0x3300) and binds it
// (state 1), then is drawn by 0x1B38A8 + 0x1B3FE0 with a colour on the stack. The first is 32x32 at (224, 362).
// When +0x22C or +0x234 is set, a second one 40x40 at (220, 358) follows (grey when +0x234 is 0) with states 10 / 11
// set to 5 / 2 around it and put back after; +0x22C is cleared either way. The third is 24x24 at (228, 350 + 4 *
// 0x26C590(angle * pi / 180)), where the angle at 0x3391EC advances by speed * 1800 and wraps at 360.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b1af8 {
PS2X_DECOMP(0x1B1AF8, DrawLoadingIcon_1B1AF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float speed = ctx->f[12];
    Frame f(ctx, 0x1C0);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t slots[6] = {0x190u, 0x180u, 0x170u, 0x160u, 0x150u, 0x140u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x130u), reg64(ctx, 31));
        g.stf(f.at(0x1B0u), ctx->f[22]);
        g.stf(f.at(0x1A8u), ctx->f[21]);
        g.stf(f.at(0x1A0u), ctx->f[20]);
    }
    const uint32_t table = 0x730FD8u, quad = f.at(0x10u), colour = f.at(0x110u);
    auto setState = [&](uint32_t what, uint32_t value) { call(rdram, ctx, runtime, g.ld32(table + 0x10u), {what, value}); };
    auto bindPrim = [&](uint32_t layer)
    {
        const uint32_t prim = call(rdram, ctx, runtime, 0x1B33F8u, {layer});
        const uint32_t bits = g.ld32(prim + 0x50u);
        const uint32_t first = g.ld32(prim);
        g.st32(prim + 0x50u, (bits & 0xFFFF00FFu) | 0x3300u);
        call(rdram, ctx, runtime, g.ld32(table + 0x10u), {1, first, prim});
    };
    auto drawSprite = [&](float x, float y, float size, float u)
    {
        ctx->f[12] = x; ctx->f[13] = y; ctx->f[14] = size; ctx->f[15] = size;
        ctx->f[16] = u; ctx->f[17] = 1.0f; ctx->f[18] = 0.0f; ctx->f[19] = 0.0f;
        g.stf(f.at(0x0u), 1.0f);
        g.stf(f.at(0x8u), 1.0f);
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
    };
    auto setColour = [&](uint8_t rgb) { g.st8(colour + 2u, rgb); g.st8(colour + 0u, rgb); g.st8(colour + 1u, rgb); };
    setColour(0xFF);
    g.st8(colour + 3u, 0xFFu);
    bindPrim(g.ld32(obj + 0x22Cu) != 0 || g.ld32(obj + 0x234u) != 0 ? 1u : 0u);
    setState(9, 1);
    drawSprite(224.0f, 362.0f, 32.0f, g.ldf(table + 0x8u));
    if (g.ld32(obj + 0x22Cu) != 0 || g.ld32(obj + 0x234u) != 0)
    {
        if (g.ld32(obj + 0x234u) == 0)
            setColour(0x7F);
        bindPrim(8);
        const uint32_t saved = f.at(0x120u);
        call(rdram, ctx, runtime, g.ld32(table + 0x14u), {0xAu, saved});
        call(rdram, ctx, runtime, g.ld32(table + 0x14u), {0xBu, saved + 4u});
        setState(0xA, 5);
        setState(0xB, 2);
        drawSprite(220.0f, 358.0f, 40.0f, g.ldf(table + 0x8u));
        setState(0xA, g.ld32(saved));
        setState(0xB, g.ld32(saved + 4u));
    }
    g.st32(obj + 0x22Cu, 0);
    setColour(0xFF);
    g.st8(colour + 3u, 0xFFu);
    bindPrim(9);
    ctx->f[12] = FPU_DIV_S(FPU_MUL_S(g.ldf(0x3391ECu), asFloat(0x40490FD8u)), 180.0f);
    call(rdram, ctx, runtime, 0x26C590u, {});
    const float y = FPU_ADD_S(FPU_MUL_S(ctx->f[0], 4.0f), 350.0f);
    const float angle = FPU_ADD_S(g.ldf(0x3391ECu), FPU_MUL_S(speed, 1800.0f));
    g.stf(0x3391ECu, angle);
    if (setCC(ctx, FPU_C_LT_S(360.0f, angle)))
        g.stf(0x3391ECu, FPU_SUB_S(angle, 360.0f));
    drawSprite(228.0f, y, 24.0f, g.ldf(table + 0x8u));
    retVoid(ctx); // v0 is what the last call left
}
} // namespace fn_001b1af8

// ===== 0x1B1E60 DrawCursorIcon_1B1E60 (was 001b1e60_DrawCursorIcon_1B1E60.cpp) =====
// 0x1B1E60 DrawCursorIcon(object, dt f12): draws a cursor's frame and icon. Nothing is drawn for kind +0x23C = -1.
// The colour is grey (0x7F) when +0x238 is set; otherwise the shared angle [0x3391F0] advances by dt * 360 (times 5
// while +0x230 is above 0) and wraps at 360, and the colour pulses with 127 * sin(angle) + 127 (the green and blue
// halved, and the glow at the end drawn, while +0x230 is above 0). Texture 8 is drawn as a 40x40 quad at (220, 358),
// then texture 2 * kind (+1 when +0x230 is 0 or more) as a 32x32 quad at (224, 362) in white, and for the glow
// texture 12 again at (220, 358). Each texture's +0x50 is set to (& 0xFFFF00FF) | 0x3300 and bound through the
// device (state 1); states 9 / 0xA / 0xB are set around the draws and 0xA / 0xB put back.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b1e60 {
PS2X_DECOMP(0x1B1E60, DrawCursorIcon, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    const Frame frame(ctx, 0x1E0);
    const int saves[8][2] = {{19, 0x170}, {16, 0x1A0}, {17, 0x190}, {18, 0x180}, {20, 0x160}, {21, 0x150}, {22, 0x140}, {31, 0x130}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const uint32_t fsaves[5][2] = {{20, 0x1B0}, {24, 0x1D0}, {23, 0x1C8}, {22, 0x1C0}, {21, 0x1B8}};
    for (const auto &fs : fsaves)
        g.stf(frame.at(fs[1]), ctx->f[fs[0]]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        for (const auto &fs : fsaves)
            ctx->f[fs[0]] = g.ldf(frame.at(fs[1]));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // device calls: +0x10 sets a state, +0x14 reads one
    const auto device = [&](uint32_t slot, uint32_t a0, uint32_t a1) {
        setReg(ctx, 2, g.ld32(0x730FD8u + slot));
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        callAt(g.ld32(0x730FD8u + slot));
    };
    const uint32_t colour = frame.at(0x110u), quad = frame.at(0x10u);
    const auto setRgb = [&](uint32_t r, uint32_t gb) {
        g.st8(colour, static_cast<uint8_t>(r));
        g.st8(colour + 1u, static_cast<uint8_t>(gb));
        g.st8(colour + 2u, static_cast<uint8_t>(gb));
    };
    // binds texture kind: +0x50 = (& 0xFFFF00FF) | 0x3300, then device state 1 = its raster
    const auto bind = [&](uint32_t kind, bool first) {
        setReg(ctx, 4, kind);
        const uint32_t texture = callAt(0x1B33F8u); // GetByKind_1B33F8
        setReg(ctx, 6, texture);
        const uint32_t word = (g.ld32(texture + 0x50u) & 0xFFFF00FFu) | 0x3300u;
        g.st32(texture + 0x50u, word);
        return std::pair<uint32_t, bool>(g.ld32(texture), first);
    };
    const auto drawQuad = [&](float x, float y, float size) {
        ctx->f[16] = g.ldf(0x730FE0u);
        g.stf(frame.at(0u), 1.0f);
        g.stf(frame.at(8u), 1.0f);
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = size;
        ctx->f[15] = size;
        ctx->f[17] = 1.0f;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        setReg(ctx, 4, quad);
        setReg(ctx, 5, colour);
        setReg(ctx, 6, 0u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4
    };
    setReg(ctx, 19, object);
    ctx->f[20] = ctx->f[12];

    setReg(ctx, 2, 0xFFFFFFFFu);
    if (g.ld32(object + 0x23Cu) == 0xFFFFFFFFu)
        return finish();
    for (uint32_t k = 0; k < 4u; ++k)
        g.st8(colour + k, 0xFFu);
    setReg(ctx, 22, 0u);
    bool glow = false;
    if (g.ld32(object + 0x238u) != 0)
        setRgb(0x7Fu, 0x7Fu);
    else
    {
        setReg(ctx, 16, 0x340000u);
        constexpr uint32_t kAngle = 0x3391F0u;
        const bool fast = lt_s(0.0f, g.ldf(object + 0x230u));
        float pi;
        const uint32_t piBits = 0x40490FD8u;
        std::memcpy(&pi, &piBits, 4);
        ctx->f[1] = pi;
        ctx->f[0] = 180.0f;
        ctx->f[12] = div_s(mul_s(g.ldf(kAngle), pi), 180.0f);
        callAt(0x26C590u); // Sinf26C590
        ctx->f[12] = 360.0f;
        ctx->f[2] = 127.0f;
        float angle;
        if (fast)
        {
            ctx->f[4] = 5.0f;
            ctx->f[1] = mul_s(mul_s(ctx->f[20], 360.0f), 5.0f);
            ctx->f[0] = mul_s(ctx->f[0], 127.0f);
            ctx->f[3] = g.ldf(kAngle);
            angle = add_s(ctx->f[3], ctx->f[1]);
        }
        else
        {
            ctx->f[3] = mul_s(ctx->f[20], 360.0f);
            ctx->f[1] = g.ldf(kAngle);
            ctx->f[0] = mul_s(ctx->f[0], 127.0f);
            angle = add_s(ctx->f[1], ctx->f[3]);
        }
        const int32_t wave = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[2], &wave, 4);
        const uint32_t level = static_cast<uint32_t>(wave) + 0x7Fu;
        g.stf(kAngle, angle);
        if (fast)
            ctx->f[0] = angle;
        else
            ctx->f[1] = angle;
        if (lt_s(360.0f, angle))
        {
            ctx->f[0] = sub_s(angle, 360.0f);
            g.stf(kAngle, ctx->f[0]);
        }
        if (fast)
        {
            setReg(ctx, 3, level);
            const uint32_t half = static_cast<uint32_t>(static_cast<int32_t>(level + (level >> 31)) >> 1);
            setReg(ctx, 2, half);
            glow = true;
            setReg(ctx, 22, 1u);
            setRgb(level, half);
        }
        else
        {
            setReg(ctx, 2, level);
            setRgb(level, level);
        }
    }

    // the frame: texture 8, 40x40 at (220, 358)
    setReg(ctx, 18, 0xFFFF0000u);
    setReg(ctx, 4, 8u);
    const uint32_t frameTexture = callAt(0x1B33F8u); // GetByKind_1B33F8
    setReg(ctx, 18, 0xFFFF00FFu);
    setReg(ctx, 6, frameTexture);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 17, 0x730FD8u);
    const uint32_t frameRaster = g.ld32(frameTexture);
    setReg(ctx, 16, frameRaster);
    g.st32(frameTexture + 0x50u, (g.ld32(frameTexture + 0x50u) & 0xFFFF00FFu) | 0x3300u);
    ctx->f[21] = 0.0f;
    setReg(ctx, 21, 0x730FC8u);
    ctx->f[20] = 1.0f;
    ctx->f[22] = 40.0f;
    setReg(ctx, 20, 0xFFu);
    device(0x10u, 9u, 1u);
    ctx->f[23] = 220.0f;
    ctx->f[24] = 358.0f;
    device(0x10u, 1u, frameRaster);
    device(0x14u, 0xAu, frame.at(0x120u));
    device(0x14u, 0xBu, frame.at(0x124u));
    device(0x10u, 0xAu, 5u);
    device(0x10u, 0xBu, 2u);
    setReg(ctx, 16, colour);
    drawQuad(220.0f, 358.0f, 40.0f);
    device(0x10u, 0xAu, g.ld32(frame.at(0x120u)));
    device(0x10u, 0xBu, g.ld32(frame.at(0x124u)));

    // the icon: texture 2 * kind (+1 when +0x230 >= 0), 32x32 at (224, 362), white
    ctx->f[0] = g.ldf(object + 0x230u);
    const uint32_t kind = g.ld32(object + 0x23Cu);
    setReg(ctx, 2, kind);
    setRgb(0xFFu, 0xFFu);
    const auto icon = bind((kind << 1) + (le_s(0.0f, ctx->f[0]) ? 1u : 0u), false);
    device(0x10u, 1u, icon.first);
    drawQuad(224.0f, 362.0f, 32.0f);
    if (glow)
    {
        device(0x14u, 0xAu, frame.at(0x128u));
        device(0x14u, 0xBu, frame.at(0x12Cu));
        device(0x10u, 0xAu, 5u);
        device(0x10u, 0xBu, 6u);
        setReg(ctx, 4, 0xCu);
        const uint32_t glowTexture = callAt(0x1B33F8u); // GetByKind_1B33F8 (no +0x50 change)
        device(0x10u, 1u, g.ld32(glowTexture));
        setRgb(0xFFu, 0xFFu);
        drawQuad(220.0f, 358.0f, 40.0f);
        device(0x10u, 0xAu, g.ld32(frame.at(0x128u)));
        device(0x10u, 0xBu, g.ld32(frame.at(0x12Cu)));
    }
    finish();
}
} // namespace fn_001b1e60

// ===== 0x1B22E8 Global33830CHas198 (was 001b22e8_Global33830CHas198.cpp) =====
// 0x1B22E8 Global33830CHas198(): 1 when the object at 0x33830C has a word set at +0x198, else 0.
#include "ps2x_decomp.h"
namespace fn_001b22e8 {
PS2X_DECOMP(0x1B22E8, Global33830CHas198, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(g.ld32(0x33830Cu) + 0x198) != 0 ? 1u : 0u);
}
} // namespace fn_001b22e8

// ===== 0x1B2300 GetEntry_1B2300 (was 001b2300_GetEntry_1B2300.cpp) =====
// 0x1B2300 GetEntry_1B2300(i): the table at *0x33916C (made by 0x1AF560(1) when missing), entry i.
#include "ps2x_decomp.h"
namespace fn_001b2300 {
PS2X_DECOMP(0x1B2300, GetEntry_1B2300, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    if (g.ld32(0x33916Cu) == 0)
        call(rdram, ctx, runtime, 0x1AF560u, {1});
    const uint32_t at = (i << 2) + g.ld32(0x33916Cu);
    setReg(ctx, 3, at);
    ret(ctx, g.ld32(at));
}
} // namespace fn_001b2300

// ===== 0x1B2350 CreateGlobal_1B2350 (was 001b2350_CreateGlobal_1B2350.cpp) =====
// 0x1B2350 CreateGlobal_1B2350(): *0x339168 = 0x1AF638(0x2023C0(0x24C, 2)) (allocate and construct).
#include "ps2x_decomp.h"
namespace fn_001b2350 {
PS2X_DECOMP(0x1B2350, CreateGlobal_1B2350, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x24Cu, 2});
    g.st32(0x339168u, call(rdram, ctx, runtime, 0x1AF638u, {mem}));
    retVoid(ctx);
}
} // namespace fn_001b2350

// ===== 0x1B23A0 SetPair_1B23A0 (was 001b23a0_SetPair_1B23A0.cpp) =====
// 0x1B23A0 SetPair_1B23A0(x): 0x1FF260(x, 0x6F8918, 0, 10), then 0x1FF260(x, 0x6F8910, 0, 32000).
#include "ps2x_decomp.h"
namespace fn_001b23a0 {
PS2X_DECOMP(0x1B23A0, SetPair_1B23A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {x, 0x6F8918u, 0, 10});
    call(rdram, ctx, runtime, 0x1FF260u, {x, 0x6F8910u, 0, 0x7D00u});
    retVoid(ctx);
}
} // namespace fn_001b23a0

// ===== 0x1B23F0 ApplyPair_1B23F0 (was 001b23f0_ApplyPair_1B23F0.cpp) =====
// 0x1B23F0 ApplyPair_1B23F0(x): 0x1FEC30(x, 0x6F8918), then 0x1FEC30(x, 0x6F8910).
#include "ps2x_decomp.h"
namespace fn_001b23f0 {
PS2X_DECOMP(0x1B23F0, ApplyPair_1B23F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {x, 0x6F8918u});
    call(rdram, ctx, runtime, 0x1FEC30u, {x, 0x6F8910u});
    retVoid(ctx);
}
} // namespace fn_001b23f0

// ===== 0x1B2430 ForEachSlot_1B2430 (was 001b2430_ForEachSlot_1B2430.cpp) =====
// 0x1B2430 ForEachSlot_1B2430(obj, keep): 0x17EA18(obj, 0) unless keep; then method 0x84 (vtable at +0x258) of each
// of the 29 items at obj+0x15C that is set.
#include "ps2x_decomp.h"
namespace fn_001b2430 {
PS2X_DECOMP(0x1B2430, ForEachSlot_1B2430, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) == 0)
        call(rdram, ctx, runtime, 0x17EA18u, {obj, arg(ctx, 1)});
    for (uint32_t i = 0; i < 29; ++i)
    {
        const uint32_t item = g.ld32(obj + 0x15Cu + i * 4u);
        if (item == 0)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x80u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x84u), {self, item});
    }
    retVoid(ctx);
}
} // namespace fn_001b2430

// ===== 0x1B24A0 PickTrack_1B24A0 (was 001b24a0_PickTrack_1B24A0.cpp) =====
// 0x1B24A0 PickTrack_1B24A0(obj): the old track named at (*0x339168)+0x148 (when non-empty, 0x312AE0) is found with
// 0x2052A8 and its +0x24 cleared; the new one is *0x3391E8 when (*0x33830C)+0x198 is set, else *0x3391E4: found the
// same way, its +0x24 = 1, and obj+0x148 = its name.
// The prologue's register saves (callees can see this stack).
#include "ps2x_decomp.h"
namespace fn_001b24a0 {
PS2X_DECOMP(0x1B24A0, PickTrack_1B24A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    const uint32_t old = g.ld32(g.ld32(0x339168u) + 0x148u);
    if (old != 0)
    {
        call(rdram, ctx, runtime, 0x312AE0u, {old});
        if (reg64(ctx, 2) != 0)
        {
            call(rdram, ctx, runtime, 0x2052A8u, {old, 0, 0});
            if (reg64(ctx, 2) != 0)
                g.st32(reg(ctx, 2) + 0x24u, 0);
        }
    }
    const uint32_t name = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? g.ld32(0x3391E8u) : g.ld32(0x3391E4u);
    const uint32_t found = call(rdram, ctx, runtime, 0x2052A8u, {name, 0, 0});
    setReg(ctx, 3, found);
    if (reg64(ctx, 2) != 0)
        g.st32(found + 0x24u, 1);
    g.st32(obj + 0x148u, name);
    ret(ctx, 1);
}
} // namespace fn_001b24a0

// ===== 0x1B2548 AddUnique_1B2548 (was 001b2548_AddUnique_1B2548.cpp) =====
// 0x1B2548 AddUnique_1B2548(obj, item): 1 when item was appended to the list at obj+8 {count, head, tail; nodes {item,
// next, prev}}; 0 for no item or when an item with its id (+0x4C) is already there (0x1B25F0).
#include "ps2x_decomp.h"
namespace fn_001b2548 {
PS2X_DECOMP(0x1B2548, AddUnique_1B2548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t item64 = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1B25F0u, {obj, g.ld32(item + 0x4Cu)});
    if (item64 == 0 || reg64(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t list = obj + 8u;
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
    g.st32(obj + 8u, g.ld32(obj + 8u) + 1u);
    setReg(ctx, 3, node);
    ret(ctx, 1);
}
} // namespace fn_001b2548

// ===== 0x1B25F0 SendTo_1B25F0 (was 001b25f0_SendTo_1B25F0.cpp) =====
// 0x1B25F0 SendTo_1B25F0(obj, id): the first item of the list at obj+0xC (+0 item, +4 next) whose +0x4C is id gets
// its method 0x74 (vtable at +0x258) with id, and its result is returned; 0 when there is none.
#include "ps2x_decomp.h"
namespace fn_001b25f0 {
PS2X_DECOMP(0x1B25F0, SendTo_1B25F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t id = reg64(ctx, 5);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0xCu); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        if (item == 0 || sext(g.ld32(item + 0x4Cu)) != id)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x70u))));
        setReg(ctx, 6, item);
        call(rdram, ctx, runtime, g.ld32(vt + 0x74u), {self, static_cast<uint32_t>(id), item});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_001b25f0

// ===== 0x1B2650 SendToNamed_1B2650 (was 001b2650_SendToNamed_1B2650.cpp) =====
// 0x1B2650 SendToNamed_1B2650(obj, name): id = 0x197100(name, -1); the first item of the list at obj+0xC (+0 item,
// +4 next) whose +0x4C is id gets its method 0x74 (vtable at +0x258), and its result is returned; 0 when none.
#include "ps2x_decomp.h"
namespace fn_001b2650 {
PS2X_DECOMP(0x1B2650, SendToNamed_1B2650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x197100u, {arg(ctx, 1), 0xFFFFFFFFu});
    const uint64_t id = reg64(ctx, 2);
    setReg64(ctx, 4, id);
    for (uint32_t node = g.ld32(obj + 0xCu); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        if (item == 0 || sext(g.ld32(item + 0x4Cu)) != id)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x70u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x74u), {self, item});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_001b2650

// ===== 0x1B26D0 Push_1B26D0 (was 001b26d0_Push_1B26D0.cpp) =====
// 0x1B26D0 Push_1B26D0(obj, a, b, f12): a new 12-byte node {a, f12, b} (0x2023C0(0xC, 2)) goes into the ring at
// obj+0x18 {+0 slots, +4 size, +8 count, +0xC start}; when the ring is full it is freed (0x2022E0), and when there
// is no ring it is kept as it is.
#include "ps2x_decomp.h"
namespace fn_001b26d0 {
PS2X_DECOMP(0x1B26D0, Push_1B26D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float value = ctx->f[12];
    const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2});
    const uint32_t ring = g.ld32(obj + 0x18u);
    setReg(ctx, 7, node);
    setReg(ctx, 9, node);
    setReg(ctx, 6, ring);
    g.st32(node, a);
    g.stf(node + 4u, value);
    g.st32(node + 8u, b);
    if (ring == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t count = g.ld32(ring + 8u), size = g.ld32(ring + 4u);
    setReg(ctx, 4, count);
    setReg(ctx, 3, size);
    setReg(ctx, 8, 1);
    if (count == size)
    {
        setReg(ctx, 8, 0);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        retVoid(ctx);
        return;
    }
    uint32_t at = g.ld32(ring + 0xCu) + count;
    setReg(ctx, 4, at - size);
    if (static_cast<int32_t>(at) >= static_cast<int32_t>(size))
        at -= size;
    setReg(ctx, 5, g.ld32(ring));
    setReg(ctx, 2, (at << 2) + g.ld32(ring));
    g.st32((at << 2) + g.ld32(ring), node);
    setReg(ctx, 3, g.ld32(ring + 8u) + 1u);
    g.st32(ring + 8u, g.ld32(ring + 8u) + 1u);
    retVoid(ctx);
}
} // namespace fn_001b26d0

// ===== 0x1B2798 Forward_1B2798 (was 001b2798_Forward_1B2798.cpp) =====
// 0x1B2798 Forward_1B2798(obj, msg): obj+0x154 = t = 0x1AF240(obj+0x158); unless msg[0] is 0x32, t's method 0x4C
// (vtable at +0x258) gets msg.
#include "ps2x_decomp.h"
namespace fn_001b2798 {
PS2X_DECOMP(0x1B2798, Forward_1B2798, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t t = call(rdram, ctx, runtime, 0x1AF240u, {g.ld32(obj + 0x158u)});
    g.st32(obj + 0x154u, t);
    setReg(ctx, 6, t);
    setReg(ctx, 5, msg);
    const bool hasTarget = reg64(ctx, 2) != 0;
    setReg(ctx, 2, g.ld32(msg) ^ 0x32u);
    if (g.ld32(msg) != 0x32u && hasTarget)
    {
        const uint32_t vt = g.ld32(t + 0x258u);
        const uint32_t self = t + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x48u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x4Cu), {self, msg, t});
    }
    retVoid(ctx);
}
} // namespace fn_001b2798

// ===== 0x1B2808 Start_1B2808 (was 001b2808_Start_1B2808.cpp) =====
// 0x1B2808 Start_1B2808(obj, x): 0x1EFC50(*0x6B4120, 0, 0, 1, 0, 2.5f) for x, else 0x1EFD78(*0x6B4120, 0, 0, 0, 2.5f);
// obj+0x20 = x, 0x40 bytes at obj+0xF8 cleared, obj+0x1C = 1.
#include "ps2x_decomp.h"
namespace fn_001b2808 {
PS2X_DECOMP(0x1B2808, Start_1B2808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    ctx->f[12] = 2.5f;
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 0, 1, 0});
    else
        call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0, 0, 0});
    g.st32(obj + 0x20u, x);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xF8u, 0, 0x40u});
    setReg(ctx, 3, 1);
    g.st32(obj + 0x1Cu, 1);
    retVoid(ctx);
}
} // namespace fn_001b2808

// ===== 0x1B28A0 SetChildOn_15C (was 001b28a0_SetChildOn_15C.cpp) =====
// 0x1B28A0 SetChildOn_15C(obj, i): for child o = obj+0x15C + i*4 (when set): o's method at (o+0x258)+0x6C
// (this-offset the s16 at +0x68) with (o + offset, 1, o).
#include "ps2x_decomp.h"
namespace fn_001b28a0 {
PS2X_DECOMP(0x1B28A0, SetChildOn_15C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t at = arg(ctx, 0) + (arg(ctx, 1) << 2);
    const uint32_t o = g.ld32(at + 0x15Cu);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, o);
    setReg(ctx, 4, at);
    if (o != 0)
    {
        const uint32_t cls = g.ld32(o + 0x258u);
        setReg(ctx, 2, cls);
        setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x68u)))));
        call(rdram, ctx, runtime, g.ld32(cls + 0x6Cu));
    }
    retVoid(ctx);
}
} // namespace fn_001b28a0

// ===== 0x1B28E0 SetChildOff_15C (was 001b28e0_SetChildOff_15C.cpp) =====
// 0x1B28E0 SetChildOff_15C(obj, i): as 0x1B28A0 with 0 in place of 1.
#include "ps2x_decomp.h"
namespace fn_001b28e0 {
PS2X_DECOMP(0x1B28E0, SetChildOff_15C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t at = arg(ctx, 0) + (arg(ctx, 1) << 2);
    const uint32_t o = g.ld32(at + 0x15Cu);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, o);
    setReg(ctx, 4, at);
    if (o != 0)
    {
        const uint32_t cls = g.ld32(o + 0x258u);
        setReg(ctx, 2, cls);
        setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x68u)))));
        call(rdram, ctx, runtime, g.ld32(cls + 0x6Cu));
    }
    retVoid(ctx);
}
} // namespace fn_001b28e0

// ===== 0x1B2920 Start_1B2920 (was 001b2920_Start_1B2920.cpp) =====
// 0x1B2920 Start_1B2920(obj, a, b): obj+0x220 = b, +0x224 = a, +0x21C = +0x218 = 1, clears 0x40 bytes at obj+0xF8,
// then 0x1EFC50(*0x6B4120, 0, 0, 1, 0, 5.0f).
#include "ps2x_decomp.h"
namespace fn_001b2920 {
PS2X_DECOMP(0x1B2920, Start_1B2920, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    g.st32(obj + 0x220u, b);
    g.st32(obj + 0x224u, a);
    g.st32(obj + 0x21Cu, 1);
    g.st32(obj + 0x218u, 1);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xF8u, 0, 0x40u});
    ctx->f[12] = 5.0f;
    call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 0, 1, 0});
    retVoid(ctx);
}
} // namespace fn_001b2920

// ===== 0x1B2980 Call1EFD78With5 (was 001b2980_Call1EFD78With5.cpp) =====
// 0x1B2980 Call1EFD78With5(): 0x1EFD78(word at 0x6B4120, 0, 0, 0, 5.0).
#include "ps2x_decomp.h"
namespace fn_001b2980 {
PS2X_DECOMP(0x1B2980, Call1EFD78With5, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[12] = asFloat(0x40A00000u);
    call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0u, 0u, 0u});
    retVoid(ctx);
}
} // namespace fn_001b2980

// ===== 0x1B29C8 Enable_1B29C8 (was 001b29c8_Enable_1B29C8.cpp) =====
// 0x1B29C8 Enable_1B29C8(obj, on, x): turning on (when +0x228 is 0) sets 0x6F8918 to 10 and 0x6F8910 to 32000 on obj
// (0x1FF260); turning off (when it is set) applies them (0x1FEC30) and clears +0x228. Then +0x228 = x, +0x23C = -1
// and +0x230 = -1.0f.
#include "ps2x_decomp.h"
namespace fn_001b29c8 {
PS2X_DECOMP(0x1B29C8, Enable_1B29C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 2);
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 6, 0);
        if (g.ld32(obj + 0x228u) == 0)
        {
            call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8918u, 0, 10});
            call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8910u, 0, 0x7D00u});
        }
    }
    else if (g.ld32(obj + 0x228u) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8918u});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8910u});
        g.st32(obj + 0x228u, 0);
    }
    else
        setReg(ctx, 4, obj);
    ctx->f[0] = -1.0f;
    g.st32(obj + 0x228u, x);
    g.st32(obj + 0x23Cu, 0xFFFFFFFFu);
    g.stf(obj + 0x230u, -1.0f);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001b29c8

// ===== 0x1B2A78 SetField234 (was 001b2a78_SetField234.cpp) =====
// 0x1B2A78 SetField234(obj, value): obj+0x234 = value; the float +0x230 = 1.0 when value is set (also left in f0),
// else 0.
#include "ps2x_decomp.h"
namespace fn_001b2a78 {
PS2X_DECOMP(0x1B2A78, SetField234, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x234, arg(ctx, 1));
    if (reg64(ctx, 5) == 0)
    {
        g.st32(obj + 0x230, 0);
        return retVoid(ctx);
    }
    ctx->f[0] = 1.0f;
    g.stf(obj + 0x230, 1.0f);
    retVoid(ctx);
}
} // namespace fn_001b2a78

// ===== 0x1B2A98 ResetScale230 (was 001b2a98_ResetScale230.cpp) =====
// 0x1B2A98 ResetScale230(obj): obj+0x238 = 0, float obj+0x230 = 1.2 (0x3F99999A); 1.2 is left in f0.
#include "ps2x_decomp.h"
namespace fn_001b2a98 {
PS2X_DECOMP(0x1B2A98, ResetScale230, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float scale = asFloat(0x3F99999Au);
    g.st32(obj + 0x238u, 0);
    g.stf(obj + 0x230u, scale);
    ctx->f[0] = scale;
    retVoid(ctx);
}
} // namespace fn_001b2a98

// ===== 0x1B2AB8 SetField23C (was 001b2ab8_SetField23C.cpp) =====
// 0x1B2AB8 SetField23C(obj, value): obj+0x23C = value, obj+0x238 = 0.
#include "ps2x_decomp.h"
namespace fn_001b2ab8 {
PS2X_DECOMP(0x1B2AB8, SetField23C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x23C, value);
    g.st32(obj + 0x238, 0);
    retVoid(ctx);
}
} // namespace fn_001b2ab8

// ===== 0x1B2AC8 Countdown_1B2AC8 (was 001b2ac8_Countdown_1B2AC8.cpp) =====
// 0x1B2AC8 Countdown_1B2AC8(obj, dt f12): a running timer (+0x230 >= 0) drops by dt; when it goes below 0: +0x234 = 0,
// with +0x228 set obj leaves the lists at 0x6F8918 and 0x6F8910 (0x1FEC30), then +0x23C = -1, +0x230 = -1.0f and
// +0x228 = 0. Then state +0x228 1 runs 0x1B1AF8(obj, dt) and 2 runs 0x1B1E60(obj, dt).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b2ac8 {
PS2X_DECOMP(0x1B2AC8, Countdown_1B2AC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    float t = g.ldf(obj + 0x230u);
    ctx->f[0] = t;
    if (FPU_C_OLE_S(0.0f, t))
    {
        t = FPU_SUB_S(t, dt);
        ctx->f[0] = t;
        g.stf(obj + 0x230u, t);
        if (FPU_C_OLT_S(t, 0.0f))
        {
            g.st32(obj + 0x234u, 0);
            setReg(ctx, 2, g.ld32(obj + 0x228u));
            if (g.ld32(obj + 0x228u) != 0)
            {
                call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8918u});
                call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8910u});
                g.st32(obj + 0x228u, 0);
            }
            ctx->f[0] = -1.0f;
            setReg(ctx, 2, 0xFFFFFFFFu);
            g.st32(obj + 0x23Cu, 0xFFFFFFFFu);
            g.stf(obj + 0x230u, -1.0f);
            g.st32(obj + 0x228u, 0);
        }
    }
    const uint32_t state = g.ld32(obj + 0x228u);
    setReg(ctx, 3, state);
    setReg(ctx, 2, 2);
    ctx->f[12] = dt;
    if (state == 1)
        call(rdram, ctx, runtime, 0x1B1AF8u, {obj});
    else if (state == 2)
        call(rdram, ctx, runtime, 0x1B1E60u, {obj});
    retVoid(ctx);
}
} // namespace fn_001b2ac8

// ===== 0x1B2B98 GetField210_1B2B98 (was 001b2b98_GetField210_1B2B98.cpp) =====
// 0x1B2B98 GetField210_1B2B98(obj): the word at +0x210 of the object.
#include "ps2x_decomp.h"
namespace fn_001b2b98 {
PS2X_DECOMP(0x1B2B98, GetField210_1B2B98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x210));
}
} // namespace fn_001b2b98

// ===== 0x1B2BA0 CreateBuffer_1B2BA0 (was 001b2ba0_CreateBuffer_1B2BA0.cpp) =====
// 0x1B2BA0 CreateBuffer_1B2BA0(obj): obj+0x210 = 0x2286C0(0x80, 0x40, 0x20, 0x504).
#include "ps2x_decomp.h"
namespace fn_001b2ba0 {
PS2X_DECOMP(0x1B2BA0, CreateBuffer_1B2BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x210u, call(rdram, ctx, runtime, 0x2286C0u, {0x80u, 0x40u, 0x20u, 0x504u}));
    retVoid(ctx);
}
} // namespace fn_001b2ba0

// ===== 0x1B2BD8 RestartSound_1B2BD8 (was 001b2bd8_RestartSound_1B2BD8.cpp) =====
// 0x1B2BD8 RestartSound_1B2BD8(obj): when obj has a sound +0x210, runs 0x247148(sound, 1), sets +0x214 = 1 and
// calls 0x1D8738(sound). The function list runs this entry on into the next functions; only this first function
// is written here.
#include "ps2x_decomp.h"
namespace fn_001b2bd8 {
PS2X_DECOMP(0x1B2BD8, RestartSound_1B2BD8, ps2x_decomp::Calls)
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
    if (g.ld32(obj + 0x210u) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x247148u, {g.ld32(obj + 0x210u), 1});
    g.st32(obj + 0x214u, 1);
    call(rdram, ctx, runtime, 0x1D8738u, {g.ld32(obj + 0x210u)});
    retVoid(ctx);
}
} // namespace fn_001b2bd8

// ===== 0x1B2C20 ReadRecords_1B2C20 (was 001b2c20_ReadRecords_1B2C20.cpp) =====
// 0x1B2C20 ReadRecords_1B2C20(obj, chunk): ReadRecords_13BF68(obj, chunk) first, then walks the chunk's records
// (the iterator {current, id *0x6F8620} on the stack, InitPair_1FC320 / SkipToNextChunk; record: +0 size, +4 kind,
// +8 value). Kinds 0-2 assign the named refs +0x44 / +0x4C / +0x54 (AssignRef1FECD8(obj+0x38, ref, value, 0)),
// 3 hashes the name (+0x5C = 0x1F3648(value, 0)), 4-7 are whole numbers kept as floats +0x60..+0x6C, 8 a word
// +0x70, 9 a float +0x78, 10-12 three floats a, b, c (start 0). At the end +0x7C = a, +0x84 = a + c, +0x80 = a + c + b.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b2c20 {
PS2X_DECOMP(0x1B2C20, ReadRecords_1B2C20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60); // the iterator at +0
    const float saved20 = ctx->f[20], saved21 = ctx->f[21], saved22 = ctx->f[22];
    const uint32_t obj = arg(ctx, 0), chunk = arg(ctx, 1), it = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    // the game keeps a, b, c in f21, f22, f20 while its callees run
    float &a = ctx->f[21], &b = ctx->f[22], &c = ctx->f[20];
    a = b = c = 0.0f;
    call(rdram, ctx, runtime, 0x1FC700u, {it, chunk, g.ld32(0x6F8620u)});
    uint32_t lastValue = 0; // v0 at the end: the first record's size (0), or the last record pointer read
    for (uint32_t rec = g.ld32(it); g.ld32(rec) != 0; rec = g.ld32(it), lastValue = rec)
    {
        const uint32_t kind = g.ld32(rec + 4u), value = rec + 8u;
        static const uint32_t kRef[3] = {0x44u, 0x4Cu, 0x54u};
        switch (kind)
        {
        case 0: case 1: case 2:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38u, obj + kRef[kind], value, 0u});
            break;
        case 3:
            g.st32(obj + 0x5Cu, call(rdram, ctx, runtime, 0x1F3648u, {value, 0u}));
            break;
        case 4: case 5: case 6: case 7:
            ctx->f[0] = cvtsw(static_cast<int32_t>(g.ld32(value)));
            g.stf(obj + 0x60u + (kind - 4u) * 4u, ctx->f[0]);
            break;
        case 8:
            g.st32(obj + 0x70u, g.ld32(value));
            break;
        case 9:
        {
            const uint32_t bits = g.ld32(value); // copied as bits (lwc1 / swc1)
            std::memcpy(&ctx->f[0], &bits, 4);
            g.st32(obj + 0x78u, bits);
        }
            break;
        case 10: a = g.ldf(value); break;
        case 11: b = g.ldf(value); break;
        case 12: c = g.ldf(value); break;
        default: break;
        }
        const uint32_t current = g.ld32(it);
        g.st32(it, current + g.ld32(current));
        call(rdram, ctx, runtime, 0x1FC320u, {it, 1u});
    }
    const float ac = add_s(a, c);
    g.stf(obj + 0x7Cu, a);
    g.stf(obj + 0x84u, ac);
    g.stf(obj + 0x80u, add_s(ac, b));
    ctx->f[0] = ac;
    ctx->f[1] = add_s(ac, b);
    ctx->f[20] = saved20;
    ctx->f[21] = saved21;
    ctx->f[22] = saved22;
    ret(ctx, lastValue);
}
} // namespace fn_001b2c20

// ===== 0x1B2DF0 HandleMessage_1B2DF0 (was 001b2df0_HandleMessage_1B2DF0.cpp) =====
// 0x1B2DF0 HandleMessage_1B2DF0(obj, msg): after the base handler (0x13C2F0, empty), by the message id msg+0:
//  - the start id +0x44: the owner part +0x38 takes the shared refs 0x6F8880 (0x1FF260(owner, ref, 0, 0x8000)) and
//    0x6F8918 (0x1FF260(owner, ref, 0, 0)) unless it holds them already (ListHasItem); +0x8C = GetCurrent702D34(0),
//    the time +0x88 = 0 and the alpha byte +0x77 = 0.
//  - the id +0x54: the time +0x88 is raised to at least +0x84.
//  - the tick 0x6F8880 (with data msg+4, its float +8 the step): time += step. Past the end +0x80 the fade is over:
//    alpha 0, both shared refs released (ReleaseRef) and the sound +0x4C plays (0x1FF460 on a stack pair {sound,
//    0}) unless it is the null sound *0x701A70 or has no data. Past the fade-out start +0x84 the alpha falls from 255
//    to 0; before the fade-in end +0x7C it rises from 0 to 255; in between it is 255.
//  - the draw 0x6F8918, with a name +0x5C, while 0x1D7688() is 0 and +0x8C is set: draws through 0x2173B0
//    (GetCurrent702D34(0), +0x5C, +0x60, +0x74, +0x70, f12 = +0x78) with the render states 6 and 8 (hooks
//    *0x730FEC get / *0x730FE8 set at 0x730FD8) set to 0 around it.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b2df0 {
PS2X_DECOMP(0x1B2DF0, HandleMessage_1B2DF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70); // the sound pair at +0, the two saved render states at +0x10 / +0x14
    constexpr uint32_t kTick = 0x6F8880u, kDraw = 0x6F8918u, kHooks = 0x730FD8u;
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1), owner = obj + 0x38u;
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x44u))
    {
        if (call(rdram, ctx, runtime, 0x1FF338u, {owner, kTick}) == 0)
            call(rdram, ctx, runtime, 0x1FF260u, {owner, kTick, 0u, 0x8000u});
        if (call(rdram, ctx, runtime, 0x1FF338u, {owner, kDraw}) == 0)
            call(rdram, ctx, runtime, 0x1FF260u, {owner, kDraw, 0u, 0u});
        g.st32(obj + 0x8Cu, call(rdram, ctx, runtime, 0x216EA0u, {0u}));
        g.st32(obj + 0x88u, 0);
        g.st8(obj + 0x77u, 0);
        return retVoid(ctx);
    }
    if (id == g.ld32(obj + 0x54u))
    {
        const float time = g.ldf(obj + 0x88u), fadeOut = g.ldf(obj + 0x84u);
        ctx->f[0] = time;
        if (lt_s(time, fadeOut))
            g.stf(obj + 0x88u, fadeOut);
        return ret(ctx, id);
    }
    setReg(ctx, 6, kTick); // a2: the game sets it in a delay slot with the compare (callees see it)
    if (id == g.ld32(kTick))
    {
        const uint32_t data = g.ld32(msg + 4u);
        if (data == 0)
            return ret(ctx, id);
        const float before = g.ldf(obj + 0x88u), end = g.ldf(obj + 0x80u);
        const float time = add_s(before, g.ldf(data + 8u));
        g.stf(obj + 0x88u, time);
        if (lt_s(end, time))
        {
            ctx->f[0] = before;
            g.st8(obj + 0x77u, 0);
            call(rdram, ctx, runtime, 0x1FEC30u, {owner, kTick});
            call(rdram, ctx, runtime, 0x1FEC30u, {owner, kDraw});
            const uint32_t sound = g.ld32(obj + 0x4Cu), none = g.ld32(0x701A70u);
            if (sound == none)
                return ret(ctx, 0x700000u); // v0: the address half loaded for the null sound
            if (g.ld32(sound) == 0)
                return ret(ctx, 0);
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            return retVoid(ctx);
        }
        const float fadeOut = g.ldf(obj + 0x84u);
        float alpha;
        if (lt_s(fadeOut, time))
            alpha = add_s(mul_s(div_s(sub_s(time, fadeOut), sub_s(end, fadeOut)), -255.0f), 255.0f);
        else
        {
            const float fadeIn = g.ldf(obj + 0x7Cu);
            ctx->f[0] = fadeOut;
            if (lt_s(fadeIn, time))
            {
                g.st8(obj + 0x77u, 0xFF);
                return ret(ctx, 0xFF);
            }
            alpha = add_s(mul_s(div_s(sub_s(time, 0.0f), sub_s(fadeIn, 0.0f)), 255.0f), 0.0f);
        }
        ctx->f[0] = alpha;
        const int32_t a = cvtws(alpha);
        g.st8(obj + 0x77u, static_cast<uint8_t>(a));
        return ret(ctx, static_cast<uint32_t>(a));
    }
    if (id != g.ld32(kDraw))
        return ret(ctx, 0x700000u); // v0: the address half the game loaded for the compare
    if (g.ld32(obj + 0x5Cu) == 0)
        return ret(ctx, 0);
    if (const uint32_t busy = call(rdram, ctx, runtime, 0x1D7688u, {id}))
        return ret(ctx, busy);
    if (g.ld32(obj + 0x8Cu) == 0)
        return ret(ctx, 0);
    const uint32_t saved6 = frame.at(0x10u), saved8 = frame.at(0x14u);
    auto hook = [&](uint32_t slot, uint32_t a, uint32_t b) { call(rdram, ctx, runtime, g.ld32(kHooks + slot), {a, b}); };
    hook(0x14u, 6, saved6);
    hook(0x14u, 8, saved8);
    hook(0x10u, 6, 0);
    hook(0x10u, 8, 0);
    const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0u});
    ctx->f[12] = g.ldf(obj + 0x78u);
    call(rdram, ctx, runtime, 0x2173B0u, {current, g.ld32(obj + 0x5Cu), obj + 0x60u, obj + 0x74u, g.ld32(obj + 0x70u)});
    hook(0x10u, 6, saved6);
    hook(0x10u, 8, saved8);
    retVoid(ctx);
}
} // namespace fn_001b2df0

// ===== 0x1B30C8 StaticInit_1B30C8 (was 001b30c8_StaticInit_1B30C8.cpp) =====
// 0x1B30C8 StaticInit_1B30C8(init, priority): for priority 0xFFFF: init sets *0x6F8620 = 0x1FC9A8(0x69C220) and builds
// the table at 0x6F8628 (0x1FE1A8(table, 0x69C220, 0x1B3140, 0x90)); exit destroys it (0x1FD730(table, 2)).
#include "ps2x_decomp.h"
namespace fn_001b30c8 {
PS2X_DECOMP(0x1B30C8, StaticInit_1B30C8, ps2x_decomp::Calls)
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
        call(rdram, ctx, runtime, 0x1FD730u, {0x6F8628u, 2});
        retVoid(ctx);
        return;
    }
    g.st32(0x6F8620u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x69C220u}));
    call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8628u, 0x69C220u, 0x1B3140u, 0x90u});
    retVoid(ctx);
}
} // namespace fn_001b30c8

// ===== 0x1B3140 Create_1B3140 (was 001b3140_Create_1B3140.cpp) =====
// 0x1B3140 Create_1B3140(arg): factory: allocates 0x90 bytes (0x2023C0(0x90, 2)), builds the object in them
// (InitSprite_1B3188(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_001b3140 {
PS2X_DECOMP(0x1B3140, Create_1B3140, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0x90u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x90 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1B3188u, {}); // InitSprite_1B3188(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_001b3140

// ===== 0x1B3188 InitSprite_1B3188 (was 001b3188_InitSprite_1B3188.cpp) =====
// 0x1B3188 InitSprite_1B3188(obj): the base set-up 0x13C168(obj), vtables +0x3C = 0x69C1B8 and +0x34 = 0x69C1D8,
// the three vectors at +0x44 / +0x4C / +0x54 set up by 0x1FEF98, then a white colour (+0x74..+0x77 = 0xFF) and the
// words +0x5C..+0x70 and +0x78..+0x8C cleared. Returns obj.
#include "ps2x_decomp.h"
namespace fn_001b3188 {
PS2X_DECOMP(0x1B3188, InitSprite_1B3188, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3Cu, 0x69C1B8u);
    g.st32(obj + 0x34u, 0x69C1D8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44u});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4Cu});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x54u});
    g.st8(obj + 0x77u, 0xFF);
    for (uint32_t at = 0x5Cu; at <= 0x70u; at += 4u)
        g.st32(obj + at, 0);
    g.st8(obj + 0x74u, 0xFF);
    g.st8(obj + 0x75u, 0xFF);
    g.st8(obj + 0x76u, 0xFF);
    for (uint32_t at = 0x78u; at <= 0x8Cu; at += 4u)
        g.st32(obj + at, 0);
    setReg(ctx, 3, 0xFF);
    ret(ctx, obj);
}
} // namespace fn_001b3188

// ===== 0x1B3228 Destroy_1B3228 (was 001b3228_Destroy_1B3228.cpp) =====
// 0x1B3228 Destroy_1B3228(obj, flags): vtables 0x69C1B8 at +0x3C and 0x69C1D8 at +0x34. The owner part at +0x38
// releases the shared refs 0x6F8880 and 0x6F8918 when it holds them (ListHasItem / ReleaseRef) and its own refs
// +0x44, +0x4C, +0x54; those three are cleared (ClearRef) and destroyed (DeletingDtor_1FEFB0(ref, 2)) in reverse
// order. Then the base destructor Destroy_13C210(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001b3228 {
PS2X_DECOMP(0x1B3228, Destroy_1B3228, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), owner = obj + 0x38u;
    g.st32(obj + 0x3Cu, 0x69C1B8u);
    g.st32(obj + 0x34u, 0x69C1D8u);
    for (uint32_t shared : {0x6F8880u, 0x6F8918u})
        if (call(rdram, ctx, runtime, 0x1FF338u, {owner, shared}) != 0)
            call(rdram, ctx, runtime, 0x1FEC30u, {owner, shared});
    const uint32_t refs[3] = {obj + 0x44u, obj + 0x4Cu, obj + 0x54u};
    for (uint32_t ref : refs)
        call(rdram, ctx, runtime, 0x1FEC30u, {owner, ref});
    for (uint32_t ref : refs)
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    for (int i = 2; i >= 0; --i)
        call(rdram, ctx, runtime, 0x1FEFB0u, {refs[i], 2u});
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_001b3228

// ===== 0x1B3358 StaticInitCall_1B3358 (was 001b3358_StaticInitCall_1B3358.cpp) =====
// 0x1B3358 StaticInitCall_1B3358(): the module's static constructors: 0x1B30C8(1, 0xFFFF) (initialize, all priorities)
#include "ps2x_decomp.h"
namespace fn_001b3358 {
PS2X_DECOMP(0x1B3358, StaticInitCall_1B3358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B30C8, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001b3358

// ===== 0x1B3378 StaticDestroyCall_1B3378 (was 001b3378_StaticDestroyCall_1B3378.cpp) =====
// 0x1B3378 StaticDestroyCall_1B3378(): the module's static destructors: 0x1B30C8(0, 0xFFFF)
#include "ps2x_decomp.h"
namespace fn_001b3378 {
PS2X_DECOMP(0x1B3378, StaticDestroyCall_1B3378, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B30C8, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001b3378

// ===== 0x1B3398 LoadAll_1B3398 (was 001b3398_LoadAll_1B3398.cpp) =====
// 0x1B3398 LoadAll_1B3398(): the 13 words at 0x6F8630 = 0x1B44D0 of the 13 names at 0x3391F8.
#include "ps2x_decomp.h"
namespace fn_001b3398 {
PS2X_DECOMP(0x1B3398, LoadAll_1B3398, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 13; ++i)
        g.st32(0x6F8630u + i * 4u, call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x3391F8u + i * 4u)}));
    retVoid(ctx);
}
} // namespace fn_001b3398

// ===== 0x1B33F8 GetByKind_1B33F8 (was 001b33f8_GetByKind_1B33F8.cpp) =====
// 0x1B33F8 GetByKind_1B33F8(kind): the word at 0x6F8630 + k*4, where k is kind, or (when 0x1F37C0(kind) says so)
// kind 0..3 swapped to 2, 3, 0, 1.
#include "ps2x_decomp.h"
namespace fn_001b33f8 {
PS2X_DECOMP(0x1B33F8, GetByKind_1B33F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    int32_t k = static_cast<int32_t>(arg(ctx, 0));
    call(rdram, ctx, runtime, 0x1F37C0u, {static_cast<uint32_t>(k)});
    if (reg64(ctx, 2) != 0)
    {
        static const int32_t kSwap[] = {2, 3, 0, 1};
        if (k >= 0 && k <= 3)
            k = kSwap[k];
    }
    const uint32_t at = static_cast<uint32_t>(k) * 4u + 0x6F8630u;
    setReg(ctx, 3, at);
    ret(ctx, g.ld32(at));
}
} // namespace fn_001b33f8

// ===== 0x1B3490 RotateQuad_1B3490 (was 001b3490_RotateQuad_1B3490.cpp) =====
// 0x1B3490 RotateQuad_1B3490(points, squash, f12 angle, f13 cx, f14 cy): turns the four 0x40-byte points by angle
// (0x26C3A0 = cos, 0x26C590 = sin, called again for each part) about (cx, cy); a centre of 0 or less is taken from
// the points (x of points 0 and 2, y of points 0 and 1). With squash set the turned offset is also squeezed: x by
// 0.5626 when 0x1B22E8() says so, else (x - 114) * 0.7507, and y by 0.875.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b3490 {
PS2X_DECOMP(0x1B3490, RotateQuad_1B3490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t point = arg(ctx, 0);
    const uint32_t squash = arg(ctx, 1);
    const float angle = ctx->f[12];
    Frame f(ctx, 0xC0);
    const uint32_t dyAt = f.at(0), oneAt = f.at(4u);
    const float cx = FPU_C_OLT_S(0.0f, ctx->f[13]) ? ctx->f[13] : FPU_MUL_S(FPU_ADD_S(g.ldf(point), g.ldf(point + 0x80u)), 0.5f);
    const float cy = FPU_C_OLT_S(0.0f, ctx->f[14]) ? ctx->f[14] : FPU_MUL_S(FPU_ADD_S(g.ldf(point + 4u), g.ldf(point + 0x44u)), 0.5f);
    auto trig = [&](uint32_t fn)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, fn, {});
        return ctx->f[0];
    };
    for (uint32_t k = 0; k < 4; ++k, point += 0x40u)
    {
        const float dx = FPU_SUB_S(g.ldf(point), cx);
        g.stf(dyAt, FPU_SUB_S(g.ldf(point + 4u), cy));
        float x = FPU_MUL_S(dx, trig(0x26C3A0u));
        const float sin1 = trig(0x26C590u);
        x = FPU_ADD_S(x, FPU_MUL_S(g.ldf(dyAt), FPU_NEG_S(sin1)));
        float y = FPU_MUL_S(dx, trig(0x26C590u));
        const float cos2 = trig(0x26C3A0u);
        ctx->f[1] = FPU_MUL_S(g.ldf(dyAt), cos2);
        y = FPU_ADD_S(y, ctx->f[1]);
        g.stf(dyAt, y);
        if (squash != 0)
        {
            g.stf(oneAt, 1.0f);
            if (call(rdram, ctx, runtime, 0x1B22E8u, {}) != 0)
                x = FPU_MUL_S(x, asFloat(0x3F100901u));
            else
            {
                ctx->f[0] = 114.0f;
                x = FPU_MUL_S(FPU_SUB_S(x, 114.0f), asFloat(0x3F40300Cu));
            }
            g.stf(dyAt, FPU_MUL_S(g.ldf(dyAt), 0.875f));
            ctx->f[1] = FPU_MUL_S(g.ldf(oneAt), 0.875f);
            g.stf(oneAt, ctx->f[1]);
        }
        x = FPU_ADD_S(x, cx);
        ctx->f[0] = FPU_ADD_S(g.ldf(dyAt), cy);
        g.stf(point, x);
        g.stf(point + 4u, ctx->f[0]);
        g.stf(dyAt, ctx->f[0]);
    }
    retVoid(ctx); // v0 keeps the last callee's value
}
} // namespace fn_001b3490

// ===== 0x1B3680 DampFloats4_1B22E8 (was 001b3680_DampFloats4_1B22E8.cpp) =====
// 0x1B3680 DampFloats4_1B22E8(a, b, c, d): *a and *c scaled by 0.5626 (0x3F100901) when 0x1B22E8(a, b, c, d) is
// non-zero, else *a = (*a - 114.0) * 0.7507 (0x3F40300C) and *c *= 0.7507; then *b and *d *= 0.875.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b3680 {
PS2X_DECOMP(0x1B3680, DampFloats4_1B22E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    auto bitsf = [](uint32_t b) { float v; std::memcpy(&v, &b, 4); return v; };
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    call(rdram, ctx, runtime, 0x1B22E8u);
    if (reg64(ctx, 2) != 0)
    {
        const float k = bitsf(0x3F100901u);
        g.stf(a, FPU_MUL_S(g.ldf(a), k));
        const float z = FPU_MUL_S(g.ldf(c), k);
        ctx->f[1] = z;
        g.stf(c, z);
    }
    else
    {
        const float k = bitsf(0x3F40300Cu);
        const float x = FPU_MUL_S(FPU_SUB_S(g.ldf(a), 114.0f), k);
        ctx->f[1] = x;
        g.stf(a, x);
        g.stf(c, FPU_MUL_S(g.ldf(c), k));
    }
    const float y = FPU_MUL_S(g.ldf(b), 0.875f);
    ctx->f[0] = y;
    g.stf(b, y);
    const float w = FPU_MUL_S(g.ldf(d), 0.875f);
    ctx->f[1] = w;
    ctx->f[2] = 0.875f;
    g.stf(d, w);
    retVoid(ctx);
}
} // namespace fn_001b3680

// ===== 0x1B3748 DampFloats_1B22E8 (was 001b3748_DampFloats_1B22E8.cpp) =====
// 0x1B3748 DampFloats_1B22E8(a, b): *a *= (0x1B22E8(a, b) ? 0.5626 : 0.7507) (constants 0x3F100901 / 0x3F40300C),
// then *b *= 0.875.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b3748 {
PS2X_DECOMP(0x1B3748, DampFloats_1B22E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1B22E8u);
    const uint32_t k = reg64(ctx, 2) != 0 ? 0x3F100901u : 0x3F40300Cu;
    float kf;
    std::memcpy(&kf, &k, 4);
    g.stf(a, FPU_MUL_S(g.ldf(a), kf));
    const float y = FPU_MUL_S(g.ldf(b), 0.875f);
    ctx->f[0] = y;
    ctx->f[1] = 0.875f;
    g.stf(b, y);
    retVoid(ctx);
}
} // namespace fn_001b3748

// ===== 0x1B37C0 DampPair_1B22E8 (was 001b37c0_DampPair_1B22E8.cpp) =====
// 0x1B37C0 DampPair_1B22E8(pair): pair = two floats in one 64-bit register (kept on the stack). x = pair.lo *
// 0.5626 (0x3F100901) when 0x1B22E8(pair) is non-zero, else (pair.lo - 114.0) * 0.7507 (0x3F40300C); y = pair.hi *
// 0.875; returns {x, y} packed the same way. (0x40-byte frame: pair at +0, return address +0x30.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b37c0 {
PS2X_DECOMP(0x1B37C0, DampPair_1B22E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    g.st64(f.at(0x30), reg64(ctx, 31));
    g.st64(f.at(0), reg64(ctx, 4));
    call(rdram, ctx, runtime, 0x1B22E8u);
    float x = g.ldf(f.at(0));
    auto bitsf = [](uint32_t b) { float v; std::memcpy(&v, &b, 4); return v; };
    if (reg64(ctx, 2) != 0)
    {
        ctx->f[1] = bitsf(0x3F100901u);
        x = FPU_MUL_S(x, ctx->f[1]);
    }
    else
    {
        ctx->f[1] = 114.0f;
        ctx->f[2] = bitsf(0x3F40300Cu);
        x = FPU_MUL_S(FPU_SUB_S(x, ctx->f[1]), ctx->f[2]);
    }
    g.stf(f.at(0x10), x);
    ctx->f[1] = 0.875f;
    const float y = FPU_MUL_S(g.ldf(f.at(4)), 0.875f);
    ctx->f[0] = y;
    g.stf(f.at(0x14), y);
    uint8_t b[8];
    for (uint32_t i = 0; i < 8; ++i)
        b[i] = g.ld8(f.at(0x10) + i);
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(f.at(0x20) + i, b[i]);
    const uint64_t lo = g.ld32(f.at(0x20)), hi = g.ld32(f.at(0x24));
    setReg64(ctx, 2, (hi << 32) | lo);
    retVoid(ctx);
}
} // namespace fn_001b37c0

// ===== 0x1B3868 SetGlobal339230_1B3868 (was 001b3868_SetGlobal339230_1B3868.cpp) =====
// 0x1B3868 SetGlobal339230_1B3868(value): the word at 0x339230 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001b3868 {
PS2X_DECOMP(0x1B3868, SetGlobal339230_1B3868, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x339230u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001b3868

// ===== 0x1B3878 SetGlobal339234_1B3878 (was 001b3878_SetGlobal339234_1B3878.cpp) =====
// 0x1B3878 SetGlobal339234_1B3878(value): the word at 0x339234 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001b3878 {
PS2X_DECOMP(0x1B3878, SetGlobal339234_1B3878, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x339234u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001b3878

// ===== 0x1B3888 Global339230 (was 001b3888_Global339230.cpp) =====
// 0x1B3888 Global339230(): the word at 0x339230. (7 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"
namespace fn_001b3888 {
PS2X_DECOMP(0x1B3888, Global339230, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339230u));
}
} // namespace fn_001b3888

// ===== 0x1B3898 Global339234 (was 001b3898_Global339234.cpp) =====
// 0x1B3898 Global339234(): the word at 0x339234. (11 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"
namespace fn_001b3898 {
PS2X_DECOMP(0x1B3898, Global339234, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339234u));
}
} // namespace fn_001b3898

// ===== 0x1B38A8 SetSpriteQuad_1B38A8 (was 001b38a8_SetSpriteQuad_1B38A8.cpp) =====
// 0x1B38A8 SetSpriteQuad_1B38A8(quad, rgba, fit, f12 = x, f13 = y, f14 = w, f15 = h, f16 = z, f17 = q, f18 = u,
// f19 = v, [stack] du, [stack +8] dv): fills four 0x40-byte vertices (x, y, z at +0 / +4 / +8, u, v, q at +0x10 /
// +0x14 / +0x18, the colour bytes as floats at +0x20 .. +0x2C) for the corners (x, y), (x, y+h), (x+w, y),
// (x+w, y+h) with texture corners (u, v) .. (u+du, v+dv). With fit set it first maps the rectangle to the screen:
// 0x1B22E8 picks the wide scale (x and w times 0.5626) or the narrow one ((x - 114) and w times 0.7507), and y and h
// are times 0.875. Without a quad it only does that.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b38a8 {
PS2X_DECOMP(0x1B38A8, SetSpriteQuad_1B38A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t quad = arg(ctx, 0), rgba = arg(ctx, 1), fit = arg(ctx, 2);
    float x = ctx->f[12], w = ctx->f[14];
    const float z = ctx->f[16], q = ctx->f[17], u = ctx->f[18], v = ctx->f[19];
    Frame f(ctx, 0x90);
    {
        uint64_t q4[8];
        std::memcpy(q4, &ctx->r[16], 64);
        g.st64(f.at(0x50u), q4[0]);
        g.st64(f.at(0x58u), q4[1]);
        g.st64(f.at(0x40u), q4[2]);
        g.st64(f.at(0x48u), q4[3]);
        g.st64(f.at(0x30u), q4[4]);
        g.st64(f.at(0x38u), q4[5]);
        g.st64(f.at(0x20u), q4[6]);
        g.st64(f.at(0x28u), q4[7]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
        const uint32_t fs[6] = {0x60u, 0x68u, 0x70u, 0x78u, 0x80u, 0x88u}; // f20 .. f25
        for (uint32_t k = 0; k < 6; ++k)
            g.stf(f.at(fs[k]), ctx->f[20 + k]);
    }
    const uint32_t yAt = f.at(0x0u), hAt = f.at(0x4u);
    g.stf(yAt, ctx->f[13]);
    g.stf(hAt, ctx->f[15]);
    if (fit != 0)
    {
        if (call(rdram, ctx, runtime, 0x1B22E8u, {}) != 0)
        {
            const float wide = asFloat(0x3F100901u);
            w = FPU_MUL_S(w, wide);
            x = FPU_MUL_S(x, wide);
        }
        else
        {
            const float narrow = asFloat(0x3F40300Cu);
            x = FPU_SUB_S(x, 114.0f);
            w = FPU_MUL_S(w, narrow);
            x = FPU_MUL_S(x, narrow);
        }
        g.stf(yAt, FPU_MUL_S(g.ldf(yAt), 0.875f));
        ctx->f[0] = g.ldf(yAt);
        g.stf(hAt, FPU_MUL_S(g.ldf(hAt), 0.875f));
    }
    if (quad == 0)
    {
        retVoid(ctx); // v0 / f0 are what the scaling left
        return;
    }
    const float y = g.ldf(yAt);
    const float bottom = FPU_ADD_S(y, g.ldf(hAt)), vEnd = FPU_ADD_S(v, g.ldf(f.at(0x98u)));
    const float right = FPU_ADD_S(x, w), uEnd = FPU_ADD_S(u, g.ldf(f.at(0x90u)));
    auto vertex = [&](uint32_t at, float vx, float vy, float vu, float vv)
    {
        g.stf(at + 0x0u, vx);
        g.stf(at + 0x4u, vy);
        g.stf(at + 0x8u, z);
        g.stf(at + 0x18u, q);
        g.stf(at + 0x10u, vu);
        g.stf(at + 0x14u, vv);
        for (uint32_t c = 0; c < 4; ++c)
        {
            const uint8_t b = g.ld8(rgba + c);
            g.stf(at + 0x20u + c * 4u, static_cast<float>(b));
            ctx->f[0] = static_cast<float>(b);
            setReg(ctx, 2, b);
        }
    };
    vertex(quad + 0x00u, x, y, u, v);
    vertex(quad + 0x40u, x, bottom, u, vEnd);
    vertex(quad + 0x80u, right, y, uEnd, v);
    vertex(quad + 0xC0u, right, bottom, uEnd, vEnd);
    retVoid(ctx);
}
} // namespace fn_001b38a8

// ===== 0x1B3B80 PutQuad_1B3B80 (was 001b3b80_PutQuad_1B3B80.cpp) =====
// 0x1B3B80 PutQuad_1B3B80(verts, p0, p1, p3, p2, f12 z, f13 q, f14 u, f15 v, f16 du, f17 dv, colour): when verts is
// set writes four 0x40-byte vertices: x/y from the point, z at +8, q at +0x18, the texture corner (u or u + du, v or
// v + dv) at +0x10 / +0x14 and the four colour bytes as floats at +0x20..+0x2C. Corners: p0 (u, v), p1 (u, v + dv),
// p2 (u + du, v), p3 (u + du, v + dv).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b3b80 {
PS2X_DECOMP(0x1B3B80, PutQuad_1B3B80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t verts = arg(ctx, 0);
    const uint32_t corner[4] = {arg(ctx, 1), arg(ctx, 2), arg(ctx, 4), arg(ctx, 3)};
    const uint32_t colour = arg(ctx, 5);
    if (verts == 0)
    {
        retVoid(ctx);
        return;
    }
    const float z = ctx->f[12], q = ctx->f[13], u = ctx->f[14], v = ctx->f[15];
    const float v1 = FPU_ADD_S(v, ctx->f[17]);
    const float u1 = FPU_ADD_S(u, ctx->f[16]);
    const float us[4] = {u, u, u1, u1}, vs[4] = {v, v1, v, v1};
    for (uint32_t k = 0; k < 4; ++k, verts += 0x40u)
    {
        g.st32(verts, g.ld32(corner[k]));
        ctx->f[1] = g.ldf(corner[k] + 4u);
        g.stf(verts + 8u, z);
        g.stf(verts + 4u, ctx->f[1]);
        g.stf(verts + 0x18u, q);
        g.stf(verts + 0x10u, us[k]);
        g.stf(verts + 0x14u, vs[k]);
        for (uint32_t c = 0; c < 4; ++c)
        {
            const uint32_t byte = g.ld8(colour + c);
            setReg(ctx, 2, byte);
            ctx->f[0] = static_cast<float>(static_cast<int32_t>(byte));
            g.stf(verts + 0x20u + c * 4u, ctx->f[0]);
        }
    }
    ctx->f[2] = u1;
    ctx->f[3] = v1;
    setReg(ctx, 4, verts - 0x40u);
    retVoid(ctx);
}
} // namespace fn_001b3b80

// ===== 0x1B3D68 RotatePoints4_26C3A0 (was 001b3d68_RotatePoints4_26C3A0.cpp) =====
// 0x1B3D68 RotatePoints4_26C3A0(points, angle f12, scale f13): rotates the 4 points {x, y} (0x40 bytes apart) about
// their centre by angle (cos 0x26C3A0, sin 0x26C590, called cos, sin, sin, cos for each point) and scales by scale,
// with y squashed by k = 0.857 (0.642857 when (0x33830C)+0x198 is set) while rotating: x' = (dx cos - k dy sin) * s +
// cx, y' = (dx sin + k dy cos) * s / k + cy.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b3d68 {
PS2X_DECOMP(0x1B3D68, RotatePoints4_26C3A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pts = arg(ctx, 0);
    const float angle = ctx->f[12], scale = ctx->f[13];
    float sx = 0.0f, sy = 0.0f;
    for (uint32_t k = 0; k < 4; ++k)
    {
        sx = FPU_ADD_S(sx, g.ldf(pts + k * 0x40u));
        sy = FPU_ADD_S(sy, g.ldf(pts + k * 0x40u + 4u));
    }
    const float cy = FPU_MUL_S(sy, 0.25f), cx = FPU_MUL_S(sx, 0.25f);
    const float k = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? asFloat(0x3F24924Au) : asFloat(0x3F5B6DB7u);
    const float invK = FPU_DIV_S(1.0f, k);
    auto fn = [&](uint32_t addr) {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, addr);
        return ctx->f[0];
    };
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t p = pts + i * 0x40u;
        const float dx = FPU_SUB_S(g.ldf(p), cx);
        const float y = g.ldf(p + 4u);
        const float c1 = fn(0x26C3A0u);
        const float dy = FPU_SUB_S(y, cy);
        const float s1 = fn(0x26C590u);
        const float kdy = FPU_MUL_S(dy, k);
        float nx = FPU_ADD_S(FPU_MUL_S(dx, c1), FPU_MUL_S(kdy, FPU_NEG_S(s1)));
        nx = FPU_MUL_S(nx, scale);
        const float s2 = fn(0x26C590u);
        float ny = FPU_MUL_S(dx, s2);
        const float c2 = fn(0x26C3A0u);
        nx = FPU_ADD_S(nx, cx);
        ctx->f[0] = FPU_MUL_S(kdy, c2);
        g.stf(p, nx);
        ny = FPU_ADD_S(ny, ctx->f[0]);
        ny = FPU_ADD_S(FPU_MUL_S(FPU_MUL_S(ny, scale), invK), cy);
        g.stf(p + 4u, ny);
    }
    retVoid(ctx);
}
} // namespace fn_001b3d68

// ===== 0x1B3EE0 ScaleScreenPoints4 (was 001b3ee0_ScaleScreenPoints4.cpp) =====
// 0x1B3EE0 ScaleScreenPoints4(points): nothing for a null pointer (whole register); else for 4 points {x, y} 0x40
// bytes apart: x = 0x1B22E8() ? x * 512 / 910 : (x - 114) * 512 / 682, y = y * 448 / 512 (both read before the
// call). 0x1B22E8 gets whatever is left in a0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b3ee0 {
PS2X_DECOMP(0x1B3EE0, ScaleScreenPoints4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p64 = reg64(ctx, 4);
    if (p64 == 0)
        return retVoid(ctx);
    uint32_t p = static_cast<uint32_t>(p64);
    for (uint32_t k = 0; k < 4; ++k, p += 0x40u)
    {
        const float x = g.ldf(p), y = g.ldf(p + 4u);
        call(rdram, ctx, runtime, 0x1B22E8u);
        float nx;
        if (reg64(ctx, 2) != 0)
            nx = FPU_DIV_S(FPU_MUL_S(x, 512.0f), 910.0f);
        else
            nx = FPU_DIV_S(FPU_MUL_S(FPU_SUB_S(x, 114.0f), 512.0f), 682.0f);
        const float y448 = FPU_MUL_S(y, 448.0f);
        g.stf(p, nx);
        const float ny = FPU_MUL_S(y448, 1.0f / 512.0f);
        ctx->f[0] = y448;
        g.stf(p + 4u, ny);
    }
    ret(ctx, 0);
}
} // namespace fn_001b3ee0

// ===== 0x1B3FE0 CallHook730FF8_4 (was 001b3fe0_CallHook730FF8_4.cpp) =====
// 0x1B3FE0 CallHook730FF8_4(a, b): when a is not 0, calls the function pointer at 0x730FF8 with (4, a, b).
#include "ps2x_decomp.h"
namespace fn_001b3fe0 {
PS2X_DECOMP(0x1B3FE0, CallHook730FF8_4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 6, reg64(ctx, 5));
    if (reg64(ctx, 4) != 0)
    {
        const uint32_t fn = g.ld32(0x730FF8u);
        setReg64(ctx, 5, reg64(ctx, 4));
        setReg(ctx, 2, fn);
        setReg(ctx, 4, 4);
        call(rdram, ctx, runtime, fn);
    }
    retVoid(ctx);
}
} // namespace fn_001b3fe0

// ===== 0x1B4010 Submit_1B4010 (was 001b4010_Submit_1B4010.cpp) =====
// 0x1B4010 Submit_1B4010(p): with p, sets bits 0x3300 of p+0x50 (clearing 0xFF00) and calls *0x730FE8(1, p[0]);
// without, *0x730FE8(1, 0).
#include "ps2x_decomp.h"
namespace fn_001b4010 {
PS2X_DECOMP(0x1B4010, Submit_1B4010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    setReg(ctx, 7, p);
    if (reg64(ctx, 4) != 0)
    {
        g.st32(p + 0x50u, (g.ld32(p + 0x50u) & 0xFFFF00FFu) | 0x3300u);
        setReg(ctx, 6, 0x730000u);
        call(rdram, ctx, runtime, g.ld32(0x730FE8u), {1, g.ld32(p)});
    }
    else
    {
        setReg(ctx, 3, 0x730000u);
        call(rdram, ctx, runtime, g.ld32(0x730FE8u), {1, 0});
    }
    retVoid(ctx);
}
} // namespace fn_001b4010

// ===== 0x1B4078 StepClampLerp (was 001b4078_StepClampLerp.cpp) =====
// 0x1B4078 StepClampLerp(t, out, step f12, max f13, scale f14, from f15, to f16): *t += step; if max <= *t then
// *t = max and returns 0, else 1; then *out = from + (to - from) * *t * scale.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b4078 {
PS2X_DECOMP(0x1B4078, StepClampLerp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0);
    const float v = FPU_ADD_S(g.ldf(t), ctx->f[12]);
    g.stf(t, v);
    uint32_t r = 1;
    if (FPU_C_OLE_S(ctx->f[13], v))
    {
        g.stf(t, ctx->f[13]);
        r = 0;
    }
    const float d = FPU_SUB_S(ctx->f[16], ctx->f[15]);
    const float cur = g.ldf(t);
    ctx->f[1] = cur;
    const float o = FPU_ADD_S(ctx->f[15], FPU_MUL_S(FPU_MUL_S(d, cur), ctx->f[14]));
    g.stf(arg(ctx, 1), o);
    ctx->f[0] = o;
    ret(ctx, r);
}
} // namespace fn_001b4078

// ===== 0x1B40B8 Ease_1B40B8 (was 001b40b8_Ease_1B40B8.cpp) =====
// 0x1B40B8 Ease_1B40B8(t, out, dt f12, length f13, from f14, to f15): *t += dt, held at length (then the result is
// 0, else 1); with u = *t / length and s = 3u^2 - 2u^3 (u^2 and u^3 by 0x26CFB0), *out = (1 - s) * from + s * to.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b40b8 {
PS2X_DECOMP(0x1B40B8, Ease_1B40B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0), out = arg(ctx, 1);
    const float length = ctx->f[13], from = ctx->f[14], to = ctx->f[15];
    const float now = FPU_ADD_S(g.ldf(t), ctx->f[12]);
    ctx->f[0] = now;
    g.stf(t, now);
    uint32_t running = 1;
    if (FPU_C_OLT_S(length, now))
    {
        g.stf(t, length);
        running = 0;
    }
    ctx->f[0] = g.ldf(t);
    const float u = FPU_DIV_S(g.ldf(t), length);
    ctx->f[12] = u;
    ctx->f[13] = 2.0f;
    call(rdram, ctx, runtime, 0x26CFB0u, {});
    const float sq = ctx->f[0];
    ctx->f[12] = u;
    ctx->f[13] = 3.0f;
    call(rdram, ctx, runtime, 0x26CFB0u, {});
    const float cube = ctx->f[0];
    const float s = FPU_SUB_S(FPU_MUL_S(sq, 3.0f), FPU_ADD_S(cube, cube));
    ctx->f[0] = FPU_MUL_S(s, to);
    ctx->f[1] = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(1.0f, s), from), ctx->f[0]);
    g.stf(out, ctx->f[1]);
    ret(ctx, running);
}
} // namespace fn_001b40b8

// ===== 0x1B4198 FadeColor_1B4198 (was 001b4198_FadeColor_1B4198.cpp) =====
// 0x1B4198 FadeColor_1B4198(t, from, to, out, f12 = step, f13 = end, f14 = scale): *t += step, stopping at end (then
// it returns 0, otherwise 1); each byte of the colour out = from + (int)((to - from) * *t * scale).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b4198 {
PS2X_DECOMP(0x1B4198, FadeColor_1B4198, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), out = arg(ctx, 3);
    const float end = ctx->f[13], scale = ctx->f[14];
    const float now = FPU_ADD_S(g.ldf(t), ctx->f[12]);
    g.stf(t, now);
    uint32_t running = 1;
    if (FPU_C_OLE_S(end, now))
    {
        g.stf(t, end);
        running = 0;
    }
    int32_t step = 0;
    for (uint32_t c = 0; c < 4; ++c)
    {
        const uint32_t a = (from >> (c * 8u)) & 0xFFu, b = (to >> (c * 8u)) & 0xFFu;
        const float d = static_cast<float>(static_cast<int32_t>(b - a));
        step = cvtWS(FPU_MUL_S(FPU_MUL_S(d, g.ldf(t)), scale));
        g.st8(out + c, static_cast<uint8_t>(a + static_cast<uint32_t>(step)));
    }
    ctx->f[0] = asFloat(static_cast<uint32_t>(step));
    setReg(ctx, 3, static_cast<uint32_t>(step));
    ret(ctx, running);
}
} // namespace fn_001b4198

// ===== 0x1B42C0 Load_1B42C0 (was 001b42c0_Load_1B42C0.cpp) =====
// 0x1B42C0 Load_1B42C0(_, name): e = 0x203EA8(0x204530(), name); without it 0. Otherwise the pair {e+0x18, e+0x1C}
// opens s = 0x24DAB8(3, 1, pair), d = 0x206A58(s), r = 0x2286C0(d+4, d+8, d+0xC, 0x504), then 0x2287C8(r, 0, 1),
// 0x228198(r, d), 0x2282C0(r), 0x24D9A8(s, 0), 0x226E58(d). Returns r.
#include "ps2x_decomp.h"
namespace fn_001b42c0 {
PS2X_DECOMP(0x1B42C0, Load_1B42C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    Frame f(ctx, 0x50);
    uint64_t q[6];
    std::memcpy(q, &ctx->r[16], 48);
    g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x24DAB8 sees next to the pair
    g.st64(f.at(0x48u), q[1]);
    g.st64(f.at(0x30u), q[2]);
    g.st64(f.at(0x38u), q[3]);
    g.st64(f.at(0x20u), q[4]);
    g.st64(f.at(0x28u), q[5]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t set = call(rdram, ctx, runtime, 0x204530u, {});
    const uint32_t e = call(rdram, ctx, runtime, 0x203EA8u, {set, name});
    setReg(ctx, 6, f.at(0));
    if (e == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 3, g.ld32(e + 0x1Cu));
    g.st32(f.at(4u), g.ld32(e + 0x1Cu));
    g.st32(f.at(0), g.ld32(e + 0x18u));
    const uint32_t s = call(rdram, ctx, runtime, 0x24DAB8u, {3, 1, f.at(0)});
    const uint32_t d = call(rdram, ctx, runtime, 0x206A58u, {s});
    const uint32_t r = call(rdram, ctx, runtime, 0x2286C0u, {g.ld32(d + 4u), g.ld32(d + 8u), g.ld32(d + 0xCu), 0x504u});
    call(rdram, ctx, runtime, 0x2287C8u, {r, 0, 1});
    call(rdram, ctx, runtime, 0x228198u, {r, d});
    call(rdram, ctx, runtime, 0x2282C0u, {r});
    call(rdram, ctx, runtime, 0x24D9A8u, {s, 0});
    call(rdram, ctx, runtime, 0x226E58u, {d});
    ret(ctx, r);
}
} // namespace fn_001b42c0

// ===== 0x1B4390 LoadModel_1B4390 (was 001b4390_LoadModel_1B4390.cpp) =====
// 0x1B4390 LoadModel_1B4390(pack, name): finds the file 0x205110(pack, 0, name); when there is one its data
// 0x206A58(file) becomes a model 0x2286C0(data+4, data+8, 0x20, 0x504) that is set up (0x2287C8(model, 0, 1),
// 0x228198(model, data), 0x2282C0(model)); the file is closed (0x24D9A8(file, 0)) and the data freed (0x226E58).
// Returns the model, or 0.
#include "ps2x_decomp.h"
namespace fn_001b4390 {
PS2X_DECOMP(0x1B4390, LoadModel_1B4390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pack = arg(ctx, 0), name = arg(ctx, 1);
    const uint32_t file = call(rdram, ctx, runtime, 0x205110u, {pack, 0, name});
    if (file == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t data = call(rdram, ctx, runtime, 0x206A58u, {file});
    const uint32_t model = call(rdram, ctx, runtime, 0x2286C0u, {g.ld32(data + 4u), g.ld32(data + 8u), 0x20u, 0x504u});
    call(rdram, ctx, runtime, 0x2287C8u, {model, 0, 1});
    call(rdram, ctx, runtime, 0x228198u, {model, data});
    call(rdram, ctx, runtime, 0x2282C0u, {model});
    call(rdram, ctx, runtime, 0x24D9A8u, {file, 0});
    call(rdram, ctx, runtime, 0x226E58u, {data});
    ret(ctx, model);
}
} // namespace fn_001b4390

// ===== 0x1B4438 MatchTextureName_1B4438 (was 001b4438_MatchTextureName_1B4438.cpp) =====
// 0x1B4438 MatchTextureName_1B4438(texture, search): a texture dictionary callback; search = {+0 found, +4 the
// name}. When the texture's name (+0x10) is the wanted one (strcasecmp) it stores the texture in search+0 and
// returns 0 (stop); otherwise it returns the texture (go on).
#include "ps2x_decomp.h"
namespace fn_001b4438 {
PS2X_DECOMP(0x1B4438, MatchTextureName_1B4438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t textureReg = reg64(ctx, 4), searchReg = reg64(ctx, 5);
    const uint32_t texture = arg(ctx, 0), search = arg(ctx, 1);
    setReg64(ctx, 16, textureReg);
    setReg64(ctx, 17, searchReg);
    setReg(ctx, 4, texture + 0x10u);
    setReg(ctx, 5, search + 4u);
    call(rdram, ctx, runtime, 0x317258u, {}); // strcasecmp(texture+0x10, search+4)
    const bool same = reg64(ctx, 2) == 0;
    setReg64(ctx, 2, textureReg);
    if (same)
    {
        g.st32(search, texture);
        setReg(ctx, 2, 0u);
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001b4438

// ===== 0x1B4480 FindTexture_1B4480 (was 001b4480_FindTexture_1B4480.cpp) =====
// 0x1B4480 FindTexture_1B4480(dict, search): runs MatchTextureName_1B4438 over the dictionary's textures
// (RwTexDictionaryForAllTextures(dict, 0x1B4438, search)); returns dict when nothing was found (search+0 still 0),
// else 0.
#include "ps2x_decomp.h"
namespace fn_001b4480 {
PS2X_DECOMP(0x1B4480, FindTexture_1B4480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t dictReg = reg64(ctx, 4), searchReg = reg64(ctx, 5);
    const uint32_t search = arg(ctx, 1);
    setReg64(ctx, 16, searchReg);
    setReg64(ctx, 17, dictReg);
    setReg64(ctx, 6, searchReg);
    setReg(ctx, 5, 0x1B4438u);
    call(rdram, ctx, runtime, 0x22AC58u, {}); // RwTexDictionaryForAllTextures(dict, MatchTextureName_1B4438, search)
    const uint32_t found = g.ld32(search);
    setReg(ctx, 3, found);
    setReg64(ctx, 2, found == 0 ? dictReg : 0u);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001b4480

// ===== 0x1B44D0 FindResource_1B44D0 (was 001b44d0_FindResource_1B44D0.cpp) =====
// 0x1B44D0 FindResource_1B44D0(name): the result word at 0x6F8668 starts at 0; for a non-empty name, it is copied
// (at most 32 bytes, 0x206E68) to 0x6F866C, cut at its last '.' (0x317420), and 0x22ACC8(0x1B4480, 0x6F8668) looks it
// up. Returns the result word.
#include "ps2x_decomp.h"
namespace fn_001b44d0 {
PS2X_DECOMP(0x1B44D0, FindResource_1B44D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kOut = 0x6F8668u;
    const uint32_t name = arg(ctx, 0);
    g.st32(kOut, 0);
    if (static_cast<int8_t>(g.ld8(name)) != 0)
    {
        call(rdram, ctx, runtime, 0x206E68u, {kOut + 4u, name, 0x20u});
        call(rdram, ctx, runtime, 0x317420u, {kOut + 4u, 0x2Eu});
        if (reg64(ctx, 2) != 0)
            g.st8(reg(ctx, 2), 0);
        call(rdram, ctx, runtime, 0x22ACC8u, {0x1B4480u, kOut});
    }
    ret(ctx, g.ld32(kOut));
}
} // namespace fn_001b44d0

// ===== 0x1B4548 CreateCameraView_1B4548 (was 001b4548_CreateCameraView_1B4548.cpp) =====
// 0x1B4548 CreateCameraView_1B4548(view, a, b, f12 fov): +0x1C = a, +0x18 = b, clears the vectors +0x20 / +0x2C
// (0x3124F4) and builds a box of +-100 (0x25C808) at +0, a light (0x257830(0x80)) at +4, a camera (0x225270) at
// +8 that takes the player's (0x1D8030()->+0xC) +0x60 / +0x64 and two frames (0x226248) at +0xC / +0x10. The frames
// are linked and placed (0x226810, 0x22B5A8, 0x226760 at a zero position, 0x2265D0), the light gets 50 (0x2570E8)
// and the camera 0.1 / 250 (0x224EF0, 0x224F30) and a view window of {t / 2, t / 2 / 1.7647} with t =
// 0x26C680(fov in radians) (0x225158). Both go into the box (0x25E7F8, 0x25E440). +0x38 = fov.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b4548 {
PS2X_DECOMP(0x1B4548, CreateCameraView_1B4548, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float fov = ctx->f[12];
    Frame f(ctx, 0x80);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x60u), q[0]); g.st64(f.at(0x68u), q[1]); // s0
        g.st64(f.at(0x50u), q[2]); g.st64(f.at(0x58u), q[3]); // s1
        g.st64(f.at(0x40u), reg64(ctx, 31));
    }
    g.st32(view + 0x18u, b);
    g.st32(view + 0x1Cu, a);
    call(rdram, ctx, runtime, 0x3124F4u, {view + 0x20u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {view + 0x2Cu, 0, 0xCu});
    const float box[6] = {100.0f, 100.0f, 100.0f, -100.0f, -100.0f, -100.0f};
    for (uint32_t k = 0; k < 6; ++k)
        g.stf(f.at(k * 4u), box[k]);
    ctx->f[0] = -100.0f;
    ctx->f[1] = 100.0f;
    g.st32(view, call(rdram, ctx, runtime, 0x25C808u, {f.at(0)}));
    g.st32(view + 4u, call(rdram, ctx, runtime, 0x257830u, {0x80u}));
    g.st32(view + 8u, call(rdram, ctx, runtime, 0x225270u, {}));
    g.st32(view + 0xCu, call(rdram, ctx, runtime, 0x226248u, {}));
    g.st32(view + 0x10u, call(rdram, ctx, runtime, 0x226248u, {}));
    const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0xCu);
    g.st32(g.ld32(view + 8u) + 0x60u, g.ld32(player + 0x60u));
    g.st32(g.ld32(view + 8u) + 0x64u, g.ld32(player + 0x64u));
    setReg(ctx, 5, player);
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0xCu)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(view + 8u), g.ld32(view + 0xCu)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x10u)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(view + 4u), g.ld32(view + 0x10u)});
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x20u), 0, 0xCu});
    call(rdram, ctx, runtime, 0x226760u, {g.ld32(view + 0x10u), f.at(0x20u), 0});
    ctx->f[12] = 50.0f;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(view + 4u)});
    call(rdram, ctx, runtime, 0x2265D0u, {g.ld32(view + 0xCu), g.ld32(view + 0x10u)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x10u)});
    ctx->f[12] = asFloat(0x3DCCCCCDu);
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(view + 8u)});
    ctx->f[12] = 250.0f;
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(view + 8u)});
    g.stf(view + 0x38u, fov);
    ctx->f[12] = FPU_MUL_S(fov, asFloat(0x3C8EFA35u)); // degrees to radians
    call(rdram, ctx, runtime, 0x26C680u, {});
    const float half = FPU_MUL_S(ctx->f[0], 0.5f);
    ctx->f[2] = 0.5f;
    ctx->f[0] = half;
    ctx->f[1] = FPU_DIV_S(half, asFloat(0x3FE1E1E2u));
    g.stf(f.at(0x30u), half);
    g.stf(f.at(0x34u), ctx->f[1]);
    call(rdram, ctx, runtime, 0x225158u, {g.ld32(view + 8u), f.at(0x30u)});
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(view), g.ld32(view + 4u)});
    (static_cast<void>(call(rdram, ctx, runtime, 0x25E440u, {g.ld32(view), g.ld32(view + 8u)})), retVoid(ctx));
}
} // namespace fn_001b4548

// ===== 0x1B4718 DrawModelView_1B4718 (was 001b4718_DrawModelView_1B4718.cpp) =====
// 0x1B4718 DrawModelView(view, model, clearAll, scale f12, fade f13): renders a model into a view's camera. With a
// model: the camera frame (+0xC) copies the model frame's matrix (CopyMatrixFast 0x24B9F0) and is reset to the
// identity (flags | 0x20003); without a light (+0x18) the colour at 0x69C3E0 is applied (SetRangeAllSame 0x257128 on
// +4). The camera (+8) is cleared (RwCameraClear with 0x69C398, 7 when clearAll else 2) and begun; the clump (+0x14)
// is made once (CallIfField64_18C978, WorldAddClump25E578 into the world +0). With a light the clump's frame copies
// the model matrix and turns by +0x30 * 3 (axis 0x69C3B0), +0x34 * 20 (0x69C3C0) and +0x30 * 1.5 (0x69C3D0), moves up
// by +0x2C * 0.006, and, with +0x1C, by its +0x48 / 3 and turns back by 3; a non-zero scale scales it. The world is
// rendered (ForCurrentCamera25B950) and, with fade below 1, a full-screen quad of alpha ~(fade * 255) is drawn over it
// (device states 1/0, 0xC/1, 0xA/5, 0xB/6; SetSpriteQuad_1B38A8, CallHook730FF8_4). The camera update ends.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b4718 {
PS2X_DECOMP(0x1B4718, DrawModelView, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), model = arg(ctx, 1), clearAll = arg(ctx, 2);
    const Frame frame(ctx, 0x1A0);
    const int saves[6][2] = {{18, 0x160}, {19, 0x150}, {20, 0x140}, {16, 0x180}, {17, 0x170}, {31, 0x130}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x198u), ctx->f[21]);
    g.stf(frame.at(0x190u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[21] = g.ldf(frame.at(0x198u));
        ctx->f[20] = g.ldf(frame.at(0x190u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto with3 = [&](uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        setReg(ctx, 6, a2);
        return callAt(fn);
    };
    const auto rotate = [&](uint32_t matrix, uint32_t axis, float angle, uint32_t mode) {
        ctx->f[12] = angle;
        with3(0x24B8C8u, matrix, axis, mode); // MatrixRotate24B8C8
    };
    setReg(ctx, 18, model);
    setReg(ctx, 19, clearAll);
    setReg(ctx, 20, view);
    ctx->f[21] = ctx->f[13];
    ctx->f[20] = ctx->f[12];
    if (model == 0)
        return finish();

    const uint32_t camFrame = g.ld32(view + 0xCu), m = camFrame + 0x10u;
    setReg(ctx, 17, camFrame);
    setReg(ctx, 16, m);
    setReg(ctx, 4, m);
    setReg(ctx, 5, g.ld32(model + 0x40u) + 0x10u);
    callAt(0x24B9F0u); // CopyMatrixFast
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    setReg(ctx, 3, 0x20003u);
    for (uint32_t off : {0x28u, 0x14u, 0u})
        g.stf(m + off, 1.0f);
    for (uint32_t off : {0x30u, 0x10u, 8u, 4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + off, 0.0f);
    const uint32_t flags = g.ld32(m + 0xCu) | 0x20003u;
    setReg(ctx, 2, flags);
    g.st32(m + 0xCu, flags);
    const uint32_t local = frame.at(0x10u);
    setReg(ctx, 2, 0x6A0000u);
    if (g.ld32(view + 0x18u) == 0)
    {
        setReg(ctx, 3, 0x69C3E0u);
        for (uint32_t k = 0; k < 4u; ++k)
            g.stf(local + 4u * k, g.ldf(0x69C3E0u + 4u * k));
        setReg(ctx, 4, g.ld32(view + 4u));
        setReg(ctx, 5, local);
        callAt(0x257128u); // SetRangeAllSame
    }
    setReg(ctx, 4, g.ld32(view + 0xCu));
    callAt(0x2264B8u); // LinkIntoList731084
    with3(0x225070u, g.ld32(view + 8u), 0x69C398u, clearAll != 0 ? 7u : 2u); // RwCameraClear
    setReg(ctx, 4, g.ld32(view + 8u));
    callAt(0x224E88u); // RwCameraBeginUpdate
    setReg(ctx, 3, g.ld32(view + 0x14u));
    if (g.ld32(view + 0x14u) == 0)
    {
        setReg(ctx, 4, model);
        const uint32_t clump = callAt(0x18C978u); // CallIfField64_18C978
        g.st32(view + 0x14u, clump);
        setReg(ctx, 4, g.ld32(view));
        setReg(ctx, 5, clump);
        callAt(0x25E578u); // WorldAddClump25E578
    }
    setReg(ctx, 2, 0x6A0000u);
    if (g.ld32(view + 0x18u) != 0)
    {
        const uint32_t source = g.ld32(model + 0x40u);
        const uint32_t clumpFrame = g.ld32(g.ld32(view + 0x14u) + 4u);
        setReg(ctx, 3, g.ld32(view + 0x14u));
        setReg(ctx, 19, 0x69C3B0u);
        setReg(ctx, 18, clumpFrame);
        uint64_t last[4] = {};
        for (uint32_t k = 0; k < 0x40u; k += 0x20u)
            for (uint32_t w = 0; w < 4u; ++w)
            {
                last[w] = g.ldu64(source + 0x10u + k + 8u * w);
                g.stu64(clumpFrame + 0x10u + k + 8u * w, last[w]);
            }
        setReg64(ctx, 2, last[0]);
        setReg64(ctx, 3, last[1]);
        setReg64(ctx, 7, last[2]);
        setReg64(ctx, 8, last[3]);
        const uint32_t cm = clumpFrame + 0x10u;
        setReg(ctx, 16, cm);
        ctx->f[0] = 3.0f;
        rotate(cm, 0x69C3B0u, mul_s(g.ldf(view + 0x30u), 3.0f), 1u);
        ctx->f[0] = g.ldf(view + 0x34u);
        rotate(cm, 0x69C3C0u, mul_s(ctx->f[0], 20.0f), 1u);
        ctx->f[0] = g.ldf(view + 0x30u);
        rotate(cm, 0x69C3D0u, mul_s(ctx->f[0], 1.5f), 1u);
        const uint32_t move = frame.at(0x20u);
        setReg(ctx, 17, move);
        with3(0x3124F4u, move, 0u, 0xCu); // memset(move, 0, 12)
        ctx->f[1] = 0.006f;
        ctx->f[0] = mul_s(g.ldf(view + 0x2Cu), 0.006f);
        g.stf(move + 4u, ctx->f[0]);
        const uint64_t xy = g.ldu64(move);
        const uint32_t z = g.ld32(move + 8u);
        setReg64(ctx, 2, xy);
        setReg(ctx, 3, z);
        g.stu64(local, xy);
        g.st32(local + 8u, z);
        with3(0x24BCD0u, cm, local, 2u); // MatrixTranslate24BCD0
        setReg(ctx, 3, g.ld32(view + 0x1Cu));
        setReg(ctx, 4, move);
        if (g.ld32(view + 0x1Cu) != 0)
        {
            with3(0x3124F4u, move, 0u, 0xCu);
            ctx->f[1] = 0.33333f;
            ctx->f[0] = mul_s(g.ldf(clumpFrame + 0x48u), ctx->f[1]);
            g.stf(move + 8u, ctx->f[0]);
            with3(0x24BCD0u, cm, move, 2u);
            rotate(cm, 0x69C3B0u, -3.0f, 2u);
        }
        ctx->f[0] = 0.0f;
        setReg(ctx, 4, move);
        if (!eq_s(ctx->f[20], 0.0f))
        {
            with3(0x3124F4u, move, 0u, 0xCu);
            g.stf(move + 8u, ctx->f[20]);
            g.stf(move, ctx->f[20]);
            g.stf(move + 4u, ctx->f[20]);
            with3(0x24BA90u, cm, move, 1u); // MatrixScale24BA90
        }
        setReg(ctx, 4, clumpFrame);
        callAt(0x2264B8u); // LinkIntoList731084
    }
    ctx->f[20] = 1.0f;
    setReg(ctx, 4, g.ld32(view));
    callAt(0x25C6F0u); // ForCurrentCamera25B950
    setReg(ctx, 17, 0x730000u);
    if (lt_s(ctx->f[21], 1.0f))
    {
        setReg(ctx, 17, 0x730FD8u);
        const uint32_t states[4][2] = {{1u, 0u}, {0xCu, 1u}, {0xAu, 5u}, {0xBu, 6u}};
        for (const auto &st : states)
        {
            setReg(ctx, 2, g.ld32(0x730FE8u));
            setReg(ctx, 4, st[0]);
            setReg(ctx, 5, st[1]);
            callAt(g.ld32(0x730FE8u));
        }
        const uint32_t colour = frame.at(0x10u);
        setReg(ctx, 18, colour);
        ctx->f[0] = mul_s(ctx->f[21], 255.0f);
        const int32_t alpha = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &alpha, 4);
        setReg(ctx, 16, static_cast<uint32_t>(alpha));
        with3(0x3124F4u, colour, 0u, 4u); // memset(colour, 0, 4)
        ctx->f[16] = g.ldf(0x730FE0u);
        const uint32_t quad = frame.at(0x30u);
        setReg(ctx, 19, quad);
        setReg64(ctx, 16, ~reg64(ctx, 16));
        g.st8(colour + 3u, static_cast<uint8_t>(reg64(ctx, 16)));
        ctx->f[12] = 0.0f;
        ctx->f[14] = 512.0f;
        const uint32_t camera = g.ld32(view + 8u);
        setReg(ctx, 2, camera);
        ctx->f[15] = 448.0f;
        ctx->f[13] = 0.0f;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(frame.at(0u), ctx->f[20]);
        ctx->f[17] = div_s(ctx->f[20], g.ldf(camera + 0x80u));
        g.stf(frame.at(8u), ctx->f[20]);
        with3(0x1B38A8u, quad, colour, 0u); // SetSpriteQuad_1B38A8
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4
    }
    setReg(ctx, 4, g.ld32(view + 8u));
    callAt(0x224E68u); // RwCameraEndUpdate
    finish();
}
} // namespace fn_001b4718
