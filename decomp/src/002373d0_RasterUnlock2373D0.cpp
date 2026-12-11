// 0x2373D0 RasterUnlock2373D0(unused, raster) (ends a raster lock): with no lock bits (+0x22 & 6) returns 0.
// Camera-like types 1, 2 and 5 (+0x20 & 7) only write their pixels back from the cache (0x321B90(pixels,
// pixels + w * h * depth / 8 + 0x7F), the division rounding toward zero). Textures (type 0, record at
// raster + *(0x6B416C); other types use gp - 0x6F04 for the offset) with pixels: a PSMT8 raster sent as 32-bit
// (record +0x36 bit 1) or a PSMT4 one sent as 16-bit (bit 2), of stride >= 16 and without +0x22 bit 5, is swizzled
// into the GS order again (0x236650 / 0x2368B8), then written back. The locked level's view is undone: width,
// height, stride and pixels come back from +0x28 / +0x2C / +0x30 / +0x24 (a prebuilt one's pixels from its chain's
// +4, plus 0x50). Last the lock bits (+0x22 & ~0x26) are cleared, and a raster whose +0x20 word has all of
// 0x90040000 tells its device (0x22B298(raster, 0)). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2373D0, RasterUnlock2373D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t raster = reg(ctx, 5);
    auto writeBack = [&](uint32_t pixels)
    {
        const int32_t bitsTotal = static_cast<int32_t>(g.ld32(raster + 0xCu) * g.ld32(raster + 0x10u) * g.ld32(raster + 0x14u));
        return pixels + static_cast<uint32_t>(bitsTotal / 8) + 0x7Fu;
    };

    if ((g.ld8(raster + 0x22u) & 6u) == 0)
        return ret(ctx, 0);
    const uint32_t type = g.ld8(raster + 0x20u) & 7u;
    if (type == 1u || type == 2u || type == 5u)
    {
        const uint32_t pixels = g.ld32(raster + 4u);
        setReg(ctx, 7, pixels);
        if (pixels != 0)
        {
            setReg(ctx, 6, g.ld32(raster + 0x10u));
            call(rdram, ctx, runtime, 0x321B90u, {pixels, writeBack(pixels)});
        }
    }
    else
    {
        const uint32_t offset = type == 0 ? g.ld32(0x6B416Cu) : g.ld32(reg(ctx, 28) - 0x6F04u);
        const uint32_t record = raster + offset;
        if (g.ld32(raster + 4u) != 0)
        {
            const uint8_t flags = g.ld8(record + 0x36u);
            const uint32_t psm = (g.ld32(record + 8u) >> 20) & 0x3Fu;
            auto swizzleable = [&]()
            {
                return static_cast<int32_t>(g.ld32(raster + 0x18u)) >= 0x10 && (g.ld8(raster + 0x22u) & 0x20u) == 0;
            };
            if ((flags & 2u) != 0 && psm == 0x13u && swizzleable())
                call(rdram, ctx, runtime, 0x236650u, {raster});
            else if ((flags & 4u) != 0 && ((g.ld32(record + 8u) >> 20) & 0x3Fu) == 0x14u && swizzleable())
                call(rdram, ctx, runtime, 0x2368B8u, {raster});
            const int32_t bitsTotal = static_cast<int32_t>(g.ld32(raster + 0xCu) * g.ld32(raster + 0x10u) * g.ld32(raster + 0x14u));
            const uint32_t pixels = g.ld32(raster + 4u);
            setReg(ctx, 6, bitsTotal >= 0 ? 1u : 0u);
            setReg(ctx, 7, g.ld32(raster + 0x14u));
            call(rdram, ctx, runtime, 0x321B90u, {pixels, pixels + static_cast<uint32_t>(bitsTotal / 8) + 0x7Fu});
        }
        const uint32_t w = g.ld32(raster + 0x28u), h = g.ld32(raster + 0x2Cu);
        const uint32_t stride = g.ld32(raster + 0x30u), pixels = g.ld32(raster + 0x24u);
        g.st32(raster + 0xCu, w);
        g.st32(raster + 0x10u, h);
        g.st32(raster + 0x18u, stride);
        g.st32(raster + 4u, pixels);
        if ((g.ld8(record + 0x36u) & 1u) != 0) // a prebuilt chain: the pixels follow its header
            g.st32(raster + 4u, g.ld32(pixels + 4u) + 0x50u);
    }
    const uint8_t lockBits = static_cast<uint8_t>(g.ld8(raster + 0x22u) & 0xD9u);
    if ((g.ld32(raster + 0x20u) & 0x90040000u) == 0x90040000u)
    {
        g.st8(raster + 0x22u, lockBits);
        call(rdram, ctx, runtime, 0x22B298u, {raster, 0});
    }
    else
        g.st8(raster + 0x22u, lockBits);
    ret(ctx, 1);
}
