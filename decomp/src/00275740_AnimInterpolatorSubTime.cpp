// 0x275740 AnimInterpolatorSubTime(interpolator, delta f12): steps the animation back by delta. The callback is
// due when the callback time (+0x14) lay below the current time (+4) and the new time is at or below it. The time
// drops by delta; below 0 it wraps by the animation's duration (animation +0xC, added until it is not below 0),
// the keyframes are reset (0x275570(interpolator, animation)) and played forward to the new time (0x275930(interpolator, time)), the
// callback is also due when the time ends below the callback time, and the loop callback runs. Otherwise each of
// the +0x2C nodes (+0x4C on, +0x24 apart: {frame a +0, frame b +4}) walks frame b back along its previous links
// (+0) while the time lies below its time (+4), sets {a = b's previous, b}, and is interpolated
// (+0x44(node, a, b, time f12, animation[0x14])); then +8 = 0. A due callback +0xC(interpolator, +0x10) or loop
// callback +0x18(interpolator, +0x1C) returning 0 is cleared. Returns 1.
// PS2RECOMP-QUIRK: the times use sub.s / add.s / c.lt.s / c.le.s (f0-f2, f12, f20 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x275740, AnimInterpolatorSubTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80);
    const uint32_t interp = arg(ctx, 0);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sq / sd / swc1 into its frame) and epilogue loads: callees can see them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x50, 17}, {0x10, 21}, {0x60, 16}, {0x40, 18},
                                                             {0x30, 19}, {0x20, 20}};
    saveRegister(0x50, 17, true);
    saveRegister(0x10, 21, true);
    stf(stackFrame.at(0x70), ctx->f[20]);
    for (const auto &r : kSaved)
        if (r.offset != 0x50 && r.offset != 0x10)
            saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f20 = ctx->f[20];
    setReg(ctx, 17, interp);
    setReg(ctx, 21, 0);

    f0 = ldf(interp + 4u);
    f1 = ldf(interp + 0x14u);
    f20 = ctx->f[12];
    bool due = false;
    if (lt_s(f1, f0))
    {
        f0 = sub_s(f0, f20);
        due = le_s(f0, f1);
    }
    setReg(ctx, 20, due ? 1u : 0u);
    f2 = 0.0f;
    f0 = sub_s(ldf(interp + 4u), f20);
    const uint32_t animation = g.ld32(interp);
    stf(interp + 4u, f0);
    bool looped = false;
    if (lt_s(f0, f2))
    {
        f1 = ldf(animation + 0xCu);
        do
            f0 = add_s(f0, f1);
        while (lt_s(f0, f2));
        stf(interp + 4u, f0);
        f20 = ldf(interp + 4u);
        call(rdram, ctx, runtime, 0x275570u, {interp, animation}); // a1 still holds the animation
        ctx->f[12] = f20;
        call(rdram, ctx, runtime, 0x275930u, {interp});
        f1 = ldf(interp + 4u);
        f0 = ldf(interp + 0x14u);
        if (lt_s(f1, f0))
            due = true;
        setReg(ctx, 20, due ? 1u : 0u);
        looped = true;
        setReg(ctx, 21, 1);
    }
    else
    {
        uint32_t node = interp + 0x4Cu;
        const uint32_t nodes = g.ld32(interp + 0x2Cu);
        setReg(ctx, 16, node);
        for (uint32_t i = 0; i < nodes; ++i)
        {
            setReg(ctx, 18, nodes - 1u - i);
            setReg(ctx, 19, nodes - 2u - i);
            uint32_t b = g.ld32(node);
            f1 = ldf(interp + 4u);
            f0 = ldf(b + 4u);
            if (lt_s(f1, f0))
            {
                uint32_t a;
                for (;;)
                {
                    a = g.ld32(b);
                    f0 = ldf(a + 4u);
                    if (!lt_s(f1, f0))
                        break;
                    b = a;
                }
                g.st32(node, a);
                g.st32(node + 4u, b);
            }
            setReg(ctx, 7, g.ld32(g.ld32(interp) + 0x14u));
            ctx->f[12] = ldf(interp + 4u);
            call(rdram, ctx, runtime, g.ld32(interp + 0x44u), {node, g.ld32(node), g.ld32(node + 4u)});
            node += g.ld32(interp + 0x24u);
            setReg(ctx, 16, node);
        }
        setReg(ctx, 18, 0xFFFFFFFFu); // the count ends at -1
        g.st32(interp + 8u, 0);
    }

    if (due)
        if (const uint32_t callback = g.ld32(interp + 0xCu); callback != 0)
            if (call(rdram, ctx, runtime, callback, {interp, g.ld32(interp + 0x10u)}) == 0)
                g.st32(interp + 0xCu, 0);
    if (looped)
        if (const uint32_t callback = g.ld32(interp + 0x18u); callback != 0)
            if (call(rdram, ctx, runtime, callback, {interp, g.ld32(interp + 0x1Cu)}) == 0)
                g.st32(interp + 0x18u, 0);

    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x0, 31, false);
    f20 = ldf(stackFrame.at(0x70));
    return ret(ctx, 1);
}
