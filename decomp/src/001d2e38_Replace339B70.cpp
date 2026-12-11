// 0x1D2E38 Replace339B70(p, n): if the word at 0x339B70 is set, 0x2022E0(it) (frees it); then 0x339B70 = p and
// 0x339B74 = n. v0 is left as 0x340000 (as the game's code leaves it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2E38, Replace339B70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t old = g.ld32(0x339B70u);
    setReg(ctx, 4, old);
    if (old != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    g.st32(0x339B70u, p);
    g.st32(0x339B74u, n);
    ret(ctx, 0x340000u);
}
