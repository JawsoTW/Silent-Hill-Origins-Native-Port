// Hand-written game functions 0x1AC890 to 0x1AF8A0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1AC890 AvoidOthers_1AC890
//   0x1ACA80 DoNothing_1ACA80
//   0x1ACA88 InitVtable69B820
//   0x1ACAA0 DeletingDtor_69B820
//   0x1ACAD0 CopyVector_1ACAD0
//   0x1ACB10 MoveInGrid_1ACB10
//   0x1ACCA8 Init69B848
//   0x1ACCE8 Dtor_69B848
//   0x1ACD10 PickAt_1ACD10
//   0x1ACE58 DrawMenu_1ACE58
//   0x1AD328 StepFade_1AD328
//   0x1AD480 CheckDone_1AD480
//   0x1AD510 CheckDoneC8_1AD510
//   0x1AD5A0 LayoutMenu_1AD5A0
//   0x1AD780 CreateNamedSet_1AD780
//   0x1ADB30 OpenWindow_1ADB30
//   0x1ADDB0 UpdateWindows_1ADDB0
//   0x1ADFC8 StaticInit_1ADFC8
//   0x1AE070 Destroy_1AE070
//   0x1AE140 Finish_1AE140
//   0x1AE200 Reload_1AE200
//   0x1AE268 ClearBuffer_1AE268
//   0x1AE2A0 ClearEntries_1AE2A0
//   0x1AE310 AddEntry_1AE310
//   0x1AE3E8 SetFieldC4_1AE3E8
//   0x1AE3F0 SetFloat18
//   0x1AE418 GetFloat14_1AE418
//   0x1AE420 NotifyAll_1AE420
//   0x1AE480 Busy_1AE480
//   0x1AE4C8 DestroyList69B8C0_1AE4C8
//   0x1AE560 GlobalCtors_1AE560
//   0x1AE580 GlobalDtors_1AE580
//   0x1AE5A0 ConstructMenuBase_1AE5A0
//   0x1AE9B0 UseSlot_1AE9B0
//   0x1AEB78 PlaySlotSound_1AEB78
//   0x1AECD8 Clear20_1AECD8
//   0x1AECE0 ReturnSelf_1AECE0
//   0x1AECE8 Nothing_1AECE8
//   0x1AECF0 Return1_1AECF0
//   0x1AED00 Nothing_1AED00
//   0x1AED08 Nothing_1AED08
//   0x1AED10 Nothing_1AED10
//   0x1AED18 ReturnZeroF_1AED18
//   0x1AED28 Set10_1AED28
//   0x1AED30 Nothing_1AED30
//   0x1AED38 Nothing_1AED38
//   0x1AED40 Nothing_1AED40
//   0x1AED48 Nothing_1AED48
//   0x1AED50 Nothing_1AED50
//   0x1AED58 Nothing_1AED58
//   0x1AED60 Nothing_1AED60
//   0x1AED68 Set20_1AED68
//   0x1AED70 Set24_1AED70
//   0x1AED80 FindName_1AED80
//   0x1AEDF0 DestroyList69BBE8_1AEDF0
//   0x1AEEA0 Destroy_1AEEA0
//   0x1AEF80 UpdateFlag14From17E428
//   0x1AEFE0 ForEachChild24_1AEFE0
//   0x1AF040 ForEach_1AF040
//   0x1AF0B0 NotifyChildren_1AF0B0
//   0x1AF120 Attach_1AF120
//   0x1AF170 SetMode15_1AF170
//   0x1AF1A0 AddChild_1AF1A0
//   0x1AF228 SetSlot110
//   0x1AF240 FindReadyItemUp
//   0x1AF2B8 ForEachChild6C_1AF2B8
//   0x1AF310 ResetChildren_1AF310
//   0x1AF388 RestartChildren_1AF388
//   0x1AF418 Message_1AF418
//   0x1AF4C0 CallMemberVirtual_1AF4C0
//   0x1AF4F0 CallHook_1AF4F0
//   0x1AF530 SetColor_1AF530
//   0x1AF560 Slots_1AF560
//   0x1AF638 InitObjectBase_1AF638
//   0x1AF8A0 DestroyPanel69C140_1AF8A0

// ===== 0x1AC890 AvoidOthers_1AC890 (was 001ac890_AvoidOthers_1AC890.cpp) =====
// 0x1AC890 AvoidOthers_1AC890(steer): when steer's velocity (+0x20) is not about 0, adds to it a
// SteerAround_1AC388 push away from each other one in the list GetGlobal_1A47B0 gives (when
// IsGlobal3390A0Set_1A4760: +8 of them from +0xC, copied to the stack) whose own steering (+0x2740) is not this
// one: from its position (GetPart40Vec40_13C308 of its +0x40), with its +0x2A90 as the speed and twice its
// GetFloat4C_125D68 as the radius. v0 and f0 are left as the game leaves them.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ac890 {
PS2X_DECOMP(0x1AC890, AvoidOthers_1AC890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t steer = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t sum = frame.at(0), push = frame.at(0x10), list = frame.at(0x20), others = frame.at(0x28);
    const uint32_t pos = frame.at(0x50), copyAt = frame.at(0x60);
    const float vx = g.ldf(steer + 0x20), vy = g.ldf(steer + 0x24), vz = g.ldf(steer + 0x28);
    const float speedSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, vx), FPU_MUL_S(vy, vy)), FPU_MUL_S(vz, vz));
    if (setCC(ctx, FPU_C_LT_S(speedSq, asFloat(0x38D1B717u)))) // 0.0001
    {
        ctx->f[0] = speedSq;
        setReg(ctx, 2, steer + 0x20);
        retVoid(ctx);
        return;
    }
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(sum + o, g.ld32(steer + 0x20 + o));
    call(rdram, ctx, runtime, 0x3124F4u, {list, 0, 0x2C}); // +0 the index, +4 the count, +8 the others
    if (call(rdram, ctx, runtime, 0x1A4760u, {}) != 0)
    {
        const uint32_t from = call(rdram, ctx, runtime, 0x1A47B0u, {});
        g.st32(list + 4, g.ld32(from + 8));
        for (uint32_t i = 0; i < g.ld32(list + 4); ++i)
            g.st32(others + 4 * i, g.ld32(from + 0xC + 4 * i));
    }
    auto other = [&]() { return g.ld32(others + 4 * g.ld32(list)); };
    while (g.ld32(list) != g.ld32(list + 4))
    {
        if (steer != other() + 0x2740)
        {
            call(rdram, ctx, runtime, 0x13C308u, {other() + 0x40, pos});
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(copyAt + o, g.ld32(pos + o));
            call(rdram, ctx, runtime, 0x125D68u, {other() + 0x40});
            ctx->f[13] = FPU_ADD_S(ctx->f[0], ctx->f[0]);
            ctx->f[12] = g.ldf(other() + 0x2A90);
            const bool pushed = call(rdram, ctx, runtime, 0x1AC388u, {steer, copyAt, push}) != 0;
            if (pushed)
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(sum + o, FPU_ADD_S(g.ldf(sum + o), g.ldf(push + o)));
            ctx->f[0] = g.ldf(sum);
        }
        if (g.ld32(list) < g.ld32(list + 4))
            g.st32(list, g.ld32(list) + 1);
    }
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(steer + 0x20 + o, g.ld32(sum + o));
    setReg(ctx, 2, g.ld32(list + 4));
    retVoid(ctx);
}
} // namespace fn_001ac890

// ===== 0x1ACA80 DoNothing_1ACA80 (was 001aca80_DoNothing_1ACA80.cpp) =====
// 0x1ACA80 DoNothing_1ACA80(): an empty method.
#include "ps2x_decomp.h"
namespace fn_001aca80 {
PS2X_DECOMP(0x1ACA80, DoNothing_1ACA80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aca80

// ===== 0x1ACA88 InitVtable69B820 (was 001aca88_InitVtable69B820.cpp) =====
// 0x1ACA88 InitVtable69B820(obj): *obj = 0x69B820 (a C++ object's table of methods); returns obj.
#include "ps2x_decomp.h"
namespace fn_001aca88 {
PS2X_DECOMP(0x1ACA88, InitVtable69B820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0x69B820u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001aca88

// ===== 0x1ACAA0 DeletingDtor_69B820 (was 001acaa0_DeletingDtor_69B820.cpp) =====
// 0x1ACAA0 DeletingDtor_69B820(obj, flags): obj's vtable (+0) = 0x69B820, then frees obj (0x2022E0) when bit 0 of
// flags is set.
#include "ps2x_decomp.h"
namespace fn_001acaa0 {
PS2X_DECOMP(0x1ACAA0, DeletingDtor_69B820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), 0x69B820u);
    setReg(ctx, 2, 0x69B820u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001acaa0

// ===== 0x1ACAD0 CopyVector_1ACAD0 (was 001acad0_CopyVector_1ACAD0.cpp) =====
// 0x1ACAD0 CopyVector_1ACAD0(unused, dst, src): copies the 12-byte vector src to dst (through a stack temporary).
#include "ps2x_decomp.h"
namespace fn_001acad0 {
PS2X_DECOMP(0x1ACAD0, CopyVector_1ACAD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t dst = arg(ctx, 1), src = arg(ctx, 2);
    const uint64_t xy = g.ldu64(src);
    const uint32_t z = g.ld32(src + 8u);
    g.stu64(frame.at(0u), xy);
    g.st32(frame.at(8u), z);
    setReg64(ctx, 2, g.ldu64(frame.at(0u)));
    setReg(ctx, 3, g.ld32(frame.at(8u)));
    g.stu64(dst, xy);
    g.st32(dst + 8u, z);
    retVoid(ctx);
}
} // namespace fn_001acad0

// ===== 0x1ACB10 MoveInGrid_1ACB10 (was 001acb10_MoveInGrid_1ACB10.cpp) =====
// 0x1ACB10 MoveInGrid_1ACB10(cursor, obj, pos): an object with no cell (+0x44 = 0xFFFF) just gets the cursor's
// method +0x18/+0x1C. Otherwise moves it from its cell (cells of 0x30 bytes at +8 of the global grid 0x6F81B0,
// count +4) toward pos with 0x1A8330(grid, obj, cell, &pos, &newCell); obj+0 and pos get the position reached,
// +0x44 the new cell's number (0xFFFF for none), and when the cell changed the cursor's weight (+4) moves from
// the old cell's +0x2E to the new one's.
#include "ps2x_decomp.h"
namespace fn_001acb10 {
PS2X_DECOMP(0x1ACB10, MoveInGrid_1ACB10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cursor = arg(ctx, 0), obj = arg(ctx, 1), pos = arg(ctx, 2);
    if (g.ld16(obj + 0x44u) == 0xFFFFu)
    {
        const uint32_t vt = g.ld32(cursor);
        call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu), {cursor + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u)))});
        retVoid(ctx);
        return;
    }
    Frame f(ctx, 0x90);
    g.st64(f.at(0x30u), reg64(ctx, 31)); // the prologue's saves, which 0x1A8330 sees next to its out-values
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
    }
    const uint32_t grid = 0x6F81B0u;
    const uint32_t id = g.ld16(obj + 0x44u);
    const uint32_t base = g.ld32(grid + 8u);
    const uint32_t at = f.at(0), newCell = f.at(0x20u), tmp = f.at(0x10u);
    g.st64(at, g.ld64(pos));
    g.st32(at + 8u, g.ld32(pos + 8u));
    const uint32_t cell = base != 0 && id < g.ld32(grid + 4u) ? base + id * 0x30u : 0u;
    call(rdram, ctx, runtime, 0x1A8330u, {grid, obj, cell, at, newCell});
    const uint32_t reached = g.ld32(newCell);
    g.st64(obj, g.ld64(at));
    g.st32(obj + 8u, g.ld32(at + 8u));
    uint32_t newId = 0xFFFFu;
    if (reached != 0 && g.ld32(grid + 8u) != 0)
    {
        const uint32_t idx = (reached - g.ld32(grid + 8u)) / 0x30u;
        if (idx < g.ld32(grid + 4u))
            newId = idx;
    }
    g.st64(tmp, g.ld64(at));
    g.st32(tmp + 8u, g.ld32(at + 8u));
    g.st16(obj + 0x44u, static_cast<uint16_t>(newId));
    const uint32_t now = g.ld32(newCell);
    g.st64(pos, g.ld64(tmp));
    g.st32(pos + 8u, g.ld32(tmp + 8u));
    if (cell == now)
    {
        ret(ctx, now);
        return;
    }
    const uint32_t weight = g.ld16(cursor + 4u);
    g.st16(cell + 0x2Eu, static_cast<uint16_t>(g.ld16(cell + 0x2Eu) - weight));
    const uint32_t to = g.ld32(newCell);
    const uint32_t sum = g.ld16(to + 0x2Eu) + g.ld16(cursor + 4u);
    g.st16(to + 0x2Eu, static_cast<uint16_t>(sum));
    ret(ctx, sum);
}
} // namespace fn_001acb10

// ===== 0x1ACCA8 Init69B848 (was 001acca8_Init69B848.cpp) =====
// 0x1ACCA8 Init69B848(obj): 0x1ACA88(obj), then u16 obj+4 = 1 and obj+0 = 0x69B848 (vtable); returns obj.
#include "ps2x_decomp.h"
namespace fn_001acca8 {
PS2X_DECOMP(0x1ACCA8, Init69B848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1ACA88u);
    g.st16(static_cast<uint32_t>(obj) + 4u, 1);
    g.st32(static_cast<uint32_t>(obj), 0x69B848u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001acca8

// ===== 0x1ACCE8 Dtor_69B848 (was 001acce8_Dtor_69B848.cpp) =====
// 0x1ACCE8 Dtor_69B848(obj): obj's vtable (+0) = 0x69B848, then 0x1ACAA0(obj) (the base destructor).
#include "ps2x_decomp.h"
namespace fn_001acce8 {
PS2X_DECOMP(0x1ACCE8, Dtor_69B848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), 0x69B848u);
    call(rdram, ctx, runtime, 0x1ACAA0u);
    retVoid(ctx);
}
} // namespace fn_001acce8

// ===== 0x1ACD10 PickAt_1ACD10 (was 001acd10_PickAt_1ACD10.cpp) =====
// 0x1ACD10 PickAt_1ACD10(src, obj, pos): asks the global cursor 0x6F81B0 (0x1A8970 with a copy of pos) for the item
// there. Found: obj+0x50 = 1, the item's count +0x2E grows by src+4, the copy goes to obj and back to pos and
// obj+0x44 = the item's index (0x30-byte items from the cursor's +8, 0xFFFF when outside its +4 count or without
// a list). Not found: obj+0x50 is cleared.
#include "ps2x_decomp.h"
namespace fn_001acd10 {
PS2X_DECOMP(0x1ACD10, PickAt_1ACD10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), obj = arg(ctx, 1), pos = arg(ctx, 2);
    const uint32_t kCursor = 0x6F81B0u;
    Frame f(ctx, 0x70);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x60u), q[0]); // the prologue's saves, which 0x1A8970 sees next to the copy
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), q[4]);
        g.st64(f.at(0x48u), q[5]);
        std::memcpy(q, &ctx->r[19], 16);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    const uint32_t copy = f.at(0);
    for (uint32_t k = 0; k < 12; k += 4)
        g.st32(copy + k, g.ld32(pos + k));
    const uint32_t item = call(rdram, ctx, runtime, 0x1A8970u, {kCursor, copy});
    if (item == 0)
    {
        const uint32_t had = g.ld32(obj + 0x50u);
        setReg(ctx, 2, had);
        if (had != 0)
            g.st32(obj + 0x50u, 0);
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x50u, 1);
    g.st16(item + 0x2Eu, static_cast<uint16_t>(g.ld16(item + 0x2Eu) + g.ld16(src + 4u)));
    for (uint32_t k = 0; k < 12; k += 4)
        g.st32(obj + k, g.ld32(copy + k));
    const uint32_t base = g.ld32(kCursor + 8u);
    uint32_t index = 0xFFFFu;
    if (base != 0)
    {
        const uint32_t i = (item - base) / 0x30u;
        if (i < g.ld32(kCursor + 4u))
            index = i;
    }
    for (uint32_t k = 0; k < 12; k += 4)
        g.st32(copy + 0x10u + k, g.ld32(copy + k));
    g.st16(obj + 0x44u, static_cast<uint16_t>(index));
    for (uint32_t k = 0; k < 12; k += 4)
        g.st32(pos + k, g.ld32(copy + 0x10u + k));
    setReg(ctx, 2, g.ld32(copy + 0x18u));
    retVoid(ctx);
}
} // namespace fn_001acd10

// ===== 0x1ACE58 DrawMenu_1ACE58 (was 001ace58_DrawMenu_1ACE58.cpp) =====
// 0x1ACE58 DrawMenu_1ACE58(menu, owner): draws a menu. Saves 8 render states through the hooks at 0x730FD8
// (+0x14 get, +0x10 set: 9, 0xE, 6, 8, 2, 0xC, 0xA, 0xB), sets its own (and state 1 to *0x3390D8), lays the menu out
// (LayoutMenu_1AD5A0), draws the backing quad (SetSpriteQuad_1B38A8 at +0x20..+0x2C in the colour 0x69B8B0 with alpha
// x
// +0x1C, then CallHook730FF8_4_1B3FE0), then the items (ApplyWithTag_2173B0 on +0x8 with +0x30 / each item's +0x4C,
// scale *0x3390D0 x +0x1C): the highlighted one (+0xC0, while *0x6F8614 is this menu) in a colour pulsing between
// 0x69B890 and 0x69B8A0 by (cos(+0xC x 4/3 x 2 x 3.1416) + 1) / 2, the others in 0x69B8B8. Restores the
// states.PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ace58 {
PS2X_DECOMP(0x1ACE58, DrawMenu_1ACE58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), owner = arg(ctx, 1);
    const Frame frame(ctx, 0x240);
    const uint32_t hooks = 0x730FD8u, quad = frame.at(0x10), lit = frame.at(0x110), plain = frame.at(0x150);
    const uint32_t saved = frame.at(0x160);
    static const uint32_t kStates[] = {9, 0xE, 6, 8, 2, 0xC, 0xA, 0xB};
    auto getState = [&](uint32_t state, uint32_t to) { call(rdram, ctx, runtime, g.ld32(hooks + 0x14), {state, to}); };
    auto setState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(hooks + 0x10), {state, value});
    };
    auto copyColour = [&](uint32_t dst, uint32_t src) { g.st32(dst, g.ld32(src)); }; // (lwl / lwr: any alignment)
    for (uint32_t i = 0; i < 8; ++i)
        getState(kStates[i], saved + 4 * i);
    setState(9, 2);
    setState(0xE, 0);
    setState(6, 0);
    setState(8, 0);
    setState(0xC, 1);
    setState(0xA, 5);
    setState(0xB, 6);
    setState(1, g.ld32(0x3390D8u));
    const uint32_t current = g.ld32(0x6F8614u);
    call(rdram, ctx, runtime, 0x1AD5A0u, {menu});

    // the backing quad
    {
        const float alpha = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld8(0x69B8B3u))), g.ldf(menu + 0x1C));
        ctx->f[16] = g.ldf(hooks + 0x8);
        ctx->f[17] = FPU_DIV_S(1.0f, g.ldf(owner + 0x80));
        for (int k = 0; k < 4; ++k)
            ctx->f[12 + k] = g.ldf(menu + 0x20 + 4 * k);
        copyColour(lit, 0x69B8B0u);
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(frame.at(0), 1.0f);
        const int32_t a = cvtWS(alpha);
        g.stf(frame.at(8), 1.0f);
        g.st8(lit + 3, static_cast<uint8_t>(a));
        setReg(ctx, 8, 0x69B8B0u);
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, lit, 0});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
    }

    // the colours: the plain one, and the highlight pulsing between two
    const float fade = g.ldf(menu + 0x1C);
    copyColour(plain, 0x69B8B8u);
    const float scale = FPU_MUL_S(g.ldf(0x3390D0u), fade);
    {
        float angle = FPU_MUL_S(g.ldf(menu + 0xC), asFloat(0x3FAAAAABu)); // 4/3
        angle = FPU_ADD_S(angle, angle);
        const float alpha = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld8(0x69B8BBu))), fade);
        ctx->f[12] = FPU_MUL_S(angle, asFloat(0x40491687u)); // about pi
        g.st8(plain + 3, static_cast<uint8_t>(cvtWS(alpha)));
    }
    call(rdram, ctx, runtime, 0x26C3A0u, {});
    const float t = FPU_MUL_S(FPU_ADD_S(ctx->f[0], 1.0f), 0.5f);
    const float a = FPU_ADD_S(t, 0.0f), b = FPU_SUB_S(1.0f, t);
    const uint32_t first = 0x69B890u, second = 0x69B8A0u;
    const uint32_t mixA = frame.at(0x120), mixB = frame.at(0x130), mix = frame.at(0x140);
    float sum[4];
    {
        const float a1 = FPU_MUL_S(g.ldf(first + 4), a), a2 = FPU_MUL_S(g.ldf(first + 8), a);
        const float a3 = FPU_MUL_S(g.ldf(first + 0xC), a), a0 = FPU_MUL_S(g.ldf(first), a);
        g.stf(mixA + 4, a1);
        g.stf(mixA + 8, a2);
        g.stf(mixA + 0xC, a3);
        g.stf(mixA, a0);
        const float b3 = FPU_MUL_S(g.ldf(second + 0xC), b), b1 = FPU_MUL_S(g.ldf(second + 4), b);
        const float b2 = FPU_MUL_S(g.ldf(second + 8), b), b0 = FPU_MUL_S(g.ldf(second), b);
        g.stf(mixB + 0xC, b3);
        g.stf(mixB + 4, b1);
        g.stf(mixB + 8, b2);
        g.stf(mixB, b0);
        sum[0] = FPU_ADD_S(b0, a0);
        sum[1] = FPU_ADD_S(b1, a1);
        sum[2] = FPU_ADD_S(b2, a2);
        sum[3] = FPU_ADD_S(b3, a3);
        for (int k = 0; k < 4; ++k)
            g.stf(mix + 4 * k, sum[k]);
    }
    for (int k = 0; k < 3; ++k) // r, g, b of the highlight: 255 x the mix, rounded
        g.st8(lit + k, static_cast<uint8_t>(cvtWS(FPU_ADD_S(FPU_MUL_S(sum[k], 255.0f), 0.5f))));
    g.st8(lit + 3, g.ld8(plain + 3));

    // the items
    auto apply = [&](uint32_t what, uint32_t where, uint32_t colour) {
        ctx->f[12] = scale;
        setReg(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x2173B0u, {g.ld32(menu + 8), what, where, colour});
    };
    apply(g.ld32(menu + 0x30), menu + 0x3C, plain);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(menu + 0xBC)); ++i)
    {
        const uint32_t item = menu + 0x1C * static_cast<uint32_t>(i);
        const bool highlighted = static_cast<uint32_t>(i) == g.ld32(menu + 0xC0) && current == menu;
        apply(g.ld32(item + 0x4C), item + 0x58, highlighted ? lit : plain);
    }
    for (uint32_t i = 0; i < 8; ++i)
        setState(kStates[i], g.ld32(saved + 4 * i));
    retVoid(ctx);
}
} // namespace fn_001ace58

// ===== 0x1AD328 StepFade_1AD328 (was 001ad328_StepFade_1AD328.cpp) =====
// 0x1AD328 StepFade_1AD328(fade, dt in f12): the blink timer +0xC runs on by dt and wraps to 0 past 0.75. State
// +0x10: 1 = fading in (+0x1C rises by 8*dt; at 1.0 it stays 1.0, state 2 and the hold time +0x14 = 0), 2 = shown
// (+0x14 counts up by dt), 3 = fading out (+0x1C falls by 8*dt; at 0 state 0, and when +0xBC is set the current
// entry (+0xC0, rows of 0x1C from +0x54) gets its object released through 0x1FF460 unless it is the global
// 0x701A70 or empty). Returns whether the state is not 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ad328 {
PS2X_DECOMP(0x1AD328, StepFade_1AD328, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fade = arg(ctx, 0);
    const float dt = ctx->f[12];
    const float blink = FPU_ADD_S(g.ldf(fade + 0xCu), dt);
    g.stf(fade + 0xCu, blink);
    if (FPU_C_OLT_S(0.75f, blink))
        g.st32(fade + 0xCu, 0);
    ctx->f[0] = blink;
    ctx->f[1] = 0.75f;
    const int32_t state = static_cast<int32_t>(g.ld32(fade + 0x10u));
    if (state == 2)
    {
        ctx->f[0] = FPU_ADD_S(g.ldf(fade + 0x14u), dt);
        g.stf(fade + 0x14u, ctx->f[0]);
    }
    else if (state == 1)
    {
        const float step = FPU_MUL_S(dt, 8.0f);
        const float level = FPU_ADD_S(g.ldf(fade + 0x1Cu), step);
        g.stf(fade + 0x1Cu, level);
        ctx->f[0] = step;
        ctx->f[1] = level;
        ctx->f[2] = 1.0f;
        if (FPU_C_OLE_S(1.0f, level))
        {
            g.stf(fade + 0x1Cu, 1.0f);
            g.st32(fade + 0x10u, 2);
            g.st32(fade + 0x14u, 0);
        }
    }
    else if (state == 3)
    {
        const float step = FPU_MUL_S(dt, 8.0f);
        const float level = FPU_SUB_S(g.ldf(fade + 0x1Cu), step);
        g.stf(fade + 0x1Cu, level);
        ctx->f[0] = step;
        ctx->f[1] = level;
        ctx->f[2] = 0.0f;
        if (FPU_C_OLE_S(level, 0.0f))
        {
            const uint32_t release = g.ld32(fade + 0xBCu);
            g.st32(fade + 0x1Cu, 0);
            g.st32(fade + 0x10u, 0);
            if (release != 0)
            {
                const uint32_t entry = g.ld32(fade + g.ld32(fade + 0xC0u) * 0x1Cu + 0x54u);
                if (entry != 0)
                {
                    const uint32_t obj = g.ld32(entry);
                    if (obj != g.ld32(0x701A70u) && g.ld32(obj) != 0)
                    {
                        Frame f(ctx, 0x30);
                        g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
                        {
                            uint64_t q[2];
                            std::memcpy(q, &ctx->r[16], 16);
                            g.st64(f.at(0x20u), q[0]);
                            g.st64(f.at(0x28u), q[1]);
                        }
                        g.st32(f.at(0), obj);
                        g.st32(f.at(4u), 0);
                        setReg(ctx, 3, 0x700000u);
                        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
                    }
                }
            }
        }
    }
    ret(ctx, g.ld32(fade + 0x10u) != 0 ? 1u : 0u);
}
} // namespace fn_001ad328

// ===== 0x1AD480 CheckDone_1AD480 (was 001ad480_CheckDone_1AD480.cpp) =====
// 0x1AD480 CheckDone_1AD480(obj): with obj+0xBC set and obj+0x18 <= 0x1AE418(obj) while the state (+0x10) is 1 or 2:
// the callback at +0xC4 runs with +0xC0 (when it and +0xBC are set) and the state becomes 3.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ad480 {
PS2X_DECOMP(0x1AD480, CheckDone_1AD480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0xBCu));
    if (g.ld32(obj + 0xBCu) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1AE418u, {obj});
    ctx->f[1] = g.ldf(obj + 0x18u);
    if (!FPU_C_OLE_S(ctx->f[1], ctx->f[0]))
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x10u) - 1u < 2u ? 1u : 0u);
    if (g.ld32(obj + 0x10u) - 1u >= 2u)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t cb = g.ld32(obj + 0xC4u);
    setReg(ctx, 3, cb);
    if (cb != 0 && g.ld32(obj + 0xBCu) != 0)
        call(rdram, ctx, runtime, cb, {g.ld32(obj + 0xC0u)});
    g.st32(obj + 0x10u, 3);
    ret(ctx, 3);
}
} // namespace fn_001ad480

// ===== 0x1AD510 CheckDoneC8_1AD510 (was 001ad510_CheckDoneC8_1AD510.cpp) =====
// 0x1AD510 CheckDoneC8_1AD510(obj): as 0x1AD480, but gated by obj+0xC8 instead of obj+0xBC.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ad510 {
PS2X_DECOMP(0x1AD510, CheckDoneC8_1AD510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0xC8u));
    if (g.ld32(obj + 0xC8u) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1AE418u, {obj});
    ctx->f[1] = g.ldf(obj + 0x18u);
    if (!FPU_C_OLE_S(ctx->f[1], ctx->f[0]))
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x10u) - 1u < 2u ? 1u : 0u);
    if (g.ld32(obj + 0x10u) - 1u >= 2u)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t cb = g.ld32(obj + 0xC4u);
    setReg(ctx, 3, cb);
    if (cb != 0 && g.ld32(obj + 0xBCu) != 0)
        call(rdram, ctx, runtime, cb, {g.ld32(obj + 0xC0u)});
    g.st32(obj + 0x10u, 3);
    ret(ctx, 3);
}
} // namespace fn_001ad510

// ===== 0x1AD5A0 LayoutMenu_1AD5A0 (was 001ad5a0_LayoutMenu_1AD5A0.cpp) =====
// 0x1AD5A0 LayoutMenu_1AD5A0(menu): with a font (+0x30) and the text scale +0x1C times the base sizes at 0x3390D0
// / 0x3390D4, measures the title (+8, 0x2175F8 into the size +0x28 / +0x2C), widens it to every item's text (the
// *(menu + 0xBC) items from +0x4C, 0x1C bytes each, 0x2174A8) and adds one line height (twice the scaled size) per
// item, centres the box on the 512x448 screen (+0x20 / +0x24, copied with the size to +0x3C), places the items one
// line apart below the title (+0x58: x, y, w, h) and finally grows the box by a margin of one line height.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ad5a0 {
PS2X_DECOMP(0x1AD5A0, LayoutMenu_1AD5A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t font = g.ld32(menu + 0x30u);
    if (font == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const float scale = g.ldf(menu + 0x1Cu);
    const float size = FPU_MUL_S(g.ldf(0x3390D0u), scale);
    const float line = FPU_ADD_S(size, size);
    ctx->f[12] = size;
    ctx->f[13] = FPU_MUL_S(g.ldf(0x3390D4u), scale);
    call(rdram, ctx, runtime, 0x2175F8u, {g.ld32(menu + 8u), font, menu + 0x28u, menu + 0x2Cu});
    const float titleHeight = g.ldf(menu + 0x2Cu);
    int32_t count = static_cast<int32_t>(g.ld32(menu + 0xBCu));
    if (count != 0)
    {
        g.stf(menu + 0x2Cu, FPU_ADD_S(titleHeight, line));
        for (int32_t i = 0; i < count; i = i + 1, count = static_cast<int32_t>(g.ld32(menu + 0xBCu)))
        {
            ctx->f[12] = size;
            ctx->f[13] = 0.0f;
            call(rdram, ctx, runtime, 0x2174A8u, {g.ld32(menu + 8u), g.ld32(menu + 0x4Cu + static_cast<uint32_t>(i) * 0x1Cu)});
            const float width = ctx->f[0];
            if (FPU_C_OLT_S(g.ldf(menu + 0x28u), width))
                g.stf(menu + 0x28u, width);
            g.stf(menu + 0x2Cu, FPU_ADD_S(g.ldf(menu + 0x2Cu), line));
        }
    }
    g.stf(menu + 0x20u, FPU_MUL_S(FPU_SUB_S(512.0f, g.ldf(menu + 0x28u)), 0.5f));
    g.stf(menu + 0x24u, FPU_MUL_S(FPU_SUB_S(448.0f, g.ldf(menu + 0x2Cu)), 0.5f));
    for (uint32_t k = 0; k < 16; k += 4)
        g.st32(menu + 0x3Cu + k, g.ld32(menu + 0x20u + k));
    count = static_cast<int32_t>(g.ld32(menu + 0xBCu));
    uint32_t v0 = static_cast<uint32_t>(count);
    if (count != 0)
    {
        float y = FPU_ADD_S(titleHeight, line);
        int32_t i = 0;
        for (; i < count; ++i, count = static_cast<int32_t>(g.ld32(menu + 0xBCu)))
        {
            const uint32_t row = menu + 0x58u + static_cast<uint32_t>(i) * 0x1Cu;
            g.st32(row, g.ld32(menu + 0x20u));
            g.stf(row + 4u, FPU_ADD_S(g.ldf(menu + 0x24u), y));
            y = FPU_ADD_S(y, line);
            g.st32(row + 8u, g.ld32(menu + 0x28u));
            g.st32(row + 0xCu, g.ld32(menu + 0x2Cu));
            v0 = 0;
        }
        setReg(ctx, 4, static_cast<uint32_t>(i));
    }
    ctx->f[5] = FPU_ADD_S(line, line);
    ctx->f[1] = FPU_MUL_S(line, 0.5f);
    ctx->f[4] = FPU_SUB_S(g.ldf(menu + 0x20u), line);
    ctx->f[2] = FPU_ADD_S(g.ldf(menu + 0x28u), ctx->f[5]);
    ctx->f[3] = FPU_SUB_S(g.ldf(menu + 0x24u), ctx->f[1]);
    ctx->f[0] = FPU_ADD_S(g.ldf(menu + 0x2Cu), line);
    g.stf(menu + 0x20u, ctx->f[4]);
    g.stf(menu + 0x28u, ctx->f[2]);
    g.stf(menu + 0x24u, ctx->f[3]);
    g.stf(menu + 0x2Cu, ctx->f[0]);
    ret(ctx, v0);
}
} // namespace fn_001ad5a0

// ===== 0x1AD780 CreateNamedSet_1AD780 (was 001ad780_CreateNamedSet_1AD780.cpp) =====
// 0x1AD780 CreateNamedSet_1AD780(owner, name1, value1, name2, value2, name3, value3, name4, [stack] value4): only
// while 0x204530(0x69B880) and 0x1F3638() both say yes (else it returns 0). Allocates a 0xCC-byte set (0x2023C0),
// gives it 0x216EA0(0x69B870) at +0x8, pushes it on the front of the list at 0x6F8610 (count, head, tail; prev +4,
// next +0) and sets 0x3390DC to -1. It clears its fields (+0x30 .. +0x4B and the 0x70-byte entry array at +0x4C),
// sets +0x10 = 1 unless it is already 2, runs 0x1AE2A0, sets +0x30 = 0x1AE200(set, owner, set + 0x34) and
// 0x1AD5A0. Then for each name given it adds an entry (0x1C bytes from +0x4C, count +0xBC): the name's string
// (0x1F3648(name, 1)), or when there is none a loaded one kept at +0x50 (the old one freed by 0x2022E0, then
// 0x206EA8(name, 0, 0)), with the value at +0x54, followed by 0x1AD5A0. Returns the set.
// The function list runs this entry on into the next functions; only this first function is written here.
// The values go to the stack next to the caller's fourth one (its first stack argument).
#include "ps2x_decomp.h"
namespace fn_001ad780 {
PS2X_DECOMP(0x1AD780, CreateNamedSet_1AD780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t names[4] = {arg(ctx, 1), arg(ctx, 3), static_cast<uint32_t>(reg64(ctx, 9)), static_cast<uint32_t>(reg64(ctx, 11))};
    Frame f(ctx, 0xB0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x20u), q[16]);
        g.st64(f.at(0x28u), q[17]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t values = f.at(0x0u);
    g.st32(values + 0x0u, arg(ctx, 2));
    g.st32(values + 0x4u, static_cast<uint32_t>(reg64(ctx, 8)));
    g.st32(values + 0x8u, static_cast<uint32_t>(reg64(ctx, 10)));
    const uint32_t valueAt[4] = {values + 0x0u, values + 0x4u, values + 0x8u, f.at(0xB0u)};
    bool allowed = call(rdram, ctx, runtime, 0x204530u, {0x69B880u}) != 0;
    if (allowed)
        allowed = call(rdram, ctx, runtime, 0x1F3638u, {}) != 0;
    if (!allowed)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t set = call(rdram, ctx, runtime, 0x2023C0u, {0xCCu, 2});
    g.st32(set + 0x0u, 0);
    g.st32(set + 0x4u, 0);
    const uint32_t text = call(rdram, ctx, runtime, 0x216EA0u, {0x69B870u});
    g.st32(set + 0x4u, 0);
    g.st32(set + 0x8u, text);
    const uint32_t list = 0x6F8610u;
    const uint32_t head = g.ld32(list + 0x4u);
    g.st32(set + 0x0u, head);
    if (head != 0)
        g.st32(head + 0x4u, set);
    const uint32_t tail = g.ld32(list + 0x8u);
    g.st32(list + 0x4u, set);
    if (tail == 0)
        g.st32(list + 0x8u, set);
    const uint32_t count = g.ld32(list + 0x0u);
    g.st32(0x3390DCu, 0xFFFFFFFFu);
    g.st32(list + 0x0u, count + 1u);
    for (const uint32_t off : {0xCu, 0x18u, 0x28u, 0x1Cu})
        g.st32(set + off, 0);
    const uint32_t entries = set + 0x4Cu;
    call(rdram, ctx, runtime, 0x3124F4u, {set + 0x30u, 0, 0x1Cu});
    call(rdram, ctx, runtime, 0x3124F4u, {entries, 0, 0x70u});
    const uint32_t mode = g.ld32(set + 0x10u);
    g.st32(set + 0xBCu, 0);
    g.st32(set + 0xC4u, 0);
    if (mode != 2)
    {
        g.st32(set + 0x1Cu, 0);
        g.st32(set + 0x10u, 1);
    }
    call(rdram, ctx, runtime, 0x1AE2A0u, {set});
    g.st32(set + 0xC0u, 0);
    g.st32(set + 0x14u, 0);
    g.st32(set + 0xC8u, 0);
    g.st32(set + 0x30u, call(rdram, ctx, runtime, 0x1AE200u, {set, owner, set + 0x34u}));
    call(rdram, ctx, runtime, 0x1AD5A0u, {set});
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t name = names[k];
        if (name == 0)
            continue;
        const uint32_t loaded = set + g.ld32(set + 0xBCu) * 0x1Cu + 0x50u;
        uint32_t item = call(rdram, ctx, runtime, 0x1F3648u, {name, 1});
        if (item == 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(loaded)});
            item = call(rdram, ctx, runtime, 0x206EA8u, {name, 0, 0});
            g.st32(loaded, item);
        }
        g.st32(entries + g.ld32(set + 0xBCu) * 0x1Cu, item);
        const uint32_t value = g.ld32(valueAt[k]);
        g.st32(set + g.ld32(set + 0xBCu) * 0x1Cu + 0x54u, value);
        g.st32(set + 0xBCu, g.ld32(set + 0xBCu) + 1u);
        setReg(ctx, 5, value); // a1 keeps the value
        call(rdram, ctx, runtime, 0x1AD5A0u, {set});
    }
    ret(ctx, set);
}
} // namespace fn_001ad780

// ===== 0x1ADB30 OpenWindow_1ADB30 (was 001adb30_OpenWindow_1ADB30.cpp) =====
// 0x1ADB30 OpenWindow_1ADB30(owner, item1, value1, item2, value2, item3, value3, item4, value4 on the stack): when
// 0x204530(0x69B880) allows it, allocates a 0xCC-byte window (0x2023C0(0xCC, 2)), names it 0x216EA0(0x69B870)
// into +8 and links it in front of the window list at 0x6F8610 (count +0, first +4, last +8; prev +4, next +0),
// sets 0x3390DC = -1, clears its fields and its 0x1C-byte header at +0x30 and 0x70 bytes of entries at +0x4C, sets
// +0x10 = 1 (and +0x1C = 0) unless it is 2, runs 0x1AE2A0(window), stores the owner at +0x30 and lays it out with
// 0x1AD5A0(window). Each non-null item is added as a 0x1C-byte entry (+0x4C item, +0x54 value, count +0xBC), with
// 0x1AD5A0 after each. Returns the window, or 0.
#include "ps2x_decomp.h"
namespace fn_001adb30 {
PS2X_DECOMP(0x1ADB30, OpenWindow_1ADB30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t items[4] = {arg(ctx, 1), arg(ctx, 3), arg(ctx, 5), arg(ctx, 7)};
    const uint32_t values[3] = {arg(ctx, 2), arg(ctx, 4), arg(ctx, 6)};
    Frame f(ctx, 0xB0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t offs[9] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7, fp
        for (uint32_t k = 0; k < 9; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        for (uint32_t k = 0; k < 3; ++k)
            g.st32(f.at(k * 4u), values[k]);
    }
    if (call(rdram, ctx, runtime, 0x204530u, {0x69B880u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t win = call(rdram, ctx, runtime, 0x2023C0u, {0xCCu, 2});
    g.st32(win, 0);
    g.st32(win + 4u, 0);
    const uint32_t name = call(rdram, ctx, runtime, 0x216EA0u, {0x69B870u});
    g.st32(win + 4u, 0);
    g.st32(win + 8u, name);
    const uint32_t list = 0x6F8610u;
    const uint32_t first = g.ld32(list + 4u);
    g.st32(win, first);
    if (first != 0)
        g.st32(first + 4u, win);
    const uint32_t last = g.ld32(list + 8u);
    g.st32(list + 4u, win);
    if (last == 0)
        g.st32(list + 8u, win);
    const uint32_t count = g.ld32(list) + 1u;
    g.st32(0x3390DCu, 0xFFFFFFFFu);
    g.st32(list, count);
    g.st32(win + 0xCu, 0);
    g.st32(win + 0x18u, 0);
    g.st32(win + 0x28u, 0);
    g.st32(win + 0x1Cu, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {win + 0x30u, 0, 0x1Cu});
    call(rdram, ctx, runtime, 0x3124F4u, {win + 0x4Cu, 0, 0x70u});
    g.st32(win + 0xBCu, 0);
    g.st32(win + 0xC4u, 0);
    if (g.ld32(win + 0x10u) != 2u)
    {
        g.st32(win + 0x10u, 1);
        g.st32(win + 0x1Cu, 0);
    }
    call(rdram, ctx, runtime, 0x1AE2A0u, {win});
    g.st32(win + 0x30u, owner);
    g.st32(win + 0xC0u, 0);
    g.st32(win + 0x14u, 0);
    g.st32(win + 0xC8u, 0);
    call(rdram, ctx, runtime, 0x1AD5A0u, {win});
    for (uint32_t k = 0; k < 4; ++k)
    {
        if (items[k] == 0)
            continue;
        const uint32_t value = k < 3 ? g.ld32(f.at(k * 4u)) : g.ld32(f.at(0xB0u)); // the 9th argument: caller's stack
        const uint32_t n = g.ld32(win + 0xBCu);
        g.st32(win + 0x4Cu + n * 0x1Cu, items[k]);
        g.st32(win + 0x54u + g.ld32(win + 0xBCu) * 0x1Cu, value);
        g.st32(win + 0xBCu, g.ld32(win + 0xBCu) + 1u);
        if (k < 3)
            call(rdram, ctx, runtime, 0x1AD5A0u, {win, 0x1Cu});
        else
            call(rdram, ctx, runtime, 0x1AD5A0u, {win, value, 0x1Cu});
    }
    ret(ctx, win);
}
} // namespace fn_001adb30

// ===== 0x1ADDB0 UpdateWindows_1ADDB0 (was 001addb0_UpdateWindows_1ADDB0.cpp) =====
// 0x1ADDB0 UpdateWindows_1ADDB0(f12 dt): steps each window in the list at 0x6F8610 (+0 count, +4 first, +8 last;
// links +0 next, +4 back) with 0x1AD328(window, f12 = dt); one that returns 0 is closed: 0x1AE268(w, w + 0x30),
// 0x1AE2A0(w), unlinked, the count goes down (an empty list clears *0x3390D8) and 0x2022E0(w) frees it. Then reads
// the buttons (0x1FF460(&{*0x6CBDA8, 0}) unless that is the null source *0x701A70 or empty), keeps them in *0x3390DC
// and for the newly pressed ones acts on the first window: 1 / 2 move its choice +0xC0 back / on by one, wrapping in
// its count +0xBC (when there are 2 or more), and clear +0xC; 0x20 = 0x1AD480(w), 0x10 = 0x1AD510(w). Finally
// 0x1D1890(0, f12 = dt) (the new buttons instead of 0 when the list is empty).
#include "ps2x_decomp.h"
namespace fn_001addb0 {
PS2X_DECOMP(0x1ADDB0, UpdateWindows_1ADDB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float dt = ctx->f[12];
    Frame f(ctx, 0xA0);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x90u), ctx->f[20]);
    }
    const uint32_t list = 0x6F8610u;
    for (uint32_t w = g.ld32(list + 4u), next; w != 0; w = next)
    {
        next = g.ld32(w);
        ctx->f[12] = dt;
        if (call(rdram, ctx, runtime, 0x1AD328u, {w}) != 0)
            continue;
        call(rdram, ctx, runtime, 0x1AE268u, {w, w + 0x30u});
        call(rdram, ctx, runtime, 0x1AE2A0u, {w});
        const uint32_t back = g.ld32(w + 4u);
        if (back == 0)
            g.st32(list + 4u, g.ld32(w));
        else
            g.st32(back, g.ld32(w));
        const uint32_t after = g.ld32(w);
        if (after == 0)
            g.st32(list + 8u, g.ld32(w + 4u));
        else
            g.st32(after + 4u, g.ld32(w + 4u));
        g.st32(list, g.ld32(list) - 1u);
        if (g.ld32(list + 4u) == 0)
            g.st32(0x3390D8u, 0);
        call(rdram, ctx, runtime, 0x2022E0u, {w});
    }
    const uint32_t pad = f.at(0), source = g.ld32(0x6CBDA8u);
    g.st32(pad, source);
    g.st32(pad + 4u, 0);
    if (source != g.ld32(0x701A70u) && g.ld32(source) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pad});
    const uint32_t held = g.ld32(pad + 4u);
    const uint32_t pressed = held & ~g.ld32(0x3390DCu);
    g.st32(0x3390DCu, held);
    const uint32_t first = g.ld32(list + 4u);
    if (first != 0)
    {
        auto step = [&](uint32_t delta)
        {
            const uint32_t count = g.ld32(first + 0xBCu);
            if (static_cast<int32_t>(count) < 2)
                return;
            const uint32_t moved = g.ld32(first + 0xC0u) + delta;
            g.st32(first + 0xC0u, moved);
            g.st32(first + 0xCu, 0);
            g.st32(first + 0xC0u, moved % count);
        };
        if (pressed & 1u)
            step(0xFFFFFFFFu);
        if (pressed & 2u)
            step(1u);
        if (pressed & 0x20u)
            call(rdram, ctx, runtime, 0x1AD480u, {first});
        if (pressed & 0x10u)
            call(rdram, ctx, runtime, 0x1AD510u, {first});
    }
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x1D1890u, {first != 0 ? 0u : pressed}); // with no window the game passes the buttons
    retVoid(ctx);
}
} // namespace fn_001addb0

// ===== 0x1ADFC8 StaticInit_1ADFC8 (was 001adfc8_StaticInit_1ADFC8.cpp) =====
// 0x1ADFC8 StaticInit_1ADFC8(init, priority): for priority 0xFFFF, the list at 0x6F8610 {count, head, tail, vtable
// 0x69B8C0 at +0xC; nodes +0 next, +4 prev}: init empties it, otherwise (exit) its nodes are unlinked one by one.
#include "ps2x_decomp.h"
namespace fn_001adfc8 {
PS2X_DECOMP(0x1ADFC8, StaticInit_1ADFC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x6F8610u;
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, 0x69B8C0u);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 4, kList);
        g.st32(kList + 0xCu, 0x69B8C0u);
        g.st32(kList, 0);
        g.st32(kList + 8u, 0);
        g.st32(kList + 4u, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, kList);
    g.st32(kList + 0xCu, 0x69B8C0u);
    setReg(ctx, 2, g.ld32(kList + 4u));
    while (const uint32_t node = g.ld32(kList + 4u))
    {
        const uint32_t prev = g.ld32(node + 4u), next = g.ld32(node);
        if (prev != 0)
            g.st32(prev, next);
        else
            g.st32(kList + 4u, next);
        const uint32_t next2 = g.ld32(node), prev2 = g.ld32(node + 4u);
        if (next2 != 0)
            g.st32(next2 + 4u, prev2);
        else
            g.st32(kList + 8u, prev2);
        g.st32(kList, g.ld32(kList) - 1u);
        setReg(ctx, 3, node);
        setReg(ctx, 4, next2);
        setReg(ctx, 2, g.ld32(kList + 4u));
    }
    retVoid(ctx);
}
} // namespace fn_001adfc8

// ===== 0x1AE070 Destroy_1AE070 (was 001ae070_Destroy_1AE070.cpp) =====
// 0x1AE070 Destroy_1AE070(obj, free): 0x1AE268(obj, obj+0x30) and 0x1AE2A0(obj); obj leaves the list at 0x6F8610
// {count, head, tail} (node: +0 next, +4 prev); an empty list clears *0x3390D8; with bit 0 of free, obj is freed.
#include "ps2x_decomp.h"
namespace fn_001ae070 {
PS2X_DECOMP(0x1AE070, Destroy_1AE070, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t freeIt = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AE268u, {obj, obj + 0x30u});
    call(rdram, ctx, runtime, 0x1AE2A0u, {obj});
    constexpr uint32_t kList = 0x6F8610u;
    setReg(ctx, 5, 0x700000u);
    setReg(ctx, 4, kList);
    if (obj != 0)
    {
        const uint32_t prev = g.ld32(obj + 4u), next = g.ld32(obj);
        if (prev == 0)
            g.st32(kList + 4u, next);
        else
            g.st32(prev, next);
        const uint32_t next2 = g.ld32(obj), prev2 = g.ld32(obj + 4u);
        if (next2 == 0)
            g.st32(kList + 8u, prev2);
        else
            g.st32(next2 + 4u, prev2);
        g.st32(kList, g.ld32(kList) - 1u);
    }
    setReg(ctx, 3, g.ld32(kList + 4u));
    if (g.ld32(kList + 4u) == 0)
        g.st32(0x3390D8u, 0);
    setReg(ctx, 2, static_cast<uint32_t>(freeIt & 1u));
    if (freeIt & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001ae070

// ===== 0x1AE140 Finish_1AE140 (was 001ae140_Finish_1AE140.cpp) =====
// 0x1AE140 Finish_1AE140(obj, run): only in states 1 and 2 (+0x10). With run: +0x1C = +0x10 = 0 and, while +0xBC is
// set, the sound of entry +0xC0 (0x1C-byte entries at +0x54) plays (0x1FF460 on {sound, 0}) unless it is the
// current one or empty. Without: the callback at +0xC4 runs with +0xC0 (when it and +0xBC are set) and the state
// becomes 3.
#include "ps2x_decomp.h"
namespace fn_001ae140 {
PS2X_DECOMP(0x1AE140, Finish_1AE140, ps2x_decomp::Calls)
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
    const uint32_t okState = g.ld32(obj + 0x10u) - 1u < 2u ? 1u : 0u;
    setReg(ctx, 2, okState);
    if (!okState)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 5) == 0)
    {
        const uint32_t cb = g.ld32(obj + 0xC4u);
        setReg(ctx, 3, cb);
        if (cb != 0 && g.ld32(obj + 0xBCu) != 0)
            call(rdram, ctx, runtime, cb, {g.ld32(obj + 0xC0u)});
        g.st32(obj + 0x10u, 3);
        ret(ctx, 3);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0xBCu));
    g.st32(obj + 0x1Cu, 0);
    g.st32(obj + 0x10u, 0);
    if (g.ld32(obj + 0xBCu) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t entry = g.ld32(g.ld32(obj + 0xC0u) * 0x1Cu + obj + 0x54u);
    setReg(ctx, 2, entry);
    setReg(ctx, 3, 0x700000u);
    if (entry == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t sound = g.ld32(entry);
    setReg(ctx, 4, sound);
    setReg(ctx, 2, g.ld32(0x701A70u));
    if (sound == g.ld32(0x701A70u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(sound));
    if (g.ld32(sound) == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(f.at(0), sound);
    g.st32(f.at(4u), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    retVoid(ctx);
}
} // namespace fn_001ae140

// ===== 0x1AE200 Reload_1AE200 (was 001ae200_Reload_1AE200.cpp) =====
// 0x1AE200 Reload_1AE200(a0, name, slot): 0 for no name; r = 0x1F3648(name, 1); when r is 0 the old *slot is freed
// (0x2022E0) and *slot = 0x206EA8(name, 0, 0). Returns r.
#include "ps2x_decomp.h"
namespace fn_001ae200 {
PS2X_DECOMP(0x1AE200, Reload_1AE200, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1), slot = arg(ctx, 2);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1F3648u, {name, 1});
    if (reg64(ctx, 2) == 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
        g.st32(slot, call(rdram, ctx, runtime, 0x206EA8u, {name, 0, 0}));
    }
    retVoid(ctx);
}
} // namespace fn_001ae200

// ===== 0x1AE268 ClearBuffer_1AE268 (was 001ae268_ClearBuffer_1AE268.cpp) =====
// 0x1AE268 ClearBuffer_1AE268(a0, buf {+0, +4 data, +8}): clears +0, frees the data (0x2022E0), clears +8 and +4.
#include "ps2x_decomp.h"
namespace fn_001ae268 {
PS2X_DECOMP(0x1AE268, ClearBuffer_1AE268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 1);
    g.st32(buf, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(buf + 4u)});
    g.st32(buf + 8u, 0);
    g.st32(buf + 4u, 0);
    retVoid(ctx);
}
} // namespace fn_001ae268

// ===== 0x1AE2A0 ClearEntries_1AE2A0 (was 001ae2a0_ClearEntries_1AE2A0.cpp) =====
// 0x1AE2A0 ClearEntries_1AE2A0(obj): for each of the obj+0xBC 0x1C-byte entries at obj+0x4C: clears +0, frees +4
// (0x2022E0), clears +4 and +8; then the count is 0.
#include "ps2x_decomp.h"
namespace fn_001ae2a0 {
PS2X_DECOMP(0x1AE2A0, ClearEntries_1AE2A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t e = obj + 0x4Cu;
    const uint32_t count = g.ld32(obj + 0xBCu);
    setReg(ctx, 2, static_cast<int32_t>(count) <= 0 ? count : 0u); // what the loop test leaves in v0
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xBCu)); ++i, e += 0x1Cu)
    {
        g.st32(e, 0);
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(e + 4u)});
        g.st32(e + 4u, 0);
        g.st32(e + 8u, 0);
        setReg(ctx, 2, 0);
    }
    g.st32(obj + 0xBCu, 0);
    retVoid(ctx);
}
} // namespace fn_001ae2a0

// ===== 0x1AE310 AddEntry_1AE310 (was 001ae310_AddEntry_1AE310.cpp) =====
// 0x1AE310 AddEntry_1AE310(obj, name, value): with a name: entry +0xBC (0x1C bytes from +0x4C) gets +0x4C = handle
// 0x1F3648(name, 1), or when there is none the old +0x50 is freed and +0x50 = +0x4C = 0x206EA8(name, 0, 0); +0x54 =
// value; the count +0xBC grows and 0x1AD5A0(obj) runs.
#include "ps2x_decomp.h"
namespace fn_001ae310 {
PS2X_DECOMP(0x1AE310, AddEntry_1AE310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1), value = arg(ctx, 2);
    if (name == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t slot = g.ld32(obj + 0xBCu) * 0x1Cu + obj + 0x50u;
    uint32_t h = call(rdram, ctx, runtime, 0x1F3648u, {name, 1});
    if (h == 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
        h = call(rdram, ctx, runtime, 0x206EA8u, {name, 0, 0});
        g.st32(slot, h);
    }
    setReg(ctx, 5, g.ld32(obj + 0xBCu) * 0x1Cu);
    g.st32(g.ld32(obj + 0xBCu) * 0x1Cu + obj + 0x4Cu, h);
    g.st32(g.ld32(obj + 0xBCu) * 0x1Cu + obj + 0x54u, value);
    setReg(ctx, 3, g.ld32(obj + 0xBCu) * 0x1Cu + obj);
    setReg(ctx, 2, g.ld32(obj + 0xBCu) + 1u);
    g.st32(obj + 0xBCu, g.ld32(obj + 0xBCu) + 1u);
    call(rdram, ctx, runtime, 0x1AD5A0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001ae310

// ===== 0x1AE3E8 SetFieldC4_1AE3E8 (was 001ae3e8_SetFieldC4_1AE3E8.cpp) =====
// 0x1AE3E8 SetFieldC4_1AE3E8(obj, value): the word at +0xC4 of the object = value.
#include "ps2x_decomp.h"
namespace fn_001ae3e8 {
PS2X_DECOMP(0x1AE3E8, SetFieldC4_1AE3E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0xC4, value);
    retVoid(ctx);
}
} // namespace fn_001ae3e8

// ===== 0x1AE3F0 SetFloat18 (was 001ae3f0_SetFloat18.cpp) =====
// 0x1AE3F0 SetFloat18(obj, v f12): float obj+0x18 = v.
#include "ps2x_decomp.h"
namespace fn_001ae3f0 {
PS2X_DECOMP(0x1AE3F0, SetFloat18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(arg(ctx, 0) + 0x18u, ctx->f[12]);
    retVoid(ctx);
}
} // namespace fn_001ae3f0

// ===== 0x1AE418 GetFloat14_1AE418 (was 001ae418_GetFloat14_1AE418.cpp) =====
// 0x1AE418 GetFloat14_1AE418(obj): the float at +0x14 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_001ae418 {
PS2X_DECOMP(0x1AE418, GetFloat14_1AE418, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x14);
    retVoid(ctx);
}
} // namespace fn_001ae418

// ===== 0x1AE420 NotifyAll_1AE420 (was 001ae420_NotifyAll_1AE420.cpp) =====
// 0x1AE420 NotifyAll_1AE420(x): 0x1D1AC8(x), then 0x1ACE58(node, x) for each node of the list at *0x6F8618 (+4 next).
#include "ps2x_decomp.h"
namespace fn_001ae420 {
PS2X_DECOMP(0x1AE420, NotifyAll_1AE420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1D1AC8u, {x});
    setReg(ctx, 2, 0x700000u);
    for (uint32_t node = g.ld32(0x6F8618u); node != 0; node = g.ld32(node + 4u))
        call(rdram, ctx, runtime, 0x1ACE58u, {node, x});
    retVoid(ctx);
}
} // namespace fn_001ae420

// ===== 0x1AE480 Busy_1AE480 (was 001ae480_Busy_1AE480.cpp) =====
// 0x1AE480 Busy_1AE480(): 1 when 0x1D21D0() says so, otherwise whether *0x6F8610 is set (1 or 0).
#include "ps2x_decomp.h"
namespace fn_001ae480 {
PS2X_DECOMP(0x1AE480, Busy_1AE480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t flag = g.ld32(0x6F8610u) != 0 ? 1u : 0u;
    call(rdram, ctx, runtime, 0x1D21D0u, {});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : flag);
}
} // namespace fn_001ae480

// ===== 0x1AE4C8 DestroyList69B8C0_1AE4C8 (was 001ae4c8_DestroyList69B8C0_1AE4C8.cpp) =====
// 0x1AE4C8 DestroyList69B8C0_1AE4C8(self, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable;
// nodes {+0 next, +4 prev}}: sets the vtable 0x69B8C0, unlinks every node from the head (the nodes themselves are
// not freed here), then frees self when flags bit 0 is set.
#include "ps2x_decomp.h"
namespace fn_001ae4c8 {
PS2X_DECOMP(0x1AE4C8, DestroyList69B8C0_1AE4C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(self + 0xCu, 0x69B8C0u);
    setReg(ctx, 3, g.ld32(self + 4u));
    for (uint32_t node = g.ld32(self + 4u); node != 0; node = g.ld32(self + 4u))
    {
        setReg(ctx, 3, node);
        const uint32_t prev = g.ld32(node + 4u);
        const uint32_t next = g.ld32(node);
        if (prev == 0)
            g.st32(self + 4u, next);
        else
            g.st32(prev, next);
        const uint32_t next2 = g.ld32(node);
        setReg(ctx, 6, next2);
        const uint32_t prev2 = g.ld32(node + 4u);
        if (next2 == 0)
            g.st32(self + 8u, prev2);
        else
            g.st32(next2 + 4u, prev2);
        g.st32(self, g.ld32(self) - 1u);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1u));
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(self)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001ae4c8

// ===== 0x1AE560 GlobalCtors_1AE560 (was 001ae560_GlobalCtors_1AE560.cpp) =====
// 0x1AE560 GlobalCtors_1AE560(): constructs this file's globals: StaticInit_1ADFC8(1, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 1). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001ae560 {
PS2X_DECOMP(0x1AE560, GlobalCtors_1AE560, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1ADFC8u, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001ae560

// ===== 0x1AE580 GlobalDtors_1AE580 (was 001ae580_GlobalDtors_1AE580.cpp) =====
// 0x1AE580 GlobalDtors_1AE580(): destroys this file's globals: StaticInit_1ADFC8(0, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 0). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"
namespace fn_001ae580 {
PS2X_DECOMP(0x1AE580, GlobalDtors_1AE580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1ADFC8u, {0u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001ae580

// ===== 0x1AE5A0 ConstructMenuBase_1AE5A0 (was 001ae5a0_ConstructMenuBase_1AE5A0.cpp) =====
// 0x1AE5A0 ConstructMenuBase(object, reader, block, parent): base constructor of the menu objects. Sets the vtable
// +0x258 = 0x69BAD8, +0x20 = 1, clears +0..+0x4C (the list +0x30 gets the vtable 0x69BBE8 at +0x3C), +0x50..+0x24F
// and +0x254, sets +0x250..+0x253 to 0xFF and keeps a given block in +0x44. With a reader it then reads, by quoted key:
// the name (ReadQuotedText 0x197CB0 into a cleared buffer; copied with DuplicateString into +0x48 and hashed, IdHash
// with -1, into +0x4C), the flag +0x18 (copied to +0x10), the floats +0..+0xC, the flag +0x2C, the colour number
// (default 0xFFFFFFFF, stored as four bytes at +0x250..+0x253 highest first), the 16 texts named by the key table at
// 0x3390F8 (each copied to +0x54 + 12i and hashed into +0x58 + 12i), two more texts that replace the entries numbered
// by Global339230 / Global339234 (the old copy deleted), and the flag +0x24. The object is added to the block
// (AddUnique_1B2548) and to a parent (AddChild_1AF1A0, then a float key read into a local), and the flag +0x254 is
// read. Returns the object.
#include "ps2x_decomp.h"
namespace fn_001ae5a0 {
PS2X_DECOMP(0x1AE5A0, ConstructMenuBase, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), reader = arg(ctx, 1), block = arg(ctx, 2), parent = arg(ctx, 3);
    const Frame frame(ctx, 0x1B0);
    const int saves[10][2] = {{16, 0x1A0}, {17, 0x190}, {18, 0x180}, {19, 0x170}, {20, 0x160},
                              {21, 0x150}, {22, 0x140}, {23, 0x130}, {30, 0x120}, {31, 0x110}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, object);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto with3 = [&](uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        setReg(ctx, 6, a2);
        return callAt(fn);
    };
    constexpr uint32_t kMemset = 0x3124F4u, kFloat = 0x197BA0u, kFlag = 0x197A90u, kText = 0x197CB0u;
    constexpr uint32_t kCopy = 0x206D58u, kHash = 0x197100u;
    const auto readText = [&](uint32_t key, uint32_t buffer) {
        setReg(ctx, 7, 0x80u);
        return with3(kText, reader, key, buffer);
    };
    setReg(ctx, 16, object);
    setReg(ctx, 17, block);
    setReg(ctx, 18, reader);

    g.st32(object + 0x20u, 1u);
    g.st32(object + 0x258u, 0x69BAD8u);
    for (uint32_t off = 0; off < 0x50u; off += 4)
        if (off != 0x20u)
            g.st32(object + off, 0u);
    g.st32(object + 0x3Cu, 0x69BBE8u);
    g.st32(frame.at(0x108u), parent);
    g.st32(object + 0x254u, 0u);
    setReg(ctx, 8, 0x69BBE8u);
    setReg(ctx, 3, 1u);
    setReg(ctx, 2, object + 0x30u);
    with3(kMemset, object + 0x50u, 0u, 0xC0u);
    with3(kMemset, object + 0x110u, 0u, 0x40u);
    with3(kMemset, object + 0x150u, 0u, 0x100u);
    with3(kMemset, object + 0x250u, 0xFFu, 4u);
    if (block != 0)
        g.st32(object + 0x44u, block);
    const uint32_t name = frame.at(0u);
    setReg(ctx, 4, name);
    if (reader == 0)
        return finish();

    with3(kMemset, name, 0u, 0x80u);
    readText(0x69B9E8u, name);
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(name)))));
    setReg(ctx, 5, 0x6A0000u);
    if (g.ld8(name) != 0)
    {
        setReg(ctx, 4, name);
        setReg(ctx, 5, 0u);
        const uint32_t copy = callAt(kCopy); // DuplicateString
        g.st32(object + 0x48u, copy);
        if (copy != 0)
        {
            setReg(ctx, 4, copy);
            setReg(ctx, 5, 0xFFFFFFFFu);
            g.st32(object + 0x4Cu, callAt(kHash)); // IdHash
        }
    }
    with3(kFlag, reader, 0x69B9F0u, object + 0x18u);
    setReg(ctx, 23, object + 0x24u);
    setReg(ctx, 3, g.ld32(object + 0x18u));
    g.st32(object + 0x10u, g.ld32(object + 0x18u));
    with3(kFloat, reader, 0x69BA00u, object);
    setReg(ctx, 30, object + 0x254u);
    with3(kFloat, reader, 0x69BA08u, object + 4u);
    setReg(ctx, 17, object + 0x58u);
    with3(kFloat, reader, 0x69BA10u, object + 8u);
    setReg(ctx, 21, 0xFu);
    with3(kFloat, reader, 0x69BA18u, object + 0xCu);
    with3(kFlag, reader, 0x69BA20u, object + 0x2Cu);
    const uint32_t colour = frame.at(0x100u);
    setReg(ctx, 2, 0xFFFFFFFFu);
    g.st32(colour, 0xFFFFFFFFu);
    with3(0x197DC8u, reader, 0x69BA28u, colour); // ReadQuotedNumber
    const uint32_t value = g.ld32(colour);
    const uint32_t text = frame.at(0x80u);
    setReg(ctx, 20, text);
    setReg(ctx, 7, g.ld8(colour));
    setReg(ctx, 3, value >> 24);
    setReg(ctx, 2, value >> 16);
    g.st8(object + 0x252u, static_cast<uint8_t>(value >> 8));
    g.st8(object + 0x250u, static_cast<uint8_t>(value >> 24));
    g.st8(object + 0x251u, static_cast<uint8_t>(value >> 16));
    g.st8(object + 0x253u, g.ld8(colour));
    setReg(ctx, 22, text);
    with3(kMemset, text, 0u, 0x80u);
    setReg(ctx, 19, 0x3390F8u);
    for (uint32_t i = 0; i < 16u; ++i)
    {
        with3(kMemset, text, 0u, 0x80u);
        readText(g.ld32(0x3390F8u + 4u * i), text);
        const int8_t first = static_cast<int8_t>(g.ld8(text));
        setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(first)));
        setReg(ctx, 4, text);
        if (first != 0)
        {
            setReg(ctx, 5, 0u);
            const uint32_t copy = callAt(kCopy); // DuplicateString
            setReg(ctx, 5, 0xFFFFFFFFu);
            setReg(ctx, 4, copy);
            g.st32(object + 0x54u + 12u * i, copy);
            g.st32(object + 0x58u + 12u * i, callAt(kHash)); // IdHash
        }
        setReg(ctx, 17, object + 0x58u + 12u * (i + 1u));
        setReg(ctx, 21, 14u - i);
        setReg(ctx, 19, 0x3390F8u + 4u * (i + 1u));
    }
    // two texts that replace the entries numbered by the two globals
    const auto replace = [&](uint32_t key, uint32_t global) {
        const uint32_t got = readText(key, text);
        setReg(ctx, 5, 0x6A0000u);
        if (got == 0)
            return;
        const uint32_t index = callAt(global);
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(index)) * 12;
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        setReg(ctx, 3, 12u);
        const uint32_t entry = object + static_cast<uint32_t>(product) + 0x50u;
        setReg(ctx, 2, static_cast<uint32_t>(product) + 0x50u);
        setReg(ctx, 17, entry);
        const uint32_t old = g.ld32(entry + 4u);
        setReg(ctx, 4, old);
        if (old != 0)
            callAt(0x2022E0u); // OperatorDelete
        setReg(ctx, 4, text);
        setReg(ctx, 5, 0u);
        g.st32(entry + 4u, callAt(kCopy)); // DuplicateString
        setReg(ctx, 4, text);
        setReg(ctx, 5, 0xFFFFFFFFu);
        g.st32(entry + 8u, callAt(kHash)); // IdHash
    };
    replace(0x69BA30u, 0x1B3888u); // Global339230
    replace(0x69BA40u, 0x1B3898u); // Global339234
    with3(kFlag, reader, 0x69BA50u, object + 0x24u);
    setReg(ctx, 4, g.ld32(object + 0x44u));
    setReg(ctx, 5, object);
    callAt(0x1B2548u); // AddUnique_1B2548
    const uint32_t owner = g.ld32(frame.at(0x108u));
    setReg(ctx, 2, owner);
    setReg(ctx, 5, object);
    if (owner != 0)
    {
        setReg(ctx, 4, owner);
        callAt(0x1AF1A0u); // AddChild_1AF1A0
        g.st32(frame.at(0x104u), 0u);
        with3(kFloat, reader, 0x69BA70u, frame.at(0x104u));
    }
    with3(kFlag, reader, 0x69BA80u, object + 0x254u);
    finish();
}
} // namespace fn_001ae5a0

// ===== 0x1AE9B0 UseSlot_1AE9B0 (was 001ae9b0_UseSlot_1AE9B0.cpp) =====
// 0x1AE9B0 UseSlot_1AE9B0(obj, slot, amount): slots 13 and 12 go straight to the object's methods +0x90 / +0x98
// (self, slot, amount). Other slots below 14 that 0x1AF4F0(obj, slot) accepts: with a linked id (+0x54 + slot*12)
// and a list (+0x44), walks 0x1B2650(list, id) to the first item whose +0x14 is clear, calls its method +0x58
// (item, slot, obj) and then the object's +0x60 (self, slot, 1); a missing item reports the current entry at
// 0x6B43B0 (0x1FF460) unless it is the one at 0x701A70 or empty, and reaching the object itself stops. Without an
// id or list, the holder at +0x40 gets method +0x50 (holder, slot, amount), or with no holder the object's +0x60
// (self, slot, 0).
// The function list runs this entry on into the next functions; only this first function is written here.
// Method `method` of `target`: self = target + the table's 16-bit offset; only the listed arguments are set.
#include "ps2x_decomp.h"
namespace fn_001ae9b0 {
PS2X_DECOMP(0x1AE9B0, UseSlot_1AE9B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), slot = arg(ctx, 1);
    const float amount = ctx->f[12];
    Frame f(ctx, 0x70);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x50u), q[0]);
        g.st64(f.at(0x58u), q[1]);
        g.st64(f.at(0x40u), q[2]);
        g.st64(f.at(0x48u), q[3]);
        g.st64(f.at(0x30u), q[4]);
        g.st64(f.at(0x38u), q[5]);
        g.st64(f.at(0x20u), q[6]);
        g.st64(f.at(0x28u), q[7]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x60u), ctx->f[20]);
    }
    auto methodOf = [&](uint32_t target, uint32_t method, uint32_t& fn)
    {
        const uint32_t table = g.ld32(target + 0x258u);
        fn = g.ld32(table + method + 4u);
        return target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + method))));
    };
    uint32_t fn;
    if (slot == 13 || slot == 12)
    {
        const uint32_t self = methodOf(obj, slot == 13 ? 0x90u : 0x98u, fn);
        ctx->f[12] = amount;
        call(rdram, ctx, runtime, fn, {self, slot});
        retVoid(ctx);
        return;
    }
    if (slot >= 14 || call(rdram, ctx, runtime, 0x1AF4F0u, {obj, slot}) == 0)
    {
        if (slot >= 14)
            setReg(ctx, 2, 0); // v0 still holds the failed "slot < 14" test
        retVoid(ctx);
        return;
    }
    if (g.ld32(obj + slot * 12u + 0x54u) != 0 && g.ld32(obj + 0x44u) != 0)
    {
        uint32_t item = obj;
        for (;;)
        {
            const uint32_t id = slot < 16 ? g.ld32(item + slot * 12u + 0x54u) : 0;
            item = call(rdram, ctx, runtime, 0x1B2650u, {g.ld32(obj + 0x44u), id});
            if (item == 0)
            {
                const uint32_t entry = g.ld32(0x6B43B0u);
                setReg(ctx, 2, 0x6B0000u); // v0 keeps the address's upper half, or the empty entry's 0
                if (entry != g.ld32(0x701A70u))
                    setReg(ctx, 2, g.ld32(entry));
                if (entry != g.ld32(0x701A70u) && g.ld32(entry) != 0)
                {
                    g.st32(f.at(0), entry);
                    g.st32(f.at(4), 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), entry});
                }
                break;
            }
            if (g.ld32(item + 0x14u) == 0)
            {
                uint32_t self = methodOf(item, 0x58u, fn);
                call(rdram, ctx, runtime, fn, {self, slot, obj});
                self = methodOf(obj, 0x60u, fn);
                call(rdram, ctx, runtime, fn, {self, slot, 1});
                break;
            }
            if (item == obj)
            {
                setReg(ctx, 2, g.ld32(item + 0x14u)); // v0 keeps the busy flag
                break;
            }
        }
        retVoid(ctx);
        return;
    }
    const uint32_t holder = g.ld32(obj + 0x40u);
    if (holder != 0)
    {
        const uint32_t self = methodOf(holder, 0x50u, fn);
        ctx->f[12] = amount;
        call(rdram, ctx, runtime, fn, {self, slot, holder});
    }
    else
    {
        const uint32_t self = methodOf(obj, 0x60u, fn);
        call(rdram, ctx, runtime, fn, {self, slot, 0});
    }
    retVoid(ctx);
}
} // namespace fn_001ae9b0

// ===== 0x1AEB78 PlaySlotSound_1AEB78 (was 001aeb78_PlaySlotSound_1AEB78.cpp) =====
// 0x1AEB78 PlaySlotSound_1AEB78(self, slot, on): when self's settings (+0x44) have something in slot (+0x1D0 +
// 4 * slot) and the slot has a sound, fires the sound reference for it (NotifyAndRelease on a {ref, 0} pair on the
// stack, unless the ref is the empty one [0x701A70] or already gone): slots 0, 2, 3 -> [0x6B43B8] when on, else
// [0x6B43C0]; 1 -> [0x6B43C8] / [0x6B43C0]; 4-7 -> [0x6B4390] / [0x6B4398] / [0x6B43A0] / [0x6B43A8] when on, else
// [0x6B43B0]; 10, 11 -> [0x6B4400] / [0x6B43B0]; 8, 9, 12, 13 have no sound (jump table 0x69BAA0).
#include "ps2x_decomp.h"
namespace fn_001aeb78 {
PS2X_DECOMP(0x1AEB78, PlaySlotSound_1AEB78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        retVoid(ctx);
    };
    const uint32_t self = arg(ctx, 0);
    const uint64_t slot = reg64(ctx, 5);
    const bool on = reg64(ctx, 6) != 0;
    const uint32_t offset = static_cast<uint32_t>(slot) << 2;
    setReg(ctx, 4, offset);
    const uint32_t entry = g.ld32(self + 0x44u) + offset;
    setReg(ctx, 2, entry);
    setReg(ctx, 3, g.ld32(entry + 0x1D0u));
    setReg(ctx, 2, slot < 14u ? 1u : 0u);
    if (g.ld32(entry + 0x1D0u) == 0)
        return finish();
    setReg(ctx, 2, 0x6A0000u);
    if (slot >= 14u)
        return finish();
    setReg(ctx, 2, offset + 0x69BAA0u);
    setReg(ctx, 3, g.ld32(offset + 0x69BAA0u));
    uint32_t ref;
    switch (slot)
    {
    case 0:
    case 2:
    case 3: ref = on ? 0x6B43B8u : 0x6B43C0u; break;
    case 1: ref = on ? 0x6B43C8u : 0x6B43C0u; break;
    case 4: ref = on ? 0x6B4390u : 0x6B43B0u; break;
    case 5: ref = on ? 0x6B4398u : 0x6B43B0u; break;
    case 6: ref = on ? 0x6B43A0u : 0x6B43B0u; break;
    case 7: ref = on ? 0x6B43A8u : 0x6B43B0u; break;
    case 10:
    case 11: ref = on ? 0x6B4400u : 0x6B43B0u; break;
    default: return finish(); // 8, 9, 12, 13: no sound
    }
    setReg(ctx, 2, ref);
    setReg(ctx, 3, 0x700000u);
    const uint32_t sound = g.ld32(ref);
    setReg(ctx, 4, sound);
    setReg(ctx, 2, g.ld32(0x701A70u));
    if (sound == g.ld32(0x701A70u))
        return finish();
    setReg(ctx, 2, g.ld32(sound));
    if (g.ld32(sound) == 0)
        return finish();
    const uint32_t pair = frame.at(0u);
    g.st32(pair, sound);
    setReg(ctx, 4, pair);
    g.st32(pair + 4u, 0u);
    call(rdram, ctx, runtime, 0x1FF460u, {}); // NotifyAndRelease(&{sound, 0})
    finish();
}
} // namespace fn_001aeb78

// ===== 0x1AECD8 Clear20_1AECD8 (was 001aecd8_Clear20_1AECD8.cpp) =====
// 0x1AECD8 Clear20_1AECD8(obj): clears the word at obj +0x20.
#include "ps2x_decomp.h"
namespace fn_001aecd8 {
PS2X_DECOMP(0x1AECD8, Clear20_1AECD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x20u, 0u);
    retVoid(ctx);
}
} // namespace fn_001aecd8

// ===== 0x1AECE0 ReturnSelf_1AECE0 (was 001aece0_ReturnSelf_1AECE0.cpp) =====
// 0x1AECE0 ReturnSelf_1AECE0(obj): returns obj.
#include "ps2x_decomp.h"
namespace fn_001aece0 {
PS2X_DECOMP(0x1AECE0, ReturnSelf_1AECE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_001aece0

// ===== 0x1AECE8 Nothing_1AECE8 (was 001aece8_Nothing_1AECE8.cpp) =====
// 0x1AECE8 Nothing_1AECE8(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aece8 {
PS2X_DECOMP(0x1AECE8, Nothing_1AECE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aece8

// ===== 0x1AECF0 Return1_1AECF0 (was 001aecf0_Return1_1AECF0.cpp) =====
// 0x1AECF0 Return1_1AECF0(): returns 1 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aecf0 {
PS2X_DECOMP(0x1AECF0, Return1_1AECF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1u);
}
} // namespace fn_001aecf0

// ===== 0x1AED00 Nothing_1AED00 (was 001aed00_Nothing_1AED00.cpp) =====
// 0x1AED00 Nothing_1AED00(): does nothing (an empty virtual function, reached only through a vtable). (funcs2 starts it 2 words early, a dead tail.)
#include "ps2x_decomp.h"
namespace fn_001aed00 {
PS2X_DECOMP(0x1AED00, Nothing_1AED00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed00

// ===== 0x1AED08 Nothing_1AED08 (was 001aed08_Nothing_1AED08.cpp) =====
// 0x1AED08 Nothing_1AED08(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed08 {
PS2X_DECOMP(0x1AED08, Nothing_1AED08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed08

// ===== 0x1AED10 Nothing_1AED10 (was 001aed10_Nothing_1AED10.cpp) =====
// 0x1AED10 Nothing_1AED10(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed10 {
PS2X_DECOMP(0x1AED10, Nothing_1AED10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed10

// ===== 0x1AED18 ReturnZeroF_1AED18 (was 001aed18_ReturnZeroF_1AED18.cpp) =====
// 0x1AED18 ReturnZeroF_1AED18(): returns 0.0f in f0 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed18 {
PS2X_DECOMP(0x1AED18, ReturnZeroF_1AED18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_001aed18

// ===== 0x1AED28 Set10_1AED28 (was 001aed28_Set10_1AED28.cpp) =====
// 0x1AED28 Set10_1AED28(obj, value): stores value at obj +0x10.
#include "ps2x_decomp.h"
namespace fn_001aed28 {
PS2X_DECOMP(0x1AED28, Set10_1AED28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x10u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001aed28

// ===== 0x1AED30 Nothing_1AED30 (was 001aed30_Nothing_1AED30.cpp) =====
// 0x1AED30 Nothing_1AED30(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed30 {
PS2X_DECOMP(0x1AED30, Nothing_1AED30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed30

// ===== 0x1AED38 Nothing_1AED38 (was 001aed38_Nothing_1AED38.cpp) =====
// 0x1AED38 Nothing_1AED38(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed38 {
PS2X_DECOMP(0x1AED38, Nothing_1AED38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed38

// ===== 0x1AED40 Nothing_1AED40 (was 001aed40_Nothing_1AED40.cpp) =====
// 0x1AED40 Nothing_1AED40(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed40 {
PS2X_DECOMP(0x1AED40, Nothing_1AED40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed40

// ===== 0x1AED48 Nothing_1AED48 (was 001aed48_Nothing_1AED48.cpp) =====
// 0x1AED48 Nothing_1AED48(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed48 {
PS2X_DECOMP(0x1AED48, Nothing_1AED48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed48

// ===== 0x1AED50 Nothing_1AED50 (was 001aed50_Nothing_1AED50.cpp) =====
// 0x1AED50 Nothing_1AED50(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed50 {
PS2X_DECOMP(0x1AED50, Nothing_1AED50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed50

// ===== 0x1AED58 Nothing_1AED58 (was 001aed58_Nothing_1AED58.cpp) =====
// 0x1AED58 Nothing_1AED58(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed58 {
PS2X_DECOMP(0x1AED58, Nothing_1AED58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed58

// ===== 0x1AED60 Nothing_1AED60 (was 001aed60_Nothing_1AED60.cpp) =====
// 0x1AED60 Nothing_1AED60(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"
namespace fn_001aed60 {
PS2X_DECOMP(0x1AED60, Nothing_1AED60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001aed60

// ===== 0x1AED68 Set20_1AED68 (was 001aed68_Set20_1AED68.cpp) =====
// 0x1AED68 Set20_1AED68(obj, value): stores value at obj +0x20.
#include "ps2x_decomp.h"
namespace fn_001aed68 {
PS2X_DECOMP(0x1AED68, Set20_1AED68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x20u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001aed68

// ===== 0x1AED70 Set24_1AED70 (was 001aed70_Set24_1AED70.cpp) =====
// 0x1AED70 Set24_1AED70(obj, value): stores value at obj +0x24.
#include "ps2x_decomp.h"
namespace fn_001aed70 {
PS2X_DECOMP(0x1AED70, Set24_1AED70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x24u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001aed70

// ===== 0x1AED80 FindName_1AED80 (was 001aed80_FindName_1AED80.cpp) =====
// 0x1AED80 FindName_1AED80(name): the index (0..15) of the first of the 16 names at 0x3390F8 that 0x317258(entry,
// name) says equals name (returns 0), or 50 when none does.
#include "ps2x_decomp.h"
namespace fn_001aed80 {
PS2X_DECOMP(0x1AED80, FindName_1AED80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    for (uint32_t i = 0; i < 16; ++i)
    {
        if (call(rdram, ctx, runtime, 0x317258u, {g.ld32(0x3390F8u + i * 4u), name}) == 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 50);
}
} // namespace fn_001aed80

// ===== 0x1AEDF0 DestroyList69BBE8_1AEDF0 (was 001aedf0_DestroyList69BBE8_1AEDF0.cpp) =====
// 0x1AEDF0 DestroyList69BBE8_1AEDF0(self, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable;
// nodes {+4 next, +8 prev}}: sets the vtable 0x69BBE8, unlinks and deletes every node from the head, then frees
// self when flags bit 0 is set.
#include "ps2x_decomp.h"
namespace fn_001aedf0 {
PS2X_DECOMP(0x1AEDF0, DestroyList69BBE8_1AEDF0, ps2x_decomp::Calls)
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
    setReg(ctx, 2, 0x69BBE8u);
    g.st32(self + 0xCu, 0x69BBE8u);
    setReg(ctx, 3, g.ld32(self + 4u));
    setReg64(ctx, 17, flags);
    for (uint32_t node = g.ld32(self + 4u); node != 0; node = g.ld32(self + 4u))
    {
        setReg(ctx, 4, node);
        const uint32_t prev = g.ld32(node + 8u);
        const uint32_t next = g.ld32(node + 4u);
        if (prev == 0)
            g.st32(self + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u);
        const uint32_t prev2 = g.ld32(node + 8u);
        if (next2 == 0)
            g.st32(self + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
        setReg(ctx, 3, next2);
        setReg(ctx, 2, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
        g.st32(self, g.ld32(self) - 1u);
        setReg(ctx, 2, g.ld32(self + 4u));
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1u));
    if (flags & 1u)
    {
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(self)
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001aedf0

// ===== 0x1AEEA0 Destroy_1AEEA0 (was 001aeea0_Destroy_1AEEA0.cpp) =====
// 0x1AEEA0 Destroy_1AEEA0(obj, free): vtable 0x69BAD8 at +0x258; the buffer at +0x48 is freed and cleared; the list
// at +0x30 {count, head, tail} (vtable 0x69BBE8 at +0x3C; node: +4 next, +8 prev) frees each node from the head;
// with bit 0 of free, obj is freed (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001aeea0 {
PS2X_DECOMP(0x1AEEA0, Destroy_1AEEA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t freeIt = reg64(ctx, 5);
    g.st32(obj + 0x258u, 0x69BAD8u);
    const uint32_t buf = g.ld32(obj + 0x48u);
    setReg(ctx, 4, buf);
    if (buf != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {buf});
        g.st32(obj + 0x48u, 0);
    }
    const uint32_t list = obj + 0x30u;
    setReg(ctx, 2, 0x69BBE8u);
    setReg(ctx, 3, g.ld32(list + 4u));
    g.st32(list + 0xCu, 0x69BBE8u);
    if (g.ld32(list + 4u) != 0)
    {
        uint32_t node = g.ld32(list + 4u);
        setReg(ctx, 4, node);
        while (node != 0)
        {
            if (g.ld32(node + 8u) == 0)
                g.st32(list + 4u, g.ld32(node + 4u));
            else
                g.st32(g.ld32(node + 8u) + 4u, g.ld32(node + 4u));
            if (g.ld32(node + 4u) == 0)
                g.st32(list + 8u, g.ld32(node + 8u));
            else
                g.st32(g.ld32(node + 4u) + 8u, g.ld32(node + 8u));
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1u);
            node = g.ld32(list + 4u);
            setReg(ctx, 2, node);
            setReg(ctx, 4, node);
        }
    }
    if (freeIt & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001aeea0

// ===== 0x1AEF80 UpdateFlag14From17E428 (was 001aef80_UpdateFlag14From17E428.cpp) =====
// 0x1AEF80 UpdateFlag14From17E428(obj): obj+0x20 = 1; if obj+0x254 is set: obj+0x14 = 0 when 0x17E428(9) > 0.0,
// else 1.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001aef80 {
PS2X_DECOMP(0x1AEF80, UpdateFlag14From17E428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 1);
    const uint32_t on = g.ld32(obj + 0x254u);
    if (on == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x17E428u, {9u});
    ctx->f[1] = 0.0f;
    g.st32(obj + 0x14u, FPU_C_OLT_S(0.0f, ctx->f[0]) ? 0u : 1u);
    retVoid(ctx);
}
} // namespace fn_001aef80

// ===== 0x1AEFE0 ForEachChild24_1AEFE0 (was 001aefe0_ForEachChild24_1AEFE0.cpp) =====
// 0x1AEFE0 ForEachChild24_1AEFE0(obj, x): for each node of the list at obj+0x34 (+0 item, +4 next) with an item, the
// item's method 0x24 (vtable at +0x258) with x.
#include "ps2x_decomp.h"
namespace fn_001aefe0 {
PS2X_DECOMP(0x1AEFE0, ForEachChild24_1AEFE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 1);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        setReg(ctx, 5, x);
        setReg(ctx, 6, item);
        if (item == 0)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x20u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x24u), {self, x, item});
    }
    retVoid(ctx);
}
} // namespace fn_001aefe0

// ===== 0x1AF040 ForEach_1AF040 (was 001af040_ForEach_1AF040.cpp) =====
// 0x1AF040 ForEach_1AF040(obj, x): when +0x20 is set, each item of the list at +0x34 (node: +0 item, +4 next) gets
// method 0x14 (vtable at +0x258) with x.
#include "ps2x_decomp.h"
namespace fn_001af040 {
PS2X_DECOMP(0x1AF040, ForEach_1AF040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    setReg(ctx, 2, g.ld32(obj + 0x20u));
    if (g.ld32(obj + 0x20u) == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t node = g.ld32(obj + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        setReg(ctx, 6, item);
        setReg64(ctx, 5, x);
        if (item == 0)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t fn = g.ld32(vt + 0x14u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn,
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))))});
    }
    retVoid(ctx);
}
} // namespace fn_001af040

// ===== 0x1AF0B0 NotifyChildren_1AF0B0 (was 001af0b0_NotifyChildren_1AF0B0.cpp) =====
// 0x1AF0B0 NotifyChildren_1AF0B0(self, arg): when self is active (+0x20), goes through its child list (+0x34; nodes
// {+0 child, +4 next}) and calls each active child's (+0x24) virtual function at slot +0x18 of the vtable at
// child+0x258 with arg.
#include "ps2x_decomp.h"
namespace fn_001af0b0 {
PS2X_DECOMP(0x1AF0B0, NotifyChildren_1AF0B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    const uint64_t argReg = reg64(ctx, 5);
    setReg(ctx, 2, g.ld32(self + 0x20u));
    setReg64(ctx, 17, argReg);
    if (g.ld32(self + 0x20u) != 0)
    {
        for (uint32_t node = g.ld32(self + 0x34u); node != 0; node = g.ld32(node + 4u))
        {
            setReg(ctx, 16, node);
            const uint32_t child = g.ld32(node);
            setReg(ctx, 6, child);
            setReg(ctx, 2, g.ld32(child + 0x24u));
            setReg64(ctx, 5, argReg);
            if (g.ld32(child + 0x24u) == 0)
                continue;
            const uint32_t vtable = g.ld32(child + 0x258u);
            setReg(ctx, 2, vtable);
            const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x18u));
            const uint32_t fn = g.ld32(vtable + 0x1Cu);
            setReg(ctx, 3, fn);
            setReg(ctx, 4, child + static_cast<uint32_t>(adjust));
            call(rdram, ctx, runtime, fn, {}); // child->virtual +0x18(arg)
        }
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001af0b0

// ===== 0x1AF120 Attach_1AF120 (was 001af120_Attach_1AF120.cpp) =====
// 0x1AF120 Attach_1AF120(obj, other): other's method 0x34 (vtable at +0x258) when other is set, obj+0x10 = 1,
// then 0x1AF4F0(obj, 14).
#include "ps2x_decomp.h"
namespace fn_001af120 {
PS2X_DECOMP(0x1AF120, Attach_1AF120, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1);
    if (reg64(ctx, 5) != 0)
    {
        const uint32_t vt = g.ld32(other + 0x258u);
        const uint32_t self = other + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x30u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x34u), {self, other});
    }
    g.st32(obj + 0x10u, 1);
    call(rdram, ctx, runtime, 0x1AF4F0u, {obj, 0xEu});
    retVoid(ctx);
}
} // namespace fn_001af120

// ===== 0x1AF170 SetMode15_1AF170 (was 001af170_SetMode15_1AF170.cpp) =====
// 0x1AF170 SetMode15_1AF170(obj): 0x1AF4F0(obj, 15), then clears obj+0x10.
#include "ps2x_decomp.h"
namespace fn_001af170 {
PS2X_DECOMP(0x1AF170, SetMode15_1AF170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF4F0u, {obj, 0xFu});
    g.st32(obj + 0x10u, 0);
    retVoid(ctx);
}
} // namespace fn_001af170

// ===== 0x1AF1A0 AddChild_1AF1A0 (was 001af1a0_AddChild_1AF1A0.cpp) =====
// 0x1AF1A0 AddChild_1AF1A0(obj, item): appends a new node {item, next 0, prev} to the list at obj+0x30 {count, head,
// tail} and sets item+0x40 = obj (nothing for no item).
#include "ps2x_decomp.h"
namespace fn_001af1a0 {
PS2X_DECOMP(0x1AF1A0, AddChild_1AF1A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t list = obj + 0x30u;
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
    const uint32_t n = g.ld32(obj + 0x30u) + 1u;
    g.st32(obj + 0x30u, n);
    g.st32(item + 0x40u, obj);
    setReg(ctx, 3, node);
    ret(ctx, n);
}
} // namespace fn_001af1a0

// ===== 0x1AF228 SetSlot110 (was 001af228_SetSlot110.cpp) =====
// 0x1AF228 SetSlot110(obj, i, value): when value is not 0, obj+0x110 + i*4 = value. v0 is left as i*4, or
// obj + i*4 when it stores, as in the game.
#include "ps2x_decomp.h"
namespace fn_001af228 {
PS2X_DECOMP(0x1AF228, SetSlot110, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1), value = arg(ctx, 2);
    uint32_t v0 = i << 2;
    if (reg64(ctx, 6) != 0)
    {
        v0 = obj + v0;
        g.st32(v0 + 0x110u, value);
    }
    ret(ctx, v0);
}
} // namespace fn_001af228

// ===== 0x1AF240 FindReadyItemUp (was 001af240_FindReadyItemUp.cpp) =====
// 0x1AF240 FindReadyItemUp(obj): the first item of obj's list (+0x34, nodes {item, next}) whose +0x20 and +0x10 are
// both set; if none, the same for the object at obj+0x40 (recursively); 0 at the end.
#include "ps2x_decomp.h"
namespace fn_001af240 {
PS2X_DECOMP(0x1AF240, FindReadyItemUp, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t n = g.ld32(obj + 0x34u); n != 0; n = g.ld32(n + 4u))
    {
        const uint32_t item = g.ld32(n);
        if (g.ld32(item + 0x20u) != 0 && g.ld32(item + 0x10u) != 0)
            return ret(ctx, item);
    }
    const uint32_t up = g.ld32(obj + 0x40u);
    if (up == 0)
        return ret(ctx, 0);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1AF240u, {up});
    retVoid(ctx);
}
} // namespace fn_001af240

// ===== 0x1AF2B8 ForEachChild6C_1AF2B8 (was 001af2b8_ForEachChild6C_1AF2B8.cpp) =====
// 0x1AF2B8 ForEachChild6C_1AF2B8(obj, x): for each node of the list at obj+0x34 (+0 item, +4 next), the item's method
// 0x6C (vtable at +0x258) with x.
#include "ps2x_decomp.h"
namespace fn_001af2b8 {
PS2X_DECOMP(0x1AF2B8, ForEachChild6C_1AF2B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 1);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x68u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x6Cu), {self, x, item});
    }
    retVoid(ctx);
}
} // namespace fn_001af2b8

// ===== 0x1AF310 ResetChildren_1AF310 (was 001af310_ResetChildren_1AF310.cpp) =====
// 0x1AF310 ResetChildren_1AF310(obj): for each node of the list at obj+0x34 (+0 item, +4 next): the item's method
// 0xB4 (vtable at +0x258) with 0, then method 0x2C with 0 when the item's +0x18 is set.
#include "ps2x_decomp.h"
namespace fn_001af310 {
PS2X_DECOMP(0x1AF310, ResetChildren_1AF310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xB4u),
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xB0u)))), 0});
        setReg(ctx, 5, 0);
        setReg(ctx, 2, g.ld32(item + 0x18u));
        if (g.ld32(item + 0x18u) != 0)
        {
            vt = g.ld32(item + 0x258u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x2Cu),
                 {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x28u)))), 0});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001af310

// ===== 0x1AF388 RestartChildren_1AF388 (was 001af388_RestartChildren_1AF388.cpp) =====
// 0x1AF388 RestartChildren_1AF388(obj): for each node of the list at obj+0x34 (+0 item, +4 next): the item's method
// 0xB4 (vtable at +0x258) with 0, method 0x84, and method 0xB4 with 1 again when the item's +0x18 is set.
#include "ps2x_decomp.h"
namespace fn_001af388 {
PS2X_DECOMP(0x1AF388, RestartChildren_1AF388, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        auto self = [&](uint32_t vt, uint32_t off) { return item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + off)))); };
        uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xB4u), {self(vt, 0xB0u), 0});
        vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0x84u), {self(vt, 0x80u)});
        const uint32_t active = g.ld32(item + 0x18u);
        setReg(ctx, 2, active);
        setReg(ctx, 5, 1);
        if (active != 0)
        {
            vt = g.ld32(item + 0x258u);
            call(rdram, ctx, runtime, g.ld32(vt + 0xB4u), {self(vt, 0xB0u), 1});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001af388

// ===== 0x1AF418 Message_1AF418 (was 001af418_Message_1AF418.cpp) =====
// 0x1AF418 Message_1AF418(obj, msg): a message {id, f} with id 0-13, 21-30, 31-40 or the ids 0x1B3888() and 0x1B3898()
// goes to obj's method 0x54 (vtable at +0x258) as (id, f12 = f); others are dropped.
#include "ps2x_decomp.h"
namespace fn_001af418 {
PS2X_DECOMP(0x1AF418, Message_1AF418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    if (msg == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 3, id);
    bool pass = id < 14u || id - 0x15u < 10u || id - 0x1Fu < 10u;
    if (!pass)
    {
        setReg(ctx, 2, id - 0x1Fu < 10u ? 1u : 0u);
        const uint32_t id2 = call(rdram, ctx, runtime, 0x1B3888u, {});
        pass = g.ld32(msg) == id2; // read after the call, which may change the message
        setReg(ctx, 3, g.ld32(msg));
        if (!pass)
        {
            const uint32_t id3 = call(rdram, ctx, runtime, 0x1B3898u, {});
            pass = g.ld32(msg) == id3;
            setReg(ctx, 3, g.ld32(msg));
        }
    }
    if (!pass)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vt = g.ld32(obj + 0x258u);
    const uint32_t fn = g.ld32(vt + 0x54u);
    setReg(ctx, 2, vt);
    setReg(ctx, 3, fn);
    ctx->f[12] = g.ldf(msg + 4u);
    call(rdram, ctx, runtime, fn,
         {obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u)))), g.ld32(msg)});
    retVoid(ctx);
}
} // namespace fn_001af418

// ===== 0x1AF4C0 CallMemberVirtual_1AF4C0 (was 001af4c0_CallMemberVirtual_1AF4C0.cpp) =====
// 0x1AF4C0 CallMemberVirtual_1AF4C0(obj, unused, value): calls the virtual function at slot +0x28 of the vtable at
// obj+0x258 (this = obj + the halfword at +0x28, the function at +0x2C) with value, and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_001af4c0 {
PS2X_DECOMP(0x1AF4C0, CallMemberVirtual_1AF4C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 5, reg64(ctx, 6));
    const uint32_t vtable = g.ld32(obj + 0x258u);
    setReg(ctx, 2, vtable);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x28u));
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    const uint32_t fn = g.ld32(vtable + 0x2Cu);
    setReg(ctx, 6, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn, {}); // virtual +0x28(value)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001af4c0

// ===== 0x1AF4F0 CallHook_1AF4F0 (was 001af4f0_CallHook_1AF4F0.cpp) =====
// 0x1AF4F0 CallHook_1AF4F0(obj, i): the hook at obj+0x110 + i*4 called with i, its result returned; 1 when unset.
#include "ps2x_decomp.h"
namespace fn_001af4f0 {
PS2X_DECOMP(0x1AF4F0, CallHook_1AF4F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t hook = g.ld32(obj + (i << 2) + 0x110u);
    setReg(ctx, 5, obj);
    if (hook == 0)
    {
        setReg(ctx, 4, 1);
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, hook, {i});
    setReg(ctx, 4, reg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_001af4f0

// ===== 0x1AF530 SetColor_1AF530 (was 001af530_SetColor_1AF530.cpp) =====
// 0x1AF530 SetColor_1AF530(obj, rgba): when rgba is set, copies its 4 bytes to obj +0x250..+0x253.
#include "ps2x_decomp.h"
namespace fn_001af530 {
PS2X_DECOMP(0x1AF530, SetColor_1AF530, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t rgba = arg(ctx, 1);
    if (rgba == 0u)
        return retVoid(ctx);
    for (uint32_t i = 0; i < 4u; ++i)
        g.st8(obj + 0x250u + i, g.ld8(rgba + i));
    setReg(ctx, 2, g.ld8(rgba + 2u));
    setReg(ctx, 3, g.ld8(rgba + 3u));
    retVoid(ctx);
}
} // namespace fn_001af530

// ===== 0x1AF560 Slots_1AF560 (was 001af560_Slots_1AF560.cpp) =====
// 0x1AF560 Slots_1AF560(init): init makes the six slots *0x33916C (0x202220(0x18)) filled by 0x1F1158() unless they
// exist; exit releases each set slot (0x1F0F90(slot, 3)), frees the array (0x202350) and clears *0x33916C.
#include "ps2x_decomp.h"
namespace fn_001af560 {
PS2X_DECOMP(0x1AF560, Slots_1AF560, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kSlots = 0x33916Cu;
    setReg(ctx, 2, 0x340000u);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 3, g.ld32(kSlots));
        if (g.ld32(kSlots) != 0)
        {
            retVoid(ctx);
            return;
        }
        g.st32(kSlots, call(rdram, ctx, runtime, 0x202220u, {0x18u}));
        for (uint32_t i = 0; i < 6; ++i)
        {
            const uint32_t v = call(rdram, ctx, runtime, 0x1F1158u, {});
            const uint32_t at = (i << 2) + g.ld32(kSlots);
            setReg(ctx, 3, g.ld32(kSlots));
            setReg(ctx, 4, at);
            setReg(ctx, 5, i + 1 < 6 ? 1u : 0u);
            g.st32(at, v);
        }
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, g.ld32(kSlots));
    if (g.ld32(kSlots) == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t slot = g.ld32((i << 2) + g.ld32(kSlots));
        setReg(ctx, 2, (i << 2) + g.ld32(kSlots));
        setReg(ctx, 4, slot);
        if (slot != 0)
            call(rdram, ctx, runtime, 0x1F0F90u, {slot, 3});
        setReg(ctx, 2, i + 1 < 6 ? 1u : 0u);
        setReg(ctx, 3, g.ld32(kSlots));
    }
    const uint32_t array = g.ld32(kSlots);
    setReg(ctx, 4, array);
    if (array != 0)
        call(rdram, ctx, runtime, 0x202350u, {array});
    g.st32(kSlots, 0);
    retVoid(ctx);
}
} // namespace fn_001af560

// ===== 0x1AF638 InitObjectBase_1AF638 (was 001af638_InitObjectBase_1AF638.cpp) =====
// 0x1AF638 InitObjectBase_1AF638(obj): the base object constructor: tables +4 = 0x69C140 and +0x14 = 0x69BBE8,
// +0 = 1, flags +0x2C / +0xF0 / +0xF4 / +0x14C = 1, +0x150 = 0x1C, clears the rest of the header and the slots at
// +0x210 .. +0x248, a 0x10-byte buffer record 0x2023C0(0x10, 2) at +0x18 holding a 0x64-byte block 0x202220(0x64)
// (capacity 0x19 when it got one), clears +0x30, +0x70, +0xB0 (0x40 each) and +0x15C (0x74), fills +0x1D0 and
// +0xF8 with 1, colour +0x13C = 64 64 64 FF and +0x140 = the word at 0x69C178, +0x230 = -1.0, +0x23C = -1,
// +0x144 = 0x69BD28, registers its four names (0x1FE690) and two handlers (0x1FF260(obj, name, 0x69BD68, 0x8000)),
// and finishes with 0x1B2BA0(obj). Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001af638 {
PS2X_DECOMP(0x1AF638, InitObjectBase_1AF638, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x50);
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
    }
    g.st32(obj + 4u, 0x69C140u);
    g.st32(obj + 0u, 1);
    g.st32(obj + 0x14u, 0x69BBE8u);
    for (const uint32_t off : {0x8u, 0x10u, 0xCu, 0x1Cu, 0x20u, 0x24u, 0x28u, 0x138u, 0x144u, 0x148u, 0x154u, 0x158u,
                               0x218u, 0x21Cu, 0x220u, 0x224u, 0x248u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x14Cu, 1);
    g.st32(obj + 0x150u, 0x1Cu);
    g.st32(obj + 0x2Cu, 1);
    g.st32(obj + 0xF0u, 1);
    g.st32(obj + 0xF4u, 1);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {0x10u, 2, 1, 0x1Cu}); // a2 / a3 hold the 1 and 0x1C
    for (uint32_t k = 0; k < 16; k += 4)
        g.st32(buffer + k, 0);
    const uint32_t block = call(rdram, ctx, runtime, 0x202220u, {0x64u});
    g.st32(buffer, block);
    if (block != 0)
        g.st32(buffer + 4u, 0x19u);
    g.st32(obj + 0x18u, buffer);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x30u, 0, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x70u, 0, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xB0u, 0, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x15Cu, 0, 0x74u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x1D0u, 1, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xF8u, 1, 0x40u});
    g.st8(obj + 0x13Cu, 0x64u);
    g.st8(obj + 0x13Eu, 0x64u);
    g.st8(obj + 0x13Du, 0x64u);
    g.st8(obj + 0x13Fu, 0xFFu);
    g.st32(obj + 0x140u, g.ld32(0x69C178u));
    for (const uint32_t off : {0x210u, 0x214u, 0x228u, 0x234u, 0x22Cu, 0x238u, 0x244u, 0x240u})
        g.st32(obj + off, 0);
    g.stf(obj + 0x230u, -1.0f);
    g.st32(obj + 0x23Cu, 0xFFFFFFFFu);
    g.st32(obj + 0x144u, 0x69BD28u);
    setReg(ctx, 9, 0x69C178u); // t1 still points at the colour word at the first call
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F86B8u, 0x69BD38u, 0, 0x69BD28u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F86C0u, 0x69BD48u, 0});
    const uint32_t handlerA = 0x6CBCF0u, handlerB = 0x6CBCF8u, owner = 0x69BD68u;
    call(rdram, ctx, runtime, 0x1FE690u, {handlerA, 0x69BD58u, owner});
    call(rdram, ctx, runtime, 0x1FE690u, {handlerB, 0x69BD78u, owner});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, handlerA, owner, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, handlerB, owner, 0x8000u});
    call(rdram, ctx, runtime, 0x1B2BA0u, {obj});
    ret(ctx, obj);
}
} // namespace fn_001af638

// ===== 0x1AF8A0 DestroyPanel69C140_1AF8A0 (was 001af8a0_DestroyPanel69C140_1AF8A0.cpp) =====
// 0x1AF8A0 DestroyPanel69C140_1AF8A0(self, flags): destructor: vtable 0x69C140 (+4), drains the queue
// (DrainQueue_1B0AB0), frees the buffer holder +0x18 (its array, then itself), clears +0x154 / +0x158, lets go of
// the message ids 0x6F8880 / 0x6F8898 / 0x6CBCF0 / 0x6CBCF8 (ReleaseRef), clears the refs 0x6CBCF0 / 0x6CBCF8 /
// 0x6F86B8 / 0x6F86C0, destroys the embedded list at +8 (vtable 0x69BBE8; unlinks and deletes every node) and ends
// in the base destructor Dtor_6A35D0(self, flags).
#include "ps2x_decomp.h"
namespace fn_001af8a0 {
PS2X_DECOMP(0x1AF8A0, DestroyPanel69C140_1AF8A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x20}, {16, 0x50}, {20, 0x10}, {17, 0x40}, {18, 0x30}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg(ctx, 2, 0x69C140u);
    setReg64(ctx, 19, selfReg);
    setReg64(ctx, 20, flags);
    g.st32(self + 4u, 0x69C140u);
    call(rdram, ctx, runtime, 0x1B0AB0u, {}); // DrainQueue_1B0AB0(self)
    const uint32_t holder = g.ld32(self + 0x18u);
    setReg(ctx, 16, holder);
    if (holder != 0)
    {
        const uint32_t array = g.ld32(holder);
        setReg(ctx, 4, array);
        if (array != 0)
            call(rdram, ctx, runtime, 0x202350u, {}); // OperatorDeleteArray(array)
        setReg(ctx, 4, holder);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(holder)
    }
    g.st32(self + 0x154u, 0u);
    g.st32(self + 0x158u, 0u);
    const uint32_t ids[] = {0x6F8880u, 0x6F8898u, 0x6CBCF0u, 0x6CBCF8u};
    for (uint32_t id : ids)
    {
        if (id == 0x6F8880u)
            setReg(ctx, 18, self + 8u);
        if (id == 0x6CBCF0u)
            setReg(ctx, 17, id);
        if (id == 0x6CBCF8u)
            setReg(ctx, 16, id);
        setReg64(ctx, 4, selfReg);
        setReg(ctx, 5, id);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(self, id)
    }
    const uint32_t refs[] = {0x6CBCF0u, 0x6CBCF8u, 0x6F86B8u, 0x6F86C0u};
    for (uint32_t ref : refs)
    {
        setReg(ctx, 4, ref);
        call(rdram, ctx, runtime, 0x1FEB08u, {}); // ClearRef_1FEB08(ref)
    }

    // The embedded list at +8 {+0 count, +4 head, +8 tail, +0xC vtable; nodes {+4 next, +8 prev}}.
    const uint32_t list = self + 8u;
    setReg(ctx, 2, 0x69BBE8u);
    setReg(ctx, 3, g.ld32(list + 4u));
    g.st32(list + 0xCu, 0x69BBE8u);
    for (uint32_t node = g.ld32(list + 4u); node != 0; node = g.ld32(list + 4u))
    {
        setReg(ctx, 4, node);
        const uint32_t prev = g.ld32(node + 8u);
        const uint32_t next = g.ld32(node + 4u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u);
        const uint32_t prev2 = g.ld32(node + 8u);
        if (next2 == 0)
            g.st32(list + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
        setReg(ctx, 3, next2);
        setReg(ctx, 2, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
        g.st32(list, g.ld32(list) - 1u);
        setReg(ctx, 2, g.ld32(list + 4u));
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u, {}); // Dtor_6A35D0(self, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001af8a0
