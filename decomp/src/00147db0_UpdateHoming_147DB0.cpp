// 0x147DB0 UpdateHoming_147DB0(obj, dt): moves a homing object (a moth / flying item) along its path of targets. A
// pause (+0x140, +0x144 counting down by dt) holds it. Otherwise, by the leg it is on (+0x13C), reaching the end
// point
// +0x12C (outbound) or +0x120 (back) (IsNearPart40_148630 (0x148630)) sends the handle +0x110 / +0x118 a message
// (when
// its count +0x116 / +0x11E is above 0, NotifyAndRelease_1FF460 (0x1FF460)) and flips the leg when +0x130 allows it
// (else InitPart38_148470 (0x148470)). Reaching the current target +0x128 tells the handle +0x108 (count +0x10E),
// makes
// it the last target (+0x124), starts its pause (its +0x54), and takes its next target (+0x4C outbound, +0x50 back)
// by
// name into +0xE8 (Call1FEB08Then1FE690_1FF380 (0x1FF380) with 0x691360; the handle's answer), aiming at it
// (AimVelocityAt_1484E8 (0x1484E8)) or, with none, InitPart38. Between targets it flies on at its velocity +0x148
// (its
// length times dt a step; the last step lands on the target, the velocity then being the gap over dt, else it is
// re-aimed), moving its frame (GetPart40_13C330 (0x13C330), ClearFlags20003_24B650 (0x24B650),
// LinkIntoList731084_2264B8 (0x2264B8)). Returns what the game leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x147DB0, UpdateHoming_147DB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t msg = frame.at(0), gap = frame.at(0x10);
    const uint32_t kNone = 0x701A70u; // the empty handle
    if (g.ld32(obj + 0x140) != 0)
    {
        const uint32_t paused = g.ld32(obj + 0x140);
        ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x144), dt);
        g.stf(obj + 0x144, ctx->f[0]);
        if (!setCC(ctx, FPU_C_LE_S(ctx->f[0], 0.0f)))
        {
            ret(ctx, paused);
            return;
        }
        g.st32(obj + 0x140, 0);
    }
    // a message {handle, obj} when the count (a halfword) is above 0
    auto tell = [&](uint32_t countAt, uint32_t handleAt) {
        if (static_cast<int16_t>(g.ld16(obj + countAt)) <= 0)
            return;
        const uint32_t handle = g.ld32(obj + handleAt);
        g.st32(msg, handle);
        g.st32(msg + 4, obj);
        if (handle != g.ld32(kNone) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
    };
    uint32_t v0 = g.ld32(obj + 0x13C);
    if (v0 == 0)
    {
        const uint32_t end = g.ld32(obj + 0x12C);
        if (end != 0 && call(rdram, ctx, runtime, 0x148630u, {obj, end}) != 0)
        {
            tell(0x116, 0x110);
            if (g.ld32(obj + 0x130) == 0)
            {
                call(rdram, ctx, runtime, 0x148470u, {obj});
                retVoid(ctx);
                return;
            }
            g.st32(obj + 0x13C, 1);
            ret(ctx, 1);
            return;
        }
        v0 = 0;
    }
    else
    {
        const uint32_t start = g.ld32(obj + 0x120);
        if (start != 0)
        {
            v0 = call(rdram, ctx, runtime, 0x148630u, {obj, start});
            if (v0 != 0)
            {
                tell(0x11E, 0x118);
                const uint32_t allow = g.ld32(obj + 0x130);
                if (allow == 0)
                {
                    call(rdram, ctx, runtime, 0x148470u, {obj});
                    retVoid(ctx);
                    return;
                }
                g.st32(obj + 0x13C, 0);
                ret(ctx, allow);
                return;
            }
        }
    }
    const uint32_t target = g.ld32(obj + 0x128);
    if (target == 0)
    {
        ret(ctx, v0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x148630u, {obj, target}) != 0)
    {
        tell(0x10E, 0x108);
        const uint32_t reached = g.ld32(obj + 0x128);
        g.st32(obj + 0x124, reached);
        const float pause = g.ldf(reached + 0x54);
        ctx->f[0] = 0.0f;
        if (setCC(ctx, FPU_C_LT_S(0.0f, pause)))
        {
            g.stf(obj + 0x144, pause);
            g.st32(obj + 0x140, 1);
        }
        bool aimed = false;
        const uint32_t name = g.ld32(g.ld32(obj + 0x128) + (g.ld32(obj + 0x13C) != 0 ? 0x50 : 0x4C));
        setReg(ctx, 5, name);
        if (name != 0)
        {
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xE8, name, 0x691360u});
            const uint32_t handle = g.ld32(obj + 0xE8);
            g.st32(msg, handle);
            g.st32(msg + 4, 0);
            if (handle != g.ld32(kNone) && g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {msg});
            const uint32_t next = g.ld32(msg + 4);
            if (next != 0)
            {
                g.st32(obj + 0x128, next);
                aimed = true;
            }
        }
        else
        {
            setReg(ctx, 6, 0x690000u); // a2: left from a lui
        }
        if (aimed)
            call(rdram, ctx, runtime, 0x1484E8u, {obj, g.ld32(obj + 0x124), g.ld32(obj + 0x128)});
        else
            call(rdram, ctx, runtime, 0x148470u, {obj});
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x24EAA0u, {obj + 0x148});
    const float step = FPU_MUL_S(ctx->f[0], dt);
    for (uint32_t c = 0; c < 0xC; c += 4)
    {
        const uint32_t to = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(obj + 0x128)});
        const uint32_t from = call(rdram, ctx, runtime, 0x13C330u, {obj});
        g.stf(gap + c, FPU_SUB_S(g.ldf(to + c), g.ldf(from + c)));
    }
    call(rdram, ctx, runtime, 0x24EAA0u, {gap});
    if (setCC(ctx, FPU_C_LT_S(ctx->f[0], step)))
    {
        if (dt == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        const float k = FPU_DIV_S(1.0f, dt);
        g.stf(obj + 0x148, FPU_MUL_S(g.ldf(gap + 0), k));
        g.stf(obj + 0x150, FPU_MUL_S(g.ldf(gap + 8), k));
        g.stf(obj + 0x14C, FPU_MUL_S(g.ldf(gap + 4), k));
    }
    else
    {
        call(rdram, ctx, runtime, 0x1484E8u, {obj, g.ld32(obj + 0x124), g.ld32(obj + 0x128)});
    }
    for (uint32_t c = 0; c < 0xC; c += 4)
    {
        const uint32_t p = call(rdram, ctx, runtime, 0x13C330u, {obj});
        g.stf(p + c, FPU_ADD_S(g.ldf(p + c), FPU_MUL_S(g.ldf(obj + 0x148 + c), dt)));
    }
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
