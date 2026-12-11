// 0x10F030 Destroy_10F030(obj, flags): a destructor: vtables +0x48 = 0x68A228, +0x34 = 0x68A260, +0x3C =
// 0x68A240, func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6BF880), *0x338300 = 0, the member destructor func_10F158 (0x10F158)
// (obj + 0x44, 0), then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F030, Destroy_10F030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x48, 0x68A228u);
    g.st32(obj + 0x34, 0x68A260u);
    g.st32(obj + 0x3C, 0x68A240u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF880u});
    g.st32(0x338300u, 0);
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x44, 0});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
