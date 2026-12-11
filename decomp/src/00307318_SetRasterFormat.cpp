// 0x307318 SetRasterFormat (raster, x): prepares the raster's data (0x307140(data, raster), 0x307200(data), 0x307208(raster), 0x307218(data, x),
// 0x307258(data, &depth) with data = raster->+8); then from the format flags (raster->+0xC, first word) picks its type
// (+0x29) and flags (+0x28, from the byte at 0x6B3550): bit 0 or bit 4 = 4, no low byte or bit 1 = 3 (| 4), bit 3 = 2
// (| 0x10), else 1 or 6 for bit 5 (| 0x14); flag 2 too unless depth is 2; +0x2A = 1; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x307318, SetRasterFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t raster = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t data = g.ld32(raster + 8), depthAt = frame.at(0);
    jal(rdram, ctx, runtime, 0x307140u, {data, raster});
    jal(rdram, ctx, runtime, 0x307200u, {data});
    jal(rdram, ctx, runtime, 0x307208u, {raster});
    jal(rdram, ctx, runtime, 0x307218u, {data, x});
    jal(rdram, ctx, runtime, 0x307258u, {data, depthAt});
    const uint32_t format = g.ld32(g.ld32(raster + 0xC));
    const int32_t depth = static_cast<int32_t>(g.ld32(depthAt));
    const uint8_t base = g.ld8(0x6B3550u);
    uint8_t type, flags;
    if (format & 1)
    {
        type = 4;
        flags = base;
    }
    else if ((format & 0xFF) == 0 || (format & 2))
    {
        type = 3;
        flags = base | 4;
    }
    else if (format & 0x10)
    {
        type = 4;
        flags = base;
    }
    else if (format & 8)
    {
        type = 2;
        flags = base | 0x10;
    }
    else
    {
        type = (format & 0x20) ? 6 : 1;
        flags = base | 0x14;
    }
    g.st8(raster + 0x29, type);
    g.st8(raster + 0x28, flags);
    if (depth != 2)
        g.st8(raster + 0x28, g.ld8(raster + 0x28) | 2);
    g.st8(raster + 0x2A, 1);
    ret(ctx, 1);
}
