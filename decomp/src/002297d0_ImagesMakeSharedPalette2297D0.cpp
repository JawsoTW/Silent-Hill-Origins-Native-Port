// 0x2297D0 ImagesMakeSharedPalette2297D0(palette, keep, images, count, depth): gives count images one palette of
// 1 << depth entries. When every image already has a palette (+0x18) equal to the first one's (compared word by
// word), that palette is copied out (4 << first image's depth +0xC bytes) and 1 returned. Otherwise a quantizer
// on the stack (0x22D1C0, 0 = return 0) takes every image (0x22BEF0, weight 1.0), makes the palette (0x22CB00),
// and each image is replaced in the array by a new depth-bit image (0x226DB0 / 0x226EC8, matched by 0x22CDD0)
// using it; the old ones are destroyed (0x226E58) except keep. A failed image create returns 0 there; else the
// quantizer is freed (0x22D348) and 1 returned. The scan's "no match" marks the index 0x40 and then moves on,
// so it ends at 0x41 (a count of exactly 0x41 would count as a match, as in the game).
#include "ps2x_decomp.h"
#include <bit>
#include <cstring>

PS2X_DECOMP(0x2297D0, ImagesMakeSharedPalette2297D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40A0);
    std::memcpy(mem(rdram, frame.at(0x4080)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x4050)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x4040)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x4030)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x4020)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x4090)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x4070)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x4060)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x4010), reg64(ctx, 31));
    const uint32_t palette = arg(ctx, 0), keep = arg(ctx, 1), images = arg(ctx, 2);
    const int32_t count = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t depth = arg(ctx, 4);
    const uint32_t quantizer = frame.at(0);

    // the scan leaves a1-a3 / t0 / t1 as below; the quantizer calls see them (and fakes hash them in the tests)
    uint64_t a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9);
    if (g.ld32(g.ld32(images) + 0x18u) != 0)
    {
        const int32_t entries = static_cast<int32_t>(1u << (depth & 31u));
        t1 = static_cast<uint64_t>(static_cast<int64_t>(entries));
        int32_t i = 1;
        while (i < count)
        {
            const uint32_t first = g.ld32(g.ld32(images) + 0x18u);
            const uint32_t other = g.ld32(g.ld32(images + 4u * static_cast<uint32_t>(i)) + 0x18u);
            t0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(first)));
            a3 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(other)));
            if (first == 0 || other == 0)
            {
                i = 0x40;
                break;
            }
            int32_t j = 0;
            a2 = 0;
            for (; j < entries; ++j)
            {
                if (j > 0)
                    a1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(other + 4u * static_cast<uint32_t>(j))));
                if (g.ld32(first + 4u * static_cast<uint32_t>(j)) != g.ld32(other + 4u * static_cast<uint32_t>(j)))
                {
                    i = 0x40;
                    break;
                }
                a2 = static_cast<uint64_t>(j + 1);
            }
            ++i;
        }
        a2 = 4; // the delay slot of the final test sets up the copy's 4 << depth
        if (i == count)
        {
            const uint32_t image = g.ld32(images);
            const uint32_t bytes = static_cast<uint32_t>(4ull << (g.ld32(image + 0xCu) & 63u));
            call(rdram, ctx, runtime, 0x1D7F70u, {palette, g.ld32(image + 0x18u), bytes});
            return ret(ctx, 1);
        }
    }
    setReg64(ctx, 5, a1);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, t1);

    if (call(rdram, ctx, runtime, 0x22D1C0u, {quantizer}) == 0)
        return ret(ctx, 0);
    for (int32_t k = 0; k < count; ++k)
    {
        ctx->f[12] = std::bit_cast<float>(0x3F800000u);
        call(rdram, ctx, runtime, 0x22BEF0u, {quantizer, g.ld32(images + 4u * static_cast<uint32_t>(k))});
    }
    call(rdram, ctx, runtime, 0x22CB00u, {palette, 1u << (depth & 31u), quantizer});
    for (int32_t k = 0; k < count; ++k)
    {
        const uint32_t at = images + 4u * static_cast<uint32_t>(k);
        const uint32_t image = g.ld32(at);
        const uint32_t made = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(image + 4u), g.ld32(image + 8u), depth});
        if (made == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x226EC8u, {made});
        setReg(ctx, 8, quantizer);
        setReg(ctx, 9, image);
        call(rdram, ctx, runtime, 0x22CDD0u, {g.ld32(made + 0x14u), g.ld32(made + 0x10u), g.ld32(made + 0xCu), 0});
        g.st32(made + 0x18u, palette);
        g.st32(at, made);
        if (image != keep)
            call(rdram, ctx, runtime, 0x226E58u, {image});
    }
    call(rdram, ctx, runtime, 0x22D348u, {quantizer});
    return ret(ctx, 1);
}
