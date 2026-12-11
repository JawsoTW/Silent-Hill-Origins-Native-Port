// 0x1D8810 SetMode339DA0(mode): if mode is not the word at 0x339DA0 (whole register compare): mode 0 ->
// 0x22E120(0), 0x22E120(), 0x294DC0(0, 0), 0x23A4C8(); any other -> 0x294DC0(0, 0), 0x23A508(); then 0x339DA0 = mode.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8810, SetMode339DA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mode = reg64(ctx, 4);
    const uint32_t cur = g.ld32(0x339DA0u);
    setReg(ctx, 2, cur);
    setReg(ctx, 3, 0x340000u);
    if (mode == static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(cur))))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, 0);
    if (mode == 0)
    {
        call(rdram, ctx, runtime, 0x22E120u);
        call(rdram, ctx, runtime, 0x22E120u);
        call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
        call(rdram, ctx, runtime, 0x23A4C8u);
    }
    else
    {
        call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
        call(rdram, ctx, runtime, 0x23A508u);
    }
    g.st32(0x339DA0u, static_cast<uint32_t>(mode));
    retVoid(ctx);
}
