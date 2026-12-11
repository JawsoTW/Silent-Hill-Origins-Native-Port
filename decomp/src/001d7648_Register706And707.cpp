// 0x1D7648 Register706And707(): 0x200148(0x706, 0x1D7618) and 0x200148(0x707, 0x1D7628) (two handlers).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D7648, Register706And707, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x200148u, {0x706u, 0x1D7618u});
    call(rdram, ctx, runtime, 0x200148u, {0x707u, 0x1D7628u});
    retVoid(ctx);
}
