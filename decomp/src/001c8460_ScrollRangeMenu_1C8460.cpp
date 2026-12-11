// 0x1C8460 ScrollRangeMenu(menu, step, amount f12): scrolls a range menu. When the menu is not fading (+0x270) and
// has no lock (+0x26C) it uses its slot (UseSlot_1AE9B0); with step 0 it measures how far the range +0x260 is from
// its home point (431,96), or (386,96) when Global33830CHas198 (0x1B22E8) is set, and when that distance
// (V2dLength24EAD0) is below the limit at 0x6F86B0 it tells the part +0x264 (method +0x50) and starts the fade
// (StartFade270 0x1C85A0). Then the range, when present, is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C8460, ScrollRangeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[17], 16);
    g.stf(frame.at(0x60u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 17, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    const auto measure = [&]() {
        const uint32_t sp = frame.at(0u);
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 8u);
        callAt(0x3124F4u); // memset(local, 0, 8)
        setReg(ctx, 4, sp + 0x20u);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 8u);
        callAt(0x3124F4u); // memset(home, 0, 8)
        const uint32_t has198 = callAt(0x1B22E8u); // Global33830CHas198
        const float homeX = has198 != 0 ? 386.0f : 431.0f;
        g.stf(sp + 0x20u, homeX);
        g.stf(sp + 0x24u, 96.0f);
        const uint64_t home = g.ldu64(sp + 0x20u);
        g.stu64(sp + 0x10u, home);
        const uint32_t range = g.ld32(menu + 0x260u);
        setReg(ctx, 2, range);
        g.stf(sp, sub_s(g.ldf(range), g.ldf(sp + 0x10u)));
        ctx->f[2] = g.ldf(sp + 0x14u);
        ctx->f[0] = sub_s(g.ldf(range + 4u), ctx->f[2]);
        ctx->f[1] = g.ldf(sp);
        g.stf(sp + 4u, ctx->f[0]);
        setReg(ctx, 4, sp);
        callAt(0x24EAD0u); // V2dLength24EAD0
        setReg(ctx, 2, 0x700000u);
        ctx->f[1] = g.ldf(0x6F86B0u);
        setReg(ctx, 5, 0u);
        if (!lt_s(ctx->f[0], ctx->f[1]))
            return;
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u)); // part's method +0x50
        setReg(ctx, 4, menu);
        callAt(0x1C85A0u); // StartFade270
    };

    if (g.ld32(menu + 0x270u) == 0)
    {
        setReg(ctx, 2, g.ld32(menu + 0x270u));
        const uint32_t lock = g.ld32(menu + 0x26Cu);
        setReg(ctx, 2, lock);
        if (lock == 0)
        {
            callAt(0x1AE9B0u); // UseSlot_1AE9B0 (menu, step)
            if (step == 0)
                measure();
        }
    }
    else
        setReg(ctx, 2, g.ld32(menu + 0x270u));

    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0x60u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
