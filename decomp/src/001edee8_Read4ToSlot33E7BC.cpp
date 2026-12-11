// 0x1EDEE8 Read4ToSlot33E7BC(stream, ?, obj): 0x249E08(stream, obj + (offset at 0x33E7BC), 4) (reads 4 bytes);
// returns stream (whole register), or 0 when the read returned 0 (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDEE8, Read4ToSlot33E7BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    setReg(ctx, 5, arg(ctx, 2) + g.ld32(0x33E7BCu));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0u : stream);
    retVoid(ctx);
}
