// 0x123480 UpdateActions_123480(obj, dt, force): runs obj's action state machine (the entry at obj+0x320) for a
// frame.
// The entry ticks (Tick_1A0650 (0x1A0650), _19F830 (0x19F830), UpdateParts_19FBF8 (0x19FBF8), _19F9F0 (0x19F9F0));
// then,
// while a transition fires (PickTransitionByConditions_19F630 (0x19F630)) or force is set (once), the new action
// starts:
// Call19FF28Then19FF28_126170 (0x126170), obj's method +0x280 may pick the motion (else the entry's table +0x848 at
// +0x80C; a picked one equal to +0x1A0 is none), StartAction_123820 (0x123820); mode 2 marks the range from
// GetFloatOf198_102530 (0x102530) / GetFloat4Of19C_102540 (0x102540) (MarkInRange_1A0278 (0x1A0278)); method +0xB8
// (1 for mode 2); the entry's times are kept (GetCurrentFloatC_102578 (0x102578)); after 50 rounds method +0xB0 is
// told
// 0x68BE50. With no new action method +0x280 may still switch the motion. Then method +0x288 (dt), +0xE64 / +0xC80
// when
// an action started, and the action's +0x830 compared with +0xCA8 and the answer of +0x44's method +0x48 against
// +0xCA0
// (ClearFields_126248 (0x126248)); last Aim_126098 (0x126098) with dt.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x123480, UpdateActions_123480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t force = arg(ctx, 1);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xC0);
    const uint32_t picked = frame.at(0), switched = frame.at(4);
    const uint32_t entry = obj + 0x320;
    bool started = false;
    int32_t rounds = 0;
    call(rdram, ctx, runtime, 0x1A0650u, {entry});
    call(rdram, ctx, runtime, 0x19F830u, {entry, 0});
    call(rdram, ctx, runtime, 0x19FBF8u, {entry, obj});
    call(rdram, ctx, runtime, 0x19F9F0u, {entry, obj});
    for (;;)
    {
        const bool fire = call(rdram, ctx, runtime, 0x19F630u, {obj + 0x320}) != 0 || force != 0;
        if (!fire)
            break;
        call(rdram, ctx, runtime, 0x126170u, {obj});
        started = true;
        force = 0;
        g.st32(picked, 0xFFFFFFFFu);
        ++rounds;
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x280));
        const uint32_t method = g.ld32(vtable + 0x284);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, picked});
        const uint32_t chosen = reg(ctx, 2) != 0 ? 1u : 0u;
        uint32_t motion = g.ld32(picked);
        if (chosen == 0)
            motion = g.ld32(g.ld32(entry + 0x848) + g.ld32(entry + 0x80C) * 4);
        else if (g.ld32(obj + 0x1A0) == motion)
            motion = 0xFFFFFFFFu;
        call(rdram, ctx, runtime, 0x123820u, {obj, motion, chosen, 0, chosen});
        if (g.ld32(entry + 0x834) == 2)
        {
            call(rdram, ctx, runtime, 0x102530u, {obj});
            const float from = ctx->f[0];
            call(rdram, ctx, runtime, 0x102540u, {obj});
            ctx->f[13] = ctx->f[0];
            ctx->f[12] = from;
            call(rdram, ctx, runtime, 0x1A0278u, {entry});
            const uint32_t vtable2 = g.ld32(obj + 0x34);
            const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xB8));
            const uint32_t method2 = g.ld32(vtable2 + 0xBC);
            setReg(ctx, 2, vtable2);
            setReg(ctx, 3, method2);
            call(rdram, ctx, runtime, method2, {obj + delta2, 1});
        }
        else
        {
            const uint32_t vtable3 = g.ld32(obj + 0x34);
            const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0xB8));
            const uint32_t method3 = g.ld32(vtable3 + 0xBC);
            setReg(ctx, 2, vtable3);
            setReg(ctx, 3, method3);
            call(rdram, ctx, runtime, method3, {obj + delta3, 0});
        }
        call(rdram, ctx, runtime, 0x102530u, {obj});
        const float before1 = g.ldf(entry + 0x81C);
        g.stf(entry + 0x81C, ctx->f[0]);
        g.stf(entry + 0x820, before1);
        call(rdram, ctx, runtime, 0x102540u, {obj});
        const float before2 = g.ldf(entry + 0x828);
        g.stf(entry + 0x828, ctx->f[0]);
        g.stf(entry + 0x82C, before2);
        call(rdram, ctx, runtime, 0x102578u, {obj});
        g.stf(entry + 0x824, ctx->f[0]);
        call(rdram, ctx, runtime, 0x19FBF8u, {entry, obj});
        call(rdram, ctx, runtime, 0x19F830u, {entry, 0});
        if (rounds >= 50)
        {
            const uint32_t vtable4 = g.ld32(obj + 0x34);
            const int32_t delta4 = static_cast<int16_t>(g.ld16(vtable4 + 0xB0));
            const uint32_t method4 = g.ld32(vtable4 + 0xB4);
            setReg(ctx, 3, vtable4);
            setReg(ctx, 2, method4);
            call(rdram, ctx, runtime, method4, {obj + delta4, 0x68BE50u});
        }
    }
    if (!started)
    {
        g.st32(switched, 0xFFFFFFFFu);
        const uint32_t vtable5 = g.ld32(obj + 0x34);
        const int32_t delta5 = static_cast<int16_t>(g.ld16(vtable5 + 0x280));
        const uint32_t method5 = g.ld32(vtable5 + 0x284);
        setReg(ctx, 3, vtable5);
        setReg(ctx, 2, method5);
        call(rdram, ctx, runtime, method5, {obj + delta5, switched});
        const uint32_t found = reg(ctx, 2);
        const uint32_t motion = g.ld32(switched);
        setReg(ctx, 5, motion);
        if (found != 0 && g.ld32(obj + 0x1A0) != motion)
        {
            setReg(ctx, 6, 1);
            if (motion != 0xFFFFFFFFu)
            {
                call(rdram, ctx, runtime, 0x123820u, {obj, motion, 1, 1, 1});
                call(rdram, ctx, runtime, 0x102530u, {obj});
                const float before1 = g.ldf(entry + 0x81C);
                g.stf(entry + 0x81C, ctx->f[0]);
                g.stf(entry + 0x820, before1);
                call(rdram, ctx, runtime, 0x102540u, {obj});
                const float before2 = g.ldf(entry + 0x828);
                g.stf(entry + 0x828, ctx->f[0]);
                g.stf(entry + 0x82C, before2);
                call(rdram, ctx, runtime, 0x102578u, {obj});
                g.stf(entry + 0x824, ctx->f[0]);
                call(rdram, ctx, runtime, 0x19FBF8u, {entry, obj});
            }
        }
    }
    ctx->f[12] = dt;
    const uint32_t vtable6 = g.ld32(obj + 0x34);
    const int32_t delta6 = static_cast<int16_t>(g.ld16(vtable6 + 0x288));
    const uint32_t method6 = g.ld32(vtable6 + 0x28C);
    setReg(ctx, 2, vtable6);
    setReg(ctx, 3, method6);
    call(rdram, ctx, runtime, method6, {obj + delta6});
    if (started)
    {
        g.st32(obj + 0xE64, 0);
        if (g.ld32(entry + 0x83C) >> 2 & 1)
            g.st32(obj + 0xE64, 1);
        g.st32(obj + 0xC80, 0);
    }
    const uint32_t action = g.ld32(entry + 0x830);
    const uint32_t vtable7 = g.ld32(obj + 0x44 + 0x4);
    const int32_t delta7 = static_cast<int16_t>(g.ld16(vtable7 + 0x48));
    const uint32_t method7 = g.ld32(vtable7 + 0x4C);
    setReg(ctx, 3, vtable7);
    setReg(ctx, 2, method7);
    call(rdram, ctx, runtime, method7, {obj + 0x44 + delta7, obj + 0x44});
    const uint32_t busy = reg(ctx, 2);
    if (action != g.ld32(obj + 0xCA8))
    {
        g.st32(obj + 0xCA8, action);
        call(rdram, ctx, runtime, 0x126248u, {obj});
    }
    if (busy != 0)
    {
        if (g.ld32(obj + 0xCA0) == 0)
            g.st32(obj + 0xCA0, 1);
    }
    else if (g.ld32(obj + 0xCA0) != 0)
    {
        g.st32(obj + 0xCA0, 0);
        call(rdram, ctx, runtime, 0x126248u, {obj});
        g.st32(obj + 0xCA8, 0xFFFFFFFFu);
    }
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x126098u, {obj});
    retVoid(ctx);
}
