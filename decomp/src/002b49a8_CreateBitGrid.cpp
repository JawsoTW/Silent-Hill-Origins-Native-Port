// 0x2B49A8 CreateBitGrid (width, height): words = (width * height + 31) / 32; allocates words + 3 words (hook 0x7310DC:
// count, 4 bytes each, tag 0x30900) and fills the header {width, height, words}; returns it (not checked for 0)
#include "decomp_d.h"

PS2X_DECOMP(0x2B49A8, CreateBitGrid, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t width = arg(ctx, 0), height = arg(ctx, 1);
    const uint32_t words = (width * height + 0x1F) >> 5;
    const uint32_t grid = jal(rdram, ctx, runtime, g.ld32(kAllocTagged), {words + 3, 4u, 0x30900u});
    g.st32(grid + 0, width);
    g.st32(grid + 4, height);
    g.st32(grid + 8, words);
    ret(ctx, grid);
}
