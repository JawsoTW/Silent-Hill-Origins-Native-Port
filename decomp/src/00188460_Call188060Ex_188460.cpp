// 0x188460 Call188060Ex_188460(obj): 0x188060(value, buf, a2 as it came), then *obj (64-bit) = buf->+0 (8 bytes),
// then obj->+8 = buf->+8, then returns obj (64-bit)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188460, Call188060Ex_188460, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const uint64_t valueWhole = reg64(ctx, 5); // a1, all 64 bits
    const Frame frame(ctx, 0x30); // its stack frame (buffers the callees fill)
    setReg64(ctx, 4, valueWhole);
    setReg(ctx, 5, frame.at(0));
    call(rdram, ctx, runtime, 0x188060u);
    const uint64_t t1 = g.ldu64(frame.at(0));
    const uint32_t t2 = g.ld32(frame.at(8));
    g.stu64(obj, t1);
    g.st32(obj + 8, t2);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
