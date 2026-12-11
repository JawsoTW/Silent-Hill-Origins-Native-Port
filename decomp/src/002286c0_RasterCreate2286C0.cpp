// 0x2286C0 RasterCreate(width, height, depth, flags) (RenderWare RwRasterCreate): takes a raster from the free list
// at the engine globals offset *0x6B3E98 (+0x60; RwFreeListAlloc, hint 0x30407), fills width/height/depth
// (+0xC/+0x10/+0x14), clears the rest, makes it its own parent, and asks the device (engine +0x58)(0, raster,
// flags) to create it; on failure gives it back (RwFreeListFree) and returns NULL. Announces it
// (0x24E560(0x5C0430, raster)) and returns it.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2286C0, RasterCreate2286C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t width = arg(ctx, 0), height = arg(ctx, 1), depth = arg(ctx, 2), flags = arg(ctx, 3);
    const uint32_t freeList = g.ld32(g.ld32(0x6B3E98u) + rw_engine::kGlobals + 0x60u);
    const uint32_t raster = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc),
                                 {freeList, 0x30407u});
    if (raster == 0)
        return ret(ctx, 0);
    g.st32(raster + 0xCu, width);
    g.st32(raster + 0x10u, height);
    g.st32(raster + 0x14u, depth);
    g.st8(raster + 0x22u, 0);
    g.st8(raster + 0x21u, 0);
    g.st16(raster + 0x1Cu, 0);
    g.st16(raster + 0x1Eu, 0);
    g.st32(raster, raster);
    g.st32(raster + 4u, 0);
    g.st32(raster + 8u, 0);
    if (call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x58u), {0, raster, flags}) == 0) {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree),
             {g.ld32(g.ld32(0x6B3E98u) + rw_engine::kGlobals + 0x60u), raster});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x24E560u, {0x5C0430u, raster});
    return ret(ctx, raster);
}
