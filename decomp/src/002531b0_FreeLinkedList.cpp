// 0x2531B0 FreeLinkedList(head): pops every node off the list at *head (next pointer at +0xC) and frees it with the
// engine's free hook (0x7310D4). v0 is left as the last free's result, or 0x730000 when the list was empty.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2531B0, FreeLinkedList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t head = arg(ctx, 0);
    if (g.ld32(head) == 0)
        return ret(ctx, 0x730000);
    while (g.ld32(head) != 0)
    {
        const uint32_t node = g.ld32(head);
        const uint32_t next = g.ld32(node + 0xC);
        g.st32(head, next);
        setReg(ctx, 3, next);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {node});
    }
    setReg(ctx, 3, 0);
    ctx->pc = reg(ctx, 31);
}
