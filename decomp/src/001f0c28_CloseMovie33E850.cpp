// 0x1F0C28 CloseMovie33E850(): with m = the object at 0x33E850 (nothing to do without one): waits until the word at
// 0x33E854 is set (by an interrupt handler), then 0x321D58(2); 0x294DC0(0, 0) with 0x33E850 = 0; 0x321020(2, m+0xC
// word); the function in the word at 0x7310D4 (RwEngineInstance) with m+0x10 word; 0x1D8810(1); 0x247860(m+0x1C
// word); 0x2022E0(m) (frees it); 0x33E850 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F0C28, CloseMovie33E850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = g.ld32(0x33E850u);
    if (m == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, 0x340000u);
    while (g.ld32(0x33E854u) == 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    call(rdram, ctx, runtime, 0x321D58u, {2u});
    g.st32(0x33E850u, 0);
    call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
    call(rdram, ctx, runtime, 0x321020u, {2u, g.ld32(m + 0xCu)});
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 3, 0x730FC8u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(m + 0x10u)});
    call(rdram, ctx, runtime, 0x1D8810u, {1u});
    call(rdram, ctx, runtime, 0x247860u, {g.ld32(m + 0x1Cu)});
    call(rdram, ctx, runtime, 0x2022E0u, {m});
    g.st32(0x33E850u, 0);
    retVoid(ctx);
}
