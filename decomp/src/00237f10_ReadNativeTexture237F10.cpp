// 0x237F10 ReadNativeTexture237F10(stream, &texture): reads a PS2 native texture. Clears *texture, then:
//   a struct chunk (0x249C28 RwStreamFindChunk type 1; version 0x35000-0x37002, else error 0x80000004) whose
//   body (its whole length, 0x24D518 RwStreamRead into an 8-byte buffer) starts with the platform id 0x325350
//   ("PS2") and a word of filter / addressing bits;
//   the name and the mask name (0x24F648, 0x80 bytes each);
//   another struct chunk (same version check) holding the raster (0x237A80 NativeRasterStreamRead).
// Makes a texture of the raster (0x22AD40 RwTextureCreate; on failure destroys the raster with 0x228388), names it
// (0x22AE08 / 0x22AEA8) and puts the bits into its +0x50: filter mode = bits 0-7, U addressing = bits 8-11 and V
// addressing = bits 12-15 (V = U when 0). Returns the new +0x50 word, or 0 on any failure (the texture stays in
// *texture only on success).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x237F10, ReadNativeTexture237F10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1C0);
    static const uint32_t kSave[8] = {0x1B0, 0x1A0, 0x190, 0x180, 0x170, 0x160, 0x150, 0x140}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x130), reg64(ctx, 31));
    const uint32_t header = frame.at(0x0), name = frame.at(0x10), maskName = frame.at(0x90);
    const uint32_t error = frame.at(0x110), length = frame.at(0x120), version = frame.at(0x124);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t out = reg(ctx, 5);
    setReg64(ctx, 17, stream);
    setReg64(ctx, 18, reg64(ctx, 5));
    setReg(ctx, 22, length);
    setReg(ctx, 23, version);
    auto finish = [&](uint64_t result) {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x130)));
        setReg64(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto findStruct = [&]() {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, length);
        setReg(ctx, 7, version);
        return call(rdram, ctx, runtime, 0x249C28u, {}) != 0;
    };
    auto versionOk = [&]() { return g.ld32(version) + 0xFFFCB000u < 0x2003u; }; // 0x35000 <= version <= 0x37002
    auto badVersion = [&]() {
        g.st32(error + 0x0u, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 0x4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };

    g.st32(out, 0);
    const bool found = findStruct();
    setReg(ctx, 2, g.ld32(version));
    if (!found)
        return finish(0);
    setReg(ctx, 16, 0xFFFCB000u);
    const bool ok = versionOk();
    setReg(ctx, 19, ok);
    setReg(ctx, 6, g.ld32(length));
    if (!ok)
    {
        badVersion();
        return finish(0); // s3
    }
    // the header: platform id and the filter / addressing bits
    st<uint64_t>(rdram, header, 0);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, header);
    const uint64_t got = (call(rdram, ctx, runtime, 0x24D518u, {}), reg64(ctx, 2));
    setReg(ctx, 3, g.ld32(length));
    if (got != sext(g.ld32(length)))
        return finish(0);
    setReg(ctx, 3, g.ld32(header));
    if (g.ld32(header) != 0x325350u)
        return finish(0);
    // the name and the mask name
    setReg(ctx, 21, name);
    setReg64(ctx, 5, stream);
    setReg(ctx, 4, name);
    const bool gotName = call(rdram, ctx, runtime, 0x24F648u, {}) != 0;
    setReg(ctx, 20, maskName);
    if (!gotName)
        return finish(0);
    setReg64(ctx, 5, stream);
    setReg(ctx, 4, maskName);
    if (call(rdram, ctx, runtime, 0x24F648u, {}) == 0)
        return finish(0);
    if (!findStruct())
        return finish(0);
    setReg(ctx, 2, g.ld32(version) + 0xFFFCB000u);
    setReg(ctx, 2, versionOk());
    setReg(ctx, 5, g.ld32(length));
    if (!versionOk())
    {
        badVersion();
        return finish(0);
    }
    setReg64(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x237A80u, {});
    const uint64_t raster = reg64(ctx, 2);
    setReg64(ctx, 16, raster);
    if (raster == 0)
        return finish(0);
    setReg64(ctx, 4, raster);
    const uint32_t texture = call(rdram, ctx, runtime, 0x22AD40u, {});
    g.st32(out, texture);
    if (texture == 0)
    {
        setReg64(ctx, 4, raster);
        call(rdram, ctx, runtime, 0x228388u, {});
        return finish(0);
    }
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, name);
    call(rdram, ctx, runtime, 0x22AE08u, {});
    call(rdram, ctx, runtime, 0x22AEA8u, {g.ld32(out), maskName});

    // the filter mode and the addressing
    const uint32_t bits = g.ld32(header + 0x4u);
    uint32_t t = g.ld32(out);
    g.st32(t + 0x50u, (g.ld32(t + 0x50u) & 0xFFFFFF00u) | (bits & 0xFFu));
    t = g.ld32(out);
    const uint32_t u = (static_cast<int32_t>(bits) >> 8) & 0xFu;
    const uint32_t withU = (g.ld32(t + 0x50u) & 0xFFFFF0FFu) | (u << 8);
    g.st32(t + 0x50u, withU);
    uint32_t v = (static_cast<int32_t>(bits) >> 12) & 0xFu;
    if (v == 0)
        v = u;
    t = g.ld32(out);
    const uint32_t flags = (g.ld32(t + 0x50u) & 0xFFFF0FFFu) | (v << 12);
    g.st32(t + 0x50u, flags);
    setReg(ctx, 3, v << 12);
    setReg(ctx, 4, withU);
    setReg(ctx, 5, u << 8);
    setReg(ctx, 6, 0xFFFFF0FFu);
    setReg(ctx, 7, 0xFFFF0FFFu);
    setReg(ctx, 8, t);
    finish(sext(flags));
}
