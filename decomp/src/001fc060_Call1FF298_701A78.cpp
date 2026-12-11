// 0x1FC060 Call1FF298_701A78(): 0x1FF298(0x701A78).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC060, Call1FF298_701A78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FF298u, {0x701A78u});
    retVoid(ctx);
}
