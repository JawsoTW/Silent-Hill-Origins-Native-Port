// 0x195C18 DrawMapView(x f12, y f13, zoomX f14, zoomY f15): draws the map ('CMI1' at 0x6CBF80, width +4 and height
// +8 in pixels) around (x, y). With a 0x1FC0-byte quad buffer on the stack ([0x338BB8] / [0x338BBC], free count
// [0x338BB4]) and the map textures made once (InitTextures_196780 when [0x338B98] is 0), it keeps the view in
// [0x338BA4] / [0x338BA8] / [0x338BAC] (zoomX * 16) / [0x338BB0] (zoomY * 16), sets the render states through the
// hook at [0x730FE8] and sends a background packet (PacketBegin / PacketAddQword / FlushPacket_1E7280): two
// sprites with the texture [0x338BA0] scrolled by the view (UVs from FixunsSfDi of a stack table, the screen rect
// from the word at 0x6B34D8), the second faded by the zoom. Then the 32-pixel tiles (0x6D6060) and the 16-pixel
// tiles (0x6CE060, faded when zoomX * 16 < 5.6) in view go through AddSprite_1958D0 with the textures [0x338B98] /
// [0x338B9C] and are flushed (FlushQuadBuffer_1957F8). A tile word of -1 is empty, else it holds two 9-bit
// texture cells. Leaves the registers and lo / hi as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x195C18, DrawMapView, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float x = ctx->f[12], y = ctx->f[13], zoomX = ctx->f[14], zoomY = ctx->f[15];
    const Frame frame(ctx, 0x20D0);
    const uint32_t sp = frame.at(0);
    const auto saveArea = [&](int r) { return frame.at(r == 31 ? 0x2010u : r == 30 ? 0x2020u : 0x20A0u - static_cast<uint32_t>(r - 16) * 0x10u); };
    for (int r : {16, 17, 18, 19, 20, 21, 22, 23, 30})
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);
    for (int k = 20; k <= 23; ++k)
        g.stf(frame.at(0x20B0u + static_cast<uint32_t>(k - 20) * 8u), ctx->f[k]);
    const auto finish = [&]() {
        for (int r : {16, 17, 18, 19, 20, 21, 22, 23, 30})
            std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
        for (int k = 20; k <= 23; ++k)
            ctx->f[k] = g.ldf(frame.at(0x20B0u + static_cast<uint32_t>(k - 20) * 8u));
        retVoid(ctx);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    const auto s32 = [](int32_t v) { return sext(static_cast<uint32_t>(v)); };
    const auto lt = [](int32_t a, int32_t b) { return a < b; };
    constexpr uint32_t kFree = 0x338BB4u, kBuffer = 0x338BB8u, kCursor = 0x338BBCu, kMap = 0x6CBF80u;
    constexpr uint32_t kViewX = 0x338BA4u, kViewY = 0x338BA8u, kScaleX = 0x338BACu, kScaleY = 0x338BB0u;
    constexpr uint32_t kHook = 0x730FE8u, kAdd = 0x1E7438u, kFixuns = 0x1F69B0u, kSprite = 0x1958D0u;
    reload();

    g.st32(kFree, 0u);
    g.st32(kBuffer, sp);
    g.st32(kCursor, sp);
    a0 = sext(sp);
    a1 = 0;
    a2 = 0x1FC0u;
    callAt(0x3124F4u); // memset
    if (g.ld32(kMap) != 0x31494D43u) // 'CMI1'
    {
        setReg(ctx, 2, 0x31494D43u);
        return finish();
    }
    if (g.ld32(0x338B98u) == 0)
        callAt(0x196780u); // InitTextures_196780
    if (g.ld32(0x338B98u) == 0)
    {
        setReg(ctx, 2, 0u);
        return finish();
    }

    // PS2RECOMP-QUIRK: mul.s / div.s / add.s / sub.s / cvt.w.s / cvt.s.w / c.lt.s with host float rules
    g.stf(kViewX, x);
    g.stf(kViewY, y);
    g.stf(kScaleY, mul_s(zoomY, 16.0f));
    g.stf(kScaleX, mul_s(zoomX, 16.0f));
    callAt(0x1D8340u); // ResetPad_1D8340
    g.st32(sp + 0x1FF0u, 0u);
    const auto state = [&](uint32_t which, uint64_t value) {
        a0 = which;
        a1 = value;
        callAt(g.ld32(kHook));
    };
    state(14u, 0u);
    state(6u, 0u);
    state(8u, 0u);
    state(12u, 1u);
    state(20u, 2u);
    state(21u, 1u);
    a2 = sext(g.ld32(kBuffer));
    t3 = 0x340000u;
    g.st32(kCursor, static_cast<uint32_t>(a2));
    g.st32(kFree, 0xFEu);
    state(2u, 1u);
    state(9u, 2u);
    state(1u, sext(g.ld32(0x338BA0u)));

    // the background: texture offsets of the view (kept within 2048) and the screen rect
    const uint64_t rect = g.ldu64(0x6B34D8u);
    const float y12 = mul_s(y, 12.0f), x12 = mul_s(x, 12.0f), y4 = mul_s(y, 4.0f), x4 = mul_s(x, 4.0f);
    const int32_t iy12 = cvtws(y12), ix12 = cvtws(x12), iy4 = cvtws(y4), ix4 = cvtws(x4);
    const auto floor2048 = [](int32_t v) { return ((v > -1 ? v : v + 0x7FF) >> 11) << 11; };
    const int32_t left = static_cast<int32_t>(static_cast<uint32_t>(rect) & 0x7FFFu);
    const int32_t top = static_cast<int32_t>(static_cast<uint32_t>(rect >> 32) & 0x7FFFu);
    const float stepY = div_s(448.0f, zoomY), stepX = div_s(512.0f, zoomX);
    const float u0 = sub_s(x12, cvtsw(floor2048(ix12))); // 0x1FC0
    const float v0 = add_s(sub_s(y12, cvtsw(floor2048(iy12))), 2048.0f); // 0x1FC4
    const float u1 = sub_s(x4, cvtsw(floor2048(ix4))); // 0x1FD8
    const float v1 = add_s(sub_s(y4, cvtsw(floor2048(iy4))), 2048.0f); // 0x1FDC
    a0 = 1;
    a1 = s32(floor2048(ix4));
    a2 = ix4 > -1 ? 1 : 0;
    a3 = s32(floor2048(ix12));
    t0 = ix12 > -1 ? 1 : 0;
    t1 = s32(ix4);
    t2 = s32(ix12);
    g.st64(sp + 0x1FF8u, sext(static_cast<uint32_t>(left + 0x2000)));
    g.stf(kViewX, sub_s(g.ldf(kViewX), div_s(cvtsw(left), g.ldf(kScaleX))));
    g.stf(kViewY, sub_s(g.ldf(kViewY), div_s(cvtsw(top), g.ldf(kScaleY))));
    g.stf(sp + 0x1FC0u, u0);
    g.stf(sp + 0x1FD8u, u1);
    g.stf(sp + 0x1FDCu, v1);
    g.stf(sp + 0x1FC4u, v0);
    g.stf(sp + 0x1FE8u, add_s(v1, mul_s(stepY, 4.0f)));
    g.stf(sp + 0x1FD0u, add_s(v0, mul_s(stepY, 12.0f)));
    g.stf(sp + 0x1FE4u, add_s(u1, mul_s(stepX, 4.0f)));
    g.stf(sp + 0x1FCCu, add_s(u0, mul_s(stepX, 12.0f)));
    ctx->f[12] = g.ldf(kScaleX);
    ctx->f[13] = mul_s(stepX, 12.0f);
    ctx->f[14] = mul_s(stepX, 4.0f);
    ctx->f[15] = g.ldf(kScaleY);
    ctx->f[16] = 12.0f;
    callAt(0x1E73E8u); // PacketBegin
    const auto add = [&](uint64_t reg, uint64_t value) {
        a0 = reg;
        a1 = value;
        callAt(kAdd); // PacketAddQword
    };
    add(0x42u, 0x44u);
    add(0x47u, 0x30002u);
    add(8u, 0u);
    add(0x14u, 0x241u);
    add(0u, 0x156u);
    add(1u, 0x80808080u);
    int32_t fade = cvtws(mul_s(div_s(sub_s(zoomX, 0.25f), 0.75f), 255.0f));
    if (!(-1 < fade))
        fade = 0;
    if (!(fade < 0x100))
        fade = 0xFF;
    const uint64_t xy0 = static_cast<uint64_t>(left) | static_cast<uint64_t>(static_cast<int64_t>(top)) << 16;
    const uint64_t xy1 = g.ldu64(sp + 0x1FF8u) | static_cast<uint64_t>(static_cast<int64_t>(top + 0x1C00)) << 16;
    uint32_t uvAt = sp + 0x1FC0u;
    const auto uv = [&](uint32_t at) {
        ctx->f[12] = g.ldf(at);
        const uint64_t u = callAt(kFixuns); // FixunsSfDi
        ctx->f[12] = g.ldf(at + 4u);
        const uint64_t v = callAt(kFixuns);
        add(3u, u | v << 16);
    };
    for (int32_t k = 0; k < 2; ++k, uvAt += 0x18u)
    {
        const int32_t alpha = (k != 0 ? 0xFF - fade : 0xFF) >> 1;
        add(1u, static_cast<uint64_t>(s32(alpha)) << 24 | 0x808080u);
        uv(uvAt);
        add(5u, xy0);
        uv(uvAt + 0xCu);
        add(5u, xy1 | g.ldu64(sp + 0x1FF8u));
    }
    add(1u, 0x80808080u);
    a0 = 0;
    callAt(0x1E7280u); // FlushPacket_1E7280
    state(9u, 1u);
    t3 = 0x340000u;
    state(1u, sext(g.ld32(0x338B98u)));

    // the tiles in view: rows first..last, columns from..to, clamped to the map
    const auto tiles = [&](int32_t shift, float size, uint32_t table, bool faded) {
        const int32_t mask = (1 << shift) - 1;
        const int32_t iy = cvtws(y), ix = cvtws(x);
        const float scale = shift == 5 ? 0.03125f : 0.0625f;
        const int32_t rows = cvtws(mul_s(div_s(448.0f, zoomY), scale));
        const int32_t cols = cvtws(mul_s(div_s(512.0f, zoomX), scale));
        int32_t first = (iy > -1 ? iy : iy + mask) >> shift;
        int32_t from = (ix > -1 ? ix : ix + mask) >> shift;
        const int32_t mapRows = static_cast<int32_t>(g.ld32(kMap + 8u)) >> shift;
        const int32_t stride = static_cast<int32_t>(g.ld32(kMap + 4u)) >> shift;
        const int32_t extra = shift == 5 ? 1 : 0; // the 32-pixel pass takes one more row and column
        int32_t last = first + rows + extra, to = from + cols + extra;
        if (shift == 5)
        {
            a0 = s32(first + rows);
            a1 = s32(stride);
            a3 = s32(stride - 1);
            t0 = first > -1 ? 1 : 0;
            t1 = s32(mapRows - 1);
            a2 = from > -1 ? 1 : 0;
        }
        else
        {
            a0 = s32(mapRows - 1);
            a1 = s32(iy > -1 ? iy : iy + mask);
            a2 = lt(last, mapRows) ? 1 : 0;
            a3 = from > -1 ? 1 : 0;
            t0 = s32(stride);
            t1 = sext(kMap);
        }
        const int32_t row0 = first > -1 ? first : 0;
        t2 = s32(shift == 5 ? row0 : first);
        t3 = s32(cols);
        if (!lt(last, mapRows))
            last = mapRows - 1;
        if (!lt(to, stride))
            to = stride - 1;
        if (!(from > -1))
            from = 0;
        first = row0;
        if (lt(last, first))
            return;
        const bool noColumns = lt(to, from);
        if (shift == 5)
            g.st32(sp + 0x2000u, noColumns ? 1u : 0u);
        for (int32_t row = first;;)
        {
            const int64_t p = static_cast<int64_t>(row) * stride;
            ctx->lo = sext(static_cast<uint32_t>(p));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
            const int32_t next = row + 1;
            uint32_t at = static_cast<uint32_t>(p) + static_cast<uint32_t>(from);
            at = (at << 2) + table;
            a0 = table;
            if (shift == 5)
                a1 = noColumns ? 1 : 0;
            if (!noColumns)
                for (int32_t col = from; !lt(to, col); ++col, at += 4u)
                {
                    const uint32_t cell = g.ld32(at);
                    a2 = sext(cell);
                    a3 = cell >> 9;
                    if (cell == 0xFFFFFFFFu)
                        continue;
                    ctx->f[12] = size;
                    if (faded)
                        t0 = sext(g.ld32(sp + 0x1FF0u));
                    a2 = cell & 0x1FFu;
                    a3 = (cell >> 9) & 0x1FFu;
                    a0 = s32(col);
                    a1 = s32(row);
                    if (!faded)
                        t0 = 0;
                    callAt(kSprite); // AddSprite_1958D0
                }
            row = next;
            if (lt(last, row))
            {
                const int64_t q = static_cast<int64_t>(row) * stride; // the delay slot's mult
                ctx->lo = sext(static_cast<uint32_t>(q));
                ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(q) >> 32));
                break;
            }
        }
    };
    tiles(5, 32.0f, 0x6D6060u, false);
    callAt(0x1957F8u); // FlushQuadBuffer_1957F8
    if (lt_s(g.ldf(kScaleX), fbits(0x40B33333u))) // 5.6
        g.st32(sp + 0x1FF0u, 1u);
    t3 = 0x340000u;
    state(1u, sext(g.ld32(0x338B9Cu)));
    tiles(4, 16.0f, 0x6CE060u, true);
    callAt(0x1957F8u);
    finish();
}
