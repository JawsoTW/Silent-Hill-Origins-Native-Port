// 0x1902B8 CallWithGlobal338B24_1902B8(a0): func_18D538 (0x18D538)(a0, the word at 0x338B24); returns what
// that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1902B8, CallWithGlobal338B24_1902B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 5, g.ld32(0x338B24u));
    call(rdram, ctx, runtime, 0x18D538u);
    retVoid(ctx);
}
