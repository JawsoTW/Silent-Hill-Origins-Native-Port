// 0x1BD470 DrawLabelPair(boxes, second, row, grey, highlight, fromTable, f12 scale): draws the two parts of a menu
// label. Each part is sent with Submit_1B4010 (first the one at boxes+0xF0, then second) and drawn into a zeroed
// 0x100-byte command block by 0x1B38A8 and sent by CallHook730FF8_4 0x1B3FE0 (4). The colour starts as the 4 bytes at
// 0x69D5C8; grey copies its alpha byte into r, g and b. For the first part only, highlight sets the colour to
// 0xCD 0xB2 0x69 (grey) or 0xA3 0x8A 0x48. The rectangle (x y w h at +0 / +0x10) comes from the row's 0x2C-byte entry
// of the table at 0x339330 when fromTable is set, else from boxes; f16 is [0x730FE0], f17 the scale, f18 f19 0, and
// the stack words +0 / +8 1.0. Returns what the last hook returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BD470, DrawLabelPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t boxes = arg(ctx, 0), second = arg(ctx, 1), row = arg(ctx, 2), grey = arg(ctx, 3);
    const uint32_t highlight = arg(ctx, 4), fromTable = arg(ctx, 5);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x1E0);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{17, 0x1B0}, {18, 0x1A0}, {23, 0x150}, {21, 0x170}, {22, 0x160},
                              {30, 0x140}, {16, 0x1C0}, {19, 0x190}, {20, 0x180}, {31, 0x130}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x1D0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0x1D0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kColour = 0x69D5C8u, kTable = 0x339330u;
    const uint32_t block = sp + 0x20u;
    const auto colour = [&](uint32_t at) { // the colour, grey: alpha into r g b
        for (uint32_t k = 0; k < 4u; ++k)
            g.st8(at + k, g.ld8(kColour + k));
        if (grey != 0)
        {
            const uint8_t a = g.ld8(at + 3u);
            g.st8(at, a);
            g.st8(at + 2u, a);
            g.st8(at + 1u, a);
        }
    };
    // one part: the rectangle at +off of the row's entry, drawn and sent
    const auto draw = [&](uint32_t off, uint32_t colourAt) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(row)) * 0x2C;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        const uint32_t rect = (fromTable != 0 ? kTable : boxes) + static_cast<uint32_t>(p);
        if (off != 0)
            setReg(ctx, 7, rect);
        ctx->f[16] = g.ldf(0x730FC8u + 0x18u);
        ctx->f[17] = scale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        ctx->f[12] = g.ldf(rect + off);
        ctx->f[13] = g.ldf(rect + off + 4u);
        ctx->f[14] = g.ldf(rect + off + 8u);
        ctx->f[15] = g.ldf(rect + off + 0xCu);
        ctx->f[0] = 1.0f;
        g.stf(sp + 8u, 1.0f);
        g.stf(sp, 1.0f);
        args({block, colourAt, 1u});
        callAt(0x1B38A8u);
        args({block, 4u});
        return callAt(0x1B3FE0u); // CallHook730FF8_4
    };

    setReg(ctx, 6, kColour);
    colour(sp + 0x10u);
    if (highlight != 0)
    {
        const uint8_t rgb[2][3] = {{0xA3, 0x8A, 0x48}, {0xCD, 0xB2, 0x69}};
        for (uint32_t k = 0; k < 3u; ++k)
            g.st8(sp + 0x10u + k, rgb[grey != 0][k]);
    }
    args({g.ld32(boxes + 0xF0u)});
    callAt(0x1B4010u); // Submit_1B4010
    args({block, 0u, 0x100u});
    callAt(0x3124F4u); // memset
    if (fromTable != 0)
        setReg(ctx, 7, 0x730000u); // a3 before the rectangle
    draw(0u, sp + 0x10u);
    setReg(ctx, 5, kColour);
    colour(sp + 0x120u);
    args({second});
    callAt(0x1B4010u);
    return finish(draw(0x10u, sp + 0x120u));
}
