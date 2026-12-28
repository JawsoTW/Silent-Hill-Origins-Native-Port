// Hand-written game functions 0x1B4B78 to 0x1B9308 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1B4B78 StaticInit_1B4B78
//   0x1B4BD0 Construct_1B4BD0
//   0x1B4C48 DestroyObject69C380_1B4C48
//   0x1B4C98 Release_1B4C98
//   0x1B4D70 Release14_1B4D70
//   0x1B4DA8 StepWaves_1B4DA8
//   0x1B4E80 StaticInitCall_1B4E80
//   0x1B4EA0 TurnPage_1B4EA0
//   0x1B5070 GetFloat339244
//   0x1B5080 InitLabels_1B5080
//   0x1B5190 Destroy_1B5190
//   0x1B5210 ResetAndSend_1B5210
//   0x1B5250 Forward_1B90D8
//   0x1B5270 Advance_1B5270
//   0x1B5310 ShowPage_1B5310
//   0x1B53D0 Refresh_1B53D0
//   0x1B5448 ConstructLightObject_1B5448
//   0x1B5830 DrawLightObject_1B5830
//   0x1B5C78 SetFloat288
//   0x1B5C80 GetFloat288
//   0x1B5C88 Destroy_1B5C88
//   0x1B5D10 Setup_1B5D10
//   0x1B5DE0 ResetHands_1B5DE0
//   0x1B5E48 AttachAndNotify_1B5E48
//   0x1B5EC8 SetValueAndNotify_1B5EC8
//   0x1B5F38 SetMode15AndNotify_1B5F38
//   0x1B5FB0 Update_1B5FB0
//   0x1B6068 InitLamp_1B6068
//   0x1B6260 AddPick_1B6260
//   0x1B63C8 StepTracks_1B63C8
//   0x1B64E0 DestroyList_1B64E0
//   0x1B6590 Destroy_1B6590
//   0x1B66C0 Reset_1B66C0
//   0x1B6788 ClearItems_1B6788
//   0x1B6830 ApplyItems_1B6830
//   0x1B68C8 Update_1B68C8
//   0x1B6980 Forward_1AE9B0
//   0x1B69A0 FindName_1B69A0
//   0x1B6AB8 NextName_1B6AB8
//   0x1B6BD0 Layout_1B6BD0
//   0x1B6CE0 SpanReaches29C
//   0x1B6D10 InitRange2_446
//   0x1B6D68 DeletingDtor_1B6D68
//   0x1B6D90 Hold_1B6D90
//   0x1B6DF0 SetRange256Mid
//   0x1B6E28 SetFloatsC10
//   0x1B6E38 DrawMarker_1B6E38
//   0x1B6F20 Scroll_1B6F20
//   0x1B7050 ClampView_1B7050
//   0x1B70C8 Call1B70F0IfSet
//   0x1B70F0 Inside_1B70F0
//   0x1B7160 InitBridgeObject_1B7160
//   0x1B7378 Open_1B7378
//   0x1B7490 Close_1B7490
//   0x1B75B8 StartStream_1B75B8
//   0x1B76F8 HandleButton_1B76F8
//   0x1B7A48 Draw_1B7A48
//   0x1B7D70 Update_1B7D70
//   0x1B80C0 ResetViewRect_1B80C0
//   0x1B8168 DestroyList_1B8168
//   0x1B8218 Destroy_1B8218
//   0x1B82D8 DrawModel_1B82D8
//   0x1B8310 StaticInitCall_1B8310
//   0x1B8330 InitTypeObject_1B8330
//   0x1B8658 ResetDial_1B8658
//   0x1B87E0 ResetBody_1B87E0
//   0x1B8908 Draw_1B8908
//   0x1B8BC0 StepMoves_1B8BC0
//   0x1B8D00 HandleDialMessage_1B8D00
//   0x1B8FD8 Return14
//   0x1B8FE8 Destroy_1B8FE8
//   0x1B90D8 ResetLinks_1B90D8
//   0x1B91B8 LoadPicture_1B91B8
//   0x1B9280 SetNumberedName_1B9280
//   0x1B9308 FormatAndSetText_1B9308

// ===== 0x1B4B78 StaticInit_1B4B78 (was 001b4b78_StaticInit_1B4B78.cpp) =====
// 0x1B4B78 StaticInit_1B4B78(init, priority): for (1, 0xFFFF): the three floats at 0x6F8690 = 1 / the floats at
// 0x69C3A0 (+0, +4, +8).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b4b78 {
PS2X_DECOMP(0x1B4B78, StaticInit_1B4B78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x6A0000u);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    constexpr uint32_t kSrc = 0x69C3A0u, kDst = 0x6F8690u;
    const float x = FPU_DIV_S(1.0f, g.ldf(kSrc));
    const float z = FPU_DIV_S(1.0f, g.ldf(kSrc + 8u));
    const float y = FPU_DIV_S(1.0f, g.ldf(kSrc + 4u));
    g.stf(kDst, x);
    g.stf(kDst + 8u, z);
    g.stf(kDst + 4u, y);
    ctx->f[0] = y;
    ctx->f[1] = z;
    ctx->f[2] = x;
    ctx->f[3] = g.ldf(kSrc + 4u);
    setReg(ctx, 2, kDst + 4u);
    setReg(ctx, 3, 0x700000u);
    retVoid(ctx);
}
} // namespace fn_001b4b78

// ===== 0x1B4BD0 Construct_1B4BD0 (was 001b4bd0_Construct_1B4BD0.cpp) =====
// 0x1B4BD0 Construct_1B4BD0(obj): clears +0..+0xC and +0x14..+0x1C, +0x38 = 35.0f, vtable 0x69C380 at +0x3C, and
// 0xC bytes at +0x20 and at +0x2C (0x3124F4). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001b4bd0 {
PS2X_DECOMP(0x1B4BD0, Construct_1B4BD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = 35.0f;
    for (uint32_t off : {0x0u, 0x4u, 0x8u, 0xCu, 0x14u, 0x18u, 0x1Cu})
        g.st32(obj + off, 0);
    g.stf(obj + 0x38u, 35.0f);
    g.st32(obj + 0x3Cu, 0x69C380u);
    setReg(ctx, 2, 0x69C380u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x20u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2Cu, 0, 0xCu});
    ret(ctx, obj);
}
} // namespace fn_001b4bd0

// ===== 0x1B4C48 DestroyObject69C380_1B4C48 (was 001b4c48_DestroyObject69C380_1B4C48.cpp) =====
// 0x1B4C48 DestroyObject69C380_1B4C48(self, flags): destructor: vtable (+0x3C) 0x69C380, Release_1B4C98(self,
// flags), then frees self when flags bit 0 is set.
#include "ps2x_decomp.h"
namespace fn_001b4c48 {
PS2X_DECOMP(0x1B4C48, DestroyObject69C380_1B4C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg(ctx, 2, 0x69C380u);
    setReg64(ctx, 17, selfReg);
    setReg64(ctx, 16, flags);
    g.st32(self + 0x3Cu, 0x69C380u);
    call(rdram, ctx, runtime, 0x1B4C98u, {}); // Release_1B4C98(self, flags)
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
} // namespace fn_001b4c48

// ===== 0x1B4C98 Release_1B4C98 (was 001b4c98_Release_1B4C98.cpp) =====
// 0x1B4C98 Release_1B4C98(obj): with a model at +0: 0x25E898(model, +4), 0x25E488(model, +8), 0x22B5A8(+8, 0),
// 0x22B5A8(+4, 0), 0x25E668(model, +0x14), 0x25C730(model), +0 = 0; then +0x10 and +0xC (0x226348), +8 (0x225210)
// and +4 (0x2577D0) are released and cleared when set; then 0x1B4D70(obj).
#include "ps2x_decomp.h"
namespace fn_001b4c98 {
PS2X_DECOMP(0x1B4C98, Release_1B4C98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t model = g.ld32(obj);
    setReg(ctx, 4, model);
    if (model != 0)
    {
        call(rdram, ctx, runtime, 0x25E898u, {model, g.ld32(obj + 4u)});
        call(rdram, ctx, runtime, 0x25E488u, {g.ld32(obj), g.ld32(obj + 8u)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 8u), 0});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 4u), 0});
        call(rdram, ctx, runtime, 0x25E668u, {g.ld32(obj), g.ld32(obj + 0x14u)});
        call(rdram, ctx, runtime, 0x25C730u, {g.ld32(obj)});
        g.st32(obj, 0);
    }
    const struct { uint32_t off, fn; } kParts[4] = {{0x10u, 0x226348u}, {0xCu, 0x226348u}, {8u, 0x225210u}, {4u, 0x2577D0u}};
    for (const auto &p : kParts)
    {
        const uint32_t part = g.ld32(obj + p.off);
        setReg(ctx, 4, part);
        if (part == 0)
            continue;
        call(rdram, ctx, runtime, p.fn, {part});
        g.st32(obj + p.off, 0);
    }
    call(rdram, ctx, runtime, 0x1B4D70u, {obj});
    retVoid(ctx);
}
} // namespace fn_001b4c98

// ===== 0x1B4D70 Release14_1B4D70 (was 001b4d70_Release14_1B4D70.cpp) =====
// 0x1B4D70 Release14_1B4D70(obj): when obj+0x14 is set, 0x2557E0(it) and clear it.
#include "ps2x_decomp.h"
namespace fn_001b4d70 {
PS2X_DECOMP(0x1B4D70, Release14_1B4D70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (const uint32_t h = g.ld32(obj + 0x14u))
    {
        call(rdram, ctx, runtime, 0x2557E0u, {h});
        g.st32(obj + 0x14u, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001b4d70

// ===== 0x1B4DA8 StepWaves_1B4DA8 (was 001b4da8_StepWaves_1B4DA8.cpp) =====
// 0x1B4DA8 StepWaves_1B4DA8(obj, f12 = dt): when +0x18 is set, advances the three phases +0x20 .. +0x28 by dt
// (back to 0 past the limits at 0x69C3A0) and sets +0x2C .. +0x34 = 0x26C590(phase * scale (0x6F8690) * 2 * 3.142).
// Returns 0 when +0x18 is not set. The function list runs this entry on into the next functions; only this first
// function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b4da8 {
PS2X_DECOMP(0x1B4DA8, StepWaves_1B4DA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x70);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
        g.stf(f.at(0x60u), ctx->f[20]);
        g.stf(f.at(0x68u), ctx->f[21]);
    }
    if (g.ld32(obj + 0x18u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const float pi = asFloat(0x40491687u);
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t phase = obj + 0x20u + k * 4u;
        const float next = FPU_ADD_S(g.ldf(phase), dt);
        g.stf(phase, next);
        if (setCC(ctx, FPU_C_LT_S(g.ldf(0x69C3A0u + k * 4u), next)))
            g.st32(phase, 0);
        const float x = FPU_MUL_S(g.ldf(phase), g.ldf(0x6F8690u + k * 4u));
        ctx->f[12] = FPU_MUL_S(FPU_ADD_S(x, x), pi);
        call(rdram, ctx, runtime, 0x26C590u, {});
        g.stf(obj + 0x2Cu + k * 4u, ctx->f[0]);
    }
    retVoid(ctx);
}
} // namespace fn_001b4da8

// ===== 0x1B4E80 StaticInitCall_1B4E80 (was 001b4e80_StaticInitCall_1B4E80.cpp) =====
// 0x1B4E80 StaticInitCall_1B4E80(): the module's static constructors: 0x1B4B78(1, 0xFFFF)
#include "ps2x_decomp.h"
namespace fn_001b4e80 {
PS2X_DECOMP(0x1B4E80, StaticInitCall_1B4E80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B4B78, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001b4e80

// ===== 0x1B4EA0 TurnPage_1B4EA0 (was 001b4ea0_TurnPage_1B4EA0.cpp) =====
// 0x1B4EA0 TurnPage_1B4EA0(obj, button): button 6 turns back a page (when page +0x264 >= 2), button 7 forward
// (while page < count +0x260); anything else goes to the default handler 0x1B8D00(obj). A turn stores the new page,
// asks 0x17E5F0(index of the page now shown, from 0) whether it is there, runs the virtual +0x120 (vtable +0x258,
// this adjusted by the halfword before each function pointer); when it is there, +0x118 and +0x110, ShowPage_1B5310(obj)
// and +0x268 = 0, else +0x268 = 1, Refresh_1B53D0(obj) and ResetBody_1B87E0(obj); then the virtual +0x128 with 2
// (back) or 3 (forward), and the page sound *0x6B43A0 / *0x6B43A8 plays (0x1FF460 on a stack pair {sound, 0})
// unless it is the null sound *0x701A70 or has no data.
#include "ps2x_decomp.h"
namespace fn_001b4ea0 {
PS2X_DECOMP(0x1B4EA0, TurnPage_1B4EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40); // the sound pair at +0
    const uint32_t obj = arg(ctx, 0), button = arg(ctx, 1);
    const int32_t page = static_cast<int32_t>(g.ld32(obj + 0x264u));
    const bool back = button == 6, forward = button == 7;
    if (!(back && page >= 2) && !(forward && page < static_cast<int32_t>(g.ld32(obj + 0x260u))))
    {
        call(rdram, ctx, runtime, 0x1B8D00u, {obj});
        return retVoid(ctx);
    }
    auto virtualCall = [&](uint32_t slot) { // the method at vtable + slot (+ 4)
        const uint32_t vt = g.ld32(obj + 0x258u);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + slot))));
        call(rdram, ctx, runtime, g.ld32(vt + slot + 4u));
    };
    g.st32(obj + 0x264u, static_cast<uint32_t>(back ? page - 1 : page + 1));
    const uint32_t shown = call(rdram, ctx, runtime, 0x17E5F0u, {static_cast<uint32_t>(back ? page - 2 : page)});
    virtualCall(0x120u);
    if (shown != 0)
    {
        virtualCall(0x118u);
        virtualCall(0x110u);
        call(rdram, ctx, runtime, 0x1B5310u, {obj});
        g.st32(obj + 0x268u, 0);
    }
    else
    {
        g.st32(obj + 0x268u, 1);
        call(rdram, ctx, runtime, 0x1B53D0u, {obj});
        call(rdram, ctx, runtime, 0x1B87E0u, {obj});
    }
    setReg(ctx, 5, back ? 2u : 3u);
    virtualCall(0x128u);
    const uint32_t sound = g.ld32(back ? 0x6B43A0u : 0x6B43A8u), none = g.ld32(0x701A70u);
    if (sound == none)
        return ret(ctx, none);
    if (g.ld32(sound) == 0)
        return ret(ctx, 0);
    g.st32(frame.at(0), sound);
    g.st32(frame.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    retVoid(ctx);
}
} // namespace fn_001b4ea0

// ===== 0x1B5070 GetFloat339244 (was 001b5070_GetFloat339244.cpp) =====
// 0x1B5070 GetFloat339244(): returns the float *0x339244 (v0 keeps the address half 0x340000)
#include "ps2x_decomp.h"
namespace fn_001b5070 {
PS2X_DECOMP(0x1B5070, GetFloat339244, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0x340000u);
    fret(ctx, g.ldf(0x339244u));
}
} // namespace fn_001b5070

// ===== 0x1B5080 InitLabels_1B5080 (was 001b5080_InitLabels_1B5080.cpp) =====
// 0x1B5080 InitLabels_1B5080(obj, src): base setup (0x1B8330(obj, src)), clears +0x378 / +0x37C, sets the vtable
// 0x69C4F8, reads the text 0x69C4E8 of src (0x197CB0(src, key, buf, 0x80)) and when it is not empty keeps its
// number (0x197100(buf, -1)) at +0x378, then reads the 14 keys of the table 0x339248 into the words from +0x340
// (0x206D58(buf, 0) for each non-empty one; the buffer is not cleared between keys, as the game does). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001b5080 {
PS2X_DECOMP(0x1B5080, InitLabels_1B5080, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    Frame f(ctx, 0xE0);
    const uint32_t buf = f.at(0);
    call(rdram, ctx, runtime, 0x1B8330u, {});
    g.st32(obj + 0x378u, 0);
    g.st32(obj + 0x37Cu, 0);
    g.st32(obj + 0x258u, 0x69C4F8u);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {src, 0x69C4E8u, buf, 0x80u});
    setReg(ctx, 4, buf);
    if (g.ld8(buf) != 0)
        g.st32(obj + 0x378u, call(rdram, ctx, runtime, 0x197100u, {buf, 0xFFFFFFFFu}));
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    for (uint32_t k = 0; k < 14; ++k)
    {
        call(rdram, ctx, runtime, 0x197CB0u, {src, g.ld32(0x339248u + k * 4u), buf, 0x80u});
        setReg(ctx, 4, buf);
        if (g.ld8(buf) != 0)
            g.st32(obj + 0x340u + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {buf, 0}));
    }
    ret(ctx, obj);
}
} // namespace fn_001b5080

// ===== 0x1B5190 Destroy_1B5190 (was 001b5190_Destroy_1B5190.cpp) =====
// 0x1B5190 Destroy_1B5190(obj, free): vtable 0x69C4F8 at +0x258; the 14 pointers at +0x340..+0x374 are deleted
// (0x2022E0) and cleared; then the base destructor Destroy_1B8FE8(obj, free).
#include "ps2x_decomp.h"
namespace fn_001b5190 {
PS2X_DECOMP(0x1B5190, Destroy_1B5190, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint64_t objReg = reg64(ctx, 4), freeReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x258u, 0x69C4F8u);
    for (uint32_t slot = obj + 0x340u; slot <= obj + 0x374u; slot += 4u)
    {
        if (const uint32_t p = g.ld32(slot))
            call(rdram, ctx, runtime, 0x2022E0u, {p});
        g.st32(slot, 0);
    }
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, freeReg);
    call(rdram, ctx, runtime, 0x1B8FE8u);
    retVoid(ctx);
}
} // namespace fn_001b5190

// ===== 0x1B5210 ResetAndSend_1B5210 (was 001b5210_ResetAndSend_1B5210.cpp) =====
// 0x1B5210 ResetAndSend_1B5210(self): ResetDial_1B8658(self), +0x37C = SendTo_1B25F0(+0x44, +0x378), then
// Advance_1B5270(self).
#include "ps2x_decomp.h"
namespace fn_001b5210 {
PS2X_DECOMP(0x1B5210, ResetAndSend_1B5210, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, selfReg);
    call(rdram, ctx, runtime, 0x1B8658u, {}); // ResetDial_1B8658(self)
    setReg(ctx, 5, g.ld32(self + 0x378u));
    setReg(ctx, 4, g.ld32(self + 0x44u));
    call(rdram, ctx, runtime, 0x1B25F0u, {}); // SendTo_1B25F0(+0x44, +0x378)
    g.st32(self + 0x37Cu, static_cast<uint32_t>(reg64(ctx, 2)));
    setReg64(ctx, 4, selfReg);
    call(rdram, ctx, runtime, 0x1B5270u, {}); // Advance_1B5270(self)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001b5210

// ===== 0x1B5250 Forward_1B90D8 (was 001b5250_Forward_1B90D8.cpp) =====
// 0x1B5250 Forward_1B90D8(): calls 0x1B90D8 with the same arguments (a thunk)
#include "ps2x_decomp.h"
namespace fn_001b5250 {
PS2X_DECOMP(0x1B5250, Forward_1B90D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B90D8);
    retVoid(ctx);
}
} // namespace fn_001b5250

// ===== 0x1B5270 Advance_1B5270 (was 001b5270_Advance_1B5270.cpp) =====
// 0x1B5270 Advance_1B5270(obj): more = 0x17E5F0(obj+0x264 - 1); method 0x124 (vtable at +0x258); with more: methods
// 0x11C and 0x114, 0x1B5310(obj) and +0x268 = 0; without: +0x268 = 1, 0x1B53D0(obj) and 0x1B87E0(obj).
#include "ps2x_decomp.h"
namespace fn_001b5270 {
PS2X_DECOMP(0x1B5270, Advance_1B5270, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto method = [&](uint32_t off)
    {
        const uint32_t vt = g.ld32(obj + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + off + 4u),
             {obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + off))))});
    };
    call(rdram, ctx, runtime, 0x17E5F0u, {g.ld32(obj + 0x264u) - 1u});
    const uint64_t more = reg64(ctx, 2);
    method(0x120u);
    if (more != 0)
    {
        method(0x118u);
        method(0x110u);
        call(rdram, ctx, runtime, 0x1B5310u, {obj});
        g.st32(obj + 0x268u, 0);
    }
    else
    {
        g.st32(obj + 0x268u, 1);
        call(rdram, ctx, runtime, 0x1B53D0u, {obj});
        call(rdram, ctx, runtime, 0x1B87E0u, {obj});
    }
    retVoid(ctx);
}
} // namespace fn_001b5270

// ===== 0x1B5310 ShowPage_1B5310 (was 001b5310_ShowPage_1B5310.cpp) =====
// 0x1B5310 ShowPage_1B5310(obj): method 0xFC (vtable at +0x258) with 1 on obj+0x37C and on obj+0x270; then obj+0x37C's
// methods 0xEC and 0xF4 with the two floats of page +0x264 - 1 in the table at 0x69C630 (8 bytes per page).
#include "ps2x_decomp.h"
namespace fn_001b5310 {
PS2X_DECOMP(0x1B5310, ShowPage_1B5310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto self = [&](uint32_t item, uint32_t vt, uint32_t off) { return item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + off)))); };
    for (uint32_t off : {0x37Cu, 0x270u})
    {
        const uint32_t item = g.ld32(obj + off);
        const uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu), {self(item, vt, 0xF8u), 1, item});
    }
    constexpr uint32_t kPages = 0x69C630u;
    uint32_t item = g.ld32(obj + 0x37Cu);
    uint32_t vt = g.ld32(item + 0x258u);
    ctx->f[12] = g.ldf(((g.ld32(obj + 0x264u) - 1u) << 3) + kPages);
    call(rdram, ctx, runtime, g.ld32(vt + 0xECu), {self(item, vt, 0xE8u), vt, item});
    item = g.ld32(obj + 0x37Cu);
    vt = g.ld32(item + 0x258u);
    ctx->f[12] = g.ldf(kPages + ((g.ld32(obj + 0x264u) - 1u) << 3) + 4u);
    call(rdram, ctx, runtime, g.ld32(vt + 0xF4u), {self(item, vt, 0xF0u), item});
    retVoid(ctx);
}
} // namespace fn_001b5310

// ===== 0x1B53D0 Refresh_1B53D0 (was 001b53d0_Refresh_1B53D0.cpp) =====
// 0x1B53D0 Refresh_1B53D0(obj): method 0xFC (vtable at +0x258) with 0 on obj+0x37C and on obj+0x270, then obj+0x26C =
// 0x1F3648(the name at obj+0x340 + (obj+0x264 - 1) * 4, 0).
#include "ps2x_decomp.h"
namespace fn_001b53d0 {
PS2X_DECOMP(0x1B53D0, Refresh_1B53D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t off : {0x37Cu, 0x270u})
    {
        const uint32_t item = g.ld32(obj + off);
        const uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u)))), 0, item});
    }
    const uint32_t at = obj + ((g.ld32(obj + 0x264u) - 1u) << 2);
    g.st32(obj + 0x26Cu, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(at + 0x340u), 0}));
    retVoid(ctx);
}
} // namespace fn_001b53d0

// ===== 0x1B5448 ConstructLightObject_1B5448 (was 001b5448_ConstructLightObject_1B5448.cpp) =====
// 0x1B5448 ConstructLightObject(object, reader): constructor that reads an object's settings. After the base
// constructor (0x1AE5A0(object, reader)) the vtable +0x258 = 0x69C7F8, +0x264 = 1, the fields +0x268..+0x2CC are
// cleared (not +0x2BC) and +0x278 / +0x27C start as the object's +0 / +4. Then the quoted keys at 0x69C6A0.. are read
// from the reader: floats (ReadQuotedFloat_197BA0), values (ReadQuotedValue 0x197F00), flags (ReadQuotedFlag 0x197A90)
// and texts (ReadQuotedText 0x197CB0 into a cleared 0x80-byte buffer; a non-empty one is copied, DuplicateString, or
// hashed, IdHash with -1). The mode text sets +0x29C to 0, 1 or 2 when it equals the string at 0x69C6F8, 0x69C700 or
// 0x69C708. The keys from 0x69C780 are read only when the flag +0x2A0 is set. The colour number (default 0xFF) is
// stored as four bytes at +0x260..+0x263, highest first. Returns the object.
#include "ps2x_decomp.h"
namespace fn_001b5448 {
PS2X_DECOMP(0x1B5448, ConstructLightObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), reader = arg(ctx, 1);
    const Frame frame(ctx, 0x260);
    const int saves[5][2] = {{16, 0x250}, {18, 0x230}, {19, 0x220}, {17, 0x240}, {31, 0x210}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // ReadQuotedFloat / Value / Flag: (reader, key, field)
    const auto read = [&](uint32_t fn, uint32_t key, uint32_t field) {
        setReg(ctx, 4, reader);
        setReg(ctx, 5, key);
        setReg(ctx, 6, object + field);
        callAt(fn);
    };
    constexpr uint32_t kFloat = 0x197BA0u, kValue = 0x197F00u, kFlag = 0x197A90u;
    // a text into a cleared buffer; true when it is not empty (a0 = the buffer then)
    const auto readText = [&](uint32_t key, uint32_t buffer) {
        setReg(ctx, 4, buffer);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x80u);
        callAt(0x3124F4u); // memset(buffer, 0, 0x80)
        setReg(ctx, 4, reader);
        setReg(ctx, 5, key);
        setReg(ctx, 6, buffer);
        setReg(ctx, 7, 0x80u);
        callAt(0x197CB0u); // ReadQuotedText
        const int8_t first = static_cast<int8_t>(g.ld8(buffer));
        setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(first)));
        setReg(ctx, 4, buffer);
        return first != 0;
    };
    const auto copyText = [&](uint32_t key, uint32_t buffer, uint32_t field) {
        if (!readText(key, buffer))
            return;
        setReg(ctx, 5, 0u);
        g.st32(object + field, callAt(0x206D58u)); // DuplicateString
    };
    const auto hashText = [&](uint32_t key, uint32_t buffer, uint32_t field) {
        if (!readText(key, buffer))
            return;
        setReg(ctx, 5, 0xFFFFFFFFu);
        g.st32(object + field, callAt(0x197100u)); // IdHash
    };
    setReg(ctx, 16, object);
    setReg(ctx, 18, reader);

    callAt(0x1AE5A0u); // base constructor (object, reader)
    setReg(ctx, 19, 1u);
    ctx->f[1] = g.ldf(object);
    ctx->f[0] = g.ldf(object + 4u);
    setReg(ctx, 2, 0x69C7F8u);
    g.st32(object + 0x264u, 1u);
    for (uint32_t off = 0x268u; off <= 0x2CCu; off += 4)
        if (off != 0x278u && off != 0x27Cu && off != 0x2BCu)
            g.st32(object + off, 0u);
    g.stf(object + 0x278u, ctx->f[1]);
    g.stf(object + 0x27Cu, ctx->f[0]);
    g.st32(object + 0x258u, 0x69C7F8u);
    const uint32_t sp = frame.at(0u);
    read(kFloat, 0x69C6A0u, 0x278u);
    read(kFloat, 0x69C6A8u, 0x27Cu);
    copyText(0x69C6B0u, sp, 0x270u);
    read(kFloat, 0x69C6B8u, 0x288u);
    read(kValue, 0x69C6C8u, 0x280u);
    read(kValue, 0x69C6D8u, 0x284u);
    const uint32_t modeText = sp + 0x80u;
    setReg(ctx, 17, modeText);
    if (readText(0x69C6E8u, modeText))
    {
        static const uint32_t kModes[3] = {0x69C6F8u, 0x69C700u, 0x69C708u};
        for (uint32_t mode = 0; mode < 3u; ++mode)
        {
            setReg(ctx, 5, modeText);
            setReg(ctx, 4, kModes[mode]);
            if (callAt(0x31287Cu) == 0) // strcmp
            {
                if (mode == 2u)
                    setReg(ctx, 2, 2u);
                g.st32(object + 0x29Cu, mode);
                break;
            }
            setReg(ctx, 4, 0x6A0000u);
        }
    }
    setReg(ctx, 5, 0x6A0000u);
    read(kFlag, 0x69C710u, 0x264u);
    setReg(ctx, 17, sp + 0x100u);
    copyText(0x69C720u, sp + 0x100u, 0x268u);
    read(kFloat, 0x69C730u, 0x28Cu);
    read(kFloat, 0x69C740u, 0x290u);
    read(kFloat, 0x69C750u, 0x294u);
    read(kFloat, 0x69C760u, 0x298u);
    read(kFlag, 0x69C770u, 0x2A0u);
    const uint32_t text = sp + 0x180u;
    setReg(ctx, 3, g.ld32(object + 0x2A0u));
    setReg(ctx, 17, text);
    if (g.ld32(object + 0x2A0u) != 0)
    {
        read(kFloat, 0x69C780u, 0x2A4u);
        copyText(0x69C790u, text, 0x26Cu);
    }
    const uint32_t colour = sp + 0x200u;
    setReg(ctx, 2, 0xFFu);
    g.st32(colour, 0xFFu);
    setReg(ctx, 5, 0x69C7A8u);
    setReg(ctx, 6, colour);
    setReg(ctx, 4, reader);
    callAt(0x197DC8u); // ReadQuotedNumber
    const uint32_t value = g.ld32(colour);
    setReg(ctx, 7, g.ld8(colour));
    setReg(ctx, 6, value >> 8);
    setReg(ctx, 2, value >> 24);
    setReg(ctx, 3, value >> 16);
    g.st8(object + 0x262u, static_cast<uint8_t>(value >> 8));
    g.st8(object + 0x261u, static_cast<uint8_t>(value >> 16));
    g.st8(object + 0x263u, g.ld8(colour));
    g.st8(object + 0x260u, static_cast<uint8_t>(value >> 24));
    setReg(ctx, 5, 0x69C7B8u);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, object + 0x2B0u);
    callAt(kFlag);
    hashText(0x69C7C8u, text, 0x2C0u);
    hashText(0x69C7E0u, text, 0x2C4u);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, object);
}
} // namespace fn_001b5448

// ===== 0x1B5830 DrawLightObject_1B5830 (was 001b5830_DrawLightObject_1B5830.cpp) =====
// 0x1B5830 DrawLightObject(object, args): draws a light object made by ConstructLightObject_1B5448. After
// ForEach_1AF040 its colour is +0x2BC (when +0x2B4 is set), else +0x250 while +0x10 is set, else the block +0x44's
// colour +0x13C (with +0x264) or the object's own +0x260 (low 24 bits set) or the block's +0x140. With +0x264 the
// sprite +0x150 is drawn (Submit_1B4010 of +0x2A8, SetSpriteQuad_1B38A8 with the colour, !+0x2C, the position +0/+4
// or the start +0x278/+0x27C (Global33830CHas198), size +8/+0xC, the floats +0x28C..+0x298, scale 1 / args+0x80;
// CallHook730FF8_4); with +0x2A0 and +0x10 a second one is drawn the same way from +0x2AC with 0x69C908. With a
// text +0x274 and a font (GetCurrent702D34 of the block's +0x144), at alpha 0x64 when +0x14 is set, the box (damped,
// DampFloats4_1B22E8, unless +0x2C) gets the text: starting at size +0x288 it shrinks by 1.0 while the measured text
// (Set25C_216108, Call2175B8Then215DD8 when too tall) is wider than the box, then draws it at the box moved by the
// whole offsets +0x280/+0x284 (DrawTextAt_2172B0) or, with no offset, tagged +0x29C (ApplyWithTag 0x2173B0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

namespace ps2x_decomp
{
    void nextCallSite5515(uint32_t site); // port 5515, in runtime/ps2x_decomp.cpp
}

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1B5830, DrawLightObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const int saves[5][2] = {{17, 0x90}, {18, 0x80}, {16, 0xA0}, {19, 0x70}, {31, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xC0u), ctx->f[22]);
    g.stf(frame.at(0xB8u), ctx->f[21]);
    g.stf(frame.at(0xB0u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[22] = g.ldf(frame.at(0xC0u));
        ctx->f[21] = g.ldf(frame.at(0xB8u));
        ctx->f[20] = g.ldf(frame.at(0xB0u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto has198 = [&]() { return callAt(0x1B22E8u) != 0; }; // Global33830CHas198
    const uint32_t colour = frame.at(0x10u);
    setReg(ctx, 17, object);
    setReg(ctx, 18, args);

    callAt(0x1AF040u); // ForEach_1AF040 (object, args)
    // the colour words go through different registers (lwl/lwr copies), which the game leaves behind
    const auto copyColour = [&](int reg, uint32_t from) {
        setReg(ctx, reg, g.ld32(from));
        g.st32(colour, g.ld32(from));
    };
    copyColour(3, object + 0x250u);
    if (g.ld32(object + 0x2B4u) != 0)
        copyColour(8, object + 0x2BCu);
    else if (g.ld32(object + 0x10u) == 0)
    {
        if (g.ld32(object + 0x264u) != 0)
        {
            setReg(ctx, 2, g.ld32(object + 0x44u));
            copyColour(4, g.ld32(object + 0x44u) + 0x13Cu);
        }
        else
        {
            setReg(ctx, 3, 0xFFFFFFu);
            if ((g.ldu64(object + 0x260u) & 0xFFFFFFu) != 0)
                copyColour(9, object + 0x260u);
            else
            {
                setReg(ctx, 2, g.ld32(object + 0x44u));
                copyColour(5, g.ld32(object + 0x44u) + 0x140u);
            }
        }
    }
    // one sprite: Submit, then SetSpriteQuad at the position with the given extras
    const auto sprite = [&](uint32_t part, bool second) {
        setReg(ctx, 4, g.ld32(object + part));
        callAt(0x1B4010u); // Submit_1B4010
        ctx->f[1] = g.ldf(args + 0x80u);
        ctx->f[0] = 1.0f;
        ctx->f[21] = div_s(1.0f, ctx->f[1]);
        ctx->f[20] = g.ldf(has198() ? object : object + 0x278u);
        ctx->f[13] = g.ldf(has198() ? object + 4u : object + 0x27Cu);
        const uint32_t quad = object + 0x150u;
        setReg(ctx, 16, quad);
        setReg(ctx, 2, 0x730000u);
        ctx->f[14] = g.ldf(object + 8u);
        ctx->f[15] = g.ldf(object + 0xCu);
        ctx->f[12] = ctx->f[20];
        ctx->f[17] = ctx->f[21];
        ctx->f[16] = g.ldf(0x730FE0u);
        if (!second)
        {
            ctx->f[1] = g.ldf(object + 0x294u);
            ctx->f[0] = g.ldf(object + 0x298u);
            ctx->f[18] = g.ldf(object + 0x28Cu);
            ctx->f[19] = g.ldf(object + 0x290u);
            g.stf(frame.at(0u), ctx->f[1]);
            g.stf(frame.at(8u), ctx->f[0]);
            setReg(ctx, 5, colour);
        }
        else
        {
            ctx->f[0] = 1.0f;
            ctx->f[18] = 0.0f;
            ctx->f[19] = 0.0f;
            g.stf(frame.at(8u), 1.0f);
            g.stf(frame.at(0u), 1.0f);
            setReg(ctx, 5, 0x69C908u);
        }
        setReg(ctx, 4, quad);
        setReg(ctx, 6, g.ld32(object + 0x2Cu) ^ 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        // port 5515: the game has two jals to it here; the PC's letter fix (0056/3066) waits on the first one
        nextCallSite5515(second ? 0x1B5A4Cu : 0x1B5998u);
        callAt(0x1B3FE0u); // CallHook730FF8_4
    };
    setReg(ctx, 2, g.ld32(object + 0x264u));
    if (g.ld32(object + 0x264u) != 0)
        sprite(0x2A8u, false);
    setReg(ctx, 2, g.ld32(object + 0x2A0u));
    if (g.ld32(object + 0x2A0u) != 0 && (setReg(ctx, 2, g.ld32(object + 0x10u)), g.ld32(object + 0x10u) != 0))
        sprite(0x2ACu, true);

    setReg(ctx, 2, g.ld32(object + 0x274u));
    if (g.ld32(object + 0x274u) == 0)
        return finish();
    setReg(ctx, 4, g.ld32(g.ld32(object + 0x44u) + 0x144u));
    const uint32_t font = callAt(0x216EA0u); // GetCurrent702D34
    setReg(ctx, 16, font);
    setReg(ctx, 2, 0x64u);
    if (g.ld32(object + 0x14u) != 0)
        g.st8(colour + 3u, 0x64u);
    if (font == 0)
        return finish();
    ctx->f[21] = g.ldf(has198() ? object : object + 0x278u);
    ctx->f[20] = g.ldf(has198() ? object + 4u : object + 0x27Cu);
    const uint32_t spot = frame.at(0x30u), box = frame.at(0x20u);
    setReg(ctx, 4, spot);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x10u);
    setReg(ctx, 19, spot);
    callAt(0x3124F4u); // memset(spot, 0, 16)
    ctx->f[0] = g.ldf(object + 8u);
    ctx->f[1] = g.ldf(object + 0xCu);
    g.stf(spot, ctx->f[21]);
    g.stf(spot + 4u, ctx->f[20]);
    g.stf(spot + 8u, ctx->f[0]);
    g.stf(spot + 0xCu, ctx->f[1]);
    setReg(ctx, 2, g.ld32(object + 0x2Cu));
    const uint64_t w0 = g.ldu64(spot), w1 = g.ldu64(spot + 8u);
    setReg64(ctx, 3, w0);
    setReg64(ctx, 4, w1);
    g.stu64(box, w0);
    g.stu64(box + 8u, w1);
    setReg(ctx, 18, box);
    if (g.ld32(object + 0x2Cu) == 0)
    {
        setReg(ctx, 4, box);
        setReg(ctx, 5, box + 4u);
        setReg(ctx, 6, box + 8u);
        setReg(ctx, 7, box + 0xCu);
        callAt(0x1B3680u); // DampFloats4_1B22E8
    }
    ctx->f[20] = g.ldf(object + 0x288u);
    ctx->f[0] = 1.0f;
    ctx->f[21] = 1.0f;
    if (lt_s(1.0f, ctx->f[20]))
    {
        ctx->f[22] = 0.0f;
        const uint32_t width = frame.at(0x50u), height = frame.at(0x54u);
        for (;;)
        {
            setReg(ctx, 5, g.ld32(object + 0x274u));
            setReg(ctx, 4, font);
            ctx->f[13] = g.ldf(box + 8u);
            ctx->f[12] = ctx->f[20];
            g.stf(width, ctx->f[22]);
            setReg(ctx, 6, width);
            g.stf(height, ctx->f[22]);
            setReg(ctx, 7, height);
            callAt(0x2175F8u); // Set25C_216108 (measure)
            ctx->f[1] = g.ldf(height);
            ctx->f[0] = g.ldf(box + 0xCu);
            setReg(ctx, 4, font);
            if (lt_s(ctx->f[0], ctx->f[1]))
            {
                setReg(ctx, 5, g.ld32(object + 0x274u));
                ctx->f[13] = 0.0f;
                ctx->f[12] = ctx->f[20];
                callAt(0x2174A8u); // Call2175B8Then215DD8
                g.stf(width, ctx->f[0]);
            }
            ctx->f[1] = g.ldf(width);
            ctx->f[0] = g.ldf(box + 8u);
            if (le_s(ctx->f[1], ctx->f[0]))
                break;
            ctx->f[20] = sub_s(ctx->f[20], ctx->f[21]);
            if (!lt_s(ctx->f[21], ctx->f[20]))
                break;
        }
    }
    const uint64_t offset = g.ldu64(object + 0x280u);
    setReg64(ctx, 2, offset);
    setReg(ctx, 4, frame.at(0x40u));
    if (offset == 0)
    {
        setReg(ctx, 8, g.ld32(object + 0x29Cu));
        setReg(ctx, 4, font);
        setReg(ctx, 5, g.ld32(object + 0x274u));
        setReg(ctx, 6, box);
        ctx->f[12] = ctx->f[20];
        setReg(ctx, 7, colour);
        callAt(0x2173B0u); // ApplyWithTag
        return finish();
    }
    const uint32_t moved = frame.at(0x40u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 8u);
    callAt(0x3124F4u); // memset(moved, 0, 8)
    ctx->f[2] = cvtsw(static_cast<int32_t>(g.ld32(object + 0x280u)));
    ctx->f[1] = g.ldf(box);
    ctx->f[3] = cvtsw(static_cast<int32_t>(g.ld32(object + 0x284u)));
    ctx->f[0] = g.ldf(box + 4u);
    ctx->f[1] = add_s(ctx->f[1], ctx->f[2]);
    ctx->f[0] = add_s(ctx->f[0], ctx->f[3]);
    g.stf(moved, ctx->f[1]);
    g.stf(moved + 4u, ctx->f[0]);
    const uint64_t pos = g.ldu64(moved);
    setReg64(ctx, 8, pos);
    g.stu64(spot, pos);
    setReg(ctx, 5, g.ld32(object + 0x274u));
    setReg(ctx, 4, font);
    setReg(ctx, 6, spot);
    ctx->f[12] = ctx->f[20];
    setReg(ctx, 7, colour);
    callAt(0x2172B0u); // DrawTextAt_2172B0
    finish();
}

// ===== 0x1B5C78 SetFloat288 (was 001b5c78_SetFloat288.cpp) =====
// 0x1B5C78 SetFloat288(obj, f12): the float +0x288 = f12
#include "ps2x_decomp.h"
namespace fn_001b5c78 {
PS2X_DECOMP(0x1B5C78, SetFloat288, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(arg(ctx, 0) + 0x288u, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_001b5c78

// ===== 0x1B5C80 GetFloat288 (was 001b5c80_GetFloat288.cpp) =====
// 0x1B5C80 GetFloat288(obj): returns the float +0x288
#include "ps2x_decomp.h"
namespace fn_001b5c80 {
PS2X_DECOMP(0x1B5C80, GetFloat288, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    fret(ctx, g.ldf(arg(ctx, 0) + 0x288u));
}
} // namespace fn_001b5c80

// ===== 0x1B5C88 Destroy_1B5C88 (was 001b5c88_Destroy_1B5C88.cpp) =====
// 0x1B5C88 Destroy_1B5C88(obj, flags): vtable 0x69C7F8 at +0x258, frees (0x2022E0) and clears +0x270, +0x268 and
// +0x26C when set, then the base destructor 0x1AEEA0(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001b5c88 {
PS2X_DECOMP(0x1B5C88, Destroy_1B5C88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x258u, 0x69C7F8u);
    for (uint32_t off : {0x270u, 0x268u, 0x26Cu})
        if (const uint32_t p = g.ld32(obj + off))
        {
            call(rdram, ctx, runtime, 0x2022E0u, {p});
            g.st32(obj + off, 0);
        }
    call(rdram, ctx, runtime, 0x1AEEA0u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_001b5c88

// ===== 0x1B5D10 Setup_1B5D10 (was 001b5d10_Setup_1B5D10.cpp) =====
// 0x1B5D10 Setup_1B5D10(obj): 0x1AEF80(obj); +0x274 = 0x1F3648(+0x270, 0), +0x2A8 = 0x1B44D0(+0x268) and
// +0x2AC = 0x1B44D0(+0x26C), each only when the source is set; +0x2B4 = +0x2B8 = 0; then for +0x2C0 and +0x2C4 when
// set: w = 0x1B25F0(obj+0x44, it) goes to +0x2C8 / +0x2CC and gets method 0xFC (vtable at +0x258) with obj+0x10.
#include "ps2x_decomp.h"
namespace fn_001b5d10 {
PS2X_DECOMP(0x1B5D10, Setup_1B5D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {obj});
    uint32_t src = g.ld32(obj + 0x270u);
    setReg(ctx, 4, src);
    if (src != 0)
        g.st32(obj + 0x274u, call(rdram, ctx, runtime, 0x1F3648u, {src, 0}));
    src = g.ld32(obj + 0x268u);
    setReg(ctx, 4, src);
    if (src != 0)
        g.st32(obj + 0x2A8u, call(rdram, ctx, runtime, 0x1B44D0u, {src}));
    src = g.ld32(obj + 0x26Cu);
    setReg(ctx, 4, src);
    if (src != 0)
        g.st32(obj + 0x2ACu, call(rdram, ctx, runtime, 0x1B44D0u, {src}));
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t id = g.ld32(obj + 0x2C0u + k * 4u);
        setReg(ctx, 5, id);
        if (k == 0)
        {
            g.st32(obj + 0x2B4u, 0);
            g.st32(obj + 0x2B8u, 0);
        }
        if (id == 0)
            continue;
        const uint32_t w = call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), id});
        g.st32(obj + 0x2C8u + k * 4u, w);
        const uint32_t vt = g.ld32(w + 0x258u);
        const uint32_t fn = g.ld32(vt + 0xFCu);
        setReg(ctx, 3, vt);
        setReg(ctx, 6, fn);
        call(rdram, ctx, runtime, fn,
             {w + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u)))), g.ld32(obj + 0x10u)});
    }
    retVoid(ctx);
}
} // namespace fn_001b5d10

// ===== 0x1B5DE0 ResetHands_1B5DE0 (was 001b5de0_ResetHands_1B5DE0.cpp) =====
// 0x1B5DE0 ResetHands_1B5DE0(actor): clears +0x20 and calls method 0xF8 (this-offset half at +0xF8, function at
// +0xFC of the vtable at +0x258) with 0 on the two held objects +0x2C8 / +0x2CC that are set.
#include "ps2x_decomp.h"
namespace fn_001b5de0 {
PS2X_DECOMP(0x1B5DE0, ResetHands_1B5DE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t actor = arg(ctx, 0);
    g.st32(actor + 0x20u, 0);
    for (uint32_t at = 0x2C8u; at <= 0x2CCu; at += 4u)
    {
        const uint32_t held = g.ld32(actor + at);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, held);
        if (held == 0)
            continue;
        const uint32_t vtable = g.ld32(held + 0x258u);
        const uint32_t self = held + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0xF8u))));
        setReg(ctx, 2, vtable);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xFCu), {self, 0});
    }
    retVoid(ctx);
}
} // namespace fn_001b5de0

// ===== 0x1B5E48 AttachAndNotify_1B5E48 (was 001b5e48_AttachAndNotify_1B5E48.cpp) =====
// 0x1B5E48 AttachAndNotify_1B5E48(obj, other): Attach_1AF120(obj, other); when +0x2B0 and +0x2B4 are both set,
// +0x2B4 is cleared. Then each child at +0x2C8 / +0x2CC that is set gets its method at vtable +0xF8/+0xFC (this
// adjusted by the halfword at +0xF8) with 1.
#include "ps2x_decomp.h"
namespace fn_001b5e48 {
PS2X_DECOMP(0x1B5E48, AttachAndNotify_1B5E48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF120u);
    const uint32_t active = g.ld32(obj + 0x2B0u);
    const uint32_t pending = active != 0 ? g.ld32(obj + 0x2B4u) : 0;
    if (pending != 0)
        g.st32(obj + 0x2B4u, 0);
    setReg(ctx, 2, pending); // v0: the last word tested, what returns when no child is called
    for (uint32_t at : {0x2C8u, 0x2CCu})
    {
        const uint32_t child = g.ld32(obj + at);
        setReg(ctx, 6, child); // a2: the child, as the game holds it
        setReg(ctx, 5, 1);
        if (child == 0)
            continue;
        const uint32_t vt = g.ld32(child + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))), 1u});
    }
    retVoid(ctx);
}
} // namespace fn_001b5e48

// ===== 0x1B5EC8 SetValueAndNotify_1B5EC8 (was 001b5ec8_SetValueAndNotify_1B5EC8.cpp) =====
// 0x1B5EC8 SetValueAndNotify_1B5EC8(obj, value): +0x10 = value; when the second child (+0x2CC) is set, the first
// child (+0x2C8, not checked) and then the second (if still set) get their method at vtable +0xF8/+0xFC (this
// adjusted by the halfword at +0xF8) with the value (the second reads it back from +0x10).
#include "ps2x_decomp.h"
namespace fn_001b5ec8 {
PS2X_DECOMP(0x1B5EC8, SetValueAndNotify_1B5EC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x10u, value);
    if (g.ld32(obj + 0x2CCu) == 0)
    {
        setReg(ctx, 2, 0); // v0 is the word it tested
        return retVoid(ctx);
    }
    auto notify = [&](uint32_t child, uint32_t v) {
        setReg(ctx, 6, child);
        const uint32_t vt = g.ld32(child + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))), v});
    };
    { // the first child: a1 is still the caller's value
        const uint32_t child = g.ld32(obj + 0x2C8u);
        setReg(ctx, 6, child);
        const uint32_t vt = g.ld32(child + 0x258u);
        setReg(ctx, 4, child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu));
    }
    const uint32_t second = g.ld32(obj + 0x2CCu);
    setReg(ctx, 6, second);
    if (second != 0)
        notify(second, g.ld32(obj + 0x10u));
    retVoid(ctx);
}
} // namespace fn_001b5ec8

// ===== 0x1B5F38 SetMode15AndNotify_1B5F38 (was 001b5f38_SetMode15AndNotify_1B5F38.cpp) =====
// 0x1B5F38 SetMode15AndNotify_1B5F38(obj): SetMode15_1AF170(obj); when +0x2B0 is set, +0x2B8 = 0 and +0x2B4 = 1.
// Then each child at +0x2C8 / +0x2CC that is set gets its method at vtable +0xF8/+0xFC (this adjusted by the
// halfword at +0xF8) with 0.
#include "ps2x_decomp.h"
namespace fn_001b5f38 {
PS2X_DECOMP(0x1B5F38, SetMode15AndNotify_1B5F38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF170u);
    setReg(ctx, 2, 1); // v0 = 1 (its delay slot), what returns when no child is called
    if (g.ld32(obj + 0x2B0u) != 0)
    {
        g.st32(obj + 0x2B8u, 0);
        g.st32(obj + 0x2B4u, 1);
    }
    for (uint32_t at : {0x2C8u, 0x2CCu})
    {
        const uint32_t child = g.ld32(obj + at);
        setReg(ctx, 6, child);
        setReg(ctx, 5, 0);
        if (child == 0)
            continue;
        const uint32_t vt = g.ld32(child + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))), 0u});
    }
    retVoid(ctx);
}
} // namespace fn_001b5f38

// ===== 0x1B5FB0 Update_1B5FB0 (was 001b5fb0_Update_1B5FB0.cpp) =====
// 0x1B5FB0 Update_1B5FB0(obj, info): base update 0x1AEFE0(obj, info); while +0x2B0 and +0x2B4 are set, +0x2B4 =
// 0x1B4198(obj + 0x2B8, color obj+0x250, color (obj+0x44)+0x140, obj + 0x2BC, info+4, 0.35f, 2.857f) != 0.
#include "ps2x_decomp.h"
namespace fn_001b5fb0 {
PS2X_DECOMP(0x1B5FB0, Update_1B5FB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1AEFE0u, {obj, info});
    for (uint32_t off : {0x2B0u, 0x2B4u})
    {
        setReg(ctx, 2, g.ld32(obj + off));
        if (g.ld32(obj + off) == 0)
        {
            retVoid(ctx);
            return;
        }
    }
    const uint32_t other = g.ld32(obj + 0x44u);
    const uint32_t c1 = g.ld32(obj + 0x250u), c2 = g.ld32(other + 0x140u);
    setReg(ctx, 4, obj + 0x2B8u);
    setReg64(ctx, 5, c1); // the colors go zero-extended
    setReg64(ctx, 6, c2);
    setReg(ctx, 7, obj + 0x2BCu);
    setReg(ctx, 8, c2);
    setReg64(ctx, 3, 0xFFFFFFFFull);
    ctx->f[12] = g.ldf(info + 4u);
    ctx->f[13] = asFloat(0x3EB33333u);
    ctx->f[14] = asFloat(0x4036DB6Eu);
    call(rdram, ctx, runtime, 0x1B4198u, {});
    const uint32_t r = reg64(ctx, 2) != 0 ? 1u : 0u;
    g.st32(obj + 0x2B4u, r);
    ret(ctx, r);
}
} // namespace fn_001b5fb0

// ===== 0x1B6068 InitLamp_1B6068 (was 001b6068_InitLamp_1B6068.cpp) =====
// 0x1B6068 InitLamp_1B6068(obj, cfg): the base set-up 0x1AE5A0(obj, cfg), then +0x258 = 0x69CA30 (vtable), +0x268 =
// 2, +0x298 = 0x69CB40, the words +0x260/264/284/288/28C/290/294/29C/2A0/2A4 = 0, the 12 bytes at +0x26C and at
// +0x278 cleared (0x3124F4 = memset). Then reads the settings with 0x197BA0 (int: 0x69C958 -> +0x264, 0x69C968 ->
// +0x284, 0x69C978 -> +0x288) and three colours with 0x197DC8 (into a stack word that starts as 0xFFFFFFFF and keeps
// the last value): 0x69C988 -> +0x27C, 0x69C998 -> +0x278, 0x69C9A8 -> +0x280, stored as the bytes from the top
// down; then ints 0x69C9B8 -> +0x270, 0x69C9C8 -> +0x26C, 0x69C9D8 -> +0x274. Returns obj.
// each colour word goes in as bytes: top byte, then the next two, then the low byte last
// a3 / t0 keep the previous colour's shifted word and low byte into the next call, as the game leaves them
#include "ps2x_decomp.h"
namespace fn_001b6068 {
PS2X_DECOMP(0x1B6068, InitLamp_1B6068, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    g.st32(obj + 0x258u, 0x69CA30u);
    g.st32(obj + 0x268u, 2);
    g.st32(obj + 0x260u, 0);
    g.st32(obj + 0x264u, 0);
    g.st32(obj + 0x284u, 0);
    g.st32(obj + 0x288u, 0);
    g.st32(obj + 0x298u, 0x69CB40u);
    g.st32(obj + 0x28Cu, 0);
    g.st32(obj + 0x294u, 0);
    g.st32(obj + 0x290u, 0);
    g.st32(obj + 0x29Cu, 0);
    g.st32(obj + 0x2A0u, 0);
    g.st32(obj + 0x2A4u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x26Cu, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x278u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C958u, obj + 0x264u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C968u, obj + 0x284u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C978u, obj + 0x288u});
    const uint32_t colour = f.at(0);
    g.st32(colour, 0xFFFFFFFFu);
    auto readColour = [&](uint32_t key, uint32_t to)
    {
        call(rdram, ctx, runtime, 0x197DC8u, {cfg, key, colour});
        const uint32_t v = g.ld32(colour);
        g.st8(to, static_cast<uint8_t>(v >> 24));
        g.st8(to + 1u, static_cast<uint8_t>((v & 0xFFFFFFu) >> 16));
        g.st8(to + 2u, static_cast<uint8_t>(v >> 8));
        g.st8(to + 3u, g.ld8(colour));
        return v;
    };
    uint32_t v = readColour(0x69C988u, obj + 0x27Cu);
    setReg(ctx, 7, v >> 8);
    setReg(ctx, 8, g.ld8(colour));
    v = readColour(0x69C998u, obj + 0x278u);
    setReg(ctx, 7, v >> 8);
    setReg(ctx, 8, g.ld8(colour));
    const uint32_t last = readColour(0x69C9A8u, obj + 0x280u);
    setReg(ctx, 7, g.ld8(colour));
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C9B8u, obj + 0x270u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C9C8u, obj + 0x26Cu});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C9D8u, obj + 0x274u});
    setReg(ctx, 3, last >> 24);
    ret(ctx, obj);
}
} // namespace fn_001b6068

// ===== 0x1B6260 AddPick_1B6260 (was 001b6260_AddPick_1B6260.cpp) =====
// 0x1B6260 AddPick_1B6260(mgr): asks 0x1B6AB8(mgr, &kind) for a target (kind starts as 2); none returns 0. Else a
// new 0x30-byte entry (0x2023C0) holds the target and kind (+0x20), is set up by 0x1B6BD0(mgr, entry), and the
// range +0x29C becomes the entry's +0x1C plus 5 / 8 / 15 / 25 by the kinds of 0x1B69A0(mgr, &mode) and the entry
// (no mode: +0x2A0 = 1 instead). +0x268 = kind, the entry is appended to the list at +0x28C (count, head +4,
// tail +8) in a 0xC-byte node (0x202160), and the new count is returned.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b6260 {
PS2X_DECOMP(0x1B6260, AddPick_1B6260, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    Frame f(ctx, 0x60);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1B6AB8 and 0x1B69A0 see next to the kinds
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
    }
    g.st32(f.at(0), 2);
    const uint32_t target = call(rdram, ctx, runtime, 0x1B6AB8u, {mgr, f.at(0)});
    if (target == 0)
    {
        setReg(ctx, 4, 0x30u);
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x30u, 2});
    g.st32(entry, target);
    g.st32(entry + 0x20u, g.ld32(f.at(0)));
    call(rdram, ctx, runtime, 0x1B6BD0u, {mgr, entry});
    g.st32(f.at(4u), 2);
    if (call(rdram, ctx, runtime, 0x1B69A0u, {mgr, f.at(4u)}) == 0)
    {
        g.st32(mgr + 0x2A0u, 1);
    }
    else
    {
        const uint32_t mode = g.ld32(f.at(4u)), kind = g.ld32(entry + 0x20u);
        float add;
        if (mode == 2)
            add = kind == 2 ? 5.0f : kind < 2 ? 8.0f : 15.0f;
        else if (mode < 2)
            add = kind == 2 ? 25.0f : 15.0f;
        else
            add = 15.0f;
        g.stf(mgr + 0x29Cu, FPU_ADD_S(g.ldf(entry + 0x1Cu), add));
    }
    g.st32(mgr + 0x268u, g.ld32(entry + 0x20u));
    const uint32_t list = mgr + 0x28Cu;
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(node, entry);
    g.st32(node + 4u, 0);
    g.st32(node + 8u, g.ld32(list + 8u));
    if (g.ld32(list + 8u) != 0)
        g.st32(g.ld32(list + 8u) + 4u, node);
    if (g.ld32(list + 4u) == 0)
        g.st32(list + 4u, node);
    g.st32(list + 8u, node);
    g.st32(mgr + 0x28Cu, g.ld32(mgr + 0x28Cu) + 1u);
    setReg(ctx, 3, node);
    ret(ctx, g.ld32(mgr + 0x28Cu));
}
} // namespace fn_001b6260

// ===== 0x1B63C8 StepTracks_1B63C8 (was 001b63c8_StepTracks_1B63C8.cpp) =====
// 0x1B63C8 StepTracks_1B63C8(obj, f12 = dt): steps every track of the chain *(obj +0x290) (next +4, data +0) with
// 0x1B4078(data +0x24, data +0x14, f12 = dt, f13 = +0x2C, f14 = +0x28, f15 = +0xC, f16 = +8), counting them in
// +0x2A4. When any track finished (returned 0), drops the first node of the list +0x28C (the search compares a
// node's +0 with itself, so it always takes the first): unlinks it, frees it (0x2022E0) and returns the new count.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001b63c8 {
PS2X_DECOMP(0x1B63C8, StepTracks_1B63C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x60);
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
        g.stf(f.at(0x50u), ctx->f[20]);
    }
    bool finished = false;
    g.st32(obj + 0x2A4u, 0);
    for (uint32_t t = g.ld32(obj + 0x290u); t != 0; t = g.ld32(t + 4u))
    {
        const uint32_t data = g.ld32(t);
        ctx->f[12] = dt;
        ctx->f[13] = g.ldf(data + 0x2Cu);
        ctx->f[14] = g.ldf(data + 0x28u);
        ctx->f[15] = g.ldf(data + 0xCu);
        ctx->f[16] = g.ldf(data + 8u);
        const uint32_t r = call(rdram, ctx, runtime, 0x1B4078u, {data + 0x24u, data + 0x14u});
        g.st32(obj + 0x2A4u, g.ld32(obj + 0x2A4u) + 1u);
        if (r == 0)
            finished = true;
    }
    if (!finished)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t list = obj + 0x28Cu;
    uint32_t node = g.ld32(list + 4u);
    while (node != 0 && g.ld32(node) != g.ld32(node)) // PS2 quirk kept: always true, so the first node is taken
        node = g.ld32(node + 4u);
    if (node == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
    if (prev == 0)
        g.st32(list + 4u, next);
    else
        g.st32(prev + 4u, next);
    const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
    if (next2 == 0)
        g.st32(list + 8u, prev2);
    else
        g.st32(next2 + 8u, prev2);
    call(rdram, ctx, runtime, 0x2022E0u, {node});
    const uint32_t count = g.ld32(list) - 1u;
    g.st32(list, count);
    ret(ctx, count);
}
} // namespace fn_001b63c8

// ===== 0x1B64E0 DestroyList_1B64E0 (was 001b64e0_DestroyList_1B64E0.cpp) =====
// 0x1B64E0 DestroyList_1B64E0(list, free): list {count, head, tail, vtable}: vtable 0x69CB40 at +0xC; every node
// (+4 next, +8 prev) is unlinked from the head and deleted (0x2022E0); with bit 0 of free the list itself is
// deleted. Returns 0, or what the delete returns.
#include "ps2x_decomp.h"
namespace fn_001b64e0 {
namespace
{
    // unlinks the head node of list {count, head, tail} and deletes it
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B64E0, DestroyList_1B64E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t list = arg(ctx, 0), free = arg(ctx, 1);
    g.st32(list + 0xCu, 0x69CB40u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    if ((free & 1u) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
} // namespace fn_001b64e0

// ===== 0x1B6590 Destroy_1B6590 (was 001b6590_Destroy_1B6590.cpp) =====
// 0x1B6590 Destroy_1B6590(obj, free): vtable 0x69CA30 at +0x258; every node of the list at +0x28C {count, head,
// tail, vtable} (node: +4 next, +8 prev) is unlinked from the head and deleted (0x2022E0); then the list's own
// destructor (vtable 0x69CB40, the same loop, inlined) and the base destructor Destroy_1AEEA0(obj, free).
#include "ps2x_decomp.h"
namespace fn_001b6590 {
namespace
{
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B6590, Destroy_1B6590, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t objReg = reg64(ctx, 4), freeReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), list = obj + 0x28Cu;
    g.st32(obj + 0x258u, 0x69CA30u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    g.st32(list + 0xCu, 0x69CB40u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, freeReg);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
} // namespace fn_001b6590

// ===== 0x1B66C0 Reset_1B66C0 (was 001b66c0_Reset_1B66C0.cpp) =====
// 0x1B66C0 Reset_1B66C0(obj): UpdateFlag14From17E428(obj); +0x260 = 0, +0x29C = 0.0; AddPick_1B6260(obj);
// +0x2A0 = +0x2A4 = 0, +0x268 = 2. Then Call1807D8On6BFA38(name, 1) with the name 0x69C9E8 / 0x69C9F0 / 0x69C9F8 for
// the first of the floats 11, 10, 12 (GetFloat6BF9A0) above 0, or 0 when none is.
#include "ps2x_decomp.h"
namespace fn_001b66c0 {
PS2X_DECOMP(0x1B66C0, Reset_1B66C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const float savedF20 = ctx->f[20];
    ctx->f[20] = 0.0f; // the game keeps its 0.0 in f20 while its callees run
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u);
    g.st32(obj + 0x260u, 0);
    g.stf(obj + 0x29Cu, 0.0f);
    call(rdram, ctx, runtime, 0x1B6260u, {obj});
    g.st32(obj + 0x2A0u, 0);
    g.st32(obj + 0x2A4u, 0);
    g.st32(obj + 0x268u, 2);
    uint32_t name = 0;
    static const struct { uint32_t index, name; } kChoices[] = {{11, 0x69C9E8u}, {10, 0x69C9F0u}, {12, 0x69C9F8u}};
    for (const auto &c : kChoices)
    {
        call(rdram, ctx, runtime, 0x17E428u, {c.index});
        if (0.0f < ctx->f[0])
        {
            name = c.name;
            break;
        }
    }
    call(rdram, ctx, runtime, 0x180DF8u, {name, 1u});
    ctx->f[20] = savedF20;
    retVoid(ctx);
}
} // namespace fn_001b66c0

// ===== 0x1B6788 ClearItems_1B6788 (was 001b6788_ClearItems_1B6788.cpp) =====
// 0x1B6788 ClearItems_1B6788(obj): SetupChannels_17B250(*0x33870C, 1), obj+0x20 = 0, and every node of the list at
// +0x28C {count, head, tail} (node: +4 next, +8 prev) is unlinked from the head and deleted (0x2022E0). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001b6788 {
namespace
{
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B6788, ClearItems_1B6788, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), list = obj + 0x28Cu;
    call(rdram, ctx, runtime, 0x17B250u, {g.ld32(0x33870Cu), 1u});
    g.st32(obj + 0x20u, 0);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    ret(ctx, 0);
}
} // namespace fn_001b6788

// ===== 0x1B6830 ApplyItems_1B6830 (was 001b6830_ApplyItems_1B6830.cpp) =====
// 0x1B6830 ApplyItems_1B6830(obj): ForEach_1AF040(obj), then for each item in the list at +0x290 (node: +0 item,
// +4 next): ApplyWithTag(GetCurrent702D34(0), item+0 , item + 0x10, &obj[0x278 + slot * 4], 1) with f12 =
// obj[0x26C + slot * 4], slot = item+0x20.
#include "ps2x_decomp.h"
namespace fn_001b6830 {
PS2X_DECOMP(0x1B6830, ApplyItems_1B6830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF040u);
    for (uint32_t node = g.ld32(obj + 0x290u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        if (item == 0)
            continue;
        const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0u});
        const uint32_t slot4 = g.ld32(item + 0x20u) << 2;
        ctx->f[12] = g.ldf(obj + 0x26Cu + slot4);
        call(rdram, ctx, runtime, 0x2173B0u, {current, g.ld32(item), item + 0x10u, obj + 0x278u + slot4, 1u});
    }
    retVoid(ctx);
}
} // namespace fn_001b6830

// ===== 0x1B68C8 Update_1B68C8 (was 001b68c8_Update_1B68C8.cpp) =====
// 0x1B68C8 Update_1B68C8(obj, clock): ForEachChild24_1AEFE0(obj, clock); without a clock that is all. Else
// StepTracks_1B63C8(obj, f12 = clock+4). When the list at +0x28C has entries and its tail's item is set and
// SpanReaches29C(obj, item) says so, AddPick_1B6260(obj) adds the next one unless +0x2A0 is set. Then, when +0x2A4
// is clear and +0x2A0 set, Push_1B26D0(obj+0x44, 0, 0, f12 = 1.0). Returns the last result (or the word tested).
#include "ps2x_decomp.h"
namespace fn_001b68c8 {
PS2X_DECOMP(0x1B68C8, Update_1B68C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), clock = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1AEFE0u);
    if (clock == 0)
        return retVoid(ctx);
    ctx->f[12] = g.ldf(clock + 4u);
    call(rdram, ctx, runtime, 0x1B63C8u, {obj});
    const uint32_t list = obj + 0x28Cu;
    const uint32_t item = g.ld32(list) != 0 ? g.ld32(g.ld32(list + 8u)) : 0u;
    setReg(ctx, 5, item);
    if (item != 0 && call(rdram, ctx, runtime, 0x1B6CE0u, {obj, item}) != 0 && g.ld32(obj + 0x2A0u) == 0)
        call(rdram, ctx, runtime, 0x1B6260u, {obj});
    const uint32_t busy = g.ld32(obj + 0x2A4u);
    if (busy != 0)
        return ret(ctx, busy);
    const uint32_t waiting = g.ld32(obj + 0x2A0u);
    if (waiting == 0)
        return ret(ctx, 0);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x1B26D0u, {g.ld32(obj + 0x44u), 0u, 0u});
    retVoid(ctx);
}
} // namespace fn_001b68c8

// ===== 0x1B6980 Forward_1AE9B0 (was 001b6980_Forward_1AE9B0.cpp) =====
// 0x1B6980 Forward_1AE9B0(): calls the base handler 0x1AE9B0 with the same arguments (a thunk)
#include "ps2x_decomp.h"
namespace fn_001b6980 {
PS2X_DECOMP(0x1B6980, Forward_1AE9B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1AE9B0);
    retVoid(ctx);
}
} // namespace fn_001b6980

// ===== 0x1B69A0 FindName_1B69A0 (was 001b69a0_FindName_1B69A0.cpp) =====
// 0x1B69A0 FindName_1B69A0(obj, out): up to 5 rounds (more while the last lookup of a round fails) of building the
// names 0x313F10(buf, 0x69CA00, prefix[i], obj+0x260) for the three prefixes at 0x339290 and looking each up with
// 0x1F3648(buf, 0); the first one found that is neither 0x69CA08 nor 0x69CA20 (0x3176A8 compares) gives *out = i
// and 1. Otherwise *out = 2 and 0. The rounds all build the same names: obj+0x260 is never moved on.
#include "ps2x_decomp.h"
namespace fn_001b69a0 {
PS2X_DECOMP(0x1B69A0, FindName_1B69A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    Frame f(ctx, 0x130);
    const uint32_t buf = f.at(0);
    int32_t round = static_cast<int32_t>(g.ld32(obj + 0x260u));
    const int32_t end = round + 5;
    g.st32(f.at(0x80u), static_cast<uint32_t>(end));
    uint32_t found = 0;
    for (;;)
    {
        for (uint32_t i = 0; i < 3; ++i)
        {
            call(rdram, ctx, runtime, 0x313F10u, {buf, 0x69CA00u, g.ld32(0x339290u + i * 4u), g.ld32(obj + 0x260u)});
            found = call(rdram, ctx, runtime, 0x1F3648u, {buf, 0});
            if (found == 0)
                continue;
            if (call(rdram, ctx, runtime, 0x3176A8u, {found, 0x69CA08u}) == 0)
                continue;
            if (call(rdram, ctx, runtime, 0x3176A8u, {found, 0x69CA20u}) == 0)
                continue;
            g.st32(out, i);
            ret(ctx, 1);
            return;
        }
        ++round;
        if (found != 0 && round >= end)
            break;
    }
    setReg(ctx, 3, 2);
    g.st32(out, 2);
    ret(ctx, 0);
}
} // namespace fn_001b69a0

// ===== 0x1B6AB8 NextName_1B6AB8 (was 001b6ab8_NextName_1B6AB8.cpp) =====
// 0x1B6AB8 NextName_1B6AB8(obj, out): like 0x1B69A0, but each round moves obj+0x260 on by one, and the name found
// (neither 0x69CA08 nor 0x69CA20) is returned with *out = its prefix index (obj+0x260 moved on once more). After
// 5 rounds (more while the last lookup of a round fails) it returns the last lookup, leaving *out alone.
#include "ps2x_decomp.h"
namespace fn_001b6ab8 {
PS2X_DECOMP(0x1B6AB8, NextName_1B6AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    Frame f(ctx, 0x120);
    const uint32_t buf = f.at(0);
    const int32_t end = static_cast<int32_t>(g.ld32(obj + 0x260u)) + 5;
    uint32_t found = 0;
    for (;;)
    {
        for (uint32_t i = 0; i < 3; ++i)
        {
            call(rdram, ctx, runtime, 0x313F10u, {buf, 0x69CA00u, g.ld32(0x339290u + i * 4u), g.ld32(obj + 0x260u)});
            found = call(rdram, ctx, runtime, 0x1F3648u, {buf, 0});
            if (found == 0)
                continue;
            if (call(rdram, ctx, runtime, 0x3176A8u, {found, 0x69CA08u}) == 0)
                continue;
            if (call(rdram, ctx, runtime, 0x3176A8u, {found, 0x69CA20u}) == 0)
                continue;
            g.st32(out, i);
            const uint32_t next = g.ld32(obj + 0x260u) + 1u;
            setReg(ctx, 3, next);
            g.st32(obj + 0x260u, next);
            ret(ctx, found);
            return;
        }
        const uint32_t next = g.ld32(obj + 0x260u) + 1u;
        g.st32(obj + 0x260u, next);
        if (found != 0 && static_cast<int32_t>(next) >= end)
            break;
    }
    ret(ctx, found);
}
} // namespace fn_001b6ab8

// ===== 0x1B6BD0 Layout_1B6BD0 (was 001b6bd0_Layout_1B6BD0.cpp) =====
// 0x1B6BD0 Layout_1B6BD0(obj, out): the box {x = obj+0x264, y = 448, w = 512 - 2x, h = obj+0x288} (also at out+0x10)
// is laid out by 0x217510(0x216EA0(0), out+0, box, f12 = width word out+0x20 of obj+0x26C) into n lines (out+4);
// out+0x1C = n * h, out+8 = -(n * h), out+0xC = out+0x14, out+0x24 = 0, out+0x2C = (out+0x14 - out+8) / obj+0x284
// and out+0x28 = its inverse when above 0, else 10000.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b6bd0 {
PS2X_DECOMP(0x1B6BD0, Layout_1B6BD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    Frame f(ctx, 0x40);
    uint64_t q[4];
    std::memcpy(q, &ctx->r[16], 32);
    g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x217510 sees next to the box
    g.st64(f.at(0x38u), q[1]);
    g.st64(f.at(0x20u), q[2]);
    g.st64(f.at(0x28u), q[3]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const float x = g.ldf(obj + 0x264u);
    g.stf(out + 0x14u, 448.0f);
    g.stf(out + 0x10u, x);
    g.stf(f.at(0), x);
    g.stf(f.at(4u), 448.0f);
    const float w = FPU_SUB_S(512.0f, FPU_ADD_S(g.ldf(obj + 0x264u), g.ldf(obj + 0x264u)));
    g.stf(out + 0x18u, w);
    g.stf(f.at(8u), w);
    g.stf(f.at(0xCu), g.ldf(obj + 0x288u));
    const uint32_t font = call(rdram, ctx, runtime, 0x216EA0u, {0});
    setReg(ctx, 3, obj + (g.ld32(out + 0x20u) << 2));
    ctx->f[12] = g.ldf(obj + (g.ld32(out + 0x20u) << 2) + 0x26Cu);
    const uint32_t lines = call(rdram, ctx, runtime, 0x217510u, {font, g.ld32(out), f.at(0)});
    g.st32(out + 4u, lines);
    const float height = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(lines)), g.ldf(obj + 0x288u));
    const float top = g.ldf(out + 0x14u);
    g.stf(out + 0x24u, 0.0f);
    g.stf(out + 0xCu, top);
    const float bottom = FPU_SUB_S(0.0f, height);
    g.stf(out + 0x1Cu, height);
    g.stf(out + 8u, bottom);
    const float pages = FPU_DIV_S(FPU_SUB_S(top, bottom), g.ldf(obj + 0x284u));
    g.stf(out + 0x2Cu, pages);
    if (FPU_C_OLT_S(0.0f, pages))
        ctx->f[0] = FPU_DIV_S(1.0f, pages);
    else
        ctx->f[0] = 10000.0f;
    g.stf(out + 0x28u, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_001b6bd0

// ===== 0x1B6CE0 SpanReaches29C (was 001b6ce0_SpanReaches29C.cpp) =====
// 0x1B6CE0 SpanReaches29C(obj, span): 0 without span; otherwise 1 when float obj+0x29C <= span+0xC - span+0x14
// (f0, f1, f2 are left holding the values, as in the game).
// PS2RECOMP-QUIRK: float results round to nearest and the compare follows IEEE rules, as PS2Recomp's FPU macros do;
// the EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b6ce0 {
PS2X_DECOMP(0x1B6CE0, SpanReaches29C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = arg(ctx, 0), span = arg(ctx, 1);
    const float lo = g.ldf(span + 0x14u);
    const float len = FPU_SUB_S(g.ldf(span + 0xCu), lo);
    const float need = g.ldf(obj + 0x29Cu);
    ctx->f[0] = lo;
    ctx->f[1] = len;
    ctx->f[2] = need;
    ret(ctx, FPU_C_OLE_S(need, len) ? 1u : 0u);
}
} // namespace fn_001b6ce0

// ===== 0x1B6D10 InitRange2_446 (was 001b6d10_InitRange2_446.cpp) =====
// 0x1B6D10 InitRange2_446(obj): obj+8 = 0, floats obj+0xC = 2.0 and obj+0x10 = 446.0, memset(obj, 0, 8), then
// obj+0x18 = obj+0x14 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_001b6d10 {
PS2X_DECOMP(0x1B6D10, InitRange2_446, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    ctx->f[0] = 2.0f;
    ctx->f[1] = 446.0f;
    g.st32(o + 8u, 0);
    g.stf(o + 0xCu, 2.0f);
    g.stf(o + 0x10u, 446.0f);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x3124F4u);
    g.st32(o + 0x18u, 0);
    g.st32(o + 0x14u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001b6d10

// ===== 0x1B6D68 DeletingDtor_1B6D68 (was 001b6d68_DeletingDtor_1B6D68.cpp) =====
// 0x1B6D68 DeletingDtor_1B6D68(obj, flags): frees obj (0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001b6d68 {
PS2X_DECOMP(0x1B6D68, DeletingDtor_1B6D68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001b6d68

// ===== 0x1B6D90 Hold_1B6D90 (was 001b6d90_Hold_1B6D90.cpp) =====
// 0x1B6D90 Hold_1B6D90(obj, hold): with hold, obj+8 = 0x1B33F8(11); then obj+8's use count (+0x54) goes up for hold
// and down otherwise.
#include "ps2x_decomp.h"
namespace fn_001b6d90 {
PS2X_DECOMP(0x1B6D90, Hold_1B6D90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t hold = reg64(ctx, 5);
    if (hold != 0)
        g.st32(obj + 8u, call(rdram, ctx, runtime, 0x1B33F8u, {0xBu}));
    const uint32_t res = g.ld32(obj + 8u);
    if (res != 0)
    {
        const uint32_t n = g.ld32(res + 0x54u) + (hold != 0 ? 1u : 0xFFFFFFFFu);
        g.st32(res + 0x54u, n);
        setReg(ctx, 2, n);
    }
    retVoid(ctx);
}
} // namespace fn_001b6d90

// ===== 0x1B6DF0 SetRange256Mid (was 001b6df0_SetRange256Mid.cpp) =====
// 0x1B6DF0 SetRange256Mid(p): p[0] = 256.0f; p[1] = p[3] + (p[4] - p[3]) * 0.5f (floats). f0 is left as the half
// difference.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b6df0 {
PS2X_DECOMP(0x1B6DF0, SetRange256Mid, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const float lo = g.ldf(p + 0xCu);
    const float hi = g.ldf(p + 0x10u);
    g.stf(p, 256.0f);
    const float half = FPU_MUL_S(FPU_SUB_S(hi, lo), 0.5f);
    g.stf(p + 4u, FPU_ADD_S(lo, half));
    ctx->f[0] = half;
    retVoid(ctx);
}
} // namespace fn_001b6df0

// ===== 0x1B6E28 SetFloatsC10 (was 001b6e28_SetFloatsC10.cpp) =====
// 0x1B6E28 SetFloatsC10(obj, f12, f13): obj+0xC = the second float argument (f13), obj+0x10 = the first (f12).
#include "ps2x_decomp.h"
namespace fn_001b6e28 {
PS2X_DECOMP(0x1B6E28, SetFloatsC10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0xC, farg(ctx, 1));
    g.stf(obj + 0x10, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_001b6e28

// ===== 0x1B6E38 DrawMarker_1B6E38 (was 001b6e38_DrawMarker_1B6E38.cpp) =====
// 0x1B6E38 DrawMarker_1B6E38(pos, item): 0x1B4010(pos+8); a cleared 0x100-byte buffer gets 0x1B38A8(buf, 0x69CB88, 0)
// with the quad (pos x, pos y, 40, 40, *0x730FE0, 1 / item+0x80, 0, 0, stack 1.0, 1.0), then 0x1B3FE0(buf, 4); +0x14
// = 0.0f when +0x18 is 0, and +0x18 = 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b6e38 {
PS2X_DECOMP(0x1B6E38, DrawMarker_1B6E38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 0), item = arg(ctx, 1);
    Frame f(ctx, 0x170);
    call(rdram, ctx, runtime, 0x1B4010u, {g.ld32(pos + 8u)});
    const float scale = FPU_DIV_S(1.0f, g.ldf(item + 0x80u));
    const uint32_t buf = f.at(0x10u);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x100u});
    setReg(ctx, 2, 0x730000u);
    ctx->f[14] = 40.0f;
    ctx->f[12] = g.ldf(pos);
    ctx->f[13] = g.ldf(pos + 4u);
    ctx->f[18] = 0.0f;
    ctx->f[16] = g.ldf(0x730FE0u);
    ctx->f[19] = 0.0f;
    ctx->f[17] = scale;
    ctx->f[15] = 40.0f;
    g.stf(f.at(8u), 1.0f);
    g.stf(f.at(0), 1.0f);
    call(rdram, ctx, runtime, 0x1B38A8u, {buf, 0x69CB88u, 0});
    call(rdram, ctx, runtime, 0x1B3FE0u, {buf, 4});
    setReg(ctx, 2, g.ld32(pos + 0x18u));
    if (g.ld32(pos + 0x18u) == 0)
        g.stf(pos + 0x14u, 0.0f);
    g.st32(pos + 0x18u, 0);
    retVoid(ctx);
}
} // namespace fn_001b6e38

// ===== 0x1B6F20 Scroll_1B6F20 (was 001b6f20_Scroll_1B6F20.cpp) =====
// 0x1B6F20 Scroll_1B6F20(view, dir, f12 = scale): the speed +0x14 eases up by 0.025 to 1.0 (+0x18 = 1); the step
// speed * 4.85 * 60 * the frame time (+4 of 0x1D8030()) moves the view: dir 4/5 y -/+, 6/7 x -/+, 12 y and 13 x
// back by scale * step. Then 0x1B7050(view).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b6f20 {
PS2X_DECOMP(0x1B6F20, Scroll_1B6F20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), dir = arg(ctx, 1);
    const float scale = ctx->f[12];
    g.st32(view + 0x18u, 1);
    const float speed = FPU_ADD_S(g.ldf(view + 0x14u), asFloat(0x3CCCCCCDu));
    g.stf(view + 0x14u, speed);
    if (FPU_C_OLT_S(1.0f, speed))
        g.stf(view + 0x14u, 1.0f);
    float step = FPU_MUL_S(g.ldf(view + 0x14u), asFloat(0x409B3333u));
    const uint32_t clock = call(rdram, ctx, runtime, 0x1D8030u, {});
    step = FPU_MUL_S(step, FPU_MUL_S(g.ldf(clock + 4u), 60.0f));
    switch (dir)
    {
    case 4: g.stf(view + 4u, FPU_SUB_S(g.ldf(view + 4u), step)); break;
    case 5: g.stf(view + 4u, FPU_ADD_S(g.ldf(view + 4u), step)); break;
    case 6: g.stf(view, FPU_SUB_S(g.ldf(view), step)); break;
    case 7: g.stf(view, FPU_ADD_S(g.ldf(view), step)); break;
    case 12: g.stf(view + 4u, FPU_SUB_S(g.ldf(view + 4u), FPU_MUL_S(scale, step))); break;
    case 13: g.stf(view, FPU_SUB_S(g.ldf(view), FPU_MUL_S(scale, step))); break;
    default: break;
    }
    call(rdram, ctx, runtime, 0x1B7050u, {view});
    retVoid(ctx);
}
} // namespace fn_001b6f20

// ===== 0x1B7050 ClampView_1B7050 (was 001b7050_ClampView_1B7050.cpp) =====
// 0x1B7050 ClampView_1B7050(v): v[0] kept within 2..510, v[1] within v[3]..v[4].
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b7050 {
PS2X_DECOMP(0x1B7050, ClampView_1B7050, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float lo = asFloat(0x40000000u), hi = asFloat(0x43FF0000u);
    if (FPU_C_OLT_S(g.ldf(v), lo))
        g.stf(v, lo);
    if (FPU_C_OLT_S(hi, g.ldf(v)))
        g.stf(v, hi);
    if (FPU_C_OLT_S(g.ldf(v + 4u), g.ldf(v + 0xCu)))
        g.stf(v + 4u, g.ldf(v + 0xCu));
    const float y = g.ldf(v + 4u), top = g.ldf(v + 0x10u);
    if (FPU_C_OLT_S(top, y))
        g.stf(v + 4u, top);
    ctx->f[0] = y;
    ctx->f[1] = top;
    retVoid(ctx);
}
} // namespace fn_001b7050

// ===== 0x1B70C8 Call1B70F0IfSet (was 001b70c8_Call1B70F0IfSet.cpp) =====
// 0x1B70C8 Call1B70F0IfSet(a, b): 0 if b is 0 (whole register), else 0x1B70F0(a, b).
#include "ps2x_decomp.h"
namespace fn_001b70c8 {
PS2X_DECOMP(0x1B70C8, Call1B70F0IfSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 2, 0);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x1B70F0u);
    retVoid(ctx);
}
} // namespace fn_001b70c8

// ===== 0x1B70F0 Inside_1B70F0 (was 001b70f0_Inside_1B70F0.cpp) =====
// 0x1B70F0 Inside_1B70F0(pt {x, y}, rect {x, y, w, h}): 1 when pt lies strictly inside rect, else 0 (and 0 for no
// rect).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b70f0 {
PS2X_DECOMP(0x1B70F0, Inside_1B70F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pt = arg(ctx, 0), rect = arg(ctx, 1);
    setReg(ctx, 2, 0);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t axis = 0; axis < 2; ++axis)
    {
        const float p = g.ldf(pt + axis * 4u), lo = g.ldf(rect + axis * 4u);
        ctx->f[2] = p;
        ctx->f[1] = lo;
        if (!FPU_C_OLT_S(lo, p))
        {
            retVoid(ctx);
            return;
        }
        ctx->f[0] = FPU_ADD_S(lo, g.ldf(rect + 8u + axis * 4u));
        if (!FPU_C_OLT_S(p, ctx->f[0]))
        {
            retVoid(ctx);
            return;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_001b70f0

// ===== 0x1B7160 InitBridgeObject_1B7160 (was 001b7160_InitBridgeObject_1B7160.cpp) =====
// 0x1B7160 InitBridgeObject_1B7160(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69CC48, clears
// +0x260 .. +0x2B4 (with +0x27C = 0x69CD58), +0x2C8 and +0x2DC, clears 8 bytes at +0x2B8, +0x2C0, +0x2CC and
// +0x2D4, sets +0x2C8 = 3.0303 (0x4041F07C), reads the value under key 0x69CBC8 into +0x260 (0x197A90) and the ids
// of the texts under 0x69CBD8, 0x69CBE8, 0x69CBF8 and 0x69CC08 (0x197100(text, -1)) into +0x28C .. +0x298, and
// clears the word at 0x3392A0. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001b7160 {
PS2X_DECOMP(0x1B7160, InitBridgeObject_1B7160, ps2x_decomp::Calls)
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
    g.st32(obj + 0x258u, 0x69CC48u);
    for (uint32_t off = 0x260u; off <= 0x2B4u; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x27Cu, 0x69CD58u);
    g.st32(obj + 0x2C8u, 0);
    g.st32(obj + 0x2DCu, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2B8u, 0, 8, 0x69CD58u}); // a3 still holds the +0x27C value
    for (const uint32_t off : {0x2C0u, 0x2CCu, 0x2D4u})
        call(rdram, ctx, runtime, 0x3124F4u, {obj + off, 0, 8});
    g.st32(obj + 0x2C8u, 0x4041F07Cu); // 3.0303f
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69CBC8u, obj + 0x260u});
    const uint32_t text = f.at(0);
    const uint32_t keys[4] = {0x69CBD8u, 0x69CBE8u, 0x69CBF8u, 0x69CC08u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], text, 0x80u});
        if (static_cast<int8_t>(g.ld8(text)) != 0)
            g.st32(obj + 0x28Cu + k * 4u, call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    }
    g.st32(0x3392A0u, 0);
    ret(ctx, obj);
}
} // namespace fn_001b7160

// ===== 0x1B7378 Open_1B7378 (was 001b7378_Open_1B7378.cpp) =====
// 0x1B7378 Open_1B7378(obj): +0x264 = (+0x44)->+0x1C; UpdateFlag14From17E428(obj); every node of the list at +0x270
// is unlinked and deleted. Unless +0x260 is set: when the current sound *0x6B4430 is not *0x701A70 and has data, it
// is stopped (0x1FF460 on a stack pair {sound, 0}); the 8-byte names +0x2B8 and +0x2C0 are cleared. Then +0x2F0,
// +0x2E0, +0x2E4, +0x2E8 = 0 and the flag +0x14 of *0x33830C = 1. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001b7378 {
namespace
{
    // unlinks the head node of list {count, head, tail} (node: +4 next, +8 prev) and deletes it (0x2022E0)
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B7378, Open_1B7378, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40); // the sound pair at +0
    const uint32_t obj = arg(ctx, 0), list = obj + 0x270u;
    g.st32(obj + 0x264u, g.ld32(g.ld32(obj + 0x44u) + 0x1Cu));
    call(rdram, ctx, runtime, 0x1AEF80u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    if (g.ld32(obj + 0x260u) == 0)
    {
        const uint32_t sound = g.ld32(0x6B4430u);
        if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), sound});
        }
        call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2B8u, 0u, 8u});
        call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2C0u, 0u, 8u});
    }
    g.st32(obj + 0x2F0u, 0);
    g.st32(obj + 0x2E0u, 0);
    g.st32(obj + 0x2E4u, 0);
    g.st32(obj + 0x2E8u, 0);
    g.st32(g.ld32(0x33830Cu) + 0x14u, 1);
    ret(ctx, 1);
}
} // namespace fn_001b7378

// ===== 0x1B7490 Close_1B7490 (was 001b7490_Close_1B7490.cpp) =====
// 0x1B7490 Close_1B7490(obj): +0x20 = 0. The sound +0x2B4: 0x1B4C98(it), then its method at vtable(+0x3C) +8/+0xC
// (this adjusted by the halfword at +8) with 3, and +0x2B4 = 0. The raster +0x2DC is destroyed (RwRasterDestroy)
// and cleared. Every node of the list at +0x270 is unlinked and deleted. A stream +0x2B0 is closed (0x190318(
// *0x338B2C, +0x2AC)) and cleared. Unless +0x260 is set, the floats +0x2D4 / +0x2D8 go back to (+0x2A8)->+4 /
// (+0x2A4)->+4. The flag +0x14 of *0x33830C = 0. v0 ends as 0x340000 (an address half the game left there).
#include "ps2x_decomp.h"
namespace fn_001b7490 {
namespace
{
    // unlinks the head node of list {count, head, tail} (node: +4 next, +8 prev) and deletes it (0x2022E0)
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B7490, Close_1B7490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), list = obj + 0x270u;
    g.st32(obj + 0x20u, 0);
    if (const uint32_t sound = g.ld32(obj + 0x2B4u))
    {
        call(rdram, ctx, runtime, 0x1B4C98u, {sound});
        const uint32_t again = g.ld32(obj + 0x2B4u);
        setReg(ctx, 6, again);
        setReg(ctx, 5, 3);
        if (again != 0)
        {
            const uint32_t vt = g.ld32(again + 0x3Cu);
            call(rdram, ctx, runtime, g.ld32(vt + 0xCu),
                 {again + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 8u))), 3u});
        }
        g.st32(obj + 0x2B4u, 0);
    }
    if (const uint32_t raster = g.ld32(obj + 0x2DCu))
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        g.st32(obj + 0x2DCu, 0);
    }
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    if (g.ld32(obj + 0x2B0u) != 0)
    {
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu), g.ld32(obj + 0x2ACu)});
        g.st32(obj + 0x2B0u, 0);
    }
    if (g.ld32(obj + 0x260u) == 0)
    {
        const uint32_t x = g.ld32(obj + 0x2D4u); // copied as bits (lwc1 / swc1)
        std::memcpy(&ctx->f[0], &x, 4);
        g.st32(g.ld32(obj + 0x2A8u) + 4u, x);
        g.st32(g.ld32(obj + 0x2A4u) + 4u, g.ld32(obj + 0x2D8u));
    }
    g.st32(g.ld32(0x33830Cu) + 0x14u, 0);
    ret(ctx, 0x340000u);
}
} // namespace fn_001b7490

// ===== 0x1B75B8 StartStream_1B75B8 (was 001b75b8_StartStream_1B75B8.cpp) =====
// 0x1B75B8 StartStream_1B75B8(obj, stream): +0x2AC = stream, +0x2B0 = Call18D538_1902E0(*0x338B2C, stream).
// With +0x260 set: the parts +0x29C / +0x2A0 = SendTo_1B25F0(+0x44, id +0x28C / +0x290), and the second, then the
// first, get their method at vtable +0xB8/+0xBC (this adjusted by the halfword at +0xB8) with the stream's +0x5C /
// +0x4C. Otherwise: +0x2A4 / +0x2A8 = SendTo_1B25F0(+0x44, id +0x294 / +0x298), their +4 floats are kept at
// +0x2D8 / +0x2D4, +0x268 = the hash of the stream's name +0x5C (0x1F3648(name, 0)), +0x26C = 0, +0x288 =
// GetCurrent702D34(0), and +0x280 = Start2157B8At(that, +0x268, the 16 bytes at 0x6F86A0, f12 = 14.0), +0x284 = 0.
#include "ps2x_decomp.h"
namespace fn_001b75b8 {
PS2X_DECOMP(0x1B75B8, StartStream_1B75B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30); // the 16-byte position copy at +0
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    g.st32(obj + 0x2ACu, stream);
    g.st32(obj + 0x2B0u, call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu)}));
    auto virtualB8 = [&](uint32_t part, uint32_t value) {
        const uint32_t vt = g.ld32(part + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xBCu),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xB8u))), value});
    };
    if (g.ld32(obj + 0x260u) != 0)
    {
        g.st32(obj + 0x29Cu, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x28Cu)}));
        const uint32_t second = call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x290u)});
        g.st32(obj + 0x2A0u, second);
        setReg(ctx, 6, g.ld32(g.ld32(second + 0x258u) + 0xBCu)); // a2: the game jumps through it
        virtualB8(second, g.ld32(g.ld32(obj + 0x2B0u) + 0x5Cu));
        const uint32_t first = g.ld32(obj + 0x29Cu);
        setReg(ctx, 7, first);
        virtualB8(first, g.ld32(g.ld32(obj + 0x2B0u) + 0x4Cu));
        return retVoid(ctx);
    }
    g.st32(obj + 0x2A4u, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x294u)}));
    const uint32_t right = call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x298u)});
    g.st32(obj + 0x2A8u, right);
    g.st32(obj + 0x2D4u, g.ld32(right + 4u)); // floats copied as bits
    g.st32(obj + 0x2D8u, g.ld32(g.ld32(obj + 0x2A4u) + 4u));
    g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(g.ld32(obj + 0x2B0u) + 0x5Cu), 0u}));
    g.st32(obj + 0x26Cu, 0);
    const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0u});
    g.st32(obj + 0x288u, current);
    constexpr uint32_t kPos = 0x6F86A0u;
    const uint32_t pos = frame.at(0);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(pos + i, g.ld8(kPos + i));
    setReg64(ctx, 7, g.ldu64(kPos + 8u)); // a3 / t1: the copy's registers
    setReg(ctx, 9, kPos);
    ctx->f[12] = 14.0f;
    g.st32(obj + 0x280u, call(rdram, ctx, runtime, 0x217510u, {current, g.ld32(obj + 0x268u), pos}));
    g.st32(obj + 0x284u, 0);
    retVoid(ctx);
}
} // namespace fn_001b75b8

// ===== 0x1B76F8 HandleButton_1B76F8 (was 001b76f8_HandleButton_1B76F8.cpp) =====
// 0x1B76F8 HandleButton_1B76F8(obj, button, f12): a menu page's button handler with a back history. Unless it is
// locked (+0x260) or the button is another one, it handles:
//  - confirm (0, or 5 as an alternative): first a mode +0x2F0 not 4 is set to 4. Otherwise with a next page +0x26C
//    the current page +0x268 is pushed on the history list +0x270 {count, head, tail} (a new 12-byte node {page,
//    next, prev} at the tail), the next page becomes current, the scroll +0x284 goes up by 10, +0x2BC = 1, +0x2C4 = 0,
//    the sound *0x6B4398 plays and the repeat time *0x3392A0 is cleared. With no next page, button 0 goes to the
//    action (below) when +0x264 is set, else to the base handler 0x1AE9B0 as button 3; 5 is refused (below).
//  - back (4): with history, the last pushed page (the tail's) becomes current (the current one becomes the next),
//    the scroll goes down by 10, the first node holding that page is unlinked and freed, +0x2C0 = 0, +0x2B8 = 1, the
//    sound *0x6B4390 plays and the repeat time is cleared. With no history it is refused.
//  - refused: the sound *0x6B43C0 plays (the repeat time *0x3392A0 set to now 0x1D8728()) at most every 10 ticks.
// Any other button (or all when locked) that is one of the action buttons 0x1B3888() / 0x1B3898() runs the action when
// +0x264 is set: 0x1AFB78(*0x339168, 1, 1) and the sound *0x6B43B8. Everything else goes to the base handler.
// Sounds play only when not the null sound *0x701A70 and with data (0x1FF460 on a stack pair {sound, 0}).
#include "ps2x_decomp.h"
namespace fn_001b76f8 {
PS2X_DECOMP(0x1B76F8, HandleButton_1B76F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80); // the sound pair at +0, the popped page at +0x10, f20 saved at +0x70
    constexpr uint32_t kRepeatTime = 0x3392A0u, kNullSound = 0x701A70u;
    const uint32_t obj = arg(ctx, 0), button = arg(ctx, 1);
    const uint32_t history = obj + 0x270u; // {count, head, tail}; nodes {page, next +4, prev +8}
    const float savedF20 = ctx->f[20];
    ctx->f[20] = ctx->f[12];
    auto done = [&] { ctx->f[20] = savedF20; retVoid(ctx); };
    auto baseHandler = [&](uint32_t asButton) {
        ctx->f[12] = ctx->f[20];
        call(rdram, ctx, runtime, 0x1AE9B0u, {obj, asButton});
        done();
    };
    // plays a sound unless it is the null one or empty; v0 as the game leaves it
    auto playSound = [&](uint32_t sound, uint32_t v0IfNull) {
        if (sound == g.ld32(kNullSound))
            return setReg(ctx, 2, v0IfNull);
        if (g.ld32(sound) == 0)
            return setReg(ctx, 2, 0);
        g.st32(frame.at(0), sound);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    };
    auto runAction = [&] {
        call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
        playSound(g.ld32(0x6B43B8u), g.ld32(kNullSound));
        done();
    };
    auto refuse = [&] {
        const int32_t now = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1D8728u));
        if (static_cast<int32_t>(g.ld32(kRepeatTime)) + 10 < now)
        {
            setReg(ctx, 5, g.ld32(0x6B43C0u)); // a1: the game loads the sound there
            playSound(g.ld32(0x6B43C0u), 0x6B0000u);
            g.st32(kRepeatTime, static_cast<uint32_t>(now));
        }
        else
            setReg(ctx, 2, 0);
        done();
    };

    if (g.ld32(obj + 0x260u) == 0 && (button == 0 || button == 5))
    {
        if (g.ld32(obj + 0x2F0u) != 4)
        {
            g.st32(obj + 0x2F0u, 4);
            setReg(ctx, 2, 4);
            return done();
        }
        if (g.ld32(obj + 0x26Cu) != 0)
        {
            const uint32_t page = g.ld32(obj + 0x268u);
            const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu}); // operator new
            g.st32(node, page);
            const uint32_t tail = g.ld32(history + 8u);
            g.st32(node + 4u, 0);
            g.st32(node + 8u, tail);
            if (const uint32_t last = g.ld32(history + 8u))
                g.st32(last + 4u, node);
            if (g.ld32(history + 4u) == 0)
                g.st32(history + 4u, node);
            g.st32(history + 8u, node);
            g.st32(obj + 0x2BCu, 1);
            const uint32_t count = g.ld32(history), scroll = g.ld32(obj + 0x284u), next = g.ld32(obj + 0x26Cu);
            g.st32(history, count + 1);
            g.st32(obj + 0x268u, next);
            g.st32(obj + 0x284u, scroll + 10);
            g.st32(obj + 0x2C4u, 0);
            setReg(ctx, 5, 0x700000u); // a1 / a2: address halves the game left there (the sound sees them)
            setReg(ctx, 6, 0x6B0000u);
            playSound(g.ld32(0x6B4398u), 0);
            g.st32(kRepeatTime, 0);
            setReg(ctx, 2, 0x340000u); // the game's v0: the address half of the repeat time
            return done();
        }
        if (button != 0)
            return refuse();
        if (g.ld32(obj + 0x264u) != 0)
            return runAction();
        return baseHandler(3);
    }
    if (g.ld32(obj + 0x260u) == 0 && button == 4)
    {
        if (g.ld32(history) == 0)
            return refuse();
        const uint32_t tail = g.ld32(history + 8u), page = g.ld32(tail);
        g.st32(frame.at(0x10u), page);
        setReg(ctx, 5, page); // a1 (the delete and the sound see it)
        if (page == 0)
        {
            setReg(ctx, 2, tail); // v0 as the game leaves it
            return done();
        }
        const uint32_t scroll = g.ld32(obj + 0x284u), current = g.ld32(obj + 0x268u);
        g.st32(obj + 0x268u, page);
        g.st32(obj + 0x26Cu, current);
        g.st32(obj + 0x284u, scroll - 10);
        uint32_t node = g.ld32(history + 4u);
        while (node != 0 && g.ld32(node) != page)
            node = g.ld32(node + 4u);
        if (node != 0)
        {
            const uint32_t prev = g.ld32(node + 8u);
            if (prev == 0)
                g.st32(history + 4u, g.ld32(node + 4u));
            else
                g.st32(prev + 4u, g.ld32(node + 4u));
            const uint32_t next = g.ld32(node + 4u);
            if (next == 0)
                g.st32(history + 8u, g.ld32(node + 8u));
            else
                g.st32(next + 8u, g.ld32(node + 8u));
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // operator delete
            g.st32(history, g.ld32(history) - 1);
        }
        g.st32(obj + 0x2C0u, 0);
        g.st32(obj + 0x2B8u, 1);
        playSound(g.ld32(0x6B4390u), g.ld32(kNullSound));
        g.st32(kRepeatTime, 0);
        return done();
    }
    // the other buttons
    if (button == call(rdram, ctx, runtime, 0x1B3888u) || button == call(rdram, ctx, runtime, 0x1B3898u))
    {
        if (g.ld32(obj + 0x264u) != 0)
            return runAction();
    }
    baseHandler(button);
}
} // namespace fn_001b76f8

// ===== 0x1B7A48 Draw_1B7A48 (was 001b7a48_Draw_1B7A48.cpp) =====
// 0x1B7A48 Draw_1B7A48(obj, view) (a virtual method of the menu page of 0x1B76F8): after the base 0x1AF040, a screen
// fade +0x2DC (when set) is drawn as a full-screen 512x512 quad, grey at 255 * +0x2E0 with alpha 255 (texture hook
// *0x730FE8(1, +0x2DC), the quad built by 0x1B38A8 with u/v scale 1 / view+0x80 and depth *0x730FE0, drawn by
// 0x1B3FE0). Unless locked (+0x260), the title +0x268 (texture +0x288) is drawn by 0x2173B0 in the rect *0x6F86A0
// (pushed down by (10 - (+0x280 - +0x284)) * 14 * 0x216F08() * 0.5 while +0x280 and that are under 10), size 14, white
// with alpha 255 * +0x2E8; the result goes to +0x26C. The arrow parts +0x2A4 (shown while the title is) and +0x2A8
// (shown while there is history +0x270) get shown (method +0xFC with 1) and coloured (method +0xD4) with the colour
// *0x69CD70 at the title's alpha, or hidden (0, two counters zeroed and their offset reset from +0x2D8 / +0x2D4).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b7a48 {
PS2X_DECOMP(0x1B7A48, Draw_1B7A48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1A0); // 1B38A8's stack args at +0 / +8, rect / colour at +0x10, quad / colour at +0x20,
                                   // the part colour at +0x30, f20 saved at +0x190
    constexpr uint32_t kHooks = 0x730FD8u;
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1);
    const float savedF20 = ctx->f[20];
    call(rdram, ctx, runtime, 0x1AF040u, {obj});

    if (const uint32_t fade = g.ld32(obj + 0x2DCu))
    {
        call(rdram, ctx, runtime, g.ld32(kHooks + 0x10u), {1u, fade}); // set texture
        const uint32_t colour = frame.at(0x10u), quad = frame.at(0x20u);
        const uint8_t grey = static_cast<uint8_t>(cvtws(mul_s(g.ldf(obj + 0x2E0u), 255.0f)));
        call(rdram, ctx, runtime, 0x3124F4u, {colour, 0u, 4u}); // memset
        ctx->f[12] = 0.0f;
        ctx->f[13] = 0.0f;
        ctx->f[14] = 512.0f;
        ctx->f[15] = 512.0f;
        ctx->f[16] = g.ldf(kHooks + 8u);
        ctx->f[17] = div_s(1.0f, g.ldf(view + 0x80u));
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.st8(colour + 2u, grey);
        g.st8(colour + 3u, 0xFF);
        g.st8(colour + 0u, grey);
        g.st8(colour + 1u, grey);
        g.stf(frame.at(0), 1.0f);
        g.stf(frame.at(8), 1.0f);
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0u});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4u});
    }
    if (const uint32_t locked = g.ld32(obj + 0x260u))
    {
        setReg(ctx, 2, locked);
        return retVoid(ctx);
    }

    const uint32_t rect = frame.at(0x10u), colour = frame.at(0x20u), partColour = frame.at(0x30u);
    constexpr uint32_t kRect = 0x6F86A0u;
    g.st64(rect, g.ld64(kRect));
    g.st64(rect + 8u, g.ld64(kRect + 8u));
    const int32_t shown = static_cast<int32_t>(g.ld32(obj + 0x280u));
    if (shown < 10)
    {
        const int32_t since = shown - static_cast<int32_t>(g.ld32(obj + 0x284u));
        if (since < 10)
        {
            // registers the game has here (0x216F08 sees them)
            setReg(ctx, 4, static_cast<uint32_t>(since));
            setReg64(ctx, 5, g.ld64(kRect + 8u));
            setReg(ctx, 7, kRect);
            ctx->f[20] = cvtsw(10 - since);
            call(rdram, ctx, runtime, 0x216F08u);
            ctx->f[20] = mul_s(mul_s(mul_s(ctx->f[20], 14.0f), ctx->f[0]), 0.5f);
            g.stf(rect + 4u, add_s(g.ldf(rect + 4u), ctx->f[20]));
        }
    }
    call(rdram, ctx, runtime, 0x3124F4u, {partColour, 0u, 4u}); // memset
    const float alphaF = mul_s(g.ldf(obj + 0x2E8u), 255.0f);
    g.st8(partColour + 2u, 0xFF);
    g.st8(partColour + 0u, 0xFF);
    g.st8(partColour + 1u, 0xFF);
    ctx->f[12] = 14.0f;
    g.st8(partColour + 3u, static_cast<uint8_t>(cvtws(alphaF)));
    g.st32(colour, g.ld32(partColour));
    const uint32_t title = call(rdram, ctx, runtime, 0x2173B0u,
                                {g.ld32(obj + 0x288u), g.ld32(obj + 0x268u), rect, colour, 0u});
    constexpr uint32_t kArrowColour = 0x69CD70u;
    g.st32(partColour, g.ld32(kArrowColour));
    g.st32(obj + 0x26Cu, title);
    g.st8(partColour + 3u, g.ld8(colour + 3u));
    setReg(ctx, 7, kArrowColour); // a3 as the game leaves it (the part methods see it)

    // a part's virtual method (this adjusted by the short before it), with a1 and a2 = the part
    auto partCall = [&](uint32_t part, uint32_t slot, uint32_t a1) {
        const uint32_t vt = g.ld32(part + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + slot + 4u),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + slot))), a1, part});
    };
    auto showOrHide = [&](uint32_t slot, bool on, uint32_t counterA, uint32_t counterB, uint32_t offsetFrom) {
        if (on)
        {
            partCall(g.ld32(obj + slot), 0xF8u, 1);           // show
            partCall(g.ld32(obj + slot), 0xD0u, partColour);  // colour
            return;
        }
        partCall(g.ld32(obj + slot), 0xF8u, 0); // hide
        const uint32_t part = g.ld32(obj + slot);
        ctx->f[0] = g.ldf(obj + offsetFrom);
        g.st32(obj + counterA, 0);
        g.st32(obj + counterB, 0);
        g.stf(part + 4u, ctx->f[0]);
        setReg(ctx, 2, part);
    };
    showOrHide(0x2A4u, title != 0, 0x2BCu, 0x2C4u, 0x2D8u);
    showOrHide(0x2A8u, g.ld32(obj + 0x270u) != 0, 0x2B8u, 0x2C0u, 0x2D4u);
    ctx->f[20] = savedF20;
    retVoid(ctx);
}
} // namespace fn_001b7a48

// ===== 0x1B7D70 Update_1B7D70 (was 001b7d70_Update_1B7D70.cpp) =====
// 0x1B7D70 Update_1B7D70(obj, view) (a virtual method of the menu page of 0x1B76F8): after the base 0x1AEFE0, the
// page's opening runs by the stage +0x2F0 with the frame time dt (the timer 0x1D8030()+8):
//  0: with a source +0x2B0 and nothing made yet (+0x2DC, +0x2B4), the picture named "<source+0x60 name>N4.jpg" ("W"
//     instead of "4" when *(*0x33830C + 0x198) is set) is loaded into +0x2DC (0x1B4390); without one a 64-byte item
//     is made (0x2023C0(0x40, 2), 0x1B4BD0) into +0x2B4 and started (0x1B4548(item, 1), f12 = 38 when locked +0x260,
//     else 45). Then stage 1.
//  1: the fade +0x2E0 and the alpha +0x2E4 rise by dt * *0x3392A4 (to 1); the fade reaching 1 starts stage 2
//     (+0x2EC = 0).
//  2: the wait +0x2EC rises by dt * *0x3392AC; at 1, stage 3.
//  3: the title alpha +0x2E8 rises by dt * *0x3392A8 (to 1) while the fade falls by as much (to 0.2); the alpha
//     rises as in stage 1.
//  4: all at the end (alpha 1, fade 0.2, title alpha 1).
// Then when locked, the item +0x2B4 (if any) is updated by 0x1B4DA8 (f12 = view+4); else the two arrows slide
// (0x1B4078 at 0.33 from +0x2C8 toward +0x2D4 - 10 / +0x2D8 + 10, positions +0x2CC / +0x2D0 copied to the parts
// +0x2A8 / +0x2A4) while their flags +0x2B8 / +0x2BC are set, the flags keeping whether they are still moving.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b7d70 {
PS2X_DECOMP(0x1B7D70, Update_1B7D70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x130); // the picture name at +0
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1);
    constexpr uint32_t kFadeSpeed = 0x3392A4u, kTitleSpeed = 0x3392A8u, kWaitSpeed = 0x3392ACu;
    call(rdram, ctx, runtime, 0x1AEFE0u, {obj, view});
    const uint32_t timer = call(rdram, ctx, runtime, 0x1D8030u);
    setReg(ctx, 5, timer); // a1 (what the game leaves there)
    auto dtTimes = [&](uint32_t speed) { return mul_s(g.ldf(timer + 8u), g.ldf(speed)); };

    switch (g.ld32(obj + 0x2F0u))
    {
    case 0:
    {
        const uint32_t source = g.ld32(obj + 0x2B0u);
        setReg(ctx, 6, source); // a2: the game keeps the source, then its name, there (callees see it)
        if (source != 0 && g.ld32(obj + 0x2DCu) == 0 && g.ld32(obj + 0x2B4u) == 0)
        {
            const uint32_t name = g.ld32(source + 0x60u);
            setReg(ctx, 6, name);
            if (name != 0)
            {
                const uint32_t wide = g.ld32(g.ld32(0x33830Cu) + 0x198u);
                call(rdram, ctx, runtime, 0x313F10u, // sprintf(buf, "%s%c%c.jpg", name, 'N', wide ? 'W' : '4')
                     {frame.at(0), 0x69CC18u, name, 0x4Eu, wide == 0 ? 0x34u : 0x57u, 0x34u});
                g.st32(obj + 0x2DCu, call(rdram, ctx, runtime, 0x1B4390u, {frame.at(0), 0u}));
            }
            if (g.ld32(obj + 0x2DCu) == 0)
            {
                const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2u});
                const uint32_t item = call(rdram, ctx, runtime, 0x1B4BD0u, {mem});
                g.st32(obj + 0x2B4u, item);
                const uint32_t locked = g.ld32(obj + 0x260u);
                setReg(ctx, 6, locked); // a2 (the game loads the lock there)
                ctx->f[12] = locked != 0 ? 38.0f : 45.0f;
                call(rdram, ctx, runtime, 0x1B4548u, {item, 1u});
            }
        }
        g.st32(obj + 0x2F0u, 1);
        break;
    }
    case 1:
    {
        const float fade = add_s(g.ldf(obj + 0x2E0u), dtTimes(kFadeSpeed));
        g.stf(obj + 0x2E0u, fade);
        g.stf(obj + 0x2E4u, add_s(g.ldf(obj + 0x2E4u), dtTimes(kFadeSpeed)));
        if (le_s(1.0f, fade))
        {
            g.stf(obj + 0x2E0u, 1.0f);
            g.st32(obj + 0x2F0u, 2);
            g.st32(obj + 0x2ECu, 0);
        }
        ctx->f[0] = g.ldf(obj + 0x2E4u);
        if (le_s(1.0f, ctx->f[0]))
            g.stf(obj + 0x2E4u, 1.0f);
        break;
    }
    case 2:
    {
        ctx->f[0] = add_s(g.ldf(obj + 0x2ECu), dtTimes(kWaitSpeed));
        g.stf(obj + 0x2ECu, ctx->f[0]);
        if (le_s(1.0f, ctx->f[0]))
            g.st32(obj + 0x2F0u, 3);
        break;
    }
    case 3:
    {
        const float title = add_s(g.ldf(obj + 0x2E8u), dtTimes(kTitleSpeed));
        g.stf(obj + 0x2E8u, title);
        g.stf(obj + 0x2E0u, sub_s(g.ldf(obj + 0x2E0u), dtTimes(kTitleSpeed)));
        if (le_s(1.0f, title))
            g.stf(obj + 0x2E8u, 1.0f);
        if (lt_s(g.ldf(obj + 0x2E0u), 0.2f))
            g.stf(obj + 0x2E0u, 0.2f);
        ctx->f[0] = add_s(g.ldf(obj + 0x2E4u), dtTimes(kFadeSpeed));
        g.stf(obj + 0x2E4u, ctx->f[0]);
        if (le_s(1.0f, ctx->f[0]))
            g.stf(obj + 0x2E4u, 1.0f);
        break;
    }
    case 4:
        g.stf(obj + 0x2E4u, 1.0f);
        g.stf(obj + 0x2E0u, 0.2f);
        g.stf(obj + 0x2E8u, 1.0f);
        ctx->f[0] = 0.2f;
        break;
    default:
        break;
    }

    if (const uint32_t locked = g.ld32(obj + 0x260u))
    {
        setReg(ctx, 2, locked);
        if (const uint32_t item = g.ld32(obj + 0x2B4u))
        {
            ctx->f[12] = g.ldf(view + 4u);
            call(rdram, ctx, runtime, 0x1B4DA8u, {item});
        }
        return retVoid(ctx);
    }
    // an arrow slides from +0x2C8 toward its target; the flag keeps whether it is still moving
    auto slide = [&](uint32_t flag, uint32_t state, uint32_t position, uint32_t target, float by, uint32_t part) {
        const float to = g.ldf(obj + target);
        ctx->f[12] = g.ldf(view + 4u);
        ctx->f[13] = 0.33f;
        ctx->f[14] = g.ldf(obj + 0x2C8u);
        ctx->f[15] = by < 0 ? sub_s(to, 10.0f) : add_s(to, 10.0f);
        ctx->f[16] = to;
        const uint32_t moving = call(rdram, ctx, runtime, 0x1B4078u, {obj + state, obj + position});
        setReg(ctx, 2, moving != 0 ? 1u : 0u);
        ctx->f[0] = g.ldf(obj + position);
        const uint32_t p = g.ld32(obj + part);
        g.st32(obj + flag, moving != 0 ? 1u : 0u);
        g.stf(p + 4u, ctx->f[0]);
    };
    if (g.ld32(obj + 0x2B8u) != 0)
        slide(0x2B8u, 0x2C0u, 0x2CCu, 0x2D4u, -10.0f, 0x2A8u);
    const uint32_t second = g.ld32(obj + 0x2BCu);
    setReg(ctx, 2, second);
    if (second != 0)
        slide(0x2BCu, 0x2C4u, 0x2D0u, 0x2D8u, 10.0f, 0x2A4u);
    retVoid(ctx);
}
} // namespace fn_001b7d70

// ===== 0x1B80C0 ResetViewRect_1B80C0 (was 001b80c0_ResetViewRect_1B80C0.cpp) =====
// 0x1B80C0 ResetViewRect_1B80C0(enable, key): only for key 0xFFFF and a non-zero enable (else returns 0xFFFF): sets
// the 16-byte view rectangle at 0x6F86A0 to (80, 96, 352, 0x216F08() * 140), built on the stack after a 0x3124F4
// clear. Returns the first 8 bytes of it (as the ldl/ldr copy leaves v0). The function list runs this entry on
// into the next functions (called through tables); only this first function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001b80c0 {
PS2X_DECOMP(0x1B80C0, ResetViewRect_1B80C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enable = arg(ctx, 0), key = arg(ctx, 1);
    Frame f(ctx, 0x30);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    if (key != 0xFFFFu || enable == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    const uint32_t rect = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {rect, 0, 0x10u});
    g.stf(rect + 4u, 96.0f);
    g.stf(rect, 80.0f);
    g.stf(rect + 8u, 352.0f);
    call(rdram, ctx, runtime, 0x216F08u, {});
    const float height = FPU_MUL_S(ctx->f[0], 140.0f);
    ctx->f[0] = height;
    g.stf(rect + 0xCu, height);
    const uint64_t lo = g.ld64(rect), hi = g.ld64(rect + 8u);
    g.st64(0x6F86A0u, lo);
    g.st64(0x6F86A8u, hi);
    setReg64(ctx, 2, lo);
    retVoid(ctx);
}
} // namespace fn_001b80c0

// ===== 0x1B8168 DestroyList_1B8168 (was 001b8168_DestroyList_1B8168.cpp) =====
// 0x1B8168 DestroyList_1B8168(list, free): list {count, head, tail, vtable}: vtable 0x69CD58 at +0xC; every node
// (+4 next, +8 prev) is unlinked from the head and deleted (0x2022E0); with bit 0 of free the list itself is
// deleted. Returns 0, or what the delete returns. (The funcs2 entry 0x1B8160 starts with the previous function's
// last two instructions.)
#include "ps2x_decomp.h"
namespace fn_001b8168 {
namespace
{
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B8168, DestroyList_1B8168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t list = arg(ctx, 0), free = arg(ctx, 1);
    g.st32(list + 0xCu, 0x69CD58u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    if ((free & 1u) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
} // namespace fn_001b8168

// ===== 0x1B8218 Destroy_1B8218 (was 001b8218_Destroy_1B8218.cpp) =====
// 0x1B8218 Destroy_1B8218(obj, free): vtable 0x69CC48 at +0x258; the list at +0x270 {count, head, tail, vtable}
// gets its vtable 0x69CD58 and every node (+4 next, +8 prev) is unlinked from the head and deleted (0x2022E0)
// (the list's destructor, inlined); then the base destructor Destroy_1AEEA0(obj, free).
#include "ps2x_decomp.h"
namespace fn_001b8218 {
namespace
{
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B8218, Destroy_1B8218, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t objReg = reg64(ctx, 4), freeReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), list = obj + 0x270u;
    g.st32(obj + 0x258u, 0x69CC48u);
    g.st32(list + 0xCu, 0x69CD58u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, freeReg);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
} // namespace fn_001b8218

// ===== 0x1B82D8 DrawModel_1B82D8 (was 001b82d8_DrawModel_1B82D8.cpp) =====
// 0x1B82D8 DrawModel_1B82D8(self): when self has a model (+0x2B4), DrawModelView_1B4718(model, +0x2B0, 1, 1.0,
// +0x2E4).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b82d8 {
PS2X_DECOMP(0x1B82D8, DrawModel_1B82D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t model = g.ld32(self + 0x2B4u);
    setReg(ctx, 4, model);
    setReg(ctx, 6, 1u);
    if (model != 0)
    {
        ctx->f[13] = g.ldf(self + 0x2E4u);
        ctx->f[12] = fbits(0x3F800000u); // 1.0
        setReg(ctx, 5, g.ld32(self + 0x2B0u));
        call(rdram, ctx, runtime, 0x1B4718u, {}); // DrawModelView_1B4718(model, +0x2B0, 1, 1.0, +0x2E4)
    }
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001b82d8

// ===== 0x1B8310 StaticInitCall_1B8310 (was 001b8310_StaticInitCall_1B8310.cpp) =====
// 0x1B8310 StaticInitCall_1B8310(): the module's static constructors: 0x1B80C0(1, 0xFFFF)
#include "ps2x_decomp.h"
namespace fn_001b8310 {
PS2X_DECOMP(0x1B8310, StaticInitCall_1B8310, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B80C0, {1u, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001b8310

// ===== 0x1B8330 InitTypeObject_1B8330 (was 001b8330_InitTypeObject_1B8330.cpp) =====
// 0x1B8330 InitTypeObject_1B8330(obj, cfg): runs the shared setup 0x1AE5A0(obj, cfg), sets the table +0x258 =
// 0x69CE68, +0x2A0 = 1, +0x324 = 0x69CD58, +0x2C0 = 3.0303 and clears +0x260 .. +0x2AC, +0x314 .. +0x330, the
// 0x50 bytes at +0x2C4 and the 0x10 bytes at +0x2B0. It then reads six names from the config (keys at
// 0x69CD98 .. 0x69CDE8, 0x197CB0) and looks each one up (0x197100(name, -1)) into +0x274 .. +0x288, reads a
// number (0x197A90, key 0x69CDF8) into +0x2A0 and a list (0x197F00, key 0x69CE08) into +0x260, and looks up the two
// names under 0x69CE10 / 0x69CE20 (0x206D58(name, 0)) into +0x2A8 / +0x2AC. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001b8330 {
PS2X_DECOMP(0x1B8330, InitTypeObject_1B8330, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x140);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x130u), q[0]);
        g.st64(f.at(0x138u), q[1]);
        g.st64(f.at(0x120u), q[2]);
        g.st64(f.at(0x128u), q[3]);
        g.st64(f.at(0x110u), q[4]);
        g.st64(f.at(0x118u), q[5]);
        g.st64(f.at(0x100u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    g.st32(obj + 0x258u, 0x69CE68u);
    g.st32(obj + 0x2C0u, 0);
    g.st32(obj + 0x2A0u, 1);
    for (uint32_t off = 0x260u; off < 0x2A0u; off += 4)
        g.st32(obj + off, 0);
    for (const uint32_t off : {0x2A4u, 0x2A8u, 0x2ACu, 0x314u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x324u, 0x69CD58u);
    for (const uint32_t off : {0x318u, 0x320u, 0x31Cu, 0x328u, 0x32Cu, 0x330u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x2C0u, 0x4041F07Cu); // 3.0303f
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2C4u, 0, 0x50u, 0x69CD58u}); // a3 still holds the +0x324 value
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2B0u, 0, 0x10u});
    const uint32_t text = f.at(0);
    for (uint32_t k = 0; k < 6; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69CD98u + k * 0x10u, text, 0x80u});
        if (static_cast<int8_t>(g.ld8(text)) != 0)
            g.st32(obj + 0x274u + k * 4u, call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    }
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69CDF8u, obj + 0x2A0u});
    call(rdram, ctx, runtime, 0x197F00u, {cfg, 0x69CE08u, obj + 0x260u});
    const uint32_t model = f.at(0x80u);
    const uint32_t modelKeys[2] = {0x69CE10u, 0x69CE20u};
    for (uint32_t k = 0; k < 2; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {model, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, modelKeys[k], model, 0x80u});
        if (static_cast<int8_t>(g.ld8(model)) != 0)
            g.st32(obj + 0x2A8u + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {model, 0}));
    }
    ret(ctx, obj);
}
} // namespace fn_001b8330

// ===== 0x1B8658 ResetDial_1B8658 (was 001b8658_ResetDial_1B8658.cpp) =====
// 0x1B8658 ResetDial_1B8658(obj): 0x1AEF80(obj), clears +0x2C4 (0x50 bytes, 0x3124F4), +0x330 = 0x216EA0(0); frees
// every node of the list +0x318 (count +0, head +4, tail +8; nodes +4 next, +8 previous) with 0x2022E0; looks up
// its six parts 0x1B25F0(+0x44, name) for the names +0x274..+0x288 into +0x28C/+0x290/+0x294/+0x298/+0x270/
// +0x29C; copies four of their positions to +0x2D0/+0x2E4/+0x2F8/+0x30C; +0x264 = 1; when +0x2A0 is set runs its
// methods +0x110/+0x114, +0x118/+0x11C and +0x120/+0x124.
#include "ps2x_decomp.h"
namespace fn_001b8658 {
PS2X_DECOMP(0x1B8658, ResetDial_1B8658, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t list = obj + 0x318u;
    call(rdram, ctx, runtime, 0x1AEF80u, {obj});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2C4u, 0, 0x50u});
    g.st32(obj + 0x330u, call(rdram, ctx, runtime, 0x216EA0u, {0}));
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t next = g.ld32(node + 4u), prev = g.ld32(node + 8u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
        if (next2 == 0)
            g.st32(list + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
    static const uint16_t kNames[6] = {0x274, 0x278, 0x27C, 0x280, 0x284, 0x288};
    static const uint16_t kParts[6] = {0x28C, 0x290, 0x294, 0x298, 0x270, 0x29C};
    for (uint32_t k = 0; k < 6; ++k)
        g.st32(obj + kParts[k], call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + kNames[k])}));
    const uint32_t p0 = g.ld32(obj + 0x28Cu), p1 = g.ld32(obj + 0x290u);
    g.stf(obj + 0x2D0u, g.ldf(p0 + 4u));
    const uint32_t p2 = g.ld32(obj + 0x294u), p3 = g.ld32(obj + 0x298u);
    g.stf(obj + 0x2E4u, g.ldf(p1 + 4u));
    const uint32_t enabled = g.ld32(obj + 0x2A0u);
    g.stf(obj + 0x2F8u, g.ldf(p2));
    ctx->f[0] = g.ldf(p2);
    ctx->f[1] = g.ldf(p3);
    g.st32(obj + 0x264u, 1);
    g.stf(obj + 0x30Cu, ctx->f[1]);
    setReg(ctx, 3, p1);
    if (enabled == 0)
    {
        ret(ctx, p3);
        return;
    }
    setReg(ctx, 5, enabled);
    setReg(ctx, 6, 1);
    static const uint16_t kMethods[3] = {0x110, 0x118, 0x120};
    for (uint16_t m : kMethods)
    {
        const uint32_t vt = g.ld32(obj + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + m + 4u), {obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + m)))});
    }
    retVoid(ctx);
}
} // namespace fn_001b8658

// ===== 0x1B87E0 ResetBody_1B87E0 (was 001b87e0_ResetBody_1B87E0.cpp) =====
// 0x1B87E0 ResetBody_1B87E0(obj): clears +0x314, passes the four floats +0 .. +0xC (copied through the stack) to
// 0x1B3680(&a, &b, &c, &d), asks the object's virtual +0x108 (table +0x258, this offset +0x108, function +0x10C) for
// a value f0 and creates +0x328 = 0x217510(+0x330, +0x26C, those four, f12 = f0) (+0x32C = 0). Then unlinks and
// frees (0x2022E0) every node of the list at +0x318. Returns 0. The function list runs this entry on into the next
// functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001b87e0 {
PS2X_DECOMP(0x1B87E0, ResetBody_1B87E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    g.st32(obj + 0x314u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x10u), 0, 0x10u});
    for (uint32_t k = 0; k < 4; ++k)
        g.st32(f.at(0x10u + k * 4u), g.ld32(obj + k * 4u));
    g.st64(f.at(0), g.ld64(f.at(0x10u)));
    g.st64(f.at(8u), g.ld64(f.at(0x18u)));
    call(rdram, ctx, runtime, 0x1B3680u, {f.at(0), f.at(4u), f.at(8u), f.at(0xCu)});
    const uint32_t table = g.ld32(obj + 0x258u);
    const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x108u))));
    call(rdram, ctx, runtime, g.ld32(table + 0x10Cu), {self});
    ctx->f[12] = ctx->f[0];
    g.st32(obj + 0x328u, call(rdram, ctx, runtime, 0x217510u, {g.ld32(obj + 0x330u), g.ld32(obj + 0x26Cu), f.at(0)}));
    g.st32(obj + 0x32Cu, 0);
    const uint32_t list = obj + 0x318u;
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
        if (next2 == 0)
            g.st32(list + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
    ret(ctx, 0);
}
} // namespace fn_001b87e0

// ===== 0x1B8908 Draw_1B8908 (was 001b8908_Draw_1B8908.cpp) =====
// 0x1B8908 Draw_1B8908(obj) (a virtual method; nothing calls it by jal): after the base 0x1AF040, the rect obj+0..+0xC
// is copied to the stack (through a zeroed second copy) and scaled to the screen by 0x1B3680. While the flag +0x268
// is set and the count +0x328 is under 11 with fewer than 11 since the mark +0x32C, the rect's y is pushed down by
// (11 - that) * value(+0x258 method +0x10C) * 0x216F08() * 0.5. Then the picture +0x26C (texture +0x330) is drawn
// through 0x2173B0 with f12 = that method's value again, the table 0x69CFB8 and the flag (+0x268 != 0); the result
// goes to +0x314. Four child parts then get shown (method +0xFC with 1) or hidden (0, and their two counters zeroed
// and one float reset): +0x290 by that result, +0x28C by +0x318, +0x294 shown unless +0x264 is 1, +0x298 shown unless
// +0x264 equals +0x260.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b8908 {
PS2X_DECOMP(0x1B8908, Draw_1B8908, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50); // the rect at +0, its zeroed copy at +0x10, f21 / f20 saved at +0x48 / +0x40
    const uint32_t obj = arg(ctx, 0);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    call(rdram, ctx, runtime, 0x1AF040u, {obj});

    const uint32_t rect = frame.at(0), copy = frame.at(0x10u);
    call(rdram, ctx, runtime, 0x3124F4u, {copy, 0u, 0x10u}); // memset
    for (uint32_t i = 0; i < 0x10u; i += 4)
        g.st32(copy + i, g.ld32(obj + i));
    g.st64(rect, g.ld64(copy));
    g.st64(rect + 8u, g.ld64(copy + 8u));
    call(rdram, ctx, runtime, 0x1B3680u, {rect, rect + 4u, rect + 8u, rect + 0xCu});

    // the object's own virtual method +0x10C (this adjusted by the short at +0x108), given a1 = the table
    auto ownValue = [&](bool setA1) {
        const uint32_t vt = g.ld32(obj + 0x258u);
        const uint32_t self = obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x108u)));
        if (setA1)
            call(rdram, ctx, runtime, g.ld32(vt + 0x10Cu), {self, vt});
        else
            call(rdram, ctx, runtime, g.ld32(vt + 0x10Cu), {self});
        return ctx->f[0];
    };
    if (g.ld32(obj + 0x268u) != 0)
    {
        const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x328u));
        if (count < 11)
        {
            const int32_t since = count - static_cast<int32_t>(g.ld32(obj + 0x32Cu));
            if (since < 11)
            {
                ctx->f[20] = cvtsw(11 - since);
                ctx->f[21] = ownValue(true);
                call(rdram, ctx, runtime, 0x216F08u);
                ctx->f[20] = mul_s(mul_s(mul_s(ctx->f[20], ctx->f[21]), ctx->f[0]), 0.5f);
                g.stf(rect + 4u, add_s(g.ldf(rect + 4u), ctx->f[20]));
            }
        }
    }
    ctx->f[12] = ownValue(false);
    const uint32_t shown = call(rdram, ctx, runtime, 0x2173B0u,
                                {g.ld32(obj + 0x330u), g.ld32(obj + 0x26Cu), rect, 0x69CFB8u, g.ld32(obj + 0x268u) != 0 ? 1u : 0u});
    g.st32(obj + 0x314u, shown);

    // a child part's virtual method +0xFC (this adjusted by the short at +0xF8), (show, a2 = the part)
    auto setShown = [&](uint32_t slot, uint32_t on) {
        const uint32_t part = g.ld32(obj + slot), vt = g.ld32(part + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))), on, part});
    };
    // hide: and zero the part's two counters, then reset one of its floats from obj
    auto hide = [&](uint32_t slot, uint32_t counters, uint32_t from, uint32_t to) {
        setShown(slot, 0);
        const uint32_t part = g.ld32(obj + slot);
        ctx->f[0] = g.ldf(obj + from);
        g.st32(obj + counters, 0);
        g.st32(obj + counters + 4u, 0);
        g.stf(part + to, ctx->f[0]);
        setReg(ctx, 2, part);
    };
    if (shown != 0)
        setShown(0x290u, 1);
    else
        hide(0x290u, 0x2D8u, 0x2E4u, 4u);
    if (g.ld32(obj + 0x318u) != 0)
        setShown(0x28Cu, 1);
    else
        hide(0x28Cu, 0x2C4u, 0x2D0u, 4u);
    if (g.ld32(obj + 0x264u) == 1)
        hide(0x294u, 0x2ECu, 0x2F8u, 0u);
    else
        setShown(0x294u, 1);
    if (g.ld32(obj + 0x264u) == g.ld32(obj + 0x260u))
        hide(0x298u, 0x300u, 0x30Cu, 0u);
    else
        setShown(0x298u, 1);
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    retVoid(ctx);
}
} // namespace fn_001b8908

// ===== 0x1B8BC0 StepMoves_1B8BC0 (was 001b8bc0_StepMoves_1B8BC0.cpp) =====
// 0x1B8BC0 StepMoves_1B8BC0(obj, clock): ForEachChild24_1AEFE0(obj, clock); then for each of the 4 moves at
// obj+0x2C4 (0x14 bytes: +0 moving, +4 t, +8 value, +0xC to, +0x10 from) that is moving: StepClampLerp(&t, &value,
// f12 = clock+4, f13 = 0.33, f14 = obj+0x2C0, f15 = from, f16 = to) says whether it still moves, and the value goes
// out: move 0 to (+0x28C)->+4, move 1 to (+0x290)->+4, move 2 to (+0x294)->+0, move 3 to (+0x298)->+0. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001b8bc0 {
PS2X_DECOMP(0x1B8BC0, StepMoves_1B8BC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t obj = arg(ctx, 0), clock = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1AEFE0u);
    static const struct { uint32_t target, offset; } kOut[4] = {{0x28Cu, 4u}, {0x290u, 4u}, {0x294u, 0u}, {0x298u, 0u}};
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t move = obj + 0x2C4u + i * 0x14u;
        if (g.ld32(move) == 0)
            continue;
        ctx->f[12] = g.ldf(clock + 4u);
        ctx->f[13] = fbits(0x3EA8F5C3u); // 0.33
        ctx->f[14] = g.ldf(obj + 0x2C0u);
        ctx->f[15] = g.ldf(move + 0x10u);
        ctx->f[16] = g.ldf(move + 0xCu);
        call(rdram, ctx, runtime, 0x1B4078u, {move + 4u, move + 8u});
        g.st32(move, reg64(ctx, 2) != 0 ? 1u : 0u); // still moving
        const uint32_t target = g.ld32(obj + kOut[i].target);
        const uint32_t value = g.ld32(move + 8u); // copied as bits (lwc1 / swc1)
        std::memcpy(&ctx->f[0], &value, 4);
        g.st32(target + kOut[i].offset, value);
    }
    ret(ctx, 0);
}
} // namespace fn_001b8bc0

// ===== 0x1B8D00 HandleDialMessage_1B8D00 (was 001b8d00_HandleDialMessage_1B8D00.cpp) =====
// 0x1B8D00 HandleDialMessage_1B8D00(obj, msg): messages 6 / 7 turn the setting +0x264 down / up (within 1 ..
// +0x260, only while +0x2A0 is set) and refresh it through the object's table +0x258 (methods at +0x118, +0x110,
// +0x120, then +0x128 with 2 / 3), then release the entry *0x6B43A0 / *0x6B43A8 (0x1FF460) unless it is the one
// at *0x701A70 or not in use. Message 4 takes the value at the tail of the history list +0x318 (count, head +4, tail
// +8; nodes: value, next, prev) back: +0x314 = old +0x26C, +0x26C = that value, +0x32C -= 11, unlinks and frees
// (0x2022E0) the first node holding it, then calls +0x128 with 0. Message 5 (while +0x314 is set) pushes +0x26C on
// the tail (a 0xC-byte node from 0x202160), puts +0x314 back into +0x26C, +0x32C += 11 and calls +0x128 with 1.
// Anything else, or a message that does not apply, goes to the base handler 0x1AE9B0.
// The function list runs this entry on into the next functions; only this first function is written here.
// a method of the object's table: this-adjustment (halfword) at slot, function at slot + 4
#include "ps2x_decomp.h"
namespace fn_001b8d00 {
PS2X_DECOMP(0x1B8D00, HandleDialMessage_1B8D00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    Frame f(ctx, 0x60);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x50u), q[0]);
        g.st64(f.at(0x58u), q[1]);
        g.st64(f.at(0x40u), q[2]);
        g.st64(f.at(0x48u), q[3]);
        g.st64(f.at(0x30u), q[4]);
        g.st64(f.at(0x38u), q[5]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    auto method = [&](uint32_t slot, bool setA1, uint32_t a1)
    {
        const uint32_t table = g.ld32(obj + 0x258u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(table + slot));
        const uint32_t fn = g.ld32(table + slot + 4u);
        if (setA1)
            setReg(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(adjust))});
    };
    auto refresh = [&](uint32_t step, uint32_t entryAt)
    {
        const uint32_t table = g.ld32(obj + 0x258u);
        method(0x118u, true, g.ld32(table + 0x11Cu)); // a1 keeps the function's address
        method(0x110u, false, 0);
        method(0x120u, false, 0);
        method(0x128u, true, step);
        const uint32_t entry = g.ld32(entryAt);
        const uint32_t current = g.ld32(0x701A70u);
        if (entry == current)
        {
            setReg(ctx, 2, current);
            return;
        }
        if (g.ld32(entry) == 0)
        {
            setReg(ctx, 2, 0);
            return;
        }
        g.st32(f.at(0x0u), entry);
        g.st32(f.at(0x4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0x0u)});
    };
    const uint32_t history = obj + 0x318u;
    if (msg == 6 && g.ld32(obj + 0x2A0u) != 0 && !(static_cast<int32_t>(g.ld32(obj + 0x264u)) < 2))
    {
        g.st32(obj + 0x264u, g.ld32(obj + 0x264u) - 1u);
        refresh(2, 0x6B43A0u);
    }
    else if (msg == 7 && g.ld32(obj + 0x2A0u) != 0 &&
             static_cast<int32_t>(g.ld32(obj + 0x264u)) < static_cast<int32_t>(g.ld32(obj + 0x260u)))
    {
        g.st32(obj + 0x264u, g.ld32(obj + 0x264u) + 1u);
        refresh(3, 0x6B43A8u);
    }
    else if (msg == 4 && g.ld32(history + 0x0u) != 0 && g.ld32(g.ld32(history + 0x8u)) != 0)
    {
        const uint32_t value = g.ld32(g.ld32(history + 0x8u));
        g.st32(f.at(0x10u), value);
        const uint32_t adjust = g.ld32(obj + 0x32Cu) - 0xBu, previous = g.ld32(obj + 0x26Cu);
        g.st32(obj + 0x26Cu, value);
        g.st32(obj + 0x314u, previous);
        g.st32(obj + 0x32Cu, adjust);
        uint32_t node = g.ld32(history + 0x4u);
        while (node != 0 && g.ld32(node) != value)
            node = g.ld32(node + 0x4u);
        if (node != 0)
        {
            const uint32_t prev = g.ld32(node + 0x8u), next = g.ld32(node + 0x4u);
            if (prev == 0)
                g.st32(history + 0x4u, next);
            else
                g.st32(prev + 0x4u, next);
            const uint32_t after = g.ld32(node + 0x4u), before = g.ld32(node + 0x8u);
            if (after == 0)
                g.st32(history + 0x8u, before);
            else
                g.st32(after + 0x8u, before);
            setReg(ctx, 6, value); // a2 keeps the value
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(history + 0x0u, g.ld32(history + 0x0u) - 1u);
        }
        else
            setReg(ctx, 6, value);
        method(0x128u, true, 0);
    }
    else if (msg == 5 && g.ld32(obj + 0x314u) != 0)
    {
        const uint32_t value = g.ld32(obj + 0x26Cu);
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        g.st32(node + 0x0u, value);
        const uint32_t tail = g.ld32(history + 0x8u);
        g.st32(node + 0x4u, 0);
        g.st32(node + 0x8u, tail);
        if (const uint32_t t = g.ld32(history + 0x8u); t != 0)
            g.st32(t + 0x4u, node);
        if (g.ld32(history + 0x4u) == 0)
            g.st32(history + 0x4u, node);
        g.st32(history + 0x8u, node);
        const uint32_t count = g.ld32(history + 0x0u), adjust = g.ld32(obj + 0x32Cu), saved = g.ld32(obj + 0x314u);
        g.st32(history + 0x0u, count + 1u);
        g.st32(obj + 0x26Cu, saved);
        g.st32(obj + 0x32Cu, adjust + 0xBu);
        method(0x128u, true, 1);
    }
    else
    {
        if (msg == 4 && g.ld32(history + 0x0u) != 0)
        {
            const uint32_t value = g.ld32(g.ld32(history + 0x8u)); // 0 here
            g.st32(f.at(0x10u), value);
            setReg(ctx, 6, value);
        }
        call(rdram, ctx, runtime, 0x1AE9B0u, {obj});
    }
    retVoid(ctx); // v0 is what the last call or check left
}
} // namespace fn_001b8d00

// ===== 0x1B8FD8 Return14 (was 001b8fd8_Return14.cpp) =====
// 0x1B8FD8 Return14(): returns 14.0f (a virtual method's constant)
#include "ps2x_decomp.h"
namespace fn_001b8fd8 {
PS2X_DECOMP(0x1B8FD8, Return14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg(ctx, 1, 0x41600000u); // at: the constant's bits
    fret(ctx, 14.0f);
}
} // namespace fn_001b8fd8

// ===== 0x1B8FE8 Destroy_1B8FE8 (was 001b8fe8_Destroy_1B8FE8.cpp) =====
// 0x1B8FE8 Destroy_1B8FE8(obj, free): vtable 0x69CE68 at +0x258; the buffers at +0x2A8 and +0x2AC are freed and
// cleared; the list at +0x318 {count, head, tail} (vtable 0x69CD58 at +0x324; node: +4 next, +8 prev) frees each
// node from the head; then the base destructor 0x1AEEA0(obj, free).
#include "ps2x_decomp.h"
namespace fn_001b8fe8 {
PS2X_DECOMP(0x1B8FE8, Destroy_1B8FE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t freeIt = reg64(ctx, 5);
    g.st32(obj + 0x258u, 0x69CE68u);
    for (uint32_t off : {0x2A8u, 0x2ACu})
    {
        const uint32_t buf = g.ld32(obj + off);
        setReg(ctx, 4, buf);
        if (buf != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buf});
            g.st32(obj + off, 0);
        }
    }
    const uint32_t list = obj + 0x318u;
    setReg(ctx, 2, 0x69CD58u);
    setReg(ctx, 3, g.ld32(list + 4u));
    g.st32(list + 0xCu, 0x69CD58u);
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
    setReg64(ctx, 5, freeIt);
    call(rdram, ctx, runtime, 0x1AEEA0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001b8fe8

// ===== 0x1B90D8 ResetLinks_1B90D8 (was 001b90d8_ResetLinks_1B90D8.cpp) =====
// 0x1B90D8 ResetLinks_1B90D8(obj): clears +0x20, unlinks and frees (0x2022E0) every node of the list at +0x318
// (count +0, first +4, last +8; node next +4, prev +8), copies the four rest values +0x2D0, +0x2E4, +0x2F8, +0x30C
// into its parts (*(+0x28C) +4, *(+0x290) +4, *(+0x294), *(+0x298)) and stops the sound +0x2A4 (0x228388, then
// +0x2A4 = 0). The function list runs this entry on into the next functions; only this first function is written
// here.
#include "ps2x_decomp.h"
namespace fn_001b90d8 {
PS2X_DECOMP(0x1B90D8, ResetLinks_1B90D8, ps2x_decomp::Calls)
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
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const uint32_t list = obj + 0x318u;
    g.st32(obj + 0x20u, 0);
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
        if (next2 == 0)
            g.st32(list + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
    g.st32(g.ld32(obj + 0x28Cu) + 4u, g.ld32(obj + 0x2D0u));
    g.st32(g.ld32(obj + 0x290u) + 4u, g.ld32(obj + 0x2E4u));
    g.st32(g.ld32(obj + 0x294u), g.ld32(obj + 0x2F8u));
    g.st32(g.ld32(obj + 0x298u), g.ld32(obj + 0x30Cu));
    ctx->f[0] = g.ldf(obj + 0x30Cu);
    setReg(ctx, 2, g.ld32(obj + 0x294u));
    if (g.ld32(obj + 0x2A4u) != 0)
    {
        call(rdram, ctx, runtime, 0x228388u, {g.ld32(obj + 0x2A4u)});
        g.st32(obj + 0x2A4u, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001b90d8

// ===== 0x1B91B8 LoadPicture_1B91B8 (was 001b91b8_LoadPicture_1B91B8.cpp) =====
// 0x1B91B8 LoadPicture_1B91B8(obj): the name prefix (+0x2A8) + 2-digit number (+0x264) ("%s%.2d" 0x69CE30) in a
// cleared 0x80-byte stack buffer is looked up as a "jpg" file (FindFile_1F3040(name, path, "jpg" 0x69CE38, 0), the
// path in a second cleared buffer). The old raster +0x2A4 is destroyed (RwRasterDestroy) and cleared; a file found
// becomes the new one (0x1B4390(file, 1)). Then the child +0x270 gets its method at vtable +0xD8/+0xDC (this
// adjusted by the halfword at +0xD8) with the raster.
#include "ps2x_decomp.h"
namespace fn_001b91b8 {
PS2X_DECOMP(0x1B91B8, LoadPicture_1B91B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x130); // name at +0, path at +0x80
    const uint32_t obj = arg(ctx, 0), name = frame.at(0), path = frame.at(0x80u);
    // the game's saves (s0 +0x120, s1 +0x110, ra +0x100): callees further down may read this stack again
    std::memcpy(mem(rdram, frame.at(0x120u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x110u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x100u)), &ctx->r[31], 8);
    setReg(ctx, 17, obj);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0u, 0x80u});
    call(rdram, ctx, runtime, 0x313F10u, {name, 0x69CE30u, g.ld32(obj + 0x2A8u), g.ld32(obj + 0x264u)});
    setReg(ctx, 16, path);
    call(rdram, ctx, runtime, 0x3124F4u, {path, 0u, 0x80u});
    const uint32_t file = call(rdram, ctx, runtime, 0x1F3040u, {name, path, 0x69CE38u, 0u});
    setReg(ctx, 16, file);
    if (const uint32_t old = g.ld32(obj + 0x2A4u))
    {
        call(rdram, ctx, runtime, 0x228388u, {old});
        g.st32(obj + 0x2A4u, 0);
    }
    if (file != 0)
        g.st32(obj + 0x2A4u, call(rdram, ctx, runtime, 0x1B4390u, {file, 1u}));
    const uint32_t child = g.ld32(obj + 0x270u), vt = g.ld32(child + 0x258u);
    setReg(ctx, 6, child);
    call(rdram, ctx, runtime, g.ld32(vt + 0xDCu),
         {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xD8u))), g.ld32(obj + 0x2A4u)});
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x120u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x110u)), 16);
    retVoid(ctx);
}
} // namespace fn_001b91b8

// ===== 0x1B9280 SetNumberedName_1B9280 (was 001b9280_SetNumberedName_1B9280.cpp) =====
// 0x1B9280 SetNumberedName_1B9280(obj): builds the name prefix (+0x2AC) + number (+0x264) in a cleared 0x80-byte
// stack buffer, with a leading 0 below 10 ("%s0%d" 0x69CE40, else "%s%d" 0x69CE48); obj+0x26C = its hash
// (0x1F3648(name, 0)); then ResetBody_1B87E0(obj).
#include "ps2x_decomp.h"
namespace fn_001b9280 {
PS2X_DECOMP(0x1B9280, SetNumberedName_1B9280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0); // the name buffer at +0
    const uint32_t obj = arg(ctx, 0), name = frame.at(0);
    // the game's saves (s0 at +0x90, ra at +0x80): a callee further down reads this stack again
    std::memcpy(mem(rdram, frame.at(0x90u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80u)), &ctx->r[31], 8);
    setReg(ctx, 16, obj);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0u, 0x80u});
    const int32_t number = static_cast<int32_t>(g.ld32(obj + 0x264u));
    call(rdram, ctx, runtime, 0x313F10u,
         {name, number < 10 ? 0x69CE40u : 0x69CE48u, g.ld32(obj + 0x2ACu), static_cast<uint32_t>(number)});
    g.st32(obj + 0x26Cu, call(rdram, ctx, runtime, 0x1F3648u, {name, 0u}));
    call(rdram, ctx, runtime, 0x1B87E0u, {obj});
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x90u)), 16);
    retVoid(ctx);
}
} // namespace fn_001b9280

// ===== 0x1B9308 FormatAndSetText_1B9308 (was 001b9308_FormatAndSetText_1B9308.cpp) =====
// 0x1B9308 FormatAndSetText_1B9308(self): formats the two numbers +0x264 / +0x260 into self's text (+0x2B0,
// sprintfWide with the format 0x69CE50) and hands it to the label +0x29C (its virtual function at slot +0xC0 of the
// vtable at label+0x258, with (text, label)).
#include "ps2x_decomp.h"
namespace fn_001b9308 {
PS2X_DECOMP(0x1B9308, FormatAndSetText_1B9308, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    const uint32_t text = self + 0x2B0u;
    setReg(ctx, 17, text);
    setReg(ctx, 4, text);
    setReg(ctx, 5, 0x69CE50u);
    setReg(ctx, 6, g.ld32(self + 0x264u));
    setReg(ctx, 7, g.ld32(self + 0x260u));
    call(rdram, ctx, runtime, 0x314E00u, {}); // sprintfWide(text, 0x69CE50, +0x264, +0x260)
    const uint32_t label = g.ld32(self + 0x29Cu);
    setReg(ctx, 6, label);
    setReg(ctx, 5, text);
    const uint32_t vtable = g.ld32(label + 0x258u);
    setReg(ctx, 2, vtable);
    const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 0xC0u));
    const uint32_t fn = g.ld32(vtable + 0xC4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, label + static_cast<uint32_t>(adjust));
    call(rdram, ctx, runtime, fn, {}); // label->virtual +0xC0(text, label)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001b9308
