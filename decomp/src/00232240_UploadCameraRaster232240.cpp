// 0x232240 UploadCameraRaster232240(unused, object): when the raster at object +0x60 is of type 5 (byte +0x20 & 7):
// opens a packet (0x22EF58 BeginPacket(0x80000000, 2)) with {0x1000000000008001, 0xE} and TEXFLUSH {0, 0x3F};
// with both bits 0x90 of the raster's byte +0x23 set it builds the mip levels (0x23AAE0). With either bit 0x60 set
// it then sends a local-to-local copy into it from the frame buffer (0x22EF58(0x80000000, 5), {...8004, 0xE}):
//   BITBLTBUF (0x50): source base / width / format from the 64-bit word at gp - 0x7BA8 (bits 0-8 << 5, bits 16-21
//   << 16), destination base / width from the raster's record (raster +0 + the offset at gp - 0x6F04: TEX0 word +8,
//   bits 0-13 and 14-19), destination format 0x1B (bit 0x20) or 0x2C, tag bits 0x13 / 0x14 << 56;
//   TRXPOS (0x51) 0, TRXREG (0x52) width +0xC / height +0x10, TRXDIR (0x53) 2.
// With bit 0x20 the BITBLTBUF goes to the pointer in the word at gp - 0x6F44 (0x6B412C in the game), else to the
// word at 0x6B412C. Always clears the flag at gp - 0x7BB8 if set. Returns 1.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>

PS2X_DECOMP(0x232240, UploadCameraRaster232240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    for (int i = 0; i < 7; ++i) // s0 at 0x70 ... s6 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (7 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t object = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5));
    auto set128 = [&](int n, uint64_t lo, uint64_t hi) {
        const __m128i v = _mm_set_epi64x(static_cast<int64_t>(hi), static_cast<int64_t>(lo));
        std::memcpy(&ctx->r[n], &v, 16);
    };
    // one qword at the packet pointer, kept in a1 as the game builds it there
    auto put = [&](uint32_t at, uint64_t lo, uint64_t hi) {
        set128(5, lo, hi);
        WRITE128(at & ~0xFu, _mm_set_epi64x(static_cast<int64_t>(hi), static_cast<int64_t>(lo)));
    };
    auto raster = [&] { return g.ld32(object + 0x60u); };

    setReg(ctx, 4, 5);
    setReg(ctx, 3, raster());
    if ((g.ld8(raster() + 0x20u) & 7u) == 5u)
    {
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 2u});
        uint32_t p = g.ld32(kPacket);
        setReg64(ctx, 4, 0x1000000000008001ull);
        setReg(ctx, 3, 0xE);
        put(p, 0x1000000000008001ull, 0xE);
        p += 0x10u;
        g.st32(kPacket, p);
        setReg64(ctx, 4, 0);
        setReg(ctx, 3, 0x3F);
        put(p, 0, 0x3F); // TEXFLUSH
        setReg(ctx, 2, p + 0x10u);
        g.st32(kPacket, p + 0x10u);

        setReg(ctx, 4, raster());
        setReg(ctx, 3, 0x90);
        setReg(ctx, 2, g.ld8(raster() + 0x23u) & 0x90u);
        if ((g.ld8(raster() + 0x23u) & 0x90u) == 0x90u)
            call(rdram, ctx, runtime, 0x23AAE0u, {});
        uint32_t r = raster();
        setReg(ctx, 8, r);
        setReg(ctx, 2, g.ld8(r + 0x23u) & 0x60u);
        if ((g.ld8(r + 0x23u) & 0x60u) != 0)
        {
            // the copy's source (the frame buffer) and destination (the raster's record)
            const uint32_t record = g.ld32(r) + g.ld32(gp - 0x6F04u);
            const uint64_t frameBuf = g.ld64(gp - 0x7BA8u);
            const uint32_t tex0 = g.ld32(record + 0x8u);
            const uint64_t srcWidth = (static_cast<int64_t>(frameBuf) >> 16) & 0x3Fu;   // s2
            const uint64_t srcBase = (frameBuf & 0x1FFu) << 5;                          // s3
            const uint64_t dstWidth = (tex0 >> 14) & 0x3Fu;                             // s4
            const uint64_t dstBase = tex0 & 0x3FFFu;                                    // s1
            const uint32_t width = g.ld32(r + 0xCu), height = g.ld32(r + 0x10u);   // s5, s6
            setReg(ctx, 22, height);
            setReg64(ctx, 18, srcWidth);
            setReg64(ctx, 19, srcBase);
            setReg64(ctx, 20, dstWidth);
            setReg64(ctx, 17, dstBase);
            setReg(ctx, 21, width);
            setReg(ctx, 2, tex0 >> 14);
            setReg64(ctx, 3, frameBuf & 0x1FFu);
            setReg(ctx, 6, record);
            setReg(ctx, 7, tex0);
            call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 5u});
            p = g.ld32(kPacket);
            setReg64(ctx, 4, 0x1000000000008004ull);
            setReg(ctx, 3, 0xE);
            put(p, 0x1000000000008004ull, 0xE);
            g.st32(kPacket, p + 0x10u);

            const bool toFormat1B = (g.ld8(raster() + 0x23u) & 0x20u) != 0;
            const uint64_t dstFormat = toFormat1B ? 0x1B000000u : 0x2C000000u;
            const uint64_t tagBits = toFormat1B ? 0x1300000000000000ull : 0x1400000000000000ull;
            const uint64_t bitbltbuf = srcBase | (srcWidth << 16) | (dstBase << 32) | dstFormat | (dstWidth << 48) | tagBits;
            setReg64(ctx, 4, tagBits);
            setReg64(ctx, 2, bitbltbuf);
            uint32_t q = toFormat1B ? g.ld32(gp - 0x6F44u) : g.ld32(kPacket);
            put(q, bitbltbuf, 0x50);
            q += 0x10u;
            g.st32(kPacket, q);
            put(q, 0, 0x51); // TRXPOS
            g.st32(kPacket, q + 0x10u);
            put(q + 0x10u, sext(width) | (static_cast<uint64_t>(height) << 32), 0x52); // TRXREG (the width word sign-extended)
            g.st32(kPacket, q + 0x20u);
            put(q + 0x20u, 2, 0x53); // TRXDIR
            g.st32(kPacket, q + 0x30u);
            setReg(ctx, 4, 0x53);
            setReg(ctx, 2, 2);
            setReg(ctx, 3, q + 0x30u);
        }
    }
    if (g.ld32(gp - 0x7BB8u) != 0)
        g.st32(gp - 0x7BB8u, 0);
    for (int i = 0; i < 7; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (7 - i))], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg(ctx, 2, 1);
    ctx->pc = reg(ctx, 31);
}
