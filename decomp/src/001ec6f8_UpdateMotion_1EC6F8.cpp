// 0x1EC6F8 UpdateMotion_1EC6F8(obj, clock {+0 scale, +4 dt}): obj {+0 motion m, +8 restart, +0xC, +0x10 idle count,
// +0x24 time, +0x2C next tick, +0x30 tick length, +0x38 last tick, +0x3C base rate, +0x40 jitter, +0x4C frame
// accumulator, +0x50 running}; m {+4 set (its +8 = pose table), +8 pose a, +0xC pose b}.
// With restart set: idle count = 0, 0x1E8098(a, b, obj, set), s = 0x1EC020(m), e = 0x1EC080(m),
// 0x1E8270(a, b, obj, s, e, m, dt). Otherwise the idle count goes up and past 20 0x1ECDA0(obj) runs when obj+0xC is set.
// When running: s and e are fetched if needed, 0x1E8098(a, b, obj, table) again; at a tick (next tick <= time) the
// next tick moves on and the accumulator grows by (base rate + jitter * (sum of three entries of the 256-float noise
// table at 0x33A230, whose indices at 0x33A630.. step by 1, 9 and 27)) * scale * 60. When the accumulator reaches
// 1.0, n = 0x1ECA40(obj, its whole part) frames are taken off it and, when n is not 0, the handler for pose a's kind
// (a jump table at 0x6A1E70: 0x1E89C8, 0x1E8C18, 0x1E9000, 0x1E93F8, 0x1E9930) and then 0x1E86D8 run with
// (obj, s, e, m). Finally time += dt.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1EC6F8, UpdateMotion_1EC6F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kNoise = 0x33A230u, kNoiseIdx = 0x33A630u;
    const uint32_t obj = arg(ctx, 0), clock = arg(ctx, 1);
    uint32_t s = 0, e = 0, poseA = 0;
    uint64_t sFull = 0;
    auto poseTable = [&](uint32_t m) { return g.ld32(g.ld32(m + 4u) + 8u); };
    auto fetchSE = [&]() {
        call(rdram, ctx, runtime, 0x1EC020u, {g.ld32(obj)});
        s = reg(ctx, 2);
        sFull = reg64(ctx, 2);
        call(rdram, ctx, runtime, 0x1EC080u, {g.ld32(obj)});
        e = reg(ctx, 2);
    };
    auto finish = [&]() {
        const float t = FPU_ADD_S(g.ldf(obj + 0x24u), g.ldf(clock + 4u));
        ctx->f[1] = g.ldf(clock + 4u);
        ctx->f[0] = t;
        g.stf(obj + 0x24u, t);
        retVoid(ctx);
    };
    if (g.ld32(obj + 8u) != 0)
    {
        g.st32(obj + 0x10u, 0);
        const uint32_t m = g.ld32(obj);
        const uint32_t set = g.ld32(m + 4u);
        const uint32_t table = g.ld32(set + 8u);
        poseA = g.ld32((g.ld32(m + 8u) << 2) + table);
        const uint32_t poseB = g.ld32((g.ld32(m + 0xCu) << 2) + table);
        setReg(ctx, 6, obj);
        setReg(ctx, 7, set);
        call(rdram, ctx, runtime, 0x1E8098u, {poseA, poseB});
        fetchSE();
        setReg(ctx, 9, g.ld32(obj));
        ctx->f[12] = g.ldf(clock + 4u);
        call(rdram, ctx, runtime, 0x1E8270u, {poseA, poseB, obj, s, e});
    }
    else
    {
        const uint32_t idle = g.ld32(obj + 0x10u) + 1u;
        g.st32(obj + 0x10u, idle);
        if (static_cast<int32_t>(idle) >= 21 && g.ld32(obj + 0xCu) != 0)
            call(rdram, ctx, runtime, 0x1ECDA0u, {obj});
    }
    if (g.ld32(obj + 0x50u) == 0)
    {
        setReg(ctx, 2, 0);
        finish();
        return;
    }
    if (sFull == 0)
        fetchSE();
    {
        const uint32_t m = g.ld32(obj);
        const uint32_t table = poseTable(m);
        poseA = g.ld32((g.ld32(m + 8u) << 2) + table);
        setReg(ctx, 6, obj);
        setReg(ctx, 7, table);
        call(rdram, ctx, runtime, 0x1E8098u, {poseA, g.ld32((g.ld32(m + 0xCu) << 2) + table)});
    }
    const float time = g.ldf(obj + 0x24u);
    const float next = g.ldf(obj + 0x2Cu);
    ctx->f[1] = time;
    ctx->f[0] = next;
    setReg(ctx, 8, 0x340000u);
    if (FPU_C_OLE_S(next, time))
    {
        g.stf(obj + 0x38u, time);
        const float nextTick = FPU_ADD_S(time, g.ldf(obj + 0x30u));
        g.stf(obj + 0x2Cu, nextTick);
        const uint32_t i0 = (g.ld32(kNoiseIdx) + 1u) & 0xFFu;
        const uint32_t i2 = (g.ld32(kNoiseIdx + 4u) + 9u) & 0xFFu;
        const uint32_t i1 = (g.ld32(kNoiseIdx + 8u) + 0x1Bu) & 0xFFu;
        const float n0 = g.ldf(kNoise + i0 * 4u), n2 = g.ldf(kNoise + i2 * 4u);
        g.st32(kNoiseIdx, i0);
        const float sum01 = FPU_ADD_S(n0, n2);
        const float n1 = g.ldf(kNoise + i1 * 4u);
        g.st32(kNoiseIdx + 4u, i2);
        g.st32(kNoiseIdx + 8u, i1);
        const float noise = FPU_ADD_S(sum01, n1);
        const float jitter = FPU_MUL_S(noise, g.ldf(obj + 0x40u));
        const float scale = g.ldf(clock);
        const float rate = FPU_MUL_S(FPU_MUL_S(FPU_ADD_S(g.ldf(obj + 0x3Cu), jitter), scale), asFloat(0x42700000u));
        const float acc = FPU_ADD_S(g.ldf(obj + 0x4Cu), rate);
        ctx->f[0] = rate;
        ctx->f[1] = jitter;
        ctx->f[2] = acc;
        ctx->f[3] = scale;
        ctx->f[4] = asFloat(0x42700000u);
        g.stf(obj + 0x4Cu, acc);
        setReg(ctx, 2, kNoise + i1 * 4u);
        setReg(ctx, 6, i2);
        setReg(ctx, 7, kNoise);
        setReg(ctx, 9, 0x340000u);
        setReg(ctx, 10, 0x340000u);
    }
    const float acc = g.ldf(obj + 0x4Cu);
    ctx->f[1] = acc;
    ctx->f[0] = asFloat(0x3F800000u);
    if (!FPU_C_OLE_S(asFloat(0x3F800000u), acc))
    {
        finish();
        return;
    }
    const int32_t whole = cvtWS(acc);
    ctx->f[0] = asFloat(static_cast<uint32_t>(whole));
    call(rdram, ctx, runtime, 0x1ECA40u, {obj, static_cast<uint32_t>(whole)});
    const uint64_t frames = reg64(ctx, 2);
    const float taken = static_cast<float>(static_cast<int32_t>(reg(ctx, 2)));
    ctx->f[1] = taken;
    ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x4Cu), taken);
    g.stf(obj + 0x4Cu, ctx->f[0]);
    if (frames != 0)
    {
        const uint32_t kind = g.ld32(poseA);
        if (kind < 5)
        {
            static const uint32_t kHandlers[] = {0x1E89C8u, 0x1E8C18u, 0x1E9000u, 0x1E93F8u, 0x1E9930u};
            call(rdram, ctx, runtime, kHandlers[kind], {obj, s, e, g.ld32(obj)});
        }
        call(rdram, ctx, runtime, 0x1E86D8u, {obj, s, e, g.ld32(obj)});
    }
    finish();
}
