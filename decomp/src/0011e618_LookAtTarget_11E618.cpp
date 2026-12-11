// 0x11E618 LookAtTarget_11E618(cam): places the camera from the player's speed ratio (Ratio28Over40_1086E0
// (0x1086E0) on 0x6B4238, mapped from -1..1 to 0..1): the eye is the target +0xF0 raised by +0x11C + (+0x118 -
// +0x11C) *
// ratio + +0x98, plus the offset +0x100 scaled by +0xB0. The camera looks at +0xE0: forward is the normalised
// direction,
// right = (0, 1, 0) x forward and up = forward x right (both normalised the same way, Dot3_1190B0 (0x1190B0) and a
// square
// root, a zero length left as it is). The matrix (right, up, forward, eye) goes to method 0x38 of the vtable +0x34,
// and
// the frame +0x40 is marked changed (LinkIntoList731084_2264B8 (0x2264B8)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11E618, LookAtTarget_11E618, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const Frame frame(ctx, 0xC0);
    const uint32_t m = frame.at(0), eye = frame.at(0x30), raised = frame.at(0x40), right = frame.at(0x50);
    const uint32_t up = frame.at(0x60), forward = frame.at(0x70), toward = frame.at(0x80);
    auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(to + i, g.ld32(from + i));
    };
    call(rdram, ctx, runtime, 0x1086E0u, {0x6B4238u});
    const float ratio = FPU_DIV_S(FPU_SUB_S(ctx->f[0], -1.0f), 2.0f);
    copy12(raised, cam + 0xF0);
    const float low = g.ldf(cam + 0x11C);
    const float between = FPU_ADD_S(low, FPU_MUL_S(FPU_SUB_S(g.ldf(cam + 0x118), low), ratio));
    const float lift = FPU_ADD_S(between, g.ldf(cam + 0x98));
    g.stf(raised + 4, FPU_ADD_S(g.ldf(raised + 4), lift));
    const float scale = g.ldf(cam + 0xB0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(up + i, FPU_MUL_S(g.ldf(cam + 0x100 + i), scale));
    copy12(right, up);
    const uint64_t offsetBits = static_cast<uint64_t>(g.ld32(right + 4)) << 32 | g.ld32(right);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(raised + i, FPU_ADD_S(g.ldf(raised + i), g.ldf(right + i)));
    copy12(eye, raised);
    const float one = 1.0f, zero = 0.0f;
    g.st32(right + 4, 0);
    g.stf(right + 0, one);
    g.st32(right + 8, 0);
    g.st32(up + 0, 0);
    g.stf(up + 4, one);
    g.st32(up + 8, 0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(toward + i, FPU_SUB_S(g.ldf(cam + 0xE0 + i), g.ldf(eye + i)));
    copy12(forward, toward);
    // normalises v in place: 1 / its length, a zero (or NaN) length kept as it is
    auto normalise = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        ctx->f[0] = zero;
        ctx->f[0] = setCC(ctx, FPU_C_OLT_S(zero, ctx->f[1])) ? FPU_DIV_S(one, ctx->f[1]) : ctx->f[1];
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.stf(v + i, FPU_MUL_S(g.ldf(v + i), ctx->f[0]));
    };
    // a2 / a3: left by the copies
    setReg(ctx, 6, g.ld32(eye + 8));
    setReg64(ctx, 7, offsetBits);
    normalise(forward);
    // a x b, each part as the game works it out
    auto cross = [&](uint32_t out, uint32_t a, uint32_t b) {
        const float ax = g.ldf(a), ay = g.ldf(a + 4), az = g.ldf(a + 8);
        const float bx = g.ldf(b), by = g.ldf(b + 4), bz = g.ldf(b + 8);
        g.stf(out + 8, FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx)));
        g.stf(out + 4, FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz)));
        g.stf(out + 0, FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by)));
    };
    cross(right, up, forward);
    normalise(right);
    cross(up, forward, right);
    copy12(m + 0, right);
    copy12(m + 0x10, up);
    copy12(m + 0x20, forward);
    // a2 / a3: left by the copies
    setReg(ctx, 6, g.ld32(up + 8));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(right + 4)) << 32 | g.ld32(right));
    const uint32_t vtable = g.ld32(cam + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {cam + delta, m});
    (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)})), retVoid(ctx));
}
