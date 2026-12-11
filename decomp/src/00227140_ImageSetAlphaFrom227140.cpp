// 0x227140 ImageSetAlphaFrom227140(image, mask): image and mask must be the same size (else error 0x8000000A). A 4-
// or 8-bit image is first made 32-bit: a temporary copy (0x226DB0 / 0x226EC8 / 0x227DF8), the image's own pixels
// freed when it owns them (flag bit 0, 0x226FD8), depth +0xC = 32, new pixels (0x226EC8) and the copy converted
// back in (0x227DF8), the temporary freed (0x226FD8 / 0x226E58). Then every pixel's alpha byte is taken from the
// mask: a 4- or 8-bit mask through its palette (+0x18), a 32-bit one directly; rows of other depths are skipped.
// Returns the image, or 0 (error 0x80000009 for an image depth other than 4, 8 or 32, or a failed allocation).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x227140, ImageSetAlphaFrom227140, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t image = arg(ctx, 0), mask = arg(ctx, 1);

    auto fail = [&](uint32_t code)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    if (g.ld32(image + 4u) != g.ld32(mask + 4u) || g.ld32(image + 8u) != g.ld32(mask + 8u))
        return fail(0x8000000Au);

    const int32_t depth = static_cast<int32_t>(g.ld32(image + 0xCu));
    if (depth == 8 || depth == 4)
    {
        const uint32_t copy = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(image + 4u), g.ld32(image + 8u), g.ld32(image + 0xCu)});
        if (copy == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x226EC8u, {copy}) == 0)
        {
            call(rdram, ctx, runtime, 0x226E58u, {copy});
            return ret(ctx, 0);
        }
        call(rdram, ctx, runtime, 0x227DF8u, {copy, image});
        if (g.ld32(image) & 1u)
            call(rdram, ctx, runtime, 0x226FD8u, {image});
        g.st32(image + 0xCu, 0x20u);
        call(rdram, ctx, runtime, 0x226EC8u, {image});
        call(rdram, ctx, runtime, 0x227DF8u, {image, copy});
        call(rdram, ctx, runtime, 0x226FD8u, {copy});
        call(rdram, ctx, runtime, 0x226E58u, {copy});
    }
    else if (depth != 0x20)
        return fail(0x80000009u);

    uint32_t from = g.ld32(mask + 0x14u);
    const uint32_t palette = g.ld32(mask + 0x18u);
    uint32_t to = g.ld32(image + 0x14u);
    for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(image + 8u)); ++row)
    {
        const int32_t maskDepth = static_cast<int32_t>(g.ld32(mask + 0xCu));
        uint32_t out = to;
        if (maskDepth == 8 || maskDepth == 4)
        {
            uint32_t in = from;
            for (int32_t x = 0; x < static_cast<int32_t>(g.ld32(image + 4u)); ++x, ++in, out += 4u)
                g.st8(out + 3u, g.ld8(palette + 4u * g.ld8(in) + 3u));
        }
        else if (maskDepth == 0x20)
        {
            uint32_t in = from;
            for (int32_t x = 0; x < static_cast<int32_t>(g.ld32(image + 4u)); ++x, in += 4u, out += 4u)
                g.st8(out + 3u, g.ld8(in + 3u));
        }
        to += g.ld32(image + 0x10u);
        from += g.ld32(mask + 0x10u);
    }
    return ret(ctx, image);
}
