// 0x227C30 ConvertImagePixels227C30(dst, src): copies src's pixels into dst by the pair of depths
// (src depth << 8 | dst depth, depths at +0xC): 8->8, 4->4 and 32->32 do nothing; 4->8 copies each row
// (width = dst+4 bytes, 0x1D7F70) for the dst height (+8) rows; 8->32 and 4->32 look each source byte up in src's
// palette (+0x18) and write the 32-bit colour (byte by byte, any alignment). Rows advance by the strides at +0x10.
// Returns 1; any other pair (also 4->32 written as 0x2004, 8->32 as 0x2008) reports error 0x80000009
// (0x24A120 / 0x24A068) and returns 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x227C30, ConvertImagePixels227C30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t depths = (g.ld32(src + 0xCu) << 8) | g.ld32(dst + 0xCu);
    const uint32_t palette = g.ld32(src + 0x18u);
    const int32_t width = static_cast<int32_t>(g.ld32(dst + 4u));
    const int32_t height = static_cast<int32_t>(g.ld32(dst + 8u));
    uint32_t from = g.ld32(src + 0x14u);
    uint32_t to = g.ld32(dst + 0x14u);
    setReg(ctx, 7, static_cast<uint32_t>(height));
    setReg(ctx, 8, palette);

    uint32_t result = 1;
    switch (depths)
    {
    case 0x808:
    case 0x404:
    case 0x2020:
        break;
    case 0x408:
        for (int32_t row = height; row > 0; --row)
        {
            call(rdram, ctx, runtime, 0x1D7F70u, {to, from, static_cast<uint32_t>(width)});
            from += g.ld32(src + 0x10u);
            to += g.ld32(dst + 0x10u);
        }
        break;
    case 0x820:
    case 0x420:
        for (int32_t row = 0; row < height; ++row)
        {
            for (int32_t x = 0; x < width; ++x)
                g.stu32(to + 4u * static_cast<uint32_t>(x), g.ldu32(palette + 4u * g.ld8(from + static_cast<uint32_t>(x))));
            from += g.ld32(src + 0x10u);
            to += g.ld32(dst + 0x10u);
        }
        break;
    default:
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000009u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        result = 0;
        break;
    }
    }
    return ret(ctx, result);
}
