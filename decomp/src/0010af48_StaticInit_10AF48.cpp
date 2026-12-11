// 0x10AF48 StaticInit_10AF48(initialize, priority): the file's static setup, only for priority 0xFFFF: the
// members at 0x6B42D0, 0x6B42D8, 0x6B42E0, 0x6B42E8 set up (func_1FEF98 (0x1FEF98)) when initialize, otherwise their
// destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10AF48, StaticInit_10AF48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 2, 0xFFFF);
    if (arg(ctx, 1) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        for (uint32_t at = 0x6B42D0u; at <= 0x6B42E8u; at += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {at});
    }
    else
    {
        for (uint32_t at = 0x6B42E8u; at >= 0x6B42D0u; at -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {at, 2});
    }
    retVoid(ctx);
}
