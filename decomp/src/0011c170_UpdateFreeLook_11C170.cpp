// 0x11C170 UpdateFreeLook_11C170(cam, dt): reads three inputs through their references (func_1FF460 (0x1FF460)
// fills each value; a reference equal to the empty one at 0x701A70, or with no target, gives 0): +0xE0 above 0.5 ends
// the look (+0x110 = 1, func_1FF260 (0x1FF260)(+0x38, 0x6F8908, 0, 0x8000)). Otherwise +0xD0 and +0xD8 give the yaw
// (-value * +0xF4) and pitch (value * +0xF4) wanted; the yaw +0xF8 and pitch +0xFC move towards them by at most dt *
// +0xF0.
// The frame (+0x40) gets the base matrix +0x90 back, is turned by both (func_24B8C8 (0x24B8C8) about 0x68B398 and
// 0x68B3A8)
// and moved by +0x104 (func_24BCD0 (0x24BCD0)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11C170, UpdateFreeLook_11C170, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    // each input is a (reference, value) pair on the stack
    auto readInput = [&](uint32_t pair, uint32_t ref) {
        g.st32(pair + 4, 0);
        g.st32(pair + 0, ref);
        if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {pair});
        return g.ldf(pair + 4);
    };
    const float done = readInput(frame.at(0), g.ld32(cam + 0xE0));
    ctx->f[1] = done;
    ctx->f[0] = 0.5f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], done)))
    {
        g.st32(cam + 0x110, 1);
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {cam + 0x38, 0x6F8908u, 0, 0x8000})), retVoid(ctx));
        return;
    }
    const float yawIn = readInput(frame.at(0x10), g.ld32(cam + 0xD0));
    const float pitchIn = readInput(frame.at(0x20), g.ld32(cam + 0xD8));
    const float scale = g.ldf(cam + 0xF4), yaw = g.ldf(cam + 0xF8);
    const float maxStep = FPU_MUL_S(dt, g.ldf(cam + 0xF0));
    float newYaw = FPU_MUL_S(yawIn, FPU_NEG_S(scale));
    float newPitch = FPU_MUL_S(pitchIn, scale);
    float diff = FPU_SUB_S(newYaw, yaw);
    if (setCC(ctx, FPU_C_OLT_S(maxStep, diff)))
        newYaw = FPU_ADD_S(yaw, maxStep);
    else if (setCC(ctx, FPU_C_OLT_S(diff, FPU_NEG_S(maxStep))))
        newYaw = FPU_SUB_S(yaw, maxStep);
    const float pitch = g.ldf(cam + 0xFC);
    diff = FPU_SUB_S(newPitch, pitch);
    if (setCC(ctx, FPU_C_OLT_S(maxStep, diff)))
        newPitch = FPU_ADD_S(pitch, maxStep);
    else if (setCC(ctx, FPU_C_OLT_S(diff, FPU_NEG_S(maxStep))))
        newPitch = FPU_SUB_S(pitch, maxStep);
    const uint32_t m = g.ld32(cam + 0x40) + 0x10;
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(m + i, g.ld32(cam + 0x90 + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(cam + 0xC8 + 4)) << 32 | g.ld32(cam + 0xC8)); // a3: left by the copy
    ctx->f[12] = newYaw;
    call(rdram, ctx, runtime, 0x24B8C8u, {m, 0x68B398u, 1});
    ctx->f[12] = newPitch;
    call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(cam + 0x40) + 0x10, 0x68B3A8u, 1});
    const uint32_t v0 = call(rdram, ctx, runtime, 0x24BCD0u, {g.ld32(cam + 0x40) + 0x10, cam + 0x104, 1});
    g.stf(cam + 0xFC, newPitch);
    g.stf(cam + 0xF8, newYaw);
    ret(ctx, v0);
}
