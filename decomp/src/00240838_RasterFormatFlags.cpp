// 0x240838 RasterFormatFlags(raster): picks raster format flags. kind = 0x24F7B0(); fills a stack info block with
// 0x225908(&info, 0x225950()). Start from 0x500, or 0x100 when info +8 is 16 and kind is not 3. Then OR in 0x4000
// for depth (raster +0xC) 4 or 0x2000 for depth 8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x240838, RasterFormatFlags, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint32_t raster = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24F7B0u);
    const uint64_t kind = reg64(ctx, 2);
    const uint32_t mode = call(rdram, ctx, runtime, 0x225950u);
    const uint32_t info = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x225908u, {info, mode});
    uint32_t flags = 0x500;
    if (g.ld32(info + 8) == 0x10 && (kind ^ 3) != 0)
        flags = 0x100;
    const uint32_t depth = g.ld32(raster + 0xC);
    if (depth == 4)
        flags |= 0x4000;
    else if (depth == 8)
        flags |= 0x2000;
    setReg(ctx, 5, flags);
    ret(ctx, flags);
}
