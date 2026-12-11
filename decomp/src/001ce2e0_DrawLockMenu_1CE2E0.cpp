// 0x1CE2E0 DrawLockMenu_1CE2E0(menu, view): draws a lock of five dials and four buttons (sprite 0x6A0490, scale
// 1 / view+0x80). Each dial i not in state 5 (+0x26C[i]) draws its frame (texture +0x2B4[i], quad 0x6A04E8 + 0x30 *
// i) and its face (texture +0x29C, quad at +0x20 of the same entry with height +0x2C, sprite +0x2E8 + 4 * state).
// Each button (0x14-byte entries at 0x6A0498) under the marker +0x260 (its damped rectangle, Call1B70F0IfSet) is
// lit (texture +0x2D8[i]) at its own place. With +0x268 the menu's own quad is drawn with texture +0x2FC; with
// +0x280 the picked face (sprite +0x2E8 + 4 * +0x284, texture +0x294) is drawn 25 x 25 on the marker. Last the
// marker is drawn (DrawMarker_1B6E38).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CE2E0, DrawLockMenu_1CE2E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x300);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x2A0}, {18, 0x290}, {20, 0x270}, {21, 0x260}, {22, 0x250}, {23, 0x240}, {30, 0x230}, {16, 0x2B0}, {19, 0x280}};
    static const struct { int reg; uint32_t at; } fsaves[] = {{24, 0x2E0}, {21, 0x2C8}, {20, 0x2C0}, {26, 0x2F0}, {25, 0x2E8}, {23, 0x2D8}, {22, 0x2D0}};
    const uint64_t menuReg = reg64(ctx, 4);
    const uint32_t menu = arg(ctx, 0);
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    std::memcpy(mem(rdram, frame.at(0x220u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t sprite = 0x6A0490u, dials = 0x6A04E8u, buttons = 0x6A0498u;
    const uint32_t quad = sp + 0x10u;
    setReg64(ctx, 17, menuReg);
    setReg(ctx, 20, 0u);
    setReg(ctx, 30, 0x6A0000u);
    g.st32(sp + 0x210u, arg(ctx, 1));
    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    ctx->f[21] = 0.0f;
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[0] = 1.0f;
    g.st32(sp + 0x214u, sp + 0x14u);
    setReg(ctx, 22, quad);
    setReg(ctx, 21, quad);
    g.st32(sp + 0x218u, sp + 0x18u);
    ctx->f[20] = 1.0f;
    g.st32(sp + 0x21Cu, sp + 0x1Cu);
    const uint32_t view = g.ld32(sp + 0x210u);
    ctx->f[1] = g.ldf(view + 0x80u);
    const float scale = div_s(1.0f, ctx->f[1]);
    ctx->f[24] = scale;
    setReg(ctx, 18, dials);
    setReg(ctx, 23, 0x730FC8u);

    // SetSpriteQuad_1B38A8(at, sprite, mode) for the rectangle (x, y, w, h) with the usual scale, then the hook
    const auto drawQuad = [&](uint32_t at, uint32_t spriteAt, uint32_t mode, float x, float y, float w, float h) {
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = scale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(sp, 1.0f);
        g.stf(sp + 8u, 1.0f);
        ctx->f[12] = x, ctx->f[13] = y, ctx->f[14] = w, ctx->f[15] = h;
        setReg(ctx, 4, at);
        setReg(ctx, 5, spriteAt);
        setReg(ctx, 6, mode);
        callAt(0x1B38A8u);
        setReg(ctx, 4, at);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(at, 4)
    };
    const auto clear = [&](uint32_t at, uint32_t size) {
        setReg(ctx, 4, at);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, size);
        callAt(0x3124F4u); // memset(at, 0, size)
    };

    for (uint32_t i = 0; i < 5; ++i)
    {
        setReg(ctx, 20, i);
        setReg(ctx, 2, menu + 0x26Cu);
        const uint32_t stateAt = menu + 0x26Cu + 4u * i;
        setReg(ctx, 4, 4u * i);
        setReg(ctx, 19, stateAt);
        setReg(ctx, 3, 5u);
        setReg(ctx, 2, g.ld32(stateAt));
        if (g.ld32(stateAt) == 5u)
        {
            setReg(ctx, 2, menu + 4u * i);
            continue;
        }
        setReg(ctx, 4, g.ld32(menu + 4u * i + 0x2B4u));
        callAt(0x1B4010u); // Submit_1B4010(frame texture)
        clear(quad, 0x100u);
        const uint32_t off = mult(i, 0x30u);
        setReg(ctx, 16, off);
        const uint32_t entry = dials + off;
        setReg(ctx, 2, entry);
        setReg(ctx, 3, entry);
        setReg(ctx, 7, entry);
        setReg(ctx, 8, entry);
        drawQuad(quad, sprite, 1u, g.ldf(entry), g.ldf(entry + 4u), g.ldf(entry + 8u), g.ldf(entry + 0xCu));
        setReg(ctx, 4, g.ld32(menu + 0x29Cu));
        callAt(0x1B4010u); // Submit_1B4010(face texture)
        const uint32_t faceSprite = menu + (g.ld32(stateAt) << 2) + 0x2E8u;
        setReg(ctx, 2, entry);
        setReg(ctx, 3, entry);
        setReg(ctx, 16, entry);
        drawQuad(quad, faceSprite, 1u, g.ldf(entry + 0x20u), g.ldf(entry + 0x24u), g.ldf(entry + 0x28u), g.ldf(entry + 0x2Cu));
    }
    setReg(ctx, 20, 5u);
    setReg(ctx, 2, menu + 0x26Cu);

    setReg(ctx, 2, 0x6A0000u);
    ctx->f[26] = 0.0f;
    setReg(ctx, 30, buttons);
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[25] = 1.0f;
    setReg(ctx, 19, quad);
    const uint32_t lit = sp + 0x110u;
    setReg(ctx, 18, lit);
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t entry = buttons + 0x14u * i;
        setReg(ctx, 20, i);
        setReg(ctx, 23, entry + 0xCu);
        setReg(ctx, 16, entry);
        setReg(ctx, 21, 0x14u * i);
        clear(quad, 0x10u);
        setReg(ctx, 2, entry);
        const float x = g.ldf(entry), y = g.ldf(entry + 4u), h = g.ldf(entry + 0xCu), w = g.ldf(entry + 8u);
        ctx->f[23] = x, ctx->f[21] = y, ctx->f[22] = h, ctx->f[20] = w;
        setReg(ctx, 4, quad);
        setReg(ctx, 5, g.ld32(sp + 0x214u));
        setReg(ctx, 7, g.ld32(sp + 0x21Cu));
        setReg(ctx, 6, g.ld32(sp + 0x218u));
        g.stf(sp + 0x10u, x);
        g.stf(sp + 0x14u, y);
        g.stf(sp + 0x18u, w);
        g.stf(sp + 0x1Cu, h);
        callAt(0x1B3680u); // DampFloats4_1B22E8(&x, &y, &w, &h)
        setReg(ctx, 4, g.ld32(menu + 0x260u));
        setReg(ctx, 5, quad);
        const uint64_t under = callAt(0x1B70C8u); // Call1B70F0IfSet(marker, rect)
        setReg(ctx, 2, i << 2);
        if (under != 0)
        {
            setReg(ctx, 2, menu + (i << 2));
            setReg(ctx, 4, g.ld32(menu + (i << 2) + 0x2D8u));
            callAt(0x1B4010u); // Submit_1B4010(lit texture)
            clear(lit, 0x100u);
            setReg(ctx, 2, 0x6A0000u);
            drawQuad(lit, sprite, 1u, ctx->f[23], ctx->f[21], ctx->f[20], ctx->f[22]);
        }
    }
    setReg(ctx, 20, 4u);
    setReg(ctx, 23, buttons + 0x50u + 0xCu);
    setReg(ctx, 16, buttons + 0x50u);
    setReg(ctx, 21, 0x50u);

    setReg(ctx, 2, g.ld32(menu + 0x268u));
    if (g.ld32(menu + 0x268u) != 0)
    {
        setReg(ctx, 4, g.ld32(menu + 0x2FCu));
        callAt(0x1B4010u); // Submit_1B4010(menu texture)
        clear(quad, 0x100u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 1.0f;
        setReg(ctx, 2, 0x730000u);
        drawQuad(quad, sprite, 1u, g.ldf(menu), g.ldf(menu + 4u), g.ldf(menu + 8u), g.ldf(menu + 0xCu));
    }
    setReg(ctx, 2, g.ld32(menu + 0x280u));
    if (g.ld32(menu + 0x280u) != 0)
    {
        setReg(ctx, 4, g.ld32(menu + 0x294u));
        callAt(0x1B4010u); // Submit_1B4010(picked texture)
        const uint32_t marker = g.ld32(menu + 0x260u);
        setReg(ctx, 16, marker);
        clear(quad, 0x100u);
        setReg(ctx, 2, 0x730000u);
        setReg(ctx, 1, 0x41C80000u);
        ctx->f[1] = 12.5f;
        ctx->f[0] = 1.0f;
        const float y = sub_s(g.ldf(marker + 4u), 12.5f);
        const float x = sub_s(g.ldf(marker), 12.5f);
        drawQuad(quad, menu + (g.ld32(menu + 0x284u) << 2) + 0x2E8u, 0u, x, y, 25.0f, 25.0f);
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, g.ld32(sp + 0x210u));
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x220u)), 8);
    retVoid(ctx);
}
