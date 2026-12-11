// 0x2392D0 CheckVideoMode2392D0() (the PS2 video setup check): checks the display description at 0x703C90 and returns 1
// when it can be used, else 0. Fields: +0x00 / +0x04 width / height and +0x08 depth (16 or 32) of the first frame buffer,
// +0x18 / +0x1C / +0x20 the same for the second, +0x14 / +0x2C their pixel formats (0 = pick: 0x100 for 16-bit, 0x500
// for 32-bit, written back), +0x30 / +0x31 buffer counts (1 or 2 each), +0x32 the video mode (0 = pick from the
// height +0x1C: 0xE0 / 0x1C0 -> 2, 0x100 / 0x200 -> 3, 0x1E0 -> 0x50, written back; anything else fails; a mode given
// must be 2, 3 or 0x50), +0x33 a flag that also needs +0x30 (as a halfword) to be 0x202 and the second buffer to be no
// smaller than the first. Each buffer's size is its width rounded up to 64 times its height rounded up to 64 (16-bit)
// or 32 (32-bit), times 2 or 4 bytes; the depth buffer uses the first buffer's size with the depth at gp-0x7B34. Without
// the flag, count1 * size1 + count2 * size2 + depth must fit in 4 MB (0x400000), with it size1 * count1 + depth.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2392D0, CheckVideoMode2392D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t d = 0x703C90u;
    auto fail = [&]() { ret(ctx, 0); };

    if (g.ld8(d + 0x32u) == 0) // pick the video mode from the second buffer's height
    {
        const uint32_t height = g.ld32(d + 0x1Cu);
        uint8_t mode;
        if (height == 0x1E0u)
            mode = 0x50;
        else if (height == 0x100u || height == 0x200u)
            mode = 3;
        else if (height == 0xE0u || height == 0x1C0u)
            mode = 2;
        else
            return fail();
        g.st8(d + 0x32u, mode);
    }
    const uint8_t mode = g.ld8(d + 0x32u);
    if (mode != 2 && mode != 0x50 && mode != 3)
        return fail();
    if (g.ld8(d + 0x33u) != 0 && g.ld16(d + 0x30u) != 0x202u)
        return fail();
    if (static_cast<uint8_t>(g.ld8(d + 0x30u) - 1u) >= 2u || static_cast<uint8_t>(g.ld8(d + 0x31u) - 1u) >= 2u)
        return fail();
    const uint32_t depth1 = g.ld32(d + 0x08u);
    if (depth1 != 0x10u && depth1 != 0x20u)
        return fail();
    const uint32_t depth2 = g.ld32(d + 0x20u);
    if (depth2 != 0x10u && depth2 != 0x20u)
        return fail();

    // bytes for a buffer: width rounded up to 64, height rounded up to 64 (16-bit) or 32 (32-bit), 2 or 4 per pixel
    auto bufferSize = [](uint32_t width, uint32_t height, uint32_t depth)
    {
        const uint32_t w = (width + 0x3Fu) & ~0x3Fu;
        const uint32_t h = depth == 0x10u ? (height + 0x3Fu) & ~0x3Fu : (height + 0x1Fu) & ~0x1Fu;
        return (w * h) << (depth == 0x10u ? 1 : 2);
    };
    const uint32_t size1 = bufferSize(g.ld32(d + 0x00u), g.ld32(d + 0x04u), g.ld32(d + 0x08u));
    const uint32_t size2 = bufferSize(g.ld32(d + 0x18u), g.ld32(d + 0x1Cu), g.ld32(d + 0x20u));
    const uint32_t sizeZ = bufferSize(g.ld32(d + 0x00u), g.ld32(d + 0x04u), g.ld32(reg(ctx, 28) - 0x7B34u));
    if (g.ld8(d + 0x33u) != 0 && size1 < size2)
        return fail();

    // pixel formats: 0 picks one for the depth; a given one must be 0x100 for 16-bit or 0x500 for 32-bit
    auto format = [&](uint32_t at, uint32_t depthAt) -> bool
    {
        const uint32_t psm = g.ld32(d + at);
        if (psm == 0)
        {
            g.st32(d + at, g.ld32(d + depthAt) == 0x10u ? 0x100u : 0x500u);
            return true;
        }
        const uint32_t depth = g.ld32(d + depthAt);
        if (depth == 0x10u && psm != 0x100u)
            return false;
        if (depth == 0x20u && psm != 0x500u)
            return false;
        return true;
    };
    if (!format(0x14u, 0x08u) || !format(0x2Cu, 0x20u))
        return fail();

    const uint32_t first = size1 * g.ld8(d + 0x30u);
    uint32_t total;
    if (g.ld8(d + 0x33u) == 0)
        total = size2 * g.ld8(d + 0x31u) + first + sizeZ;
    else
        total = first + sizeZ;
    if (total > 0x400000u)
        return fail();
    ret(ctx, 1);
}
