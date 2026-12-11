// 0x196838 DestroyRasters338B98(): destroys the rasters held in the words 0x338B98, 0x338B9C and 0x338BA0
// (RwRasterDestroy (0x228388)) and clears each one
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196838, DestroyRasters338B98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (const uint32_t slot : {0x338B98u, 0x338B9Cu, 0x338BA0u})
    {
        const uint32_t raster = g.ld32(slot);
        if (raster != 0)
        {
            call(rdram, ctx, runtime, 0x228388u, {raster});
            g.st32(slot, 0);
        }
    }
    retVoid(ctx);
}
