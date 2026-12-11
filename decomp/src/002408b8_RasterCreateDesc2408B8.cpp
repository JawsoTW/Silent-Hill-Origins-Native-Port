// 0x2408B8 RasterCreateDesc2408B8(raster, desc, flags): fills a raster's description for the PS2 driver's raster
// create. Width / height from desc +4 / +8, type flags & 7 (+0x20), the other low flags (& 0xF8, +0x21), depth 0.
//   - type 0 (normal): format = flags bits 8-11, or 1 when none.
//   - type 1 (z buffer): format 0.
//   - types 2 / 5 (camera, camera texture): format 5 when the video mode (*(0x6B3498) +8) is 32 bits deep, else 1.
//   - type 4 (texture): format = 0x240838 RasterFormatFlags(desc) >> 8 | flags bits 12 / 15, and the size rounded
//     to powers of two (1 << 0x230310 HighestBitIndex), at most 0x400 each.
// Returns 1; type 3 and types above 5 return 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2408B8, RasterCreateDesc2408B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kSave[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t raster = reg(ctx, 4), desc = reg(ctx, 5), flags = reg(ctx, 6);
    const uint32_t type = flags & 7u, highFlags = flags & 0x9000u;
    setReg64(ctx, 16, reg64(ctx, 4)); // s0 / s1 / s3 as the game keeps them (callees save them)
    setReg64(ctx, 17, reg64(ctx, 5));
    setReg64(ctx, 19, highFlags);
    g.st32(raster + 0xCu, g.ld32(desc + 4u));
    g.st8(raster + 0x20u, static_cast<uint8_t>(type));
    g.st32(raster + 0x10u, g.ld32(desc + 8u));
    g.st8(raster + 0x21u, static_cast<uint8_t>(flags & 0xF8u));
    g.st32(raster + 0x14u, 0);
    uint32_t result = 1;
    // a size rounded to a power of two (its top bit), at most 0x400
    auto powerOfTwo = [&](uint32_t at, uint32_t from)
    {
        const uint32_t size = 1u << (call(rdram, ctx, runtime, 0x230310u, {g.ld32(from)}) & 31u);
        g.st32(at, size);
        if (!(static_cast<int32_t>(size) < 0x401))
            g.st32(at, 0x400);
    };
    switch (type)
    {
    case 0:
    {
        const uint32_t format = static_cast<uint32_t>(static_cast<int32_t>(flags & 0xF00u) >> 8);
        g.st8(raster + 0x23u, static_cast<uint8_t>(format));
        if (format == 0)
            g.st8(raster + 0x23u, 1);
        break;
    }
    case 1:
        g.st8(raster + 0x23u, 0);
        break;
    case 2:
    case 5:
        g.st8(raster + 0x23u, g.ld32(g.ld32(0x6B3498u) + 8u) == 0x20u ? 5 : 1);
        break;
    case 4:
    {
        setReg64(ctx, 18, 1); // s2
        const uint32_t format = call(rdram, ctx, runtime, 0x240838u, {desc});
        g.st8(raster + 0x23u, static_cast<uint8_t>((static_cast<int32_t>(format) >> 8) | (highFlags >> 8)));
        powerOfTwo(raster + 0xCu, desc + 4u);
        powerOfTwo(raster + 0x10u, desc + 8u);
        break;
    }
    default: // 3, 6, 7
        result = 0;
        break;
    }
    for (int i = 0; i < 4; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
