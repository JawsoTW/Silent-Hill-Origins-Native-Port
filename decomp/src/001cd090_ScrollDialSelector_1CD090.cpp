// 0x1CD090 ScrollDialSelector_1CD090(menu, step, amount f12): input step of a dial selector with eight positions
// (+0x2A8, values in the table at 0x6A0060, 8 bytes each). Nothing happens once it is done (+0x290). After
// UseSlot_1AE9B0:
// - step 0 while not grabbed (+0x288 == 0): the dial's point +0x2A0 is damped (DampPair_1B22E8) and, when the range
//   +0x260 is within half the menu's size (+8) of it (V2dLength24EAD0), the dial is grabbed: +0x288 = 1, the part
//   +0x264 is told 0 (its method +0x50) and the owner +0x44 gets +0xF4 = +0x2C = 1.
// - step 0 while grabbed: it is let go (+0x288 = 0), the part is told 1 and then the position's value, the owner's
//   +0xF4/+0x2C are cleared and the state pushed (PushState9_2AC). When the positions match (Same4Words6A0050) the
//   part's method +0x58 runs, it is told 3, and the dial is done (+0x29C = 0, +0x290 = +0x294 = +0x28C = 1).
// - steps 7 and 5 while grabbed turn it one position on (8 wraps to 0), steps 6 and 4 one back (-1 wraps to 7);
//   either way the part is told 2.
// Then, while not grabbed, a present range is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CD090, ScrollDialSelector_1CD090, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const uint64_t stepReg = reg64(ctx, 5);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0x80);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[18], 16);
    g.stf(frame.at(0x70u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x60u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg64(ctx, 17, reg64(ctx, 4));
    setReg64(ctx, 18, stepReg);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);

    // tells the part +0x264 (its method +0x50) with a1 = what
    const auto tellPart = [&](uint32_t what) {
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        setReg(ctx, 5, what);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u));
    };

    // the step itself; true when it ends at the range test with a0 already loaded
    const auto body = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x290u));
        if (g.ld32(menu + 0x290u) != 0)
            return false;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        setReg(ctx, 2, 7u);
        if (step == 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x288u));
            if (g.ld32(menu + 0x288u) == 0)
            {
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 8u);
                callAt(0x3124F4u); // memset(delta, 0, 8)
                g.stu64(sp + 0x20u, g.ldu64(menu + 0x2A0u));
                const uint64_t lo = g.ld32(sp + 0x20u), hi = g.ld32(sp + 0x24u);
                setReg64(ctx, 2, lo);
                setReg64(ctx, 4, hi << 32 | lo);
                callAt(0x1B37C0u); // DampPair_1B22E8(x, y as one 64-bit value)
                const uint64_t pair = reg64(ctx, 2);
                setReg64(ctx, 3, pair & 0xFFFFFFFFu);
                setReg64(ctx, 2, pair >> 32);
                g.st32(sp + 0x10u, static_cast<uint32_t>(pair));
                g.st32(sp + 0x14u, static_cast<uint32_t>(pair >> 32));
                const uint32_t range = g.ld32(menu + 0x260u);
                setReg(ctx, 2, range);
                ctx->f[2] = g.ldf(sp + 0x14u);
                ctx->f[1] = sub_s(g.ldf(range), g.ldf(sp + 0x10u));
                g.stf(sp, ctx->f[1]);
                ctx->f[0] = sub_s(g.ldf(range + 4u), ctx->f[2]);
                g.stf(sp + 4u, ctx->f[0]);
                setReg(ctx, 4, sp);
                callAt(0x24EAD0u); // V2dLength24EAD0
                setReg(ctx, 1, 0x3F000000u);
                ctx->f[2] = 0.5f;
                ctx->f[1] = mul_s(g.ldf(menu + 8u), 0.5f);
                setReg(ctx, 16, 1u);
                if (!lt_s(ctx->f[0], ctx->f[1]))
                    return false;
                g.st32(menu + 0x288u, 1u);
                tellPart(0u);
                const uint32_t owner = g.ld32(menu + 0x44u);
                setReg(ctx, 2, owner);
                g.st32(owner + 0xF4u, 1u);
                setReg(ctx, 3, g.ld32(menu + 0x44u));
                g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 1u);
                return false;
            }
            g.st32(menu + 0x288u, 0u);
            tellPart(1u);
            {
                const uint32_t part = g.ld32(menu + 0x264u);
                setReg(ctx, 7, part);
                const uint32_t pos = g.ld32(menu + 0x2A8u);
                const uint32_t vt = g.ld32(part + 0x34u);
                setReg(ctx, 6, vt);
                const uint32_t entry = 0x6A0060u + (pos << 3);
                setReg(ctx, 3, entry);
                setReg(ctx, 5, g.ld32(entry + 4u));
                setReg(ctx, 2, g.ld32(vt + 0x54u));
                setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
                callAt(g.ld32(vt + 0x54u)); // part->set(value of the position)
            }
            const uint32_t owner = g.ld32(menu + 0x44u);
            setReg(ctx, 3, owner);
            setReg(ctx, 4, menu);
            g.st32(owner + 0xF4u, 0u);
            setReg(ctx, 2, g.ld32(menu + 0x44u));
            g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 0u);
            callAt(0x1CD478u); // PushState9_2AC(menu)
            setReg(ctx, 4, menu);
            if (callAt(0x1CD4F0u) == 0) // Same4Words6A0050(menu)
            {
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
            {
                const uint32_t part = g.ld32(menu + 0x264u);
                setReg(ctx, 5, part);
                const uint32_t vt = g.ld32(part + 0x34u);
                setReg(ctx, 2, vt);
                setReg(ctx, 3, g.ld32(vt + 0x5Cu));
                setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x58u))));
                callAt(g.ld32(vt + 0x5Cu)); // part's method +0x58
            }
            tellPart(3u);
            setReg(ctx, 2, 1u);
            g.st32(menu + 0x29Cu, 0u);
            g.st32(menu + 0x290u, 1u);
            g.st32(menu + 0x294u, 1u);
            g.st32(menu + 0x28Cu, 1u);
            return false;
        }
        setReg(ctx, 2, 5u);
        if (step == 7u || step == 5u)
        {
            setReg(ctx, 2, g.ld32(menu + 0x288u));
            if (g.ld32(menu + 0x288u) != 0)
            {
                const uint32_t pos = g.ld32(menu + 0x2A8u) + 1u;
                setReg(ctx, 2, pos);
                setReg(ctx, 3, static_cast<int32_t>(pos) < 8 ? 1u : 0u);
                g.st32(menu + 0x2A8u, pos);
                if (static_cast<int32_t>(pos) >= 8)
                    g.st32(menu + 0x2A8u, 0u);
                tellPart(2u);
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
        }
        setReg(ctx, 2, 6u);
        if (step != 6u)
        {
            setReg(ctx, 2, 4u);
            if (step != 4u)
            {
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
        }
        else
            setReg(ctx, 2, 4u);
        setReg(ctx, 2, g.ld32(menu + 0x288u));
        if (g.ld32(menu + 0x288u) == 0)
        {
            setReg(ctx, 4, g.ld32(menu + 0x260u));
            return true;
        }
        const uint32_t pos = g.ld32(menu + 0x2A8u) - 1u;
        setReg(ctx, 2, pos);
        g.st32(menu + 0x2A8u, pos);
        if (static_cast<int32_t>(pos) < 0)
        {
            setReg(ctx, 2, 7u);
            g.st32(menu + 0x2A8u, 7u);
        }
        tellPart(2u);
        return false;
    };
    if (!body())
        setReg(ctx, 4, g.ld32(menu + 0x260u));
    const uint32_t range = static_cast<uint32_t>(reg64(ctx, 4));
    // (the game restores s0 and s1 in the delay slots before the tests)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x60u)), 16);
    if (range != 0)
    {
        setReg(ctx, 2, g.ld32(menu + 0x288u));
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x50u)), 16);
        if (g.ld32(menu + 0x288u) == 0)
        {
            setReg64(ctx, 5, stepReg);
            ctx->f[12] = amount;
            callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
        }
    }
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x50u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0x70u));
    retVoid(ctx);
}
