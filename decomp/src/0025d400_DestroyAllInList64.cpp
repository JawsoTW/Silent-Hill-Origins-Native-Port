// 0x25D400 DestroyAllInList64(owner): walks the circular list whose head is at owner+0x64 and destroys each entry
// (0x25D378 on the entry, whose link is at +0xC), reading the next link before each call.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D400, DestroyAllInList64, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t head = arg(ctx, 0) + 0x64u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        call(rdram, ctx, runtime, 0x25D378u, {link - 0xCu});
        link = next;
    }
    ctx->pc = reg(ctx, 31);
}
