// 0x1D2D68 Replace339B64With206D58(x): if there is an object at 0x339B64, 0x202350(it) (frees it); then the word at
// 0x339B64 = 0x206D58(x, 0), returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2D68, Replace339B64With206D58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    const uint32_t old = g.ld32(0x339B64u);
    if (old != 0)
        call(rdram, ctx, runtime, 0x202350u, {old});
    setReg64(ctx, 4, x);
    setReg(ctx, 5, 0);
    const uint32_t obj = call(rdram, ctx, runtime, 0x206D58u);
    g.st32(0x339B64u, obj);
    retVoid(ctx);
}
