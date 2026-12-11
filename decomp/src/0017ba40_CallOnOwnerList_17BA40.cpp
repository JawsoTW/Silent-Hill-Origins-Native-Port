// 0x17BA40 CallOnOwnerList_17BA40(obj, a1, owner): owner defaults to obj->+0x8 when 0; func_25E578
// (0x25E578)(owner->+0x58, a1, owner); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17BA40, CallOnOwnerList_17BA40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 6) == 0)
        setReg(ctx, 6, g.ld32(arg(ctx, 0) + 8));
    setReg(ctx, 4, g.ld32(arg(ctx, 2) + 0x58));
    call(rdram, ctx, runtime, 0x25E578u);
    retVoid(ctx);
}
