// 0x1FE170 DecRefAndChain(obj): nothing for a null obj (whole register; v0 untouched); if obj+0x50 is 0 returns -1;
// else obj+0x50 -= 1 and, if obj+0xC is set, 0x2049A0(it) (its result), else returns the new count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE170, DecRefAndChain, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return retVoid(ctx);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t c = g.ld32(obj + 0x50u);
    const uint32_t n = c - 1u;
    setReg(ctx, 2, n);
    if (c == 0)
        return retVoid(ctx);
    const uint32_t next = g.ld32(obj + 0xCu);
    g.st32(obj + 0x50u, n);
    if (next != 0)
        call(rdram, ctx, runtime, 0x2049A0u, {next});
    retVoid(ctx);
}
