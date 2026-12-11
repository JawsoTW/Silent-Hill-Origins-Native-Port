// 0x11B768 StaticInit_11B768(init, which): the set-up / tear-down of a group of globals, only for which
// 0xFFFF: with init set, the member 0x6B4548 set up (func_1FEF98 (0x1FEF98)), *0x6B4550 = func_1FC9A8 (0x1FC9A8)
// (0x68B138), *0x6B4554 = func_1FC9A8(0x68B148), func_1FE1A8 (0x1FE1A8)(0x6B4558, 0x68B148, 0x11B890, 0x120) and
// func_1FE1A8(0x6B4560, 0x68B138, 0x11B848, 0x98); with init 0, func_1FD730 (0x1FD730)(.., 2) on 0x6B4560 and
// 0x6B4558 and the member destructor func_1FEFB0 (0x1FEFB0)(0x6B4548, 2)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11B768, StaticInit_11B768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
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
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6B4548u});
        g.st32(0x6B4550u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68B138u}));
        g.st32(0x6B4554u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68B148u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4558u, 0x68B148u, 0x11B890u, 0x120});
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4560u, 0x68B138u, 0x11B848u, 0x98});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B4560u, 2});
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B4558u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6B4548u, 2});
    }
    retVoid(ctx);
}
