// 0x235C70 RasterSubRaster235C70(raster, parent) (the PS2 driver's sub-raster: raster becomes a window into parent,
// at its +0x1C / +0x1E x / y and +0xC / +0x10 size). The records are at + *(0x6B416C).
//   - A texture (type 4) takes parent's swizzle bit (record +0x36 bit 1; bit 0 cleared).
//   - With that bit set the window must start on a swizzle block (x & 0x15 and y & 7 zero) or it returns 0, and the
//     raster keeps bit 1.
//   - Format (+0x23), stride (+0x18) and depth (+0x14) come from parent. A camera-texture window (raster type 5 on
//     a camera parent, type 2) becomes type 5 | 0x80: x moves down to a multiple of 64 and y to a multiple of
//     0x140 / (stride >> 8) (the width / height growing by the same), each size not a power of two is rounded down
//     to its top bit and doubled, and a window running past parent's edge is cut (when the overrun is less than the
//     offset). Its record then gets TEX0 low (TBP0 from y * (stride >> 8) + (x & 0xFFF) / 2, TBW and PSM from the
//     word at gp - 0x7BA8 bits 16 / 24, TW / TH from the sizes' top bits), TEX0 high (TH's high bits) and no levels.
//     Any other raster takes parent's type byte.
//   - The pixels are the top raster's (parent + 0) plus y * stride + x * ((depth + 3) / 4) / 2; +8 from the top
//     raster, and the level view (+0x24 pixels, +0x28 / +0x2C size, +0x30 stride) is set to match. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x235C70, RasterSubRaster235C70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 3; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    const uint32_t raster = reg(ctx, 4), parent = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5));
    setReg64(ctx, 17, reg64(ctx, 4));
    const uint32_t offset = g.ld32(0x6B416Cu);
    const uint32_t record = raster + offset, parentRecord = parent + offset;
    const uint32_t top = g.ld32(parent);
    s(2, top);
    auto ld16s = [&](uint32_t a) { return static_cast<int32_t>(static_cast<int16_t>(g.ld16(a))); };
    auto highestBit = [&](uint32_t x) { return call(rdram, ctx, runtime, 0x230310u, {x}); };

    if ((g.ld8(raster + 0x20u) & 7u) == 4u)
    {
        const uint8_t flags = g.ld8(record + 0x36u) & 0xFEu;
        g.st8(record + 0x36u, flags);
        g.st8(record + 0x36u, (g.ld8(parentRecord + 0x36u) & 2u) ? static_cast<uint8_t>(flags | 2u) : static_cast<uint8_t>(flags & 0xFDu));
    }
    if ((g.ld8(parentRecord + 0x36u) & 2u) != 0)
    {
        if ((g.ld32(raster + 0x1Cu) & 0x70015u) != 0) // not on a swizzle block
            return finish(0);
        g.st8(record + 0x36u, g.ld8(record + 0x36u) | 2u);
    }
    g.st8(raster + 0x23u, g.ld8(parent + 0x23u));
    g.st32(raster + 0x18u, g.ld32(parent + 0x18u));
    g.st32(raster + 0x14u, g.ld32(parent + 0x14u));
    const uint8_t parentType = g.ld8(parent + 0x20u);
    if ((parentType & 7u) == 2u && (g.ld8(raster + 0x20u) & 7u) == 5u)
    {
        // x down to a multiple of 64
        const uint32_t x = g.ld16(raster + 0x1Cu), dx = x & 0x3Fu;
        g.st8(raster + 0x20u, static_cast<uint8_t>(parentType | 0x80u));
        g.st32(raster + 0xCu, g.ld32(raster + 0xCu) + dx);
        g.st16(raster + 0x1Cu, static_cast<uint16_t>(x - dx));
        auto roundSize = [&](uint32_t at) // a size that is not a power of two: its top bit, doubled
        {
            const uint32_t bit = highestBit(g.ld32(at));
            const uint32_t size = g.ld32(at), rest = size & ((1u << (bit & 31u)) - 1u);
            if (rest != 0)
                g.st32(at, (size - rest) << 1);
        };
        auto cut = [&](uint32_t posAt, uint32_t sizeAt, uint32_t parentSizeAt) // a window past parent's edge
        {
            const int32_t pos = ld16s(posAt);
            const int32_t over = static_cast<int32_t>(static_cast<uint32_t>(pos) + g.ld32(sizeAt) - g.ld32(parentSizeAt));
            if (over > 0 && over < pos)
                g.st16(posAt, static_cast<uint16_t>(g.ld16(posAt) - static_cast<uint32_t>(over)));
        };
        roundSize(raster + 0xCu);
        cut(raster + 0x1Cu, raster + 0xCu, parent + 0xCu);
        // y down to a multiple of 0x140 / (stride >> 8)
        const int32_t strideHi = static_cast<int32_t>(g.ld32(parent + 0x18u)) >> 8;
        const uint32_t dy = static_cast<uint32_t>(ld16s(raster + 0x1Eu)) & static_cast<uint32_t>(0x140 / strideHi - 1);
        g.st16(raster + 0x1Eu, static_cast<uint16_t>(g.ld16(raster + 0x1Eu) - dy));
        g.st32(raster + 0x10u, g.ld32(raster + 0x10u) + dy);
        roundSize(raster + 0x10u);
        cut(raster + 0x1Eu, raster + 0x10u, parent + 0x10u);

        // the record's TEX0
        const int32_t rowsHi = ld16s(raster + 0x1Eu) * (static_cast<int32_t>(g.ld32(parent + 0x18u)) >> 8);
        s(0, record);
        const uint32_t gp = reg(ctx, 28);
        uint32_t tex0 = static_cast<uint32_t>(rowsHi + static_cast<int32_t>((g.ld16(raster + 0x1Cu) & 0xFFFu) >> 1)) & 0x1FFu;
        g.st32(record + 8u, tex0);
        tex0 |= (static_cast<uint32_t>(static_cast<int64_t>(ld<uint64_t>(rdram, gp - 0x7BA8u)) >> 16) & 0x3Fu) << 14;
        g.st32(record + 8u, tex0);
        tex0 |= (static_cast<uint32_t>(static_cast<int64_t>(ld<uint64_t>(rdram, gp - 0x7BA8u)) >> 24) & 0x3Fu) << 20;
        g.st32(record + 8u, tex0);
        const uint32_t tw = highestBit(g.ld32(raster + 0xCu));
        g.st32(record + 0xCu, 0);
        g.st32(record + 8u, g.ld32(record + 8u) | ((tw & 0xFu) << 26));
        const uint32_t th = highestBit(g.ld32(raster + 0x10u));
        g.st32(record + 8u, g.ld32(record + 8u) | (th << 30));
        const uint32_t th2 = highestBit(g.ld32(raster + 0x10u));
        g.st8(record + 0x16u, 0);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | static_cast<uint32_t>(static_cast<int32_t>(th2 & 0xFu) >> 2));
    }
    else
        g.st8(raster + 0x20u, parentType);

    // the window into the top raster's pixels
    const int32_t bytesX = (static_cast<int32_t>(g.ld32(top + 0x14u)) + 3) >> 2;
    const uint32_t pixels = g.ld32(top + 4u) + g.ld32(top + 0x18u) * static_cast<uint32_t>(ld16s(raster + 0x1Eu)) +
                            static_cast<uint32_t>((ld16s(raster + 0x1Cu) * bytesX) >> 1);
    g.st32(raster + 4u, pixels);
    g.st32(raster + 0x30u, g.ld32(raster + 0x18u));
    g.st32(raster + 8u, g.ld32(top + 8u));
    g.st32(raster + 0x24u, pixels);
    g.st32(raster + 0x28u, g.ld32(raster + 0xCu));
    g.st32(raster + 0x2Cu, g.ld32(raster + 0x10u));
    finish(1);
}
