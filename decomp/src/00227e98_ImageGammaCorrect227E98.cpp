// 0x227E98 ImageGammaCorrect227E98(image) (RwImageGammaCorrect): runs the gamma table over the image's colours
// (0x226D30(dst, src, count)): the palette (1 << depth entries) of a 4- or 8-bit image, each row (width pixels,
// +0x10 stride) of a 32-bit one, and sets flag 2 (gamma corrected). No palette / pixels reports error 0x80000016,
// another depth 0x80000008; both give NULL.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x227E98, ImageGammaCorrect227E98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t image = arg(ctx, 0), depth = g.ld32(image + 0xCu);
    auto fail = [&](uint32_t code, uint32_t v0)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, v0);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    if (depth == 4 || depth == 8)
    {
        const uint32_t palette = g.ld32(image + 0x18u), count = 1u << (g.ld32(image + 0xCu) & 31u);
        if (palette == 0)
        {
            setReg(ctx, 6, count);
            return fail(0x80000016u, g.ld32(image + 0xCu));
        }
        call(rdram, ctx, runtime, 0x226D30u, {palette, palette, count});
    }
    else if (depth == 32)
    {
        uint32_t row = g.ld32(image + 0x14u);
        const uint32_t width = g.ld32(image + 4u);
        const int32_t height = static_cast<int32_t>(g.ld32(image + 8u));
        if (row == 0)
            return fail(0x80000016u, 1);
        for (int32_t y = height; y > 0; --y)
        {
            call(rdram, ctx, runtime, 0x226D30u, {row, row, width});
            row += g.ld32(image + 0x10u);
        }
    }
    else
        return fail(0x80000008u, 1);
    g.st32(image, g.ld32(image) | 2u);
    return ret(ctx, image);
}
