// 0x14F150 CallReturn0Ex_14F150(obj): *buf (64-bit) = obj->+0x7C (8 bytes), then buf->+8 = obj->+0x84, then
// buf->+0x10 (64-bit) = obj->+0x24 (8 bytes), then buf->+0x18 = obj->+0x2C, then f13 = 30.0f, then f14 = 0.0f, then
// res = Return0_1A4F50 (0x1A4F50)(buf, buf + 0x10, buf + 0x20, 0, obj->+0x24 (8 bytes), obj->+0x2C), then obj->+0xB8
// = res, then obj->+0xD0 (float) = 2.0f, then f0 (returned) = 2.0f; v0 stays what that call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F150, CallReturn0Ex_14F150, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50); // its stack frame (buffers the callees fill)
    const uint64_t t1 = g.ldu64(obj + 0x7C);
    const uint32_t t2 = g.ld32(obj + 0x84);
    g.stu64(frame.at(0), t1);
    g.st32(frame.at(8), t2);
    const uint64_t t3 = g.ldu64(obj + 0x24);
    const uint32_t t4 = g.ld32(obj + 0x2C);
    g.stu64(frame.at(0x10), t3);
    g.st32(frame.at(0x18), t4);
    setReg64(ctx, 8, t3);
    setReg(ctx, 9, t4);
    ctx->f[13] = 30.0f;
    ctx->f[14] = 0.0f;
    const uint32_t res = call(rdram, ctx, runtime, 0x1A4F50u, {frame.at(0), frame.at(0x10), frame.at(0x20), 0});
    g.st32(obj + 0xB8, res);
    g.stf(obj + 0xD0, 2.0f);
    ctx->f[0] = 2.0f;
    retVoid(ctx);
}
