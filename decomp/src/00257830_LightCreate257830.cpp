// 0x257830 LightCreate(type) (RenderWare RpLightCreate): takes a light from the free list at the engine globals
// offset *0x6B3FC0 (RwFreeListAlloc, hint 0x30012). Object type 3 with subtype = type, sync callback 0x2570E0,
// colour (1,1,1,1) at +0x18, radius and cone 0, two empty lists at +0x2C/+0x34, +0x3C = engine frame counter
// (+0xA halfword) - 1; then announces it (0x24E560(0x5C1228, light, ...)). Returns the light, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x257830, LightCreate257830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t type = arg(ctx, 0);
    const uint32_t freeList = g.ld32(g.ld32(0x6B3FC0u) + rw_engine::kGlobals);
    const uint32_t light = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc),
                                {freeList, 0x30012u});
    if (light == 0)
        return ret(ctx, 0);
    ctx->f[0] = 1.0f;
    const uint32_t list = light + 0x2Cu;
    g.st8(light + 2u, 0);
    g.st8(light + 1u, static_cast<uint8_t>(type));
    g.st32(light + 0x10u, 0x2570E0u);
    g.stf(light + 0x24u, 1.0f);
    g.st8(light + 3u, 1);
    g.st32(light + 0x30u, list);
    g.st8(light, 3);
    g.st32(light + 4u, 0);
    g.st32(light + 0x14u, 0);
    g.st32(light + 0x28u, 0);
    g.stf(light + 0x18u, 1.0f);
    g.stf(light + 0x1Cu, 1.0f);
    g.stf(light + 0x20u, 1.0f);
    g.st32(light + 0x2Cu, list);
    g.st32(light + 0x38u, 0);
    g.st32(light + 0x34u, 0);
    const uint32_t frame = g.ld16(rw_engine::kGlobals + 0xAu) - 1u;
    g.st8(light + 2u, 3);
    g.st16(light + 0x3Cu, static_cast<uint16_t>(frame));
    setReg(ctx, 2, frame);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C1228u, light, list, 3});
    return ret(ctx, light);
}
