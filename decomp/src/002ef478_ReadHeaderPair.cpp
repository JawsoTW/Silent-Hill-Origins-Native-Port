// 0x2EF478 ReadHeaderPair (obj, file): 0 when 0x24D6A8(file, obj, 0x20) fails; else 0x249E08(file, obj + 0x20, 0x20) and returns obj,
// or 0 when that fails
#include "decomp_d.h"

PS2X_DECOMP(0x2EF478, ReadHeaderPair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0), file = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x24D6A8u, {file, obj, 0x20u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249E08u, {file, obj + 0x20, 0x20u});
    ret(ctx, reg64(ctx, 2) == 0 ? 0u : obj);
}
