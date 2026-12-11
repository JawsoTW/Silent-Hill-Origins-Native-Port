// 0x101AA8 Entry64AtF0(obj, i): list = obj->+0xF0: 0 when i (all 64 bits, unsigned) is not below
// list->+4; else 0x2506A0(list, i) + i * 64
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101AA8, Entry64AtF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t list = g.ld32(obj + 0xF0);
    if (reg64(ctx, 5) >= sext(g.ld32(list + 4)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = call(rdram, ctx, runtime, 0x2506A0u, {list}); // i (a1) as it came
    ret(ctx, base + (i << 6));
}
