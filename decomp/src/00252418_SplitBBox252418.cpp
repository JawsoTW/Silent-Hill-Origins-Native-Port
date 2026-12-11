// 0x252418 SplitBBox252418(box, low, high, axisOffset, value) (RenderWare BSP build): box = {sup xyz, inf xyz}.
// Copies box to low and to high, then for axisOffset 0 / 4 / 8 (x / y / z) clamps value to [inf, sup] on that axis
// and makes it low's sup and high's inf there. Any other offset only copies (v0 then 8; 4 for y; x leaves it).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x252418, SplitBBox252418, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), low = arg(ctx, 1), high = arg(ctx, 2), axis = arg(ctx, 3);
    for (const uint32_t off : {0xCu, 0x10u, 0x14u, 0x0u, 0x4u, 0x8u}) // the game's copy order
        g.stf(low + off, g.ldf(box + off));
    for (uint32_t off = 0; off < 0x18u; off += 4u)
        g.stf(high + off, g.ldf(box + off));
    ctx->f[1] = g.ldf(box + 0x10u);
    ctx->f[0] = g.ldf(box + 0x14u);
    if (axis != 0)
    {
        setReg(ctx, 2, axis == 4 ? 4 : 8);
        if (axis != 4 && axis != 8)
            return retVoid(ctx);
    }
    float value = ctx->f[12];
    ctx->f[0] = g.ldf(box + axis);
    if (lt_s(ctx->f[0], value))
        value = ctx->f[0];
    ctx->f[0] = g.ldf(box + axis + 0xCu);
    if (lt_s(value, ctx->f[0]))
        value = ctx->f[0];
    ctx->f[12] = value;
    g.stf(low + axis, value);
    g.stf(high + axis + 0xCu, value);
    retVoid(ctx);
}
