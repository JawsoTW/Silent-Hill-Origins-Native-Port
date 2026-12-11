// 0x1CF078 ScrollMarkMenu(menu, step, amount f12): input step of a menu with thirteen fixed marks (four floats each
// at 0x6A0728). It does nothing while +0x27C is set. Otherwise it uses its slot (UseSlot_1AE9B0); on step 0x15 it
// checks every mark against the range +0x260 (DampFloats4, then Call1B70F0IfSet): a mark hit while none is picked
// (+0x280 == 0) tells the part +0x264 (method +0x50 with 0) and is picked (+0x280 = 1, +0x28C = its index). On step
// 0x1F a picked mark tells the part (1), is dropped (+0x280 = 0), ReplaceState14 runs and +0x28C becomes 14. Last,
// with a range and nothing picked, the range is scrolled (Scroll_1B6F20(range, step, amount)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF078, ScrollMarkMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xB0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x90}, {19, 0x60}, {17, 0x80}, {18, 0x70}, {20, 0x50}, {21, 0x40}, {22, 0x30}, {23, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xA0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    setReg(ctx, 19, step);
    ctx->f[20] = amount;
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t marks = 0x6A0728u;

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
        setReg(ctx, 2, g.ld32(menu + 0x27Cu));
        if (g.ld32(menu + 0x27Cu) != 0)
            return;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        if (step == 0x15u)
        {
            setReg(ctx, 22, sp + 4u);
            setReg(ctx, 21, sp + 8u);
            setReg(ctx, 20, sp + 0xCu);
            setReg(ctx, 23, 1u);
            for (uint32_t i = 0; i < 13; ++i)
            {
                const uint32_t mark = marks + 16u * i;
                setReg(ctx, 18, i);
                setReg(ctx, 17, mark);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 0x10u);
                callAt(0x3124F4u); // memset(local, 0, 16)
                ctx->f[2] = g.ldf(mark);
                ctx->f[3] = g.ldf(mark + 4u);
                ctx->f[1] = g.ldf(mark + 8u);
                ctx->f[0] = g.ldf(mark + 0xCu);
                g.stf(sp, ctx->f[2]);
                g.stf(sp + 4u, ctx->f[3]);
                g.stf(sp + 8u, ctx->f[1]);
                g.stf(sp + 0xCu, ctx->f[0]);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, sp + 4u);
                setReg(ctx, 7, sp + 0xCu);
                setReg(ctx, 6, sp + 8u);
                callAt(0x1B3680u); // DampFloats4(&m0, &m1, &m2, &m3)
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                setReg(ctx, 5, sp);
                if (callAt(0x1B70C8u) != 0) // Call1B70F0IfSet(range, mark)
                {
                    setReg(ctx, 2, g.ld32(menu + 0x280u));
                    if (g.ld32(menu + 0x280u) == 0)
                    {
                        tellPart(0u);
                        g.st32(menu + 0x280u, 1u);
                        g.st32(menu + 0x28Cu, i);
                    }
                }
                setReg(ctx, 2, i + 1 < 13 ? 1u : 0u);
            }
            setReg(ctx, 18, 13u);
            setReg(ctx, 17, marks + 0xD0u);
        }
        else
        {
            setReg(ctx, 2, 0x1Fu);
            if (step == 0x1Fu)
            {
                setReg(ctx, 2, g.ld32(menu + 0x280u));
                setReg(ctx, 5, 1u);
                if (g.ld32(menu + 0x280u) != 0)
                {
                    tellPart(1u);
                    g.st32(menu + 0x280u, 0u);
                    setReg(ctx, 4, menu);
                    callAt(0x1CF608u); // ReplaceState14_1CF660(menu)
                    setReg(ctx, 2, 0xEu);
                    g.st32(menu + 0x28Cu, 0xEu);
                }
            }
        }
        const uint32_t range = g.ld32(menu + 0x260u);
        setReg(ctx, 4, range);
        if (range == 0)
            return;
        setReg(ctx, 2, g.ld32(menu + 0x280u));
        if (g.ld32(menu + 0x280u) != 0)
            return;
        setReg(ctx, 5, step);
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20(range, step, amount)
    };
    body();

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xA0u));
    retVoid(ctx); // v0 is whatever is left in it
}
