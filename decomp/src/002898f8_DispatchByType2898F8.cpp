// 0x2898F8 DispatchByType2898F8(object): calls the type's handler (third switch; CallWithPair2898F8 0x28BCA8 uses it): switches on the object's type (+0, jump table 0x6ACE00 in the game, read from the ELF):
// type 1 -> 0x28A988, 2 -> 0x28CB50, 3 -> 0x289BA8, 4 -> 0x290CA8 (each called with the object, its result returned); type 0 or
// 5 and up return 0. The game copies the object into argument register 7 first (left there for the callee).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2898F8, DispatchByType2898F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    setReg64(ctx, 7, reg64(ctx, 4));
    const uint32_t type = g.ld32(object);
    uint32_t handler = 0;
    switch (type)
    {
    case 1: handler = 0x28A988u; break;
    case 2: handler = 0x28CB50u; break;
    case 3: handler = 0x289BA8u; break;
    case 4: handler = 0x290CA8u; break;
    default: break; // 0 and 5 and up
    }
    if (handler == 0)
        return ret(ctx, 0);
    setReg(ctx, 3, 0x6ACE00u + type * 4u);
    call(rdram, ctx, runtime, handler, {object});
    ctx->pc = reg(ctx, 31);
}
