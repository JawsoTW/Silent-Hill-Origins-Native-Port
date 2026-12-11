// 0x24C0F8 FreeListDestroyAll() (RenderWare memory module close): destroys (0x24C418 RwFreeListDestroy) every free
// list still on the global list (head at 0x6B3F68; each free list's link is at +0x1C), then the module's own free list
// at gp-0x7AC0, and clears gp-0x7AC0 and gp-0x7AC4. Returns what the last destroy returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24C0F8, FreeListDestroyAll, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = 0x6B3F68u;
    for (uint32_t link = g.ld32(list); link != list; link = g.ld32(list))
        call(rdram, ctx, runtime, 0x24C418u, {link - 0x1C});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(reg(ctx, 28) - 0x7AC0u)});
    g.st32(reg(ctx, 28) - 0x7AC0u, 0);
    g.st32(reg(ctx, 28) - 0x7AC4u, 0);
    ctx->pc = reg(ctx, 31);
}
