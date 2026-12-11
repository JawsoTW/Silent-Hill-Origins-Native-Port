// 0x237A80 NativeRasterStreamRead237A80(stream) (reads a PS2 native texture's raster): finds a struct chunk
// (0x249C28(stream, 1, &length, &version), version 0x35000-0x37002 or a "bad version" error 0x80000004 and 0), reads
// the 0x40-byte raster header (cleared first; 0x249EF8(stream, header, length)): +0 / +4 / +8 width / height / depth,
// +0xC type, +0xE kind (0 / 1 = plain, 2 = palettised), +0x10.. the GS words, +0x1C mip count * 4 in its low bits.
// The raster is created (0x2286C0(w, h, d, type)) with gp - 0x7B50 set to the mip level count and, for kind 0 / 1,
// gp - 0x7BC8 = 1 for the call. The header's GS words go to the raster's record (raster + *(0x6B416C): +8 / +0xC
// TEX0, +0x10, +0x14 clamp, +0x16, +0x18.. MIPTBP, +0x28 / +0x2C sizes); kind 0 / 1 also sets the raster's +8 (pixels
// + header +0x30) and bit 1 of the record's +0x36 (set for kind 1, cleared for 0, failing if bit 0 is set). A second
// struct chunk holds the pixels: kind 0 / 1 reads `length` bytes to the pixels; kind 2 reads the texels (+0x28 bytes)
// to the image at raster +0x24 and the palette (+0x2C bytes, if any) to raster +8 - 0x50. The data read is written back
// from the cache (0x321B90) and the raster returned; any failure destroys it (0x228388) and returns 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x237A80, NativeRasterStreamRead237A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kAt[5] = {0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0-s4
    for (int i = 0; i < 5; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 5; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x60)));
        ret(ctx, v0);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t sp = frame.at(0);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t header = sp + 0u, length = sp + 0x50u, version = sp + 0x54u;
    auto findChunk = [&]() // 0x249C28(stream, 1, &length, &version)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, length);
        setReg(ctx, 7, version);
        return call(rdram, ctx, runtime, 0x249C28u);
    };
    auto versionOk = [&]() { return g.ld32(version) - 0x35000u < 0x2003u; };
    auto reportBadVersion = [&]()
    {
        g.st32(sp + 0x40u, 1);
        g.st32(sp + 0x44u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {sp + 0x40u});
        finish(0);
    };
    auto read = [&](uint32_t to, uint32_t n) // 0x24D518(stream, to, n)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, n);
        return call(rdram, ctx, runtime, 0x24D518u);
    };
    uint32_t raster = 0;
    auto fail = [&]() // destroy the raster (a1 is whatever the last call left)
    {
        setReg(ctx, 4, raster);
        call(rdram, ctx, runtime, 0x228388u);
        finish(0);
    };

    if (findChunk() == 0)
        return finish(0);
    if (!versionOk())
    {
        setReg(ctx, 5, 0);
        return reportBadVersion();
    }
    call(rdram, ctx, runtime, 0x3124F4u, {header, 0u, 0x40u}); // clear the header
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, header);
    setReg(ctx, 6, g.ld32(length));
    if (call(rdram, ctx, runtime, 0x249EF8u) == 0)
        return finish(0);

    if (g.ld16(header + 0xEu) < 2u)
        g.st32(gp - 0x7BC8u, 1);
    const uint32_t savedLevels = g.ld32(gp - 0x7B50u);
    g.st32(gp - 0x7B50u, (g.ld32(header + 0x1Cu) >> 2) + 1u);
    raster = static_cast<uint32_t>(call(rdram, ctx, runtime, 0x2286C0u,
                                        {g.ld32(header), g.ld32(header + 4u), g.ld32(header + 8u), g.ld16(header + 0xCu)}));
    g.st32(gp - 0x7B50u, savedLevels);
    g.st32(gp - 0x7BC8u, 0);
    if (raster == 0)
        return finish(0);

    const uint32_t record = raster + g.ld32(0x6B416Cu);
    g.st32(record + 8u, g.ld32(header + 0x10u));
    g.st32(record + 0xCu, g.ld32(header + 0x14u));
    g.st32(record + 0x10u, g.ld32(header + 0x18u));
    g.st8(record + 0x16u, g.ld8(header + 0x1Cu));
    for (uint32_t k = 0; k < 7; ++k)
        g.st32(record + 0x18u + 4u * k, g.ld32(header + 0x20u + 4u * k));
    const uint32_t palOffset = g.ld32(header + 0x30u);
    g.st16(record + 0x14u, g.ld16(header + 0x3Cu));
    if (g.ld16(header + 0xEu) < 2u)
    {
        g.st32(raster + 8u, g.ld32(raster + 4u) + palOffset);
        const uint32_t kind = g.ld16(header + 0xEu);
        const uint8_t flags = g.ld8(record + 0x36u);
        if (flags & 1u)
        {
            setReg64(ctx, 5, sext(palOffset));
            return fail();
        }
        g.st8(record + 0x36u, static_cast<uint8_t>(kind == 1u ? (flags | 2u) : (flags & 0xFDu)));
    }

    if (findChunk() == 0)
        return fail();
    if (!versionOk())
        return reportBadVersion();
    const uint32_t kind = g.ld16(header + 0xEu);
    if (kind < 2u)
    {
        const uint64_t got = read(g.ld32(raster + 4u), g.ld32(length));
        if (got != sext(g.ld32(length)))
            return fail();
        const uint32_t pixels = g.ld32(raster + 4u);
        call(rdram, ctx, runtime, 0x321B90u, {pixels, pixels + static_cast<uint32_t>(got) + 0x7Fu});
        return finish(raster);
    }
    if (kind != 2u)
        return fail();
    const uint64_t gotTexels = read(g.ld32(g.ld32(raster + 0x24u) + 4u), g.ld32(record + 0x28u));
    if (gotTexels != sext(g.ld32(record + 0x28u)))
        return fail();
    const uint32_t palBytes = g.ld32(record + 0x2Cu);
    setReg(ctx, 6, palBytes);
    if (palBytes != 0)
    {
        const uint64_t gotPalette = read(g.ld32(raster + 8u) - 0x50u, palBytes);
        if (gotPalette != sext(g.ld32(record + 0x2Cu)))
            return fail();
    }
    const uint32_t texels = g.ld32(g.ld32(raster + 0x24u) + 4u);
    call(rdram, ctx, runtime, 0x321B90u, {texels, g.ld32(record + 0x2Cu) + g.ld32(raster + 8u) + 0x2Fu});
    finish(raster);
}
