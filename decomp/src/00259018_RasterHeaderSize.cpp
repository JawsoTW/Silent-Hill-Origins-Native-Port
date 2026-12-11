// 0x259018 RasterHeaderSize(list, r): 0xC + 8 * the count at list+4, plus 4 * list's +8 when 0x258C50(r) says the
// raster is plain.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x259018, RasterHeaderSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t list = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x258C50u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, (g.ld16(list + 4u) << 3) + 0xCu);
    const uint32_t extra = g.ld32(list + 8u);
    const uint32_t entries = g.ld16(list + 4u) << 3;
    setReg(ctx, 3, entries);
    return ret(ctx, entries + (extra << 2) + 0xCu);
}
