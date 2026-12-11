// 0x17F6A8 CallWithGlobal3382F0_17F6A8(): func_10E920 (0x10E920)(the word at 0x3382F0); returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F6A8, CallWithGlobal3382F0_17F6A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 4, g.ld32(0x3382F0u));
    call(rdram, ctx, runtime, 0x10E920u);
    retVoid(ctx);
}
