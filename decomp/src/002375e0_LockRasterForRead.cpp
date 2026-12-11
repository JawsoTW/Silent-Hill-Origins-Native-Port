// 0x2375E0 LockRasterForRead(out, raster, mode): 0 unless the raster's flags byte +0x23 has a bit of 0x60 and byte
// +0x21 lacks 0x80. For a read lock (mode bit 0) of a raster not yet in memory (+0x21 bit 0x40 clear) it first
// fetches it with 0x246F40(raster). Stores the pixels pointer (+8) at *out, then marks the lock in byte +0x22
// (0x10 for read, 0x08 for write = mode bit 1). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2375E0, LockRasterForRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint32_t out = arg(ctx, 0), raster = arg(ctx, 1), mode = arg(ctx, 2);
    if ((g.ld8(raster + 0x23) & 0x60) == 0)
        return ret(ctx, 0);
    const uint32_t state = g.ld8(raster + 0x21);
    setReg(ctx, 3, state);
    if ((state & 0x80) != 0)
        return ret(ctx, 0);
    const bool read = (mode & 1) != 0;
    if (read && (state & 0x40) == 0)
        call(rdram, ctx, runtime, 0x246F40u, {raster});
    g.st32(out, g.ld32(raster + 8));
    if (read)
        g.st8(raster + 0x22, static_cast<uint8_t>(g.ld8(raster + 0x22) | 0x10));
    if ((mode & 2) != 0)
        g.st8(raster + 0x22, static_cast<uint8_t>(g.ld8(raster + 0x22) | 8));
    ret(ctx, 1);
}
