// 0x2C01C0 BuildAndSolve (a, b, rows, count, t0..t3, and two stack arguments): clears b +4 and the first word of each of count 16-byte
// rows, then calls 0x2BEFB0 (b, rows, count, t0, t1, t2, t3, stack 0; stack: stack 1) and 0x2BFBD8 (b, a, rows, count, t0, t1,
// t2, t3; stack: stack 0, stack 1). Returns what the second leaves
#include "decomp_d.h"

PS2X_DECOMP(0x2C01C0, BuildAndSolve, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = frame.at(0), in = frame.oldSp; // the caller's stack arguments
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), rows = arg(ctx, 2), count = arg(ctx, 3);
    const uint32_t t0 = arg(ctx, 4), t1 = arg(ctx, 5), t2 = arg(ctx, 6), t3 = arg(ctx, 7);
    const uint32_t stack0 = g.ld32(in), stack1 = g.ld32(in + 8);
    g.st32(b + 4, 0);
    for (uint32_t i = 0; i < count; ++i)
        g.st32(rows + i * 16, 0);
    g.st32(sp, stack1);
    jal(rdram, ctx, runtime, 0x2BEFB0u, {b, rows, count, t0, t1, t2, t3, stack0});
    g.st32(sp, stack0);
    g.st32(sp + 8, stack1);
    jal(rdram, ctx, runtime, 0x2BFBD8u, {b, a, rows, count, t0, t1, t2, t3});
    retVoid(ctx);
}
