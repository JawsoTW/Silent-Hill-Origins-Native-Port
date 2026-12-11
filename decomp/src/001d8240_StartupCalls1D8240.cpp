// 0x1D8240 StartupCalls1D8240(): 0x202140(0), 0x1FD0E0(1), 0x204108(1), then 0x1FF298(0x701A78).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8240, StartupCalls1D8240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x202140u, {0u});
    call(rdram, ctx, runtime, 0x1FD0E0u, {1u});
    call(rdram, ctx, runtime, 0x204108u, {1u});
    call(rdram, ctx, runtime, 0x1FF298u, {0x701A78u});
    retVoid(ctx);
}
