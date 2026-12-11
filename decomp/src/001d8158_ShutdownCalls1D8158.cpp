// 0x1D8158 ShutdownCalls1D8158(): 0x1FF298(0x701A78), 0x204108(0), then 0x2012A0 (with the registers as that call left
// them).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8158, ShutdownCalls1D8158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FF298u, {0x701A78u});
    call(rdram, ctx, runtime, 0x204108u, {0u});
    call(rdram, ctx, runtime, 0x2012A0u);
    retVoid(ctx);
}
