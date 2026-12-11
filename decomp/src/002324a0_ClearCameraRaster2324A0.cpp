// 0x2324A0 ClearCameraRaster2324A0(camera, color, flags): clears the camera's raster (camera +0x60) by drawing
// sprites over it, 32 pixels wide each. After 0x22E840 SyncPacketState:
// - the frame-buffer word (64-bit, gp - 0x7BA8) is set: for a raster of type 5 (byte +0x20 & 7) whose record (raster
//   +0 + the offset at 0x6B416C) has byte +0x17 set, from the record's TEX0 word +8 (base bits 0-13 >> 5 into bits 0-8,
//   width bits 14-19 into 16-21, format bits 20-25 into 24-29), and when the raster's byte +0x23 has a bit of 0x60,
//   or for any other raster type, the word at 0x735120 (bit 0 of the word at gp - 0x7B4C set) or 0x735290 instead.
//   A type 5 raster whose record byte +0x17 is 0 returns 0 here.
// - a packet (0x22EF58 BeginPacket(0x80000000, n | 1), n = 14 + the 16-pixel columns the raster spans) with
//   {0x1000000000008000 | n, 0xE}, then FRAME_1 (0x4C) = that word, its top half 0xFFFFFFFF (all planes masked) unless
//   flags bit 0, ZBUF_1 (0x4E) = the word at gp - 0x7BB0 with bit 32 (the z mask) clear for flags bit 1, set
//   otherwise, DTHE (0x45) = (raster depth +0x14 == 16), TEST_1 (0x47) = the word at gp - 0x7BA0 with the z test
//   always passing, XYOFFSET_1 (0x18) 0, SCISSOR_1 (0x40) 0..0x7FFF, PRIM (0) 6 (sprite), RGBAQ (1) = color's bytes
//   0-2 and its alpha * 0.502 (flags bit 0; else 0), then for x from the raster's x (s16 +0x1C) in 32-pixel steps
//   (x rounded down to 32 after the first) while x < x + width: XYZ2 (5) x << 4, XYZ2 (5) (min(x + 32, width) << 4) |
//   (height << 4) << 16; last FRAME_1 / ZBUF_1 / TEST_1 / XYOFFSET_1 (0x18 and 0x19, both the word at gp - 0x7B98) /
//   SCISSOR_1 back from their saved words (gp - 0x7BA8 / 0x7BB0 / 0x7BA0 / 0x7B98 / 0x7B90). Returns 1.
// The packet pointer is stored to the word at gp - 0x6F44 three times and to 0x6B412C otherwise (the same word in
// the game), and read from 0x6B412C each time, as the game does.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2324A0, ClearCameraRaster2324A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    for (int i = 0; i < 4; ++i) // s0 at 0x40 ... s3 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (4 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t camera = reg(ctx, 4), color = reg(ctx, 5), flags = reg(ctx, 6);
    setReg64(ctx, 17, reg64(ctx, 4));
    setReg64(ctx, 18, reg64(ctx, 5));
    setReg64(ctx, 19, reg64(ctx, 6));
    auto raster = [&] { return g.ld32(camera + 0x60u); };
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (4 - i))], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    // one GIF A+D qword at p
    auto put = [&](uint32_t p, uint64_t data, uint64_t reg) {
        WRITE128(p & ~0xFu, _mm_set_epi64x(static_cast<int64_t>(reg), static_cast<int64_t>(data)));
    };

    call(rdram, ctx, runtime, 0x22E840u, {});
    const uint32_t r0 = raster();
    setReg(ctx, 4, r0);
    setReg(ctx, 3, 5);
    const uint32_t pick = g.ld32(gp - 0x7B4Cu);
    setReg(ctx, 2, pick);
    bool fromSaved = true;
    if ((g.ld8(r0 + 0x20u) & 7u) == 5u)
    {
        const uint32_t offset = g.ld32(0x6B416Cu);
        const uint32_t record = g.ld32(r0) + offset;
        setReg(ctx, 3, offset);
        const uint8_t ready = g.ld8(record + 0x17u);
        setReg(ctx, 4, ready);
        if (ready == 0)
            return finish(0);
        const uint32_t tex0 = g.ld32(record + 8u);
        const uint64_t frameWord = ((tex0 >> 5) & 0x1FFu) | ((tex0 << 2) & 0x3F0000u) | ((tex0 << 4) & 0x3F000000u);
        g.st64(gp - 0x7BA8u, frameWord);
        setReg(ctx, 5, 0x3F0000);
        setReg(ctx, 6, 0x3F000000);
        setReg(ctx, 3, raster());
        fromSaved = (g.ld8(raster() + 0x23u) & 0x60u) != 0;
        setReg(ctx, 2, pick);
    }
    if (fromSaved)
    {
        const uint32_t from = (pick & 1u) ? 0x735120u : 0x735290u;
        if (!(pick & 1u))
            setReg(ctx, 2, 0x730000);
        const uint64_t v = g.ld64(from);
        g.st64(gp - 0x7BA8u, v);
    }

    // the packet: 14 qwords plus two per 32-pixel sprite
    uint32_t r = raster();
    const int32_t x0 = static_cast<int16_t>(g.ld16(r + 0x1Cu));
    const uint32_t width = g.ld32(r + 0xCu);
    const uint32_t first = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(r + 0x1Cu) & 0xFFE0u));
    const uint32_t n = static_cast<uint32_t>(static_cast<int32_t>(((width + x0 + 0x1Fu) & ~0x1Fu) - first) >> 4) + 0xEu;
    setReg(ctx, 16, n);
    setReg(ctx, 3, r);
    setReg(ctx, 6, 0xFFFFFFE0u);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, n | 1u});
    uint32_t p = g.ld32(kPacket);
    put(p, 0x1000000000000000ull | n | 0x8000u, 0xE);
    g.st32(gp - 0x6F44u, p + 0x10u);
    const uint64_t frameWord = (flags & 1u) ? g.ld32(gp - 0x7BA8u) : g.ld64(gp - 0x7BA8u) | 0xFFFFFFFF00000000ull;
    p = g.ld32(kPacket);
    put(p, frameWord, 0x4C); // FRAME_1
    g.st32(gp - 0x6F44u, p + 0x10u);
    const uint64_t zbuf = (flags & 2u) ? g.ld64(gp - 0x7BB0u) & ~0x100000000ull : g.ld64(gp - 0x7BB0u) | 0x100000000ull;
    p = g.ld32(kPacket);
    put(p, zbuf, 0x4E); // ZBUF_1
    p += 0x10u;
    g.st32(kPacket, p);
    put(p, g.ld32(raster() + 0x14u) == 16u ? 1u : 0u, 0x45); // DTHE
    g.st32(kPacket, p + 0x10u);
    const uint64_t test = (g.ld64(gp - 0x7BA0u) & 0xFFFFFFFFFFFABFFEull) | 0x30000u; // ZTE on, ZTST always
    put(p + 0x10u, test, 0x47); // TEST_1
    g.st32(kPacket, p + 0x20u);
    put(p + 0x20u, 0, 0x18); // XYOFFSET_1
    g.st32(kPacket, p + 0x30u);
    put(p + 0x30u, 0x7FFF00007FFF0000ull, 0x40); // SCISSOR_1
    g.st32(kPacket, p + 0x40u);
    put(p + 0x40u, 6, 0); // PRIM: sprite
    g.st32(gp - 0x6F44u, p + 0x50u);
    setReg(ctx, 5, 0);
    setReg(ctx, 4, 6);
    setReg(ctx, 3, p + 0x50u);
    setReg(ctx, 2, p + 0x40u);
    setReg(ctx, 6, flags & 1u);
    uint64_t rgbaq = 0;
    if (flags & 1u)
    {
        const uint8_t alpha = g.ld8(color + 3u);
        setReg(ctx, 2, g.ld8(color + 2u) << 16);
        setReg(ctx, 3, g.ld8(color + 1u) << 8);
        ctx->f[0] = cvtsw(alpha);
        ctx->f[12] = mul_s(ctx->f[0], fbits(0x3F008312u));
        rgbaq = g.ld8(color) | (g.ld8(color + 1u) << 8) | (g.ld8(color + 2u) << 16);
        setReg64(ctx, 16, rgbaq);
        call(rdram, ctx, runtime, 0x1F69B0u, {});
        rgbaq |= reg64(ctx, 2) << 24;
        setReg64(ctx, 2, reg64(ctx, 2) << 24);
    }
    p = g.ld32(kPacket);
    put(p, rgbaq, 1); // RGBAQ
    g.st32(kPacket, p + 0x10u);
    setReg(ctx, 3, 1);

    // the sprites, 32 pixels at a time
    r = raster();
    uint32_t x = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(r + 0x1Cu))));
    setReg(ctx, 7, x);
    if (static_cast<int32_t>(x) < static_cast<int32_t>(g.ld32(r + 0xCu) + x))
    {
        setReg(ctx, 8, 5);
        setReg(ctx, 9, 0xFFFFFFE0u);
        do
        {
            p = g.ld32(kPacket);
            put(p, sext(x << 4), 5); // XYZ2: the left edge
            p += 0x10u;
            g.st32(kPacket, p);
            r = raster();
            const uint32_t height = g.ld32(r + 0x10u), w = g.ld32(r + 0xCu);
            uint32_t right = x + 0x20u;
            const bool clamp = static_cast<int32_t>(w) < static_cast<int32_t>(right);
            setReg(ctx, 5, clamp ? 1 : 0);
            setReg(ctx, 6, w);
            x = right;
            if (clamp)
                right = w;
            const uint64_t xyz = sext(right << 4) | (sext(height << 4) << 16);
            put(p, xyz, 5); // XYZ2: the right edge and the bottom
            g.st32(kPacket, p + 0x10u);
            setReg(ctx, 4, p + 0x10u);
            x &= 0xFFFFFFE0u;
            setReg(ctx, 7, x);
            r = raster();
            setReg(ctx, 3, static_cast<int16_t>(g.ld16(r + 0x1Cu)));
        } while (static_cast<int32_t>(x) < static_cast<int32_t>(g.ld32(r + 0xCu) + static_cast<int16_t>(g.ld16(r + 0x1Cu))));
    }

    // the drawing environment back
    p = g.ld32(kPacket);
    put(p, g.ld64(gp - 0x7BA8u), 0x4C);
    g.st32(kPacket, p + 0x10u);
    put(p + 0x10u, g.ld64(gp - 0x7BB0u), 0x4E);
    g.st32(kPacket, p + 0x20u);
    put(p + 0x20u, g.ld64(gp - 0x7BA0u), 0x47);
    g.st32(kPacket, p + 0x30u);
    put(p + 0x30u, g.ld64(gp - 0x7B98u), 0x18);
    g.st32(kPacket, p + 0x40u);
    put(p + 0x40u, g.ld64(gp - 0x7B98u), 0x19);
    g.st32(kPacket, p + 0x50u);
    put(p + 0x50u, g.ld64(gp - 0x7B90u), 0x40);
    g.st32(kPacket, p + 0x60u);
    setReg(ctx, 3, p + 0x60u);
    setReg(ctx, 4, 0x40);
    finish(1);
}
