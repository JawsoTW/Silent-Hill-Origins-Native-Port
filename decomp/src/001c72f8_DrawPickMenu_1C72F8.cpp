// 0x1C72F8 DrawPickMenu(menu, view): draws a pick menu (see ScrollPickMenu 0x1C7610) with texture +0x270: eight
// slots (places of 0x14 bytes at 0x69F430: x, y, w, h), each showing the piece +0x278[i] (uv of 16 bytes at
// 0x69F4D0). While a piece is turning over (+0x2A4) in slot +0x2A8, that slot shows the old piece +0x2AC shrinking
// down from the top and the new one growing from below, split at +0x2B8 (0..1) of the height. When +0x298 is set the
// banner (texture +0x274, quad 227,372 - 458,65) is drawn too. Every quad uses sprite 0x69F3E8 scaled by
// 1 / view+0x80 and goes out with CallHook730FF8_4; last a present marker +0x260 is drawn (DrawMarker_1B6E38).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C72F8, DrawPickMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x1E0);
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u;
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x1A0}, {16, 0x1B0}, {18, 0x190}, {19, 0x180}, {20, 0x170}, {21, 0x160}, {22, 0x150}, {23, 0x140}, {30, 0x130}};
    std::memcpy(mem(rdram, frame.at(saves[0].at)), &ctx->r[17], 16);
    g.st32(sp + 0x110u, view);
    for (size_t k = 1; k < std::size(saves); ++k)
        std::memcpy(mem(rdram, frame.at(saves[k].at)), &ctx->r[saves[k].reg], 16);
    static const struct { int reg; uint32_t at; } fsaves[] = {{23, 0x1D8}, {22, 0x1D0}, {21, 0x1C8}, {20, 0x1C0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    std::memcpy(mem(rdram, frame.at(0x120u)), &ctx->r[31], 8);
    setReg(ctx, 17, menu);
    setReg(ctx, 18, menu + 0x278u);
    setReg(ctx, 20, 0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sprite = 0x69F3E8u, places = 0x69F430u, uvs = 0x69F4D0u, layer = 0x730FC8u;
    const auto drawQuad = [&]() {
        setReg(ctx, 4, quad);
        setReg(ctx, 5, sprite);
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    setReg(ctx, 2, g.ld32(sp + 0x110u));
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[0] = 1.0f;
    ctx->f[1] = g.ldf(g.ld32(sp + 0x110u) + 0x80u);
    setReg(ctx, 4, g.ld32(menu + 0x270u));
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[22] = scale;
    ctx->f[23] = 1.0f;
    callAt(0x1B4010u); // Submit_1B4010(texture)
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 4, quad);
    setReg(ctx, 30, layer);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x100u);
    callAt(0x3124F4u); // memset(quad, 0, 0x100)
    setReg(ctx, 2, 0x6A0000u);
    setReg(ctx, 3, 0x6A0000u);
    setReg(ctx, 19, uvs);
    setReg(ctx, 23, uvs + 4u);
    setReg(ctx, 22, uvs + 8u);
    setReg(ctx, 21, uvs + 0xCu);
    for (uint32_t i = 0; i < 8; ++i)
    {
        const uint32_t place = places + 0x14u * i, pieceAt = menu + 0x278u + 4u * i;
        setReg(ctx, 16, place);
        setReg(ctx, 18, pieceAt);
        setReg(ctx, 20, i);
        setReg(ctx, 2, g.ld32(menu + 0x2A4u));
        bool turning = g.ld32(menu + 0x2A4u) != 0;
        if (turning)
        {
            setReg(ctx, 2, g.ld32(menu + 0x2A8u));
            turning = i == g.ld32(menu + 0x2A8u);
        }
        if (turning)
        {
            const uint32_t oldUv = (g.ld32(menu + 0x2ACu) << 4);
            setReg(ctx, 3, oldUv);
            setReg(ctx, 4, quad);
            float t = g.ldf(menu + 0x2B8u);
            ctx->f[13] = t;
            ctx->f[17] = scale;
            const float h = g.ldf(place + 0xCu);
            ctx->f[20] = h;
            ctx->f[15] = sub_s(1.0f, t);
            ctx->f[0] = g.ldf(oldUv + uvs + 0xCu);
            ctx->f[13] = mul_s(h, t);
            const float y = g.ldf(place + 4u);
            ctx->f[21] = y;
            ctx->f[1] = g.ldf(oldUv + uvs + 8u);
            ctx->f[0] = mul_s(ctx->f[0], ctx->f[15]);
            setReg(ctx, 2, oldUv + uvs);
            ctx->f[15] = mul_s(h, ctx->f[15]);
            setReg(ctx, 3, oldUv + uvs + 4u);
            ctx->f[13] = add_s(y, ctx->f[13]);
            ctx->f[19] = g.ldf(oldUv + uvs + 4u);
            ctx->f[16] = g.ldf(layer + 0x18u);
            ctx->f[18] = g.ldf(oldUv + uvs);
            ctx->f[12] = g.ldf(place);
            ctx->f[14] = g.ldf(place + 8u);
            g.stf(sp, ctx->f[1]);
            g.stf(sp + 8u, ctx->f[0]);
            drawQuad();
            const uint32_t newUv = g.ld32(pieceAt) << 4;
            setReg(ctx, 3, newUv);
            setReg(ctx, 4, quad);
            t = g.ldf(menu + 0x2B8u);
            ctx->f[15] = t;
            ctx->f[13] = y;
            ctx->f[16] = g.ldf(layer + 0x18u);
            setReg(ctx, 5, newUv + uvs + 0xCu);
            ctx->f[19] = sub_s(1.0f, t);
            ctx->f[0] = g.ldf(newUv + uvs + 0xCu);
            setReg(ctx, 2, newUv + uvs + 4u);
            ctx->f[1] = g.ldf(newUv + uvs + 4u);
            ctx->f[19] = mul_s(ctx->f[0], ctx->f[19]);
            ctx->f[2] = g.ldf(newUv + uvs + 8u);
            ctx->f[0] = mul_s(ctx->f[0], t);
            setReg(ctx, 3, newUv + uvs);
            ctx->f[15] = mul_s(h, t);
            ctx->f[12] = g.ldf(place);
            ctx->f[19] = add_s(ctx->f[1], ctx->f[19]);
            ctx->f[18] = g.ldf(newUv + uvs);
            ctx->f[14] = g.ldf(place + 8u);
            g.stf(sp, ctx->f[2]);
            ctx->f[17] = scale;
            g.stf(sp + 8u, ctx->f[0]);
            drawQuad();
        }
        else
        {
            const uint32_t uv = g.ld32(pieceAt) << 4;
            setReg(ctx, 2, 0x6A0000u);
            ctx->f[16] = g.ldf(layer + 0x18u);
            setReg(ctx, 3, uv + uvs + 4u);
            ctx->f[12] = g.ldf(place);
            setReg(ctx, 7, uv + uvs + 0xCu);
            ctx->f[0] = g.ldf(uv + uvs + 0xCu);
            ctx->f[1] = g.ldf(uv + uvs + 8u);
            setReg(ctx, 2, uv + uvs + 8u);
            ctx->f[18] = g.ldf(uv + uvs);
            ctx->f[13] = g.ldf(place + 4u);
            ctx->f[17] = scale;
            ctx->f[19] = g.ldf(uv + uvs + 4u);
            ctx->f[14] = g.ldf(place + 8u);
            ctx->f[15] = g.ldf(place + 0xCu);
            g.stf(sp, ctx->f[1]);
            g.stf(sp + 8u, ctx->f[0]);
            drawQuad();
        }
        setReg(ctx, 2, i + 1 < 8 ? 1u : 0u);
    }
    setReg(ctx, 20, 8u);
    setReg(ctx, 16, places + 0xA0u);
    setReg(ctx, 18, menu + 0x298u);
    setReg(ctx, 2, g.ld32(menu + 0x298u));
    if (g.ld32(menu + 0x298u) != 0)
    {
        setReg(ctx, 4, g.ld32(menu + 0x274u));
        callAt(0x1B4010u); // Submit_1B4010(banner texture)
        setReg(ctx, 2, layer);
        setReg(ctx, 3, 0x6A0000u);
        setReg(ctx, 1, 0x42820000u);
        ctx->f[0] = 1.0f;
        ctx->f[18] = 0.0f;
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[12] = 227.0f;
        ctx->f[13] = 372.0f;
        ctx->f[14] = 458.0f;
        ctx->f[17] = scale;
        ctx->f[15] = 65.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp + 8u, 1.0f);
        g.stf(sp, 1.0f);
        drawQuad();
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, g.ld32(sp + 0x110u));
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x120u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    retVoid(ctx); // v0 is whatever is left in it
}
