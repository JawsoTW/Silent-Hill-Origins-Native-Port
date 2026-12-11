// 0x1AA058 Call1A96D8At_D0(obj, ...): 0x1A96D8(obj + 0xD0, ...).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA058, Call1A96D8At_D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1A96D8u, {arg(ctx, 0) + 0xD0u});
    retVoid(ctx);
}
