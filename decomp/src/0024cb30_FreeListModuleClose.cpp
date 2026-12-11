// 0x24CB30 FreeListModuleClose() (RenderWare memory module): 0x24C0F8 destroys every free list still on the global
// list (0x6B3F68) and the module's own one (gp-0x7AC0). Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24CB30, FreeListModuleClose, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x24C0F8u);
    ctx->pc = reg(ctx, 31);
}
