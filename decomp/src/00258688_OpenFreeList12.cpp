// 0x258688 OpenFreeList12(): creates the module's free list of 12-byte entries (50 per block, 4-byte aligned, hint
// 0x40502) with 0x24C310 RwFreeListCreate and keeps it in the word at gp-0x7A10. Returns whether it was created.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x258688, OpenFreeList12, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24C310u, {12, 50, 4, 0x40502u});
    const uint64_t freeList = reg64(ctx, 2);
    g.st32(reg(ctx, 28) - 0x7A10u, static_cast<uint32_t>(freeList));
    ret(ctx, freeList != 0 ? 1 : 0);
}
