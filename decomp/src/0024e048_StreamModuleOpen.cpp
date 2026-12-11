// 0x24E048 StreamModuleOpen() (RenderWare, stream module start-up): creates the free list of streams (0x24C338:
// entries of 0x3C bytes, per-block count gp-0x7A90, alignment 4, pre-allocated block gp-0x7A8C, 0x704220, flags
// 0x40000) and keeps it at gp-0x70F8. Returns 1 (also clearing gp-0x7A94), or 0 if it could not be made.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24E048, StreamModuleOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t gp = reg(ctx, 28);
    call(rdram, ctx, runtime, 0x24C338u, {0x3Cu, g.ld32(gp - 0x7A90u), 4u, g.ld32(gp - 0x7A8Cu), 0x704220u, 0x40000u});
    const uint32_t freeList = reg(ctx, 2);
    g.st32(gp - 0x70F8u, freeList);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    g.st32(gp - 0x7A94u, 0);
    return ret(ctx, 1);
}
