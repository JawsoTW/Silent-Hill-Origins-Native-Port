// 0x289BA8 OpenBothParts(obj, arg): if 0x2896E8(obj, arg) works and then 0x2883E8(obj->field_B0, arg) works, returns
// obj (the whole register); otherwise 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289BA8, OpenBothParts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4), param = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x2896E8u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(obj) + 0xB0u));
    setReg64(ctx, 5, param);
    call(rdram, ctx, runtime, 0x2883E8u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : obj);
    ctx->pc = reg(ctx, 31);
}
