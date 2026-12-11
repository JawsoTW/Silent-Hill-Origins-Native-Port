// 0x1B3188 InitSprite_1B3188(obj): the base set-up 0x13C168(obj), vtables +0x3C = 0x69C1B8 and +0x34 = 0x69C1D8,
// the three vectors at +0x44 / +0x4C / +0x54 set up by 0x1FEF98, then a white colour (+0x74..+0x77 = 0xFF) and the
// words +0x5C..+0x70 and +0x78..+0x8C cleared. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3188, InitSprite_1B3188, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3Cu, 0x69C1B8u);
    g.st32(obj + 0x34u, 0x69C1D8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44u});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4Cu});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x54u});
    g.st8(obj + 0x77u, 0xFF);
    for (uint32_t at = 0x5Cu; at <= 0x70u; at += 4u)
        g.st32(obj + at, 0);
    g.st8(obj + 0x74u, 0xFF);
    g.st8(obj + 0x75u, 0xFF);
    g.st8(obj + 0x76u, 0xFF);
    for (uint32_t at = 0x78u; at <= 0x8Cu; at += 4u)
        g.st32(obj + at, 0);
    setReg(ctx, 3, 0xFF);
    ret(ctx, obj);
}
