// 0x12BB30 Forward_12BB30(obj): returns func_124738 (0x124738)(obj + 0x40), its member there
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BB30, Forward_12BB30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 4) + 0x40);
    call(rdram, ctx, runtime, 0x124738u);
    retVoid(ctx);
}
