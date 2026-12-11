// 0x1BF938 DrawSpriteMenu(menu, args): draws a sprite menu. After ForEach_1AF040, with args and +0x30C set: scale
// = 1 / args+0x80, the device's state 0x14 is read ([0x730FEC]) and set to 1 ([0x730FE8]). A map menu (+0x274) draws
// the map (DrawMapView_195C18 at -x / z', -y / z', z' and z' / aspect, with z' = +8 / 1920 and the aspect 0.857 or,
// when [0x33830C]+0x198 is set, 0.643), its items (DrawItems_1C1838), the tagged item (Call1C07C0WithTag 0x1C1988:
// tag 0 when +0x268 is +0x260, tag 1 when +0x26C is and +0x270 is set) and, with +0x2A3, the link arrows
// (DrawLinkArrows_1BFBA0). Otherwise the device gets (1, 0), the quad +0x150 is set to 512x448 at scale
// (SetSpriteQuad_1B38A8 with 0x69DD48, CallHook730FF8_4) and the text +0x27C is drawn (ApplyWithTag 0x2173B0 on
// GetCurrent702D34(0) with the 16 bytes at 0x69DBF0, 0x69DD40, 1, 10.0). Last state 0x14 is put back.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1BF938, DrawSpriteMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const int saves[5][2] = {{16, 0x70}, {17, 0x60}, {18, 0x50}, {19, 0x40}, {31, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x88u), ctx->f[21]);
    g.stf(frame.at(0x80u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[21] = g.ldf(frame.at(0x88u));
        ctx->f[20] = g.ldf(frame.at(0x80u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    setReg(ctx, 16, args);
    setReg(ctx, 17, menu);

    callAt(0x1AF040u); // ForEach_1AF040 (menu, args)
    if (args == 0)
        return finish();
    setReg(ctx, 2, 0x730000u);
    if (g.ld32(menu + 0x30Cu) == 0)
        return finish();
    const uint32_t state = frame.at(0x20u);
    setReg(ctx, 18, 0x730FD8u);
    setReg(ctx, 19, 0x730000u);
    ctx->f[0] = g.ldf(args + 0x80u);
    ctx->f[21] = 1.0f;
    ctx->f[20] = div_s(1.0f, ctx->f[0]);
    setReg(ctx, 2, g.ld32(0x730FECu));
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 5, state);
    callAt(g.ld32(0x730FECu)); // read state 0x14
    setReg(ctx, 2, g.ld32(0x730FE8u));
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 5, 1u);
    callAt(g.ld32(0x730FE8u)); // state 0x14 = 1

    setReg(ctx, 3, g.ld32(menu + 0x274u));
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(menu + 0x274u) != 0)
    {
        const uint32_t view = g.ld32(0x33830Cu);
        setReg(ctx, 3, view);
        setReg(ctx, 4, g.ld32(view + 0x198u));
        float aspect;
        uint32_t bits = g.ld32(view + 0x198u) != 0 ? 0x3F24924Au : 0x3F5B6DB7u;
        std::memcpy(&aspect, &bits, 4);
        ctx->f[2] = aspect;
        ctx->f[1] = 1920.0f;
        const float z = div_s(g.ldf(menu + 8u), 1920.0f);
        const float negX = -g.ldf(menu), negY = -g.ldf(menu + 4u);
        ctx->f[0] = negY;
        ctx->f[14] = z;
        ctx->f[12] = div_s(negX, z);
        ctx->f[13] = div_s(negY, z);
        ctx->f[15] = div_s(z, aspect);
        callAt(0x195C18u); // DrawMapView_195C18
        setReg(ctx, 4, menu);
        setReg(ctx, 5, args);
        ctx->f[12] = ctx->f[20];
        callAt(0x1C1838u); // DrawItems_1C1838
        const uint32_t current = g.ld32(menu + 0x260u);
        setReg(ctx, 3, current);
        setReg(ctx, 2, g.ld32(menu + 0x268u));
        const auto tagged = [&](uint32_t tag) {
            setReg(ctx, 5, args);
            setReg(ctx, 4, menu);
            ctx->f[12] = ctx->f[20];
            setReg(ctx, 6, tag);
            callAt(0x1C1988u); // Call1C07C0WithTag
        };
        if (g.ld32(menu + 0x268u) == current)
            tagged(0u);
        else if (setReg(ctx, 2, g.ld32(menu + 0x26Cu)), g.ld32(menu + 0x26Cu) == current)
        {
            setReg(ctx, 2, g.ld32(menu + 0x270u));
            setReg(ctx, 5, args);
            if (g.ld32(menu + 0x270u) != 0)
                tagged(1u);
        }
        setReg(ctx, 2, g.ld8(menu + 0x2A3u));
        setReg(ctx, 4, menu);
        if (g.ld8(menu + 0x2A3u) != 0)
        {
            ctx->f[12] = ctx->f[20];
            callAt(0x1BFBA0u); // DrawLinkArrows_1BFBA0
        }
    }
    else
    {
        const uint32_t quad = menu + 0x150u;
        setReg(ctx, 2, g.ld32(0x730FE8u));
        setReg(ctx, 5, 0u);
        setReg(ctx, 4, 1u);
        setReg(ctx, 16, quad);
        callAt(g.ld32(0x730FE8u)); // (1, 0)
        ctx->f[12] = 0.0f;
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[14] = 512.0f;
        ctx->f[18] = 0.0f;
        ctx->f[15] = 448.0f;
        ctx->f[19] = 0.0f;
        ctx->f[13] = 0.0f;
        ctx->f[17] = ctx->f[20];
        g.stf(frame.at(8u), 1.0f);
        g.stf(frame.at(0u), 1.0f);
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 0x69DD48u);
        setReg(ctx, 6, 0u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4
        const uint32_t local = frame.at(0x10u);
        setReg(ctx, 16, local);
        const uint64_t w0 = g.ldu64(0x69DBF0u), w1 = g.ldu64(0x69DBF8u);
        setReg64(ctx, 3, w0);
        setReg64(ctx, 5, w1);
        setReg(ctx, 7, 0x69DBF0u);
        g.stu64(local, w0);
        g.stu64(local + 8u, w1);
        setReg(ctx, 4, 0u);
        const uint32_t target = callAt(0x216EA0u); // GetCurrent702D34
        setReg(ctx, 5, g.ld32(menu + 0x27Cu));
        ctx->f[12] = 10.0f;
        setReg(ctx, 4, target);
        setReg(ctx, 6, local);
        setReg(ctx, 7, 0x69DD40u);
        setReg(ctx, 8, 1u);
        callAt(0x2173B0u); // ApplyWithTag
    }
    setReg(ctx, 3, 0x730FD8u);
    setReg(ctx, 5, g.ld32(state));
    setReg(ctx, 2, g.ld32(0x730FE8u));
    setReg(ctx, 4, 0x14u);
    callAt(g.ld32(0x730FE8u)); // state 0x14 back
    finish();
}
