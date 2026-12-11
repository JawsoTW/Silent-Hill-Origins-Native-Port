// 0x275930 AnimInterpolatorAddTime(interpolator, delta f12): plays the animation forward by delta (nothing when
// delta is not above 0). The callback is due when the callback time (+0x14) lay above the current time (+4) and the
// new time reaches it. Past the animation's duration (animation +0xC) the time wraps (duration taken off until it is
// not above it; the callback is also due when a wrapped time reaches the callback time), the loop callback is due and
// the keyframes are reset (0x275570(interpolator, animation)), which also happens when there is no next keyframe
// (+8). Then, while the next keyframe lies before the keyframes' end (animation[0x10] + animation[4] * keyframe size
// +0x28) and the time has reached its previous keyframe's time (next[0] -> +4), the node whose frame b (+4) is that
// previous keyframe (searched round robin over the +0x2C nodes, +0x4C on, +0x24 apart) moves on to {a = previous, b
// = the next keyframe}, and the next keyframe steps on by the keyframe size. Every node is interpolated
// (+0x44(node, a, b, time f12, animation[0x14])), then a due callback +0xC(interpolator, +0x10) and loop callback
// +0x18(interpolator, +0x1C) run; one returning 0 is cleared. Returns 1.
// PS2RECOMP-QUIRK: the times use add.s / sub.s / c.lt.s / c.le.s (f0-f3, f12, f20 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x275930, AnimInterpolatorAddTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90);
    const uint32_t interp = arg(ctx, 0);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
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
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f20 = ctx->f[20];
    const float delta = ctx->f[12];
    f0 = 0.0f;
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x60, 17}, {0x70, 16}, {0x50, 18}, {0x40, 19},
                                                             {0x30, 20}, {0x20, 21}, {0x10, 22}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    stf(stackFrame.at(0x80), f20);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x0, 31, false);
        f20 = ldf(stackFrame.at(0x80));
        return ret(ctx, 1);
    };
    if (!lt_s(f0, delta))
        return finish();
    setReg(ctx, 17, interp);

    const uint32_t timeAt = interp + 4u;
    f0 = ldf(timeAt);
    f2 = ldf(interp + 0x14u);
    const uint32_t animation = g.ld32(interp);
    f3 = f0;
    const uint32_t count = g.ld32(interp + 0x2Cu);
    f1 = ldf(animation + 0xCu); // the duration
    bool due = false, looped = false;
    if (lt_s(f0, f2))
    {
        f0 = add_s(f3, delta);
        due = le_s(f2, f0);
    }
    f0 = add_s(f3, delta);
    stf(timeAt, f0);
    auto reset = [&]() { // 0x275570 keeps the time
        setReg(ctx, 16, animation);
        f20 = ldf(timeAt);
        call(rdram, ctx, runtime, 0x275570u, {interp, animation});
        stf(timeAt, f20);
    };
    if (lt_s(f1, f0))
    {
        f2 = ldf(interp + 0x14u);
        do
        {
            f0 = sub_s(ldf(timeAt), f1);
            due |= le_s(f2, f0);
            stf(timeAt, f0);
            looped = true;
        } while (lt_s(f1, f0));
        reset();
    }
    if (g.ld32(interp + 8u) == 0)
        reset();

    // step the nodes on through the keyframes the time has reached
    const uint32_t end = g.ld32(animation + 0x10u) + g.ld32(animation + 4u) * g.ld32(interp + 0x28u);
    uint32_t next = g.ld32(interp + 8u);
    setReg(ctx, 6, next);
    uint32_t search = 0;
    if (next < end)
    {
        uint32_t previous = g.ld32(next);
        setReg(ctx, 6, previous);
        f1 = ldf(timeAt);
        f0 = ldf(previous + 4u);
        if (!lt_s(f1, f0))
        {
            const uint32_t stride = g.ld32(interp + 0x24u);
            setReg(ctx, 7, stride);
            for (;;)
            {
                uint32_t node;
                do
                {
                    node = interp + 0x4Cu + search * stride;
                    if (static_cast<int32_t>(++search) >= static_cast<int32_t>(count))
                        search = 0;
                } while (g.ld32(node + 4u) != previous);
                const uint32_t b = g.ld32(interp + 8u);
                g.st32(node, previous);
                next = b + g.ld32(interp + 0x28u);
                setReg(ctx, 6, next);
                g.st32(node + 4u, b);
                g.st32(interp + 8u, next);
                if (!(next < end))
                    break;
                previous = g.ld32(next);
                setReg(ctx, 6, previous);
                f1 = ldf(timeAt);
                f0 = ldf(previous + 4u);
                if (lt_s(f1, f0))
                    break;
            }
        }
    }

    // interpolate every node (the game's loop is unrolled by 4: one call in each 4 takes the callback in t0)
    if (static_cast<int32_t>(count) > 0)
    {
        uint32_t node = interp + 0x4Cu;
        const uint32_t lead = count & 3u;
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t interpolate = g.ld32(interp + 0x44u);
            if (i >= lead && ((i - lead) & 3u) == 0)
                setReg(ctx, 8, interpolate);
            ctx->f[12] = ldf(timeAt);
            call(rdram, ctx, runtime, interpolate,
                 {node, g.ld32(node), g.ld32(node + 4u), g.ld32(g.ld32(interp) + 0x14u)});
            node += g.ld32(interp + 0x24u);
        }
    }
    if (due && g.ld32(interp + 0xCu) != 0)
        if (call(rdram, ctx, runtime, g.ld32(interp + 0xCu), {interp, g.ld32(interp + 0x10u)}) == 0)
            g.st32(interp + 0xCu, 0);
    if (looped && g.ld32(interp + 0x18u) != 0)
        if (call(rdram, ctx, runtime, g.ld32(interp + 0x18u), {interp, g.ld32(interp + 0x1Cu)}) == 0)
            g.st32(interp + 0x18u, 0);
    return finish();
}
