// 0x16E9F0 HandleMessage_16E9F0(obj, msg): after the base handler func_13C2F0 (0x13C2F0), for the id obj->+0x44: logs
// VarArgsStub1691F0 (0x1691F0)(2, 0x694F30, 0, id ? id->+0x14 : 0), stops the sound handle at the word 0x6B4510 with
// the position {+0x50, +0x54, +0x4C, +0x5C} (func_1FF460 (0x1FF460)(&{handle, &position}); not the "none" handle
// 0x701A70 or when handle->+0 is 0) and, when +0x58 is set, func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x44)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16E9F0, HandleMessage_16E9F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t position = frame.at(0), request = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id != g.ld32(obj + 0x44))
        return ret(ctx, g.ld32(obj + 0x44));
    call(rdram, ctx, runtime, 0x1691F0u, {2, 0x694F30u, 0, id != 0 ? g.ld32(id + 0x14) : 0u});
    const uint32_t handle = g.ld32(0x6B4510u);
    ctx->f[2] = g.ldf(obj + 0x54);
    ctx->f[0] = g.ldf(obj + 0x50);
    ctx->f[1] = g.ldf(obj + 0x4C);
    g.st32(position + 4, g.ld32(obj + 0x54));
    g.st32(position, g.ld32(obj + 0x50));
    g.st32(position + 8, g.ld32(obj + 0x4C));
    g.st32(position + 0xC, g.ld32(obj + 0x5C));
    setReg(ctx, 5, handle);
    setReg(ctx, 4, g.ld32(0x701A70u));
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(request, handle);
        g.st32(request + 4, position);
        call(rdram, ctx, runtime, 0x1FF460u, {request});
    }
    const uint32_t joined = g.ld32(obj + 0x58);
    setReg(ctx, 5, obj + 0x44);
    if (joined == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    retVoid(ctx);
}
