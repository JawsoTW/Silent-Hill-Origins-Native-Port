// 0x1A88C0 SetupScale_1A8C00(obj, a, b, w, h): nothing (returns 0) when obj+0x10 is 0; else obj+0x18 = a,
// obj+0x1C = b, u16 obj+0x14 = w, +0x16 = h, floats obj+0x20 = (obj+0x30 - obj+0x40) / w, obj+0x24 = (obj+0x38 -
// obj+0x48) / h (w, h as 16-bit), then returns 0x1A8C00(0x6F8200, obj, b, w, h).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A88C0, SetupScale_1A8C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    const uint32_t w = arg(ctx, 3) & 0xFFFFu, h = static_cast<uint32_t>(reg64(ctx, 8)) & 0xFFFFu;
    setReg64(ctx, 7, w);
    setReg64(ctx, 8, h);
    const uint32_t flag = g.ld32(o + 0x10u);
    setReg(ctx, 2, flag);
    if (flag == 0)
        return retVoid(ctx);
    const float fw = static_cast<float>(static_cast<int32_t>(w)), fh = static_cast<float>(static_cast<int32_t>(h));
    const float x0 = g.ldf(o + 0x30u), x1 = g.ldf(o + 0x40u), y0 = g.ldf(o + 0x38u), y1 = g.ldf(o + 0x48u);
    const float dx = FPU_SUB_S(x0, x1);
    g.st32(o + 0x18u, arg(ctx, 1));
    const float dy = FPU_SUB_S(y0, y1);
    g.st32(o + 0x1Cu, arg(ctx, 2));
    const float sx = FPU_DIV_S(dx, fw);
    g.st16(o + 0x14u, static_cast<uint16_t>(w));
    g.st16(o + 0x16u, static_cast<uint16_t>(h));
    const float sy = FPU_DIV_S(dy, fh);
    ctx->f[4] = fw;
    ctx->f[5] = fh;
    ctx->f[3] = x1;
    ctx->f[2] = y1;
    ctx->f[1] = sx;
    ctx->f[0] = sy;
    g.stf(o + 0x20u, sx);
    g.stf(o + 0x24u, sy);
    setReg(ctx, 4, 0x6F8200u);
    setReg64(ctx, 5, a0);
    call(rdram, ctx, runtime, 0x1A8C00u);
    retVoid(ctx);
}
