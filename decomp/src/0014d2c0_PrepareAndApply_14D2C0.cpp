// 0x14D2C0 PrepareAndApply_14D2C0(obj, x, a2): func_14C510 (0x14C510)(obj, obj + 8, a2, x), then func_14CA40
// (0x14CA40)(obj, obj + 8, 1); returns what the second returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D2C0, PrepareAndApply_14D2C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t part = static_cast<uint32_t>(obj) + 8;
    setReg64(ctx, 7, reg64(ctx, 5));
    setReg(ctx, 5, part);
    call(rdram, ctx, runtime, 0x14C510u);
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, part);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x14CA40u);
    retVoid(ctx);
}
