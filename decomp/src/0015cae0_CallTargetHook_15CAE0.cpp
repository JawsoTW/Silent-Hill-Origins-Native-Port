// 0x15CAE0 CallTargetHook_15CAE0(obj): target = obj->+0x8; target->+0x3C(obj + 0xC, target + 0x4C) (a
// function pointer); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15CAE0, CallTargetHook_15CAE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t target = g.ld32(obj + 8);
    const uint32_t hook = g.ld32(target + 0x3C);
    setReg(ctx, 2, hook);
    setReg(ctx, 4, obj + 0xC);
    setReg(ctx, 5, target + 0x4C);
    call(rdram, ctx, runtime, hook);
    retVoid(ctx);
}
