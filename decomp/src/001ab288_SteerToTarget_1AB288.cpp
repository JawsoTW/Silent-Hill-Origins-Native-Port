// 0x1AB288 SteerToTarget_1AB288(self, agent): steers agent (+0 position, +0x20 steering) toward self's target
// (+0x10). The direction is target - position, normalised (Dot3 and sqrt). Within the arrival radius (+0x20) the
// steering is zero, self+0x24 is cleared and the history (self+0x30: 8 vectors of 16 bytes, +0x80 count, +0x90
// cursor) is wiped; otherwise the steering is the direction. Then, when there is a callback (+0x28), it is called
// with (agent, &{0}), the steering is pushed into the history (dropping the oldest when it is full; the vector put in
// the last slot before the push is the unnormalised offset, or zero after arriving) and the steering becomes the sum
// of the history. Returns self+0x24.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1AB288, SteerToTarget_1AB288, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x70u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[31], 8);
    g.stf(frame.at(0x80u), ctx->f[20]);
    const uint32_t sp = frame.at(0u);
    const uint64_t selfReg = reg64(ctx, 4), agentReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), agent = arg(ctx, 1);
    setReg64(ctx, 18, selfReg);
    setReg64(ctx, 17, agentReg);
    // A 12-byte vector copy the way the game does it: an unaligned 8-byte load / store and a word, through two
    // registers.
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo, xy);
        setReg(ctx, hi, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const uint32_t offset = sp + 0x10u, dir = sp;

    // The offset to the target and its length.
    setReg(ctx, 2, self + 0x10u);
    ctx->f[0] = g.ldf(agent);
    ctx->f[2] = g.ldf(agent + 4u);
    ctx->f[1] = sub_s(g.ldf(self + 0x10u), ctx->f[0]);
    ctx->f[3] = g.ldf(agent + 8u);
    g.stf(offset, ctx->f[1]);
    ctx->f[0] = sub_s(g.ldf(self + 0x14u), ctx->f[2]);
    g.stf(offset + 4u, ctx->f[0]);
    ctx->f[1] = sub_s(g.ldf(self + 0x18u), ctx->f[3]);
    g.stf(offset + 8u, ctx->f[1]);
    copy12(dir, offset, 2, 3);
    ctx->f[0] = mul_s(g.ldf(dir), g.ldf(dir));
    ctx->f[2] = mul_s(g.ldf(dir + 4u), g.ldf(dir + 4u));
    ctx->f[1] = mul_s(g.ldf(dir + 8u), g.ldf(dir + 8u));
    ctx->f[0] = add_s(add_s(ctx->f[0], ctx->f[2]), ctx->f[1]);
    const float distance = sqrt_s(ctx->f[0]);
    ctx->f[20] = distance;

    // Normalise the direction (scaled by its length when that is not above 0).
    setReg(ctx, 16, dir);
    setReg(ctx, 4, dir);
    setReg(ctx, 5, dir);
    call(rdram, ctx, runtime, 0x1190B0u, {}); // Dot3(dir, dir)
    ctx->f[1] = sqrt_s(ctx->f[0]);
    ctx->f[0] = 0.0f;
    ctx->f[3] = ctx->f[1];
    if (lt_s(ctx->f[0], ctx->f[1]))
    {
        ctx->f[0] = fbits(0x3F800000u); // 1.0
        ctx->f[3] = div_s(ctx->f[0], ctx->f[1]);
    }
    ctx->f[0] = mul_s(g.ldf(dir), ctx->f[3]);
    ctx->f[1] = mul_s(g.ldf(dir + 4u), ctx->f[3]);
    ctx->f[2] = mul_s(g.ldf(dir + 8u), ctx->f[3]);
    g.stf(dir, ctx->f[0]);
    g.stf(dir + 4u, ctx->f[1]);
    g.stf(dir + 8u, ctx->f[2]);

    const uint32_t history = self + 0x30u; // {+0 vectors[8], +0x80 count, +0x90 cursor}
    ctx->f[0] = g.ldf(self + 0x20u);
    setReg(ctx, 5, history);
    if (lt_s(distance, ctx->f[0]))
    {
        // Arrived: no steering, wipe the history.
        g.st32(offset, 0u);
        g.st32(offset + 4u, 0u);
        g.st32(offset + 8u, 0u);
        copy12(agent + 0x20u, offset, 6, 7);
        g.st32(self + 0x24u, 0u);
        setReg(ctx, 2, g.ld32(history + 0x80u));
        setReg(ctx, 4, 0u);
        if (g.ld32(history + 0x80u) != 0)
        {
            uint32_t at = history;
            setReg(ctx, 3, at);
            for (uint32_t i = 0;;)
            {
                copy12(at, offset, 10, 2);
                ++i;
                setReg(ctx, 4, i);
                const bool more = i < g.ld32(history + 0x80u);
                setReg(ctx, 2, more ? 1u : 0u);
                at += 0x10u;
                setReg(ctx, 3, at);
                if (!more)
                    break;
            }
        }
        g.st32(history + 0x80u, 0u);
    }
    else
    {
        copy12(agent + 0x20u, dir, 8, 9);
    }

    const uint32_t callback = g.ld32(self + 0x28u);
    setReg(ctx, 2, callback);
    setReg64(ctx, 4, agentReg);
    if (callback != 0)
    {
        setReg(ctx, 5, sp + 0x30u);
        g.st32(sp + 0x30u, 0u);
        call(rdram, ctx, runtime, callback, {}); // callback(agent, &{0})

        // Push the steering into the history, dropping the oldest when it is full.
        const uint32_t steering = agent + 0x20u;
        setReg(ctx, 4, history);
        setReg(ctx, 6, steering);
        setReg(ctx, 3, g.ld32(history + 0x80u));
        setReg(ctx, 2, 8u);
        setReg(ctx, 5, history);
        if (g.ld32(history + 0x80u) == 8u)
        {
            const uint32_t end = self + 0xB0u;
            setReg(ctx, 3, end);
            g.st32(history + 0x90u, history);
            uint32_t at = self + 0x40u;
            for (; at != end; at += 0x10u)
                copy12(at - 0x10u, at, 7, 8);
            setReg(ctx, 2, at);
            copy12(at - 0x10u, offset, 3, 7);
            g.st32(history + 0x80u, g.ld32(history + 0x80u) - 1u);
            setReg(ctx, 2, g.ld32(history + 0x80u));
        }
        copy12(offset, steering, 10, 2);
        const uint32_t count = g.ld32(history + 0x80u);
        const uint32_t slot = (count << 4) + history;
        setReg(ctx, 3, slot);
        setReg(ctx, 2, count + 1u);
        g.st32(history + 0x80u, count + 1u);
        copy12(slot, offset, 8, 9);

        // The steering is the sum of the history.
        const uint32_t sum = sp + 0x20u;
        g.st32(sum + 8u, 0u);
        g.st32(sum + 4u, 0u);
        g.st32(sum, 0u);
        const uint32_t end = history + (g.ld32(history + 0x80u) << 4);
        setReg(ctx, 2, end);
        g.st32(history + 0x90u, history);
        if (history != end)
        {
            setReg(ctx, 4, end);
            setReg(ctx, 3, sum);
            for (;;)
            {
                const uint32_t cur = g.ld32(history + 0x90u);
                ctx->f[0] = add_s(g.ldf(sum), g.ldf(cur));
                g.stf(sum, ctx->f[0]);
                ctx->f[1] = g.ldf(cur + 4u);
                ctx->f[2] = g.ldf(sum + 8u);
                ctx->f[0] = add_s(g.ldf(sum + 4u), ctx->f[1]);
                g.stf(sum + 4u, ctx->f[0]);
                ctx->f[1] = g.ldf(cur + 8u);
                ctx->f[2] = add_s(ctx->f[2], ctx->f[1]);
                g.stf(sum + 8u, ctx->f[2]);
                setReg(ctx, 2, cur + 0x10u);
                g.st32(history + 0x90u, cur + 0x10u);
                if (cur + 0x10u == end)
                    break;
            }
        }
        copy12(offset, sum, 3, 4);
        copy12(steering, offset, 7, 8);
    }
    setReg(ctx, 2, g.ld32(self + 0x24u));
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x70u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x60u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x50u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x40u)), 8);
    ctx->f[20] = g.ldf(frame.at(0x80u));
    retVoid(ctx);
}
