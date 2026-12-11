// 0x1788A0 ClearField7C_1788A0(obj): obj->+0x7C = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1788A0, ClearField7C_1788A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(obj) + 0x7C, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
