// 0x1BDCE8 Reset_1BDCE8(obj, ...): the word at obj+0x2AC = 0, then the base 0x1AF388 with the same arguments.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BDCE8, Reset_1BDCE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    st32(rdram, obj + 0x2ACu, 0);
    call(rdram, ctx, runtime, 0x1AF388u, {});
    retVoid(ctx);
}
