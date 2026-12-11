// 0x1892E8 AimOrIdle_1892E8(obj, target): when obj->+0xB8 is set, AimFlatAtTarget_134C10 (0x134C10)(target,
// obj); else func_188ED0 (0x188ED0)(obj, target); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1892E8, AimOrIdle_1892E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), target = reg64(ctx, 5);
    setReg64(ctx, 3, obj);
    const uint32_t aim = g.ld32(static_cast<uint32_t>(obj) + 0xB8);
    setReg(ctx, 2, aim);
    setReg64(ctx, 4, target);
    if (aim != 0)
    {
        setReg64(ctx, 5, obj);
        call(rdram, ctx, runtime, 0x134C10u);
    }
    else
    {
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x188ED0u);
    }
    retVoid(ctx);
}
