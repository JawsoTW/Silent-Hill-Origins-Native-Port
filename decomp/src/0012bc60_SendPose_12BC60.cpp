// 0x12BC60 SendPose_12BC60(obj): with m = obj + 0x40: func_124850 (0x124850)(m), copies the 12 bytes at
// func_13C330 (0x13C330)(m) and at func_13C3C0 (0x13C3C0)(m) to two stack buffers, then func_157550 (0x157550)(
// func_1586D8 (0x1586D8)(), first buffer, second buffer)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BC60, SendPose_12BC60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0) + 0x40;
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x124850u, {m});
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {m});
    g.stu64(frame.at(0), g.ldu64(pos));
    g.st32(frame.at(8), g.ld32(pos + 8));
    const uint32_t dir = call(rdram, ctx, runtime, 0x13C3C0u, {m, g.ld32(pos + 8)});
    g.stu64(frame.at(0x10), g.ldu64(dir));
    g.st32(frame.at(0x18), g.ld32(dir + 8));
    const uint32_t target = call(rdram, ctx, runtime, 0x1586D8u, {g.ld32(dir + 8)});
    call(rdram, ctx, runtime, 0x157550u, {target, frame.at(0), frame.at(0x10)});
    retVoid(ctx);
}
