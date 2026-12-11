// 0x101200 TakeRootMotion_101200(obj): takes the root bone's motion out of the animation for this frame. The move
// (+0x1F0) and the turn move (+0x200) are cleared; then by the root-motion block (+0x180) mode: +0x2C moves (the root
// bone of +0x198's frame +0x210 gives its new position, the step is the change from the last one, +0x10, and the bone
// is put back to the origin; the step goes to +0x1F0 unless +0x2AC skips it once), +0x30 the same into +0x200, +0x34
// turns too (the bone's rotation as an angle about the up axis, _293450 (0x293450), 360 less it when the axis points
// down; the change from the last angle +0x24 goes to +0x20 and +0x2B0, the bone's rotation reset). With no animation
// (+0x1C8) the bone and the block are cleared. Returns what the game leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x101200, TakeRootMotion_101200, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t axis = frame.at(0), angle = frame.at(0x10);
    for (uint32_t c = 0; c < 0xC; c += 4)
    {
        g.st32(obj + 0x1F0 + c, 0);
        g.st32(obj + 0x200 + c, 0);
    }
    const uint32_t block = g.ld32(obj + 0x180);
    auto rootBone = [&]() {
        const uint32_t anim = g.ld32(obj + 0x198);
        return anim + g.ld32(obj + 0x210) * g.ld32(anim + 0x24) + 0x4C;
    };
    // the step: the bone's position less the last one (+0x10), which becomes the new last; the bone goes to the origin
    auto takeStep = [&](uint32_t bone) {
        g.stu64(block, g.ldu64(bone + 0x18));
        g.st32(block + 8, g.ld32(bone + 0x20));
        const uint32_t b = g.ld32(obj + 0x180);
        for (uint32_t c = 0; c < 0xC; c += 4)
        {
            ctx->f[0] = g.ldf(b + 0x10 + c);
            g.stf(b + c, FPU_SUB_S(g.ldf(b + c), ctx->f[0]));
        }
        const uint32_t b2 = g.ld32(obj + 0x180);
        g.stu64(b2 + 0x10, g.ldu64(bone + 0x18));
        g.st32(b2 + 0x18, g.ld32(bone + 0x20));
        g.st32(bone + 0x20, 0);
        g.st32(bone + 0x18, 0);
        g.st32(bone + 0x1C, 0);
    };
    auto clearAll = [&](uint32_t bone) {
        g.st32(bone + 0x20, 0);
        g.st32(bone + 0x18, 0);
        g.st32(bone + 0x1C, 0);
        const uint32_t b = g.ld32(obj + 0x180);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.st32(b + c, 0);
        const uint32_t b2 = g.ld32(obj + 0x180);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.st32(b2 + 0x10 + c, 0);
        return b2 + 0x10;
    };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    if (g.ld32(block + 0x2C) != 0)
    {
        const uint32_t bone = rootBone();
        if (g.ld32(obj + 0x1C8) == 0)
        {
            ret(ctx, clearAll(bone));
            return;
        }
        takeStep(bone);
        const uint32_t skip = g.ld32(obj + 0x2AC);
        if (skip != 0)
        {
            g.st32(obj + 0x2AC, 0);
            ret(ctx, skip);
            return;
        }
        copy3(obj + 0x1F0, g.ld32(obj + 0x180));
        g.st32(obj + 0x2AC, 0);
        ret(ctx, g.ld32(obj + 0x180));
        return;
    }
    if (g.ld32(block + 0x30) != 0)
    {
        const uint32_t bone = rootBone();
        if (g.ld32(obj + 0x1C8) == 0)
        {
            const uint32_t last = clearAll(bone);
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.st32(obj + 0x200 + c, 0);
            ret(ctx, last);
            return;
        }
        takeStep(bone);
        copy3(obj + 0x200, g.ld32(obj + 0x180));
        ret(ctx, g.ld32(obj + 0x180));
        return;
    }
    if (g.ld32(block + 0x34) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t bone = rootBone();
    const uint32_t lastZ = g.ld32(bone + 0x20);
    takeStep(bone);
    setReg(ctx, 7, lastZ); // a3: left from the copy
    call(rdram, ctx, runtime, 0x293450u, {bone + 8, axis, angle});
    const float zero = 0.0f;
    if (setCC(ctx, FPU_C_LT_S(g.ldf(axis + 4), zero)))
        g.stf(angle, FPU_SUB_S(360.0f, g.ldf(angle)));
    g.stf(bone + 0x10, zero);
    g.stf(bone + 0x14, 1.0f);
    g.stf(bone + 0x8, zero);
    g.stf(bone + 0xC, zero);
    const uint32_t b = g.ld32(obj + 0x180);
    g.stf(b + 0x20, FPU_SUB_S(g.ldf(angle), g.ldf(b + 0x24)));
    g.stf(g.ld32(obj + 0x180) + 0x24, g.ldf(angle));
    const uint32_t b2 = g.ld32(obj + 0x180);
    ctx->f[0] = g.ldf(b2 + 0x20);
    g.stf(obj + 0x2B0, ctx->f[0]);
    copy3(obj + 0x1F0, b2);
    setReg64(ctx, 2, g.ldu64(b2));
    retVoid(ctx);
}
