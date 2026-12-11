// 0x1C4210 Reset_1C4210(obj, ...): runs 0x1B5DE0 with the same arguments; when obj has nothing at +0x2E8,
// 0x10E4A8(the word at 0x3382F0, 0) and, if the flag word at 0x339838 is set, 0x10D908(that word, 0, 1, 1) and the
// flag is cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4210, Reset_1C4210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5DE0u, {});
    const uint32_t other = g.ld32(obj + 0x2E8u);
    if (other != 0)
    {
        ret(ctx, other);
        return;
    }
    call(rdram, ctx, runtime, 0x10E4A8u, {g.ld32(0x3382F0u), 0u});
    const uint32_t flag = g.ld32(0x339838u);
    setReg(ctx, 2, flag);
    setReg(ctx, 4, g.ld32(0x3382F0u));
    if (flag != 0)
    {
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0u, 1u, 1u});
        g.st32(0x339838u, 0);
    }
    retVoid(ctx);
}
