// 0x100A10 PlayAnim_100A10(obj, anim, a2 = +0x1E0 value, a3 = slot +0x2C, t0 = slot +0x30, t1 = keep +0x2A4,
// t2 = slot +0x34 and keep the frame matrix, f12 = blend time): starts animation anim (records of 0x60 bytes at
// +0xD8)
// on obj's two animation slots (+0x100 + 0x40 * i; +0xDC the current one, +0x180 / +0x184 the new / old slot). After
// ApplyRootMotion_1015B8 (0x1015B8) when +0x29C is set: a blend time under 1/60 switches at once (+0x1A0 = anim,
// +0x1A4 =
// -1, +0x1B4 = 0, the new slot's pose is the main one: _275570 (0x275570), StepTowards_276498 (0x276498)); otherwise
// the pending anim (+0x1A4) becomes the current (or StartAnim_102258 (0x102258) when there is none), the old pose is
// copied into the new slot (CopyImagePixels_276460 (0x276460), the second image's rows too with MemCopy1D7F70_1D7F70
// (0x1D7F70) when +0x2A4 is set), +0x1A4 = anim and +0x1B0 / +0x1B4 = blend time. Either way the new slot is cleared
// and takes a3 / t0 / t2, the frame matrix (+0x40) is kept at +0x2C0 when t2 is set, +0x1C8 = +0x2A8 = 1 and +0x2A4 =
// 0
// unless t1. Returns 1.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x100A10, PlayAnim_100A10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), anim = arg(ctx, 1), value = arg(ctx, 2), slotWord = arg(ctx, 3);
    const uint32_t slotTime = arg(ctx, 4), keepCopy = arg(ctx, 5), slotLink = arg(ctx, 6);
    const float blend = ctx->f[12];
    const Frame frame(ctx, 0x90);
    const uint32_t kNoAnim = 0xFFFFFFFFu;
    const bool instant = setCC(ctx, FPU_C_LT_S(blend, asFloat(0x3C888889u))); // 1/60
    if (g.ld32(obj + 0x29C) != 0)
        call(rdram, ctx, runtime, 0x1015B8u, {obj});
    if (!instant)
    {
        const uint32_t pending = g.ld32(obj + 0x1A4);
        if (pending == kNoAnim)
        {
            call(rdram, ctx, runtime, 0x102258u, {obj});
        }
        else
        {
            g.st32(obj + 0x1A0, pending);
            if (g.ld32(obj + 0x2A4) != 0)
            {
                const uint32_t newPose = g.ld32(g.ld32(obj + 0x180) + 0x28);
                call(rdram, ctx, runtime, 0x276460u, {newPose, g.ld32(g.ld32(obj + 0xEC) + 0x20)});
                const uint32_t dst = g.ld32(g.ld32(obj + 0x180) + 0x28), src = g.ld32(g.ld32(obj + 0xF0) + 0x20);
                const uint32_t dstPitch = g.ld32(dst + 0x24);
                setReg(ctx, 7, dst); // a3 / t0: left
                setReg(ctx, 8, dstPitch);
                const uint32_t at = g.ld32(src + 0x34) * dstPitch + dst + 0x4C;
                call(rdram, ctx, runtime, 0x1D7F70u, {at, src + 0x4C, g.ld32(src + 0x24) * g.ld32(src + 0x2C)});
            }
            else
            {
                const uint32_t newPose = g.ld32(g.ld32(obj + 0x180) + 0x28);
                call(rdram, ctx, runtime, 0x276460u, {newPose, g.ld32(g.ld32(obj + 0x184) + 0x28)});
            }
        }
    }
    // switch slots: the current becomes the old one
    const uint32_t current = g.ld32(obj + 0xDC), other = current ^ 1;
    const uint32_t oldMain = g.ld32(obj + 0x1D0);
    if (instant)
    {
        g.st32(obj + 0x1A0, anim);
        g.st32(obj + 0x1A4, kNoAnim);
        g.st32(obj + 0x1B4, 0);
    }
    else
    {
        g.st32(obj + 0x1A4, anim);
        g.stf(obj + 0x1B4, blend);
        g.stf(obj + 0x1B0, blend);
    }
    g.st32(obj + 0x184, obj + 0x100 + (current << 6));
    g.st32(obj + 0xDC, other);
    const uint32_t slot = obj + 0x100 + (other << 6);
    g.st32(obj + 0x180, slot);
    if (oldMain == 0)
        g.st32(obj + 0x198, g.ld32(slot + 0x28));
    if (instant)
        setReg(ctx, 6, oldMain); // a2: left
    g.st32(g.ld32(obj + 0x180) + 0x2C, slotWord);
    for (uint32_t o : {0x0u, 0x8u, 0x4u, 0x14u, 0x18u, 0x10u, 0x20u, 0x24u})
        g.st32(g.ld32(obj + 0x180) + o, 0);
    g.st32(g.ld32(obj + 0x180) + 0x30, slotTime);
    g.st32(g.ld32(obj + 0x180) + 0x34, slotLink);
    if (slotLink != 0)
    {
        const uint32_t matrix = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t o = 0; o < 0x40; o += 4)
            g.st32(obj + 0x2C0 + o, g.ld32(matrix + o));
        setReg64(ctx, 6, g.ld64(matrix + 0x38)); // a2: left by the copy
    }
    // the new slot's pose gets the animation
    const uint32_t pose = instant ? g.ld32(g.ld32(obj + 0xEC) + 0x20) : g.ld32(g.ld32(obj + 0x180) + 0x28);
    const uint32_t started = instant ? g.ld32(obj + 0x1A0) : g.ld32(obj + 0x1A4);
    call(rdram, ctx, runtime, 0x275570u, {pose, g.ld32(g.ld32(obj + 0xD8) + started * 0x60 + 0x24)});
    ctx->f[12] = 0.0f;
    const uint32_t poseNow = instant ? g.ld32(g.ld32(obj + 0xEC) + 0x20) : g.ld32(g.ld32(obj + 0x180) + 0x28);
    call(rdram, ctx, runtime, 0x276498u, {poseNow});
    if (instant)
    {
        g.st32(obj + 0x1D0, 1);
        g.st32(obj + 0x198, g.ld32(g.ld32(obj + 0xEC) + 0x20));
    }
    g.st32(obj + 0x1E0, value);
    g.st32(obj + 0x2A8, 1);
    g.st32(obj + 0x1C8, 1);
    if (keepCopy == 0)
        g.st32(obj + 0x2A4, 0);
    ret(ctx, 1);
}
