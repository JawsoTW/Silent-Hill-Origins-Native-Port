// 0x1C7610 ScrollPickMenu(menu, step, amount f12): scrolls a pick menu. Nothing happens once it is done (+0x298).
// The slot is used (UseSlot_1AE9B0); with step 0 and +0x2A4 clear, each of the eight 0x14-byte boxes at 0x69F430 is
// copied to a local {x, y, w, h}, damped (DampFloats4_1B22E8 0x1B3680) and tested on the range (Call1B70F0IfSet
// 0x1B70C8). The first hit steps that counter (StepCounter278_1C7C30 0x1C77C0(menu, i, 1)) and tells the part +0x264
// (vtable +0x34 slot +0x50, 0); when then all eight words match (Same8Words69F3F0 0x1C7BF0) the part is told 1 and
// +0x29C = +0x298 = 1, +0x2A0 = 0. With no hit (or a step) the range +0x260, when set, is scrolled (Scroll_1B6F20).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C7610, ScrollPickMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t step = reg64(ctx, 5);
    const Frame frame(ctx, 0xC0);
    const int saves[11][2] = {{16, 0xA0}, {19, 0x70}, {17, 0x90}, {18, 0x80}, {20, 0x60}, {21, 0x50},
                              {22, 0x40}, {23, 0x30}, {30, 0x20}, {31, 0x10}, {-1, 0}};
    for (const auto &sv : saves)
        if (sv[0] >= 0)
            std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xB0u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            if (sv[0] >= 0)
                std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xB0u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto tellPart = [&](uint32_t value) {
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        setReg(ctx, 5, value);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        return callAt(g.ld32(vt + 0x54u));
    };
    // EE mult: the low 32 bits of the product (sign-extended) in lo, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    setReg(ctx, 16, menu);
    setReg64(ctx, 19, step);
    ctx->f[20] = ctx->f[12];

    setReg(ctx, 2, g.ld32(menu + 0x298u));
    if (g.ld32(menu + 0x298u) != 0)
        return finish();
    callAt(0x1AE9B0u); // UseSlot_1AE9B0 (menu, step)
    if (step == 0 && (setReg(ctx, 2, g.ld32(menu + 0x2A4u)), g.ld32(menu + 0x2A4u) == 0))
    {
        const uint32_t box = frame.at(0u), boxes = 0x69F430u;
        setReg(ctx, 18, boxes);
        setReg(ctx, 23, box + 4u);
        setReg(ctx, 30, boxes + 0xCu);
        setReg(ctx, 22, box + 8u);
        setReg(ctx, 20, box + 0xCu);
        setReg(ctx, 21, 1u);
        for (uint32_t i = 0; i < 8u; ++i)
        {
            setReg(ctx, 17, i);
            setReg(ctx, 4, box);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0x10u);
            callAt(0x3124F4u); // memset(box, 0, 16)
            const uint32_t entry = boxes + mult(i, 0x14u);
            setReg(ctx, 4, box);
            setReg(ctx, 5, box + 4u);
            setReg(ctx, 7, box + 0xCu);
            setReg(ctx, 6, box + 8u);
            setReg(ctx, 9, entry + 0xCu);
            setReg(ctx, 3, entry);
            setReg(ctx, 8, entry);
            setReg(ctx, 2, entry);
            for (uint32_t k = 0; k < 4u; ++k)
            {
                ctx->f[k] = g.ldf(entry + 4u * k);
                g.stf(box + 4u * k, ctx->f[k]);
            }
            callAt(0x1B3680u); // DampFloats4_1B22E8
            setReg(ctx, 4, g.ld32(menu + 0x260u));
            setReg(ctx, 5, box);
            const uint32_t hit = callAt(0x1B70C8u); // Call1B70F0IfSet
            setReg(ctx, 4, menu);
            if (hit != 0)
            {
                setReg(ctx, 6, 1u);
                setReg(ctx, 5, i);
                callAt(0x1C77C0u); // StepCounter278_1C7C30
                tellPart(0u);
                setReg(ctx, 4, menu);
                const uint32_t same = callAt(0x1C7BF0u); // Same8Words69F3F0
                setReg(ctx, 5, 1u);
                if (same != 0)
                {
                    tellPart(1u);
                    g.st32(menu + 0x29Cu, 1u);
                    g.st32(menu + 0x2A0u, 0u);
                    g.st32(menu + 0x298u, 1u);
                }
                return finish();
            }
            setReg(ctx, 17, i + 1u);
            setReg(ctx, 2, i + 1u < 8u ? 1u : 0u);
            setReg(ctx, 4, box);
        }
    }
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg64(ctx, 5, step);
    if (range != 0)
    {
        ctx->f[12] = ctx->f[20];
        callAt(0x1B6F20u); // Scroll_1B6F20
    }
    finish();
}
