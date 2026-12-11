// 0x276460 CopyImagePixels(dst, src): 0x1D7F70(dst + 0x4C, src + 0x4C, dst->+0x24 * dst->+0x2C) (copies the pixel
// data, width * height bytes). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276460, CopyImagePixels, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t size = g.ld32(dst + 0x24) * g.ld32(dst + 0x2C);
    call(rdram, ctx, runtime, 0x1D7F70u, {dst + 0x4C, src + 0x4C, size});
    ret(ctx, 1);
}
