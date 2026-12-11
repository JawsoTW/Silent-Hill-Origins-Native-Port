// 0x13D5B8 Show_13D5B8(obj, x): when x is set and the word at x->+0x7C (a pointer) is set and nonzero:
// func_199548 (0x199548)(*0x338BC4, that word, obj->+0xF4, -1, 1 when obj->+0x178 is set, else 7), then
// func_2ACEE0 (0x2ACEE0)(obj->+0xF4->+0x24, obj->+0xF4, 5 when obj->+0x190 is set, else 1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D5B8, Show_13D5B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t mgr = g.ld32(0x338BC4u);
    setReg(ctx, 2, 0x340000u);
    if (x == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t p = g.ld32(static_cast<uint32_t>(x) + 0x7C);
    const uint32_t w = p != 0 ? g.ld32(p) : 0u;
    if (w == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mode = g.ld32(obj + 0x178) != 0 ? 1u : 7u;
    call(rdram, ctx, runtime, 0x199548u, {mgr, w, g.ld32(obj + 0xF4), 0xFFFFFFFFu, mode});
    const uint32_t item = g.ld32(obj + 0xF4);
    const uint32_t how = g.ld32(obj + 0x190) != 0 ? 5u : 1u;
    call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(g.ld32(obj + 0xF4) + 0x24), item, how});
    retVoid(ctx);
}
