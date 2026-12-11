// 0x2564D8 RpGeometryTriangleSetMaterial(geometry, triangle, material) (RenderWare): sets the triangle's material
// index (+6). NULL material gives 0xFFFF. Otherwise the index is the material's place in the geometry's material
// list (+0x20; 0x258380 find), or, if it is not there yet, where 0x258280 appends it; if both fail (negative)
// returns NULL and leaves the triangle alone. Returns geometry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2564D8, RpGeometryTriangleSetMaterial, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t geometry = reg64(ctx, 4), material = reg64(ctx, 6);
    const uint32_t triangle = arg(ctx, 1);
    if (material == 0)
    {
        g.st16(triangle + 6u, 0xFFFFu);
        setReg64(ctx, 2, geometry);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t matList = static_cast<uint32_t>(geometry) + 0x20u;
    setReg64(ctx, 5, material);
    call(rdram, ctx, runtime, 0x258380u, {matList});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        setReg64(ctx, 5, material);
        call(rdram, ctx, runtime, 0x258280u, {matList});
        if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
            return ret(ctx, 0);
    }
    g.st16(triangle + 6u, static_cast<uint16_t>(reg64(ctx, 2)));
    setReg64(ctx, 2, geometry);
    ctx->pc = reg(ctx, 31);
}
