// 0x1A89A8 GetPolygon_1A89A8(mesh, node, side): the polygon index node +0x28 + 2*side (a halfword, 0xFFFF = none);
// returns mesh's polygon array (+8) + 0x30 * index, or 0 when there is none, the array is 0 or the index is not
// below the count (+4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A89A8, GetPolygon_1A89A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0);
    const uint32_t entry = arg(ctx, 1) + (arg(ctx, 2) << 1);
    setReg(ctx, 6, arg(ctx, 2) << 1);
    setReg(ctx, 5, entry);
    const uint32_t index = g.ld16(entry + 0x28u);
    if (index == 0xFFFFu)
        return ret(ctx, 0u);
    const uint32_t polygons = g.ld32(mesh + 8u);
    setReg(ctx, 5, polygons);
    if (polygons == 0u)
        return ret(ctx, 0u);
    if (!(index < g.ld32(mesh + 4u)))
        return ret(ctx, 0u);
    const uint64_t product = static_cast<uint64_t>(index) * 0x30u;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(product >> 32));
    setReg(ctx, 4, static_cast<uint32_t>(product));
    ret(ctx, static_cast<uint32_t>(product) + polygons);
}
