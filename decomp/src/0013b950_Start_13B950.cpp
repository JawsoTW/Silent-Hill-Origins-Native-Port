// 0x13B950 Start_13B950(obj, x): when x is set: obj->+0xC = x, func_17BA40 (0x17BA40)(the object at 0x33870C,
// obj->+0xC4, x), obj's virtual method at vtable (+0x34) +0x68 with x, and obj->+0xC = x again
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B950, Start_13B950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0xC, x);
    call(rdram, ctx, runtime, 0x17BA40u, {g.ld32(0x33870Cu), g.ld32(obj + 0xC4), x});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x68));
    const uint32_t method = g.ld32(vtable + 0x6C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, x});
    g.st32(obj + 0xC, x);
    retVoid(ctx);
}
