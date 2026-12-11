// 0x124920 OnScriptCommand_124920(obj, name, f12 = x, f13 = y, f14 = z): runs a script command by name
// (StrEqual_197160). SetSlowMo: SetScale339CCC_1D7588 (y, x). SetZoom, SetTnfAngle, SetTnfBias, SetTnfZoom,
// CameraShake,
// CancelGrab, SetGrabSyncStage, GrabCameraStart, GrabCameraEnd and GrabEnd send a message to a sound/camera handle
// (*0x6B44D8 or *0x6B44E0 by y > 0, *0x6B44F0, *0x6B44F8, *0x6B44E8, *0x6B4510, *0x6B4610, *0x6B4618, *0x6B4500,
// *0x6B4508, *0x6B4608; NotifyAndRelease_1FF460 with {handle, ...}, unless it is *0x701A70 or empty): the values or a
// pointer to them, obj, y as a whole number, method 0x1E0's answer, or 0. CameraShake's values are {y * method 0x298
// of Addr6F8948_1D8030's +0x14, x (a year when x < 0, then off), z (0.075 when 0), on}. IncrementAnger / ResetAnger:
// +0xDDC + 1 / 0. SyncGrabPositions: AimAtPart_1272E0 and +0x14B4 = 1. EnableEntCollision: +0xCD8 = 0.
// SyncVEToEntity:
// +0x29C = 1. DisconnectSFX / KillSfx: AddAll_1036D8 / _103750. teleportOUT / teleportIN: +0xF68 = 1 / 0 around
// ForEachChild_13BBC0 (+0xC4, 0 / 1). SetStateMode: +0xD14 = y. "AtomicOn." / "AtomicOff." + a keyword
// (StrEqualNoCaseN_1971F0, MatchKeyword4_195310): the atomics QueryWithCallback_1952D0 finds in +0xC4 (and in
// +0xEAC's
// +0x24 when that is another one) get flag 4 set / cleared in their +2 byte, the found list freed
// (OperatorDelete_2022E0)
// as it goes. Gives back what the code leaves in v0.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x124920, OnScriptCommand_124920, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const float x = ctx->f[12], y = ctx->f[13], z = ctx->f[14];
    const Frame frame(ctx, 0xA0);
    const uint32_t values = frame.at(0), msgAt10 = frame.at(0x10), msgAt20 = frame.at(0x20);
    auto is = [&](uint32_t text) { return call(rdram, ctx, runtime, 0x197160u, {name, text}) != 0; };
    // a message {handle, second} at msg to the handle, unless it is *0x701A70 (v0 = ifSame) or empty (v0 = ifEmpty)
    auto send = [&](uint32_t handle, uint32_t msg, uint32_t second, uint32_t ifSame, uint32_t ifEmpty) {
        if (handle == g.ld32(0x701A70u))
        {
            setReg(ctx, 2, ifSame);
            return;
        }
        if (g.ld32(handle) == 0)
        {
            setReg(ctx, 2, ifEmpty);
            return;
        }
        g.st32(msg + 0, handle);
        g.st32(msg + 4, second);
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    };
    // the same, its words stored first
    auto sendStored = [&](uint32_t handle, uint32_t msg) {
        g.st32(msg + 0, handle);
        g.st32(msg + 4, values);
        send(handle, msg, values, handle, 0);
    };
    // obj's method at slot (vtable at +0x34)
    auto method = [&](uint32_t self, uint32_t slot) {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {self + delta});
    };
    // sets or clears flag 4 of the atomics found in root, freeing the list as it goes
    auto mark = [&](uint32_t root, uint32_t key, bool on) {
        uint32_t node = call(rdram, ctx, runtime, 0x1952D0u, {root, key});
        while (node != 0)
        {
            const uint32_t atomic = g.ld32(node);
            if (atomic != 0)
                g.st8(atomic + 2, on ? (g.ld8(atomic + 2) | 4) : (g.ld8(atomic + 2) & 0xFB));
            const uint32_t next = g.ld32(node + 4);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            node = next;
        }
    };
    auto atomics = [&](uint32_t length, bool on) {
        const uint32_t key = call(rdram, ctx, runtime, 0x195310u, {name + length, 0xFFFFFFFFu});
        mark(g.ld32(obj + 0xC4), key, on);
        const uint32_t other = g.ld32(obj + 0xEAC);
        if (other == 0 || g.ld32(other + 0x24) == 0)
            return;
        if (g.ld32(other + 0x24) == g.ld32(obj + 0xC4))
        {
            setReg(ctx, 2, g.ld32(obj + 0xC4));
            return;
        }
        mark(g.ld32(other + 0x24), key, on);
    };

    const bool slowMo = is(0x68BED8u); // "SetSlowMo"
    ctx->f[12] = y;
    if (slowMo)
    {
        ctx->f[13] = x;
        call(rdram, ctx, runtime, 0x1D7588u);
    }
    else if (is(0x68BEE8u)) // "SetZoom"
    {
        g.stf(values + 4, x);
        g.stf(values + 8, z);
        g.stf(values + 0, y);
        ctx->f[0] = 0.0f;
        const uint32_t handle = g.ld32(setCC(ctx, FPU_C_LT_S(0.0f, y)) ? 0x6B44D8u : 0x6B44E0u);
        send(handle, msgAt10, values, 0x6B0000u, msgAt10);
    }
    else if (is(0x68BEF0u)) // "SetTnfAngle"
    {
        g.stf(values + 4, x);
        g.stf(values + 0, y);
        sendStored(g.ld32(0x6B44F0u), msgAt20);
    }
    else if (is(0x68BF00u)) // "SetTnfBias"
    {
        g.stf(values + 4, x);
        g.stf(values + 0, y);
        sendStored(g.ld32(0x6B44F8u), msgAt10);
    }
    else if (is(0x68BF10u)) // "SetTnfZoom"
    {
        g.stf(values + 4, x);
        g.stf(values + 0, y);
        sendStored(g.ld32(0x6B44E8u), msgAt10);
    }
    else if (is(0x68BF20u)) // "CameraShake"
    {
        const uint32_t camera = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        setReg(ctx, 5, camera); // a1
        method(camera, 0x298);
        g.stf(values + 8, z);
        g.st32(values + 0xC, 1);
        g.stf(values + 4, x);
        g.stf(values + 0, FPU_MUL_S(y, ctx->f[0]));
        if (setCC(ctx, FPU_C_LT_S(x, 0.0f)))
        {
            g.st32(values + 0xC, 0);
            g.st32(values + 4, 0x4BF099C0u); // 31536000: a year in seconds
        }
        ctx->f[0] = g.ldf(values + 8);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], 0.0f)))
        {
            ctx->f[0] = asFloat(0x3D99999Au); // 0.075
            g.stf(values + 8, ctx->f[0]);
        }
        send(g.ld32(0x6B4510u), msgAt10, values, 0x6B0000u, msgAt10);
    }
    else if (is(0x68BF30u)) // "IncrementAnger"
    {
        const uint32_t anger = g.ld32(obj + 0xDDC) + 1;
        g.st32(obj + 0xDDC, anger);
        setReg(ctx, 2, anger);
    }
    else if (is(0x68BF40u)) // "ResetAnger"
        g.st32(obj + 0xDDC, 0);
    else if (is(0x68BF50u)) // "SyncGrabPositions"
    {
        call(rdram, ctx, runtime, 0x1272E0u, {obj});
        g.st32(obj + 0x14B4, 1);
        setReg(ctx, 2, 1);
    }
    else if (is(0x68BF68u)) // "EnableEntCollision"
        g.st32(obj + 0xCD8, 0);
    else if (is(0x68BF80u)) // "CancelGrab"
        send(g.ld32(0x6B4610u), values, obj, 0x6B0000u, 0);
    else if (is(0x68BF90u)) // "SetGrabSyncStage"
    {
        const int32_t stage = cvtWS(y);
        ctx->f[0] = asFloat(static_cast<uint32_t>(stage));
        const uint32_t handle = g.ld32(0x6B4618u);
        send(handle, values, static_cast<uint32_t>(stage), handle, 0);
    }
    else if (is(0x68BFA8u)) // "GrabCameraStart"
    {
        setReg(ctx, 5, 0x690000u); // a1: the upper half of the next name, loaded either way
        const uint32_t answer = method(obj, 0x1E0);
        const uint32_t handle = g.ld32(0x6B4500u);
        send(handle, values, answer, handle, 0);
    }
    else if (is(0x68BFB8u)) // "GrabCameraEnd"
        send(g.ld32(0x6B4508u), values, 0, 0x6B0000u, 0);
    else if (is(0x68BFC8u)) // "GrabEnd"
        send(g.ld32(0x6B4608u), values, 0, 0x6B0000u, 0);
    else if (is(0x68BFD0u)) // "SyncVEToEntity"
    {
        g.st32(obj + 0x29C, 1);
        setReg(ctx, 2, 1);
    }
    else if (is(0x68BFE0u)) // "DisconnectSFX"
        call(rdram, ctx, runtime, 0x1036D8u, {obj});
    else if (is(0x68BFF0u)) // "KillSfx"
        call(rdram, ctx, runtime, 0x103750u, {obj});
    else if (is(0x68BFF8u)) // "teleportOUT"
    {
        g.st32(obj + 0xF68, 1);
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 0u});
    }
    else if (is(0x68C008u)) // "teleportIN"
    {
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 1u});
        g.st32(obj + 0xF68, 0);
    }
    else if (is(0x68C018u)) // "SetStateMode"
        g.stf(obj + 0xD14, y);
    else if (call(rdram, ctx, runtime, 0x1971F0u, {name, 0x68C028u, 9u}) != 0) // "AtomicOn." + a keyword
        atomics(9, true);
    else if (call(rdram, ctx, runtime, 0x1971F0u, {name, 0x68C038u, 10u}) != 0) // "AtomicOff." + a keyword
        atomics(10, false);
    retVoid(ctx);
}
