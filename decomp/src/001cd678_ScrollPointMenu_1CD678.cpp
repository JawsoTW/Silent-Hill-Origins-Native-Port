// 0x1CD678 ScrollPointMenu(menu, step, amount f12): input step of a menu with ten fixed points (the table of four
// floats each at 0x6A01C8). It does nothing while +0x290 is set. Otherwise it uses its slot (UseSlot_1AE9B0); on step
// 0x15 it checks every point against the range +0x260 (DampFloats4, then Call1B70F0IfSet): the first point hit while
// no point is picked (+0x270 == 0) is picked (+0x274 = its index, +0x270 = 1) and the part +0x264 is told (method
// +0x50 with 4 for point 6, else 0). On step 0x1F a picked point is dropped (+0x270 = 0); unless it was point 6 the
// part is told (1) and ReplaceState11 runs; either way +0x274 becomes 11. Last, with a range and no point picked, the
// range is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CD678, ScrollPointMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xC0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0xA0}, {20, 0x60}, {17, 0x90}, {18, 0x80}, {19, 0x70}, {21, 0x50}, {22, 0x40}, {23, 0x30}, {30, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xB0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 20, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t points = 0x6A01C8u;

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
        setReg(ctx, 2, g.ld32(menu + 0x290u));
        if (g.ld32(menu + 0x290u) != 0)
            return;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        if (step == 0x15u)
        {
            setReg(ctx, 23, sp + 4u);
            setReg(ctx, 30, points);
            setReg(ctx, 22, sp + 8u);
            setReg(ctx, 21, sp + 0xCu);
            for (uint32_t i = 0; i < 10; ++i)
            {
                const uint32_t pt = points + 16u * i;
                setReg(ctx, 17, i);
                setReg(ctx, 18, pt);
                setReg(ctx, 19, pt + 4u);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 0x10u);
                callAt(0x3124F4u); // memset(local, 0, 16)
                setReg(ctx, 2, pt);
                ctx->f[2] = g.ldf(pt);
                ctx->f[0] = g.ldf(pt + 4u);
                ctx->f[3] = g.ldf(pt + 8u);
                ctx->f[1] = g.ldf(pt + 0xCu);
                g.stf(sp, ctx->f[2]);
                g.stf(sp + 4u, ctx->f[0]);
                g.stf(sp + 8u, ctx->f[3]);
                g.stf(sp + 0xCu, ctx->f[1]);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, sp + 4u);
                setReg(ctx, 7, sp + 0xCu);
                setReg(ctx, 6, sp + 8u);
                callAt(0x1B3680u); // DampFloats4(&p0, &p1, &p2, &p3)
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                setReg(ctx, 5, sp);
                const uint32_t hit = callAt(0x1B70C8u); // Call1B70F0IfSet(range, point)
                if (hit != 0)
                {
                    setReg(ctx, 2, g.ld32(menu + 0x270u));
                    if (g.ld32(menu + 0x270u) == 0)
                    {
                        setReg(ctx, 3, 1u);
                        g.st32(menu + 0x274u, i);
                        setReg(ctx, 2, 6u);
                        g.st32(menu + 0x270u, 1u);
                        tellPart(i == 6 ? 4u : 0u);
                    }
                }
                setReg(ctx, 2, i + 1 < 10 ? 1u : 0u);
            }
            setReg(ctx, 17, 10u);
            setReg(ctx, 18, points + 0xA0u);
            setReg(ctx, 19, points + 0xA4u);
        }
        else
        {
            setReg(ctx, 2, 0x1Fu);
            if (step == 0x1Fu)
            {
                setReg(ctx, 2, g.ld32(menu + 0x270u));
                if (g.ld32(menu + 0x270u) == 0)
                    setReg(ctx, 2, 6u);
                else
                {
                    setReg(ctx, 2, 6u);
                    const uint32_t picked = g.ld32(menu + 0x274u);
                    setReg(ctx, 3, picked);
                    g.st32(menu + 0x270u, 0u);
                    if (picked != 6u)
                    {
                        tellPart(1u);
                        setReg(ctx, 4, menu);
                        callAt(0x1CDBC0u); // ReplaceState11_1CDC18(menu)
                    }
                    setReg(ctx, 2, 0xBu);
                    g.st32(menu + 0x274u, 0xBu);
                }
            }
        }
        const uint32_t range = g.ld32(menu + 0x260u);
        setReg(ctx, 4, range);
        if (range == 0)
            return;
        setReg(ctx, 2, g.ld32(menu + 0x270u));
        if (g.ld32(menu + 0x270u) != 0)
            return;
        setReg(ctx, 5, step);
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
    };
    body();

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xB0u));
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
