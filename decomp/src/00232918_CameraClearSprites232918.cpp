// 0x232918 CameraClearSprites232918(flags) (clears the current camera raster with GS sprites; flags bit 0 = colour,
// bit 1 = Z, bit 2 = alpha): the raster is RwEngineInstance (0x730FC8) +0x60. After a packet sync
// (0x22E840), FRAME (kept at gp - 0x7BA8) comes from the raster's TEX0 base / width for a camera texture (type 5),
// or from the CSM word (0x735120 when gp - 0x7B4C bit 0 is set, else 0x735290) for a palettised one or any other
// type. The GS is told to wait (0x22EF58(0x80000000, n | 1), n = the packet's quad count), then at *(0x6B412C) go
// an A+D tag, FRAME with the colour mask (all colour channels masked without bit 0, alpha without bit 2), ZBUF
// (gp - 0x7BB0, Z writes masked without bit 1), DTHE (on for a 16-bit raster), TEST_1 (gp - 0x7BA0, Z always,
// alpha test off), XYOFFSET 0, SCISSOR all, PRIM sprite, RGBAQ (the colour, alpha * 0.502 rounded by 0x1F69B0,
// with bit 0; else 0), then XYZ2 pairs for 32-pixel strips across the raster (from +0x1C to +0x1C + width,
// height +0x10), and last FRAME / ZBUF / TEST_1 / XYOFFSET_1 / XYOFFSET_2 (gp - 0x7B98) / SCISSOR (gp - 0x7B90) put
// back. The packet pointer is re-read from 0x6B412C between the parts while gp - 0x6F44 gets the running end of
// the first part, as the game does. Returns the scissor word.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x232918, CameraClearSprites232918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[3] = {0x40, 0x30, 0x20}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t sp = frame.at(0);
    const uint32_t packetPtr = 0x6B412Cu, frameReg = gp - 0x7BA8u, zbuf = gp - 0x7BB0u, test = gp - 0x7BA0u;
    const uint64_t flags = reg64(ctx, 4);
    const uint32_t engine = g.ld32(0x730FC8u);
    auto raster = [&]() { return g.ld32(engine + 0x60u); };
    for (uint32_t k = 0; k < 4; ++k) // the clear colour (r, g, b, a)
        g.st8(sp + k, 0);
    call(rdram, ctx, runtime, 0x22E840u); // sync the packet state

    uint32_t r = raster();
    auto csm = [&]() { return ld<uint64_t>(rdram, (g.ld32(gp - 0x7B4Cu) & 1u) ? 0x735120u : 0x735290u); };
    if ((g.ld8(r + 0x20u) & 7u) == 5u) // camera texture: from TEX0's base and width
    {
        const uint32_t tex0 = g.ld32(g.ld32(r) + g.ld32(0x6B416Cu) + 8u);
        st<uint64_t>(rdram, frameReg, ((tex0 >> 5) & 0x1FFu) | ((tex0 << 2) & 0x3F0000u) | ((tex0 << 4) & 0x3F000000u));
        if (g.ld8(raster() + 0x23u) & 0x60u)
            st<uint64_t>(rdram, frameReg, csm());
    }
    else
        st<uint64_t>(rdram, frameReg, csm());

    r = raster();
    const int32_t x0 = static_cast<int16_t>(g.ld16(r + 0x1Cu));
    const int32_t first = static_cast<int16_t>(g.ld16(r + 0x1Cu) & 0xFFE0u);
    const int32_t quads = (static_cast<int32_t>((g.ld32(r + 0xCu) + static_cast<uint32_t>(x0) + 0x1Fu) & ~0x1Fu) -
                           first) >> 4;
    const uint64_t n = sext(static_cast<uint32_t>(quads + 0xE));
    setReg64(ctx, 6, 0xFFFFFFFFFFFFFFE0ull);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, static_cast<uint32_t>(n) | 1u}); // wait for the GS

    uint32_t at = g.ld32(packetPtr);
    sq(at, n | 0x8000u | 0x1000000000000000ull, 0xEu); // A+D tag
    at += 0x10u;
    g.st32(packetPtr, at);
    uint64_t fr = g.ld32(frameReg);
    if ((flags & 1u) == 0)
        fr |= 0x00FFFFFF00000000ull; // colour masked
    if ((flags & 4u) == 0)
        fr |= 0xFF00000000000000ull; // alpha masked
    sq(at, fr, 0x4Cu);
    g.st32(gp - 0x6F44u, at + 0x10u);
    const uint64_t z = (flags & 2u) ? (ld<uint64_t>(rdram, zbuf) & 0xFFFFFFFEFFFFFFFFull) : (ld<uint64_t>(rdram, zbuf) | 0x100000000ull);
    at = g.ld32(packetPtr);
    sq(at, z, 0x4Eu);
    at += 0x10u;
    g.st32(packetPtr, at);
    sq(at, g.ld32(raster() + 0x14u) == 0x10u ? 1u : 0u, 0x45u); // DTHE
    g.st32(packetPtr, at + 0x10u);
    sq(at + 0x10u, (ld<uint64_t>(rdram, test) & 0xFFFFFFFFFFFABFFEull) | 0x30000u, 0x47u);
    g.st32(packetPtr, at + 0x20u);
    sq(at + 0x20u, 0, 0x18u);
    g.st32(packetPtr, at + 0x30u);
    sq(at + 0x30u, 0x7FFF00007FFF0000ull, 0x40u);
    g.st32(packetPtr, at + 0x40u);
    sq(at + 0x40u, 6u, 0); // PRIM sprite
    g.st32(gp - 0x6F44u, at + 0x50u);

    uint64_t colour = 0;
    if (flags & 1u)
    {
        ctx->f[0] = cvtsw(g.ld8(sp + 3u));
        ctx->f[12] = mul_s(ctx->f[0], fbits(0x3F008312u));
        colour = static_cast<uint64_t>(g.ld8(sp)) | (static_cast<uint64_t>(g.ld8(sp + 1u)) << 8) |
                 (static_cast<uint64_t>(g.ld8(sp + 2u)) << 16);
        setReg64(ctx, 4, 6);
        setReg64(ctx, 5, 0);
        setReg64(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x1F69B0u);
        colour |= reg64(ctx, 2) << 24;
    }
    at = g.ld32(packetPtr);
    sq(at, colour, 1u); // RGBAQ
    g.st32(packetPtr, at + 0x10u);

    r = raster();
    int32_t x = static_cast<int16_t>(g.ld16(r + 0x1Cu));
    if (x < static_cast<int32_t>(g.ld32(r + 0xCu) + static_cast<uint32_t>(x)))
    {
        do // one sprite per 32-pixel strip
        {
            at = g.ld32(packetPtr);
            sq(at, sext(static_cast<uint32_t>(x) << 4), 5u);
            at += 0x10u;
            g.st32(packetPtr, at);
            r = raster();
            const uint32_t h = g.ld32(r + 0x10u);
            const int32_t right = x + 0x20;
            const int32_t w = static_cast<int32_t>(g.ld32(r + 0xCu));
            const int32_t end = w < right ? w : right;
            sq(at, sext(static_cast<uint32_t>(end) << 4) | (sext(h << 4) << 16), 5u);
            g.st32(packetPtr, at + 0x10u);
            x = right & ~0x1F;
            r = raster();
        } while (x < static_cast<int32_t>(g.ld32(r + 0xCu) + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(r + 0x1Cu)))));
        setReg64(ctx, 7, sext(static_cast<uint32_t>(x)));
        setReg64(ctx, 8, 5);
        setReg64(ctx, 9, 0xFFFFFFFFFFFFFFE0ull);
    }

    // the saved state back
    at = g.ld32(packetPtr);
    sq(at, ld<uint64_t>(rdram, frameReg), 0x4Cu);
    at += 0x10u;
    g.st32(packetPtr, at);
    sq(at, ld<uint64_t>(rdram, zbuf), 0x4Eu);
    g.st32(packetPtr, at + 0x10u);
    sq(at + 0x10u, ld<uint64_t>(rdram, test), 0x47u);
    g.st32(packetPtr, at + 0x20u);
    sq(at + 0x20u, ld<uint64_t>(rdram, gp - 0x7B98u), 0x18u);
    g.st32(packetPtr, at + 0x30u);
    sq(at + 0x30u, ld<uint64_t>(rdram, gp - 0x7B98u), 0x19u);
    g.st32(packetPtr, at + 0x40u);
    const uint64_t scissor = ld<uint64_t>(rdram, gp - 0x7B90u);
    sq(at + 0x40u, scissor, 0x40u);
    for (int i = 0; i < 3; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    g.st32(packetPtr, at + 0x50u);
    setReg64(ctx, 2, scissor);
    ctx->pc = reg(ctx, 31);
}
