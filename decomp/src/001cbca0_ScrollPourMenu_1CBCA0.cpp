// 0x1CBCA0 ScrollPourMenu(menu, step, amount f12): input step of the pouring puzzle menu. It only reacts while the
// puzzle is open (+0x26C) and not solved (+0x268). After UseSlot_1AE9B0:
// - step 0x15 with nothing held (+0x28C == 0): each of the five spots (0x24-byte entries at 0x69FE00: x, y, reach)
//   is damped (DampPair_1B22E8) and, when the range +0x260 is within its reach (V2dLength24EAD0), it becomes the held
//   spot (+0x28C = 1, +0x288 = index) and the part +0x264 is told (method +0x50 with 0). Later spots win.
// - step 0x1F with a spot held: it is let go (+0x28C = 0, part told 1) and poured (PourWater_1CBED8). When nothing
//   pours it bumps the spot (Bump_1CC080) and sets +0x270. When all five are full (AllFive100) the part is told 5 and
//   the puzzle is solved (+0x2A8 = 0, +0x2A4 = 1, +0x268 = 1), otherwise the part is told 2.
// Then a present range is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CBCA0, ScrollPourMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xB0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x90}, {20, 0x50}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {21, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xA0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 20, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t spots = 0x69FE00u;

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

    const auto body = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x268u));
        if (g.ld32(menu + 0x268u) != 0)
            return;
        setReg(ctx, 2, g.ld32(menu + 0x26Cu));
        if (g.ld32(menu + 0x26Cu) == 0)
            return;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        setReg(ctx, 2, 0x1Fu);
        if (step == 0x15u)
        {
            setReg(ctx, 2, g.ld32(menu + 0x28Cu));
            if (g.ld32(menu + 0x28Cu) != 0)
            {
                setReg(ctx, 2, 0x1Fu);
                return;
            }
            setReg(ctx, 21, 1u);
            for (uint32_t i = 0; i < 5; ++i)
            {
                const uint32_t spot = spots + 0x24u * i;
                setReg(ctx, 18, i);
                setReg(ctx, 19, spot);
                setReg(ctx, 17, spot + 8u);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 8u);
                callAt(0x3124F4u); // memset(delta, 0, 8)
                g.stu64(sp + 0x20u, g.ldu64(spot));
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
                ctx->f[1] = g.ldf(spot + 8u);
                setReg(ctx, 5, 0u);
                if (lt_s(ctx->f[0], ctx->f[1]))
                {
                    g.st32(menu + 0x28Cu, 1u);
                    g.st32(menu + 0x288u, i);
                    tellPart(0u);
                }
                setReg(ctx, 2, i + 1 < 5 ? 1u : 0u);
            }
            setReg(ctx, 18, 5u);
            setReg(ctx, 19, spots + 0xB4u);
            setReg(ctx, 17, spots + 0xBCu);
            return;
        }
        if (step != 0x1Fu)
            return;
        setReg(ctx, 2, g.ld32(menu + 0x28Cu));
        setReg(ctx, 5, 1u);
        if (g.ld32(menu + 0x28Cu) == 0)
            return;
        g.st32(menu + 0x28Cu, 0u);
        tellPart(1u);
        setReg(ctx, 5, g.ld32(menu + 0x288u));
        setReg(ctx, 4, menu);
        if (callAt(0x1CBED8u) == 0) // PourWater_1CBED8(menu, spot)
        {
            setReg(ctx, 5, g.ld32(menu + 0x288u));
            setReg(ctx, 4, menu);
            callAt(0x1CC080u); // Bump_1CC080(menu, spot)
            setReg(ctx, 2, 1u);
            g.st32(menu + 0x270u, 1u);
            return;
        }
        setReg(ctx, 4, menu);
        const uint32_t full = callAt(0x1CC770u); // AllFive100(menu)
        setReg(ctx, 5, 5u);
        if (full == 0)
        {
            tellPart(2u);
            return;
        }
        tellPart(5u);
        setReg(ctx, 2, 1u);
        g.st32(menu + 0x2A8u, 0u);
        g.st32(menu + 0x2A4u, 1u);
        g.st32(menu + 0x268u, 1u);
    };
    body();

    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xA0u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
