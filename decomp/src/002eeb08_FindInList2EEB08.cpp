// 0x2EEB08 FindInList2EEB08 (list, key): walks the pointer array of list +4 (0x24A5D0 gives its start, 0x24A5D8 its end) and returns the first
// entry e for which the matcher at 0x730FC8 +0xE8, called with (list's +0 -> +0x20 hook(e), key), answers 0;
// returns 0 when none does
#include "decomp_d.h"

PS2X_DECOMP(0x2EEB08, FindInList2EEB08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t hook = g.ld32(g.ld32(list) + 0x20);
    const uint32_t end = jal(rdram, ctx, runtime, 0x24A5D8u, {g.ld32(list + 4)});
    uint32_t at = jal(rdram, ctx, runtime, 0x24A5D0u, {g.ld32(list + 4)});
    for (; at != end; at += 4)
    {
        const uint32_t entry = g.ld32(at);
        const uint32_t v = jal(rdram, ctx, runtime, hook, {entry});
        jal(rdram, ctx, runtime, g.ld32(0x730FC8u + 0xE8), {v, key});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, entry);
            return;
        }
    }
    ret(ctx, 0);
}
