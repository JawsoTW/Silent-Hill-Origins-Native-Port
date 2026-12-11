// 0x13B9B8 Restart_13B9B8(obj, x): obj->+0xC = 0, func_17BA68 (0x17BA68)(the object at 0x33870C, obj->+0xC4),
// obj's virtual method at vtable (+0x34) +0x70 with x, then obj->+0xC = 0 again
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B9B8, Restart_13B9B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0xC, 0);
    call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0xC4)});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
    const uint32_t method = g.ld32(vtable + 0x74);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, x});
    g.st32(obj + 0xC, 0);
    retVoid(ctx);
}
