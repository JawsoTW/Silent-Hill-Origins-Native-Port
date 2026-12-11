// 0x237698 PaletteUnlock(unused, raster): only for a palettised raster (format bits 0x6000 at byte +0x23 << 8;
// else returns 0) with palette memory (+8; else returns 1). The palette has 16 (4-bit) or 256 entries of 2 (1555)
// or 4 (8888) bytes; other formats report error {1, 0x24A120(0x8000000D, entries)} and return 0. A raster kept in
// VRAM (+0x21 bit 0x40) with a pending upload (+0x22 bit 0) and a VRAM block (extension at *0x6B416C, +0x58) is
// re-uploaded (0x2466F0); otherwise the palette's cache lines are flushed (0x321B90). Clears lock bits 0x18 of +0x22
// and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x237698, PaletteUnlock237698, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = arg(ctx, 1);
    const uint32_t format = static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8;
    if ((format & 0x6000u) == 0)
        return ret(ctx, 0);
    const uint32_t palette = g.ld32(raster + 8u);
    if (palette == 0)
        return ret(ctx, 1);
    const uint32_t entries = (format & 0x4000u) ? 0x10u : 0x100u;
    uint32_t bytes;
    if ((format & 0xF00u) == 0x100)
        bytes = entries << 1;
    else if ((format & 0xF00u) == 0x500)
        bytes = entries << 2;
    else {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x8000000Du, entries, format & 0xF00u, palette});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if ((g.ld8(raster + 0x21u) & 0x40u) == 0) {
        call(rdram, ctx, runtime, 0x321B90u, {palette, palette + bytes + 0x7Fu, format & 0xF00u, palette});
    } else if ((g.ld8(raster + 0x22u) & 1u) != 0 && g.ld32(raster + g.ld32(0x6B416Cu) + 0x58u) != 0) {
        call(rdram, ctx, runtime, 0x2466F0u, {raster, palette + bytes, format & 0xF00u, palette});
    }
    g.st8(raster + 0x22u, g.ld8(raster + 0x22u) & 0xE7u);
    return ret(ctx, 1);
}
