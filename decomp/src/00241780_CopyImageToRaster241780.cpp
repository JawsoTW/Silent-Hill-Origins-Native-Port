// 0x241780 CopyImageToRaster241780(raster, image): copies an image's pixels into a locked raster by the raster's
// palette type (byte +0x23 & 0x60). PAL4 (0x40): a 4-bit image is packed two pixels a byte (0x241448(raster)
// first; the nibble order follows the raster's x offset at +0x1C), an 8- or 32-bit image goes to 0x2416A0(raster,
// image). PAL8 (0x20): a 4- or 8-bit image is copied row by row (0x241448, then 0x1D7F70 per row), a 32-bit one
// goes to 0x2416A0. Rows advance by the image stride (+0x10) and the raster stride (+0x18). Returns 1, 0x2416A0's
// result, or 0 for any other type / depth.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x241780, CopyImageToRaster241780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t raster = arg(ctx, 0), image = arg(ctx, 1);
    const uint32_t type = g.ld8(raster + 0x23u) & 0x60u;
    const uint32_t palette = g.ld32(image + 0x18u);
    uint32_t to = g.ld32(raster + 4u);
    uint32_t from = g.ld32(image + 0x14u);
    setReg(ctx, 5, palette);
    setReg64(ctx, 6, 0x20u);

    auto other = [&]() { return (static_cast<void>(call(rdram, ctx, runtime, 0x2416A0u, {raster, image})), retVoid(ctx)); };
    auto copyRows = [&]()
    {
        call(rdram, ctx, runtime, 0x241448u, {raster});
        for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(image + 8u)); ++row)
        {
            call(rdram, ctx, runtime, 0x1D7F70u, {to, from, g.ld32(image + 4u)});
            from += g.ld32(image + 0x10u);
            to += g.ld32(raster + 0x18u);
        }
        return ret(ctx, 1);
    };
    const int32_t depth = static_cast<int32_t>(g.ld32(image + 0xCu));

    if (type == 0x20u)
    {
        if (depth == 8 || depth == 4)
            return copyRows();
        if (depth == 0x20)
            return other();
        return ret(ctx, 0);
    }
    if (type != 0x40u)
        return ret(ctx, 0);
    if (depth == 8 || depth == 0x20)
        return other();
    if (depth != 4)
        return ret(ctx, 0);

    call(rdram, ctx, runtime, 0x241448u, {raster});
    for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(image + 8u)); ++row)
    {
        uint32_t out = to, in = from;
        for (int32_t x = 0; x < static_cast<int32_t>(g.ld32(image + 4u)); ++x, ++in)
        {
            const uint32_t phase = static_cast<uint32_t>(x) + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(raster + 0x1Cu))));
            const uint32_t old = g.ld8(out);
            if (phase & 1u)
            {
                g.st8(out, static_cast<uint8_t>(old & 0xFu));
                g.st8(out, static_cast<uint8_t>((old & 0xFu) | ((g.ld8(in) & 0xFu) << 4)));
                ++out;
            }
            else
            {
                g.st8(out, static_cast<uint8_t>(old & 0xF0u));
                g.st8(out, static_cast<uint8_t>((old & 0xF0u) | (g.ld8(in) & 0xFu)));
            }
        }
        from += g.ld32(image + 0x10u);
        to += g.ld32(raster + 0x18u);
    }
    return ret(ctx, 1);
}
