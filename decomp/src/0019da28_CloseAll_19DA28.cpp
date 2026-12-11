// 0x19DA28 CloseAll_19DA28(): func_22AC58 (0x22AC58)(the object at 0x339078, CloseIfOpen_19D9C0 (0x19D9C0),
// 0): runs CloseIfOpen on each of its entries
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DA28, CloseAll_19DA28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x22AC58u, {g.ld32(0x339078u), 0x19D9C0u, 0});
    retVoid(ctx);
}
