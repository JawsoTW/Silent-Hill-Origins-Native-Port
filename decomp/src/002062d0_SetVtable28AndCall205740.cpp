// 0x2062D0 SetVtable28AndCall205740(obj): the word at obj+0x28 = 0x6A3F18, then 0x205740(obj) (tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2062D0, SetVtable28AndCall205740, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x28u, 0x6A3F18u);
    setReg(ctx, 2, 0x6A3F18u);
    setReg(ctx, 3, arg(ctx, 0));
    call(rdram, ctx, runtime, 0x205740u);
    retVoid(ctx);
}
