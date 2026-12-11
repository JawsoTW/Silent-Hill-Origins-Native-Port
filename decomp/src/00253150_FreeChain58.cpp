// 0x253150 FreeChain58(head): frees every block on the chain starting at *head (next link at +0x58) with RwFree,
// taking each off the front first, until *head is NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x253150, FreeChain58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t head = arg(ctx, 0);
    setReg(ctx, 2, 0x730000u);
    while (g.ld32(head) != 0)
    {
        const uint32_t block = g.ld32(head);
        g.st32(head, g.ld32(block + 0x58u));
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree, {block});
    }
    ctx->pc = reg(ctx, 31);
}
