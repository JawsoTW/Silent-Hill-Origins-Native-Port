// 0x10B660 OnMessage_10B660(obj, msg): after the base handler DoNothing_13C2F0 (0x13C2F0) the message id (*msg)
// picks: +0x44 turns the effect on (+0x60 = 1) and +0x4C off (+0x60 = 0); each sends {+0x54, the position
// (GetPart40_13C330 (0x13C330))} through the reference at 0x6B42D8 / 0x6B42E0 (func_1FF460 (0x1FF460), skipped for
// the
// empty reference at 0x701A70 or one with no target). While on, the update id at 0x6F8880 with a sender (msg + 4, its
// +0x14) sends {+0x54, level, 1} through the reference at 0x6B42E8, the level being the distance between the two
// positions placed in +0x58 .. +0x5C and clamped to 0 .. 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10B660, OnMessage_10B660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t send = frame.at(0);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    auto sendPosition = [&](uint32_t ref, uint32_t pair) -> uint32_t {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        g.st32(send, g.ld32(obj + 0x54));
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(send + 4 + i, g.ld32(pos + i));
        g.st32(pair, ref);
        g.st32(pair + 4, send);
        setReg(ctx, 6, g.ld32(pos + 8)); // a2: left by the copy
        if (ref == g.ld32(0x701A70u))
            return pos;
        if (g.ld32(ref) == 0)
            return 0;
        return call(rdram, ctx, runtime, 0x1FF460u, {pair, ref});
    };
    if (id == g.ld32(obj + 0x44))
    {
        sendPosition(g.ld32(0x6B42D8u), frame.at(0x10));
        g.st32(obj + 0x60, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0x4C))
    {
        const uint32_t v0 = sendPosition(g.ld32(0x6B42E0u), frame.at(0x20));
        g.st32(obj + 0x60, 0);
        ret(ctx, v0);
        return;
    }
    if (id != g.ld32(0x6F8880u))
    {
        ret(ctx, 0x700000u); // the lui of the id's address, left in v0
        return;
    }
    const uint32_t on = g.ld32(obj + 0x60);
    if (on == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sender = g.ld32(msg + 4);
    setReg(ctx, 4, sender);
    if (sender == 0 || g.ld32(sender + 0x14) == 0)
    {
        ret(ctx, on);
        return;
    }
    const uint32_t other = g.ld32(sender + 0x14);
    const uint32_t here = frame.at(0), there = frame.at(0x10), diff = frame.at(0x30), level = frame.at(0x40);
    const uint32_t pair = frame.at(0x50);
    uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(here + i, g.ld32(pos + i));
    setReg(ctx, 5, g.ld32(here + 8)); // a1: left by the copy
    pos = call(rdram, ctx, runtime, 0x13C330u, {other});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(there + i, g.ld32(pos + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(level + i, FPU_SUB_S(g.ldf(here + i), g.ldf(there + i)));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(diff + i, g.ld32(level + i));
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(there + 4)) << 32 | g.ld32(there)); // t0: left by the copy
    setReg(ctx, 7, g.ld32(diff + 8)); // a3: likewise
    const float dx = g.ldf(diff), dy = g.ldf(diff + 4), dz = g.ldf(diff + 8);
    ctx->f[0] = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz)));
    const float zero = 0.0f, one = 1.0f;
    const float nearAt = g.ldf(obj + 0x58), span = FPU_SUB_S(g.ldf(obj + 0x5C), nearAt);
    if (span == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    ctx->f[0] = FPU_ADD_S(FPU_DIV_S(FPU_SUB_S(ctx->f[0], nearAt), span), zero);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], zero)))
        ctx->f[0] = zero;
    else if (setCC(ctx, FPU_C_OLT_S(one, ctx->f[0])))
        ctx->f[0] = one;
    const uint32_t ref = g.ld32(0x6B42E8u);
    g.st32(level, g.ld32(obj + 0x54));
    g.stf(level + 4, ctx->f[0]);
    g.st32(level + 8, 1);
    g.st32(pair, ref);
    g.st32(pair + 4, level);
    setReg(ctx, 6, level);
    uint32_t v0 = g.ld32(0x701A70u);
    if (ref != v0)
    {
        v0 = g.ld32(ref);
        if (v0 != 0)
            v0 = call(rdram, ctx, runtime, 0x1FF460u, {pair, pair});
    }
    ret(ctx, v0);
}
