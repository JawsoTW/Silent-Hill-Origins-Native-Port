// 0x100E50 PlayAnimation_100E50(obj, anim, flag, f12 blend): swaps the two motion slots (+0x188[+0xE0]: the old
// one to +0x194, the new one to +0x190, and to +0x19C when nothing played, +0x1D4) and starts anim's motion ((+0xD8 +
// anim * 0x60)->+0x24, func_275570 (0x275570), then func_276498 (0x276498)(.., 0)). Under 1/60 s of blend it plays on
// the model's own slot ((+0xF0)->+0x20) with no blend (+0x1AC = -1, +0x1A8 = anim); otherwise the old motion is kept
// (func_276460 (0x276460) or func_102330 (0x102330)) and blended over +0x1B8 / +0x1BC. Sets +0x1CC, +0x1E4 = flag,
// +0x2A4. Returns 1.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x100E50, PlayAnimation_100E50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), anim = arg(ctx, 1), flag = arg(ctx, 2);
    const float blend = ctx->f[12];
    const uint32_t slots = obj + 0x188;
    auto swapSlots = [&]() {
        const uint32_t side = g.ld32(obj + 0xE0);
        const uint32_t old = g.ld32(slots + (side << 2));
        g.st32(obj + 0xE0, side ^ 1);
        g.st32(obj + 0x194, old);
        const uint32_t fresh = g.ld32(slots + ((side ^ 1) << 2));
        g.st32(obj + 0x190, fresh);
        if (g.ld32(obj + 0x1D4) == 0)
            g.st32(obj + 0x19C, fresh);
    };
    auto motionOf = [&](uint32_t index) { return g.ld32(index * 0x60 + g.ld32(obj + 0xD8) + 0x24); };
    if (setCC(ctx, FPU_C_OLT_S(blend, asFloat(0x3C888889u)))) // 1/60
    {
        g.st32(obj + 0x1A8, anim);
        g.st32(obj + 0x1AC, 0xFFFFFFFFu);
        swapSlots();
        call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xF0) + 0x20), motionOf(anim)});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xF0) + 0x20)});
        const uint32_t model = g.ld32(obj + 0xF0);
        setReg(ctx, 5, model);
        setReg(ctx, 4, g.ld32(model + 0x20));
        g.st32(obj + 0x1CC, 1);
        g.st32(obj + 0x19C, g.ld32(model + 0x20));
        g.st32(obj + 0x1E4, flag);
        g.st32(obj + 0x1D4, 1);
        g.st32(obj + 0x2A4, 1);
        setReg(ctx, 3, 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t last = g.ld32(obj + 0x1AC);
    if (last != 0xFFFFFFFFu)
    {
        g.st32(obj + 0x1A8, last);
        call(rdram, ctx, runtime, 0x276460u, {g.ld32(obj + 0x190), g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    }
    else
        call(rdram, ctx, runtime, 0x102330u, {obj, anim});
    g.st32(obj + 0x1AC, anim);
    g.stf(obj + 0x1BC, blend);
    g.stf(obj + 0x1B8, blend);
    swapSlots();
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x190), motionOf(g.ld32(obj + 0x1AC))});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(obj + 0x190)});
    g.st32(obj + 0x1E4, flag);
    g.st32(obj + 0x1CC, 1);
    g.st32(obj + 0x2A4, 1);
    setReg(ctx, 3, 1);
    ret(ctx, 1);
}
