// 0x1CB918 DrawPourMenu(menu, view): draws the pouring puzzle (see ScrollPourMenu 0x1CBCA0). After ForEach_1AF040,
// while a spot is held (+0x28C) the held spot (+0x288) of the five at 0x69FDF0 (0x24 bytes each) is highlighted
// with texture +0x2B8. Then each of the five jugs is drawn with texture +0x2BC: its quad (48 x 6) is placed at the
// spot's x (+0x1C) - 3, moved 114 to the right unless Global33830CHas198 is set, and the y from 0x69FE10, damped
// (DampPair_1B22E8), then turned by its two angles (+0x2D8 and +0x368, 0x1C bytes apart per jug; degrees, times
// pi/180) around 46 below its top (RotateQuad_1B3490). Unless the puzzle is solved (+0x294) the pour mark is drawn
// with texture +0x2C0 at (587, 46). Every quad uses sprite 0x69FDE8, is scaled by 1 / view+0x80 and is sent with
// CallHook730FF8_4; last a present marker +0x260 is drawn (DrawMarker_1B6E38(marker, view)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CB918, DrawPourMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x200);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x1B0}, {22, 0x170}, {20, 0x190}, {21, 0x180}, {23, 0x160}, {16, 0x1D0}, {17, 0x1C0}, {19, 0x1A0}, {30, 0x150}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x140u)), &ctx->r[31], 8);
    static const struct { int reg; uint32_t at; } fsaves[] = {{22, 0x1F0}, {23, 0x1F8}, {21, 0x1E8}, {20, 0x1E0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    setReg(ctx, 18, menu);
    setReg(ctx, 22, view);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t sp = frame.at(0u), quad = sp + 0x10u, place = sp + 0x110u;
    const uint32_t sprite = 0x69FDE8u, spots = 0x69FDF0u, layer = 0x730FC8u;
    const auto memset0 = [&](uint32_t at, uint32_t n) {
        setReg(ctx, 4, at);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, n);
        callAt(0x3124F4u); // memset(at, 0, n)
    };
    const auto submit = [&](uint32_t texAt) {
        setReg(ctx, 4, g.ld32(texAt));
        callAt(0x1B4010u); // Submit_1B4010(texture)
    };
    const auto send = [&]() {
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4(quad, 4)
    };

    setReg(ctx, 23, 0x6A0000u);
    callAt(0x1AF040u); // ForEach_1AF040(menu, view)
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[1] = 1.0f;
    setReg(ctx, 20, quad);
    ctx->f[0] = g.ldf(view + 0x80u);
    const float scale = div_s(1.0f, ctx->f[0]);
    ctx->f[22] = scale;
    setReg(ctx, 21, place);
    setReg(ctx, 2, g.ld32(menu + 0x28Cu));
    if (g.ld32(menu + 0x28Cu) != 0)
    {
        ctx->f[21] = 0.0f;
        setReg(ctx, 19, quad);
        setReg(ctx, 30, layer);
        ctx->f[20] = 1.0f;
        for (uint32_t i = 0; i < 5; ++i)
        {
            const uint32_t spot = spots + 0x24u * i;
            setReg(ctx, 17, i);
            setReg(ctx, 16, spot);
            setReg(ctx, 2, g.ld32(menu + 0x288u));
            if (i == g.ld32(menu + 0x288u))
            {
                submit(menu + 0x2B8u);
                memset0(quad, 0x100u);
                ctx->f[16] = g.ldf(layer + 0x18u);
                ctx->f[12] = g.ldf(spot);
                ctx->f[13] = g.ldf(spot + 4u);
                ctx->f[14] = g.ldf(spot + 8u);
                ctx->f[15] = g.ldf(spot + 0xCu);
                ctx->f[17] = scale;
                ctx->f[18] = 0.0f;
                ctx->f[19] = 0.0f;
                g.stf(sp, 1.0f);
                g.stf(sp + 8u, 1.0f);
                setReg(ctx, 4, quad);
                setReg(ctx, 5, sprite);
                setReg(ctx, 6, 1u);
                callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
                send();
            }
            setReg(ctx, 2, i + 1 < 5 ? 1u : 0u);
        }
    }

    setReg(ctx, 2, 0x6A0000u);
    ctx->f[21] = 0.0f;
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[23] = 1.0f;
    setReg(ctx, 17, spots);
    setReg(ctx, 30, menu + 0x2D8u);
    setReg(ctx, 19, menu + 0x368u);
    for (uint32_t j = 0; j < 5; ++j)
    {
        setReg(ctx, 16, j);
        submit(menu + 0x2BCu);
        memset0(quad, 0x100u);
        memset0(place, 8u);
        const uint32_t off = mult(j, 0x24u);
        setReg(ctx, 1, 0x40400000u);
        ctx->f[2] = 3.0f;
        setReg(ctx, 4, 0x69FE10u);
        setReg(ctx, 2, spots + off);
        setReg(ctx, 3, off + 0x69FE10u);
        ctx->f[0] = g.ldf(spots + off + 0x1Cu);
        ctx->f[1] = g.ldf(off + 0x69FE10u);
        float x = sub_s(ctx->f[0], 3.0f);
        ctx->f[20] = x;
        g.stf(place + 4u, ctx->f[1]);
        g.stf(place, x);
        const uint32_t has198 = callAt(0x1B22E8u); // Global33830CHas198
        if (has198 != 0)
            ctx->f[0] = add_s(ctx->f[20], ctx->f[21]);
        else
        {
            setReg(ctx, 1, 0x42E40000u);
            ctx->f[0] = add_s(ctx->f[20], 114.0f);
        }
        g.stf(place, ctx->f[0]);
        const uint64_t xy = g.ldu64(place);
        setReg64(ctx, 5, xy);
        g.stu64(sp + 0x130u, xy);
        setReg(ctx, 1, 0x42380000u);
        ctx->f[20] = 46.0f;
        const uint64_t lo = g.ld32(sp + 0x130u), hi = g.ld32(sp + 0x134u);
        setReg64(ctx, 2, lo);
        setReg64(ctx, 4, hi << 32 | lo);
        callAt(0x1B37C0u); // DampPair_1B22E8(x, y)
        const uint64_t pair = reg64(ctx, 2);
        setReg(ctx, 1, 0x42400000u);
        ctx->f[15] = 48.0f;
        setReg64(ctx, 3, pair & 0xFFFFFFFFu);
        setReg64(ctx, 2, pair >> 32);
        g.st32(sp + 0x120u, static_cast<uint32_t>(pair));
        setReg(ctx, 4, quad);
        g.st32(sp + 0x124u, static_cast<uint32_t>(pair >> 32));
        ctx->f[17] = scale;
        g.stu64(place, g.ldu64(sp + 0x120u));
        ctx->f[18] = 0.0f;
        setReg(ctx, 1, 0x40C00000u);
        ctx->f[14] = 6.0f;
        ctx->f[12] = g.ldf(place);
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[19] = 0.0f;
        ctx->f[13] = g.ldf(place + 4u);
        setReg(ctx, 6, 0u);
        g.stf(sp, 1.0f);
        setReg(ctx, 5, sprite);
        g.stf(sp + 8u, 1.0f);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 0)
        const uint32_t row = mult(j, 0x1Cu);
        setReg(ctx, 1, 0x3C8EFA35u);
        ctx->f[1] = fbits(0x3C8EFA35u); // pi / 180
        ctx->f[14] = add_s(g.ldf(quad + 4u), 46.0f);
        setReg(ctx, 4, quad);
        ctx->f[13] = 0.0f;
        setReg(ctx, 5, 1u);
        setReg(ctx, 16, j + 1);
        setReg(ctx, 3, menu + 0x368u + row);
        setReg(ctx, 2, menu + 0x2D8u + row);
        ctx->f[0] = g.ldf(menu + 0x368u + row);
        ctx->f[12] = mul_s(add_s(g.ldf(menu + 0x2D8u + row), ctx->f[0]), ctx->f[1]);
        callAt(0x1B3490u); // RotateQuad_1B3490(quad, 1)
        send();
        setReg(ctx, 2, j + 1 < 5 ? 1u : 0u);
    }

    setReg(ctx, 2, g.ld32(menu + 0x294u));
    if (g.ld32(menu + 0x294u) == 0)
    {
        submit(menu + 0x2C0u);
        setReg(ctx, 6, 0x100u);
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 0u);
        callAt(0x3124F4u); // memset(quad, 0, 0x100)
        setReg(ctx, 6, 0x730000u);
        ctx->f[0] = 1.0f;
        setReg(ctx, 2, layer);
        ctx->f[14] = 141.0f;
        ctx->f[16] = g.ldf(layer + 0x18u);
        ctx->f[18] = 0.0f;
        setReg(ctx, 1, 0x4412C000u);
        ctx->f[12] = 587.0f;
        setReg(ctx, 5, sprite);
        setReg(ctx, 4, quad);
        g.stf(sp + 8u, 1.0f);
        ctx->f[13] = ctx->f[20];
        ctx->f[17] = scale;
        g.stf(sp, 1.0f);
        ctx->f[15] = 141.0f;
        ctx->f[19] = 0.0f;
        setReg(ctx, 6, 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8(quad, sprite, 1)
        send();
    }
    const uint32_t marker = g.ld32(menu + 0x260u);
    setReg(ctx, 4, marker);
    if (marker != 0)
    {
        setReg(ctx, 5, view);
        callAt(0x1B6E38u); // DrawMarker_1B6E38(marker, view)
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x140u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    retVoid(ctx); // v0 is whatever is left in it
}
