// Hand-written game functions 0x1515A8 to 0x154C38 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1515A8 FindFreeSlotD8
//   0x1515D8 StaticConstructors_1515D8
//   0x1515F8 RunSteps_1515F8
//   0x151838 HandleMessage_151838
//   0x151940 DrawSelector_151940
//   0x151B50 Destruct_151B50
//   0x151C28 CheckState_151C28
//   0x151CF8 RunState_151CF8
//   0x151D88 RunState_151D88
//   0x151E28 RefreshTable338558
//   0x151EC0 CycleSelection_151EC0
//   0x151F50 Call1F31D0_151F50
//   0x151F70 ClearFieldC_Ret1
//   0x151F80 StepParityC
//   0x151FE0 ApplyTags_151FE0
//   0x152148 SelectEntryAndRefresh_152148
//   0x152190 SetFlagOnState13or14_152190
//   0x1521C0 RestartState13_1521C0
//   0x1521F0 CallAndFlip_1521F0
//   0x152210 DoNothing_152210
//   0x152218 DoNothing_152218
//   0x152220 CallWithSecond_152220
//   0x152240 HasFlags120IfSlot
//   0x152278 DoNothing_152278
//   0x152280 Call180F38_152280
//   0x1522A0 Create_1522A0
//   0x152358 Construct_152358
//   0x1524D8 HandleMessage_1524D8
//   0x1525F0 ReadRecords_1525F0
//   0x152698 DrawLetterbox_152698
//   0x152928 FileStatics_152928
//   0x1529F0 New152358_1529F0
//   0x152A38 Destruct_152A38
//   0x152B20 StaticConstructors_152B20
//   0x152B40 StaticDestructors_152B40
//   0x152B60 Setup_152B60
//   0x152C98 DrawTextBox_152C98
//   0x152FB8 HandleMessage_152FB8
//   0x153108 Start_153108
//   0x153238 Stop_153238
//   0x1533A0 ToggleSound_1533A0
//   0x153450 StopSound_153450
//   0x1534F0 ReadRecords_1534F0
//   0x153668 FileStatics_153668
//   0x1536E8 Create_1536E8
//   0x153738 Construct_153738
//   0x1537A0 Construct_1537A0
//   0x153808 ResetState153808
//   0x153870 Destruct_153870
//   0x153998 Refresh_153998
//   0x153A00 Register3_153A00
//   0x153A50 DrawKindAPanel_153A50
//   0x153B18 PlaceText_153B18
//   0x153C30 UpdateSound_153C30
//   0x153D20 EdgeSounds_153D20
//   0x153E38 Update_153E38
//   0x153ED0 ResetBuffer_153ED0
//   0x153F18 SetPairC4
//   0x153F28 StopSoundGetResult_153F28
//   0x153F70 StaticConstructors_153F70
//   0x153F90 StaticDestructors_153F90
//   0x153FB0 DrawTime_153FB0
//   0x154148 FileStatics_154148
//   0x1541D8 New154220_1541D8
//   0x154220 Construct_154220
//   0x154340 Destruct_154340
//   0x154428 HandleTimerMessage_154428
//   0x1544D0 Call13BF68_1544D0
//   0x1544F0 StaticConstructors_1544F0
//   0x154510 StaticDestructors_154510
//   0x154530 Construct_154530
//   0x154758 Destruct_154758
//   0x1548E0 SetupDraw_1548E0
//   0x154A30 DrawMarkers_154A30
//   0x154C38 DrawFrame_154C38

// ===== 0x1515A8 FindFreeSlotD8 (was 001515a8_FindFreeSlotD8.cpp) =====
// 0x1515A8 FindFreeSlotD8(obj): the index of the first of 48 0xD8-byte entries (from obj+0x54) whose first word is 0,
// or -1.
#include "ps2x_decomp.h"
namespace fn_001515a8 {
PS2X_DECOMP(0x1515A8, FindFreeSlotD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < 48u; ++i)
        if (g.ld32(obj + 0x54 + i * 0xD8u) == 0)
            return ret(ctx, i);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_001515a8

// ===== 0x1515D8 StaticConstructors_1515D8 (was 001515d8_StaticConstructors_1515D8.cpp) =====
// 0x1515D8 StaticConstructors_1515D8(): runs the static constructors of one source file: func_151268 (0x151268)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001515d8 {
PS2X_DECOMP(0x1515D8, StaticConstructors_1515D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x151268u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001515d8

// ===== 0x1515F8 RunSteps_1515F8 (was 001515f8_RunSteps_1515F8.cpp) =====
// 0x1515F8 RunSteps_1515F8(menu): reads the pad ref 0x6CBDA8 (NotifyAndRelease (0x1FF460) on a live one) for the
// buttons, keeps them in 0x3385B8 and takes the newly pressed ones (none while func_1AE480 (0x1AE480) answers
// non-zero). The step list at 0x338500 has 12-byte entries {kind, arg, -} indexed by menu+8. While menu+0x10 is 0 the
// current step's kind 0-3 waits on CycleSelection_151EC0 / StepParityC (0x151F80) / HasFlags120IfSlot (0x152240) /
// CallAndFlip_1521F0 (menu, pressed), storing the answer in menu+0x10. Once it is set, the step ends (kind 0-3:
// Call1F31D0_151F50 / SelectEntryAndRefresh_152148 / Call180F38_152280 / DoNothing_152218 (menu)), menu+0x10 is
// cleared and menu+8 moves on; the next step's kind 0-3 starts with RefreshTable338558 (0x151E28) /
// ClearFieldC_Ret1 (0x151F70) / CallWithSecond_152220 (menu, arg) / RestartState13_1521C0 (menu+0x10 = answer is 0),
// kind 4 with Init1FECD8_701A80 (0x1FF308)(menu). Returns the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001515f8 {
PS2X_DECOMP(0x1515F8, RunSteps_1515F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    // EE mult: the low 32 bits of the product (sign-extended) in lo and the result register, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t kSteps = 0x338500u;
    const auto step = [&]() { return kSteps + mult(g.ld32(menu + 8), 0xC); };

    // the pad buttons: a {ref, answer} pair on the stack
    const uint32_t pair = frame.at(0);
    const uint32_t pad = g.ld32(0x6CBDA8u);
    setReg(ctx, 5, pad);
    g.st32(pair, pad);
    g.st32(pair + 4, 0);
    if (pad != g.ld32(0x701A70u) && g.ld32(pad) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    const uint32_t buttons = g.ld32(pair + 4);
    const uint32_t previous = g.ld32(0x3385B8u);
    g.st32(0x3385B8u, buttons);
    uint32_t pressed = buttons & ~previous;
    if (call(rdram, ctx, runtime, 0x1AE480u) != 0)
        pressed = 0;

    if (g.ld32(menu + 0x10) == 0)
    {
        static const uint32_t kWait[4] = {0x151EC0u, 0x151F80u, 0x152240u, 0x1521F0u};
        const uint32_t kind = g.ld32(step());
        if (kind < 4)
            g.st32(menu + 0x10, call(rdram, ctx, runtime, kWait[kind], {menu, pressed}));
    }
    if (g.ld32(menu + 0x10) == 0)
        return ret(ctx, 0);

    static const uint32_t kEnd[4] = {0x151F50u, 0x152148u, 0x152280u, 0x152218u};
    const uint32_t kind = g.ld32(step());
    if (kind < 4)
        call(rdram, ctx, runtime, kEnd[kind], {menu});
    g.st32(menu + 0x10, 0);
    const uint32_t next = g.ld32(menu + 8) + 1;
    g.st32(menu + 8, next);
    const uint32_t entry = kSteps + mult(next, 0xC);
    uint32_t done;
    switch (g.ld32(entry))
    {
    case 0:
        done = call(rdram, ctx, runtime, 0x151E28u, {menu}) == 0;
        break;
    case 1:
        done = call(rdram, ctx, runtime, 0x151F70u, {menu}) == 0;
        break;
    case 2:
        done = call(rdram, ctx, runtime, 0x152220u, {menu, g.ld32(step() + 4)}) == 0;
        break;
    case 3:
        done = call(rdram, ctx, runtime, 0x1521C0u, {menu}) == 0;
        break;
    case 4:
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF308u, {menu})), retVoid(ctx));
    default:
        return ret(ctx, 0x690000u); // the lui left in v0
    }
    g.st32(menu + 0x10, done);
    ret(ctx, done);
}
} // namespace fn_001515f8

// ===== 0x151838 HandleMessage_151838 (was 00151838_HandleMessage_151838.cpp) =====
// 0x151838 HandleMessage_151838(obj, msg): msg = {id, data}. Without data: the id at 0x6BFA68 sets +0x10 = 1. With
// data: the ids at 0x6F8880 / 0x6F8898 step it (func_1515F8 (0x1515F8)(obj) with data->+4 as f12); the id at 0x6F8918
// (while +0x10 is 0) calls the handler for the state of slot +8 in the table at 0x338500 (12 bytes each; jump table
// 0x692440): 0 func_151940 (0x151940), 1 func_151FE0 (0x151FE0), 2 DoNothing_152278 (0x152278), 3 DoNothing_152210
// (0x152210), 4 nothing; each with (obj, data->+0xC, obj, data). v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_00151838 {
PS2X_DECOMP(0x151838, HandleMessage_151838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x10);
    const uint32_t data = g.ld32(msg + 4);
    setReg(ctx, 7, data);
    setReg(ctx, 6, obj);
    if (data == 0)
    {
        if (g.ld32(msg) != g.ld32(0x6BFA68u))
            return ret(ctx, 0x6C0000u);
        g.st32(obj + 0x10, 1);
        return ret(ctx, 1u);
    }
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        setReg(ctx, 2, 0x700000u);
        ctx->f[12] = g.ldf(data + 4);
        setReg(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x1515F8u);
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6F8918u))
        return ret(ctx, 0x700000u);
    const uint32_t busy = g.ld32(obj + 0x10);
    setReg(ctx, 5, g.ld32(data + 0xC));
    if (busy != 0)
        return ret(ctx, busy);
    const uint32_t state = g.ld32(0x338500u + g.ld32(obj + 8) * 12);
    if (state >= 5)
        return ret(ctx, 0x690000u);
    static const uint32_t kHandlers[5] = {0x151940u, 0x151FE0u, 0x152278u, 0x152210u, 0};
    setReg(ctx, 2, 0x692440u);
    setReg(ctx, 3, 0x692440u + state * 4);
    if (const uint32_t handler = kHandlers[state]; handler != 0)
    {
        setReg(ctx, 4, obj);
        call(rdram, ctx, runtime, handler);
        return retVoid(ctx);
    }
    setReg(ctx, 4, g.ld32(0x692440u + state * 4)); // the jr target, still in a0
    retVoid(ctx);
}
} // namespace fn_00151838

// ===== 0x151940 DrawSelector_151940 (was 00151940_DrawSelector_151940.cpp) =====
// 0x151940 DrawSelector_151940(menu, view): with GetCurrent702D34 (0x216EA0)(0) set (else returns 0), tags it with
// ApplyWithTag (0x2173B0)(cur, *CurEntry14_33EA30 (0x1F35A0)(), 0x338548, 0x6924E8, 1) (f12 = the float 0x33853C),
// then draws five slots in a row starting at the position in 0x692508: each picks the colour word 0x6924F0 (or
// 0x6924F8 for slot menu+0xC), runs the hook in 0x730FE8 (1, **(0x338560 + 12 * slot)), and draws a quad with
// func_1B38A8 (0x1B38A8)(sp+0x30, colour, 0) (f12-f19 = x, y, the size in 0x692500 / 0x692504, the word 0x730FE0,
// 1 / view+0x80, 0, 0; 1.0 at sp+0 / sp+8), flushed with CallHook730FF8_4 (0x1B3FE0)(sp+0x30, 4); x steps by
// 0x692500 + 0x692510 and y by 0x692514. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00151940 {
PS2X_DECOMP(0x151940, DrawSelector_151940, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t view = arg(ctx, 1);
    const Frame frame(ctx, 0x200);
    const uint32_t cur = call(rdram, ctx, runtime, 0x216EA0u, {0});
    if (cur == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x1F35A0u, {});
    ctx->f[12] = g.ldf(0x33853Cu);
    call(rdram, ctx, runtime, 0x2173B0u, {cur, g.ld32(entry), 0x338548u, 0x6924E8u, 1});

    // PS2RECOMP-QUIRK: div.s / add.s go through the recompiler's FPU helpers.
    const float invScale = div_s(1.0f, g.ldf(view + 0x80));
    const float gapX = g.ldf(0x692510u);
    const float width = g.ldf(0x692500u);
    const uint32_t pos = frame.at(0x10), colour = frame.at(0x20), quad = frame.at(0x30);
    g.stu64(pos, g.ldu64(0x692508u));
    setReg(ctx, 7, 0x692508u); // a3 as the first hook call sees it
    uint32_t names = 0x338560u;
    for (int32_t slot = 0; slot < 5; slot++, names += 0xC)
    {
        const int32_t selected = int32_t(g.ld32(menu + 0xC));
        g.st32(colour, g.ld32(0x6924F0u));
        setReg(ctx, 6, 0x6924F0u);
        if (slot == selected)
        {
            const uint32_t word = g.ld32(0x6924F8u);
            setReg(ctx, 4, 0x6924F8u);
            setReg(ctx, 7, word);
            g.st32(colour, word);
        }
        const uint32_t hook = g.ld32(0x730FE8u);
        call(rdram, ctx, runtime, hook, {1, g.ld32(g.ld32(names))});

        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = invScale;
        ctx->f[15] = g.ldf(0x692504u);
        ctx->f[18] = 0.0f;
        ctx->f[13] = g.ldf(pos + 4);
        ctx->f[19] = 0.0f;
        ctx->f[14] = g.ldf(0x692500u);
        ctx->f[12] = g.ldf(pos);
        g.stf(frame.at(0), 1.0f);
        g.stf(frame.at(8), 1.0f);
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});

        setReg(ctx, 7, 0x692510u);
        const float stepX = add_s(width, gapX);
        const float stepY = g.ldf(0x692514u);
        const float x = add_s(g.ldf(pos), stepX);
        const float y = add_s(g.ldf(pos + 4), stepY);
        ctx->f[3] = stepX;
        ctx->f[2] = stepY;
        ctx->f[0] = x;
        ctx->f[1] = y;
        g.stf(pos, x);
        g.stf(pos + 4, y);
    }
    ret(ctx, 0);
}
} // namespace fn_00151940

// ===== 0x151B50 Destruct_151B50 (was 00151b50_Destruct_151B50.cpp) =====
// 0x151B50 Destruct_151B50(obj, flags): puts back the vtable 0x692470 (+4), leaves the lists 0x6F8918, 0x6F8880,
// 0x6F8898 and 0x6BFA68 (ReleaseRef (0x1FEC30)(obj, list)), clears +0x24 of the named object FindByName_702CE0
// (0x204530)(0x6923D8) if there is one, resets the state at 0x6B4120 (ResetState1C (0x1EFC08)), calls func_1B0930
// (0x1B0930)(the object at 0x339168, 0, 0, 1, 1), func_204108 (0x204108)(0), func_1FD0E0 (0x1FD0E0)(0) and
// func_2012A0 (0x2012A0)(), and ends in func_1FF188 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00151b50 {
PS2X_DECOMP(0x151B50, Destruct_151B50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 4, 0x692470u);
    for (const uint32_t list : {0x6F8918u, 0x6F8880u, 0x6F8898u, 0x6BFA68u})
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    call(rdram, ctx, runtime, 0x204530u, {0x6923D8u});
    if (reg64(ctx, 2) != 0)
        g.st32(reg(ctx, 2) + 0x24, 0);
    call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
    call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0, 0, 1, 1});
    call(rdram, ctx, runtime, 0x204108u, {0});
    call(rdram, ctx, runtime, 0x1FD0E0u, {0});
    call(rdram, ctx, runtime, 0x2012A0u);
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_00151b50

// ===== 0x151C28 CheckState_151C28 (was 00151c28_CheckState_151C28.cpp) =====
// 0x151C28 CheckState_151C28(obj): clears obj's done flag (+0x10) and asks the checker for the kind of its state (the
// entry 0x338500 + 12 * obj->+8 {kind, arg +4}): 0 RefreshTable338558 (0x151E28)(obj), 1 ClearFieldC_Ret1 (0x151F70)
// (obj), 2 CallWithSecond_152220 (0x152220)(obj, arg), 3 RestartState13_1521C0 (0x1521C0)(obj); the flag becomes 1
// when the checker returns 0, and is returned. Kind 4 calls Init1FECD8_701A80 (0x1FF308)(obj) instead; unknown kinds
// return 0x690000 (what the game leaves in v0).
#include "ps2x_decomp.h"
namespace fn_00151c28 {
PS2X_DECOMP(0x151C28, CheckState_151C28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x20);
    g.st32(obj + 0x10, 0);
    const uint32_t kind = g.ld32(0x338500u + g.ld32(obj + 8) * 12);
    setReg(ctx, 6, 0x340000u); // the game keeps this address in a2 for all the calls
    if (kind >= 5)
        return ret(ctx, 0x690000u);
    setReg64(ctx, 4, objWhole);
    switch (kind)
    {
    case 0: call(rdram, ctx, runtime, 0x151E28u); break;
    case 1: call(rdram, ctx, runtime, 0x151F70u); break;
    case 3: call(rdram, ctx, runtime, 0x1521C0u); break;
    case 2:
        setReg(ctx, 5, g.ld32(0x338500u + g.ld32(obj + 8) * 12 + 4));
        call(rdram, ctx, runtime, 0x152220u);
        break;
    default:
        call(rdram, ctx, runtime, 0x1FF308u);
        return retVoid(ctx);
    }
    const uint32_t done = reg64(ctx, 2) == 0 ? 1u : 0u;
    g.st32(obj + 0x10, done);
    ret(ctx, done);
}
} // namespace fn_00151c28

// ===== 0x151CF8 RunState_151CF8 (was 00151cf8_RunState_151CF8.cpp) =====
// 0x151CF8 RunState_151CF8(obj): runs the handler for the kind of obj's state (the word at 0x338500 + 12 * obj->+8):
// 0 Call1F31D0_151F50 (0x151F50), 1 SelectEntryAndRefresh_152148 (0x152148), 2 Call180F38_152280 (0x152280), 3
// DoNothing_152218 (0x152218), each as handler(obj); 4 does nothing. v0 for 4 and for unknown kinds is what the game
// leaves there (its jump table address 0x6924B0, or 0x690000).
#include "ps2x_decomp.h"
namespace fn_00151cf8 {
PS2X_DECOMP(0x151CF8, RunState_151CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x10);
    const uint32_t kind = g.ld32(0x338500u + g.ld32(obj + 8) * 12);
    static const uint32_t kHandlers[] = {0x151F50u, 0x152148u, 0x152280u, 0x152218u};
    if (kind >= 5)
        return ret(ctx, 0x690000u);
    if (kind == 4)
        return ret(ctx, 0x6924B0u);
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, objWhole);
    call(rdram, ctx, runtime, kHandlers[kind]);
    retVoid(ctx);
}
} // namespace fn_00151cf8

// ===== 0x151D88 RunState_151D88 (was 00151d88_RunState_151D88.cpp) =====
// 0x151D88 RunState_151D88(obj): unless obj is already done (+0x10, returned), runs the handler for the kind of its
// state (the word at 0x338500 + 12 * obj->+8): 0 func_151940 (0x151940), 1 func_151FE0 (0x151FE0), 2 DoNothing_152278
// (0x152278), 3 DoNothing_152210 (0x152210), each as handler(obj); 4 does nothing. v0 for 4 and for unknown kinds is
// what the game leaves there (its jump table address 0x6924D0, or 0x690000).
#include "ps2x_decomp.h"
namespace fn_00151d88 {
PS2X_DECOMP(0x151D88, RunState_151D88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x10);
    if (const uint32_t done = g.ld32(obj + 0x10); done != 0)
        return ret(ctx, done);
    const uint32_t kind = g.ld32(0x338500u + g.ld32(obj + 8) * 12);
    static const uint32_t kHandlers[] = {0x151940u, 0x151FE0u, 0x152278u, 0x152210u};
    if (kind >= 5)
        return ret(ctx, 0x690000u);
    if (kind == 4)
        return ret(ctx, 0x6924D0u);
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 6, objWhole);
    call(rdram, ctx, runtime, kHandlers[kind]);
    retVoid(ctx);
}
} // namespace fn_00151d88

// ===== 0x151E28 RefreshTable338558 (was 00151e28_RefreshTable338558.cpp) =====
// 0x151E28 RefreshTable338558(obj): r = func_180DF8 (0x180DF8)(0x692458, 1); unless func_1F3580 (0x1F3580)() is 5
// (then it returns 0 at once), each of the 5 entries {?, key, value} (12 bytes) at 0x338558 gets value =
// func_1B44D0 (0x1B44D0)(key), obj->+0xC = 0 and r is returned
#include "ps2x_decomp.h"
namespace fn_00151e28 {
PS2X_DECOMP(0x151E28, RefreshTable338558, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x180DF8u, {0x692458u, 1});
    const uint64_t result = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x1F3580u);
    if (reg64(ctx, 2) == 5)
        return ret(ctx, 0);
    for (uint32_t entry = 0x338558u; entry < 0x338558u + 5 * 0xC; entry += 0xC)
    {
        call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(entry + 4)});
        g.st32(entry + 8, reg(ctx, 2));
    }
    g.st32(obj + 0xC, 0);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_00151e28

// ===== 0x151EC0 CycleSelection_151EC0 (was 00151ec0_CycleSelection_151EC0.cpp) =====
// 0x151EC0 CycleSelection_151EC0(obj, buttons): moves the selection obj->+0xC (0..4, wrapping) down for bit 4 and up
// for bit 8 of buttons; when it changed, SetIfUnlocked_33EAC4 (0x1F3560)(the entry's word in the 0xC-byte table at
// 0x338558); returns whether bit 0x20 (confirm) is set
#include "ps2x_decomp.h"
namespace fn_00151ec0 {
PS2X_DECOMP(0x151EC0, CycleSelection_151EC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), buttons = arg(ctx, 1);
    const uint32_t before = g.ld32(obj + 0xC);
    if (buttons & 4u)
        g.st32(obj + 0xC, before - 1);
    if (buttons & 8u)
        g.st32(obj + 0xC, g.ld32(obj + 0xC) + 1);
    const int32_t index = static_cast<int32_t>(g.ld32(obj + 0xC) + 5) % 5;
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(index));
    g.st32(obj + 0xC, static_cast<uint32_t>(index));
    if (static_cast<uint32_t>(index) != before)
        call(rdram, ctx, runtime, 0x1F3560u, {g.ld32(static_cast<uint32_t>(index) * 0xCu + 0x338558u)});
    ret(ctx, (buttons & 0x20u) != 0 ? 1u : 0u);
}
} // namespace fn_00151ec0

// ===== 0x151F50 Call1F31D0_151F50 (was 00151f50_Call1F31D0_151F50.cpp) =====
// 0x151F50 Call1F31D0_151F50(a0, a1, a2, a3): func_1F31D0 (0x1F31D0) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00151f50 {
PS2X_DECOMP(0x151F50, Call1F31D0_151F50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F31D0u);
    retVoid(ctx);
}
} // namespace fn_00151f50

// ===== 0x151F70 ClearFieldC_Ret1 (was 00151f70_ClearFieldC_Ret1.cpp) =====
// 0x151F70 ClearFieldC_Ret1(obj): obj+0xC = 0; returns 1.
#include "ps2x_decomp.h"
namespace fn_00151f70 {
PS2X_DECOMP(0x151F70, ClearFieldC_Ret1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC, 0);
    ret(ctx, 1);
}
} // namespace fn_00151f70

// ===== 0x151F80 StepParityC (was 00151f80_StepParityC.cpp) =====
// 0x151F80 StepParityC(obj, flags): obj+0xC - 1 with flags bit 0, + 1 with bit 1 (each stored), then obj+0xC = (it +
// 2) % 2 (signed). Returns whether flags has bit 5.
#include "ps2x_decomp.h"
namespace fn_00151f80 {
PS2X_DECOMP(0x151F80, StepParityC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    if (flags & 1)
        g.st32(obj + 0xC, g.ld32(obj + 0xC) - 1);
    if (flags & 2)
        g.st32(obj + 0xC, g.ld32(obj + 0xC) + 1);
    const int32_t v = static_cast<int32_t>(g.ld32(obj + 0xC) + 2);
    g.st32(obj + 0xC, static_cast<uint32_t>(v % 2));
    ret(ctx, (flags & 0x20) != 0 ? 1 : 0);
}
} // namespace fn_00151f80

// ===== 0x151FE0 ApplyTags_151FE0 (was 00151fe0_ApplyTags_151FE0.cpp) =====
// 0x151FE0 ApplyTags_151FE0(obj): with a current object (GetCurrent702D34 (0x216EA0)(0)) applies the tag named
// 0x692460 (HashNameNoCase_1F36B8 (0x1F3648)) at 0x338548 with 0x6924E8 (ApplyWithTag (0x2173B0)(current, hash,
// at, text, 1; f12 = 0x33853C)), then the two tags named by the words 0x338598 / 0x3385A0 at a copy of the
// position 0x3385A8, with the 4-byte text 0x6924F0 (0x6924F8 for the one obj+0xC picks) and f12 = 0x338540,
// moving the position's y down by twice 0x338540 after each. v0 = 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00151fe0 {
PS2X_DECOMP(0x151FE0, ApplyTags_151FE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0});
    if (current == 0)
        return ret(ctx, 0u);
    const uint32_t titleHash = call(rdram, ctx, runtime, 0x1F3648u, {0x692460u, 0});
    ctx->f[12] = g.ldf(0x33853Cu);
    call(rdram, ctx, runtime, 0x2173B0u, {current, titleHash, 0x338548u, 0x6924E8u, 1});
    const uint32_t pos = frame.at(0), text = frame.at(0x10);
    g.stu64(pos, g.ldu64(0x3385A8u));
    g.stu64(pos + 8, g.ldu64(0x3385B0u));
    auto copy4 = [&](uint32_t from) {
        for (uint32_t k = 0; k < 4; ++k)
            g.st8(text + k, g.ld8(from + k));
    };
    uint32_t nameSlot = 0x338598u;
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t picked = g.ld32(obj + 0xC);
        copy4(0x6924F0u);
        if (i == picked)
            copy4(0x6924F8u);
        const uint32_t hash = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(nameSlot), 0});
        nameSlot += 8;
        ctx->f[12] = g.ldf(0x338540u);
        call(rdram, ctx, runtime, 0x2173B0u, {current, hash, pos, text, 1});
        const float step = add_s(g.ldf(0x338540u), g.ldf(0x338540u));
        const float y = add_s(g.ldf(pos + 4), step);
        g.stf(pos + 4, y);
        ctx->f[0] = step;
        ctx->f[1] = y;
    }
    ret(ctx, 0u);
}
} // namespace fn_00151fe0

// ===== 0x152148 SelectEntryAndRefresh_152148 (was 00152148_SelectEntryAndRefresh_152148.cpp) =====
// 0x152148 SelectEntryAndRefresh_152148(item): main = the object at 0x33830C; main->+0x198 = the second word of
// entry item->+0xC of the 8-byte table at 0x338598; func_180F38 (0x180F38)(main, index * 8), then func_1F35C0
// (0x1F35C0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00152148 {
PS2X_DECOMP(0x152148, SelectEntryAndRefresh_152148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(arg(ctx, 0) + 0xC) << 3;
    const uint32_t main = g.ld32(0x33830Cu);
    const uint32_t value = g.ld32(0x338598u + offset + 4);
    setReg(ctx, 2, 0x338598u + offset);
    setReg(ctx, 3, value);
    g.st32(main + 0x198, value);
    call(rdram, ctx, runtime, 0x180F38u, {main, offset});
    call(rdram, ctx, runtime, 0x1F35C0u);
    retVoid(ctx);
}
} // namespace fn_00152148

// ===== 0x152190 SetFlagOnState13or14_152190 (was 00152190_SetFlagOnState13or14_152190.cpp) =====
// 0x152190 SetFlagOnState13or14_152190(unused, state): SetFlag_339B60_1D2D10 (0x1D2D10) when state->+0 is 13
// or 14; returns 0
#include "ps2x_decomp.h"
namespace fn_00152190 {
PS2X_DECOMP(0x152190, SetFlagOnState13or14_152190, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t code = g.ld32(arg(ctx, 1));
    if (code - 13u < 2u)
        call(rdram, ctx, runtime, 0x1D2D10u);
    ret(ctx, 0);
}
} // namespace fn_00152190

// ===== 0x1521C0 RestartState13_1521C0 (was 001521c0_RestartState13_1521C0.cpp) =====
// 0x1521C0 RestartState13_1521C0(...): func_1D2CC0 (0x1D2CC0), then StartState13_339B5C_1D3098
// (0x1D3098)(SetFlagOnState13or14_152190 (0x152190), 0); returns 1
#include "ps2x_decomp.h"
namespace fn_001521c0 {
PS2X_DECOMP(0x1521C0, RestartState13_1521C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D2CC0u);
    call(rdram, ctx, runtime, 0x1D3098u, {0x152190u, 0});
    ret(ctx, 1);
}
} // namespace fn_001521c0

// ===== 0x1521F0 CallAndFlip_1521F0 (was 001521f0_CallAndFlip_1521F0.cpp) =====
// 0x1521F0 CallAndFlip_1521F0(...): func_1D2D28 (0x1D2D28) with the same arguments; returns its result
// with bit 0 flipped (the whole 64-bit v0)
#include "ps2x_decomp.h"
namespace fn_001521f0 {
PS2X_DECOMP(0x1521F0, CallAndFlip_1521F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D2D28u);
    setReg64(ctx, 2, reg64(ctx, 2) ^ 1u);
    retVoid(ctx);
}
} // namespace fn_001521f0

// ===== 0x152210 DoNothing_152210 (was 00152210_DoNothing_152210.cpp) =====
// 0x152210 DoNothing_152210(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00152210 {
PS2X_DECOMP(0x152210, DoNothing_152210, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00152210

// ===== 0x152218 DoNothing_152218 (was 00152218_DoNothing_152218.cpp) =====
// 0x152218 DoNothing_152218(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00152218 {
PS2X_DECOMP(0x152218, DoNothing_152218, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00152218

// ===== 0x152220 CallWithSecond_152220 (was 00152220_CallWithSecond_152220.cpp) =====
// 0x152220 CallWithSecond_152220(unused, a): func_180DF8 (0x180DF8)(a, 0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00152220 {
PS2X_DECOMP(0x152220, CallWithSecond_152220, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x180DF8u);
    retVoid(ctx);
}
} // namespace fn_00152220

// ===== 0x152240 HasFlags120IfSlot (was 00152240_HasFlags120IfSlot.cpp) =====
// 0x152240 HasFlags120IfSlot(obj, flags): 1 if entry obj->+8 (12 bytes each) of the table at 0x338500 has its +8 set
// and flags has bit 5 or 8 set, else 0.
#include "ps2x_decomp.h"
namespace fn_00152240 {
PS2X_DECOMP(0x152240, HasFlags120IfSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = 0x338500u + g.ld32(arg(ctx, 0) + 8) * 12u;
    ret(ctx, g.ld32(e + 8) != 0 && (arg(ctx, 1) & 0x120u) != 0 ? 1 : 0);
}
} // namespace fn_00152240

// ===== 0x152278 DoNothing_152278 (was 00152278_DoNothing_152278.cpp) =====
// 0x152278 DoNothing_152278(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00152278 {
PS2X_DECOMP(0x152278, DoNothing_152278, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00152278

// ===== 0x152280 Call180F38_152280 (was 00152280_Call180F38_152280.cpp) =====
// 0x152280 Call180F38_152280(a0, a1, a2, a3): func_180F38 (0x180F38) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00152280 {
PS2X_DECOMP(0x152280, Call180F38_152280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x180F38u);
    retVoid(ctx);
}
} // namespace fn_00152280

// ===== 0x1522A0 Create_1522A0 (was 001522a0_Create_1522A0.cpp) =====
// 0x1522A0 Create_1522A0(): a 0x14-byte object (func_2023C0 (0x2023C0)(0x14, 2)) {1, vtable 0x692470, 0, 0, 0} that
// joins the lists 0x6F8918, 0x6F8880, 0x6F8898 and 0x6BFA68 (func_1FF260 (0x1FF260)(obj, list, 0, 0x8000)) and is
// started with func_151C28 (0x151C28)(obj)
#include "ps2x_decomp.h"
namespace fn_001522a0 {
PS2X_DECOMP(0x1522A0, Create_1522A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x2023C0u, {0x14, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj, 1);
    g.st32(obj + 4, 0x692470u);
    for (const uint32_t list : {0x6F8918u, 0x6F8880u, 0x6F8898u, 0x6BFA68u})
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, list);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, 0x8000);
        call(rdram, ctx, runtime, 0x1FF260u);
    }
    g.st32(obj + 8, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0xC, 0);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x151C28u);
    retVoid(ctx);
}
} // namespace fn_001522a0

// ===== 0x152358 Construct_152358 (was 00152358_Construct_152358.cpp) =====
// 0x152358 Construct_152358(obj): Construct_13C168 (0x13C168)(obj), clears +0x44 / +0x48, the vtables +0x3C / +0x34
// = 0x692580 / 0x6925A0, clears +0x4C (4 bytes) and +0x50 (0x100 bytes) (memset (0x3124F4)), sets up the static refs
// 0x6BEFE8 / 0x6BEFF0 / 0x6B4548 (func_1FE690 (0x1FE690)(ref, name 0x692530 / 0x692548 / 0x692560, 0 / 0 /
// 0x692578)) and registers 0x6B4548, 0x6F8918 (twice), 0x6F8880, 0x6BEFF8, 0x6BEFE8 and 0x6BEFF0 with the holder
// obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)(holder, ref, 0, 0 or 0x8000)). v0 = obj.
#include "ps2x_decomp.h"
namespace fn_00152358 {
PS2X_DECOMP(0x152358, Construct_152358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t holder = obj + 0x38;
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x3C, 0x692580u);
    g.st32(obj + 0x34, 0x6925A0u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x4C, 0, 4});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x50, 0, 0x100});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFE8u, 0x692530u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFF0u, 0x692548u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4548u, 0x692560u, 0x692578u});
    struct Registration { uint32_t ref, flags; };
    constexpr Registration kRefs[] = {{0x6B4548u, 0},      {0x6F8918u, 0},      {0x6F8918u, 0},      {0x6F8880u, 0x8000},
                                      {0x6BEFF8u, 0x8000}, {0x6BEFE8u, 0x8000}, {0x6BEFF0u, 0x8000}};
    for (const Registration &r : kRefs)
        call(rdram, ctx, runtime, 0x1FF260u, {holder, r.ref, 0, r.flags});
    ret(ctx, obj);
}
} // namespace fn_00152358

// ===== 0x1524D8 HandleMessage_1524D8 (was 001524d8_HandleMessage_1524D8.cpp) =====
// 0x1524D8 HandleMessage_1524D8(obj, msg): msg = {id, data}. After DoNothing_13C2F0 (0x13C2F0): the id at 0x6F8880
// moves the level +0x48 by data->+4 (up when +0x44 is set, else down) and keeps it in 0..0.25; 0x6F8918 goes to
// func_152698 (0x152698)(obj, msg); 0x6B4548 sets +0x44 = data; 0x6BEFF8 and 0x6BEFE8 answer with +0x44 in msg+4;
// 0x6BEFF0 clears +0x44 and +0x48.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compares follow IEEE rules (NaN, Inf, denormals)
// where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001524d8 {
PS2X_DECOMP(0x1524D8, HandleMessage_1524D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t up = g.ld32(obj + 0x44), data = g.ld32(msg + 4);
        const float level = g.ldf(obj + 0x48), by = g.ldf(data + 4);
        float v = up != 0 ? add_s(level, by) : sub_s(level, by);
        ctx->f[2] = 0.25f;
        ctx->f[1] = 0.0f;
        g.stf(obj + 0x48, v);
        if (lt_s(0.25f, v))
            v = 0.25f;
        else if (lt_s(v, 0.0f))
            v = 0.0f;
        ctx->f[0] = v;
        g.stf(obj + 0x48, v);
        return ret(ctx, up);
    }
    if (id == g.ld32(0x6F8918u))
    {
        call(rdram, ctx, runtime, 0x152698u, {obj, msg});
        return retVoid(ctx);
    }
    if (id == g.ld32(0x6B4548u))
    {
        const uint32_t data = g.ld32(msg + 4);
        g.st32(obj + 0x44, data);
        return ret(ctx, data);
    }
    if (id == g.ld32(0x6BEFF8u) || id == g.ld32(0x6BEFE8u))
    {
        const uint32_t value = g.ld32(obj + 0x44);
        g.st32(msg + 4, value);
        return ret(ctx, value);
    }
    if (id == g.ld32(0x6BEFF0u))
    {
        g.st32(obj + 0x48, 0);
        g.st32(obj + 0x44, 0);
    }
    ret(ctx, 0x6C0000u);
}
} // namespace fn_001524d8

// ===== 0x1525F0 ReadRecords_1525F0 (was 001525f0_ReadRecords_1525F0.cpp) =====
// 0x1525F0 ReadRecords_1525F0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BEFD8)) and walks its records {size, type, data...} until a
// size of 0: a record of type 0 copies its 4 data bytes (any alignment) to obj->+0x4C; each step moves the cursor
// by the size and calls func_1FC320 (0x1FC320)(&reader, 1). v0 = the last cursor (0 when there was no record).
#include "ps2x_decomp.h"
namespace fn_001525f0 {
PS2X_DECOMP(0x1525F0, ReadRecords_1525F0, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BEFD8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
            g.stu32(obj + 0x4C, g.ldu32(record + 8));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001525f0

// ===== 0x152698 DrawLetterbox_152698 (was 00152698_DrawLetterbox_152698.cpp) =====
// 0x152698 DrawLetterbox_152698(bars, msg): with bars+0x44 on and a texture (*(msg+4))+0xC, draws the two black
// bars of the letterbox: saves render states 8 / 6 / 7 / 9 / 0xC / 0x14 (get hook 0x730FEC, out-words on the
// stack), sets them to 0 / 0 / 2 / 2 / 1 / 1 (set hook 0x730FE8), draws a 512-wide quad of height
// bars+0x48 * 4 * 40 at the top and one at 448 - height (func_1B38A8 (0x1B38A8)(bars+0x50, bars+0x4C, 0) with
// x/y/w/h in f12-f15, the depth 0x730FE0 in f16, 1 / texture+0x80 in f17, f18 / f19 = 0 and 1.0 at sp+0 / sp+8),
// each followed by CallHook730FF8_4 (0x1B3FE0)(bars+0x50, 4), then puts the six states back. Returns the last
// hook's answer, or 0 when it draws nothing.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00152698 {
PS2X_DECOMP(0x152698, DrawLetterbox_152698, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bars = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    if (g.ld32(bars + 0x44) == 0)
        return ret(ctx, 0);
    const uint32_t data = g.ld32(msg + 4);
    if (g.ld32(data + 0xC) == 0)
        return ret(ctx, 0);
    const Frame frame(ctx, 0xD0);
    const uint32_t hooks = 0x730FC8u;
    const uint32_t setState = hooks + 0x20, getState = hooks + 0x24;
    const uint32_t quads = bars + 0x50, quadSet = bars + 0x4C;
    static const uint32_t kStates[6] = {8, 6, 7, 9, 0xC, 0x14};
    static const uint32_t kValues[6] = {0, 0, 2, 2, 1, 1};
    const float one = fbits(0x3F800000u), zero = 0.0f, width = fbits(0x44000000u); // 1, 0, 512

    for (uint32_t k = 0; k < 6; ++k)
        call(rdram, ctx, runtime, g.ld32(getState), {kStates[k], frame.at(0x10 + 4 * k)});
    for (uint32_t k = 0; k < 6; ++k)
        call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], kValues[k]});

    // PS2RECOMP-QUIRK: div.s / mul.s / sub.s go through the recompiler's FPU helpers.
    const uint32_t texture = g.ld32(data + 0xC);
    ctx->f[0] = fbits(0x40800000u); // 4
    ctx->f[1] = fbits(0x42200000u); // 40
    const float texScale = div_s(one, g.ldf(texture + 0x80));
    const float height = mul_s(mul_s(g.ldf(bars + 0x48), ctx->f[0]), ctx->f[1]);
    const auto drawBar = [&](float y) {
        g.stf(frame.at(0), one);
        g.stf(frame.at(8), one);
        ctx->f[12] = zero;
        ctx->f[13] = y;
        ctx->f[14] = width;
        ctx->f[15] = height;
        ctx->f[16] = g.ldf(hooks + 0x18);
        ctx->f[17] = texScale;
        ctx->f[18] = zero;
        ctx->f[19] = zero;
        call(rdram, ctx, runtime, 0x1B38A8u, {quads, quadSet, 0});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quads, 4});
    };
    drawBar(zero);
    drawBar(sub_s(fbits(0x43E00000u), height)); // 448 - height

    uint32_t answer = 0;
    for (uint32_t k = 0; k < 6; ++k)
        answer = call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], g.ld32(frame.at(0x10 + 4 * k))});
    ret(ctx, answer);
}
} // namespace fn_00152698

// ===== 0x152928 FileStatics_152928 (was 00152928_FileStatics_152928.cpp) =====
// 0x152928 FileStatics_152928(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the word 0x6BEFD8 = func_1FC9A8 (0x1FC9A8)(0x6925E8), func_1FE1A8 (0x1FE1A8)(0x6BEFE0, 0x6925E8, 0x1529F0,
// 0x150), then the refs 0x6BEFE8, 0x6BEFF0, 0x6BEFF8 cleared (ClearRef (0x1FEF98)). Teardown: DeletingDtor_1FEFB0
// (0x1FEFB0)(ref, 2) for the refs in the other order, then func_1FD730 (0x1FD730)(0x6BEFE0, 2).
#include "ps2x_decomp.h"
namespace fn_00152928 {
PS2X_DECOMP(0x152928, FileStatics_152928, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    const Frame frame(ctx, 0x20);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (initialize != 0)
    {
        g.st32(0x6BEFD8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6925E8u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEFE0u, 0x6925E8u, 0x1529F0u, 0x150});
        for (const uint32_t ref : {0x6BEFE8u, 0x6BEFF0u, 0x6BEFF8u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (const uint32_t ref : {0x6BEFF8u, 0x6BEFF0u, 0x6BEFE8u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BEFE0u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_00152928

// ===== 0x1529F0 New152358_1529F0 (was 001529f0_New152358_1529F0.cpp) =====
// 0x1529F0 New152358_1529F0(owner): allocates 0x150 bytes (func_2023C0 (0x2023C0)(0x150, 2)),
// constructs it with func_152358 (0x152358)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001529f0 {
PS2X_DECOMP(0x1529F0, New152358_1529F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x150, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x152358u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001529f0

// ===== 0x152A38 Destruct_152A38 (was 00152a38_Destruct_152A38.cpp) =====
// 0x152A38 Destruct_152A38(obj, flags): puts back the vtables 0x692580 (+0x3C) and 0x6925A0 (+0x34); obj's list +0x38
// leaves 0x6F8918, 0x6F8880 and 0x6BEFF8 and lets go of the links 0x6B4548, 0x6BEFE8 and 0x6BEFF0 (ReleaseRef
// (0x1FEC30), func_1FEB08 (0x1FEB08) for the links); ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00152a38 {
PS2X_DECOMP(0x152A38, Destruct_152A38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), links = obj + 0x38;
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x3C, 0x692580u);
    g.st32(obj + 0x34, 0x6925A0u);
    for (const uint32_t list : {0x6F8918u, 0x6F8880u, 0x6BEFF8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {links, list});
    for (const uint32_t link : {0x6B4548u, 0x6BEFE8u, 0x6BEFF0u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {links, link});
        call(rdram, ctx, runtime, 0x1FEB08u, {link});
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00152a38

// ===== 0x152B20 StaticConstructors_152B20 (was 00152b20_StaticConstructors_152B20.cpp) =====
// 0x152B20 StaticConstructors_152B20(): runs the static constructors of one source file: func_152928 (0x152928)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00152b20 {
PS2X_DECOMP(0x152B20, StaticConstructors_152B20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x152928u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00152b20

// ===== 0x152B40 StaticDestructors_152B40 (was 00152b40_StaticDestructors_152B40.cpp) =====
// 0x152B40 StaticDestructors_152B40(): runs the static destructors of one source file: func_152928 (0x152928)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00152b40 {
PS2X_DECOMP(0x152B40, StaticDestructors_152B40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x152928u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00152b40

// ===== 0x152B60 Setup_152B60 (was 00152b60_Setup_152B60.cpp) =====
// 0x152B60 Setup_152B60(obj): registers 0x6F8880, 0x6F8898 (with 0x8000) and 0x6F8918 (with 1) on the list +0x38
// (Call1FECD8IfNot701A70 0x1FF260), lays the panel out (+0xB4 = 340, +0xAC = 86 or 43 when 0x33830C->+0x198 is set,
// +0xB8 = +0xA8 * 14 * Const1_75 (0x216F08), +0xB0 = 416 - +0xB8), +0x68 = GetCurrent702D34 (0x216EA0)(0),
// Refresh_153998 (0x153998)(obj); with +0xA4 set hashes the names 0x3385CC / 0x3385D0 into 0x3385EC / 0x3385F0
// (HashNameNoCase_1F36B8 0x1F3648 with 0). Ends with +0x6C = +0x7C and returns it.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00152b60 {
PS2X_DECOMP(0x152B60, Setup_152B60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FF260u, {list, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {list, 0x6F8898u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {list, 0x6F8918u, 0, 1});
    call(rdram, ctx, runtime, 0x216F08u);
    const float scale = ctx->f[0];
    const float width = mul_s(mul_s(cvtsw(static_cast<int32_t>(g.ld32(obj + 0xA8))), 14.0f), scale);
    ctx->f[5] = 14.0f;
    ctx->f[4] = 340.0f;
    ctx->f[2] = 86.0f;
    ctx->f[1] = width;
    ctx->f[3] = sub_s(416.0f, width);
    g.stf(obj + 0xB4, 340.0f);
    g.stf(obj + 0xAC, 86.0f);
    g.stf(obj + 0xB8, width);
    g.stf(obj + 0xB0, ctx->f[3]);
    setReg(ctx, 4, 0x340000u);
    const uint32_t config = g.ld32(0x33830Cu);
    setReg(ctx, 2, config);
    if (g.ld32(config + 0x198) != 0)
    {
        ctx->f[0] = 43.0f;
        g.stf(obj + 0xAC, 43.0f);
    }
    g.st32(obj + 0x68, call(rdram, ctx, runtime, 0x216EA0u, {0}));
    call(rdram, ctx, runtime, 0x153998u, {obj});
    if (g.ld32(obj + 0xA4) != 0)
    {
        const uint32_t first = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x3385CCu), 0});
        const uint32_t name = g.ld32(0x3385D0u);
        g.st32(0x3385ECu, first);
        setReg(ctx, 6, 0x340000u);
        g.st32(0x3385F0u, call(rdram, ctx, runtime, 0x1F3648u, {name, 0}));
    }
    const uint32_t value = g.ld32(obj + 0x7C);
    g.st32(obj + 0x6C, value);
    ret(ctx, value);
}
} // namespace fn_00152b60

// ===== 0x152C98 DrawTextBox_152C98 (was 00152c98_DrawTextBox_152C98.cpp) =====
// 0x152C98 DrawTextBox_152C98(box, screen): only while the game state (0x339168)->+0x150 is 0x1B (else returns
// state ^ 0x1B). Starts the box's text (Start2157B8At 0x217510 at size 14 with the rect at box+0xAC) when +0x74 is 0,
// +0x7C is set and Set25C_216C70b (0x2176F0) agrees. While +0x44 and +0x74 are set it draws the 0x692730 backdrop
// (512 wide, raised 14 when +0x74 >= 3) with 1 / screen->+0x80 as the texture scale, then, when +0x6C is set, lays
// out the text with ApplyWithTag (0x2173B0) after scrolling it by the reveal (+0xC0: centred on 448 by +0xA8 lines
// of 16; +0xBC: the lines not yet shown) times 14 * Const1_75 (0x216F08), and finishes with func_153A50 (when
// ApplyWithTag gave a result) or PlaceText_153B18.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00152c98 {
PS2X_DECOMP(0x152C98, DrawTextBox_152C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), screen = arg(ctx, 1);
    const Frame frame(ctx, 0x190);
    const uint32_t rect = frame.at(0x10), quad = frame.at(0x20);
    const float lineHeight = fbits(0x41600000u); // 14

    const uint32_t notShowing = g.ld32(g.ld32(0x339168u) + 0x150) ^ 0x1B;
    if (notShowing != 0)
        return ret(ctx, notShowing);

    // copies the box's rect (16 bytes at +0xAC, unaligned) to the stack
    const auto copyRect = [&] {
        g.stu64(rect, g.ldu64(box + 0xAC));
        g.stu64(rect + 8, g.ldu64(box + 0xB4));
    };

    if (g.ld32(box + 0x74) == 0 && g.ld32(box + 0x7C) != 0 &&
        call(rdram, ctx, runtime, 0x2176F0u, {g.ld32(box + 0x68), g.ld32(box + 0x7C)}) != 0)
    {
        ctx->f[12] = lineHeight;
        copyRect();
        g.st32(box + 0x74, call(rdram, ctx, runtime, 0x217510u, {g.ld32(box + 0x68), g.ld32(box + 0x7C), rect}));
        g.st32(box + 0x78, 0);
    }
    if (g.ld32(box + 0x44) == 0)
        return ret(ctx, 0);
    if (g.ld32(box + 0x74) == 0)
        return ret(ctx, 1);

    // the backdrop
    copyRect();
    const float one = fbits(0x3F800000u), width = fbits(0x44000000u); // 512
    const float top = g.ldf(rect + 4);
    g.st32(rect, 0);
    // PS2RECOMP-QUIRK: div.s / sub.s / mul.s / add.s go through the recompiler's FPU helpers.
    const float texScale = div_s(one, g.ldf(screen + 0x80));
    g.stf(rect + 8, width);
    g.stf(rect + 0xC, sub_s(width, top));
    if (int32_t(g.ld32(box + 0x74)) >= 3)
        g.stf(rect + 4, sub_s(top, lineHeight));
    g.stf(frame.at(8), one);
    g.stf(frame.at(0), one);
    ctx->f[12] = g.ldf(rect);
    ctx->f[13] = g.ldf(rect + 4);
    ctx->f[14] = g.ldf(rect + 8);
    ctx->f[15] = g.ldf(rect + 0xC);
    ctx->f[16] = g.ldf(0x730FE0u);
    ctx->f[17] = texScale;
    ctx->f[18] = 0.0f;
    ctx->f[19] = 0.0f;
    call(rdram, ctx, runtime, 0x1B38A8u, {quad, 0x692730u, 0});
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});

    const uint32_t text = g.ld32(box + 0x6C);
    if (text != 0)
    {
        const uint32_t tag = g.ld32(box + 0x50);
        copyRect();
        // the copy is left in a3 / t0, which the reveal's Const1_75 calls see
        setReg64(ctx, 7, g.ldu64(box + 0xAC));
        setReg64(ctx, 8, g.ldu64(box + 0xB4));
        if (g.ld32(box + 0xC0) != 0)
        {
            // centred: the lines shown so far, scrolled up from 448
            const float half = fbits(0x3F000000u);
            call(rdram, ctx, runtime, 0x216F08u, {});
            const float scale1 = ctx->f[0];
            const int32_t lines = int32_t(g.ld32(box + 0xA8));
            const float linesF = cvtsw(lines);
            const int32_t hidden = lines - int32_t(g.ld32(box + 0x74) - g.ld32(box + 0x78));
            g.stf(rect + 0xC, mul_s(mul_s(linesF, lineHeight), scale1));
            g.stf(rect + 4, mul_s(sub_s(fbits(0x43E00000u), mul_s(linesF, fbits(0x41800000u))), half));
            call(rdram, ctx, runtime, 0x216F08u, {g.ld32(box + 0x78)});
            const float shift = mul_s(mul_s(mul_s(cvtsw(hidden), lineHeight), ctx->f[0]), half);
            g.stf(rect + 4, add_s(g.ldf(rect + 4), shift));
        }
        else if (g.ld32(box + 0xBC) != 0)
        {
            // the lines not yet revealed push the text down
            const int32_t shown = int32_t(g.ld32(box + 0x74)), lines = int32_t(g.ld32(box + 0xA8));
            if (!(lines < shown))
            {
                const int32_t start = shown - int32_t(g.ld32(box + 0x78));
                if (start < lines)
                {
                    const float rest = cvtsw(lines - start);
                    call(rdram, ctx, runtime, 0x216F08u, {uint32_t(lines)});
                    const float shift = mul_s(mul_s(rest, lineHeight), ctx->f[0]);
                    g.stf(rect + 4, add_s(g.ldf(rect + 4), shift));
                }
            }
        }
        ctx->f[12] = lineHeight;
        g.st32(box + 0x70, call(rdram, ctx, runtime, 0x2173B0u, {g.ld32(box + 0x68), text, rect, 0x3385D8u, tag}));
    }
    if (g.ld32(box + 0x70) != 0)
    {
        ctx->f[12] = texScale;
        return (static_cast<void>(call(rdram, ctx, runtime, 0x153A50u, {box})), retVoid(ctx));
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x153B18u, {box})), retVoid(ctx));
}
} // namespace fn_00152c98

// ===== 0x152FB8 HandleMessage_152FB8 (was 00152fb8_HandleMessage_152FB8.cpp) =====
// 0x152FB8 HandleMessage_152FB8(obj, msg): after DoNothing_13C2F0 (0x13C2F0), the message obj->+0x58 starts the
// panel (Start_153108 0x153108; with +0x48 set the game first asks the message "GameMessageActiv..." 0x692670 for
// +0x84 through FindOrCreate_6B4144 0x1F48D0 / FindOrAddByName 0x1F4F58 / Call1F5340Kind1 0x1F4D20, but starts it
// either way). While +0x44 is set: SetGlobal339CEC (0x1D75F8) unless GetWord_339CE8 (0x1D7688) is 1; the messages
// 0x6F8880 / 0x6F8898 add msg->+4->+4 to the time +0x88 and call UpdateSound_153C30 (0x153C30); 0x6F8918 calls
// func_152C98 (0x152C98)(obj, msg->+4->+0xC).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00152fb8 {
PS2X_DECOMP(0x152FB8, HandleMessage_152FB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(msg) == g.ld32(obj + 0x58))
    {
        if (g.ld32(obj + 0x48) != 0)
        {
            g.st32(frame.at(0), 0);
            const uint32_t value = g.ld32(obj + 0x84);
            if (const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u); root != 0)
            {
                if (const uint32_t message = call(rdram, ctx, runtime, 0x1F4F58u, {root, 0x692670u, 0}); message != 0)
                    call(rdram, ctx, runtime, 0x1F4D20u, {message, value, frame.at(0)});
                else
                    setReg(ctx, 4, 0);
            }
            else
                setReg(ctx, 4, 0);
        }
        call(rdram, ctx, runtime, 0x153108u, {obj});
    }
    if (g.ld32(obj + 0x44) == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x1D7688u);
    if (reg64(ctx, 2) != 1)
        call(rdram, ctx, runtime, 0x1D75F8u);
    setReg(ctx, 3, 0x700000u);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 4, id);
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        const uint32_t data = g.ld32(msg + 4);
        ctx->f[1] = g.ldf(data + 4);
        ctx->f[0] = add_s(g.ldf(obj + 0x88), ctx->f[1]);
        g.stf(obj + 0x88, ctx->f[0]);
        call(rdram, ctx, runtime, 0x153C30u, {obj});
        return retVoid(ctx);
    }
    const uint32_t other = g.ld32(0x6F8918u);
    setReg(ctx, 3, other);
    setReg(ctx, 2, 0x700000u);
    if (id != other)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x152C98u, {obj, g.ld32(g.ld32(msg + 4) + 0xC)});
    retVoid(ctx);
}
} // namespace fn_00152fb8

// ===== 0x153108 Start_153108 (was 00153108_Start_153108.cpp) =====
// 0x153108 Start_153108(obj): func_152B60 (0x152B60)(obj), obj->+0x44 = 1, 0x3385F4 = 1, 0x3385F8 = 0x3385FC = 0,
// SetGlobal339CEC (0x1D75F8)(0x340000...), plays the sound ref 0x6B46C8 (NotifyAndRelease 0x1FF460 with the stack
// pair {ref, &zero word}) when it is not the empty ref 0x701A70 and is live, clears obj->+0x88, and with obj->+0x48
// set passes obj->+0x84 to the message "GameMessageActiv..." 0x692670 (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName 0x1F4F58 with 1, Call1F5080Mode1Ref 0x1F4BB8 with 1). Then plays the refs 0x6B4348 and 0x6CBCC8.
#include "ps2x_decomp.h"
namespace fn_00153108 {
PS2X_DECOMP(0x153108, Start_153108, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t pair = frame.at(0), zero = frame.at(0x10);
    call(rdram, ctx, runtime, 0x152B60u);
    g.st32(obj + 0x44, 1);
    g.st32(0x3385F4u, 1);
    g.st32(0x3385FCu, 0);
    g.st32(0x3385F8u, 0);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x1D75F8u, {0x340000u, 0x340000u});
    // a sound ref: played when it is not the empty one and is live. refInA1: the game loads the ref into a1 (else
    // a0); a0 becomes the pair once the ref is not the empty one.
    const auto play = [&](uint32_t holder, bool refInA1, uint32_t second) {
        const uint32_t ref = g.ld32(holder), empty = g.ld32(0x701A70u);
        setReg(ctx, 3, empty);
        setReg(ctx, refInA1 ? 5 : 4, ref);
        if (ref == empty)
            return;
        if (refInA1)
            setReg(ctx, 4, pair);
        setReg(ctx, 2, g.ld32(ref));
        if (g.ld32(ref) == 0)
            return;
        g.st32(pair, ref);
        g.st32(pair + 4, second);
        setReg(ctx, 4, pair);
        call(rdram, ctx, runtime, 0x1FF460u);
    };
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 6, zero);
    g.st32(zero, 0);
    play(0x6B46C8u, true, zero);
    const uint32_t flag = g.ld32(obj + 0x48);
    g.st32(obj + 0x88, 0);
    if (flag != 0)
    {
        const uint32_t value = g.ld32(obj + 0x84);
        if (const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u); root != 0)
        {
            if (const uint32_t message = call(rdram, ctx, runtime, 0x1F4F58u, {root, 0x692670u, 1}); message != 0)
                call(rdram, ctx, runtime, 0x1F4BB8u, {message, value, 1});
            else
                setReg(ctx, 4, 0);
        }
        else
            setReg(ctx, 4, 0);
    }
    play(0x6B4348u, false, 0);
    setReg(ctx, 2, 0x6D0000u);
    play(0x6CBCC8u, true, 0);
    retVoid(ctx);
}
} // namespace fn_00153108

// ===== 0x153238 Stop_153238 (was 00153238_Stop_153238.cpp) =====
// 0x153238 Stop_153238(obj): releases the refs 0x6B4350 and 0x6CBCD0 when live (NotifyAndRelease (0x1FF460)
// ({ref, 0})), calls obj's done callback +0xC4(obj, +0xC8, mode: 0 without +0xA4, else 1 / 2 by +0x9C), releases
// 0x6F8880, 0x6F8898 and 0x6F8918 from the holder obj+0x38 (ReleaseRef (0x1FEC30)), clears obj+0x44 and 0x3385F4,
// calls ClearIfZero_339CEC (0x1D75D8), stops the sounds obj+0x60 and, with +0xA4, +0x8C / +0x94 by +0x9C
// (StopSoundGetResult_153F28 (0x153F28)(sound, 0)), and releases the ref 0x6B46C8 when live with {ref, &1}.
#include "ps2x_decomp.h"
namespace fn_00153238 {
PS2X_DECOMP(0x153238, Stop_153238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t box = frame.at(0), one = frame.at(0x10);
    constexpr uint32_t kEmptyRef = 0x701A70u;
    for (uint32_t slot : {0x6B4350u, 0x6CBCD0u})
    {
        const uint32_t ref = g.ld32(slot);
        if (ref != g.ld32(kEmptyRef) && g.ld32(ref) != 0)
        {
            g.st32(box, ref);
            g.st32(box + 4, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {box});
        }
    }
    const uint32_t done = g.ld32(obj + 0xC4);
    if (done != 0)
    {
        uint32_t mode = 0;
        if (g.ld32(obj + 0xA4) != 0)
            mode = g.ld32(obj + 0x9C) != 0 ? 1u : 2u;
        setReg(ctx, 7, done);
        call(rdram, ctx, runtime, done, {obj, g.ld32(obj + 0xC8), mode});
    }
    const uint32_t holder = obj + 0x38;
    for (uint32_t ref : {0x6F8880u, 0x6F8898u, 0x6F8918u})
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, ref});
    g.st32(obj + 0x44, 0);
    g.st32(0x3385F4u, 0);
    call(rdram, ctx, runtime, 0x1D75D8u);
    call(rdram, ctx, runtime, 0x153F28u, {obj + 0x60, 0});
    if (g.ld32(obj + 0xA4) != 0)
        call(rdram, ctx, runtime, 0x153F28u, {g.ld32(obj + 0x9C) != 0 ? obj + 0x8C : obj + 0x94, 0});
    g.st32(one, 1);
    const uint32_t ref = g.ld32(0x6B46C8u);
    if (ref == g.ld32(kEmptyRef))
        return ret(ctx, 0x6B0000u);
    if (g.ld32(ref) == 0)
        return ret(ctx, 0u);
    g.st32(box, ref);
    g.st32(box + 4, one);
    call(rdram, ctx, runtime, 0x1FF460u, {box});
    retVoid(ctx);
}
} // namespace fn_00153238

// ===== 0x1533A0 ToggleSound_1533A0 (was 001533a0_ToggleSound_1533A0.cpp) =====
// 0x1533A0 ToggleSound_1533A0(obj): when obj->+0xA4 is set: with +0x70 and +0x9C both 0 it sets +0x9C = 1 and stops
// the sound handle at the word 0x6B43A0, otherwise the one at 0x6B43B0 (func_1FF460 (0x1FF460)(&{handle, 0}); not
// the "none" handle 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"
namespace fn_001533a0 {
PS2X_DECOMP(0x1533A0, ToggleSound_1533A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    if (g.ld32(obj + 0xA4) == 0)
        return ret(ctx, 0);
    if (g.ld32(obj + 0x70) == 0 && g.ld32(obj + 0x9C) == 0)
    {
        g.st32(obj + 0x9C, 1);
        const uint32_t handle = g.ld32(0x6B43A0u), none = g.ld32(0x701A70u);
        setReg(ctx, 4, handle);
        if (handle == none)
            return ret(ctx, none);
        if (g.ld32(handle) == 0)
            return ret(ctx, 0);
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        return retVoid(ctx);
    }
    const uint32_t handle = g.ld32(0x6B43B0u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, handle);
    if (handle == g.ld32(0x701A70u))
        return ret(ctx, 0x6B0000u);
    if (g.ld32(handle) == 0)
        return ret(ctx, 0);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    retVoid(ctx);
}
} // namespace fn_001533a0

// ===== 0x153450 StopSound_153450 (was 00153450_StopSound_153450.cpp) =====
// 0x153450 StopSound_153450(obj): when obj->+0xA4 is set, stops one sound handle (func_1FF460 (0x1FF460)(&{handle,
// 0}); not the "none" handle 0x701A70 or when handle->+0 is 0): the word 0x6B43A8 when obj->+0x70 is 0 and +0x9C
// is set (which is cleared), else the word 0x6B43B0
#include "ps2x_decomp.h"
namespace fn_00153450 {
PS2X_DECOMP(0x153450, StopSound_153450, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    if (g.ld32(obj + 0xA4) == 0)
        return ret(ctx, 0);
    uint32_t slot = 0x6B43B0u;
    if (g.ld32(obj + 0x70) == 0 && g.ld32(obj + 0x9C) != 0)
    {
        g.st32(obj + 0x9C, 0);
        slot = 0x6B43A8u;
    }
    const uint32_t handle = g.ld32(slot);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, handle);
    if (handle == g.ld32(0x701A70u))
        return ret(ctx, 0x6B0000u);
    if (g.ld32(handle) == 0)
        return ret(ctx, 0);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    retVoid(ctx);
}
} // namespace fn_00153450

// ===== 0x1534F0 ReadRecords_1534F0 (was 001534f0_ReadRecords_1534F0.cpp) =====
// 0x1534F0 ReadRecords_1534F0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF000)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x692690): type 0 AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x58, data, 0), types 1 / 5 / 6
// Call1FEB08Then1FE690 (0x1FF380)(obj+0x60 / +0x8C / +0x94, data, 0), type 2 keeps DuplicateString (0x206D58)
// (data, 0) in obj+0x84, types 3 / 4 / 7 / 8 copy the data word to obj+0x48 / +0xA4 / +0x50 / +0xA8, type 9 keeps
// "data word is set" in obj+0xBC. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_001534f0 {
PS2X_DECOMP(0x1534F0, ReadRecords_1534F0, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF000u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x58, data, 0}); break;
        case 1: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x60, data, 0}); break;
        case 2: g.st32(obj + 0x84, call(rdram, ctx, runtime, 0x206D58u, {data, 0})); break;
        case 3: g.st32(obj + 0x48, g.ld32(data)); break;
        case 4: g.st32(obj + 0xA4, g.ld32(data)); break;
        case 5: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x8C, data, 0}); break;
        case 6: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x94, data, 0}); break;
        case 7: g.st32(obj + 0x50, g.ld32(data)); break;
        case 8: g.st32(obj + 0xA8, g.ld32(data)); break;
        case 9: g.st32(obj + 0xBC, g.ld32(data) != 0 ? 1u : 0u); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001534f0

// ===== 0x153668 FileStatics_153668 (was 00153668_FileStatics_153668.cpp) =====
// 0x153668 FileStatics_153668(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF000 = func_1FC9A8 (0x1FC9A8)(0x692720) and the
// pool
// at 0x6BF008 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x692720, func_1536E8 (0x1536E8), 0xCC));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00153668 {
PS2X_DECOMP(0x153668, FileStatics_153668, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF000u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x692720u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF008u, 0x692720u, 0x1536E8u, 0xCC});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF008u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00153668

// ===== 0x1536E8 Create_1536E8 (was 001536e8_Create_1536E8.cpp) =====
// 0x1536E8 Create_1536E8(arg): factory: allocates 0xCC bytes (0x2023C0(0xCC, 2)), builds the object in them
// (Construct_1537A0(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_001536e8 {
PS2X_DECOMP(0x1536E8, Create_1536E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0xCCu);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0xCC bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1537A0u, {}); // Construct_1537A0(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_001536e8

// ===== 0x153738 Construct_153738 (was 00153738_Construct_153738.cpp) =====
// 0x153738 Construct_153738(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6926B8 and +0x34 = 0x6926D8, each member at 0x58, 0x60, 0x8C, 0x94 set up with func_1FEF98
// (0x1FEF98), then ResetState153808 (0x153808)(obj);
// returns obj
#include "ps2x_decomp.h"
namespace fn_00153738 {
PS2X_DECOMP(0x153738, Construct_153738, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6926B8u);
    g.st32(o + 0x34, 0x6926D8u);
    for (uint32_t at : {0x58u, 0x60u, 0x8Cu, 0x94u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    call(rdram, ctx, runtime, 0x153808u, {o});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00153738

// ===== 0x1537A0 Construct_1537A0 (was 001537a0_Construct_1537A0.cpp) =====
// 0x1537A0 Construct_1537A0(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6926B8 and +0x34 = 0x6926D8, each member at 0x58, 0x60, 0x8C, 0x94 set up with func_1FEF98
// (0x1FEF98), then ResetState153808 (0x153808)(obj);
// returns obj
#include "ps2x_decomp.h"
namespace fn_001537a0 {
PS2X_DECOMP(0x1537A0, Construct_1537A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6926B8u);
    g.st32(o + 0x34, 0x6926D8u);
    for (uint32_t at : {0x58u, 0x60u, 0x8Cu, 0x94u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    call(rdram, ctx, runtime, 0x153808u, {o});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001537a0

// ===== 0x153808 ResetState153808 (was 00153808_ResetState153808.cpp) =====
// 0x153808 ResetState153808(obj): resets a block of fields of obj (0 mostly, +0x9C = 1, +0xA8 = 3, +0xBC = 1) and the
// words at 0x3385EC / 0x3385F0; returns 3.
#include "ps2x_decomp.h"
namespace fn_00153808 {
PS2X_DECOMP(0x153808, ResetState153808, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x7C, 0);
    g.st32(obj + 0x84, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x88, 0);
    g.st32(obj + 0x9C, 1);
    g.st32(obj + 0xA4, 0);
    g.st32(0x3385ECu, 0);
    g.st32(0x3385F0u, 0);
    g.st32(obj + 0xA8, 3);
    g.st32(obj + 0xBC, 1);
    g.st32(obj + 0xC0, 0);
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0xC4, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x70, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x4C, 0);
    ret(ctx, 3);
}
} // namespace fn_00153808

// ===== 0x153870 Destruct_153870 (was 00153870_Destruct_153870.cpp) =====
// 0x153870 Destruct_153870(obj, flags): vtables 0x6926B8 (+0x3C) / 0x6926D8 (+0x34), unregisters +0x38 from +0x58
// (ReleaseRef 0x1FEC30; func_1FEB08 0x1FEB08 on +0x58, +0x60, +0x8C, +0x94), clears 0x3385F4 when +0x44 is set,
// deletes +0x84 and +0x80 (OperatorDelete 0x2022E0), calls Register3_153A00 (0x153A00)(obj), deletes the refs
// (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00153870 {
PS2X_DECOMP(0x153870, Destruct_153870, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    g.st32(obj + 0x3C, 0x6926B8u);
    g.st32(obj + 0x34, 0x6926D8u);
    setReg(ctx, 2, 0x6926B8u);
    setReg(ctx, 3, 0x6926D8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x58});
    for (uint32_t off : {0x58u, 0x60u, 0x8Cu, 0x94u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    if (g.ld32(obj + 0x44) != 0)
        g.st32(0x3385F4u, 0);
    if (const uint32_t block = g.ld32(obj + 0x84); block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0x84, 0);
    }
    if (const uint32_t block = g.ld32(obj + 0x80); block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0x80, 0);
    }
    call(rdram, ctx, runtime, 0x153A00u, {obj});
    for (uint32_t off : {0x94u, 0x8Cu, 0x60u, 0x58u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00153870

// ===== 0x153998 Refresh_153998 (was 00153998_Refresh_153998.cpp) =====
// 0x153998 Refresh_153998(obj): unless obj->+0x4C is set or obj->+0x84 is 0: +0x7C = func_1F3648
// (0x1F3648)(obj->+0x84,
// 1), and when that is 0, +0x7C = +0x80 = func_206EA8 (0x206EA8)(obj->+0x84, 0, 0); always ends with +0x78 = +0x74 =
// 0
#include "ps2x_decomp.h"
namespace fn_00153998 {
PS2X_DECOMP(0x153998, Refresh_153998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x4C));
    if (g.ld32(obj + 0x4C) == 0 && g.ld32(obj + 0x84) != 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(obj + 0x84), 1});
        g.st32(obj + 0x7C, r);
        if (r == 0)
        {
            const uint32_t h = call(rdram, ctx, runtime, 0x206EA8u, {g.ld32(obj + 0x84), 0, 0});
            g.st32(obj + 0x7C, h);
            g.st32(obj + 0x80, h);
        }
    }
    g.st32(obj + 0x78, 0);
    g.st32(obj + 0x74, 0);
    retVoid(ctx);
}
} // namespace fn_00153998

// ===== 0x153A00 Register3_153A00 (was 00153a00_Register3_153A00.cpp) =====
// 0x153A00 Register3_153A00(obj): func_1FEC30 (0x1FEC30)(obj + 0x38, x) for x = 0x6F8880, 0x6F8898, 0x6F8918
#include "ps2x_decomp.h"
namespace fn_00153a00 {
PS2X_DECOMP(0x153A00, Register3_153A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t list = arg(ctx, 0) + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8918u});
    retVoid(ctx);
}
} // namespace fn_00153a00

// ===== 0x153A50 DrawKindAPanel_153A50 (was 00153a50_DrawKindAPanel_153A50.cpp) =====
// 0x153A50 DrawKindAPanel(alpha f12): takes the kind-10 draw object (GetByKind_1B33F8), sets byte 1 of its +0x50
// word to 0x33, calls the hook at [0x730FE8] (1, its first word, the new +0x50 word), then builds a 32 x 20 quad at
// (408, 420) from the string table 0x3385E8 (0x1B38A8: f16 = [0x730FE0], f17 = alpha, f18 = 0, f19 = 1, the stack
// words 1 and -1) into a buffer on the stack and draws it (CallHook730FF8_4 0x1B3FE0, 4).
#include "ps2x_decomp.h"
namespace fn_00153a50 {
PS2X_DECOMP(0x153A50, DrawKindAPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float alpha = ctx->f[12];
    const Frame frame(ctx, 0x140);
    const uint32_t sp = frame.at(0);
    g.stf(frame.at(0x130), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x110)), &ctx->r[31], 8);
    constexpr uint32_t kDraw = 0x730FD8u;

    setReg(ctx, 4, 0xAu);
    call(rdram, ctx, runtime, 0x1B33F8u, {}); // GetByKind_1B33F8
    const uint32_t object = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t flags = (g.ld32(object + 0x50u) & 0xFFFF00FFu) | 0x3300u;
    const uint32_t first = g.ld32(object);
    g.st32(object + 0x50u, flags);
    setReg64(ctx, 6, sext(flags));
    setReg64(ctx, 5, sext(first));
    setReg(ctx, 4, 1u);
    call(rdram, ctx, runtime, g.ld32(kDraw + 0x10u), {});

    ctx->f[17] = alpha;
    ctx->f[16] = g.ldf(kDraw + 8u);
    ctx->f[12] = 408.0f;
    ctx->f[13] = 420.0f;
    ctx->f[14] = 32.0f;
    ctx->f[15] = 20.0f;
    ctx->f[18] = 0.0f;
    ctx->f[19] = 1.0f;
    g.stf(sp, 1.0f);
    g.stf(sp + 8u, -1.0f);
    setReg(ctx, 4, sp + 0x10u);
    setReg(ctx, 5, 0x3385E8u);
    setReg(ctx, 6, 0u);
    call(rdram, ctx, runtime, 0x1B38A8u, {});
    setReg(ctx, 4, sp + 0x10u);
    setReg(ctx, 5, 4u);
    call(rdram, ctx, runtime, 0x1B3FE0u, {}); // CallHook730FF8_4

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x120)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x110)), 8);
    ctx->f[20] = g.ldf(frame.at(0x130));
    retVoid(ctx);
}
} // namespace fn_00153a50

// ===== 0x153B18 PlaceText_153B18 (was 00153b18_PlaceText_153B18.cpp) =====
// 0x153B18 PlaceText_153B18(obj): when +0xA4 is set, measures the text 0x3385EC of the font obj->+0x68 at size 14
// (Call2175B8Then215DD8 (0x2174A8), width in f0) and draws it right-aligned at (256 - width - 30, 423) with the colour
// 0x3385D8 (0x3385E0 when +0x9C is 0), then the text 0x3385F0 at (286, 423) with the other colour (func_2172B0
// (0x2172B0)(font, text, &pos, colour), size 14 in f12).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00153b18 {
PS2X_DECOMP(0x153B18, PlaceText_153B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t pos = frame.at(0);
    if (g.ld32(obj + 0xA4) == 0)
        return ret(ctx, 0u);
    const float size = 14.0f;
    ctx->f[13] = 0.0f;
    ctx->f[12] = size;
    call(rdram, ctx, runtime, 0x2174A8u, {g.ld32(obj + 0x68), g.ld32(0x3385ECu)});
    const float width = ctx->f[0];
    call(rdram, ctx, runtime, 0x3124F4u, {pos, 0, 8});
    const float x = sub_s(sub_s(256.0f, width), 30.0f);
    ctx->f[0] = 30.0f;
    ctx->f[1] = 423.0f;
    g.stf(pos + 4, 423.0f);
    g.stf(pos, x);
    const bool off = g.ld32(obj + 0x9C) == 0;
    const uint32_t first = off ? 0x3385E0u : 0x3385D8u, second = off ? 0x3385D8u : 0x3385E0u;
    ctx->f[12] = size;
    call(rdram, ctx, runtime, 0x2172B0u, {g.ld32(obj + 0x68), g.ld32(0x3385ECu), pos, first});
    ctx->f[0] = 286.0f;
    setReg(ctx, 2, 0x340000u);
    g.stf(pos, 286.0f);
    ctx->f[12] = size;
    call(rdram, ctx, runtime, 0x2172B0u, {g.ld32(obj + 0x68), g.ld32(0x3385F0u), pos, second});
    retVoid(ctx);
}
} // namespace fn_00153b18

// ===== 0x153C30 UpdateSound_153C30 (was 00153c30_UpdateSound_153C30.cpp) =====
// 0x153C30 UpdateSound_153C30(obj): asks the sound handle at 0x6CBDA8 for its state ({handle, 0} on the stack to
// NotifyAndRelease (0x1FF460), unless it is the null one at 0x701A70 or empty; the answer comes back in the second
// word), keeps it at obj+0x54 and acts on the bits newly set: unless func_153D20 (0x153D20)(obj) says no, 4 runs
// ToggleSound_1533A0 (0x1533A0) and 8 StopSound_153450 (0x153450); 0x20 runs Update_153E38 (0x153E38) once the
// float +0x88 is at least 0.1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00153c30 {
PS2X_DECOMP(0x153C30, UpdateSound_153C30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    const uint32_t pair = frame.at(0), handle = g.ld32(0x6CBDA8u);
    g.st32(pair, handle);
    g.st32(pair + 4, 0);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    const uint32_t state = g.ld32(pair + 4), old = g.ld32(obj + 0x54);
    g.st32(obj + 0x54, state);
    const uint32_t risen = state & ~old;
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x153D20u);
    const uint64_t refused = reg64(ctx, 2);
    for (const auto &[bit, fn] : {std::pair{4u, 0x1533A0u}, std::pair{8u, 0x153450u}})
    {
        if ((risen & bit) && refused == 0)
        {
            setReg64(ctx, 4, objWhole);
            call(rdram, ctx, runtime, fn);
        }
    }
    if ((risen & 0x20) == 0)
        return ret(ctx, 0u);
    ctx->f[1] = g.ldf(obj + 0x88);
    ctx->f[0] = fbits(0x3DCCCCCDu);
    if (!setCC(ctx, le_s(ctx->f[0], ctx->f[1])))
        return ret(ctx, 0x20u);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x153E38u);
    retVoid(ctx);
}
} // namespace fn_00153c30

// ===== 0x153D20 EdgeSounds_153D20 (was 00153d20_EdgeSounds_153D20.cpp) =====
// 0x153D20 EdgeSounds_153D20(obj): watches the stick value at 0x338600: going above 0.5 (while 0x3385F8 is clear)
// sets 0x3385F8 and calls ToggleSound_1533A0 (0x1533A0)(obj); going below -0.5 (while 0x3385FC is clear) sets
// 0x3385FC and calls StopSound_153450 (0x153450)(obj). Returns 1 when it did one of those; otherwise it clears each
// flag again once the value is back inside (below 0.5 / above -0.5) and returns 0.

// PS2RECOMP-QUIRK: the c.lt.s compares follow IEEE rules (NaN, Inf, denormals) where the EE has none (see upper_fpu.h
// and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00153d20 {
PS2X_DECOMP(0x153D20, EdgeSounds_153D20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    uint32_t fired = 0;
    ctx->f[1] = 0.5f;
    ctx->f[0] = g.ldf(0x338600u);
    if (lt_s(0.5f, ctx->f[0]))
    {
        const uint32_t up = g.ld32(0x3385F8u);
        ctx->f[1] = g.ldf(0x338600u);
        if (up == 0)
        {
            fired = 1;
            g.st32(0x3385F8u, 1);
            call(rdram, ctx, runtime, 0x1533A0u);
            ctx->f[1] = g.ldf(0x338600u);
        }
    }
    else
        ctx->f[1] = g.ldf(0x338600u);
    ctx->f[0] = -0.5f;
    if (lt_s(ctx->f[1], -0.5f) && g.ld32(0x3385FCu) == 0)
    {
        fired = 1;
        g.st32(0x3385FCu, 1);
        call(rdram, ctx, runtime, 0x153450u, {obj});
    }
    if (fired != 0)
        return ret(ctx, fired);
    if (g.ld32(0x3385F8u) != 0)
    {
        ctx->f[1] = g.ldf(0x338600u);
        ctx->f[0] = 0.5f;
        if (lt_s(ctx->f[1], 0.5f))
            g.st32(0x3385F8u, 0);
    }
    else
        ctx->f[1] = g.ldf(0x338600u);
    if (g.ld32(0x3385FCu) != 0)
    {
        ctx->f[1] = g.ldf(0x338600u);
        ctx->f[0] = -0.5f;
        if (lt_s(-0.5f, ctx->f[1]))
            g.st32(0x3385FCu, 0);
    }
    else
        ctx->f[1] = g.ldf(0x338600u);
    ret(ctx, 0u);
}
} // namespace fn_00153d20

// ===== 0x153E38 Update_153E38 (was 00153e38_Update_153E38.cpp) =====
// 0x153E38 Update_153E38(obj): only in game state 0x1B (world 0x339168 ->+0x150). With a pending value obj->+0x70:
// +0x6C = it and +0x78 += +0xA8 (returned). Otherwise, when +0xA4 is set, stops the sound handle at the word
// 0x6B43B8 (func_1FF460 (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or when handle->+0 is 0), then
// func_153238 (0x153238)(obj).
#include "ps2x_decomp.h"
namespace fn_00153e38 {
PS2X_DECOMP(0x153E38, Update_153E38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    setReg(ctx, 5, 0x340000u);
    if (const uint32_t notState = g.ld32(g.ld32(0x339168u) + 0x150) ^ 0x1Bu; notState != 0)
        return ret(ctx, notState);
    if (const uint32_t pending = g.ld32(obj + 0x70); pending != 0)
    {
        const uint32_t time = g.ld32(obj + 0x78) + g.ld32(obj + 0xA8);
        g.st32(obj + 0x6C, pending);
        g.st32(obj + 0x78, time);
        return ret(ctx, time);
    }
    if (g.ld32(obj + 0xA4) != 0)
    {
        const uint32_t handle = g.ld32(0x6B43B8u);
        setReg(ctx, 5, handle);
        setReg(ctx, 4, 0x700000u);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x153238u);
    retVoid(ctx);
}
} // namespace fn_00153e38

// ===== 0x153ED0 ResetBuffer_153ED0 (was 00153ed0_ResetBuffer_153ED0.cpp) =====
// 0x153ED0 ResetBuffer_153ED0(obj, a, b): obj->+0x7C = a; frees obj->+0x84 (func_2022E0 (0x2022E0)); then
// obj->+0x50 = b, obj->+0x4C = 1, obj->+0x84 = 0; returns 1
#include "ps2x_decomp.h"
namespace fn_00153ed0 {
PS2X_DECOMP(0x153ED0, ResetBuffer_153ED0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), b = arg(ctx, 2);
    g.st32(obj + 0x7C, arg(ctx, 1));
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x84)});
    g.st32(obj + 0x50, b);
    g.st32(obj + 0x4C, 1);
    g.st32(obj + 0x84, 0);
    ret(ctx, 1);
}
} // namespace fn_00153ed0

// ===== 0x153F18 SetPairC4 (was 00153f18_SetPairC4.cpp) =====
// 0x153F18 SetPairC4(obj, value, value2): obj+0xC8 = b, obj+0xC4 = a.
#include "ps2x_decomp.h"
namespace fn_00153f18 {
PS2X_DECOMP(0x153F18, SetPairC4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2);
    g.st32(obj + 0xC8, value2);
    g.st32(obj + 0xC4, value);
    retVoid(ctx);
}
} // namespace fn_00153f18

// ===== 0x153F28 StopSoundGetResult_153F28 (was 00153f28_StopSoundGetResult_153F28.cpp) =====
// 0x153F28 StopSoundGetResult_153F28(handle, x): sound = handle->+0; unless it is the "none" handle (the
// word at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, x}); returns the second word of that pair
// afterwards
#include "ps2x_decomp.h"
namespace fn_00153f28 {
PS2X_DECOMP(0x153F28, StopSoundGetResult_153F28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u), sound = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, none);
    setReg(ctx, 4, sound);
    g.st32(frame.at(4), arg(ctx, 1));
    g.st32(frame.at(0), sound);
    if (sound != none && g.ld32(sound) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    setReg(ctx, 2, g.ld32(frame.at(4)));
    retVoid(ctx);
}
} // namespace fn_00153f28

// ===== 0x153F70 StaticConstructors_153F70 (was 00153f70_StaticConstructors_153F70.cpp) =====
// 0x153F70 StaticConstructors_153F70(): runs the static constructors of one source file: func_153668 (0x153668)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00153f70 {
PS2X_DECOMP(0x153F70, StaticConstructors_153F70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x153668u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00153f70

// ===== 0x153F90 StaticDestructors_153F90 (was 00153f90_StaticDestructors_153F90.cpp) =====
// 0x153F90 StaticDestructors_153F90(): runs the static destructors of one source file: func_153668 (0x153668)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00153f90 {
PS2X_DECOMP(0x153F90, StaticDestructors_153F90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x153668u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00153f90

// ===== 0x153FB0 DrawTime_153FB0 (was 00153fb0_DrawTime_153FB0.cpp) =====
// 0x153FB0 DrawTime_153FB0(obj): sets nine render states through the function at 0x730FD8+0x10 ((9,2) (2,3) (14,0)
// (6,0) (8,0) (12,1) (7,2) (10,5) (11,6)), splits the seconds obj+0x44 into minutes (floorf (0x26C4A8) of / 60,
// at most 9999999) and the seconds left (stored back in obj+0x44), prints both with 0x6927B8 into a cleared 0x16-byte
// buffer (sprintfWide (0x314E00)) and draws it on the current object (GetCurrent702D34 (0x216EA0)(0)) with the tag
// 0x692850 and the 4-byte text 0x692848 (ApplyWithTag (0x2173B0)(current, text, tag, &style, 0; f12 = 9.0)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00153fb0 {
PS2X_DECOMP(0x153FB0, DrawTime_153FB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    constexpr uint32_t kRenderStates = 0x730FD8u;
    constexpr uint32_t kStates[9][2] = {{9, 2}, {2, 3}, {14, 0}, {6, 0}, {8, 0}, {12, 1}, {7, 2}, {10, 5}, {11, 6}};
    for (const auto &state : kStates)
        call(rdram, ctx, runtime, g.ld32(kRenderStates + 0x10), {state[0], state[1]});
    const uint32_t text = frame.at(0), style = frame.at(0x20);
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x16});
    constexpr float kMinute = 60.0f;
    ctx->f[12] = div_s(g.ldf(obj + 0x44), kMinute);
    call(rdram, ctx, runtime, 0x26C4A8u);
    int32_t minutes = cvtws(ctx->f[0]);
    if (minutes > 9999999)
        minutes = 9999999;
    const float seconds = sub_s(g.ldf(obj + 0x44), mul_s(cvtsw(minutes), kMinute));
    g.stf(obj + 0x44, seconds);
    ctx->f[12] = seconds;
    call(rdram, ctx, runtime, 0x26C4A8u);
    const int32_t wholeSeconds = cvtws(ctx->f[0]);
    std::memcpy(&ctx->f[1], &wholeSeconds, 4);
    call(rdram, ctx, runtime, 0x314E00u, {text, 0x6927B8u, static_cast<uint32_t>(minutes), static_cast<uint32_t>(wholeSeconds)});
    const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0});
    for (uint32_t k = 0; k < 4; ++k)
        g.st8(style + k, g.ld8(0x692848u + k));
    setReg(ctx, 7, style);
    if (current == 0)
        return ret(ctx, 0x690000u);
    ctx->f[12] = 9.0f;
    call(rdram, ctx, runtime, 0x2173B0u, {current, text, 0x692850u, style, 0});
    retVoid(ctx);
}
} // namespace fn_00153fb0

// ===== 0x154148 FileStatics_154148 (was 00154148_FileStatics_154148.cpp) =====
// 0x154148 FileStatics_154148(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the word 0x6BF010 = func_1FC9A8 (0x1FC9A8)(0x692838), func_1FE1A8 (0x1FE1A8)(0x6BF018, 0x692838, 0x1541D8,
// 0x4C), ClearRef (0x1FEF98)(0x6BF020). Teardown: DeletingDtor_1FEFB0 (0x1FEFB0)(0x6BF020, 2), func_1FD730
// (0x1FD730)(0x6BF018, 2).
#include "ps2x_decomp.h"
namespace fn_00154148 {
PS2X_DECOMP(0x154148, FileStatics_154148, ps2x_decomp::Calls)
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
    if (initialize != 0)
    {
        g.st32(0x6BF010u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x692838u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF018u, 0x692838u, 0x1541D8u, 0x4C});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF020u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF020u, 2});
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BF018u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_00154148

// ===== 0x1541D8 New154220_1541D8 (was 001541d8_New154220_1541D8.cpp) =====
// 0x1541D8 New154220_1541D8(owner): allocates 0x4C bytes (func_2023C0 (0x2023C0)(0x4C, 2)),
// constructs it with func_154220 (0x154220)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001541d8 {
PS2X_DECOMP(0x1541D8, New154220_1541D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x4C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x154220u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001541d8

// ===== 0x154220 Construct_154220 (was 00154220_Construct_154220.cpp) =====
// 0x154220 Construct_154220(obj): base constructor Construct_13C168 (0x13C168), +0x48 = 1, +0x44 = 0, vtables
// 0x6927D0 (+0x3C) / 0x6927F0 (+0x34), sets up the ids 0x6BF050 / 0x6BF020 (func_1FE690 (0x1FE690)(id, name 0x692790
// / 0x6927A0, 0)) and registers +0x38 for them and for 0x6BFA18, 0x6BFA20, 0x6F8918 (flags 2) and 0x6F8880
// (Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, id, 0, flags; 0x8000 unless said)). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00154220 {
PS2X_DECOMP(0x154220, Construct_154220, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t listener = obj + 0x38;
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x48, 1);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x6927D0u);
    g.st32(obj + 0x34, 0x6927F0u);
    setReg(ctx, 3, 0x6927D0u);
    setReg(ctx, 2, 0x6927F0u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF050u, 0x692790u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6BF050u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF020u, 0x6927A0u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6BF020u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6BFA18u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6BFA20u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6F8918u, 0, 2});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6F8880u, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_00154220

// ===== 0x154340 Destruct_154340 (was 00154340_Destruct_154340.cpp) =====
// 0x154340 Destruct_154340(obj, flags): puts back the vtables 0x6927D0 (+0x3C) and 0x6927F0 (+0x34); obj's list +0x38
// lets go of the links 0x6BF050 and 0x6BF020 (ReleaseRef (0x1FEC30), func_1FEB08 (0x1FEB08)) and leaves 0x6BFA18,
// 0x6BFA20, 0x6F8918 and 0x6F8880 (ReleaseRef); ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00154340 {
PS2X_DECOMP(0x154340, Destruct_154340, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), links = obj + 0x38;
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x3C, 0x6927D0u);
    g.st32(obj + 0x34, 0x6927F0u);
    for (const uint32_t link : {0x6BF050u, 0x6BF020u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {links, link});
        call(rdram, ctx, runtime, 0x1FEB08u, {link});
    }
    for (const uint32_t list : {0x6BFA18u, 0x6BFA20u, 0x6F8918u, 0x6F8880u})
        call(rdram, ctx, runtime, 0x1FEC30u, {links, list});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00154340

// ===== 0x154428 HandleTimerMessage_154428 (was 00154428_HandleTimerMessage_154428.cpp) =====
// 0x154428 HandleTimerMessage_154428(self, msg): message handler of the timer display: message [0x6BF050] turns it
// off (+0x48 = 0), [0x6BF020] turns it on (+0x48 = 1). Messages [0x6F8880] and [0x6F8918] with data (msg+4):
// [0x6F8880] sets +0x44 to GetFloat6BF9A0(0x10); [0x6F8918] draws the time (DrawTime_153FB0(self, data+0xC)) when
// it is on.
#include "ps2x_decomp.h"
namespace fn_00154428 {
PS2X_DECOMP(0x154428, HandleTimerMessage_154428, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    setReg(ctx, 3, 0x6C0000u);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg(ctx, 2, g.ld32(0x6BF050u));
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    setReg64(ctx, 16, selfReg);
    if (id == g.ld32(0x6BF050u))
    {
        g.st32(self + 0x48u, 0u);
        return finish();
    }
    setReg(ctx, 2, 0x6C0000u);
    setReg(ctx, 3, g.ld32(0x6BF020u));
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6BF020u))
    {
        setReg(ctx, 2, 1u);
        g.st32(self + 0x48u, 1u);
        return finish();
    }
    const uint32_t setId = g.ld32(0x6F8880u);
    setReg(ctx, 4, setId);
    setReg(ctx, 2, 0x700000u);
    if (id != setId)
    {
        setReg(ctx, 3, g.ld32(0x6F8918u));
        if (id != g.ld32(0x6F8918u))
            return finish();
    }
    const uint32_t data = g.ld32(msg + 4u);
    setReg(ctx, 5, data);
    if (data == 0)
        return finish();
    if (id != setId)
    {
        setReg(ctx, 2, g.ld32(self + 0x48u));
        if (g.ld32(self + 0x48u) == 0)
            return finish();
        setReg(ctx, 5, g.ld32(data + 0xCu));
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x153FB0u, {}); // DrawTime_153FB0(self, data+0xC)
        return finish();
    }
    setReg(ctx, 4, 0x10u);
    call(rdram, ctx, runtime, 0x17E428u, {}); // GetFloat6BF9A0(0x10)
    g.stf(self + 0x44u, ctx->f[0]);
    finish();
}
} // namespace fn_00154428

// ===== 0x1544D0 Call13BF68_1544D0 (was 001544d0_Call13BF68_1544D0.cpp) =====
// 0x1544D0 Call13BF68_1544D0(a0, a1, a2, a3): func_13BF68 (0x13BF68) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_001544d0 {
PS2X_DECOMP(0x1544D0, Call13BF68_1544D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13BF68u);
    retVoid(ctx);
}
} // namespace fn_001544d0

// ===== 0x1544F0 StaticConstructors_1544F0 (was 001544f0_StaticConstructors_1544F0.cpp) =====
// 0x1544F0 StaticConstructors_1544F0(): runs the static constructors of one source file: func_154148 (0x154148)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001544f0 {
PS2X_DECOMP(0x1544F0, StaticConstructors_1544F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x154148u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001544f0

// ===== 0x154510 StaticDestructors_154510 (was 00154510_StaticDestructors_154510.cpp) =====
// 0x154510 StaticDestructors_154510(): runs the static destructors of one source file: func_154148 (0x154148)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00154510 {
PS2X_DECOMP(0x154510, StaticDestructors_154510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x154148u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00154510

// ===== 0x154530 Construct_154530 (was 00154530_Construct_154530.cpp) =====
// 0x154530 Construct_154530(obj): the base Construct_13C168 (0x13C168), then this class's fields: clears the words at
// +0x44, +0x9C, +0xA0, +0xA8..+0xB0, +0xDC, +0xE0, +0xF0..+0x108, sets the tables +0x3C = 0x692978 and +0x34 =
// 0x692998, the colours +0xE4 / +0xE8 to 0xFFFFFFFF (memset (0x3124F4)) with +0xEC a copy of +0xE4, clears the
// blocks +0x74 / +0x88 (0x14), +0x4C (0x28), +0xB4 / +0xC0 / +0xD0 (0xC), sets +0xCC = 4/3 and +0xF4 = 5.0, names four
// refs (func_1FE690 (0x1FE690): 0x6B46D0, 0x6B46D8, 0x6B46E0 with 0x6928E0, and 0x6BF050) and adds each to the
// ref list +0x38 (Call1FECD8IfNot701A70 (0x1FF260)(+0x38, ref, 0, 0x8000)), and makes the helper at +0xA4
// (SetVtable6929E0 (0x156790)(func_2023C0 (0x2023C0)(4, 2))). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00154530 {
PS2X_DECOMP(0x154530, Construct_154530, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    for (uint32_t off : {0x44u, 0x9Cu, 0xA0u, 0xA8u, 0xACu, 0xB0u, 0xDCu, 0xE0u, 0xF0u, 0xF4u, 0xF8u, 0xFCu, 0x100u, 0x104u,
                         0x108u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x692978u);
    g.st32(obj + 0x34, 0x692998u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xE4, 0xFF, 4});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xE8, 0xFF, 4});
    g.st32(obj + 0xEC, g.ld32(obj + 0xE4));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x74, 0, 0x14});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x88, 0, 0x14});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x4C, 0, 0x28});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xB4, 0, 0xC});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xC0, 0, 0xC});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xD0, 0, 0xC});
    g.stf(obj + 0xCC, 4.0f / 3.0f); // 0x3FAAAAAB
    g.stf(obj + 0xF4, 5.0f);

    const uint32_t refs = obj + 0x38;
    const auto addRef = [&](uint32_t ref, uint32_t name, uint32_t group) {
        call(rdram, ctx, runtime, 0x1FE690u, {ref, name, group});
        call(rdram, ctx, runtime, 0x1FF260u, {refs, ref, 0, 0x8000});
    };
    addRef(0x6B46D0u, 0x6928C0u, 0x6928E0u);
    addRef(0x6B46D8u, 0x6928E8u, 0x6928E0u);
    addRef(0x6B46E0u, 0x692908u, 0x6928E0u);
    addRef(0x6BF050u, 0x692928u, 0);
    const uint32_t helper = call(rdram, ctx, runtime, 0x2023C0u, {4, 2});
    g.st32(obj + 0xA4, call(rdram, ctx, runtime, 0x156790u, {helper}));
    ret(ctx, obj);
}
} // namespace fn_00154530

// ===== 0x154758 Destruct_154758 (was 00154758_Destruct_154758.cpp) =====
// 0x154758 Destruct_154758(obj, flags): sets the vtables obj+0x34 = 0x692998 and obj+0x3C = 0x692978, releases the
// static refs 0x6B46D0 / 0x6B46D8 / 0x6B46E0 / 0x6BF050 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and clears
// them (func_1FEB08 (0x1FEB08)); when +0xA8 is set clears it and releases 0x6F8880 / 0x6F8918; destroys the object
// +0xA4 through its vtable (+0xC at this + the half +8, mode 3) and clears it; drops one use (+0x54) of each of the
// objects +0xF8 / +0x104 / +0xFC / +0x100; ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00154758 {
PS2X_DECOMP(0x154758, Destruct_154758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const uint32_t holder = obj + 0x38;
    g.st32(obj + 0x34, 0x692998u);
    g.st32(obj + 0x3C, 0x692978u);
    for (uint32_t ref : {0x6B46D0u, 0x6B46D8u, 0x6B46E0u, 0x6BF050u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, ref});
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    }
    if (g.ld32(obj + 0xA8) != 0)
    {
        g.st32(obj + 0xA8, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8918u});
    }
    const uint32_t owned = g.ld32(obj + 0xA4);
    setReg(ctx, 5, 3);
    if (owned != 0)
    {
        const uint32_t vtable = g.ld32(owned);
        const uint32_t self = owned + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 8))));
        setReg(ctx, 6, owned);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xC), {self, 3});
        g.st32(obj + 0xA4, 0);
    }
    for (uint32_t off : {0xF8u, 0x104u, 0xFCu, 0x100u})
    {
        const uint32_t user = g.ld32(obj + off);
        if (user != 0)
            g.st32(user + 0x54, g.ld32(user + 0x54) - 1);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00154758

// ===== 0x1548E0 SetupDraw_1548E0 (was 001548e0_SetupDraw_1548E0.cpp) =====
// 0x1548E0 SetupDraw_1548E0(obj, view): sets nine render states through the function at 0x730FD8+0x10
// ((9,2) (2,3) (14,0) (6,0) (8,0) (12,1) (7,2) (10,5) (11,6), the pointer read again before each call), then with
// scale = 1.0 / view+0x80 calls func_155960(obj+0xA4's word, obj+0x74, obj+0x4C, obj+0x88, obj+0x9C's word,
// FindCurrentInList48 (0x155240)(obj), obj+0x48's word, obj+0x44's word; stack: the byte obj+0xEF and the words
// obj+0x100 / +0x104 / +0x108; f12 = scale), func_154A30(obj, scale) and func_154C38(obj, scale).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001548e0 {
PS2X_DECOMP(0x1548E0, SetupDraw_1548E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    constexpr uint32_t kRenderStates = 0x730FD8u;
    constexpr uint32_t kStates[9][2] = {{9, 2}, {2, 3}, {14, 0}, {6, 0}, {8, 0}, {12, 1}, {7, 2}, {10, 5}, {11, 6}};
    for (const auto &state : kStates)
        call(rdram, ctx, runtime, g.ld32(kRenderStates + 0x10), {state[0], state[1]});
    ctx->f[0] = g.ldf(view + 0x80);
    const float scale = div_s(1.0f, ctx->f[0]);
    const uint32_t current = call(rdram, ctx, runtime, 0x155240u, {obj});
    const uint32_t flag = g.ld8(obj + 0xEF);
    const uint32_t w100 = g.ld32(obj + 0x100), w104 = g.ld32(obj + 0x104), w108 = g.ld32(obj + 0x108);
    setReg(ctx, 8, g.ld32(obj + 0x9C));
    setReg(ctx, 9, current);
    setReg(ctx, 10, g.ld32(obj + 0x48));
    setReg(ctx, 11, g.ld32(obj + 0x44));
    g.st32(frame.at(0), flag);
    g.st32(frame.at(8), w100);
    g.st32(frame.at(0x10), w104);
    g.st32(frame.at(0x18), w108);
    ctx->f[12] = scale;
    call(rdram, ctx, runtime, 0x155960u, {g.ld32(obj + 0xA4), obj + 0x74, obj + 0x4C, obj + 0x88});
    ctx->f[12] = scale;
    call(rdram, ctx, runtime, 0x154A30u, {obj});
    ctx->f[12] = scale;
    call(rdram, ctx, runtime, 0x154C38u, {obj});
    retVoid(ctx);
}
} // namespace fn_001548e0

// ===== 0x154A30 DrawMarkers_154A30 (was 00154a30_DrawMarkers_154A30.cpp) =====
// 0x154A30 DrawMarkers_154A30(obj, f12 = alpha): builds a cleared 0x100-byte draw block at sp+0x10 (memset
// (0x3124F4)) and the colour {0xDB, 0xBD, 0x6A, obj+0xEF} at sp+0x110, submits obj+0xF8 (Submit_1B4010 (0x1B4010)),
// then draws three 9 x 13 markers with func_1B38A8 (0x1B38A8)(block, colour, 0) (f12-f19 = x, y, 9, 13, the word
// 0x730FE0, alpha, 0, 0; 1.0 at sp+0 / sp+8): at (obj+0xD4, the word 0x6BF038), at (obj+0xD8, 0x6BF038) turned by
// pi, and at (the word 0x6BF044, obj+0xD0) turned by pi/2 (func_1B3490 (0x1B3490)(block, 0) with f12 = the angle),
// each flushed with CallHook730FF8_4 (0x1B3FE0)(block, 4).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00154a30 {
PS2X_DECOMP(0x154A30, DrawMarkers_154A30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float alpha = ctx->f[12];
    const Frame frame(ctx, 0x1C0);
    const uint32_t block = frame.at(0x10), colour = frame.at(0x110), bytes = frame.at(0x120);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0x100});
    call(rdram, ctx, runtime, 0x3124F4u, {bytes, 0, 4});
    const uint8_t a = g.ld8(obj + 0xEF);
    g.st8(bytes + 1, 0xBD);
    g.st8(bytes + 0, 0xDB);
    g.st8(bytes + 3, a);
    g.st8(bytes + 2, 0x6A);
    const uint32_t texture = g.ld32(obj + 0xF8);
    g.st32(colour, g.ld32(bytes));
    call(rdram, ctx, runtime, 0x1B4010u, {texture});
    const auto marker = [&](uint32_t xAt, uint32_t yAt) {
        ctx->f[12] = g.ldf(xAt);
        ctx->f[13] = g.ldf(yAt);
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[14] = 9.0f;
        ctx->f[15] = 13.0f;
        ctx->f[17] = alpha;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(frame.at(0), 1.0f);
        g.stf(frame.at(8), 1.0f);
        call(rdram, ctx, runtime, 0x1B38A8u, {block, colour, 0});
    };
    const auto turn = [&](uint32_t angle) {
        ctx->f[12] = fbits(angle);
        ctx->f[13] = 0.0f;
        ctx->f[14] = 0.0f;
        call(rdram, ctx, runtime, 0x1B3490u, {block, 0});
    };
    marker(obj + 0xD4, 0x6BF038u);
    call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4});
    marker(obj + 0xD8, 0x6BF038u);
    turn(0x40490FDAu); // pi
    call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4});
    marker(0x6BF044u, obj + 0xD0);
    turn(0x3FC90FDAu); // pi / 2
    (static_cast<void>(call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4})), retVoid(ctx));
}
} // namespace fn_00154a30

// ===== 0x154C38 DrawFrame_154C38 (was 00154c38_DrawFrame_154C38.cpp) =====
// 0x154C38 DrawFrame_154C38(obj, f12 = alpha): builds a cleared 0x100-byte draw block at sp+0x10 (memset (0x3124F4))
// and the colour {0xFF, 0xFF, 0xFF, obj+0xEF} at sp+0x110, submits obj+0xFC (Submit_1B4010 (0x1B4010)), then draws
// two 8 x 52 bars at the box 0x692A28 (x - 1, y - 1) and (x + w + 1 - 8, y - 1) with func_1B38A8 (0x1B38A8)(block,
// colour, 0) (f12-f19 = x, y, 8, 52, the word 0x730FE0, alpha, 0, 0; 1.0 at sp+0 / sp+8), each flushed with
// CallHook730FF8_4 (0x1B3FE0)(block, 4) (the second after func_1B3490 (0x1B3490)(block, 0) with f12 = pi, f13 =
// f14 = 0).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00154c38 {
PS2X_DECOMP(0x154C38, DrawFrame_154C38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float alpha = ctx->f[12];
    const Frame frame(ctx, 0x1B0);
    const uint32_t block = frame.at(0x10), colour = frame.at(0x110), bytes = frame.at(0x120);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0x100});
    call(rdram, ctx, runtime, 0x3124F4u, {bytes, 0, 4});
    const float x = g.ldf(0x692A28u);
    ctx->f[0] = g.ldf(0x692A30u);
    const float left = sub_s(x, 1.0f);
    g.st8(bytes + 2, 0xFF);
    float right = add_s(x, ctx->f[0]);
    g.st8(bytes + 3, g.ld8(obj + 0xEF));
    const float y0 = g.ldf(0x692A2Cu);
    const uint32_t texture = g.ld32(obj + 0xFC);
    right = add_s(right, 1.0f);
    g.st8(bytes + 0, 0xFF);
    g.st8(bytes + 1, 0xFF);
    const float y = sub_s(y0, 1.0f);
    g.st32(colour, g.ld32(bytes));
    right = sub_s(right, 8.0f);
    call(rdram, ctx, runtime, 0x1B4010u, {texture});
    const auto bar = [&](float at) {
        g.stf(frame.at(0), 1.0f);
        g.stf(frame.at(8), 1.0f);
        ctx->f[12] = at;
        ctx->f[13] = y;
        ctx->f[14] = 8.0f;
        ctx->f[15] = 52.0f;
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = alpha;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        call(rdram, ctx, runtime, 0x1B38A8u, {block, colour, 0});
    };
    bar(left);
    call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4});
    bar(right);
    ctx->f[12] = fbits(0x40490FDAu); // pi
    ctx->f[13] = 0.0f;
    ctx->f[14] = 0.0f;
    call(rdram, ctx, runtime, 0x1B3490u, {block, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4})), retVoid(ctx));
}
} // namespace fn_00154c38
