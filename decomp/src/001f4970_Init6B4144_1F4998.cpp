// 0x1F4970 Init6B4144_1F4998(): the word at 0x6B4144 = 0x1F4998(0x6A27F8); returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4970, Init6B4144_1F4998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1F4998u, {0x6A27F8u});
    g.st32(0x6B4144u, reg(ctx, 2));
    retVoid(ctx);
}
