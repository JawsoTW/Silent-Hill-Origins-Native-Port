// 0x230338 RenderStateSet230338(state, value) (RenderWare's PS2 render state set): states 1-30 (the game's jump table
// at 0x6AA800) update the GS register copies in gp-relative memory and, for most, send the changed registers at once
// as an A+D packet at *(0x6B412C) after telling the GS to wait (0x22EF58(0x80000000, register count + 1)). The copies:
// gp - 0x7B60 the renderer's flags, gp - 0x7BA0 TEST_1, gp - 0x7BB0 ZBUF_1, gp - 0x7B80 CLAMP_1, gp - 0x7B78 TEX1_1,
// gp - 0x7B70 ALPHA_1 (from the blend table 0x5C0CE8, 6 x 6 words, by source gp - 0x7B54 / destination gp - 0x7B58),
// gp - 0x7B88 FOGCOL. After most packets the running end goes to gp - 0x6F44 (as the game does; state 1 updates
// 0x6B412C itself).
//   1 texture raster (0x246A20 then 0x246AF8 make it current; the alpha test follows a palettised raster),
//   2 / 3 / 4 texture address (both / U / V: 1 = wrap, 3 = clamp; 0 and 2 are refused), 5 (only clears flag 0x100),
//   6 Z test, 7 shade mode (1 = flat, 2 = Gouraud), 8 Z write, 9 texture filter (1-6), 10 / 11 blend source /
//   destination (1, 2, 5-8), 12 vertex alpha, 14 (flag 0x20 and bit 0 of 0x6B3550 into gp - 0x7B20), 15 fog colour
//   (R and B swapped), 16 (1 only: gp - 0x6F08 = 0x703CD0), 20 (bit 5 of gp - 0x7B20 into 0x6B3550, gp - 0x6F30 =
//   value), 29 alpha test function (1-8), 30 alpha reference (value * 0.502). Others return 0; done returns 1 (state 1
//   returns 0 when the raster could not be made current).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x230338, RenderStateSet230338, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t packetPtr = 0x6B412Cu, end = gp - 0x6F44u;
    const uint32_t flags = gp - 0x7B60u, test = gp - 0x7BA0u, zbuf = gp - 0x7BB0u, clamp = gp - 0x7B80u,
                   tex1 = gp - 0x7B78u, alpha = gp - 0x7B70u, fogcol = gp - 0x7B88u;
    auto get = [&](uint32_t a) { return ld<uint64_t>(rdram, a); };
    auto put = [&](uint32_t a, uint64_t v) { st<uint64_t>(rdram, a, v); };
    const uint32_t state = reg(ctx, 4);
    const uint64_t value = reg64(ctx, 5);
    const uint32_t value32 = static_cast<uint32_t>(value);
    auto wait = [&](uint32_t n) { call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, n}); };
    // an A+D tag for one register then the register; the end goes to gp - 0x6F44
    auto send = [&](uint64_t data, uint32_t reg)
    {
        wait(2);
        const uint32_t at = g.ld32(packetPtr);
        sq(at, 0x1000000000008001ull, 0xEu);
        g.st32(packetPtr, at + 0x10u);
        sq(at + 0x10u, data, reg);
        g.st32(end, at + 0x20u);
        finish(1);
    };
    auto blend = [&]() // ALPHA_1 from the blend table by source / destination
    {
        const int32_t src = static_cast<int32_t>(g.ld32(gp - 0x7B54u)), dst = static_cast<int32_t>(g.ld32(gp - 0x7B58u));
        setReg64(ctx, 6, sext(static_cast<uint32_t>(src)));
        const uint64_t a = sext(g.ld32(static_cast<uint32_t>(dst) * 4u + static_cast<uint32_t>(src) * 0x18u + 0x5C0CE8u));
        put(alpha, a);
        if (static_cast<int64_t>(a) < 0)
            return finish(0);
        if (dst == 1 && src == 1)
            put(alpha, a | 0x8000000000ull);
        send(get(alpha), 0x42u);
    };
    static const uint32_t kBlend[9] = {0, 0, 1, ~0u, ~0u, 2, 3, 4, 5}; // value -> table index (~0 = refused)

    switch (state)
    {
    case 1: // texture raster
    {
        uint32_t ok = 1;
        g.st32(gp - 0x6F38u, value32);
        if (value != 0)
        {
            setReg64(ctx, 4, value);
            call(rdram, ctx, runtime, 0x246A20u);
            if (call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(0x6B4138u), 0u}) != 0)
            {
                put(flags, get(flags) | 0x10u);
                g.st32(gp - 0x6F3Cu, (g.ld8(g.ld32(0x6B4138u) + 0x23u) & 0xFu) != 6u ? 1u : 0u);
            }
            else
            {
                g.st32(0x6B4134u, 0);
                ok = 0;
                g.st32(gp - 0x6F38u, 0);
                put(flags, get(flags) & ~0x10ull);
            }
        }
        else
        {
            g.st32(0x6B4134u, 0);
            put(flags, get(flags) & ~0x10ull);
        }
        if (g.ld32(0x6B413Cu) != 0 || g.ld32(0x6B4134u) != 0)
            put(flags, get(flags) | 0x40u);
        else
            put(flags, get(flags) & ~0x40ull);
        const uint64_t t = get(test);
        const bool palettised = g.ld32(0x6B4134u) != 0;
        if (palettised ? (t & 1u) != 0 : (t & 1u) == 0)
            return finish(ok);
        put(test, palettised ? (t | 1u) : (t & ~1ull)); // the alpha test follows
        wait(2);
        const uint32_t at = g.ld32(packetPtr);
        sq(at, 0x1000000000008001ull, 0xEu);
        g.st32(packetPtr, at + 0x10u);
        sq(at + 0x10u, get(test), 0x47u);
        g.st32(packetPtr, at + 0x20u);
        return finish(ok);
    }
    case 2: case 3: case 4: // texture address: both, U, V
    {
        if (value != 1u && value != 3u)
            return finish(0);
        const bool clampIt = value == 3u;
        if (state == 2)
            put(clamp, clampIt ? 5u : 0u);
        else if (state == 3)
            put(clamp, clampIt ? (get(clamp) | 1u) : (get(clamp) & ~3ull));
        else
            put(clamp, clampIt ? (get(clamp) | 4u) : (get(clamp) & ~0xCull));
        return send(get(clamp), 8u);
    }
    case 5:
        if (value == 0)
            return finish(0);
        put(flags, get(flags) & ~0x100ull);
        return finish(1);
    case 6: // Z test
        put(test, (get(test) & 0xFFFFFFFFFFF8FFFFull) | (value == 0 ? 0x30000u : 0x50000u));
        return send(get(test), 0x47u);
    case 7: // shade mode
        if (value == 1u)
            put(flags, get(flags) & ~8ull);
        else if (value == 2u)
            put(flags, get(flags) | 8u);
        else
            return finish(0);
        return finish(1);
    case 8: // Z write
    {
        if (value == 0)
            put(zbuf, get(zbuf) | 0x100000000ull);
        else
        {
            put(zbuf, get(zbuf) & 0xFFFFFFFEFFFFFFFFull);
            const uint64_t t = get(test);
            if ((t & 0x10000u) == 0) // Z writes need the Z test on
                put(test, (t & 0xFFFFFFFFFFF8FFFFull) | 0x30000u);
        }
        wait(3);
        const uint32_t at = g.ld32(packetPtr);
        sq(at, 0x1000000000008002ull, 0xEu);
        g.st32(packetPtr, at + 0x10u);
        sq(at + 0x10u, get(zbuf), 0x4Eu);
        g.st32(packetPtr, at + 0x20u);
        sq(at + 0x20u, get(test), 0x47u);
        g.st32(end, at + 0x30u);
        return finish(1);
    }
    case 9: // texture filter
    {
        static const uint32_t kFilter[7] = {0, 0, 0x60, 0x80, 0x120, 0xC0, 0x160};
        if (value32 - 1u >= 6u)
            return finish(0);
        put(tex1, (get(tex1) & ~0x1E0ull) | kFilter[value32]);
        return send(get(tex1), 0x14u);
    }
    case 10: case 11: // blend source / destination
        if (value32 - 1u >= 8u || kBlend[value32] == ~0u)
            return finish(0);
        g.st32(state == 10 ? gp - 0x7B58u : gp - 0x7B54u, kBlend[value32]);
        return blend();
    case 12: // vertex alpha
        g.st32(gp - 0x6F34u, value != 0 ? 1u : 0u);
        if (value != 0 || g.ld32(0x6B4134u) != 0)
            put(flags, get(flags) | 0x40u);
        else
            put(flags, get(flags) & ~0x40ull);
        return finish(1);
    case 14:
    {
        const uint8_t b = g.ld8(0x6B3550u);
        put(flags, value != 0 ? (get(flags) | 0x20u) : (get(flags) & ~0x20ull));
        g.st8(gp - 0x7B20u, static_cast<uint8_t>(value != 0 ? (b | 1u) : (b & 0xFEu)));
        return finish(1);
    }
    case 15: // fog colour, R and B swapped
    {
        wait(2);
        const uint64_t colour = ((value32 >> 16) & 0xFFu) | (value32 & 0xFF00u) | ((value32 & 0xFFu) << 16);
        put(fogcol, colour);
        const uint32_t at = g.ld32(packetPtr);
        sq(at, 0x1000000000008001ull, 0xEu);
        g.st32(packetPtr, at + 0x10u);
        sq(at + 0x10u, get(fogcol), 0x3Du);
        g.st32(end, at + 0x20u);
        return finish(1);
    }
    case 16:
        if (value != 1u)
            return finish(0);
        g.st32(gp - 0x6F08u, 0x703CD0u);
        return finish(1);
    case 20:
    {
        const uint8_t b = g.ld8(gp - 0x7B20u);
        g.st8(0x6B3550u, static_cast<uint8_t>(value != 1u ? (b | 0x20u) : (b & 0xDFu)));
        g.st32(gp - 0x6F30u, value32);
        return finish(1);
    }
    case 29: // alpha test function
    {
        static const uint32_t kTest[9] = {0, 1, 5, 9, 7, 0xD, 0xF, 0xB, 2};
        if (value32 - 1u >= 8u)
            return finish(0);
        put(test, (get(test) & ~0xFull) | kTest[value32]);
        const uint64_t t = get(test);
        if (t & 1u)
            put(test, t & 0xFFFFFFFFFFFFCFFFull);
        return send(get(test), 0x47u);
    }
    case 30: // alpha reference
    {
        ctx->f[0] = mul_s(cvtsw(static_cast<int32_t>(value32)), fbits(0x3F008088u));
        const int32_t ref = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &ref, 4);
        put(test, sext(static_cast<uint32_t>(ref) << 4) | (get(test) & 0xFFFFFFFFFFFFF00Full));
        setReg64(ctx, 6, 0xFFFFFFFFFFFFF00Full);
        return send(get(test), 0x47u);
    }
    default:
        return finish(0);
    }
}
