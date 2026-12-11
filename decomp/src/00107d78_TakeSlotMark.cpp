// 0x107D78 TakeSlotMark(obj, out): if TakeSlotField1C (0x1DCC58) (the arguments as they came) returns
// non-zero (all 64 bits), *out = 1; returns obj (the whole register)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107D78, TakeSlotMark, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t out = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1DCC58u);
    if (reg64(ctx, 2) != 0)
    {
        g.st32(out, 1);
    }
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
