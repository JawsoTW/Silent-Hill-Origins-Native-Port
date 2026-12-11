// 0x1A9248 Refresh_1A9248(obj): with no source at obj+8: +0x20 = 1, +0x24 = +0x28 = 0. Otherwise +0x20 = 0, +0x28 =
// 1, source+0xC = source+8 + 0x1A9368(obj + 0x2C, source[0], obj+0xC), and obj+0x18's method 0x24 gets the source.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A9248, Refresh_1A9248, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = g.ld32(obj + 8u);
    setReg(ctx, 2, 1);
    if (src == 0)
    {
        g.st32(obj + 0x28u, 0);
        g.st32(obj + 0x20u, 1);
        g.st32(obj + 0x24u, 0);
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x20u, 0);
    g.st32(obj + 0x28u, 1);
    call(rdram, ctx, runtime, 0x1A9368u, {obj + 0x2Cu, g.ld32(src), g.ld32(obj + 0xCu)});
    const uint32_t s = g.ld32(obj + 8u);
    ctx->f[1] = FPU_ADD_S(g.ldf(s + 8u), ctx->f[0]);
    g.stf(s + 0xCu, ctx->f[1]);
    const uint32_t target = g.ld32(obj + 0x18u);
    const uint32_t vt = g.ld32(target);
    call(rdram, ctx, runtime, g.ld32(vt + 0x24u),
         {target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x20u)))), g.ld32(obj + 8u), target});
    retVoid(ctx);
}
