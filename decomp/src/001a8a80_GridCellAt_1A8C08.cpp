// 0x1A8A80 GridCellAt_1A8C08(obj, pos): clears obj's count (+0x204) words at obj+4, then the count; finds the cell
// of pos.x / pos.z in the grid at obj+0 (origin +0x40 / +0x48, cell size +0x20 / +0x24, u16 width / height +0x14
// / +0x16; truncated, as 16 bits) and calls 0x1A8C08(obj, cx, cy) when it is inside. Then obj+0x214 = obj+0x210;
// returns obj+0x210.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A8A80, GridCellAt_1A8C08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), pos = arg(ctx, 1);
    const uint32_t words = obj + 4u;
    for (uint32_t i = 0; i < g.ld32(words + 0x200u); ++i)
        g.st32(words + i * 4u, 0);
    g.st32(words + 0x200u, 0);
    const float pz = g.ldf(pos + 8u), px = g.ldf(pos);
    const uint32_t grid = g.ld32(obj);
    const float dx = FPU_SUB_S(px, g.ldf(grid + 0x40u));
    const float dz = FPU_SUB_S(pz, g.ldf(grid + 0x48u));
    const uint32_t cx = static_cast<uint32_t>(cvtWS(FPU_DIV_S(dx, g.ldf(grid + 0x20u)))) & 0xFFFFu;
    const float qz = FPU_DIV_S(dz, g.ldf(grid + 0x24u));
    const uint32_t cyRaw = static_cast<uint32_t>(cvtWS(qz));
    const uint32_t cy = cyRaw & 0xFFFFu;
    const uint32_t w = g.ld16(grid + 0x14u), h = g.ld16(grid + 0x16u);
    ctx->f[1] = FPU_DIV_S(dx, g.ldf(grid + 0x20u));
    ctx->f[2] = qz;
    ctx->f[0] = asFloat(cyRaw);
    setReg(ctx, 5, grid);
    setReg(ctx, 6, cyRaw);
    if (cx < w)
    {
        setReg(ctx, 6, cy);
        if (cy < h)
        {
            setReg64(ctx, 4, obj64);
            setReg(ctx, 5, cx);
            call(rdram, ctx, runtime, 0x1A8C08u);
        }
    }
    g.st32(obj + 0x214u, g.ld32(obj + 0x210u));
    ret(ctx, obj + 0x210u);
}
