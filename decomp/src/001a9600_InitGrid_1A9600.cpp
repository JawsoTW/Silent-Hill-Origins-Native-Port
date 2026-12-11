// 0x1A9600 InitGrid_1A9600(grid, width, rows, layers): width rounded up to whole words (w = width/4), cells = w*rows;
// grid {+0 data = 0x202490((cells + 4) * layers * 4, 2), +4 w, +8 rows, +0xC layers, +0x14 cells + 1, +0x18 0},
// then 0x1A9838(grid).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9600, InitGrid_1A9600, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0), rows = arg(ctx, 2), layers = arg(ctx, 3);
    uint32_t width = arg(ctx, 1);
    if (width & 3u)
        width = (width & 0xFFFFFFFCu) + 4u;
    const uint32_t w = width >> 2;
    const uint32_t cells = w * rows;
    const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {(layers * (cells + 4u)) << 2, 2});
    g.st32(grid + 4u, w);
    g.st32(grid + 8u, rows);
    g.st32(grid + 0xCu, layers);
    g.st32(grid + 0x18u, 0);
    g.st32(grid, data);
    g.st32(grid + 0x14u, cells + 1u);
    call(rdram, ctx, runtime, 0x1A9838u, {grid});
    retVoid(ctx);
}
