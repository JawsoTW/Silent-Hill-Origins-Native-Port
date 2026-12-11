// 0x241E30 RasterSetImage241E30(raster, image): copies an image into a raster, locking it for the copy. Unless the
// raster is already locked (+0x22 bit 2) it locks it (0x2287C8(raster, 0, 1); failing: return 0). A palettised
// raster (+0x23 bits 5-6) also gets its palette locked (0x2284C0(raster, 1); failing: return 0) unless it already
// is (+0x22 bit 4). Then 0x241780 (palettised formats 0x20 / 0x40) or 0x2419D0 does the copy; the locks it took
// are released again (0x228340 palette, 0x2282C0 raster). Returns the copy's answer.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x241E30, RasterSetImage241E30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kSave[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t raster = reg64(ctx, 4);
    uint64_t image = reg64(ctx, 5);
    const uint32_t r = reg(ctx, 4);
    const bool wasLocked = (g.ld8(r + 0x22u) & 4u) != 0;
    bool paletteWasLocked = false;
    setReg64(ctx, 16, raster); // s0-s3 as the game keeps them (callees save them)
    setReg64(ctx, 17, image);
    setReg64(ctx, 18, 0);
    setReg64(ctx, 19, wasLocked ? 1 : 0);
    auto callOn = [&](uint32_t fn) // fn(raster, a1 as set)
    {
        setReg64(ctx, 4, raster);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    if (!wasLocked)
    {
        setReg64(ctx, 5, 0);
        setReg64(ctx, 6, 1);
        if (callOn(0x2287C8u) == 0) // lock
            return finish(0);
    }
    if ((g.ld8(r + 0x23u) & 0x60u) != 0)
    {
        paletteWasLocked = (g.ld8(r + 0x22u) & 0x10u) != 0;
        setReg64(ctx, 18, paletteWasLocked ? 1 : 0);
        if (!paletteWasLocked)
        {
            setReg64(ctx, 5, 1);
            if (callOn(0x2284C0u) == 0) // lock the palette
                return finish(0);
        }
    }
    const uint32_t format = g.ld8(r + 0x23u) & 0x60u;
    setReg64(ctx, 5, image);
    image = callOn(format == 0x20u || format == 0x40u ? 0x241780u : 0x2419D0u);
    setReg64(ctx, 17, image);
    if ((g.ld8(r + 0x23u) & 0x60u) != 0 && !paletteWasLocked)
        callOn(0x228340u); // unlock the palette
    if (!wasLocked)
        callOn(0x2282C0u); // unlock
    finish(image);
}
