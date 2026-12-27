// 0x2D56E0 StartWorldScratchTop(): the word at gp-0x74F4 = 0x70000000 (the scratchpad address); returns it.
#include "ps2x_decomp.h"
#include "ps2x_work_12409.h" // port 12409

PS2X_DECOMP(0x2D56E0, StartWorldScratchTop, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t top = ps2x_work_12409::worldScratchTop(); // port 12409: 0 = the heap (was the scratchpad 0x70000000)
    g.st32(gp - 0x74F4, top);
    ret(ctx, top);
}
