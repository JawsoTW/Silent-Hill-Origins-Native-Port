// 0x13B090 Construct_13B090(obj): a constructor: the base constructor func_127718 (0x127718)(obj), then the
// vtables +0x7C = 0x68F048, +0x88 = 0x68EF28, +0xC4 = 0x68EEE8, +0x354 = 0x68EED0, +0x74 = 0x68F068, +0x30 =
// 0x68F328, +0x2D90 = 0x68ED90, +0x2D5C = 1, and +0x2D94,
// +0x2D98, +0x2D9C, +0x2DA4, +0x2DA8, +0x2DAC, +0x2DB0, +0x2DB8, +0x2DBC, +0x2DC0 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B090, Construct_13B090, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x127718u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x7C, 0x68F048u);
    g.st32(o + 0x88, 0x68EF28u);
    g.st32(o + 0xC4, 0x68EEE8u);
    g.st32(o + 0x354, 0x68EED0u);
    g.st32(o + 0x74, 0x68F068u);
    g.st32(o + 0x30, 0x68F328u);
    g.st32(o + 0x2D90, 0x68ED90u);
    g.st32(o + 0x2D5C, 1);
    for (const uint32_t at : {0x2D94u, 0x2D98u, 0x2D9Cu, 0x2DA4u, 0x2DA8u, 0x2DACu, 0x2DB8u, 0x2DB0u, 0x2DC0u, 0x2DBCu})
        g.st32(o + at, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
