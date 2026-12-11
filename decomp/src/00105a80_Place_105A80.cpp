// 0x105A80 Place_105A80(?, obj, x, a3, pos, y): copies the 12 bytes at pos to the stack, replaced by
// (0, 1.0f, 0) when method 0xB0 of obj (vtable at +4) with (obj, x, a3, pos, y) returns nonzero; then method 0x100 of
// obj with (x, the stack vector, y)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105A80, Place_105A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), x = arg(ctx, 2), a3 = arg(ctx, 3), pos = arg(ctx, 4), y = arg(ctx, 5);
    const Frame frame(ctx, 0x50);
    g.stu64(frame.at(0), g.ldu64(pos));
    g.st32(frame.at(8), g.ld32(pos + 8));
    const uint32_t vtable = g.ld32(obj + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, obj, x, a3, pos, y});
    if (reg(ctx, 2) != 0)
    {
        ctx->f[1] = 0.0f;
        ctx->f[0] = 1.0f;
        g.stf(frame.at(0), 0.0f);
        g.stf(frame.at(4), 1.0f);
        g.stf(frame.at(8), 0.0f);
    }
    const uint32_t vtable2 = g.ld32(obj + 0x4);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x100));
    const uint32_t method2 = g.ld32(vtable2 + 0x104);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2, x, frame.at(0), y});
    retVoid(ctx);
}
