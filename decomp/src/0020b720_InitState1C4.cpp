// 0x20B720 InitState1C4(cinfo): a libjpeg-style module init: allocates the 0x30-byte state (cinfo->mem->alloc_small,
// pool 1 = JPOOL_IMAGE) as cinfo+0x1C4 with start_pass 0x20B7E8, +8 = 0 and the row width output_width (+0x70) *
// out_color_components (+0x78) at +0x28. With two passes (cinfo+0x138 == 2) the methods are 0x20B800 / 0x20B490
// and a row buffer of that width comes from alloc_large (method +4) into +0x20; otherwise 0x20B918 / 0x20B2C0 and
// no buffer. Then 0x20B188(cinfo), whose result is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20B720, InitState1C4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const uint32_t state = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, 0x30u});
    g.st32(cinfo + 0x1C4u, state);
    g.st32(state + 0x8u, 0);
    g.st32(state + 0x0u, 0x20B7E8u);
    const uint32_t rowWidth = g.ld32(cinfo + 0x70u) * g.ld32(cinfo + 0x78u);
    g.st32(state + 0x28u, rowWidth);
    setReg(ctx, 6, rowWidth); // the game's mult leaves it in a2 (0x20B188 still sees it)
    if (g.ld32(cinfo + 0x138u) == 2)
    {
        g.st32(state + 0x4u, 0x20B800u);
        g.st32(state + 0xCu, 0x20B490u);
        g.st32(state + 0x20u, call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u) + 0x4u), {cinfo, 1u, rowWidth}));
    }
    else
    {
        g.st32(state + 0x4u, 0x20B918u);
        g.st32(state + 0xCu, 0x20B2C0u);
        g.st32(state + 0x20u, 0);
    }
    call(rdram, ctx, runtime, 0x20B188u, {cinfo});
    retVoid(ctx);
}
