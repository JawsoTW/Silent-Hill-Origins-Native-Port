// 0x1C2D98 DrawStatList(menu, view): draws the rows of a stat list, from row +0x28C down from y = menu+4 while y is
// at most 250 and rows remain (27 at most). Each row is 0x34 bytes from +0x294 (its kind) with the text name at
// +0x29C and the second name at +0x2A0. A kind 0 row draws its text at x +0x270 (width +0x274, size +0x26C) and its
// second text at +0x278 (width +0x27C) with ApplyWithTag mode 2; a kind 1 row with an icon (+0x2C0) draws the icon
// quad (texture +0x268, at x +0x270, size +0x280, uv from the table at 0x69E1A0 + 8 * row, through the quad
// +0x150) and its text after the icon (x + size + 3, y + +0x288). Both kinds move y down by +0x284; other rows are
// skipped. Texts go through the current entry for owner+0x144 (GetCurrent702D34) and nothing is drawn without one.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C2D98, DrawStatList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0xC0}, {17, 0xB0}, {21, 0x70}, {18, 0xA0}, {19, 0x90}, {20, 0x80}, {22, 0x60}, {23, 0x50}, {30, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    g.stf(frame.at(0xD8u), ctx->f[21]);
    g.stf(frame.at(0xD0u), ctx->f[20]);
    setReg(ctx, 16, view);
    setReg(ctx, 17, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t sp = frame.at(0u), place = sp + 0x10u, box = sp + 0x20u;
    const uint32_t font = menu + 0x250u, quad = menu + 0x150u;

    // the 16-byte box at sp+0x20 copied to sp+0x10 through two 64-bit registers (r1st, r2nd)
    const auto copyBox = [&](int r1st, int r2nd) {
        const uint64_t lo = g.ldu64(box), hi = g.ldu64(box + 8u);
        setReg64(ctx, r1st, lo);
        setReg64(ctx, r2nd, hi);
        g.stu64(place, lo);
        g.stu64(place + 8u, hi);
    };
    const auto clearBox = [&]() {
        setReg(ctx, 4, box);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x10u);
        callAt(0x3124F4u); // memset(box, 0, 16)
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    const uint32_t owner = g.ld32(menu + 0x44u);
    setReg(ctx, 2, owner);
    ctx->f[1] = g.ldf(view + 0x80u);
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[0] = 1.0f;
    setReg(ctx, 4, g.ld32(owner + 0x144u));
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[21] = scale;
    float y = g.ldf(menu + 4u);
    ctx->f[20] = y;
    const uint32_t entry = callAt(0x216EA0u); // GetCurrent702D34
    setReg(ctx, 21, entry);
    const auto body = [&]() {
        if (entry == 0)
            return;
        uint32_t row = g.ld32(menu + 0x28Cu);
        setReg(ctx, 18, row);
        setReg(ctx, 2, static_cast<int32_t>(row) < 27 ? 1u : 0u);
        if (static_cast<int32_t>(row) >= 27)
            return;
        setReg(ctx, 1, 0x437A0000u);
        ctx->f[0] = 250.0f;
        if (lt_s(250.0f, y))
            return;
        uint32_t uv = (row << 3) - 0x64u + 0x69E208u;
        setReg(ctx, 2, 0x69E208u);
        setReg(ctx, 3, (row << 3) - 0x64u);
        setReg(ctx, 20, uv);
        setReg(ctx, 30, place);
        setReg(ctx, 23, menu + 0x29Cu);
        setReg(ctx, 19, font);
        setReg(ctx, 22, quad);
        for (;;)
        {
            setReg(ctx, 2, 0x34u);
            const uint32_t off = mult(row, 0x34u);
            setReg(ctx, 16, off);
            const uint32_t kind = g.ld32(menu + off + 0x294u);
            setReg(ctx, 3, kind);
            setReg(ctx, 2, 1u);
            bool drawn = false;
            if (kind == 0)
            {
                clearBox();
                ctx->f[0] = g.ldf(menu + 0x270u);
                setReg(ctx, 2, menu + 0x29Cu + off);
                ctx->f[1] = g.ldf(menu + 0x274u);
                setReg(ctx, 4, entry);
                ctx->f[2] = g.ldf(menu + 0x26Cu);
                setReg(ctx, 6, place);
                g.stf(box, ctx->f[0]);
                setReg(ctx, 7, font);
                g.stf(box + 8u, ctx->f[1]);
                ctx->f[12] = ctx->f[2];
                setReg(ctx, 5, g.ld32(menu + 0x29Cu + off));
                g.stf(box + 4u, y);
                g.stf(box + 0xCu, ctx->f[2]);
                copyBox(2, 3);
                setReg(ctx, 8, 0u);
                callAt(0x2173B0u); // ApplyWithTag(entry, text, place, font, 0, size)
                ctx->f[0] = g.ldf(menu + 0x278u);
                setReg(ctx, 5, off + menu + 0x2A0u);
                ctx->f[1] = g.ldf(menu + 0x27Cu);
                ctx->f[12] = g.ldf(menu + 0x26Cu);
                setReg(ctx, 4, entry);
                g.stf(place, ctx->f[0]);
                setReg(ctx, 6, place);
                g.stf(place + 8u, ctx->f[1]);
                setReg(ctx, 7, font);
                setReg(ctx, 8, 2u);
                ++row;
                setReg(ctx, 18, row);
                callAt(0x2173B0u); // ApplyWithTag(entry, &second, place, font, 2, size)
                drawn = true;
            }
            else if (kind == 1 && g.ld32(menu + off + 0x2C0u) != 0)
            {
                setReg(ctx, 2, menu + off);
                setReg(ctx, 3, g.ld32(menu + off + 0x2C0u));
                setReg(ctx, 4, g.ld32(menu + 0x268u));
                callAt(0x1B4010u); // Submit_1B4010(icon texture)
                setReg(ctx, 2, 0x730FC8u);
                ctx->f[14] = g.ldf(menu + 0x280u);
                setReg(ctx, 1, 0x3F000000u);
                ctx->f[1] = 0.125f;
                ctx->f[0] = 0.5f;
                ctx->f[13] = y;
                ctx->f[16] = g.ldf(0x730FC8u + 0x18u);
                ctx->f[17] = scale;
                ctx->f[12] = g.ldf(menu + 0x270u);
                ctx->f[15] = ctx->f[14];
                ctx->f[18] = g.ldf(uv - 4u);
                setReg(ctx, 6, 0u);
                ctx->f[19] = g.ldf(uv);
                setReg(ctx, 4, quad);
                g.stf(sp, 0.125f);
                setReg(ctx, 5, font);
                g.stf(sp + 8u, 0.5f);
                callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, font, 0)
                setReg(ctx, 4, quad);
                setReg(ctx, 5, 4u);
                callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
                clearBox();
                ctx->f[2] = g.ldf(menu + 0x280u);
                setReg(ctx, 2, menu + 0x29Cu + off);
                ctx->f[1] = g.ldf(menu + 0x270u);
                setReg(ctx, 4, entry);
                ctx->f[0] = g.ldf(menu + 0x288u);
                setReg(ctx, 6, place);
                ctx->f[1] = add_s(ctx->f[1], ctx->f[2]);
                setReg(ctx, 1, 0x40400000u);
                ctx->f[3] = 3.0f;
                ctx->f[0] = add_s(y, ctx->f[0]);
                ctx->f[4] = g.ldf(menu + 0x26Cu);
                ctx->f[2] = g.ldf(menu + 0x274u);
                setReg(ctx, 7, font);
                ctx->f[1] = add_s(ctx->f[1], 3.0f);
                setReg(ctx, 5, g.ld32(menu + 0x29Cu + off));
                g.stf(box + 4u, ctx->f[0]);
                ctx->f[12] = ctx->f[4];
                g.stf(box + 8u, ctx->f[2]);
                setReg(ctx, 8, 0u);
                g.stf(box, ctx->f[1]);
                g.stf(box + 0xCu, ctx->f[4]);
                copyBox(3, 9);
                ++row;
                setReg(ctx, 18, row);
                callAt(0x2173B0u); // ApplyWithTag(entry, text, place, font, 0, size)
                drawn = true;
            }
            else
            {
                ++row;
                setReg(ctx, 18, row);
            }
            if (drawn)
            {
                ctx->f[0] = g.ldf(menu + 0x284u);
                y = add_s(y, ctx->f[0]);
                ctx->f[20] = y;
            }
            setReg(ctx, 2, static_cast<int32_t>(row) < 27 ? 1u : 0u);
            uv += 8u;
            setReg(ctx, 20, uv);
            if (static_cast<int32_t>(row) >= 27)
                return;
            setReg(ctx, 1, 0x437A0000u);
            ctx->f[0] = 250.0f;
            setReg(ctx, 2, 0x34u); // the branch's delay slot runs on the way out too
            if (lt_s(250.0f, y))
                return;
        }
    };
    body();

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[21] = g.ldf(frame.at(0xD8u));
    ctx->f[20] = g.ldf(frame.at(0xD0u));
    retVoid(ctx); // v0 is whatever is left in it
}
