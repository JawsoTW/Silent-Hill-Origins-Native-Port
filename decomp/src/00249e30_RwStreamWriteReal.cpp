// 0x249E30 RwStreamWriteReal(stream, reals, numBytes) (RenderWare, little-endian build): 0x24D6A8 RwStreamWrite(
// stream, reals, numBytes), then returns stream whatever the write did. Same code as 0x249E08 RwStreamWriteInt32.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249E30, RwStreamWriteReal, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D6A8u);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
