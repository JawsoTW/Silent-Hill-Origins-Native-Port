// 0x202350 OperatorDeleteArray(p): nothing for 0; p goes back to the first pool that owns it (0x202B60(word 0x5C0270, p), then
// 0x203170(word 0x5C0274, p), each only when that pool exists, stopping at the first non-zero answer), else to
// free (0x315218).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202350, OperatorDeleteArray, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    if (p == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t smallPool = ld32(rdram, 0x5C0270u);
    setReg(ctx, 2, 0x5C0000u);
    if (smallPool != 0 && call(rdram, ctx, runtime, 0x202B60u, {smallPool, p}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bigPool = ld32(rdram, 0x5C0274u);
    setReg(ctx, 2, 0x5C0000u);
    if (bigPool != 0 && call(rdram, ctx, runtime, 0x203170u, {bigPool, p}) != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x315218u, {p});
    retVoid(ctx);
}
