// 0x1C3080 StepStatBars(menu, args): steps a stats menu's two bars. After ForEachChild24_1AEFE0 a running timer
// +0x874 adds args+4 to +0x878 and stops at 3.0. Each running bar (+0x828 / +0x83C) steps toward its target
// (StepClampLerp 0x1B4078 on +0x82C/+0x830 or +0x840/+0x844 with args+4, 0.33, +0x824 and its limits) and its text
// (+0x818 / +0x81C) gets the new value at +4. The first text is told (vtable +0x258 slot +0xF8) 1 when +0x28C is set,
// else 0 with its bar reset to +0x834; the second is told 1 when the sum reaches 250 (SumAtLeast250 0x1C38A8 with
// +0x28C + 1), else 0 with its bar reset to +0x848.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C3080, StepStatBars, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto tell = [&](uint32_t text, uint32_t value) {
        setReg(ctx, 6, text);
        setReg(ctx, 5, value);
        const uint32_t vt = g.ld32(text + 0x258u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0xFCu));
        setReg(ctx, 4, text + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
        callAt(g.ld32(vt + 0xFCu));
    };
    setReg(ctx, 16, menu);
    setReg(ctx, 17, args);

    callAt(0x1AEFE0u); // ForEachChild24_1AEFE0 (menu, args)
    if (g.ld32(menu + 0x874u) != 0)
    {
        ctx->f[2] = 3.0f;
        ctx->f[1] = g.ldf(args + 4u);
        ctx->f[0] = add_s(g.ldf(menu + 0x878u), ctx->f[1]);
        g.stf(menu + 0x878u, ctx->f[0]);
        if (le_s(3.0f, ctx->f[0]))
            g.st32(menu + 0x874u, 0u);
    }
    // bar: running flag, the lerp state, its limits, its text
    const auto bar = [&](uint32_t flag, uint32_t lo, uint32_t hi, uint32_t textField) {
        setReg(ctx, 4, menu + flag + 4u);
        setReg(ctx, 2, g.ld32(menu + flag));
        if (g.ld32(menu + flag) == 0)
            return;
        ctx->f[12] = g.ldf(args + 4u);
        ctx->f[13] = 0.33f;
        setReg(ctx, 5, menu + flag + 8u);
        ctx->f[14] = g.ldf(menu + 0x824u);
        ctx->f[15] = g.ldf(menu + hi);
        ctx->f[16] = g.ldf(menu + lo);
        const uint32_t running = callAt(0x1B4078u) != 0 ? 1u : 0u; // StepClampLerp
        setReg(ctx, 2, running);
        const uint32_t text = g.ld32(menu + textField);
        setReg(ctx, 3, text);
        ctx->f[0] = g.ldf(menu + flag + 8u);
        g.st32(menu + flag, running);
        g.stf(text + 4u, ctx->f[0]);
    };
    bar(0x828u, 0x834u, 0x838u, 0x818u);
    bar(0x83Cu, 0x848u, 0x84Cu, 0x81Cu);

    setReg(ctx, 2, g.ld32(menu + 0x28Cu));
    if (g.ld32(menu + 0x28Cu) != 0)
        tell(g.ld32(menu + 0x818u), 1u);
    else
    {
        tell(g.ld32(menu + 0x818u), 0u);
        const uint32_t text = g.ld32(menu + 0x818u);
        setReg(ctx, 2, text);
        ctx->f[0] = g.ldf(menu + 0x834u);
        g.st32(menu + 0x828u, 0u);
        g.st32(menu + 0x82Cu, 0u);
        g.stf(text + 4u, ctx->f[0]);
    }
    setReg(ctx, 4, menu);
    setReg(ctx, 5, g.ld32(menu + 0x28Cu) + 1u);
    const uint32_t full = callAt(0x1C38A8u); // SumAtLeast250
    if (full != 0)
        tell(g.ld32(menu + 0x81Cu), 1u);
    else
    {
        tell(g.ld32(menu + 0x81Cu), 0u);
        ctx->f[0] = g.ldf(menu + 0x848u);
        const uint32_t text = g.ld32(menu + 0x81Cu);
        setReg(ctx, 2, text);
        g.st32(menu + 0x83Cu, 0u);
        g.st32(menu + 0x840u, 0u);
        g.stf(text + 4u, ctx->f[0]);
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
