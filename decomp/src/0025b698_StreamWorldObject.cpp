// 0x25B698 StreamWorldObject(obj, flags): NULL obj returns 0. An object with nothing at +4 just gets 0x258930(obj)
// and returns 0x5C1268. Otherwise calls the handler (flags bit 0 set: the word at 0x5C1278 with the word at 0x5C127C;
// clear: 0x25B3D8 with 0) as handler(obj, that value); if it returns non-zero, calls 0x258930(obj) and returns the
// handler's result, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B698, StreamWorldObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, 0);
    if (obj == 0)
        return ret(ctx, 0);
    if (g.ld32(obj + 4) == 0)
    {
        call(rdram, ctx, runtime, 0x258930u);
        return ret(ctx, 0x5C1268);
    }
    uint32_t handler, value;
    if ((arg(ctx, 1) & 1) != 0)
    {
        value = g.ld32(0x5C127Cu);
        handler = g.ld32(0x5C1278u);
    }
    else
    {
        value = 0;
        handler = 0x25B3D8u;
    }
    setReg(ctx, 3, value);
    setReg(ctx, 2, handler);
    call(rdram, ctx, runtime, handler, {obj, value});
    const uint64_t result = reg64(ctx, 2);
    if (result == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x258930u, {obj});
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
