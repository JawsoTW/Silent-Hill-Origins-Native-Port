// 0x1C1E30 DrawIconList(menu): draws an icon list menu (see ResetIconList 0x1C1BF8). After ForEach_1AF040 the down
// arrow +0x2B8 is shown while the scroll +0x26C is before the last item (count +0x270 - 1) and the up arrow +0x2B4
// while it is past the first (their method +0xF8). With items, the two frame parts +0x2A4/+0x2A8 are shown and the
// up to seven visible items (+0x27C..) are drawn from the top (menu+4), one row (+0x278) apart, centred on x 256
// by their width (Call2175B8Then215DD8 with the item and the size +0x274): each with the colour at 0x69DF28 and an
// alpha that peaks at row 3 (0xAF, 0xC9, 0xE4, 0xFF, 0xE4, 0xC9, 0xAF), damped (DampFloats4) and applied
// (ApplyWithTag with a 512-wide box). Row 3 also moves the frame parts around it. With no items the frame parts are
// hidden and the empty text +0x298 is drawn at the place at 0x69DDF8, size 12.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C1E30, DrawIconList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0xD0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x90}, {16, 0xA0}, {18, 0x80}, {19, 0x70}, {20, 0x60}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[31], 8);
    static const struct { int reg; uint32_t at; } fsaves[] = {{23, 0xC8}, {22, 0xC0}, {21, 0xB8}, {20, 0xB0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    setReg(ctx, 17, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const uint32_t colour = 0x69DF28u;

    // a part's method +0xF8 with a1 = show; the part is left in a2 (objReg) as the game does
    const auto showPart = [&](uint32_t part, uint32_t show, int objReg) {
        setReg(ctx, objReg, part);
        const uint32_t vt = g.ld32(part + 0x258u);
        setReg(ctx, 2, vt);
        setReg(ctx, 5, show);
        setReg(ctx, 3, g.ld32(vt + 0xFCu));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
        callAt(g.ld32(vt + 0xFCu));
    };
    const auto current = [&]() {
        const uint32_t owner = g.ld32(menu + 0x44u);
        setReg(ctx, 2, owner);
        setReg(ctx, 4, g.ld32(owner + 0x144u));
        return callAt(0x216EA0u); // GetCurrent702D34
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu)
    {
        const uint32_t scroll = g.ld32(menu + 0x26Cu);
        setReg(ctx, 6, scroll);
        showPart(g.ld32(menu + 0x2B8u), static_cast<int32_t>(scroll) < static_cast<int32_t>(g.ld32(menu + 0x270u) - 1u) ? 1u : 0u, 7);
        showPart(g.ld32(menu + 0x2B4u), static_cast<int32_t>(g.ld32(menu + 0x26Cu)) > 0 ? 1u : 0u, 6);
    }
    setReg(ctx, 2, g.ld32(menu + 0x270u));
    setReg(ctx, 5, 1u);
    if (g.ld32(menu + 0x270u) != 0)
    {
        ctx->f[23] = 1.0f;
        setReg(ctx, 1, 0x3F800000u);
        setReg(ctx, 16, 0u);
        setReg(ctx, 20, 3u);
        setReg(ctx, 18, menu + 0x27Cu);
        showPart(g.ld32(menu + 0x2A4u), 1u, 6);
        showPart(g.ld32(menu + 0x2A8u), 1u, 6);
        const uint32_t entry = current();
        setReg(ctx, 19, entry);
        float y = g.ldf(menu + 4u);
        ctx->f[22] = y;
        for (uint32_t row = 0; row < 7; ++row)
        {
            setReg(ctx, 16, row);
            setReg(ctx, 18, menu + 0x27Cu + 4u * row);
            const uint32_t item = g.ld32(menu + 0x27Cu + 4u * row);
            setReg(ctx, 5, item);
            if (item != 0 && entry != 0)
            {
                ctx->f[12] = g.ldf(menu + 0x274u);
                ctx->f[13] = 0.0f;
                setReg(ctx, 4, entry);
                callAt(0x2174A8u); // Call2175B8Then215DD8(entry, item, size, 0): the width
                const float width = ctx->f[0];
                ctx->f[21] = width;
                setReg(ctx, 1, 0x3F000000u);
                ctx->f[1] = 256.0f;
                ctx->f[0] = mul_s(width, 0.5f);
                const float left = sub_s(256.0f, ctx->f[0]);
                ctx->f[20] = left;
                setReg(ctx, 4, sp);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 8u);
                callAt(0x3124F4u); // memset(place, 0, 8)
                g.stf(sp + 4u, y);
                setReg(ctx, 2, 0x6A0000u);
                g.stf(sp, left);
                setReg(ctx, 6, colour);
                const uint32_t rgba = g.ld32(colour);
                setReg(ctx, 3, rgba);
                g.st32(sp + 0x10u, rgba);
                static const uint8_t kAlpha[7] = {0xAF, 0xC9, 0xE4, 0xFF, 0xE4, 0xC9, 0xAF};
                setReg(ctx, 2, kAlpha[row]);
                g.st8(sp + 0x13u, kAlpha[row]);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, sp + 4u);
                setReg(ctx, 6, sp + 0x40u);
                setReg(ctx, 7, sp + 0x44u);
                g.stf(sp + 0x40u, 1.0f);
                g.stf(sp + 0x44u, 1.0f);
                callAt(0x1B3680u); // DampFloats4(&x, &y, &sx, &sy)
                setReg(ctx, 4, sp + 0x30u);
                setReg(ctx, 5, 0u);
                setReg(ctx, 6, 0x10u);
                callAt(0x3124F4u); // memset(box, 0, 16)
                ctx->f[1] = g.ldf(menu + 0x274u);
                setReg(ctx, 4, entry);
                ctx->f[2] = g.ldf(sp + 4u);
                setReg(ctx, 6, sp + 0x20u);
                setReg(ctx, 1, 0x44000000u);
                ctx->f[0] = 512.0f;
                setReg(ctx, 7, sp + 0x10u);
                g.stf(sp + 0x34u, ctx->f[2]);
                ctx->f[12] = ctx->f[1];
                g.stf(sp + 0x38u, 512.0f);
                g.stf(sp + 0x3Cu, ctx->f[1]);
                setReg(ctx, 5, g.ld32(menu + 0x27Cu + 4u * row));
                const uint64_t lo = g.ldu64(sp + 0x30u), hi = g.ldu64(sp + 0x38u);
                setReg64(ctx, 9, lo);
                setReg64(ctx, 10, hi);
                g.stu64(sp + 0x20u, lo);
                g.stu64(sp + 0x28u, hi);
                setReg(ctx, 8, 1u);
                callAt(0x2173B0u); // ApplyWithTag(entry, item, box, colour, 1, size)
                if (row == 3)
                {
                    const uint32_t a = g.ld32(menu + 0x2A4u);
                    setReg(ctx, 3, a);
                    ctx->f[1] = add_s(left, width);
                    g.stf(a + 4u, g.ldf(sp + 4u));
                    const uint32_t b = g.ld32(menu + 0x2A8u);
                    setReg(ctx, 2, b);
                    g.stf(b + 4u, g.ldf(sp + 4u));
                    const uint32_t a2 = g.ld32(menu + 0x2A4u);
                    setReg(ctx, 3, a2);
                    ctx->f[0] = sub_s(left, g.ldf(a2 + 8u));
                    g.stf(a2, ctx->f[0]);
                    const uint32_t b2 = g.ld32(menu + 0x2A8u);
                    setReg(ctx, 2, b2);
                    g.stf(b2, ctx->f[1]);
                }
            }
            ctx->f[0] = g.ldf(menu + 0x278u);
            setReg(ctx, 2, row + 1 < 7 ? 1u : 0u);
            y = add_s(y, ctx->f[0]);
            ctx->f[22] = y;
        }
    }
    else
    {
        showPart(g.ld32(menu + 0x2A4u), 0u, 6);
        showPart(g.ld32(menu + 0x2A8u), 0u, 6);
        const uint32_t place = 0x69DDF8u;
        setReg(ctx, 7, place);
        const uint64_t lo = g.ldu64(place), hi = g.ldu64(place + 8u);
        g.stu64(sp, lo);
        g.stu64(sp + 8u, hi);
        setReg(ctx, 3, g.ld32(menu + 0x44u));
        const uint32_t owner = g.ld32(menu + 0x44u);
        setReg64(ctx, 5, hi);
        setReg(ctx, 2, 0x6A0000u);
        setReg(ctx, 4, g.ld32(owner + 0x144u));
        const uint32_t entry = callAt(0x216EA0u); // GetCurrent702D34
        setReg(ctx, 16, entry);
        setReg(ctx, 7, sp + 0xCu);
        setReg(ctx, 4, sp);
        setReg(ctx, 5, sp + 4u);
        setReg(ctx, 6, sp + 8u);
        callAt(0x1B3680u); // DampFloats4
        setReg(ctx, 5, g.ld32(menu + 0x298u));
        setReg(ctx, 1, 0x41400000u);
        ctx->f[12] = 12.0f;
        setReg(ctx, 4, entry);
        setReg(ctx, 7, colour);
        setReg(ctx, 6, sp);
        setReg(ctx, 8, 1u);
        callAt(0x2173B0u); // ApplyWithTag(entry, empty text, place, colour, 1, 12)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x50u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    retVoid(ctx); // v0 is whatever is left in it
}
