// 0x1CCCD0 DrawDialPanel(menu, view): draws a panel with a turning needle. After ForEach_1AF040 the panel's quad
// (menu+0..+0xC) is moved 76 to the right unless Global33830CHas198 is set (and moved back at the end, as the game
// does, through float adds). While zoomed (+0x288) it draws the backdrop (texture +0x280, quad at 0x339974..) and
// the dial (texture +0x278) grown by +0x298 on every side; otherwise the dial at its own size and the cap (texture
// +0x27C, quad at 0x339964..). The dial is turned by the angle of setting +0x2A8 (degrees, a table of 8-byte entries
// at 0x6A0060, times pi/180) unless the setting is 9. When +0x28C is set the glow (texture +0x284, quad at
// 0x339954..) is drawn too. Every quad uses sprite 0x6A0048 scaled by 1 / view+0x80 and goes out with
// CallHook730FF8_4. When not zoomed, a present marker +0x260 is drawn (DrawMarker_1B6E38(marker, view)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CCCD0, DrawDialPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x1C0);
    static const struct { int reg; uint32_t at; } saves[] = {{20, 0x150}, {22, 0x130}, {21, 0x140}, {16, 0x190}, {17, 0x180}, {18, 0x170}, {19, 0x160}, {23, 0x120}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x110u)), &ctx->r[31], 8);
    static const struct { int reg; uint32_t at; } fsaves[] = {{22, 0x1B0}, {21, 0x1A8}, {20, 0x1A0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    setReg(ctx, 20, menu);
    setReg(ctx, 22, view);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u;
    const uint32_t sprite = 0x6A0048u, layer = 0x730FC8u;

    const auto submit = [&](uint32_t texAt) {
        setReg(ctx, 4, g.ld32(texAt));
        callAt(0x1B4010u); // Submit_1B4010(texture)
    };
    const auto send = [&]() {
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    };
    // SetSpriteQuad with the corners already in f12..f15
    const auto setQuad = [&](uint32_t mode) {
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[17] = ctx->f[22];
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp, 1.0f);
        g.stf(sp + 8u, 1.0f);
        setReg(ctx, 4, quad);
        setReg(ctx, 5, sprite);
        setReg(ctx, 6, mode);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, mode)
    };
    const auto cornersAt = [&](uint32_t at) {
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, 0x340000u);
        ctx->f[12] = g.ldf(at);
        ctx->f[13] = g.ldf(at + 4u);
        ctx->f[14] = g.ldf(at + 8u);
        ctx->f[15] = g.ldf(at + 0xCu);
    };
    // turns the dial by its setting's angle (none for setting 9), then sends it
    const auto turnAndSend = [&]() {
        const uint32_t setting = g.ld32(menu + 0x2A8u);
        setReg(ctx, 3, setting);
        setReg(ctx, 2, 9u);
        if (setting != 9u)
        {
            const uint32_t at = (setting << 3) + 0x6A0060u;
            setReg(ctx, 2, 0x6A0060u);
            setReg(ctx, 1, 0x3C8EFA35u);
            ctx->f[0] = fbits(0x3C8EFA35u); // pi / 180
            setReg(ctx, 3, at);
            ctx->f[13] = 0.0f;
            ctx->f[14] = 0.0f;
            setReg(ctx, 4, quad);
            setReg(ctx, 5, 1u);
            ctx->f[12] = mul_s(g.ldf(at), ctx->f[0]);
            callAt(0x1B3490u); // RotateQuad_1B3490(quad, 1)
        }
        else
            setReg(ctx, 2, 0x6A0000u);
        send();
    };

    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[21] = 1.0f;
    ctx->f[0] = g.ldf(view + 0x80u);
    setReg(ctx, 21, quad);
    setReg(ctx, 4, quad);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x100u);
    ctx->f[22] = div_s(1.0f, ctx->f[0]);
    callAt(0x3124F4u); // memset(quad, 0, 0x100)
    if (callAt(0x1B22E8u) == 0) // Global33830CHas198
    {
        setReg(ctx, 1, 0x42980000u);
        ctx->f[1] = 76.0f;
        ctx->f[0] = add_s(g.ldf(menu), 76.0f);
        g.stf(menu, ctx->f[0]);
    }
    setReg(ctx, 2, g.ld32(menu + 0x288u));
    setReg(ctx, 17, 0x730000u);
    if (g.ld32(menu + 0x288u) != 0)
    {
        ctx->f[20] = 0.0f;
        setReg(ctx, 19, layer);
        submit(menu + 0x280u);
        setReg(ctx, 18, 0x6A0000u);
        setReg(ctx, 16, sprite);
        cornersAt(0x339974u);
        setQuad(1u);
        setReg(ctx, 23, 0x730000u);
        send();
        setReg(ctx, 17, 0x6A0000u);
        submit(menu + 0x278u);
        const float grow = g.ldf(menu + 0x298u);
        ctx->f[0] = grow;
        ctx->f[1] = add_s(grow, grow);
        ctx->f[12] = sub_s(g.ldf(menu), grow);
        ctx->f[13] = sub_s(g.ldf(menu + 4u), grow);
        ctx->f[14] = add_s(g.ldf(menu + 8u), ctx->f[1]);
        ctx->f[15] = add_s(g.ldf(menu + 0xCu), ctx->f[1]);
        setQuad(0u);
        turnAndSend();
    }
    else
    {
        setReg(ctx, 16, 0x730000u);
        ctx->f[20] = 0.0f;
        setReg(ctx, 18, layer);
        submit(menu + 0x278u);
        setReg(ctx, 17, 0x6A0000u);
        setReg(ctx, 19, sprite);
        ctx->f[12] = g.ldf(menu);
        ctx->f[13] = g.ldf(menu + 4u);
        ctx->f[14] = g.ldf(menu + 8u);
        ctx->f[15] = g.ldf(menu + 0xCu);
        setQuad(0u);
        setReg(ctx, 23, 0x730000u);
        turnAndSend();
        submit(menu + 0x27Cu);
        cornersAt(0x339964u);
        setQuad(1u);
        send();
    }
    setReg(ctx, 2, g.ld32(menu + 0x28Cu));
    if (g.ld32(menu + 0x28Cu) != 0)
    {
        submit(menu + 0x284u);
        ctx->f[0] = 1.0f;
        setReg(ctx, 1, 0x3F800000u);
        setReg(ctx, 7, layer);
        cornersAt(0x339954u);
        setQuad(1u);
        send();
    }
    if (callAt(0x1B22E8u) == 0) // Global33830CHas198
    {
        setReg(ctx, 1, 0x42980000u);
        ctx->f[1] = 76.0f;
        ctx->f[0] = sub_s(g.ldf(menu), 76.0f);
        g.stf(menu, ctx->f[0]);
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 2, g.ld32(menu + 0x288u));
        if (g.ld32(menu + 0x288u) == 0)
        {
            setReg(ctx, 5, view);
            callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x110u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    retVoid(ctx); // v0 is whatever is left in it
}
