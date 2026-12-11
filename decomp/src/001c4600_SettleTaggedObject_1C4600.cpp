// 0x1C4600 SettleTaggedObject(obj): runs ForEach_1AF040(obj), then, when the object is active (+0x20) and has an item
// (+0x264), looks up the current entry for [obj+0x44]+0x144 (GetCurrent702D34). With an entry it copies the object's
// four floats +0x0..+0xC to a local, damps them (DampFloats4, only when +0x2C is 0), and walks the height +0x26C down
// in steps of 1.0 while it stays above 8.0: each step asks Set25C (0x2175F8) for two values and, when the second is
// above local[3], replaces the first with Call2175B8Then215DD8 (0x2174A8); the walk stops as soon as the first is at
// most local[2]. Finally it applies the result with the tag +0x268 and the slot +0x250 (ApplyWithTag 0x2173B0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C4600, SettleTaggedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x60u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    g.stf(frame.at(0x88u), ctx->f[23]);
    g.stf(frame.at(0x80u), ctx->f[22]);
    g.stf(frame.at(0x78u), ctx->f[21]);
    g.stf(frame.at(0x70u), ctx->f[20]);
    setReg(ctx, 16, obj);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);

    const auto body = [&]() {
        callAt(0x1AF040u); // ForEach_1AF040(obj)
        setReg(ctx, 2, g.ld32(obj + 0x20u));
        if (g.ld32(obj + 0x20u) == 0)
            return;
        setReg(ctx, 2, g.ld32(obj + 0x264u));
        if (g.ld32(obj + 0x264u) == 0)
            return;
        const uint32_t owner = g.ld32(obj + 0x44u);
        setReg(ctx, 2, owner);
        setReg(ctx, 4, g.ld32(owner + 0x144u));
        const uint32_t entry = callAt(0x216EA0u); // GetCurrent702D34
        setReg(ctx, 17, entry);
        setReg(ctx, 4, sp + 0x10u);
        if (entry == 0)
            return;
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x10u);
        callAt(0x3124F4u); // memset(local, 0, 16)
        for (uint32_t k = 0; k < 4; ++k)
        {
            ctx->f[k] = g.ldf(obj + 4u * k);
            g.stf(sp + 0x10u + 4u * k, ctx->f[k]);
        }
        const uint32_t still = g.ld32(obj + 0x2Cu);
        setReg(ctx, 2, still);
        const uint64_t lo = g.ldu64(sp + 0x10u), hi = g.ldu64(sp + 0x18u);
        ps2x_decomp::setReg64(ctx, 3, lo);
        ps2x_decomp::setReg64(ctx, 4, hi);
        g.stu64(sp, lo);
        g.stu64(sp + 8u, hi);
        if (still == 0)
        {
            setReg(ctx, 4, sp);
            setReg(ctx, 5, sp + 4u);
            setReg(ctx, 6, sp + 8u);
            setReg(ctx, 7, sp + 0xCu);
            callAt(0x1B3680u); // DampFloats4(&l0, &l1, &l2, &l3)
        }
        float height = g.ldf(obj + 0x26Cu);
        ctx->f[20] = height;
        ctx->f[0] = 8.0f;
        setReg(ctx, 1, 0x41000000u);
        setReg(ctx, 18, obj + 0x250u);
        bool walk = lt_s(8.0f, height);
        if (walk)
        {
            ctx->f[21] = 0.0f;
            ctx->f[23] = 8.0f;
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[22] = 1.0f;
            for (;;)
            {
                setReg(ctx, 5, g.ld32(obj + 0x264u));
                setReg(ctx, 4, entry);
                ctx->f[13] = g.ldf(sp + 8u);
                ctx->f[12] = height;
                g.stf(sp + 0x20u, 0.0f);
                setReg(ctx, 6, sp + 0x20u);
                g.stf(sp + 0x24u, 0.0f);
                setReg(ctx, 7, sp + 0x24u);
                callAt(0x2175F8u); // Set25C_216108(entry, item, f12, f13, &a, &b)
                ctx->f[1] = g.ldf(sp + 0x24u);
                ctx->f[0] = g.ldf(sp + 0xCu);
                const bool over = lt_s(ctx->f[0], ctx->f[1]);
                setReg(ctx, 4, entry);
                if (over)
                {
                    setReg(ctx, 5, g.ld32(obj + 0x264u));
                    ctx->f[13] = 0.0f;
                    ctx->f[12] = height;
                    callAt(0x2174A8u); // Call2175B8Then215DD8
                    g.stf(sp + 0x20u, ctx->f[0]);
                }
                ctx->f[1] = g.ldf(sp + 0x20u);
                ctx->f[0] = g.ldf(sp + 8u);
                if (le_s(ctx->f[1], ctx->f[0]))
                    break;
                height = sub_s(height, ctx->f[22]);
                ctx->f[20] = height;
                if (!lt_s(ctx->f[23], height))
                    break;
            }
        }
        setReg(ctx, 8, g.ld32(obj + 0x268u));
        setReg(ctx, 4, entry);
        setReg(ctx, 5, g.ld32(obj + 0x264u));
        ctx->f[12] = height;
        setReg(ctx, 7, obj + 0x250u);
        setReg(ctx, 6, sp);
        callAt(0x2173B0u); // ApplyWithTag(entry, item, local, slot, tag, f12)
    };
    body();

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x60u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x50u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[23] = g.ldf(frame.at(0x88u));
    ctx->f[22] = g.ldf(frame.at(0x80u));
    ctx->f[21] = g.ldf(frame.at(0x78u));
    ctx->f[20] = g.ldf(frame.at(0x70u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
