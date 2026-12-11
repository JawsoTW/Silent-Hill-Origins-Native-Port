// 0x14A208 StaticInit_14A208(init, which): the set-up / tear-down of a group of globals, only for which 0xFFFF: with
// init set, the members 0x6BEEA0 .. 0x6BEEB8 set up (func_1FEF98 (0x1FEF98)), *0x6BEEC0 = func_1FC9A8
// (0x1FC9A8)(0x691AD8) and func_1FE1A8 (0x1FE1A8)(0x6BEEC8, 0x691AD8, 0x14A2F0, 0x78); with init 0, func_1FD730
// (0x1FD730)(0x6BEEC8, 2) and the member destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14A208, StaticInit_14A208, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0);
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (init != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEA0u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEA8u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEB0u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BEEB8u});
        g.st32(0x6BEEC0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x691AD8u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEEC8u, 0x691AD8u, 0x14A2F0u, 0x78});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BEEC8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEB8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEB0u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEA8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BEEA0u, 2});
    }
    retVoid(ctx);
}
