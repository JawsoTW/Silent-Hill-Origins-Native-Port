// 0x23C2D0 SetupRasterRecord23C2D0(raster): fills in the GS register words of a raster's record (raster + the
// offset at 0x6B416C) from its width +0xC, height +0x10, depth +0x14 and format byte +0x23:
// - the width / height rounded up to powers of two (0x230310 HighestBitIndex of size - 1, plus 1);
// - frees the record's old buffers (+0x38 and the seven at +0x3C, through RwGlobals' free at 0x7310D4) and clears them;
// - +8 = TEX0 low word: TW (bits 26-29) from the width's bit index, TH's low bits (30-31), TBW (bit 14 up) = width / 64
//   or 1; +0xC = TH's high bits; +0x14 halfword 0;
// - by format (byte +0x23 & 0x6F, the game's switch table at 0x6AB160): 0x01 PSMCT32 with TCC|TFX bits, 0x05 / 0x06,
//   0x21 / 0x25 / 0x41 / 0x45 the palettized ones (PSMT8 / PSMT4 with a CLUT word in +0xC), others nothing;
// - +0x28 = width * height * bytes per pixel;
// - +0x30 the size in GS memory (in 2048-byte units << 11) and +0x2C 0, for 8- and 4-bit rasters +0x2C = 1, the CLUT
//   after the pixels (+0x10 = (size + 0x800) >> 6, +0x30 = size + 0x1000), with the page counts multiplied through
//   0x1F9390 __muldi3 for depths 16 and below;
// - +0x16 byte 0, +0x18 / +0x20 = 0x4000, +0x1C / +0x24 = 0x400004.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x23C2D0, SetupRasterRecord23C2D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const uint32_t kSave[9] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto set = [&](int n, uint32_t v) { setReg(ctx, n, v); };
    auto highestBit = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x230310u, {v});
        return reg(ctx, 2);
    };
    constexpr uint32_t kFreePtr = 0x7310D4u; // RwGlobals memoryFuncs.rwfree
    const uint32_t raster = reg(ctx, 4);
    setReg64(ctx, 19, reg64(ctx, 4));
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    set(17, record);
    set(16, 1);

    const uint32_t width2 = 1u << ((highestBit(g.ld32(raster + 0xCu) - 1u) + 1u) & 31u);
    set(23, width2);
    const uint32_t height2 = 1u << ((highestBit(g.ld32(raster + 0x10u) - 1u) + 1u) & 31u);
    set(22, height2);
    const uint32_t bytesPerPixel = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(raster + 0x14u) + 7u) >> 3);
    set(30, bytesPerPixel);

    // the old buffers
    if (g.ld32(record + 0x38u) != 0)
    {
        set(3, 0x730000);
        set(2, g.ld32(kFreePtr));
        call(rdram, ctx, runtime, g.ld32(kFreePtr), {g.ld32(record + 0x38u)});
        g.st32(record + 0x38u, 0);
    }
    const uint32_t tbw = width2 >> 6;
    set(21, 0x730FC8u);
    set(20, tbw);
    for (uint32_t i = 0; i < 7; ++i)
    {
        const uint32_t slot = record + 0x3Cu + 4u * i;
        set(16, slot);
        set(18, i + 1u);
        if (g.ld32(slot) != 0)
        {
            set(2, g.ld32(kFreePtr));
            call(rdram, ctx, runtime, g.ld32(kFreePtr), {g.ld32(slot)});
            g.st32(slot, 0);
        }
    }
    set(16, record + 0x58u);

    // TEX0
    const uint32_t tw = (highestBit(width2) & 0xFu) << 26;
    set(18, tw);
    const uint32_t thLow = highestBit(height2) << 30;
    const uint32_t tex0 = tbw != 0 ? (tbw << 14) | tw | thLow : tw | thLow | 0x4000u;
    g.st32(record + 8u, tex0);
    const uint32_t th = highestBit(height2);
    g.st16(record + 0x14u, 0);
    g.st32(record + 0xCu, static_cast<uint32_t>(static_cast<int32_t>(th & 0xFu) >> 2));

    // the pixel format
    switch (g.ld8(raster + 0x23u) & 0x6Fu)
    {
    case 0x01:
        g.st32(record + 8u, g.ld32(record + 8u) | 0xA00000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2Cu);
        break;
    case 0x21:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x1300000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2050002Cu);
        break;
    case 0x25:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x1300000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2000002Cu);
        break;
    case 0x41:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x1400000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2050002Cu);
        break;
    case 0x45:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x1400000u);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2000002Cu);
        break;
    case 0x06:
        g.st32(record + 8u, g.ld32(record + 8u) | 0x100000u);
        break;
    case 0x05:
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | 0x2Cu);
        break;
    default:
        break;
    }
    const int64_t area = static_cast<int64_t>(static_cast<int32_t>(height2)) * static_cast<int32_t>(width2);
    const int64_t bytes = static_cast<int64_t>(static_cast<int32_t>(area)) * static_cast<int32_t>(bytesPerPixel);
    ctx->lo = sext(static_cast<uint32_t>(bytes));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(bytes) >> 32));
    g.st32(record + 0x28u, static_cast<uint32_t>(bytes));

    // the size in GS memory
    const int32_t depth = static_cast<int32_t>(g.ld32(raster + 0x14u));
    const uint32_t wu = g.ld32(raster + 0xCu), hu = g.ld32(raster + 0x10u);
    // (x + d - 1) / d in 32-bit signed arithmetic, as the compiler's shift-and-fix-up does it (d = 1 << k)
    auto pagesOf = [](uint32_t x, int k) {
        const uint32_t up = x + (1u << k) - 1u;
        return static_cast<int32_t>(static_cast<int32_t>(up) < 0 ? up + (1u << k) - 1u : up) >> k;
    };
        if (depth > 16)
    {
        // pages of 64 x 32
        const int32_t across = pagesOf(wu, 6), down = pagesOf(hu, 5);
        g.st32(record + 0x2Cu, 0);
        const int64_t pages = static_cast<int64_t>(across) * down;
        ctx->lo = sext(static_cast<uint32_t>(pages));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(pages) >> 32));
        g.st32(record + 0x30u, static_cast<uint32_t>(pages) << 11);
        set(4, static_cast<int32_t>(hu + 0x1Fu) > -1 ? 1u : 0u);
        set(5, hu + 0x1Fu);
        set(6, static_cast<int32_t>(wu + 0x3Fu) > -1 ? 1u : 0u);
        set(7, wu + 0x3Fu);
    }
    else if (depth == 16)
    {
        // pages of 64 x 64
        set(7, wu + 0x3Fu);
        setReg64(ctx, 5, static_cast<uint32_t>(pagesOf(hu, 6)));
        setReg(ctx, 4, static_cast<uint32_t>(pagesOf(wu, 6)));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        g.st32(record + 0x2Cu, 0);
        g.st32(record + 0x30u, reg(ctx, 2) << 11);
    }
    else
    {
        // pages of 128 x 64 (8-bit) or 128 x 128 (4-bit), then the CLUT
        const int32_t down = depth == 8 ? pagesOf(hu, 6) : pagesOf(hu, 7);
        set(7, wu + 0x7Fu);
        setReg64(ctx, 5, static_cast<uint32_t>(down));
        setReg(ctx, 4, static_cast<uint32_t>(pagesOf(wu, 7)));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        const uint32_t size = reg(ctx, 2) << 11;
        set(4, 1);
        g.st32(record + 0x2Cu, 1);
        g.st32(record + 0x30u, size + 0x1000u);
        g.st32(record + 0x10u, (size + 0x800u) >> 6);
    }
    g.st32(record + 0x20u, 0x4000u);
    g.st8(record + 0x16u, 0);
    g.st32(record + 0x24u, 0x400004u);
    g.st32(record + 0x18u, 0x4000u);
    g.st32(record + 0x1Cu, 0x400004u);
    set(2, 0x400004u);
    set(3, 0x4000u);
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
