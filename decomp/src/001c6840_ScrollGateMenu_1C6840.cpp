// 0x1C6840 ScrollGateMenu(menu, step, amount f12): scrolls a gate menu. Only when none of its six gates
// (+0x2A4 + 16*i) is set and +0x294 and +0x274 are clear does it use its slot (UseSlot_1AE9B0). Then with step 0
// it tries the gates 0..5 in turn (ToggleGate_1C69A8(menu, i)) and returns the first non-zero answer straight away;
// gate 5, when the menu is not fading (+0x270), is instead checked on the range (Call1B70F0IfSet 0x1B70C8 with the
// name at 0x69F278) and on success tells the part +0x264 (method +0x50, 2) and stops. Step 3 sets +0x274. Last, the
// range +0x260, when present, is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6840, ScrollGateMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const int saved[5][2] = {{16, 0x50}, {18, 0x30}, {17, 0x40}, {19, 0x20}, {20, 0x10}};
    for (const auto &s : saved)
        std::memcpy(mem(rdram, frame.at(s[1])), &ctx->r[s[0]], 16);
    g.stf(frame.at(0x60u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&]() {
        for (const auto &s : saved)
            std::memcpy(&ctx->r[s[0]], mem(rdram, frame.at(s[1])), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ctx->f[20] = g.ldf(frame.at(0x60u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 16, menu);
    setReg(ctx, 18, step);
    ctx->f[20] = ctx->f[12];

    // is any gate set? (gate 0 first, then 1..5)
    bool gateSet = g.ld32(menu + 0x2A4u) != 0;
    setReg(ctx, 2, g.ld32(menu + 0x2A4u));
    uint32_t i = 0;
    while (!gateSet)
    {
        ++i;
        setReg(ctx, 4, i);
        setReg(ctx, 2, i << 4);
        if (i >= 6)
            break;
        setReg(ctx, 2, menu + (i << 4));
        setReg(ctx, 3, g.ld32(menu + (i << 4) + 0x2A4u));
        gateSet = g.ld32(menu + (i << 4) + 0x2A4u) != 0;
    }
    setReg(ctx, 4, i);
    setReg(ctx, 5, gateSet ? 1u : 0u);

    setReg(ctx, 2, g.ld32(menu + 0x294u));
    if (g.ld32(menu + 0x294u) == 0 && !gateSet && (setReg(ctx, 2, g.ld32(menu + 0x274u)), g.ld32(menu + 0x274u) == 0))
    {
        setReg(ctx, 4, menu);
        setReg(ctx, 5, step);
        ctx->f[12] = ctx->f[20];
        callAt(0x1AE9B0u); // UseSlot_1AE9B0
        setReg(ctx, 2, 3u);
        if (step != 0)
        {
            if (step == 3)
            {
                setReg(ctx, 2, 1u);
                g.st32(menu + 0x274u, 1u);
            }
        }
        else
        {
            setReg(ctx, 20, 5u);
            setReg(ctx, 19, 0x6A0000u);
            for (uint32_t gate = 0; gate < 6; ++gate)
            {
                setReg(ctx, 17, gate);
                setReg(ctx, 4, menu);
                bool tryGate = true;
                if (gate == 5)
                {
                    setReg(ctx, 2, g.ld32(menu + 0x270u));
                    setReg(ctx, 5, 5u);
                    if (g.ld32(menu + 0x270u) == 0)
                    {
                        tryGate = false;
                        setReg(ctx, 4, g.ld32(menu + 0x260u));
                        setReg(ctx, 5, 0x69F278u);
                        const uint32_t hit = callAt(0x1B70C8u); // Call1B70F0IfSet
                        setReg(ctx, 5, 2u);
                        if (hit != 0)
                        {
                            const uint32_t part = g.ld32(menu + 0x264u);
                            setReg(ctx, 6, part);
                            const uint32_t vt = g.ld32(part + 0x34u);
                            setReg(ctx, 2, vt);
                            setReg(ctx, 3, g.ld32(vt + 0x54u));
                            setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
                            callAt(g.ld32(vt + 0x54u)); // part's method +0x50 (2)
                        }
                    }
                }
                if (tryGate)
                {
                    setReg(ctx, 5, gate);
                    if (callAt(0x1C69A8u) != 0) // ToggleGate_1C69A8
                        return finish();
                }
                setReg(ctx, 17, gate + 1);
                setReg(ctx, 2, gate + 1 < 6 ? 1u : 0u);
            }
        }
    }
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20
    }
    finish();
}
