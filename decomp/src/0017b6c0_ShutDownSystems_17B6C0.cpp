// 0x17B6C0 ShutDownSystems_17B6C0(): func_204108 (0x204108)(0), func_1FD0E0 (0x1FD0E0)(0), func_2012A0
// (0x2012A0), func_19DA28 (0x19DA28), then Shutdown_5C0270_202730 (0x202730)(0x19); returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B6C0, ShutDownSystems_17B6C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x204108u, {0});
    call(rdram, ctx, runtime, 0x1FD0E0u, {0});
    call(rdram, ctx, runtime, 0x2012A0u);
    call(rdram, ctx, runtime, 0x19DA28u);
    call(rdram, ctx, runtime, 0x202730u, {0x19});
    ret(ctx, 1);
}
