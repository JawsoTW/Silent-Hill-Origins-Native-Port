// Hand-written game functions 0x1C3A60 to 0x1C72F8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1C3A60 Reset_1C3A60
//   0x1C3A80 InitDoorObject_1C3A80
//   0x1C3BA8 Dtor_69E2C8
//   0x1C3C18 Stop_1C3C18
//   0x1C3CD0 UpdateLight_1C3CD0
//   0x1C3D20 Start_1C3D20
//   0x1C3D70 AttachPanel_1C3D70
//   0x1C3E68 Stop_1C3E68
//   0x1C3EA8 InitModeObject_1C3EA8
//   0x1C4058 HandleFadeInput_1C4058
//   0x1C4178 Dtor_69E460
//   0x1C41A0 Init_1C41A0
//   0x1C4210 Reset_1C4210
//   0x1C4280 Restart_1C4280
//   0x1C42B0 Forward_1C42B0
//   0x1C42D0 Fade_1C42D0
//   0x1C4348 PickScale2D0
//   0x1C43A0 PlayByKind2E8
//   0x1C43E8 Lerp_1C43E8
//   0x1C4408 Update_1C4408
//   0x1C44C8 InitTriggerObject_1C44C8
//   0x1C4600 SettleTaggedObject_1C4600
//   0x1C47C0 SetFloat26C
//   0x1C47C8 GetFloat26C
//   0x1C47D0 Dtor_69E5B0
//   0x1C4828 Stop_1C4828
//   0x1C4868 ClearActive_1C4868
//   0x1C4870 SetName_1C4870
//   0x1C48A8 Set264_1C48A8
//   0x1C48B0 InitMeterObject_1C48B0
//   0x1C4AD8 Dtor_69E818
//   0x1C4B48 Init_1C4B48
//   0x1C4C08 Forward_1C4C08
//   0x1C4C28 Forward2E8_1C4C28
//   0x1C4C48 Update_1C4C48
//   0x1C4CE0 Event_1C4CE0
//   0x1C4DB0 GetByKind2D8
//   0x1C4E80 SetOption_1C4E80
//   0x1C4F48 FormatLabel_1C4F48
//   0x1C5008 InitLabel_1C5008
//   0x1C5098 Dtor_69EA28
//   0x1C50C0 Init_1C50C0
//   0x1C5108 Forward_1C5108
//   0x1C5128 HandleMessage_1C5128
//   0x1C51A0 Shutdown_1C51A0
//   0x1C51D8 CallChildWithParam_2D0
//   0x1C5220 WrapState2D8
//   0x1C5250 InitPanelObject_1C5250
//   0x1C5480 ResetSwitchPanel_1C5480
//   0x1C5550 HoldPanelResources_1C5550
//   0x1C5630 LoadSlots_1C5630
//   0x1C5728 SyncSwitches_1C5728
//   0x1C58B8 DrawSlotMenu_1C58B8
//   0x1C5CB8 ScrollSlotMenu_1C5CB8
//   0x1C61D0 Dtor_69EC50
//   0x1C6280 Stop_1C6280
//   0x1C6328 Set3CC_1C6328
//   0x1C6330 Update_1C6330
//   0x1C6398 CanStart_1C6398
//   0x1C6418 StartWhenAllSet_1C6418
//   0x1C64A8 LoadGateState_1C64A8
//   0x1C6688 DrawGateMenu_1C6688
//   0x1C6840 ScrollGateMenu_1C6840
//   0x1C69A8 ToggleGate_1C69A8
//   0x1C6B88 UpdateSlots_1C6B88
//   0x1C6CB0 InitSwitchObject_1C6CB0
//   0x1C6D88 Dtor_69F010
//   0x1C6DF8 Reset_1C6DF8
//   0x1C6EC8 Update_1C6EC8
//   0x1C6F48 Set264_1C6F48
//   0x1C6F50 Update_1C6F50
//   0x1C6FD8 SetChannel_1C6FD8
//   0x1C7030 LoadSwitchState_1C7030
//   0x1C71D0 SaveSwitchState_1C71D0
//   0x1C72F8 DrawPickMenu_1C72F8

// ===== 0x1C3A60 Reset_1C3A60 (was 001c3a60_Reset_1C3A60.cpp) =====
// 0x1C3A60 Reset_1C3A60(obj, ...): the word at obj+0x260 = 0, then the base 0x1AF388 with the same arguments.
#include "ps2x_decomp.h"
namespace fn_001c3a60 {
PS2X_DECOMP(0x1C3A60, Reset_1C3A60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    st32(rdram, obj + 0x260u, 0);
    call(rdram, ctx, runtime, 0x1AF388u, {});
    retVoid(ctx);
}
} // namespace fn_001c3a60

// ===== 0x1C3A80 InitDoorObject_1C3A80 (was 001c3a80_InitDoorObject_1C3A80.cpp) =====
// 0x1C3A80 InitDoorObject_1C3A80(obj, cfg): base setup 0x1AE5A0(obj, cfg), then the type table +0x258 = 0x69E2C8,
// clears +0x260/+0x264/+0x268/+0x274 and sets the flags +0x26C and +0x270 to 1. Reads two names from cfg into
// 0x80-byte stack buffers (memset 0x3124F4, then 0x197CB0(cfg, key 0x69E280 / 0x69E288, buf, 0x80)); a non-empty
// name is looked up with 0x206D58(name, 0) into +0x264 / +0x268. Then reads three numbers with 0x197A90(cfg, key,
// &field) into +0x26C, +0x270 and +0x274 (keys 0x69E290, 0x69E2A0, 0x69E2B0). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001c3a80 {
PS2X_DECOMP(0x1C3A80, InitDoorObject_1C3A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x140);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x130u, 0x120u, 0x110u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x100u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    g.st32(obj + 0x260u, 0);
    g.st32(obj + 0x264u, 0);
    g.st32(obj + 0x268u, 0);
    g.st32(obj + 0x274u, 0);
    g.st32(obj + 0x258u, 0x69E2C8u);
    g.st32(obj + 0x270u, 1);
    g.st32(obj + 0x26Cu, 1);
    const uint32_t keys[2] = {0x69E280u, 0x69E288u}, fields[2] = {0x264u, 0x268u};
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t buf = f.at(k * 0x80u);
        call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], buf, 0x80u});
        if (static_cast<int8_t>(g.ld8(buf)) != 0)
            g.st32(obj + fields[k], call(rdram, ctx, runtime, 0x206D58u, {buf, 0}));
    }
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E290u, obj + 0x26Cu});
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E2A0u, obj + 0x270u});
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E2B0u, obj + 0x274u});
    ret(ctx, obj);
}
} // namespace fn_001c3a80

// ===== 0x1C3BA8 Dtor_69E2C8 (was 001c3ba8_Dtor_69E2C8.cpp) =====
// 0x1C3BA8 Dtor_69E2C8(obj, flags): destructor of the class with vtable 0x69E2C8 (at +0x258): the buffers at +0x264
// and +0x268 are freed (0x202350) and cleared, then the base destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001c3ba8 {
PS2X_DECOMP(0x1C3BA8, Dtor_69E2C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    setReg(ctx, 2, 0x69E2C8u);
    g.st32(obj + 0x258u, 0x69E2C8u);
    for (uint32_t o : {0x264u, 0x268u})
    {
        const uint32_t buffer = g.ld32(obj + o);
        setReg(ctx, 4, buffer);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {buffer});
            g.st32(obj + o, 0);
        }
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
} // namespace fn_001c3ba8

// ===== 0x1C3C18 Stop_1C3C18 (was 001c3c18_Stop_1C3C18.cpp) =====
// 0x1C3C18 Stop_1C3C18(obj): +0x20 = 0; for each item in the chain at +0x34 ({item, next} links): an item with
// both +0x20 and +0x10 set becomes obj's +0x260, and every item gets its virtual at slot +0x40/+0x44 (vtable at
// +0x258); then, if 0x180F90() says so and the state's +0x244 (state at +0x44) is 0, 0x180F38().
#include "ps2x_decomp.h"
namespace fn_001c3c18 {
PS2X_DECOMP(0x1C3C18, Stop_1C3C18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t link = g.ld32(obj + 0x34u);
    g.st32(obj + 0x20u, 0);
    for (; link != 0; link = g.ld32(link + 4u))
    {
        const uint32_t item = g.ld32(link);
        setReg(ctx, 5, item);
        if (item == 0)
            continue;
        bool chosen = false;
        uint32_t v0 = g.ld32(item + 0x20u);
        if (v0 != 0)
        {
            v0 = g.ld32(item + 0x10u);
            chosen = v0 != 0;
        }
        if (chosen)
            g.st32(obj + 0x260u, item);
        const uint32_t vtable = g.ld32(item + 0x258u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x40u));
        const uint32_t method = g.ld32(vtable + 0x44u);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {item + static_cast<uint32_t>(adjust)});
    }
    if (call(rdram, ctx, runtime, 0x180F90u, {}) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t state = g.ld32(obj + 0x44u);
    const uint32_t busy = g.ld32(state + 0x244u);
    setReg(ctx, 2, state);
    setReg(ctx, 3, busy);
    if (busy == 0)
        call(rdram, ctx, runtime, 0x180F38u, {});
    retVoid(ctx);
}
} // namespace fn_001c3c18

// ===== 0x1C3CD0 UpdateLight_1C3CD0 (was 001c3cd0_UpdateLight_1C3CD0.cpp) =====
// 0x1C3CD0 UpdateLight_1C3CD0(obj): when it has a light (+0x264) and 0x180F90() is 0, switches the light on or off
// from +0x26C (0x180DF8(light, on)).
#include "ps2x_decomp.h"
namespace fn_001c3cd0 {
PS2X_DECOMP(0x1C3CD0, UpdateLight_1C3CD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x264u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x180DF8u, {g.ld32(obj + 0x264u), g.ld32(obj + 0x26Cu) != 0 ? 1u : 0u});
    retVoid(ctx);
}
} // namespace fn_001c3cd0

// ===== 0x1C3D20 Start_1C3D20 (was 001c3d20_Start_1C3D20.cpp) =====
// 0x1C3D20 Start_1C3D20(obj): runs 0x1AEFE0(obj); with an effect at +0x264 that 0x180F90() says is not busy, starts
// it: 0x180DF8(effect, +0x26C set?).
#include "ps2x_decomp.h"
namespace fn_001c3d20 {
PS2X_DECOMP(0x1C3D20, Start_1C3D20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEFE0u, {});
    const uint32_t effect = g.ld32(obj + 0x264u);
    if (effect == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t looped = g.ld32(obj + 0x26Cu) != 0 ? 1u : 0u;
    call(rdram, ctx, runtime, 0x180DF8u, {g.ld32(obj + 0x264u), looped});
    retVoid(ctx);
}
} // namespace fn_001c3d20

// ===== 0x1C3D70 AttachPanel_1C3D70 (was 001c3d70_AttachPanel_1C3D70.cpp) =====
// 0x1C3D70 AttachPanel(panel, parent): attaches a panel. When its block +0x44 has nothing at +0x21C and the panel has
// +0x270, it only starts the block (Start_1B2920 with the panel's vtable +0x70 / +0x74 answer and parent). Otherwise
// the parent's +0x40 object, when there is one, is told through its vtable (+0x258: +0x30 / +0x34), the panel is
// attached (Attach_1AF120), the block gets +0x158 = the panel's +0x70 / +0x74 answer and +0x154 = +0x260 (when set),
// and the panel's own +0x38 / +0x3C method runs. Returns what the last call returned.
#include "ps2x_decomp.h"
namespace fn_001c3d70 {
PS2X_DECOMP(0x1C3D70, AttachPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0), parent = arg(ctx, 1);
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
    // obj's method at vtable (+0x258) slot: this adjusted by the halfword, the function at slot + 4
    const auto method = [&](uint32_t obj, uint32_t slot) {
        const uint32_t vtable = g.ld32(obj + 0x258u);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + slot)))));
        return callAt(g.ld32(vtable + slot + 4u));
    };

    if (g.ld32(g.ld32(panel + 0x44u) + 0x21Cu) == 0 && g.ld32(panel + 0x270u) != 0)
    {
        const uint32_t value = method(panel, 0x70u);
        setReg(ctx, 4, g.ld32(panel + 0x44u));
        setReg(ctx, 5, value);
        setReg(ctx, 6, parent);
        return finish(callAt(0x1B2920u)); // Start_1B2920
    }
    if (parent != 0)
    {
        const uint32_t other = g.ld32(parent + 0x40u);
        setReg(ctx, 5, other);
        if (other != 0)
            method(other, 0x30u);
    }
    setReg(ctx, 4, panel);
    setReg(ctx, 5, parent);
    callAt(0x1AF120u); // Attach_1AF120
    if (g.ld32(panel + 0x44u) != 0)
    {
        const uint32_t value = method(panel, 0x70u);
        g.st32(g.ld32(panel + 0x44u) + 0x158u, value);
        const uint32_t extra = g.ld32(panel + 0x260u);
        if (extra != 0)
            g.st32(g.ld32(panel + 0x44u) + 0x154u, extra);
    }
    return finish(method(panel, 0x38u));
}
} // namespace fn_001c3d70

// ===== 0x1C3E68 Stop_1C3E68 (was 001c3e68_Stop_1C3E68.cpp) =====
// 0x1C3E68 Stop_1C3E68(obj): calls the virtual at slot +0x40/+0x44 of the vtable at +0x258 (this adjusted by the
// halfword at +0x40), then the base 0x1AF170(obj).
#include "ps2x_decomp.h"
namespace fn_001c3e68 {
PS2X_DECOMP(0x1C3E68, Stop_1C3E68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vtable = g.ld32(obj + 0x258u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x40u));
    const uint32_t method = g.ld32(vtable + 0x44u);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + static_cast<uint32_t>(adjust)});
    call(rdram, ctx, runtime, 0x1AF170u, {obj});
    retVoid(ctx);
}
} // namespace fn_001c3e68

// ===== 0x1C3EA8 InitModeObject_1C3EA8 (was 001c3ea8_InitModeObject_1C3EA8.cpp) =====
// 0x1C3EA8 InitModeObject_1C3EA8(obj, cfg): base setup 0x1B5448(obj, cfg), type table +0x258 = 0x69E460, clears
// +0x2D0 .. +0x2F8 with mode +0x2E8 = 3. The text under key 0x69E400 picks the mode: the index of the matching one
// of the two names at 0x339830 (0x31287C compare == 0), last match wins. Then the ids of the texts under 0x69E410
// and 0x69E440 (0x197100(text, -1)) go into +0x2E0 and +0x2F4, and the values under 0x69E420 / 0x69E430 are read
// into +0x2EC / +0x2F0 (0x197BA0(cfg, key, out)). Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c3ea8 {
PS2X_DECOMP(0x1C3EA8, InitModeObject_1C3EA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x110);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(0x100u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0x108u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x80u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1B5448u, {obj, cfg});
    for (const uint32_t off : {0x2D0u, 0x2D4u, 0x2D8u, 0x2DCu, 0x2E0u, 0x2E4u, 0x2ECu, 0x2F0u, 0x2F4u, 0x2F8u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x2E8u, 3);
    g.st32(obj + 0x258u, 0x69E460u);
    const uint32_t text = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E400u, text, 0x80u});
    if (static_cast<int8_t>(g.ld8(text)) != 0)
    {
        for (uint32_t mode = 0; mode < 2; ++mode)
            if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(0x339830u + mode * 4u), text}) == 0)
                g.st32(obj + 0x2E8u, mode);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E410u, text, 0x80u});
    if (static_cast<int8_t>(g.ld8(text)) != 0)
        g.st32(obj + 0x2E0u, call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69E420u, obj + 0x2ECu});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69E430u, obj + 0x2F0u});
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E440u, text, 0x80u});
    if (static_cast<int8_t>(g.ld8(text)) != 0)
        g.st32(obj + 0x2F4u, call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    ret(ctx, obj);
}
} // namespace fn_001c3ea8

// ===== 0x1C4058 HandleFadeInput_1C4058 (was 001c4058_HandleFadeInput_1C4058.cpp) =====
// 0x1C4058 HandleFadeInput(menu, button): handles the two fade buttons of a menu. Button 6 fades out and button 7 in
// (Fade_1C42D0 with 0 / 1), then the menu's value is stepped (Lerp_1C43E8, f12 +0x2D0) and its sound played
// (PlayByKind2E8 0x1C43A0). A refused fade releases the handle [0x6B43B0], an accepted one [0x6B43D0] when +0x2E8 is
// set, else [0x6B43D8] (NotifyAndRelease 0x1FF460 on {handle, 0}, unless the handle is [0x701A70] or empty). Other
// buttons are used as a slot (UseSlot_1AE9B0). Returns what the last call returned, 0 for an empty handle, or
// 0x6B0000 (the handle address's upper half) for the kept one.
#include "ps2x_decomp.h"
namespace fn_001c4058 {
PS2X_DECOMP(0x1C4058, HandleFadeInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), button = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    const int saves[3][2] = {{17, 0x20}, {16, 0x30}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    if (button != 6u && button != 7u)
    {
        setReg(ctx, 4, menu);
        return finish(callAt(0x1AE9B0u)); // UseSlot_1AE9B0 (menu, button)
    }
    setReg(ctx, 5, button == 7u ? 1u : 0u);
    const uint32_t accepted = callAt(0x1C42D0u); // Fade_1C42D0
    ctx->f[12] = g.ldf(menu + 0x2D0u);
    setReg(ctx, 4, menu);
    callAt(0x1C43E8u); // Lerp_1C43E8
    setReg(ctx, 4, menu);
    callAt(0x1C43A0u); // PlayByKind2E8
    const uint32_t handleAt = accepted == 0 ? 0x6B43B0u : g.ld32(menu + 0x2E8u) != 0 ? 0x6B43D0u : 0x6B43D8u;
    const uint32_t handle = g.ld32(handleAt);
    if (handle == g.ld32(0x701A70u))
        return finish(0x6B0000u);
    if (g.ld32(handle) == 0)
        return finish(0u);
    g.st32(sp, handle);
    g.st32(sp + 4u, 0u);
    setReg(ctx, 4, sp);
    return finish(callAt(0x1FF460u)); // NotifyAndRelease
}
} // namespace fn_001c4058

// ===== 0x1C4178 Dtor_69E460 (was 001c4178_Dtor_69E460.cpp) =====
// 0x1C4178 Dtor_69E460(obj, flags): destructor of the class with vtable 0x69E460 (at +0x258): puts it back, then the
// base destructor 0x1B5C88(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001c4178 {
PS2X_DECOMP(0x1C4178, Dtor_69E460, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x69E460u);
    setReg(ctx, 3, obj);
    st32(rdram, obj + 0x258u, 0x69E460u);
    call(rdram, ctx, runtime, 0x1B5C88u, {});
    retVoid(ctx);
}
} // namespace fn_001c4178

// ===== 0x1C41A0 Init_1C41A0 (was 001c41a0_Init_1C41A0.cpp) =====
// 0x1C41A0 Init_1C41A0(obj, ...): runs 0x1B5D10 with the same arguments; +0x2E4 = 0x1B25F0(+0x44's, +0x2E0's);
// 0x1C4348(obj); 0x1C43E8(obj, float +0x2D0); keeps the start values (float +0x2D4 = +0x2D0, word +0x2DC = +0x2D8);
// with nothing at +0x2E8, 0x10E440(the word at 0x3382F0, 0).
#include "ps2x_decomp.h"
namespace fn_001c41a0 {
PS2X_DECOMP(0x1C41A0, Init_1C41A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5D10u, {});
    g.st32(obj + 0x2E4u, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x2E0u)}));
    call(rdram, ctx, runtime, 0x1C4348u, {obj});
    ctx->f[12] = g.ldf(obj + 0x2D0u);
    call(rdram, ctx, runtime, 0x1C43E8u, {obj});
    ctx->f[0] = g.ldf(obj + 0x2D0u);
    const uint32_t start = g.ld32(obj + 0x2D8u);
    const uint32_t other = g.ld32(obj + 0x2E8u);
    setReg(ctx, 2, start);
    setReg(ctx, 3, other);
    g.stf(obj + 0x2D4u, ctx->f[0]);
    g.st32(obj + 0x2DCu, start);
    if (other == 0)
        call(rdram, ctx, runtime, 0x10E440u, {g.ld32(0x3382F0u), 0u});
    retVoid(ctx);
}
} // namespace fn_001c41a0

// ===== 0x1C4210 Reset_1C4210 (was 001c4210_Reset_1C4210.cpp) =====
// 0x1C4210 Reset_1C4210(obj, ...): runs 0x1B5DE0 with the same arguments; when obj has nothing at +0x2E8,
// 0x10E4A8(the word at 0x3382F0, 0) and, if the flag word at 0x339838 is set, 0x10D908(that word, 0, 1, 1) and the
// flag is cleared.
#include "ps2x_decomp.h"
namespace fn_001c4210 {
PS2X_DECOMP(0x1C4210, Reset_1C4210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5DE0u, {});
    const uint32_t other = g.ld32(obj + 0x2E8u);
    if (other != 0)
    {
        ret(ctx, other);
        return;
    }
    call(rdram, ctx, runtime, 0x10E4A8u, {g.ld32(0x3382F0u), 0u});
    const uint32_t flag = g.ld32(0x339838u);
    setReg(ctx, 2, flag);
    setReg(ctx, 4, g.ld32(0x3382F0u));
    if (flag != 0)
    {
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0u, 1u, 1u});
        g.st32(0x339838u, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001c4210

// ===== 0x1C4280 Restart_1C4280 (was 001c4280_Restart_1C4280.cpp) =====
// 0x1C4280 Restart_1C4280(obj, ...): copies the start values back (float +0x2D0 = +0x2D4, word +0x2D8 = +0x2DC),
// then 0x1C43A0 with the same arguments.
#include "ps2x_decomp.h"
namespace fn_001c4280 {
PS2X_DECOMP(0x1C4280, Restart_1C4280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    ctx->f[0] = ldf(rdram, obj + 0x2D4u);
    const uint32_t start = ld32(rdram, obj + 0x2DCu);
    setReg(ctx, 3, start);
    stf(rdram, obj + 0x2D0u, ctx->f[0]);
    st32(rdram, obj + 0x2D8u, start);
    call(rdram, ctx, runtime, 0x1C43A0u, {});
    retVoid(ctx);
}
} // namespace fn_001c4280

// ===== 0x1C42B0 Forward_1C42B0 (was 001c42b0_Forward_1C42B0.cpp) =====
// 0x1C42B0 Forward_1C42B0(...): calls 0x1B5830 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_001c42b0 {
PS2X_DECOMP(0x1C42B0, Forward_1C42B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1B5830u, {});
    retVoid(ctx);
}
} // namespace fn_001c42b0

// ===== 0x1C42D0 Fade_1C42D0 (was 001c42d0_Fade_1C42D0.cpp) =====
// 0x1C42D0 Fade_1C42D0(obj, up): obj+0x2D0 moves by 0.1 up or down, clamped to 0..1; returns 1 while it moves freely
// and 0 when it hit the limit.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c42d0 {
PS2X_DECOMP(0x1C42D0, Fade_1C42D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float step = asFloat(0x3DCCCCCDu);
    setReg(ctx, 2, 1);
    if (reg64(ctx, 5) != 0)
    {
        const float v = FPU_ADD_S(g.ldf(obj + 0x2D0u), step);
        ctx->f[0] = v;
        ctx->f[1] = step;
        ctx->f[2] = 1.0f;
        g.stf(obj + 0x2D0u, v);
        if (FPU_C_OLT_S(1.0f, v))
        {
            g.stf(obj + 0x2D0u, 1.0f);
            setReg(ctx, 2, 0);
        }
    }
    else
    {
        const float v = FPU_SUB_S(g.ldf(obj + 0x2D0u), step);
        ctx->f[0] = v;
        ctx->f[1] = step;
        ctx->f[2] = 0.0f;
        g.stf(obj + 0x2D0u, v);
        if (FPU_C_OLT_S(v, 0.0f))
        {
            g.stf(obj + 0x2D0u, 0.0f);
            setReg(ctx, 2, 0);
        }
    }
    retVoid(ctx);
}
} // namespace fn_001c42d0

// ===== 0x1C4348 PickScale2D0 (was 001c4348_PickScale2D0.cpp) =====
// 0x1C4348 PickScale2D0(obj): by the word at obj+0x2E8: 0 -> float obj+0x2D0 = 0x17F598(), 1 -> = 0x17F5C0(),
// else nothing (returns 1).
#include "ps2x_decomp.h"
namespace fn_001c4348 {
PS2X_DECOMP(0x1C4348, PickScale2D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t k = g.ld32(obj + 0x2E8u);
    setReg(ctx, 2, 1);
    if (k == 0)
    {
        call(rdram, ctx, runtime, 0x17F598u);
        g.stf(obj + 0x2D0u, ctx->f[0]);
    }
    else if (k == 1)
    {
        call(rdram, ctx, runtime, 0x17F5C0u);
        g.stf(obj + 0x2D0u, ctx->f[0]);
    }
    retVoid(ctx);
}
} // namespace fn_001c4348

// ===== 0x1C43A0 PlayByKind2E8 (was 001c43a0_PlayByKind2E8.cpp) =====
// 0x1C43A0 PlayByKind2E8(obj): by the kind at obj+0x2E8: 0 -> 0x17F6D0(obj, float obj+0x2D0), 1 ->
// 0x17F6F8(obj, float obj+0x2D0); any other kind returns 1.
#include "ps2x_decomp.h"
namespace fn_001c43a0 {
PS2X_DECOMP(0x1C43A0, PlayByKind2E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kind = g.ld32(obj + 0x2E8u);
    if (kind != 0 && kind != 1)
    {
        ret(ctx, 1);
        return;
    }
    ctx->f[12] = g.ldf(obj + 0x2D0u);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, kind == 0 ? 0x17F6D0u : 0x17F6F8u);
    retVoid(ctx);
}
} // namespace fn_001c43a0

// ===== 0x1C43E8 Lerp_1C43E8 (was 001c43e8_Lerp_1C43E8.cpp) =====
// 0x1C43E8 Lerp_1C43E8(obj, t f12): *(+0x2E4) = a + t * (b - a) with a = +0x2EC and b = +0x2F0 (f0 = b - a).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c43e8 {
PS2X_DECOMP(0x1C43E8, Lerp_1C43E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float a = g.ldf(obj + 0x2ECu), b = g.ldf(obj + 0x2F0u);
    const uint32_t out = g.ld32(obj + 0x2E4u);
    setReg(ctx, 2, out);
    ctx->f[0] = FPU_SUB_S(b, a);
    ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
    ctx->f[1] = FPU_ADD_S(a, ctx->f[12]);
    g.stf(out, ctx->f[1]);
    retVoid(ctx);
}
} // namespace fn_001c43e8

// ===== 0x1C4408 Update_1C4408 (was 001c4408_Update_1C4408.cpp) =====
// 0x1C4408 Update_1C4408(obj, ...): runs 0x1B5FB0 with the same arguments; when obj has nothing at +0x2E8:
// - active (+0x20 and +0x10 both set): unless 0x10E8E0(the word at 0x3382F0) says busy or the flag word at
//   0x339838 is already set, 0x10D908(that word, 0x69E450, 1, 1) and the flag = 1;
// - otherwise, with the flag set, 0x10D908(that word, 0, 1, 1) and the flag = 0.
#include "ps2x_decomp.h"
namespace fn_001c4408 {
PS2X_DECOMP(0x1C4408, Update_1C4408, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5FB0u, {});
    const uint32_t other = g.ld32(obj + 0x2E8u);
    if (other != 0)
    {
        ret(ctx, other);
        return;
    }
    uint32_t v0 = g.ld32(obj + 0x20u);
    bool active = false;
    if (v0 != 0)
    {
        v0 = g.ld32(obj + 0x10u);
        active = v0 != 0;
    }
    setReg(ctx, 2, v0);
    setReg(ctx, 4, active ? 1u : 0u);
    if (active)
    {
        const uint32_t busy = call(rdram, ctx, runtime, 0x10E8E0u, {g.ld32(0x3382F0u)});
        if (busy != 0)
        {
            retVoid(ctx);
            return;
        }
        const uint32_t flag = g.ld32(0x339838u);
        setReg(ctx, 2, flag);
        if (flag != 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0x69E450u, 1u, 1u});
        setReg(ctx, 3, 1);
        g.st32(0x339838u, 1);
        retVoid(ctx);
        return;
    }
    const uint32_t flag = g.ld32(0x339838u);
    setReg(ctx, 2, 0x340000u);
    if (flag != 0)
    {
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0u, 1u, 1u});
        g.st32(0x339838u, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001c4408

// ===== 0x1C44C8 InitTriggerObject_1C44C8 (was 001c44c8_InitTriggerObject_1C44C8.cpp) =====
// 0x1C44C8 InitTriggerObject_1C44C8(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69E5B0, clears
// +0x260 .. +0x26C. Looks up the name under key 0x69E570 (0x206D58(name, 0)) into +0x260, reads a number (key
// 0x69E578, 0x197BA0) into +0x26C and a mode word (key 0x69E588): the three names at 0x69E598, 0x69E5A0 and
// 0x69E5A8 (0x31287C compare) give +0x268 = 0, 1 or 2 (another word leaves it 0). Returns obj. The function list
// runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c44c8 {
PS2X_DECOMP(0x1C44C8, InitTriggerObject_1C44C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x140);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x130u, 0x120u, 0x110u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x100u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    for (uint32_t off = 0x260u; off <= 0x26Cu; off += 4u)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69E5B0u);
    const uint32_t name = f.at(0), mode = f.at(0x80u);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E570u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69E578u, obj + 0x26Cu});
    call(rdram, ctx, runtime, 0x3124F4u, {mode, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E588u, mode, 0x80u});
    if (static_cast<int8_t>(g.ld8(mode)) != 0)
    {
        if (call(rdram, ctx, runtime, 0x31287Cu, {0x69E598u, mode}) == 0)
            g.st32(obj + 0x268u, 0);
        else if (call(rdram, ctx, runtime, 0x31287Cu, {0x69E5A0u, mode}) == 0)
            g.st32(obj + 0x268u, 1);
        else if (call(rdram, ctx, runtime, 0x31287Cu, {0x69E5A8u, mode}) == 0)
            g.st32(obj + 0x268u, 2);
    }
    ret(ctx, obj);
}
} // namespace fn_001c44c8

// ===== 0x1C4600 SettleTaggedObject_1C4600 (was 001c4600_SettleTaggedObject_1C4600.cpp) =====
// 0x1C4600 SettleTaggedObject(obj): runs ForEach_1AF040(obj), then, when the object is active (+0x20) and has an item
// (+0x264), looks up the current entry for [obj+0x44]+0x144 (GetCurrent702D34). With an entry it copies the object's
// four floats +0x0..+0xC to a local, damps them (DampFloats4, only when +0x2C is 0), and walks the height +0x26C down
// in steps of 1.0 while it stays above 8.0: each step asks Set25C (0x2175F8) for two values and, when the second is
// above local[3], replaces the first with Call2175B8Then215DD8 (0x2174A8); the walk stops as soon as the first is at
// most local[2]. Finally it applies the result with the tag +0x268 and the slot +0x250 (ApplyWithTag 0x2173B0).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c4600 {
PS2X_DECOMP(0x1C4600, SettleTaggedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x60u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    g.stf(frame.at(0x88u), ctx->f[23]);
    g.stf(frame.at(0x80u), ctx->f[22]);
    g.stf(frame.at(0x78u), ctx->f[21]);
    g.stf(frame.at(0x70u), ctx->f[20]);
    setReg(ctx, 16, obj);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);

    const auto body = [&]() {
        callAt(0x1AF040u); // ForEach_1AF040(obj)
        setReg(ctx, 2, g.ld32(obj + 0x20u));
        if (g.ld32(obj + 0x20u) == 0)
            return;
        setReg(ctx, 2, g.ld32(obj + 0x264u));
        if (g.ld32(obj + 0x264u) == 0)
            return;
        const uint32_t owner = g.ld32(obj + 0x44u);
        setReg(ctx, 2, owner);
        setReg(ctx, 4, g.ld32(owner + 0x144u));
        const uint32_t entry = callAt(0x216EA0u); // GetCurrent702D34
        setReg(ctx, 17, entry);
        setReg(ctx, 4, sp + 0x10u);
        if (entry == 0)
            return;
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x10u);
        callAt(0x3124F4u); // memset(local, 0, 16)
        for (uint32_t k = 0; k < 4; ++k)
        {
            ctx->f[k] = g.ldf(obj + 4u * k);
            g.stf(sp + 0x10u + 4u * k, ctx->f[k]);
        }
        const uint32_t still = g.ld32(obj + 0x2Cu);
        setReg(ctx, 2, still);
        const uint64_t lo = g.ldu64(sp + 0x10u), hi = g.ldu64(sp + 0x18u);
        ps2x_decomp::setReg64(ctx, 3, lo);
        ps2x_decomp::setReg64(ctx, 4, hi);
        g.stu64(sp, lo);
        g.stu64(sp + 8u, hi);
        if (still == 0)
        {
            setReg(ctx, 4, sp);
            setReg(ctx, 5, sp + 4u);
            setReg(ctx, 6, sp + 8u);
            setReg(ctx, 7, sp + 0xCu);
            callAt(0x1B3680u); // DampFloats4(&l0, &l1, &l2, &l3)
        }
        float height = g.ldf(obj + 0x26Cu);
        ctx->f[20] = height;
        ctx->f[0] = 8.0f;
        setReg(ctx, 1, 0x41000000u);
        setReg(ctx, 18, obj + 0x250u);
        bool walk = lt_s(8.0f, height);
        if (walk)
        {
            ctx->f[21] = 0.0f;
            ctx->f[23] = 8.0f;
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[22] = 1.0f;
            for (;;)
            {
                setReg(ctx, 5, g.ld32(obj + 0x264u));
                setReg(ctx, 4, entry);
                ctx->f[13] = g.ldf(sp + 8u);
                ctx->f[12] = height;
                g.stf(sp + 0x20u, 0.0f);
                setReg(ctx, 6, sp + 0x20u);
                g.stf(sp + 0x24u, 0.0f);
                setReg(ctx, 7, sp + 0x24u);
                callAt(0x2175F8u); // Set25C_216108(entry, item, f12, f13, &a, &b)
                ctx->f[1] = g.ldf(sp + 0x24u);
                ctx->f[0] = g.ldf(sp + 0xCu);
                const bool over = lt_s(ctx->f[0], ctx->f[1]);
                setReg(ctx, 4, entry);
                if (over)
                {
                    setReg(ctx, 5, g.ld32(obj + 0x264u));
                    ctx->f[13] = 0.0f;
                    ctx->f[12] = height;
                    callAt(0x2174A8u); // Call2175B8Then215DD8
                    g.stf(sp + 0x20u, ctx->f[0]);
                }
                ctx->f[1] = g.ldf(sp + 0x20u);
                ctx->f[0] = g.ldf(sp + 8u);
                if (le_s(ctx->f[1], ctx->f[0]))
                    break;
                height = sub_s(height, ctx->f[22]);
                ctx->f[20] = height;
                if (!lt_s(ctx->f[23], height))
                    break;
            }
        }
        setReg(ctx, 8, g.ld32(obj + 0x268u));
        setReg(ctx, 4, entry);
        setReg(ctx, 5, g.ld32(obj + 0x264u));
        ctx->f[12] = height;
        setReg(ctx, 7, obj + 0x250u);
        setReg(ctx, 6, sp);
        callAt(0x2173B0u); // ApplyWithTag(entry, item, local, slot, tag, f12)
    };
    body();

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x60u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x50u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[23] = g.ldf(frame.at(0x88u));
    ctx->f[22] = g.ldf(frame.at(0x80u));
    ctx->f[21] = g.ldf(frame.at(0x78u));
    ctx->f[20] = g.ldf(frame.at(0x70u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
} // namespace fn_001c4600

// ===== 0x1C47C0 SetFloat26C (was 001c47c0_SetFloat26C.cpp) =====
// 0x1C47C0 SetFloat26C(obj, value): the float at obj+0x26C = value (f12).
#include "ps2x_decomp.h"
namespace fn_001c47c0 {
PS2X_DECOMP(0x1C47C0, SetFloat26C, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    stf(rdram, arg(ctx, 0) + 0x26Cu, ctx->f[12]);
    retVoid(ctx);
}
} // namespace fn_001c47c0

// ===== 0x1C47C8 GetFloat26C (was 001c47c8_GetFloat26C.cpp) =====
// 0x1C47C8 GetFloat26C(obj): returns the float at obj+0x26C (in f0).
#include "ps2x_decomp.h"
namespace fn_001c47c8 {
PS2X_DECOMP(0x1C47C8, GetFloat26C, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    ctx->f[0] = ldf(rdram, arg(ctx, 0) + 0x26Cu);
    retVoid(ctx);
}
} // namespace fn_001c47c8

// ===== 0x1C47D0 Dtor_69E5B0 (was 001c47d0_Dtor_69E5B0.cpp) =====
// 0x1C47D0 Dtor_69E5B0(obj, flags): destructor of the class with vtable 0x69E5B0 (+0x258): the buffer at +0x260 is
// freed (0x2022E0) and cleared, then the base destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001c47d0 {
PS2X_DECOMP(0x1C47D0, Dtor_69E5B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69E5B0u);
    for (const uint32_t at : {0x260u})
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
} // namespace fn_001c47d0

// ===== 0x1C4828 Stop_1C4828 (was 001c4828_Stop_1C4828.cpp) =====
// 0x1C4828 Stop_1C4828(obj): runs 0x1AEF80(obj) and, with a name at +0x260, +0x264 = 0x1F3648(name, 0).
#include "ps2x_decomp.h"
namespace fn_001c4828 {
PS2X_DECOMP(0x1C4828, Stop_1C4828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    if (g.ld32(obj + 0x260u) != 0)
        g.st32(obj + 0x264u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(obj + 0x260u), 0u}));
    retVoid(ctx);
}
} // namespace fn_001c4828

// ===== 0x1C4868 ClearActive_1C4868 (was 001c4868_ClearActive_1C4868.cpp) =====
// 0x1C4868 ClearActive_1C4868(obj): the word at obj+0x20 = 0.
#include "ps2x_decomp.h"
namespace fn_001c4868 {
PS2X_DECOMP(0x1C4868, ClearActive_1C4868, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x20u, 0);
    retVoid(ctx);
}
} // namespace fn_001c4868

// ===== 0x1C4870 SetName_1C4870 (was 001c4870_SetName_1C4870.cpp) =====
// 0x1C4870 SetName_1C4870(obj, name): with a name, +0x264 = 0x1F3648(name, 0). (v0 is left as it came without one.)
#include "ps2x_decomp.h"
namespace fn_001c4870 {
PS2X_DECOMP(0x1C4870, SetName_1C4870, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    setReg64(ctx, 4, name); // moved into a0 first, either way
    if (name != 0)
        g.st32(obj + 0x264u, call(rdram, ctx, runtime, 0x1F3648u, {static_cast<uint32_t>(name), 0u}));
    retVoid(ctx);
}
} // namespace fn_001c4870

// ===== 0x1C48A8 Set264_1C48A8 (was 001c48a8_Set264_1C48A8.cpp) =====
// 0x1C48A8 Set264_1C48A8(obj, value): the word at obj+0x264 = value.
#include "ps2x_decomp.h"
namespace fn_001c48a8 {
PS2X_DECOMP(0x1C48A8, Set264_1C48A8, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001c48a8

// ===== 0x1C48B0 InitMeterObject_1C48B0 (was 001c48b0_InitMeterObject_1C48B0.cpp) =====
// 0x1C48B0 InitMeterObject_1C48B0(obj, cfg): base setup 0x1B5448(obj, cfg), type table +0x258 = 0x69E818, clears
// +0x2D0 .. +0x300 with +0x2D8 = 10 and +0x2E4 = 1, clears 0x100 bytes at +0x304. The text under key 0x69E790
// picks +0x2D8: the index of the matching one of the nine names at 0x339848 (0x31287C compare == 0, last match
// wins). Then the id of the text under 0x69E7A0 (0x197100(text, -1)) goes into +0x2D4, the names under 0x69E7B0
// and 0x69E7B8 (0x206D58(name, 0)) into +0x2EC and +0x2F0, and the values under 0x69E7C0, 0x69E7D0 and 0x69E7E8
// are read into +0x2DC, +0x2E0 and +0x2E4 (0x197A90). Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c48b0 {
PS2X_DECOMP(0x1C48B0, InitMeterObject_1C48B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x220);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(0x210u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0x218u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x190u), q[16]);
        g.st64(f.at(0x198u), q[17]);
        g.st64(f.at(0x180u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1B5448u, {obj, cfg});
    for (const uint32_t off : {0x2D0u, 0x2D4u, 0x2DCu, 0x2E0u, 0x2E8u, 0x2ECu, 0x2F0u, 0x2F4u, 0x2F8u, 0x2FCu, 0x300u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x2E4u, 1);
    g.st32(obj + 0x2D8u, 10);
    g.st32(obj + 0x258u, 0x69E818u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x304u, 0, 0x100u, 10}); // a3 still holds the 10
    const uint32_t kind = f.at(0), id = f.at(0x80u), name = f.at(0x100u);
    call(rdram, ctx, runtime, 0x3124F4u, {kind, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E790u, kind, 0x80u});
    if (static_cast<int8_t>(g.ld8(kind)) != 0)
    {
        for (uint32_t k = 0; k < 9; ++k)
            if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(0x339848u + k * 4u), kind}) == 0)
                g.st32(obj + 0x2D8u, k);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {id, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E7A0u, id, 0x80u});
    if (static_cast<int8_t>(g.ld8(id)) != 0)
        g.st32(obj + 0x2D4u, call(rdram, ctx, runtime, 0x197100u, {id, 0xFFFFFFFFu}));
    const uint32_t nameKeys[2] = {0x69E7B0u, 0x69E7B8u};
    for (uint32_t k = 0; k < 2; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, nameKeys[k], name, 0x80u});
        if (static_cast<int8_t>(g.ld8(name)) != 0)
            g.st32(obj + 0x2ECu + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    }
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E7C0u, obj + 0x2DCu});
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E7D0u, obj + 0x2E0u});
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E7E8u, obj + 0x2E4u});
    ret(ctx, obj);
}
} // namespace fn_001c48b0

// ===== 0x1C4AD8 Dtor_69E818 (was 001c4ad8_Dtor_69E818.cpp) =====
// 0x1C4AD8 Dtor_69E818(obj, flags): destructor of the class with vtable 0x69E818 (+0x258): the buffers at +0x2EC and
// +0x2F0 are freed (0x2022E0) and cleared, then the base destructor 0x1B5C88(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001c4ad8 {
PS2X_DECOMP(0x1C4AD8, Dtor_69E818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69E818u);
    for (const uint32_t at : {0x2ECu, 0x2F0u})
    {
        if (g.ld32(obj + at) == 0)
            continue;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + at)});
        g.st32(obj + at, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1B5C88u, {});
    retVoid(ctx);
}
} // namespace fn_001c4ad8

// ===== 0x1C4B48 Init_1C4B48 (was 001c4b48_Init_1C4B48.cpp) =====
// 0x1C4B48 Init_1C4B48(obj): runs 0x1B5D10(obj); looks up the names at +0x2EC / +0x2F0 (if set) and the ones in
// words 0x33986C / 0x339870 with 0x1F3648(name, 0) into +0x2F4, +0x2F8, +0x2FC, +0x300; +0x2D0 = 0x1B25F0(+0x44's,
// +0x2D4's); with kind 8 (+0x2D8) the state's +0x14C is set to 1; then +0x2E8 = 0x1C4DB0(obj), handed to
// 0x1C4F48(obj, it).
#include "ps2x_decomp.h"
namespace fn_001c4b48 {
PS2X_DECOMP(0x1C4B48, Init_1C4B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5D10u, {});
    if (g.ld32(obj + 0x2ECu) != 0)
        g.st32(obj + 0x2F4u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(obj + 0x2ECu), 0u}));
    if (g.ld32(obj + 0x2F0u) != 0)
        g.st32(obj + 0x2F8u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(obj + 0x2F0u), 0u}));
    g.st32(obj + 0x2FCu, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x33986Cu), 0u}));
    g.st32(obj + 0x300u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x339870u), 0u}));
    g.st32(obj + 0x2D0u, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x2D4u)}));
    if (g.ld32(obj + 0x2D8u) == 8)
        g.st32(g.ld32(obj + 0x44u) + 0x14Cu, 1);
    const uint32_t made = call(rdram, ctx, runtime, 0x1C4DB0u, {obj});
    g.st32(obj + 0x2E8u, made);
    call(rdram, ctx, runtime, 0x1C4F48u, {obj, made});
    retVoid(ctx);
}
} // namespace fn_001c4b48

// ===== 0x1C4C08 Forward_1C4C08 (was 001c4c08_Forward_1C4C08.cpp) =====
// 0x1C4C08 Forward_1C4C08(...): calls 0x1B5DE0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_001c4c08 {
PS2X_DECOMP(0x1C4C08, Forward_1C4C08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1B5DE0u, {});
    retVoid(ctx);
}
} // namespace fn_001c4c08

// ===== 0x1C4C28 Forward2E8_1C4C28 (was 001c4c28_Forward2E8_1C4C28.cpp) =====
// 0x1C4C28 Forward2E8_1C4C28(obj): calls 0x1C4E80(obj, obj's word at +0x2E8).
#include "ps2x_decomp.h"
namespace fn_001c4c28 {
PS2X_DECOMP(0x1C4C28, Forward2E8_1C4C28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, ld32(rdram, arg(ctx, 0) + 0x2E8u));
    call(rdram, ctx, runtime, 0x1C4E80u, {});
    retVoid(ctx);
}
} // namespace fn_001c4c28

// ===== 0x1C4C48 Update_1C4C48 (was 001c4c48_Update_1C4C48.cpp) =====
// 0x1C4C48 Update_1C4C48(obj): runs 0x1B5830(obj); when +0x2E0 is set, hands the part at +0x2D0 a position (virtual
// method at vtable (+0x258) +0xD4, this adjusted by the short at +0xD0): obj+0x250 when +0x10 or +0x264 is set,
// else obj+0x260 when the low 24 bits of the doubleword there are not 0. v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_001c4c48 {
PS2X_DECOMP(0x1C4C48, Update_1C4C48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5830u, {});
    if (g.ld32(obj + 0x2E0u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t position;
    if (g.ld32(obj + 0x10u) != 0 || g.ld32(obj + 0x264u) != 0)
        position = obj + 0x250u;
    else
    {
        const uint64_t low = g.ld64(obj + 0x260u) & 0xFFFFFFull;
        setReg(ctx, 3, 0xFFFFFFu);
        setReg(ctx, 5, obj + 0x260u);
        if (low == 0)
        {
            ret(ctx, 0);
            return;
        }
        position = obj + 0x260u;
    }
    const uint32_t part = g.ld32(obj + 0x2D0u);
    const uint32_t vtable = g.ld32(part + 0x258u);
    setReg(ctx, 6, part);
    call(rdram, ctx, runtime, g.ld32(vtable + 0xD4u),
         {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0xD0u))), position});
    retVoid(ctx);
}
} // namespace fn_001c4c48

// ===== 0x1C4CE0 Event_1C4CE0 (was 001c4ce0_Event_1C4CE0.cpp) =====
// 0x1C4CE0 Event_1C4CE0(obj, kind): kinds other than 0, 6 and 7 go to the base 0x1AE9B0(obj, kind). Kind 0 with
// +0x2DC set goes to 0x1AE9B0(obj, 0). Otherwise: on = 0x1C4DB0(obj) ^ 1, 0x1C4E80(obj, on), 0x1C4F48(obj, on),
// and when the list at 0x6B43E0 is not the one at 0x701A70 and its first word is set, 0x1FF460(&{list, 0}).
#include "ps2x_decomp.h"
namespace fn_001c4ce0 {
PS2X_DECOMP(0x1C4CE0, Event_1C4CE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31)); // the prologue's saves (a callee gets frame.at(0))
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    const uint32_t obj = arg(ctx, 0);
    const uint64_t kind = reg64(ctx, 5);
    if (kind != 0 && kind != 6)
    {
        setReg(ctx, 2, 7);
        if (kind != 7)
        {
            call(rdram, ctx, runtime, 0x1AE9B0u, {obj});
            retVoid(ctx);
            return;
        }
    }
    const uint32_t started = g.ld32(obj + 0x2DCu);
    setReg(ctx, 2, started);
    if (started != 0 && kind == 0)
    {
        call(rdram, ctx, runtime, 0x1AE9B0u, {obj, 0u});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1C4DB0u, {obj});
    const uint64_t on = reg64(ctx, 2) ^ 1u; // xori on the whole register
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, on);
    call(rdram, ctx, runtime, 0x1C4E80u, {});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, on);
    call(rdram, ctx, runtime, 0x1C4F48u, {});
    const uint32_t list = g.ld32(0x6B43E0u);
    const uint32_t empty = g.ld32(0x701A70u);
    setReg(ctx, 3, list);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 2, empty);
    if (list == empty)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t first = g.ld32(list);
    setReg(ctx, 2, first);
    if (first == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(frame.at(0), list);
    g.st32(frame.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    retVoid(ctx);
}
} // namespace fn_001c4ce0

// ===== 0x1C4DB0 GetByKind2D8 (was 001c4db0_GetByKind2D8.cpp) =====
// 0x1C4DB0 GetByKind2D8(obj): by the kind at obj+0x2D8 (a jump table at 0x69E930): 0..7 -> the getter at
// 0x17F618 + kind * 0x10 (called with a0 = the jump target, as the game leaves it, and obj); 8 -> the word at
// (obj+0x44)+0x14C; anything else -> 0.
#include "ps2x_decomp.h"
namespace fn_001c4db0 {
PS2X_DECOMP(0x1C4DB0, GetByKind2D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x69E930u;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kind = g.ld32(obj + 0x2D8u);
    setReg64(ctx, 5, reg64(ctx, 4));
    if (kind >= 9)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, g.ld32(kTable + kind * 4u));
    if (kind == 8)
    {
        ret(ctx, g.ld32(g.ld32(obj + 0x44u) + 0x14Cu));
        return;
    }
    call(rdram, ctx, runtime, 0x17F618u + kind * 0x10u);
    retVoid(ctx);
}
} // namespace fn_001c4db0

// ===== 0x1C4E80 SetOption_1C4E80 (was 001c4e80_SetOption_1C4E80.cpp) =====
// 0x1C4E80 SetOption_1C4E80(obj, value): by option +0x2D8 (a jump table at 0x69E960): 0-7 hand the value to
// 0x17F758, 0x17F790, 0x17F7A0, 0x17F7B0, 0x17F7C0, 0x17F7D0, 0x17F820, 0x17F840; 8 stores it at (+0x44)+0x14C.
#include "ps2x_decomp.h"
namespace fn_001c4e80 {
PS2X_DECOMP(0x1C4E80, SetOption_1C4E80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    static const uint32_t kSetters[8] = {0x17F758u, 0x17F790u, 0x17F7A0u, 0x17F7B0u, 0x17F7C0u, 0x17F7D0u, 0x17F820u, 0x17F840u};
    const uint32_t option = g.ld32(obj + 0x2D8u);
    setReg(ctx, 6, obj);
    setReg(ctx, 3, option);
    setReg(ctx, 2, option < 9u ? 1u : 0x6A0000u);
    if (option >= 9u)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, (option << 2) + 0x69E960u);
    setReg(ctx, 2, 0x69E960u);
    setReg(ctx, 4, g.ld32((option << 2) + 0x69E960u));
    if (option == 8)
    {
        setReg(ctx, 2, g.ld32(obj + 0x44u));
        g.st32(g.ld32(obj + 0x44u) + 0x14Cu, value);
    }
    else
        call(rdram, ctx, runtime, kSetters[option], {value});
    retVoid(ctx);
}
} // namespace fn_001c4e80

// ===== 0x1C4F48 FormatLabel_1C4F48 (was 001c4f48_FormatLabel_1C4F48.cpp) =====
// 0x1C4F48 FormatLabel_1C4F48(obj, alt): the 256-byte text at obj+0x304 is cleared and formatted: with +0x2E4 set,
// 0x69E7F8 with (+0x2FC, alt ? +0x2F4 : +0x2F8, +0x300); otherwise 0x69E810 with (alt ? +0x2F4 : +0x2F8); then
// obj+0x2D0's method 0xC4 (vtable at +0x258) gets the text.
#include "ps2x_decomp.h"
namespace fn_001c4f48 {
PS2X_DECOMP(0x1C4F48, FormatLabel_1C4F48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t alt = reg64(ctx, 5);
    const uint32_t text = obj + 0x304u;
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x100u});
    const uint32_t pick = g.ld32(obj + (alt != 0 ? 0x2F4u : 0x2F8u));
    if (g.ld32(obj + 0x2E4u) != 0)
        call(rdram, ctx, runtime, 0x314E00u, {text, 0x69E7F8u, g.ld32(obj + 0x2FCu), pick, g.ld32(obj + 0x300u)});
    else
        call(rdram, ctx, runtime, 0x314E00u, {text, 0x69E810u, pick});
    const uint32_t label = g.ld32(obj + 0x2D0u);
    const uint32_t vt = g.ld32(label + 0x258u);
    call(rdram, ctx, runtime, g.ld32(vt + 0xC4u),
         {label + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xC0u)))), text, label});
    retVoid(ctx);
}
} // namespace fn_001c4f48

// ===== 0x1C5008 InitLabel_1C5008 (was 001c5008_InitLabel_1C5008.cpp) =====
// 0x1C5008 InitLabel_1C5008(label, cfg): 0x1B5448(label, cfg), clears +0x2D0/+0x2D4/+0x2D8, vtable +0x258 =
// 0x69EA28; reads the cfg's text 0x69EA18 into a cleared 0x80-byte buffer (0x197CB0(cfg, key, buf, 0x80)) and,
// when it is not empty, +0x2D4 = 0x197100(buf, -1). Returns label.
#include "ps2x_decomp.h"
namespace fn_001c5008 {
PS2X_DECOMP(0x1C5008, InitLabel_1C5008, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t label = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0xB0);
    g.st64(f.at(0x80u), reg64(ctx, 31)); // the prologue's saves (beyond the 0x40 bytes the calls see)
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0xA0u), q[0]);
        g.st64(f.at(0xA8u), q[1]);
        g.st64(f.at(0x90u), q[2]);
        g.st64(f.at(0x98u), q[3]);
    }
    call(rdram, ctx, runtime, 0x1B5448u, {label, cfg});
    g.st32(label + 0x2D0u, 0);
    g.st32(label + 0x2D4u, 0);
    g.st32(label + 0x2D8u, 0);
    g.st32(label + 0x258u, 0x69EA28u);
    const uint32_t buf = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69EA18u, buf, 0x80u});
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(buf)))));
    if (g.ld8(buf) != 0)
        g.st32(label + 0x2D4u, call(rdram, ctx, runtime, 0x197100u, {buf, 0xFFFFFFFFu}));
    setReg(ctx, 4, buf);
    ret(ctx, label);
}
} // namespace fn_001c5008

// ===== 0x1C5098 Dtor_69EA28 (was 001c5098_Dtor_69EA28.cpp) =====
// 0x1C5098 Dtor_69EA28(obj, flags): destructor of the class with vtable 0x69EA28 (+0x258): only the base destructor
// 0x1B5C88(obj, flags) runs (a tail call in all but name).
#include "ps2x_decomp.h"
namespace fn_001c5098 {
PS2X_DECOMP(0x1C5098, Dtor_69EA28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x258u, 0x69EA28u);
    setReg(ctx, 3, obj);
    call(rdram, ctx, runtime, 0x1B5C88u, {});
    retVoid(ctx);
}
} // namespace fn_001c5098

// ===== 0x1C50C0 Init_1C50C0 (was 001c50c0_Init_1C50C0.cpp) =====
// 0x1C50C0 Init_1C50C0(obj): runs 0x1B5D10(obj), stores 0x1B25F0(+0x44's, +0x2D4's) at +0x2D0 and 0x17F698() at
// +0x2D8, then runs 0x1C51D8(obj).
#include "ps2x_decomp.h"
namespace fn_001c50c0 {
PS2X_DECOMP(0x1C50C0, Init_1C50C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5D10u, {});
    g.st32(obj + 0x2D0u, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x2D4u)}));
    g.st32(obj + 0x2D8u, call(rdram, ctx, runtime, 0x17F698u, {}));
    call(rdram, ctx, runtime, 0x1C51D8u, {obj});
    retVoid(ctx);
}
} // namespace fn_001c50c0

// ===== 0x1C5108 Forward_1C5108 (was 001c5108_Forward_1C5108.cpp) =====
// 0x1C5108 Forward_1C5108(...): calls 0x1B5DE0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_001c5108 {
PS2X_DECOMP(0x1C5108, Forward_1C5108, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1B5DE0u, {});
    retVoid(ctx);
}
} // namespace fn_001c5108

// ===== 0x1C5128 HandleMessage_1C5128 (was 001c5128_HandleMessage_1C5128.cpp) =====
// 0x1C5128 HandleMessage_1C5128(obj, message): passes the message to the base handler 0x1AE9B0 first; message 6
// takes one off the count at +0x2D8, 7 adds one (all 64 bits compared), and either then runs 0x1C51A0(obj). v0 is
// what the game leaves (7 for other messages).
#include "ps2x_decomp.h"
namespace fn_001c5128 {
PS2X_DECOMP(0x1C5128, HandleMessage_1C5128, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t message = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AE9B0u, {});
    if (message != 6 && message != 7)
    {
        ret(ctx, 7);
        return;
    }
    g.st32(obj + 0x2D8u, g.ld32(obj + 0x2D8u) + (message == 6 ? 0xFFFFFFFFu : 1u));
    call(rdram, ctx, runtime, 0x1C51A0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001c5128

// ===== 0x1C51A0 Shutdown_1C51A0 (was 001c51a0_Shutdown_1C51A0.cpp) =====
// 0x1C51A0 Shutdown_1C51A0(obj): 0x1C5220(obj), 0x1C51D8(obj), then 0x17F878(obj+0x2D8).
#include "ps2x_decomp.h"
namespace fn_001c51a0 {
PS2X_DECOMP(0x1C51A0, Shutdown_1C51A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1C5220u, {obj});
    call(rdram, ctx, runtime, 0x1C51D8u, {obj});
    call(rdram, ctx, runtime, 0x17F878u, {g.ld32(obj + 0x2D8u)});
    retVoid(ctx);
}
} // namespace fn_001c51a0

// ===== 0x1C51D8 CallChildWithParam_2D0 (was 001c51d8_CallChildWithParam_2D0.cpp) =====
// 0x1C51D8 CallChildWithParam_2D0(obj): o = obj+0x2D0; o's method at (o+0x258)+0xE4 (this-offset the s16 at +0xE0)
// with (o + offset, the word at 0x339878 + (obj+0x2D8) * 4, o).
#include "ps2x_decomp.h"
namespace fn_001c51d8 {
PS2X_DECOMP(0x1C51D8, CallChildWithParam_2D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t o = g.ld32(obj + 0x2D0u);
    const uint32_t slot = (g.ld32(obj + 0x2D8u) << 2) + 0x339878u;
    const uint32_t cls = g.ld32(o + 0x258u);
    setReg(ctx, 6, o);
    setReg(ctx, 2, slot);
    setReg(ctx, 5, g.ld32(slot));
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0xE0u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0xE4u));
    retVoid(ctx);
}
} // namespace fn_001c51d8

// ===== 0x1C5220 WrapState2D8 (was 001c5220_WrapState2D8.cpp) =====
// 0x1C5220 WrapState2D8(obj): state = obj+0x2D8 (int): 5 or more goes back to 0 (returns 0); below 0 becomes 4;
// returns 4 whenever state was below 5, as in the game.
#include "ps2x_decomp.h"
namespace fn_001c5220 {
PS2X_DECOMP(0x1C5220, WrapState2D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x2D8u));
    if (state >= 5)
    {
        g.st32(obj + 0x2D8u, 0);
        ret(ctx, 0);
        return;
    }
    if (state < 0)
        g.st32(obj + 0x2D8u, 4);
    ret(ctx, 4);
}
} // namespace fn_001c5220

// ===== 0x1C5250 InitPanelObject_1C5250 (was 001c5250_InitPanelObject_1C5250.cpp) =====
// 0x1C5250 InitPanelObject_1C5250(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69EC50, sets
// +0x3B8 = 6 and +0x3E4 = 2, clears +0x3B4 .. +0x3E0, copies the 0x154-byte default block at 0x69EE30 to +0x260,
// looks up the five names under the keys listed at 0x3398C0 (0x206D58(name, 0)) into +0x284 + k*0x44 and the name
// under 0x69EC40 into +0x3D4, and creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x3B4. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
// The copy leaves its end pointers in a3 / t0 and the last two doublewords in t1 / t2.
#include "ps2x_decomp.h"
namespace fn_001c5250 {
PS2X_DECOMP(0x1C5250, InitPanelObject_1C5250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0xF0);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(0xE0u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0xE8u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x80u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    g.st32(obj + 0x258u, 0x69EC50u);
    g.st32(obj + 0x3B8u, 6);
    g.st32(obj + 0x3E4u, 2);
    g.st32(obj + 0x3B4u, 0);
    for (uint32_t off = 0x3BCu; off <= 0x3E0u; off += 4)
        g.st32(obj + off, 0);
    const uint32_t defaults = 0x69EE30u;
    for (uint32_t k = 0; k < 0x154u; k += 4)
        g.st32(obj + 0x260u + k, g.ld32(defaults + k));
    setReg(ctx, 7, obj + 0x3A0u);
    setReg(ctx, 8, defaults + 0x140u);
    setReg64(ctx, 9, g.ld64(defaults + 0x140u));
    setReg64(ctx, 10, g.ld64(defaults + 0x148u));
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    for (uint32_t k = 0; k < 5; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, g.ld32(0x3398C0u + k * 4u), name, 0x80u});
        if (static_cast<int8_t>(g.ld8(name)) != 0)
            g.st32(obj + 0x284u + k * 0x44u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    }
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69EC40u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x3D4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    g.st32(obj + 0x3B4u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    ret(ctx, obj);
}
} // namespace fn_001c5250

// ===== 0x1C5480 ResetSwitchPanel_1C5480 (was 001c5480_ResetSwitchPanel_1C5480.cpp) =====
// 0x1C5480 ResetSwitchPanel(panel): resets a switch panel. Clears +0x20 and syncs the switches (SyncSwitches_1C5728).
// With a sub-object +0x3CC it calls the sub-object's method at vtable +0x40 / +0x44 when +0x3C0 is set, else the one
// at +0x48 / +0x4C (this adjusted by the vtable's halfword). Then the switch block +0x44 gets the words +0x1E0..+0x1EC,
// +0xF4 and +0x2C set to 1, and either its 0x40 bytes at +0xF8 filled with 1 (memset 0x3124F4, when +0x3C0 is set) or
// its +0x1D0 set to 1. Returns what memset returned, or the block.
#include "ps2x_decomp.h"
namespace fn_001c5480 {
PS2X_DECOMP(0x1C5480, ResetSwitchPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    g.st32(panel + 0x20u, 0u);
    callAt(0x1C5728u); // SyncSwitches_1C5728 (panel)
    const uint32_t sub = g.ld32(panel + 0x3CCu);
    if (sub != 0)
    {
        const uint32_t vtable = g.ld32(sub + 0x34u);
        const uint32_t slot = g.ld32(panel + 0x3C0u) != 0 ? 0x40u : 0x48u;
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        setReg(ctx, 5, sub);
        setReg(ctx, 4, sub + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
        callAt(g.ld32(vtable + slot + 4u));
    }
    setReg(ctx, 6, 1u);
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(panel + 0x44u) + 4u * i + 0x1D0u, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0xF4u, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0x2Cu, 1u);
    if (g.ld32(panel + 0x3C0u) != 0)
    {
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, 0x40u);
        setReg(ctx, 4, g.ld32(panel + 0x44u) + 0xF8u);
        return finish(callAt(0x3124F4u)); // memset
    }
    const uint32_t block = g.ld32(panel + 0x44u);
    g.st32(block + 0x1D0u, 1u);
    return finish(block);
}
} // namespace fn_001c5480

// ===== 0x1C5550 HoldPanelResources_1C5550 (was 001c5550_HoldPanelResources_1C5550.cpp) =====
// 0x1C5550 HoldPanelResources(panel, hold): takes (hold set) or drops a hold on a panel's resources. After the
// children (ForEachChild6C_1AF2B8 with panel, hold) each of the five slots at +0x284 (0x44 apart: name, then the
// resource) and the name +0x3D4 (resource +0x3D0) with a name is looked up (FindResource_1B44D0), the answer stored,
// and a found resource's count +0x54 raised or lowered. The part +0x3B4, when set, is held too (Hold_1B6D90 with
// hold). Returns what the last call or count change left in v0.
#include "ps2x_decomp.h"
namespace fn_001c5550 {
PS2X_DECOMP(0x1C5550, HoldPanelResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0), hold = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{18, 0x20}, {19, 0x10}, {16, 0x40}, {17, 0x30}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    uint32_t v0 = callAt(0x1AF2B8u); // ForEachChild6C_1AF2B8 (panel, hold)
    // the resource named at nameAt into storeAt, its count moved by the hold
    const auto resolve = [&](uint32_t nameAt, uint32_t storeAt) {
        const uint32_t name = g.ld32(nameAt);
        if (name == 0)
            return;
        setReg(ctx, 4, name);
        const uint32_t res = callAt(0x1B44D0u); // FindResource_1B44D0
        v0 = res;
        g.st32(storeAt, res);
        if (res == 0)
            return;
        v0 = g.ld32(res + 0x54u) + (hold != 0 ? 1u : ~0u);
        g.st32(res + 0x54u, v0);
    };
    for (uint32_t i = 0; i < 5u; ++i)
        resolve(panel + 0x284u + 0x44u * i, panel + 0x288u + 0x44u * i);
    resolve(panel + 0x3D4u, panel + 0x3D0u);
    const uint32_t part = g.ld32(panel + 0x3B4u);
    if (part == 0)
        return finish(v0);
    setReg(ctx, 4, part);
    setReg(ctx, 5, hold);
    return finish(callAt(0x1B6D90u)); // Hold_1B6D90
}
} // namespace fn_001c5550

// ===== 0x1C5630 LoadSlots_1C5630 (was 001c5630_LoadSlots_1C5630.cpp) =====
// 0x1C5630 LoadSlots_1C5630(obj): the five 0x44-byte slots at obj+0x28C: +4, +8 and +0xC cleared, then +8 = +0xC = 1
// when 0x190E98(*0x338B2C, slot+0x10) finds it, and +0 = 0; h = 0x1F48D0(), and when set, v = 0x1F4F58(h,
// *0x339898, 0), and when set, 0x1F4D20(v, the word k at 0x3398A0, slot).
// The prologue's register saves (callees can see this stack).
#include "ps2x_decomp.h"
namespace fn_001c5630 {
PS2X_DECOMP(0x1C5630, LoadSlots_1C5630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0xA0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        for (uint32_t k = 0; k < 8; ++k) // s0 .. s7 at 0x90 down to 0x20
        {
            g.st64(f.at(0x90u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0x98u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x10u), q[16]);
        g.st64(f.at(0x18u), q[17]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    for (uint32_t k = 0; k < 5; ++k)
    {
        const uint32_t slot = obj + 0x28Cu + k * 0x44u;
        g.st32(slot + 4u, 0);
        g.st32(slot + 0xCu, 0);
        g.st32(slot + 8u, 0);
        if (call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), g.ld32(slot + 0x10u)}) != 0)
        {
            g.st32(slot + 8u, 1);
            g.st32(slot + 0xCu, 1);
        }
        g.st32(slot, 0);
        const uint32_t name = g.ld32(0x339898u), part = g.ld32(0x3398A0u + k * 4u);
        const uint32_t h = call(rdram, ctx, runtime, 0x1F48D0u, {});
        setReg(ctx, 4, h);
        if (h == 0)
            continue;
        const uint32_t v = call(rdram, ctx, runtime, 0x1F4F58u, {h, name, 0});
        setReg(ctx, 4, v);
        if (v != 0)
            call(rdram, ctx, runtime, 0x1F4D20u, {v, part, slot});
    }
    retVoid(ctx);
}
} // namespace fn_001c5630

// ===== 0x1C5728 SyncSwitches_1C5728 (was 001c5728_SyncSwitches_1C5728.cpp) =====
// 0x1C5728 SyncSwitches_1C5728(obj): for each of the five switches (0x44 bytes from +0x28C): an active one (+0x28C
// set) runs its event *(+0x29C) with 0x190758(*0x338B2C, event) when +0x294 is set and sets the flag *(0x3398A0 +
// index * 4) of the record *0x339898 (0x1F48D0, 0x1F4F58(.., record, 1), 0x1F4BB8(.., flag, 1)). An inactive one
// reads that flag (0x1F4F58(.., record, 0), 0x1F4D20(.., flag, &value)); unless +0x294 is set, a set flag runs
// 0x18DBA8(*0x338B2C, +0x2A0, event, 0, 0) and clears it again (0x1F4BB8(.., flag, 0)). Returns 0. The function
// list runs this entry on into the next functions; only this first function is written here.
// each handle lookup is followed by `daddu a0, v0` in its branch delay slot, so a0 keeps the result
// writes the switch's flag in the save record (1F48D0 -> record handle -> flag); a0 left as given
#include "ps2x_decomp.h"
namespace fn_001c5728 {
PS2X_DECOMP(0x1C5728, SyncSwitches_1C5728, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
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
    }
    const uint32_t scene = 0x338B2Cu, recordPtr = 0x339898u, flags = 0x3398A0u;
    auto keepV0InA0 = [&]() { setReg64(ctx, 4, reg64(ctx, 2)); };
    auto writeFlag = [&](uint32_t flag, uint32_t value, bool a0IsScene)
    {
        const uint32_t record = g.ld32(recordPtr);
        const uint32_t handle = a0IsScene ? call(rdram, ctx, runtime, 0x1F48D0u, {g.ld32(scene)}) : call(rdram, ctx, runtime, 0x1F48D0u, {});
        keepV0InA0();
        if (handle == 0)
            return;
        const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {handle, record, 1});
        keepV0InA0();
        if (entry != 0)
            call(rdram, ctx, runtime, 0x1F4BB8u, {entry, flag, value});
    };
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t sw = obj + i * 0x44u;
        const uint32_t flag = g.ld32(flags + i * 4u);
        if (g.ld32(sw + 0x28Cu) != 0)
        {
            bool calledEvent = false;
            if (g.ld32(sw + 0x294u) != 0)
            {
                call(rdram, ctx, runtime, 0x190758u, {g.ld32(scene), g.ld32(sw + 0x29Cu)});
                calledEvent = true;
            }
            writeFlag(flag, 1, !calledEvent);
            continue;
        }
        g.st32(f.at(0), 0);
        const uint32_t record = g.ld32(recordPtr);
        const uint32_t handle = call(rdram, ctx, runtime, 0x1F48D0u, {});
        keepV0InA0();
        if (handle != 0)
        {
            const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {handle, record, 0});
            keepV0InA0();
            if (entry != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {entry, flag, f.at(0)});
        }
        if (g.ld32(sw + 0x294u) != 0 || g.ld32(f.at(0)) == 0)
            continue;
        call(rdram, ctx, runtime, 0x18DBA8u, {g.ld32(scene), g.ld32(sw + 0x2A0u), g.ld32(sw + 0x29Cu), 0, 0});
        const uint32_t record2 = g.ld32(recordPtr);
        const uint32_t handle2 = call(rdram, ctx, runtime, 0x1F48D0u, {});
        keepV0InA0();
        if (handle2 == 0)
            continue;
        const uint32_t entry2 = call(rdram, ctx, runtime, 0x1F4F58u, {handle2, record2, 1});
        keepV0InA0();
        if (entry2 != 0)
            call(rdram, ctx, runtime, 0x1F4BB8u, {entry2, flag, 0});
    }
    ret(ctx, 0);
}
} // namespace fn_001c5728

// ===== 0x1C58B8 DrawSlotMenu_1C58B8 (was 001c58b8_DrawSlotMenu_1C58B8.cpp) =====
// 0x1C58B8 DrawSlotMenu_1C58B8(menu, view): draws a menu of five slots (0x44 bytes each from +0x264), the last one
// first. A slot not hidden (+0x290 == 0) submits its texture (+0x288) and builds a quad (SetSpriteQuad_1B38A8 with
// sprite 0x69ED78, scale 1 / view+0x80) from its picked rectangle (+0x274..+0x280, when +0x28C is set) or else its
// normal one (+0x264..+0x270, when +0x298 is set); the quad is sent (CallHook730FF8_4) either way. Then, when a
// slot is held (+0x3BC) and it is not slot 6 (+0x3B8), the held slot's texture is drawn centred on the marker
// +0x3B4 at its damped size (DampFloats_1B22E8); with +0x3C0 the cursor texture +0x3D0 is drawn over the menu's own
// quad (+0..+0xC). The marker is drawn (DrawMarker_1B6E38) and, with a caption (+0x3C8) and a current text entry for
// owner+0x144, caption +0x3DC (mode +0x3E4 0) or +0x3E0 (mode 1) is printed at (?, [0x3398D4], 512, 10) in size
// [0x3398D8] (ApplyWithTag with font 0x69ED80, 1).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c58b8 {
PS2X_DECOMP(0x1C58B8, DrawSlotMenu_1C58B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1C0);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x160}, {22, 0x130}, {18, 0x170}, {20, 0x150}, {21, 0x140}, {16, 0x190}, {17, 0x180}};
    const uint64_t menuReg = reg64(ctx, 4), viewReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0x1B0u), ctx->f[22]);
    g.stf(frame.at(0x1A8u), ctx->f[21]);
    g.stf(frame.at(0x1A0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x120u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t sprite = 0x69ED78u;
    setReg64(ctx, 19, menuReg);
    setReg64(ctx, 22, viewReg);
    setReg(ctx, 18, 4u);
    setReg(ctx, 20, 0x6A0000u);
    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    ctx->f[21] = 0.0f;
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[0] = 1.0f;
    setReg(ctx, 2, 0x730000u);
    ctx->f[1] = g.ldf(view + 0x80u);
    setReg(ctx, 21, 0x730FC8u);
    ctx->f[20] = 1.0f;
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[22] = scale;

    // a quad from the four words at rect (x, y, w, h as integers), with sprite 0x69ED78 and mode 1
    const auto setQuadFromInts = [&](uint32_t entry, uint32_t rect) {
        ctx->f[16] = g.ldf(0x730FE0u);
        setReg(ctx, 5, entry);
        ctx->f[12] = cvtsw(static_cast<int32_t>(g.ld32(rect)));
        ctx->f[14] = cvtsw(static_cast<int32_t>(g.ld32(rect + 8u)));
        setReg(ctx, 6, entry);
        ctx->f[13] = cvtsw(static_cast<int32_t>(g.ld32(rect + 4u)));
        setReg(ctx, 4, quad);
        g.stf(sp, 1.0f);
        ctx->f[17] = scale;
        setReg(ctx, 5, sprite);
        ctx->f[18] = 0.0f;
        ctx->f[15] = cvtsw(static_cast<int32_t>(g.ld32(rect + 0xCu)));
        ctx->f[19] = 0.0f;
        g.stf(sp + 8u, 1.0f);
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
    };

    for (int32_t slot = 4; slot >= 0; --slot)
    {
        setReg(ctx, 2, 0x44u);
        const uint32_t off = mult(static_cast<uint32_t>(slot), 0x44u);
        setReg(ctx, 16, off);
        const uint32_t entry = menu + off;
        setReg(ctx, 3, entry);
        setReg(ctx, 2, g.ld32(entry + 0x290u));
        if (g.ld32(entry + 0x290u) == 0)
        {
            setReg(ctx, 2, entry);
            setReg(ctx, 4, g.ld32(entry + 0x288u));
            callAt(0x1B4010u); // Submit_1B4010(texture)
            setReg(ctx, 17, quad);
            setReg(ctx, 5, 0u);
            setReg(ctx, 4, quad);
            setReg(ctx, 6, 0x100u);
            callAt(0x3124F4u); // memset(quad, 0, 0x100)
            setReg(ctx, 3, entry);
            setReg(ctx, 2, g.ld32(entry + 0x28Cu));
            if (g.ld32(entry + 0x28Cu) != 0)
            {
                setReg(ctx, 2, entry);
                setQuadFromInts(entry, entry + 0x274u);
            }
            else
            {
                setReg(ctx, 2, entry);
                setReg(ctx, 3, g.ld32(entry + 0x298u));
                setReg(ctx, 5, entry);
                if (g.ld32(entry + 0x298u) != 0)
                {
                    setReg(ctx, 3, entry);
                    setQuadFromInts(entry, entry + 0x264u);
                }
            }
            setReg(ctx, 4, quad);
            setReg(ctx, 5, 4u);
            callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
        }
        setReg(ctx, 18, static_cast<uint32_t>(slot - 1));
    }
    setReg(ctx, 2, 0x44u);

    setReg(ctx, 2, g.ld32(menu + 0x3BCu));
    if (g.ld32(menu + 0x3BCu) != 0)
    {
        const uint32_t which = g.ld32(menu + 0x3B8u);
        setReg(ctx, 3, which);
        setReg(ctx, 2, which ^ 6u);
        setReg(ctx, 16, 0x44u);
        if (which != 6u)
        {
            const uint32_t off = mult(which, 0x44u);
            setReg(ctx, 4, off);
            setReg(ctx, 2, off + menu);
            setReg(ctx, 4, g.ld32(off + menu + 0x288u));
            callAt(0x1B4010u); // Submit_1B4010(held slot's texture)
            setReg(ctx, 17, quad);
            const uint32_t marker = g.ld32(menu + 0x3B4u);
            setReg(ctx, 18, marker);
            setReg(ctx, 6, 0x100u);
            setReg(ctx, 4, quad);
            setReg(ctx, 5, 0u);
            callAt(0x3124F4u); // memset(quad, 0, 0x100)
            const uint32_t off2 = mult(g.ld32(menu + 0x3B8u), 0x44u);
            setReg(ctx, 5, sp + 0x114u);
            setReg(ctx, 4, sp + 0x110u);
            const uint32_t slotAt = menu + off2;
            setReg(ctx, 2, slotAt);
            setReg(ctx, 3, slotAt);
            ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(slotAt + 0x280u)));
            ctx->f[0] = cvtsw(static_cast<int32_t>(g.ld32(slotAt + 0x27Cu)));
            g.stf(sp + 0x114u, ctx->f[1]);
            g.stf(sp + 0x110u, ctx->f[0]);
            callAt(0x1B3748u); // DampFloats_1B22E8(&w, &h)
            const float w = g.ldf(sp + 0x110u), h = g.ldf(sp + 0x114u);
            setReg(ctx, 2, 0x730000u);
            setReg(ctx, 1, 0x3F000000u);
            ctx->f[0] = 0.5f;
            ctx->f[15] = h;
            ctx->f[14] = w;
            const float halfW = mul_s(w, 0.5f);
            ctx->f[3] = g.ldf(marker + 4u);
            const float halfH = mul_s(h, 0.5f);
            ctx->f[2] = g.ldf(marker);
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[1] = 1.0f;
            setReg(ctx, 5, sprite);
            ctx->f[18] = 0.0f;
            setReg(ctx, 4, quad);
            ctx->f[13] = sub_s(ctx->f[3], halfH);
            ctx->f[16] = g.ldf(0x730FE0u);
            ctx->f[12] = sub_s(ctx->f[2], halfW);
            g.stf(sp + 8u, 1.0f);
            g.stf(sp, 1.0f);
            ctx->f[17] = scale;
            ctx->f[19] = 0.0f;
            setReg(ctx, 6, 0u);
            callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 0)
            setReg(ctx, 4, quad);
            setReg(ctx, 5, 4u);
            callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
        }
    }
    setReg(ctx, 2, g.ld32(menu + 0x3C0u));
    if (g.ld32(menu + 0x3C0u) != 0)
    {
        setReg(ctx, 4, g.ld32(menu + 0x3D0u));
        callAt(0x1B4010u); // Submit_1B4010(cursor texture)
        setReg(ctx, 16, quad);
        setReg(ctx, 5, 0u);
        setReg(ctx, 4, quad);
        setReg(ctx, 6, 0x100u);
        callAt(0x3124F4u); // memset(quad, 0, 0x100)
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 1.0f;
        setReg(ctx, 2, 0x730000u);
        ctx->f[18] = 0.0f;
        ctx->f[12] = g.ldf(menu);
        setReg(ctx, 5, sprite);
        ctx->f[13] = g.ldf(menu + 4u);
        setReg(ctx, 4, quad);
        ctx->f[14] = g.ldf(menu + 8u);
        ctx->f[17] = scale;
        ctx->f[15] = g.ldf(menu + 0xCu);
        ctx->f[19] = 0.0f;
        ctx->f[16] = g.ldf(0x730FE0u);
        setReg(ctx, 6, 1u);
        g.stf(sp + 8u, 1.0f);
        g.stf(sp, 1.0f);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    }
    setReg(ctx, 4, g.ld32(menu + 0x3B4u));
    setReg64(ctx, 5, viewReg);
    callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)

    setReg(ctx, 2, g.ld32(menu + 0x3C8u));
    setReg(ctx, 4, sp + 0x20u);
    if (g.ld32(menu + 0x3C8u) != 0)
    {
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x10u);
        callAt(0x3124F4u); // memset(place, 0, 16)
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 1, 0x44000000u);
        ctx->f[1] = 512.0f;
        ctx->f[0] = g.ldf(0x3398D4u);
        setReg(ctx, 16, quad);
        setReg(ctx, 1, 0x41200000u);
        ctx->f[2] = 10.0f;
        g.stf(sp + 0x24u, ctx->f[0]);
        g.stf(sp + 0x28u, 512.0f);
        g.stf(sp + 0x2Cu, 10.0f);
        const uint32_t owner = g.ld32(menu + 0x44u);
        setReg(ctx, 2, owner);
        const uint64_t a = g.ldu64(sp + 0x20u), b = g.ldu64(sp + 0x28u);
        setReg64(ctx, 5, a);
        setReg64(ctx, 6, b);
        g.stu64(sp + 0x10u, a);
        g.stu64(sp + 0x18u, b);
        setReg(ctx, 4, g.ld32(owner + 0x144u));
        callAt(0x216EA0u); // GetCurrent702D34(owner+0x144)
        const uint64_t entryReg = reg64(ctx, 2);
        setReg64(ctx, 4, entryReg);
        if (entryReg != 0)
        {
            const uint32_t mode = g.ld32(menu + 0x3E4u);
            setReg(ctx, 3, mode);
            setReg(ctx, 2, 1u);
            if (mode == 0 || mode == 1u)
            {
                setReg(ctx, 2, 0x340000u);
                setReg(ctx, 7, 0x6A0000u);
                setReg(ctx, 5, g.ld32(menu + (mode == 0 ? 0x3DCu : 0x3E0u)));
                setReg(ctx, 6, quad);
                ctx->f[12] = g.ldf(0x3398D8u);
                setReg(ctx, 7, 0x69ED80u);
                setReg(ctx, 8, 1u);
                callAt(0x2173B0u); // ApplyWithTag(entry, caption, place, font, 1, size)
            }
            else
                setReg(ctx, 2, 0x340000u);
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x120u)), 8);
    ctx->f[22] = g.ldf(frame.at(0x1B0u));
    ctx->f[21] = g.ldf(frame.at(0x1A8u));
    ctx->f[20] = g.ldf(frame.at(0x1A0u));
    retVoid(ctx);
}
} // namespace fn_001c58b8

// ===== 0x1C5CB8 ScrollSlotMenu_1C5CB8 (was 001c5cb8_ScrollSlotMenu_1C5CB8.cpp) =====
// 0x1C5CB8 ScrollSlotMenu_1C5CB8(menu, step, amount f12): input of the slot menu drawn by DrawSlotMenu_1C58B8 (five
// slots of 0x44 bytes: rectangles +0x264 (normal) and +0x274 (picked), picked +0x28C, hidden +0x290, shown +0x298;
// held +0x3BC with slot +0x3B8, 6 for none; marker +0x3B4; part +0x3CC told through its method +0x50).
// - Step 0 with the cursor off (+0x3C0 == 0): a pending caption (+0x3C8) is closed instead (+0x3C8 = 0, mode +0x3E4
//   = 2). With nothing held, the first slot (in order) that is shown and not hidden, or picked and not hidden, whose
//   damped rectangle (DampFloats4_1B22E8) holds the marker (Call1B70F0IfSet) is taken: it becomes hidden and held
//   and the part is told 0; a picked one is only taken when CanStart_1C6398(menu, slot, 0) allows it (it is then
//   un-picked), else the part is told 3 and the search goes on. With a slot held: when the marker is within reach
//   of the slot's place (table 0x69EF88, 12 bytes: x, y, reach; DampPair_1B22E8, V2dLength24EAD0) and
//   CanStart(menu, slot, 1) allows it, the slot is placed (picked, not hidden, nothing held) and StartWhenAllSet
//   decides; when that does not start, the part is told 2. Otherwise, when the marker is below y 195 the slot is put
//   back (shown, not picked or hidden, nothing held, part told 1), else the part is told 3.
// - Steps 1 and 3 with a slot held and no caption put the slot back the same way (part told 1); step 1 then ends.
// - Other steps (and step 0 with the cursor on) scroll the marker (Scroll_1B6F20(marker, step, amount)).
// Unless a caption is up, the step then goes to the slot (UseSlot_1AE9B0(menu, step, amount)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c5cb8 {
PS2X_DECOMP(0x1C5CB8, ScrollSlotMenu_1C5CB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t menuReg = reg64(ctx, 4), stepReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xC0);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x80}, {22, 0x40}, {16, 0xA0}, {17, 0x90}, {19, 0x70}, {20, 0x60}, {21, 0x50}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xB0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg64(ctx, 18, menuReg);
    setReg64(ctx, 22, stepReg);
    ctx->f[20] = amount;
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t places = 0x69EF88u;

    // tells the part +0x3CC (its method +0x50) with a1 = what
    const auto tellPart = [&](uint32_t what) {
        const uint32_t part = g.ld32(menu + 0x3CCu);
        setReg(ctx, 6, part);
        setReg(ctx, 5, what);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u));
    };
    // unless a caption is up, the step goes to the slot
    const auto useSlot = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x3C8u));
        if (g.ld32(menu + 0x3C8u) != 0)
            return;
        setReg64(ctx, 4, menuReg);
        setReg64(ctx, 5, stepReg);
        ctx->f[12] = amount;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step, amount)
    };
    // puts the held slot back: shown, not picked or hidden, nothing held (a1 = 1 for the part)
    const auto putBack = [&](bool s0IsOne) {
        const uint32_t off = mult(g.ld32(menu + 0x3B8u), 0x44u);
        setReg(ctx, 2, off);
        if (s0IsOne)
            setReg(ctx, 16, 1u);
        setReg(ctx, 7, 6u);
        setReg(ctx, 5, 1u);
        const uint32_t at = menu + off;
        setReg(ctx, 3, at);
        g.st32(at + 0x28Cu, 0u);
        setReg(ctx, 2, at);
        g.st32(at + 0x290u, 0u);
        g.st32(menu + 0x3BCu, 0u);
        const uint32_t off2 = mult(g.ld32(menu + 0x3B8u), 0x44u);
        setReg(ctx, 3, off2);
        setReg(ctx, 2, off2 + menu);
        g.st32(off2 + menu + 0x298u, 1u);
        g.st32(menu + 0x3B8u, 6u);
    };
    // the damped rectangle (four ints at rect) at sp, and whether it holds the marker
    const auto rectHoldsMarker = [&](uint32_t entry, uint32_t rect) {
        setReg(ctx, 4, sp + 0x10u);
        setReg(ctx, 6, 0x10u);
        setReg(ctx, 5, 0u);
        callAt(0x3124F4u); // memset(rect, 0, 16)
        setReg(ctx, 3, entry);
        setReg(ctx, 4, sp);
        setReg(ctx, 2, entry);
        const float x = cvtsw(static_cast<int32_t>(g.ld32(rect)));
        setReg(ctx, 6, entry);
        setReg(ctx, 7, entry);
        const float w = cvtsw(static_cast<int32_t>(g.ld32(rect + 8u)));
        setReg(ctx, 5, sp + 4u);
        const float h = cvtsw(static_cast<int32_t>(g.ld32(rect + 0xCu)));
        setReg(ctx, 6, sp + 8u);
        const float y = cvtsw(static_cast<int32_t>(g.ld32(rect + 4u)));
        ctx->f[3] = x, ctx->f[2] = w, ctx->f[0] = h, ctx->f[1] = y;
        g.stf(sp + 0x10u, x);
        g.stf(sp + 0x18u, w);
        g.stf(sp + 0x14u, y);
        g.stf(sp + 0x1Cu, h);
        const uint64_t first = g.ldu64(sp + 0x10u), second = g.ldu64(sp + 0x18u);
        setReg64(ctx, 2, first);
        setReg64(ctx, 3, second);
        g.stu64(sp, first);
        g.stu64(sp + 8u, second);
        setReg(ctx, 7, sp + 0xCu);
        callAt(0x1B3680u); // DampFloats4_1B22E8(&x, &y, &w, &h)
        setReg(ctx, 4, g.ld32(menu + 0x3B4u));
        setReg(ctx, 5, sp);
        return callAt(0x1B70C8u) != 0; // Call1B70F0IfSet(marker, rect)
    };
    // takes slot i: hidden and held, part told 0
    const auto take = [&](uint32_t i, uint32_t hiddenAt) {
        setReg(ctx, 2, 1u);
        setReg(ctx, 5, 0u);
        g.st32(hiddenAt, 1u);
        g.st32(menu + 0x3BCu, 1u);
        g.st32(menu + 0x3B8u, i);
    };

    const uint32_t step = static_cast<uint32_t>(stepReg);
    const auto other = [&](uint32_t a0) { // steps other than 0 (and step 0 with the cursor on)
        setReg(ctx, 4, a0);
        setReg(ctx, 3, 0u);
        bool back = false;
        if (step == 1u || (setReg(ctx, 2, 3u), step == 3u))
        {
            const uint32_t held = g.ld32(menu + 0x3B8u);
            setReg(ctx, 2, held ^ 6u);
            if (held != 6u)
            {
                const uint32_t caption = g.ld32(menu + 0x3C8u);
                setReg(ctx, 2, caption);
                setReg(ctx, 3, caption != 0 ? 0u : 1u);
                back = caption == 0;
            }
        }
        setReg(ctx, 4, 0x44u);
        if (!back)
        {
            setReg(ctx, 2, g.ld32(menu + 0x3C8u));
            if (g.ld32(menu + 0x3C8u) != 0)
                return;
            setReg(ctx, 4, g.ld32(menu + 0x3B4u));
            setReg64(ctx, 5, stepReg);
            ctx->f[12] = amount;
            callAt(0x1B6F20u); // Scroll_1B6F20(marker, step, amount)
            useSlot();
            return;
        }
        putBack(true);
        tellPart(1u);
        if (step == 1u)
            return;
        useSlot();
    };

    const auto body = [&]() {
        if (step != 0)
        {
            other(1u);
            return;
        }
        setReg(ctx, 2, g.ld32(menu + 0x3C0u));
        if (g.ld32(menu + 0x3C0u) != 0)
        {
            other(1u);
            return;
        }
        setReg(ctx, 2, g.ld32(menu + 0x3C8u));
        if (g.ld32(menu + 0x3C8u) != 0)
        {
            setReg(ctx, 2, 2u);
            g.st32(menu + 0x3C8u, 0u);
            g.st32(menu + 0x3E4u, 2u);
            return;
        }
        setReg(ctx, 2, 2u);
        setReg(ctx, 2, g.ld32(menu + 0x3BCu));
        setReg(ctx, 4, sp);
        if (g.ld32(menu + 0x3BCu) == 0)
        {
            // nothing held: look for a slot under the marker
            for (uint32_t i = 0; i < 5; ++i)
            {
                const uint32_t off = 0x44u * i, entry = menu + off;
                const uint32_t pickedAt = menu + 0x28Cu + off, hiddenAt = menu + 0x290u + off;
                setReg(ctx, 20, i);
                setReg(ctx, 19, pickedAt);
                setReg(ctx, 21, pickedAt);
                setReg(ctx, 16, off);
                setReg(ctx, 17, hiddenAt);
                const uint32_t picked = g.ld32(pickedAt);
                setReg(ctx, 2, picked);
                if (picked == 0)
                {
                    setReg(ctx, 2, g.ld32(hiddenAt));
                    if (g.ld32(hiddenAt) != 0)
                    {
                        setReg(ctx, 2, g.ld32(pickedAt));
                        continue;
                    }
                    setReg(ctx, 2, entry);
                    setReg(ctx, 3, g.ld32(entry + 0x298u));
                    setReg(ctx, 4, sp + 0x10u);
                    if (g.ld32(entry + 0x298u) == 0)
                    {
                        setReg(ctx, 2, g.ld32(pickedAt));
                        continue;
                    }
                    const bool holds = rectHoldsMarker(entry, entry + 0x264u);
                    setReg(ctx, 2, 1u);
                    if (holds)
                    {
                        take(i, hiddenAt);
                        tellPart(0u);
                        return;
                    }
                    continue;
                }
                setReg(ctx, 2, g.ld32(hiddenAt));
                if (g.ld32(hiddenAt) != 0)
                    continue;
                const bool holds = rectHoldsMarker(entry, entry + 0x274u);
                setReg(ctx, 5, i);
                if (!holds)
                    continue;
                setReg64(ctx, 4, menuReg);
                setReg(ctx, 6, 0u);
                const uint64_t can = callAt(0x1C6398u); // CanStart_1C6398(menu, slot, 0)
                setReg(ctx, 5, 3u);
                if (can != 0)
                {
                    take(i, hiddenAt);
                    g.st32(pickedAt, 0u);
                    tellPart(0u);
                    return;
                }
                tellPart(3u);
            }
            setReg(ctx, 20, 5u);
            setReg(ctx, 19, menu + 0x28Cu + 0x154u);
            setReg(ctx, 21, menu + 0x28Cu + 0x154u);
            setReg(ctx, 16, 0x154u);
            setReg(ctx, 17, menu + 0x290u + 0x154u);
            useSlot();
            return;
        }

        // a slot is held: place it, put it back or keep it
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 8u);
        setReg(ctx, 17, 0xCu);
        callAt(0x3124F4u); // memset(delta, 0, 8)
        const uint32_t place = mult(g.ld32(menu + 0x3B8u), 0xCu) + places;
        setReg(ctx, 16, places);
        setReg(ctx, 3, place);
        g.stu64(sp + 0x20u, g.ldu64(place));
        const uint64_t lo = g.ld32(sp + 0x20u), hi = g.ld32(sp + 0x24u);
        setReg64(ctx, 2, lo);
        setReg64(ctx, 4, hi << 32 | lo);
        callAt(0x1B37C0u); // DampPair_1B22E8(x, y as one 64-bit value)
        const uint64_t pair = reg64(ctx, 2);
        setReg64(ctx, 3, pair & 0xFFFFFFFFu);
        setReg64(ctx, 2, pair >> 32);
        g.st32(sp + 0x10u, static_cast<uint32_t>(pair));
        g.st32(sp + 0x14u, static_cast<uint32_t>(pair >> 32));
        const uint32_t marker = g.ld32(menu + 0x3B4u);
        setReg(ctx, 2, marker);
        ctx->f[2] = g.ldf(sp + 0x14u);
        ctx->f[1] = sub_s(g.ldf(marker), g.ldf(sp + 0x10u));
        g.stf(sp, ctx->f[1]);
        ctx->f[0] = sub_s(g.ldf(marker + 4u), ctx->f[2]);
        g.stf(sp + 4u, ctx->f[0]);
        setReg(ctx, 4, sp);
        callAt(0x24EAD0u); // V2dLength24EAD0
        const uint32_t held = g.ld32(menu + 0x3B8u);
        setReg(ctx, 5, held);
        const uint32_t heldPlace = mult(held, 0xCu) + places;
        setReg(ctx, 2, heldPlace - places);
        setReg(ctx, 17, heldPlace);
        ctx->f[1] = g.ldf(heldPlace + 8u);
        setReg64(ctx, 4, menuReg);
        if (lt_s(ctx->f[0], ctx->f[1]))
        {
            setReg(ctx, 6, 1u);
            const uint64_t can = callAt(0x1C6398u); // CanStart_1C6398(menu, slot, 1)
            setReg(ctx, 3, 0x44u);
            if (can != 0)
            {
                const uint32_t off = mult(g.ld32(menu + 0x3B8u), 0x44u);
                setReg(ctx, 5, 1u);
                setReg(ctx, 6, 6u);
                setReg(ctx, 4, off);
                setReg(ctx, 2, off + menu);
                g.st32(off + menu + 0x290u, 0u);
                setReg64(ctx, 4, menuReg);
                g.st32(menu + 0x3BCu, 0u);
                const uint32_t off2 = mult(g.ld32(menu + 0x3B8u), 0x44u);
                setReg(ctx, 7, off2);
                setReg(ctx, 2, off2 + menu);
                g.st32(off2 + menu + 0x28Cu, 1u);
                g.st32(menu + 0x3B8u, 6u);
                if (callAt(0x1C6418u) == 0) // StartWhenAllSet_1C6418(menu)
                    tellPart(2u);
                useSlot();
                return;
            }
        }
        const uint32_t marker2 = g.ld32(menu + 0x3B4u);
        setReg(ctx, 2, marker2);
        setReg(ctx, 1, 0x43430000u);
        ctx->f[1] = 195.0f;
        ctx->f[0] = g.ldf(marker2 + 4u);
        setReg(ctx, 4, 0x44u);
        if (lt_s(195.0f, ctx->f[0]))
        {
            const uint32_t off = mult(g.ld32(menu + 0x3B8u), 0x44u);
            setReg(ctx, 6, 1u);
            setReg(ctx, 7, 6u);
            setReg(ctx, 2, off);
            setReg(ctx, 5, 1u);
            const uint32_t at = menu + off;
            setReg(ctx, 3, at);
            g.st32(at + 0x28Cu, 0u);
            setReg(ctx, 2, at);
            g.st32(at + 0x290u, 0u);
            g.st32(menu + 0x3BCu, 0u);
            const uint32_t off2 = mult(g.ld32(menu + 0x3B8u), 0x44u);
            setReg(ctx, 3, off2);
            setReg(ctx, 2, off2 + menu);
            g.st32(off2 + menu + 0x298u, 1u);
            g.st32(menu + 0x3B8u, 6u);
            tellPart(1u);
            return;
        }
        tellPart(3u);
        useSlot();
    };
    body();

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xB0u));
    retVoid(ctx);
}
} // namespace fn_001c5cb8

// ===== 0x1C61D0 Dtor_69EC50 (was 001c61d0_Dtor_69EC50.cpp) =====
// 0x1C61D0 Dtor_69EC50(obj, flags): destructor of the class with vtable 0x69EC50 (+0x258): the five buffers at
// +0x284 (0x44 apart) are freed (0x2022E0), the sound at +0x3B4 deleted (0x1B6D68(sound, 3)) and the name at
// +0x3D4 freed, each then cleared; then the base destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001c61d0 {
PS2X_DECOMP(0x1C61D0, Dtor_69EC50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69EC50u);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t slot = obj + 0x284u + 0x44u * i;
        if (g.ld32(slot) == 0)
            continue;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
        g.st32(slot, 0);
    }
    if (g.ld32(obj + 0x3B4u) != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {g.ld32(obj + 0x3B4u), 3u});
        g.st32(obj + 0x3B4u, 0);
    }
    if (g.ld32(obj + 0x3D4u) != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x3D4u)});
        g.st32(obj + 0x3D4u, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
} // namespace fn_001c61d0

// ===== 0x1C6280 Stop_1C6280 (was 001c6280_Stop_1C6280.cpp) =====
// 0x1C6280 Stop_1C6280(obj): runs 0x1AEF80(obj), stops the sound at +0x3B4 (0x1B6DF0), runs 0x1C5630(obj), clears
// the flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0) and obj's +0x3D8, +0x3C8, +0x3C4, +0x3C0,
// +0x3BC, then sets +0x3DC / +0x3E0 to 0x1F3648(word 0x3398DC / 0x3398E0, 0).
#include "ps2x_decomp.h"
namespace fn_001c6280 {
PS2X_DECOMP(0x1C6280, Stop_1C6280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    call(rdram, ctx, runtime, 0x1B6DF0u, {g.ld32(obj + 0x3B4u)});
    call(rdram, ctx, runtime, 0x1C5630u, {obj});
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 0);
    for (uint32_t o : {0x3D8u, 0x3C8u, 0x3C4u, 0x3C0u, 0x3BCu})
        g.st32(obj + o, 0);
    g.st32(obj + 0x3DCu, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x3398DCu), 0u}));
    g.st32(obj + 0x3E0u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x3398E0u), 0u}));
    retVoid(ctx);
}
} // namespace fn_001c6280

// ===== 0x1C6328 Set3CC_1C6328 (was 001c6328_Set3CC_1C6328.cpp) =====
// 0x1C6328 Set3CC_1C6328(obj, value): the word at obj+0x3CC = value.
#include "ps2x_decomp.h"
namespace fn_001c6328 {
PS2X_DECOMP(0x1C6328, Set3CC_1C6328, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x3CCu, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001c6328

// ===== 0x1C6330 Update_1C6330 (was 001c6330_Update_1C6330.cpp) =====
// 0x1C6330 Update_1C6330(obj, tick): while the timer (+0x3C4) runs, the time (+0x3D8) grows by dt (tick+4) and from
// 1.5 on 0x1AFB78(+0x44's, 1, 1) runs and the timer stops. v0 is what the game leaves (the timer word, or that
// call's result).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.le.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c6330 {
PS2X_DECOMP(0x1C6330, Update_1C6330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tick = arg(ctx, 1);
    const uint32_t timer = g.ld32(obj + 0x3C4u);
    if (timer == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(tick + 0x4u);
    ctx->f[2] = 1.5f;
    ctx->f[1] = FPU_ADD_S(g.ldf(obj + 0x3D8u), ctx->f[0]);
    g.stf(obj + 0x3D8u, ctx->f[1]);
    if (!FPU_C_LE_S(ctx->f[2], ctx->f[1]))
    {
        ret(ctx, timer);
        return;
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
    g.st32(obj + 0x3C4u, 0);
    retVoid(ctx);
}
} // namespace fn_001c6330

// ===== 0x1C6398 CanStart_1C6398 (was 001c6398_CanStart_1C6398.cpp) =====
// 0x1C6398 CanStart_1C6398(obj, kind, flag): whether kind is allowed now (a jump table at 0x69ED60): 0, 1 -> yes;
// 2 -> unless obj+0x28C is set; 3 -> unless obj+0x2D0 is set; 4 -> unless obj+0x314 or obj+0x28C is set; 5 and up
// -> no. When not allowed: obj+0x3C8 = 1 and obj+0x3E4 = 1 if flag is 0, else 0. Returns 1 when allowed, else 0.
#include "ps2x_decomp.h"
namespace fn_001c6398 {
PS2X_DECOMP(0x1C6398, CanStart_1C6398, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x69ED60u;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t kind = reg64(ctx, 5);
    bool allowed = false;
    if (kind < 5)
    {
        setReg(ctx, 4, g.ld32(kTable + static_cast<uint32_t>(kind) * 4u));
        switch (kind)
        {
        case 0:
        case 1:
            allowed = true;
            break;
        case 2:
            allowed = g.ld32(obj + 0x28Cu) == 0;
            break;
        case 3:
            allowed = g.ld32(obj + 0x2D0u) == 0;
            break;
        default:
            allowed = g.ld32(obj + 0x314u) == 0 && g.ld32(obj + 0x28Cu) == 0;
            break;
        }
    }
    if (allowed)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(obj + 0x3C8u, 1);
    g.st32(obj + 0x3E4u, reg64(ctx, 6) == 0 ? 1u : 0u);
    ret(ctx, 0);
}
} // namespace fn_001c6398

// ===== 0x1C6418 StartWhenAllSet_1C6418 (was 001c6418_StartWhenAllSet_1C6418.cpp) =====
// 0x1C6418 StartWhenAllSet_1C6418(obj): only when all five slots (0x44 bytes from +0x28C) are set: sets +0x3C0 and
// +0x3C4 = 1, calls the part +0x3CC's virtual +0x50 (table *(part +0x34), this offset +0x50, function +0x54) with
// (4, part) and clears 0x40 bytes at *(obj +0x44) +0xF8 (0x3124F4). Returns 1, or 0 when a slot is empty. The
// function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c6418 {
PS2X_DECOMP(0x1C6418, StartWhenAllSet_1C6418, ps2x_decomp::Calls)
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
    for (uint32_t k = 0; k < 5; ++k)
    {
        if (g.ld32(obj + 0x28Cu + k * 0x44u) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(obj + 0x3C0u, 1);
    g.st32(obj + 0x3C4u, 1);
    const uint32_t part = g.ld32(obj + 0x3CCu);
    const uint32_t table = g.ld32(part + 0x34u);
    const uint32_t self = part + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x50u))));
    call(rdram, ctx, runtime, g.ld32(table + 0x54u), {self, 4u, part});
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44u) + 0xF8u, 0, 0x40u});
    ret(ctx, 1);
}
} // namespace fn_001c6418

// ===== 0x1C64A8 LoadGateState_1C64A8 (was 001c64a8_LoadGateState_1C64A8.cpp) =====
// 0x1C64A8 LoadGateState(menu): opens a gate menu and loads its saved gates. After UpdateFlag14From17E428 the range
// +0x260, when set, goes to the middle (SetRange256Mid 0x1B6DF0); the block +0x44 has +0x1E0..+0x1EC, +0xF4, +0x2C
// and +0x1D0 cleared and the six gate words +0x278.. are cleared. For each gate i the word named by the 0x20-byte
// entry at 0x69F1B8 (+0x14) is read from the save table under [0x3398E8] (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName 0x1F4F58, Call1F5340Kind1 0x1F4D20 into +0x278 + 4i; a failed read clears it); the gate's value
// +0x2A0 + 16i is the entry's first float when it is set, else its second, and +0x2A4 + 16i is cleared. The word
// +0x270 is read the same way under the name 0x69EFF8, and +0x274 and +0x290..+0x298 are cleared. Returns whether
// that last read worked.
#include "ps2x_decomp.h"
namespace fn_001c64a8 {
PS2X_DECOMP(0x1C64A8, LoadGateState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const int saves[10][2] = {{17, 0x90}, {16, 0xA0}, {18, 0x80}, {19, 0x70}, {20, 0x60},
                              {21, 0x50}, {22, 0x40}, {23, 0x30}, {30, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // reads one saved word: table, entry by the current name, then the word into dest; 1 when it worked
    // (destEarly: the game loads dest before it tests the entry)
    const auto readSaved = [&](uint32_t key, uint32_t name, uint32_t dest, bool destEarly) -> uint32_t {
        setReg(ctx, 16, name);
        const uint32_t table = callAt(0x1F48D0u); // FindOrCreate_6B4144
        setReg(ctx, 4, table);
        if (table == 0)
            return 0u;
        setReg(ctx, 5, name);
        setReg(ctx, 6, 0u);
        const uint32_t entry = callAt(0x1F4F58u); // FindOrAddByName
        setReg(ctx, 4, entry);
        if (destEarly)
            setReg(ctx, 6, dest);
        if (entry == 0)
            return 0u;
        setReg(ctx, 6, dest);
        setReg(ctx, 5, key);
        return callAt(0x1F4D20u) != 0 ? 1u : 0u; // Call1F5340Kind1
    };
    setReg(ctx, 17, menu);

    callAt(0x1AEF80u); // UpdateFlag14From17E428 (menu)
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 2, menu + 0x270u);
    if (range != 0)
        callAt(0x1B6DF0u); // SetRange256Mid
    g.st32(frame.at(0u), menu + 0x270u);
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(menu + 0x44u) + 4u * i + 0x1D0u, 0u);
    g.st32(g.ld32(menu + 0x44u) + 0xF4u, 0u);
    g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 0u);
    g.st32(g.ld32(menu + 0x44u) + 0x1D0u, 0u);
    setReg(ctx, 30, 0u);
    setReg(ctx, 4, menu + 0x278u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x18u);
    callAt(0x3124F4u); // memset(gates, 0, 0x18)
    for (uint32_t i = 0; i < 6u; ++i)
    {
        const uint32_t entry = 0x69F1B8u + 0x20u * i;
        const uint32_t word = menu + 0x278u + 4u * i;
        setReg(ctx, 20, entry);
        setReg(ctx, 19, word);
        setReg(ctx, 21, word);
        setReg(ctx, 22, menu + 0x2A0u + 16u * i);
        setReg(ctx, 23, menu + 0x2A4u + 16u * i);
        const uint32_t key = g.ld32(entry + 0x14u);
        setReg(ctx, 18, key);
        const uint32_t ok = readSaved(key, g.ld32(0x3398E8u), word, false);
        setReg(ctx, 2, ok);
        if (ok == 0)
            g.st32(word, 0u);
        setReg(ctx, 2, g.ld32(word));
        setReg(ctx, 3, menu + 0x2A0u + 16u * i);
        ctx->f[0] = g.ldf(g.ld32(word) != 0 ? entry : entry + 4u);
        g.stf(menu + 0x2A0u + 16u * i, ctx->f[0]);
        g.st32(menu + 0x2A4u + 16u * i, 0u);
        setReg(ctx, 30, i + 1u);
        setReg(ctx, 2, i + 1u < 6u ? 1u : 0u);
    }
    setReg(ctx, 20, 0x69F1B8u + 0x20u * 6u);
    setReg(ctx, 23, menu + 0x2A4u + 16u * 6u);
    setReg(ctx, 19, menu + 0x278u + 4u * 6u);
    setReg(ctx, 22, menu + 0x2A0u + 16u * 6u);
    setReg(ctx, 21, menu + 0x278u + 4u * 6u);
    setReg(ctx, 18, 0x69EFF8u);
    const uint32_t ok = readSaved(0x69EFF8u, g.ld32(0x3398E8u), g.ld32(frame.at(0u)), true);
    if (ok == 0)
        g.st32(menu + 0x270u, 0u);
    for (uint32_t off : {0x298u, 0x294u, 0x290u, 0x274u})
        g.st32(menu + off, 0u);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, ok);
}
} // namespace fn_001c64a8

// ===== 0x1C6688 DrawGateMenu_1C6688 (was 001c6688_DrawGateMenu_1C6688.cpp) =====
// 0x1C6688 DrawGateMenu(menu, args): draws a gate menu's six gates. After ForEach_1AF040 the part +0x26C is
// submitted (Submit_1B4010). Each gate i (gate 5 only while +0x270 is set) is drawn from a cleared 0x100-byte local
// sprite (SetSpriteQuad_1B38A8 with 0x69F120, 1, x = the gate's value +0x2A0 + 16i, the floats +8 / +0xC / +0x10 of
// the 0x20-byte entry at 0x69F1B8 + 32i, [0x730FE0], scale 1 / args+0x80; CallHook730FF8_4). Last the range +0x260,
// when set, draws its marker (DrawMarker_1B6E38(range, args)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c6688 {
PS2X_DECOMP(0x1C6688, DrawGateMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x1D0);
    const int saves[10][2] = {{17, 0x190}, {23, 0x130}, {16, 0x1A0}, {18, 0x180}, {19, 0x170},
                              {20, 0x160}, {21, 0x150}, {22, 0x140}, {30, 0x120}, {31, 0x110}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x1C0u), ctx->f[22]);
    g.stf(frame.at(0x1B8u), ctx->f[21]);
    g.stf(frame.at(0x1B0u), ctx->f[20]);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 17, menu);
    setReg(ctx, 23, args);
    setReg(ctx, 19, menu + 0x2A0u);
    setReg(ctx, 20, 0u);

    callAt(0x1AF040u); // ForEach_1AF040 (menu, args)
    ctx->f[20] = 0.0f;
    ctx->f[0] = 1.0f;
    ctx->f[1] = g.ldf(args + 0x80u);
    ctx->f[22] = div_s(1.0f, ctx->f[1]);
    ctx->f[21] = 1.0f;
    setReg(ctx, 4, g.ld32(menu + 0x26Cu));
    callAt(0x1B4010u); // Submit_1B4010
    const uint32_t sprite = frame.at(0x10u), entries = 0x69F1B8u;
    setReg(ctx, 18, entries);
    setReg(ctx, 16, sprite);
    setReg(ctx, 30, 0x730FC8u);
    for (uint32_t i = 0; i < 6u; ++i)
    {
        const uint32_t entry = entries + 32u * i;
        setReg(ctx, 22, entry + 0x10u);
        setReg(ctx, 21, entry + 8u);
        setReg(ctx, 19, menu + 0x2A0u + 16u * i);
        setReg(ctx, 20, i);
        setReg(ctx, 4, sprite);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x100u);
        callAt(0x3124F4u); // memset(sprite, 0, 0x100)
        setReg(ctx, 2, i << 5);
        bool draw = true;
        if (i == 5u)
        {
            setReg(ctx, 2, g.ld32(menu + 0x270u));
            draw = g.ld32(menu + 0x270u) != 0;
            setReg(ctx, 2, 0x6A0000u);
        }
        if (draw)
        {
            ctx->f[12] = g.ldf(menu + 0x2A0u + 16u * i);
            ctx->f[16] = g.ldf(0x730FE0u);
            ctx->f[14] = g.ldf(entry + 0xCu);
            ctx->f[13] = g.ldf(entry + 8u);
            ctx->f[15] = g.ldf(entry + 0x10u);
            ctx->f[17] = ctx->f[22];
            ctx->f[18] = ctx->f[20];
            ctx->f[19] = ctx->f[20];
            g.stf(frame.at(0u), ctx->f[21]);
            g.stf(frame.at(8u), ctx->f[21]);
            setReg(ctx, 2, 0x6A0000u);
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 0x69F120u);
            setReg(ctx, 6, 1u);
            callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
            setReg(ctx, 4, sprite);
            setReg(ctx, 5, 4u);
            callAt(0x1B3FE0u); // CallHook730FF8_4
        }
        setReg(ctx, 20, i + 1u);
        setReg(ctx, 2, i + 1u < 6u ? 1u : 0u);
    }
    setReg(ctx, 22, entries + 32u * 6u + 0x10u);
    setReg(ctx, 21, entries + 32u * 6u + 8u);
    setReg(ctx, 19, menu + 0x2A0u + 16u * 6u);
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    if (range != 0)
    {
        setReg(ctx, 5, args);
        callAt(0x1B6E38u); // DrawMarker_1B6E38
    }
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ctx->f[22] = g.ldf(frame.at(0x1C0u));
    ctx->f[21] = g.ldf(frame.at(0x1B8u));
    ctx->f[20] = g.ldf(frame.at(0x1B0u));
    retVoid(ctx);
}
} // namespace fn_001c6688

// ===== 0x1C6840 ScrollGateMenu_1C6840 (was 001c6840_ScrollGateMenu_1C6840.cpp) =====
// 0x1C6840 ScrollGateMenu(menu, step, amount f12): scrolls a gate menu. Only when none of its six gates
// (+0x2A4 + 16*i) is set and +0x294 and +0x274 are clear does it use its slot (UseSlot_1AE9B0). Then with step 0
// it tries the gates 0..5 in turn (ToggleGate_1C69A8(menu, i)) and returns the first non-zero answer straight away;
// gate 5, when the menu is not fading (+0x270), is instead checked on the range (Call1B70F0IfSet 0x1B70C8 with the
// name at 0x69F278) and on success tells the part +0x264 (method +0x50, 2) and stops. Step 3 sets +0x274. Last, the
// range +0x260, when present, is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"
namespace fn_001c6840 {
PS2X_DECOMP(0x1C6840, ScrollGateMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const int saved[5][2] = {{16, 0x50}, {18, 0x30}, {17, 0x40}, {19, 0x20}, {20, 0x10}};
    for (const auto &s : saved)
        std::memcpy(mem(rdram, frame.at(s[1])), &ctx->r[s[0]], 16);
    g.stf(frame.at(0x60u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&]() {
        for (const auto &s : saved)
            std::memcpy(&ctx->r[s[0]], mem(rdram, frame.at(s[1])), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ctx->f[20] = g.ldf(frame.at(0x60u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 16, menu);
    setReg(ctx, 18, step);
    ctx->f[20] = ctx->f[12];

    // is any gate set? (gate 0 first, then 1..5)
    bool gateSet = g.ld32(menu + 0x2A4u) != 0;
    setReg(ctx, 2, g.ld32(menu + 0x2A4u));
    uint32_t i = 0;
    while (!gateSet)
    {
        ++i;
        setReg(ctx, 4, i);
        setReg(ctx, 2, i << 4);
        if (i >= 6)
            break;
        setReg(ctx, 2, menu + (i << 4));
        setReg(ctx, 3, g.ld32(menu + (i << 4) + 0x2A4u));
        gateSet = g.ld32(menu + (i << 4) + 0x2A4u) != 0;
    }
    setReg(ctx, 4, i);
    setReg(ctx, 5, gateSet ? 1u : 0u);

    setReg(ctx, 2, g.ld32(menu + 0x294u));
    if (g.ld32(menu + 0x294u) == 0 && !gateSet && (setReg(ctx, 2, g.ld32(menu + 0x274u)), g.ld32(menu + 0x274u) == 0))
    {
        setReg(ctx, 4, menu);
        setReg(ctx, 5, step);
        ctx->f[12] = ctx->f[20];
        callAt(0x1AE9B0u); // UseSlot_1AE9B0
        setReg(ctx, 2, 3u);
        if (step != 0)
        {
            if (step == 3)
            {
                setReg(ctx, 2, 1u);
                g.st32(menu + 0x274u, 1u);
            }
        }
        else
        {
            setReg(ctx, 20, 5u);
            setReg(ctx, 19, 0x6A0000u);
            for (uint32_t gate = 0; gate < 6; ++gate)
            {
                setReg(ctx, 17, gate);
                setReg(ctx, 4, menu);
                bool tryGate = true;
                if (gate == 5)
                {
                    setReg(ctx, 2, g.ld32(menu + 0x270u));
                    setReg(ctx, 5, 5u);
                    if (g.ld32(menu + 0x270u) == 0)
                    {
                        tryGate = false;
                        setReg(ctx, 4, g.ld32(menu + 0x260u));
                        setReg(ctx, 5, 0x69F278u);
                        const uint32_t hit = callAt(0x1B70C8u); // Call1B70F0IfSet
                        setReg(ctx, 5, 2u);
                        if (hit != 0)
                        {
                            const uint32_t part = g.ld32(menu + 0x264u);
                            setReg(ctx, 6, part);
                            const uint32_t vt = g.ld32(part + 0x34u);
                            setReg(ctx, 2, vt);
                            setReg(ctx, 3, g.ld32(vt + 0x54u));
                            setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
                            callAt(g.ld32(vt + 0x54u)); // part's method +0x50 (2)
                        }
                    }
                }
                if (tryGate)
                {
                    setReg(ctx, 5, gate);
                    if (callAt(0x1C69A8u) != 0) // ToggleGate_1C69A8
                        return finish();
                }
                setReg(ctx, 17, gate + 1);
                setReg(ctx, 2, gate + 1 < 6 ? 1u : 0u);
            }
        }
    }
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20
    }
    finish();
}
} // namespace fn_001c6840

// ===== 0x1C69A8 ToggleGate_1C69A8 (was 001c69a8_ToggleGate_1C69A8.cpp) =====
// 0x1C69A8 ToggleGate_1C69A8(puzzle, i): gate i (state words from +0x278; the table at 0x69F1B8, 32 bytes each)
// opens when its open area ({+4, +8, +0xC, +0x10}, adjusted by 0x1B3680) is free (0x1B70C8(*(+0x260), &area)):
// +0x290 = 1, 0x1C6FD8(puzzle, i, 1), the mechanism's method 0x50 (on *(+0x264), vtable +0x34) with 0, and it
// closes the two linked gates (+0x18 / +0x1C) that are open. An open gate closes when its closed area ({+0, +8,
// +0xC, +0x10}) is free: +0x290 = 0, 0x1C6FD8(puzzle, i, 0), method 0x50 with 1. Returns 1 when it moved, else 0.
// the game returns through the saved ra, which 0x1B3680's last out-parameter can overwrite
#include "ps2x_decomp.h"
namespace fn_001c69a8 {
PS2X_DECOMP(0x1C69A8, ToggleGate_1C69A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t puzzle = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t states = puzzle + 0x278u, gate = 0x69F1B8u + i * 32u;
    Frame f(ctx, 0x70);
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
    }
    const uint32_t area = f.at(0);
    auto finish = [&](uint32_t v0)
    {
        setReg64(ctx, 31, g.ld64(f.at(0x10u)));
        ret(ctx, v0);
    };
    auto mechanism = [&](uint32_t value)
    {
        const uint32_t m = g.ld32(puzzle + 0x264u);
        const uint32_t vtable = g.ld32(m + 0x34u);
        const uint32_t self = m + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x50u))));
        const uint32_t method = g.ld32(vtable + 0x54u);
        setReg(ctx, 6, value == 0 ? method : m); // left from the vtable lookup
        call(rdram, ctx, runtime, method, {self, value});
    };
    if (g.ld32(states + i * 4u) == 0)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {area, 0, 0x10u});
        g.st32(area, g.ld32(gate + 4u));
        g.st32(area + 4u, g.ld32(gate + 8u));
        g.st32(area + 8u, g.ld32(gate + 0xCu));
        g.st32(area + 0xCu, g.ld32(gate + 0x10u));
        setReg(ctx, 8, gate);
        setReg(ctx, 9, gate);
        call(rdram, ctx, runtime, 0x1B3680u, {area, area | 4u, area | 8u, area | 0xCu});
        if (call(rdram, ctx, runtime, 0x1B70C8u, {g.ld32(puzzle + 0x260u), area}) == 0)
        {
            finish(0);
            return;
        }
        g.st32(puzzle + 0x290u, 1);
        call(rdram, ctx, runtime, 0x1C6FD8u, {puzzle, i, 1});
        mechanism(0);
        for (uint32_t link = 0x18u; link <= 0x1Cu; link += 4u)
        {
            const uint32_t other = g.ld32(gate + link);
            setReg(ctx, 4, puzzle);
            setReg(ctx, 5, other);
            if (g.ld32(states + other * 4u) != 0)
                call(rdram, ctx, runtime, 0x1C6FD8u, {puzzle, other, 0});
        }
        finish(1);
        return;
    }
    call(rdram, ctx, runtime, 0x3124F4u, {area, 0, 0x10u});
    g.st32(area, g.ld32(gate));
    g.st32(area + 4u, g.ld32(gate + 8u));
    g.st32(area + 8u, g.ld32(gate + 0xCu));
    g.st32(area + 0xCu, g.ld32(gate + 0x10u));
    setReg(ctx, 6, gate);
    setReg(ctx, 7, gate);
    if (call(rdram, ctx, runtime, 0x1B70C8u, {g.ld32(puzzle + 0x260u), area}) == 0)
    {
        setReg(ctx, 4, puzzle);
        finish(0);
        return;
    }
    g.st32(puzzle + 0x290u, 0);
    call(rdram, ctx, runtime, 0x1C6FD8u, {puzzle, i, 0});
    mechanism(1);
    finish(1);
}
} // namespace fn_001c69a8

// ===== 0x1C6B88 UpdateSlots_1C6B88 (was 001c6b88_UpdateSlots_1C6B88.cpp) =====
// 0x1C6B88 UpdateSlots_1C6B88(obj, f12 = t): for each of the six 0x10-byte slots from +0x29C that are active (+8):
// 0x1B40B8(slot, slot+4) with f12 = t, f13 = 0.8 and f14/f15 = the pair of floats at 0x69F1B8 + 0x20*i (swapped
// when the slot's +0xC is set); the result (0 or 1) becomes the active flag, and a slot that stops while +0x290 is set
// gives +0x294 = 1 and +0x298 = 0.
#include "ps2x_decomp.h"
namespace fn_001c6b88 {
PS2X_DECOMP(0x1C6B88, UpdateSlots_1C6B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = ctx->f[12];
    uint32_t last = 0;
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t slot = obj + 0x29Cu + i * 0x10u, active = slot + 8u, swap = slot + 0xCu;
        const uint32_t pair = 0x69F1B8u + i * 0x20u;
        last = swap;
        if (g.ld32(active) == 0)
            continue;
        ctx->f[14] = g.ldf(g.ld32(swap) != 0 ? pair + 4u : pair);
        ctx->f[15] = g.ldf(g.ld32(swap) != 0 ? pair : pair + 4u);
        ctx->f[13] = asFloat(0x3F4CCCCDu);
        ctx->f[12] = t;
        setReg(ctx, 3, g.ld32(swap));
        setReg(ctx, 2, swap);
        const uint32_t still = call(rdram, ctx, runtime, 0x1B40B8u, {slot, slot + 4u}) != 0 ? 1u : 0u;
        g.st32(active, still);
        last = still;
        if (still != 0)
            continue;
        last = g.ld32(obj + 0x290u);
        if (last != 0)
        {
            g.st32(obj + 0x294u, 1);
            g.st32(obj + 0x298u, 0);
        }
    }
    ret(ctx, last);
}
} // namespace fn_001c6b88

// ===== 0x1C6CB0 InitSwitchObject_1C6CB0 (was 001c6cb0_InitSwitchObject_1C6CB0.cpp) =====
// 0x1C6CB0 InitSwitchObject_1C6CB0(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69F010, clears
// +0x260 .. +0x26C, +0x274, +0x290 .. +0x298, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260, clears 0x18
// bytes at +0x278 and 0x60 at +0x29C, and looks up the name under key 0x69EFE8 (0x206D58(name, 0)) into +0x268.
// Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c6cb0 {
PS2X_DECOMP(0x1C6CB0, InitSwitchObject_1C6CB0, ps2x_decomp::Calls)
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
    const uint32_t cleared[8] = {0x260u, 0x264u, 0x268u, 0x26Cu, 0x274u, 0x290u, 0x294u, 0x298u};
    for (const uint32_t off : cleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69F010u);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x278u, 0, 0x18u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x29Cu, 0, 0x60u});
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69EFE8u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    ret(ctx, obj);
}
} // namespace fn_001c6cb0

// ===== 0x1C6D88 Dtor_69F010 (was 001c6d88_Dtor_69F010.cpp) =====
// 0x1C6D88 Dtor_69F010(obj, flags): destructor of the class with vtable 0x69F010 (+0x258): its sound at +0x260 is
// deleted (0x1B6D68(sound, 3)), the name at +0x268 freed (0x2022E0), each then cleared, and the base
// destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"
namespace fn_001c6d88 {
PS2X_DECOMP(0x1C6D88, Dtor_69F010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69F010u);
    if (g.ld32(obj + 0x260u) != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {g.ld32(obj + 0x260u), 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t at : {0x268u})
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
} // namespace fn_001c6d88

// ===== 0x1C6DF8 Reset_1C6DF8 (was 001c6df8_Reset_1C6DF8.cpp) =====
// 0x1C6DF8 Reset_1C6DF8(obj): clears +0x20, sets the flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C,
// +0x1D0) to 1, re-applies each of the six channels set at +0x278 (0x173488(+0x264's, channel)) and, when +0x274 is
// set, stops the object at +0x264 (virtual method at vtable (+0x34) +0x4C, this adjusted by the short at +0x48) and
// clears +0x274. v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_001c6df8 {
PS2X_DECOMP(0x1C6DF8, Reset_1C6DF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 6, 1); // a2 = 1 stays until the first call
    g.st32(obj + 0x20u, 0);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    for (uint32_t i = 0; i < 6; ++i)
        if (g.ld32(obj + 0x278u + 4u * i) != 0)
            call(rdram, ctx, runtime, 0x173488u, {g.ld32(obj + 0x264u), i});
    if (g.ld32(obj + 0x274u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t target = g.ld32(obj + 0x264u);
    const uint32_t vtable = g.ld32(target + 0x34u);
    setReg(ctx, 5, target);
    call(rdram, ctx, runtime, g.ld32(vtable + 0x4Cu),
         {target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x48u)))});
    g.st32(obj + 0x274u, 0);
    retVoid(ctx);
}
} // namespace fn_001c6df8

// ===== 0x1C6EC8 Update_1C6EC8 (was 001c6ec8_Update_1C6EC8.cpp) =====
// 0x1C6EC8 Update_1C6EC8(obj, on): runs 0x1AF2B8(obj, on); the part named at +0x268 is looked up with
// 0x1B44D0 into +0x26C and a found one's count (+0x54) goes up with on set (all 64 bits), else down; then
// the sound at +0x260, if any, gets 0x1B6D90(sound, on). v0 is what the game leaves.
#include "ps2x_decomp.h"
namespace fn_001c6ec8 {
PS2X_DECOMP(0x1C6EC8, Update_1C6EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AF2B8u, {});
    for (const uint32_t at : {0x268u})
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
} // namespace fn_001c6ec8

// ===== 0x1C6F48 Set264_1C6F48 (was 001c6f48_Set264_1C6F48.cpp) =====
// 0x1C6F48 Set264_1C6F48(obj, value): the word at obj+0x264 = value.
#include "ps2x_decomp.h"
namespace fn_001c6f48 {
PS2X_DECOMP(0x1C6F48, Set264_1C6F48, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001c6f48

// ===== 0x1C6F50 Update_1C6F50 (was 001c6f50_Update_1C6F50.cpp) =====
// 0x1C6F50 Update_1C6F50(obj, tick): runs 0x1AEFE0(obj, tick); while the timer (+0x294) runs, the time (+0x298)
// grows by dt (tick+4) and from 0.2 on 0x1AFB78(+0x44's, 1, 1) runs and the timer stops; then 0x1C6B88(obj; f12 = dt).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.le.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001c6f50 {
PS2X_DECOMP(0x1C6F50, Update_1C6F50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tick = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1AEFE0u, {});
    if (g.ld32(obj + 0x294u) != 0)
    {
        ctx->f[1] = g.ldf(tick + 0x4u);
        ctx->f[2] = 0.2f; // 0x3E4CCCCD
        ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x298u), ctx->f[1]);
        g.stf(obj + 0x298u, ctx->f[0]);
        if (FPU_C_LE_S(ctx->f[2], ctx->f[0]))
        {
            call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
            g.st32(obj + 0x294u, 0);
        }
    }
    ctx->f[12] = g.ldf(tick + 0x4u);
    call(rdram, ctx, runtime, 0x1C6B88u, {obj});
    retVoid(ctx);
}
} // namespace fn_001c6f50

// ===== 0x1C6FD8 SetChannel_1C6FD8 (was 001c6fd8_SetChannel_1C6FD8.cpp) =====
// 0x1C6FD8 SetChannel_1C6FD8(obj, index, value): channel index (16 bytes at +0x29C) gets +0x29C = 0, +0x2A8 = value,
// +0x2A4 = 1, and +0x278[index] = value. A zero value also stops it with 0x173510(*(obj +0x264), index). Returns
// obj + index * 4 for a non-zero value. The function list runs this entry on into the next functions; only this
// first function is written here.
#include "ps2x_decomp.h"
namespace fn_001c6fd8 {
PS2X_DECOMP(0x1C6FD8, SetChannel_1C6FD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), index = arg(ctx, 1), value = arg(ctx, 2);
    Frame f(ctx, 0x10);
    g.st64(f.at(0u), reg64(ctx, 31));
    const uint32_t channel = obj + (index << 4);
    g.st32(channel + 0x29Cu, 0);
    g.st32(channel + 0x2A8u, value);
    g.st32(channel + 0x2A4u, 1);
    g.st32(obj + (index << 2) + 0x278u, value);
    if (value != 0)
    {
        ret(ctx, obj + (index << 2));
        return;
    }
    call(rdram, ctx, runtime, 0x173510u, {g.ld32(obj + 0x264u), index, 0, obj, index});
    retVoid(ctx);
}
} // namespace fn_001c6fd8

// ===== 0x1C7030 LoadSwitchState_1C7030 (was 001c7030_LoadSwitchState_1C7030.cpp) =====
// 0x1C7030 LoadSwitchState(panel): opens a switch panel and loads its switches (the other half of SaveSwitchState
// 0x1C71D0). After UpdateFlag14From17E428 (0x1AEF80) the range +0x260, when set, goes to the middle (SetRange256Mid
// 0x1B6DF0). The switch block +0x44 has +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 cleared and +0x298, +0x2A4, +0x29C
// are cleared. The saved word under the name [0x3398EC] (FindOrCreate_6B4144 0x1F48D0, FindOrAddByName 0x1F4F58,
// Call1F5340Kind3 0x1F4D70 with 0x69F2C8) is unpacked four bits per switch into +0x278..+0x294; with no saved word
// (0) the eight defaults at 0x69F410 are copied instead. Last +0x2A0, +0x2A8..+0x2B0, +0x2B8 = 0 and +0x2B4 = 5.0.
// Returns the top four bits of the saved word, or 0x6A0000 (an upper-half load) for the defaults.
#include "ps2x_decomp.h"
namespace fn_001c7030 {
PS2X_DECOMP(0x1C7030, LoadSwitchState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 16, panel);

    callAt(0x1AEF80u); // UpdateFlag14From17E428 (panel)
    const uint32_t range = g.ld32(panel + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, 4u);
    if (range != 0)
        callAt(0x1B6DF0u); // SetRange256Mid (range, 4)
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(panel + 0x44u) + 4u * i + 0x1D0u, 0u);
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, 8u);
    for (uint32_t off : {0xF4u, 0x2Cu, 0x1D0u})
        g.st32(g.ld32(panel + 0x44u) + off, 0u);
    setReg(ctx, 3, g.ld32(panel + 0x44u));
    for (uint32_t off : {0x298u, 0x2A4u, 0x29Cu})
        g.st32(panel + off, 0u);
    const uint32_t word = frame.at(0u);
    g.st32(word, 0u);
    const uint32_t name = g.ld32(0x3398ECu);
    setReg(ctx, 17, name);
    setReg(ctx, 18, 0x69F2C8u);

    const uint32_t table = callAt(0x1F48D0u); // FindOrCreate_6B4144
    if (table != 0)
    {
        setReg(ctx, 4, table);
        setReg(ctx, 5, name);
        setReg(ctx, 6, 0u);
        const uint32_t entry = callAt(0x1F4F58u); // FindOrAddByName
        if (entry != 0)
        {
            setReg(ctx, 4, entry);
            setReg(ctx, 5, 0x69F2C8u);
            setReg(ctx, 6, word);
            callAt(0x1F4D70u); // Call1F5340Kind3 (fills the word)
        }
    }

    const uint32_t bits = g.ld32(word);
    uint32_t v0;
    if (bits != 0)
    {
        for (uint32_t i = 0; i < 8u; ++i)
            g.st32(panel + 0x278u + 4u * i, (bits >> (4u * i)) & 0xFu);
        v0 = bits >> 28;
    }
    else
    {
        for (uint32_t k = 0; k < 0x20u; k += 8)
            g.stu64(panel + 0x278u + k, g.ldu64(0x69F410u + k));
        v0 = 0x6A0000u;
    }
    ctx->f[0] = 0.0f;
    ctx->f[1] = 5.0f;
    g.stf(panel + 0x2A0u, 0.0f);
    g.stf(panel + 0x2B4u, 5.0f);
    g.st32(panel + 0x2A8u, 0u);
    g.st32(panel + 0x2ACu, 0u);
    g.stf(panel + 0x2B8u, 0.0f);
    g.stf(panel + 0x2B0u, 0.0f);
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, v0);
}
} // namespace fn_001c7030

// ===== 0x1C71D0 SaveSwitchState_1C71D0 (was 001c71d0_SaveSwitchState_1C71D0.cpp) =====
// 0x1C71D0 SaveSwitchState(panel): closes a switch panel and saves its switches. Clears +0x20 and calls the
// sub-object +0x264's method at vtable (+0x34) +0x40 / +0x44 when +0x298 is set, else +0x48 / +0x4C. The switch block
// +0x44 gets +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 set to 1. The eight switches +0x278.. are packed four bits each
// (switch i at bit 4i) and stored under the name [0x3398EC] in the save table (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName 0x1F4F58 with 1, Call1F5080Mode3Ref 0x1F4C08 with 0x69F2C8). Returns what the last call returned.
#include "ps2x_decomp.h"
namespace fn_001c71d0 {
PS2X_DECOMP(0x1C71D0, SaveSwitchState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const int saves[4][2] = {{16, 0x30}, {17, 0x20}, {18, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    g.st32(panel + 0x20u, 0u);
    const uint32_t sub = g.ld32(panel + 0x264u);
    const uint32_t vtable = g.ld32(sub + 0x34u);
    const uint32_t slot = g.ld32(panel + 0x298u) != 0 ? 0x40u : 0x48u;
    setReg(ctx, 5, sub);
    setReg(ctx, 4, sub + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + slot)))));
    callAt(g.ld32(vtable + slot + 4u));
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(panel + 0x44u) + 4u * i + 0x1D0u, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0xF4u, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0x2Cu, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0x1D0u, 1u);
    uint32_t bits = 0;
    for (uint32_t i = 0; i < 8u; ++i)
        bits |= g.ld32(panel + 0x278u + 4u * i) << (4u * i);
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, 8u);
    setReg(ctx, 6, panel + 0x298u);
    setReg(ctx, 7, bits);
    const uint32_t name = g.ld32(0x3398ECu);
    const uint32_t table = callAt(0x1F48D0u); // FindOrCreate_6B4144
    if (table == 0)
        return finish(0u);
    setReg(ctx, 4, table);
    setReg(ctx, 5, name);
    setReg(ctx, 6, 1u);
    const uint32_t entry = callAt(0x1F4F58u); // FindOrAddByName
    if (entry == 0)
        return finish(0u);
    setReg(ctx, 4, entry);
    setReg(ctx, 5, 0x69F2C8u);
    setReg(ctx, 6, bits);
    return finish(callAt(0x1F4C08u)); // Call1F5080Mode3Ref
}
} // namespace fn_001c71d0

// ===== 0x1C72F8 DrawPickMenu_1C72F8 (was 001c72f8_DrawPickMenu_1C72F8.cpp) =====
// 0x1C72F8 DrawPickMenu(menu, view): draws a pick menu (see ScrollPickMenu 0x1C7610) with texture +0x270: eight
// slots (places of 0x14 bytes at 0x69F430: x, y, w, h), each showing the piece +0x278[i] (uv of 16 bytes at
// 0x69F4D0). While a piece is turning over (+0x2A4) in slot +0x2A8, that slot shows the old piece +0x2AC shrinking
// down from the top and the new one growing from below, split at +0x2B8 (0..1) of the height. When +0x298 is set the
// banner (texture +0x274, quad 227,372 - 458,65) is drawn too. Every quad uses sprite 0x69F3E8 scaled by
// 1 / view+0x80 and goes out with CallHook730FF8_4; last a present marker +0x260 is drawn (DrawMarker_1B6E38).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001c72f8 {
PS2X_DECOMP(0x1C72F8, DrawPickMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x1E0);
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u;
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x1A0}, {16, 0x1B0}, {18, 0x190}, {19, 0x180}, {20, 0x170}, {21, 0x160}, {22, 0x150}, {23, 0x140}, {30, 0x130}};
    std::memcpy(mem(rdram, frame.at(saves[0].at)), &ctx->r[17], 16);
    g.st32(sp + 0x110u, view);
    for (size_t k = 1; k < std::size(saves); ++k)
        std::memcpy(mem(rdram, frame.at(saves[k].at)), &ctx->r[saves[k].reg], 16);
    static const struct { int reg; uint32_t at; } fsaves[] = {{23, 0x1D8}, {22, 0x1D0}, {21, 0x1C8}, {20, 0x1C0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    std::memcpy(mem(rdram, frame.at(0x120u)), &ctx->r[31], 8);
    setReg(ctx, 17, menu);
    setReg(ctx, 18, menu + 0x278u);
    setReg(ctx, 20, 0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sprite = 0x69F3E8u, places = 0x69F430u, uvs = 0x69F4D0u, layer = 0x730FC8u;
    const auto drawQuad = [&]() {
        setReg(ctx, 4, quad);
        setReg(ctx, 5, sprite);
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    setReg(ctx, 2, g.ld32(sp + 0x110u));
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[0] = 1.0f;
    ctx->f[1] = g.ldf(g.ld32(sp + 0x110u) + 0x80u);
    setReg(ctx, 4, g.ld32(menu + 0x270u));
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[22] = scale;
    ctx->f[23] = 1.0f;
    callAt(0x1B4010u); // Submit_1B4010(texture)
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 4, quad);
    setReg(ctx, 30, layer);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x100u);
    callAt(0x3124F4u); // memset(quad, 0, 0x100)
    setReg(ctx, 2, 0x6A0000u);
    setReg(ctx, 3, 0x6A0000u);
    setReg(ctx, 19, uvs);
    setReg(ctx, 23, uvs + 4u);
    setReg(ctx, 22, uvs + 8u);
    setReg(ctx, 21, uvs + 0xCu);
    for (uint32_t i = 0; i < 8; ++i)
    {
        const uint32_t place = places + 0x14u * i, pieceAt = menu + 0x278u + 4u * i;
        setReg(ctx, 16, place);
        setReg(ctx, 18, pieceAt);
        setReg(ctx, 20, i);
        setReg(ctx, 2, g.ld32(menu + 0x2A4u));
        bool turning = g.ld32(menu + 0x2A4u) != 0;
        if (turning)
        {
            setReg(ctx, 2, g.ld32(menu + 0x2A8u));
            turning = i == g.ld32(menu + 0x2A8u);
        }
        if (turning)
        {
            const uint32_t oldUv = (g.ld32(menu + 0x2ACu) << 4);
            setReg(ctx, 3, oldUv);
            setReg(ctx, 4, quad);
            float t = g.ldf(menu + 0x2B8u);
            ctx->f[13] = t;
            ctx->f[17] = scale;
            const float h = g.ldf(place + 0xCu);
            ctx->f[20] = h;
            ctx->f[15] = sub_s(1.0f, t);
            ctx->f[0] = g.ldf(oldUv + uvs + 0xCu);
            ctx->f[13] = mul_s(h, t);
            const float y = g.ldf(place + 4u);
            ctx->f[21] = y;
            ctx->f[1] = g.ldf(oldUv + uvs + 8u);
            ctx->f[0] = mul_s(ctx->f[0], ctx->f[15]);
            setReg(ctx, 2, oldUv + uvs);
            ctx->f[15] = mul_s(h, ctx->f[15]);
            setReg(ctx, 3, oldUv + uvs + 4u);
            ctx->f[13] = add_s(y, ctx->f[13]);
            ctx->f[19] = g.ldf(oldUv + uvs + 4u);
            ctx->f[16] = g.ldf(layer + 0x18u);
            ctx->f[18] = g.ldf(oldUv + uvs);
            ctx->f[12] = g.ldf(place);
            ctx->f[14] = g.ldf(place + 8u);
            g.stf(sp, ctx->f[1]);
            g.stf(sp + 8u, ctx->f[0]);
            drawQuad();
            const uint32_t newUv = g.ld32(pieceAt) << 4;
            setReg(ctx, 3, newUv);
            setReg(ctx, 4, quad);
            t = g.ldf(menu + 0x2B8u);
            ctx->f[15] = t;
            ctx->f[13] = y;
            ctx->f[16] = g.ldf(layer + 0x18u);
            setReg(ctx, 5, newUv + uvs + 0xCu);
            ctx->f[19] = sub_s(1.0f, t);
            ctx->f[0] = g.ldf(newUv + uvs + 0xCu);
            setReg(ctx, 2, newUv + uvs + 4u);
            ctx->f[1] = g.ldf(newUv + uvs + 4u);
            ctx->f[19] = mul_s(ctx->f[0], ctx->f[19]);
            ctx->f[2] = g.ldf(newUv + uvs + 8u);
            ctx->f[0] = mul_s(ctx->f[0], t);
            setReg(ctx, 3, newUv + uvs);
            ctx->f[15] = mul_s(h, t);
            ctx->f[12] = g.ldf(place);
            ctx->f[19] = add_s(ctx->f[1], ctx->f[19]);
            ctx->f[18] = g.ldf(newUv + uvs);
            ctx->f[14] = g.ldf(place + 8u);
            g.stf(sp, ctx->f[2]);
            ctx->f[17] = scale;
            g.stf(sp + 8u, ctx->f[0]);
            drawQuad();
        }
        else
        {
            const uint32_t uv = g.ld32(pieceAt) << 4;
            setReg(ctx, 2, 0x6A0000u);
            ctx->f[16] = g.ldf(layer + 0x18u);
            setReg(ctx, 3, uv + uvs + 4u);
            ctx->f[12] = g.ldf(place);
            setReg(ctx, 7, uv + uvs + 0xCu);
            ctx->f[0] = g.ldf(uv + uvs + 0xCu);
            ctx->f[1] = g.ldf(uv + uvs + 8u);
            setReg(ctx, 2, uv + uvs + 8u);
            ctx->f[18] = g.ldf(uv + uvs);
            ctx->f[13] = g.ldf(place + 4u);
            ctx->f[17] = scale;
            ctx->f[19] = g.ldf(uv + uvs + 4u);
            ctx->f[14] = g.ldf(place + 8u);
            ctx->f[15] = g.ldf(place + 0xCu);
            g.stf(sp, ctx->f[1]);
            g.stf(sp + 8u, ctx->f[0]);
            drawQuad();
        }
        setReg(ctx, 2, i + 1 < 8 ? 1u : 0u);
    }
    setReg(ctx, 20, 8u);
    setReg(ctx, 16, places + 0xA0u);
    setReg(ctx, 18, menu + 0x298u);
    setReg(ctx, 2, g.ld32(menu + 0x298u));
    if (g.ld32(menu + 0x298u) != 0)
    {
        setReg(ctx, 4, g.ld32(menu + 0x274u));
        callAt(0x1B4010u); // Submit_1B4010(banner texture)
        setReg(ctx, 2, layer);
        setReg(ctx, 3, 0x6A0000u);
        setReg(ctx, 1, 0x42820000u);
        ctx->f[0] = 1.0f;
        ctx->f[18] = 0.0f;
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[12] = 227.0f;
        ctx->f[13] = 372.0f;
        ctx->f[14] = 458.0f;
        ctx->f[17] = scale;
        ctx->f[15] = 65.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp + 8u, 1.0f);
        g.stf(sp, 1.0f);
        drawQuad();
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, g.ld32(sp + 0x110u));
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x120u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    retVoid(ctx); // v0 is whatever is left in it
}
} // namespace fn_001c72f8
