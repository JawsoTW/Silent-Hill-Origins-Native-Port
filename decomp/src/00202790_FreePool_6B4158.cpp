// 0x202790 FreePool_6B4158(): 0x2020B8(0x6B4158, 2) for the static pool object at 0x6B4158 (its atexit destructor).
// The game's code starts 8 bytes after the bounds in funcs2.json.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202790, FreePool_6B4158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2020B8u, {0x6B4158u, 2u});
    retVoid(ctx);
}
