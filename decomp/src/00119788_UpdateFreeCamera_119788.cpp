// 0x119788 UpdateFreeCamera_119788(obj, f12 = dt): moves the free (debug) camera frame +0x40 by five input
// values, each read through its handle (+0xB8 mode, +0x98 turn, +0xA0 pitch/move, +0xA8 side, +0xB0 up) with
// NotifyAndRelease_1FF460 (0x1FF460) into the 2nd word of a {handle, 0} pair; the last four get a dead zone (|v| <
// 0.5
// reads as 0). With the frame's matrix (RwFrameGetLTM_226528 (0x226528)): when the mode value is below -0.9 it moves
// along "at" by dt * pitch * +0x90 (Destroy24BCD0And2264B8_226760 (0x226760), combine 2) and turns about Y by
// dt * turn * +0x8C (RwFrameRotate_2267D8 (0x2267D8)); otherwise it turns about X by dt * pitch * +0x8C and about Z
// by
// dt * turn * +0x8C. Then it moves along "up" by dt * up * +0x94 and along "right" by dt * side * +0x94.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x119788, UpdateFreeCamera_119788, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    const uint32_t vec = frame.at(0);
    const uint32_t kNone = 0x701A70u; // the empty handle
    // value i through the handle at +handleAt; 0 when there is none
    auto read = [&](uint32_t i, uint32_t handleAt) {
        const uint32_t pair = frame.at(0x10 + 0x10 * i);
        const uint32_t handle = g.ld32(obj + handleAt);
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        if (handle != g.ld32(kNone) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {pair});
        return g.ld32(pair + 4);
    };
    // a value with the dead zone: -0.5 < v < 0.5 reads as 0
    auto deadZone = [&](uint32_t i, uint32_t handleAt) {
        const uint32_t word = read(i, handleAt);
        if (word == 0)
            return 0.0f;
        const float v = asFloat(word);
        ctx->f[0] = 0.5f;
        if (!setCC(ctx, FPU_C_LT_S(v, ctx->f[0])))
            return v;
        ctx->f[0] = -0.5f;
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], v)))
            return v;
        return 0.0f;
    };
    bool rotateMode = true;
    const uint32_t mode = read(0, 0xB8);
    if (mode != 0)
    {
        ctx->f[0] = asFloat(0xBF666666u); // -0.9
        if (setCC(ctx, FPU_C_LT_S(asFloat(mode), ctx->f[0])))
            rotateMode = false;
    }
    const float turn = deadZone(1, 0x98);
    const float pitch = deadZone(2, 0xA0);
    const float side = deadZone(3, 0xA8);
    const float up = deadZone(4, 0xB0);
    const uint32_t camFrame = g.ld32(obj + 0x40);
    if (camFrame == 0)
    {
        ret(ctx, g.ld32(frame.at(0x54))); // v0: the last value's word
        return;
    }
    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {camFrame});
    if (ltm == 0)
    {
        ret(ctx, 0);
        return;
    }
    // moves the frame along axis (a vector in the matrix) by k
    auto move = [&](uint32_t axis, float k) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(vec + o, FPU_MUL_S(g.ldf(axis + o), k));
        call(rdram, ctx, runtime, 0x226760u, {camFrame, vec, 2});
    };
    auto rotate = [&](uint32_t axis, float amount) {
        ctx->f[12] = FPU_MUL_S(FPU_MUL_S(dt, amount), g.ldf(obj + 0x8C));
        call(rdram, ctx, runtime, 0x2267D8u, {camFrame, axis, 1});
    };
    const uint32_t kAxisX = 0x68AE20u, kAxisY = 0x68AE10u, kAxisZ = 0x68AE30u;
    if (!rotateMode)
    {
        move(ltm + 0x20, FPU_MUL_S(FPU_MUL_S(dt, pitch), g.ldf(obj + 0x90)));
        rotate(kAxisY, turn);
    }
    else
    {
        rotate(kAxisX, pitch);
        rotate(kAxisZ, turn);
    }
    move(ltm + 0x10, FPU_MUL_S(FPU_MUL_S(dt, up), g.ldf(obj + 0x94)));
    move(ltm + 0x00, FPU_MUL_S(FPU_MUL_S(dt, side), g.ldf(obj + 0x94)));
    retVoid(ctx);
}
