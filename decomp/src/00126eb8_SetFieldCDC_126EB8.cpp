// 0x126EB8 SetFieldCDC_126EB8(obj, value): func_147438 (0x147438)(obj->+0xC00) when that is set; then
// obj->+0xCDC = value; returns what the call returned (v0 is left as it was when there was no call)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126EB8, SetFieldCDC_126EB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t target = g.ld32(obj + 0xC00);
    setReg(ctx, 4, target);
    if (target != 0)
        call(rdram, ctx, runtime, 0x147438u);
    g.st32(obj + 0xCDC, value);
    retVoid(ctx);
}
